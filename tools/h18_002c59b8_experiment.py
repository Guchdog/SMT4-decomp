#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c59b8 (AsdSequence_func_002c59b8)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002c59b8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c59b8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002C59B8
FUNC_END = 0x002C5A6C
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 180 bytes

G_ASD_SEQUENCE_ADDR = 0x004E3F4C
ASD_SEQUENCE_SIZE = 0x18

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
TABLE_ADDR = DATA_ADDR + 0x00001000
TABLE_COUNT = 8
SRC_DATA_ADDR = DATA_ADDR + 0x00002000
ALLOC_BUF_ADDR = DATA_ADDR + 0x00004000
ALLOC_BUF_MAX = 0x1000
CALLBACK_BASE = INJECT_ADDR + 0x8000

ASD_MEM_ALLOC = 0x002C4B84
ASD_MEM_COPY = 0x002C5FF4

CALLEE_REGS = [
    A.UC_ARM_REG_R4,
    A.UC_ARM_REG_R5,
    A.UC_ARM_REG_R6,
    A.UC_ARM_REG_R7,
    A.UC_ARM_REG_R8,
    A.UC_ARM_REG_R9,
    A.UC_ARM_REG_R10,
    A.UC_ARM_REG_R11,
]
CALLEE_SENTINELS = [0x44440004 + i * 0x01010101 for i in range(8)]

ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    ASD_MEM_COPY: "AsdMem_Copy",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    index: int
    selectors: tuple[int, ...]
    current: int
    initial_requested: int
    initial_buffer: int
    initial_buffer_size: int
    has_data: bool
    payload: bytes


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize = struct.unpack_from("<H", data, 46)[0]
    e_shnum = struct.unpack_from("<H", data, 48)[0]
    e_shstrndx = struct.unpack_from("<H", data, 50)[0]
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    rodata_chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for sec_idx, s in enumerate(sections):
        name = sh_name(s[0])
        if name.startswith(".rodata"):
            align = max(1, s[8])
            pad = (-cursor) & (align - 1)
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[sec_idx] = cursor
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    rodata = bytearray(b"".join(rodata_chunks))

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, _st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        return str_data[st_name:end].decode("ascii", errors="replace"), st_value, st_shndx

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
            if sec_name == ".text" or s_name == ".text":
                sym_base = target_addr + s_val
            elif s_shndx in rodata_map:
                sym_base = rodata_addr + rodata_map[s_shndx] + s_val
            else:
                raise ValueError(
                    f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec])

    return bytes(mutable), bytes(rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_002c59b8_candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(obj, symbol, INJECT_ADDR, RODATA_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Populate sequence table and callback stubs.
    callback_addrs: dict[int, int] = {}
    for idx in range(TABLE_COUNT):
        sel = scenario.selectors[idx] if idx < len(scenario.selectors) else 0
        cb_addr = CALLBACK_BASE + idx * 0x10
        callback_addrs[cb_addr] = idx
        uc.mem_write(cb_addr, BX_LR_ARM)
        entry_bytes = struct.pack("<III", sel, cb_addr, 0x11110000 + idx)
        uc.mem_write(TABLE_ADDR + idx * 0x0C, entry_bytes)

    # Populate g_AsdSequence (0x004E3F4C).
    state_init = struct.pack(
        "<IIiIII",
        TABLE_ADDR,
        0xCAFEBABE,
        scenario.current,
        scenario.initial_requested,
        scenario.initial_buffer,
        scenario.initial_buffer_size,
    )
    uc.mem_write(G_ASD_SEQUENCE_ADDR, state_init)

    if scenario.has_data and scenario.payload:
        uc.mem_write(SRC_DATA_ADDR, scenario.payload)
    uc.mem_write(ALLOC_BUF_ADDR, b"\x55" * ALLOC_BUF_MAX)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        if address in callback_addrs:
            trace.append({"name": "callback", "index": callback_addrs[address]})
            return
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            if r3 > 0:
                uc_inst.mem_write(ALLOC_BUF_ADDR, b"\xAA" * min(r3, ALLOC_BUF_MAX))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ALLOC_BUF_ADDR)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ALLOC_BUF_ADDR})
        elif name == "AsdMem_Copy":
            copied = bytes(uc_inst.mem_read(r1, r2)) if r2 > 0 else b""
            if r2 > 0:
                uc_inst.mem_write(r0, copied)
            trace.append({"name": name, "args": [r0, r1, r2]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    for cb_addr in callback_addrs:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=cb_addr, end=cb_addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.index & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, SRC_DATA_ADDR if scenario.has_data else 0)
    uc.reg_write(A.UC_ARM_REG_R2, len(scenario.payload) & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    state_after = bytes(uc.mem_read(G_ASD_SEQUENCE_ADDR, ASD_SEQUENCE_SIZE))
    buf_len = len(scenario.payload) if scenario.has_data else 0
    alloc_bytes = bytes(uc.mem_read(ALLOC_BUF_ADDR, max(16, buf_len)))

    return {
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "state_bytes": state_after,
        "alloc_bytes": alloc_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["state_bytes"] == b["state_bytes"]
        and a["alloc_bytes"] == b["alloc_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    default_selectors = (1, 1, 0, 1, 1, 0, 1, 1)
    scenarios = [
        Scenario(
            label="selector_zero_early_return",
            index=2,
            selectors=default_selectors,
            current=0,
            initial_requested=7,
            initial_buffer=0x12345678,
            initial_buffer_size=0x40,
            has_data=True,
            payload=b"\xDE\xAD\xBE\xEF" * 4,
        ),
        Scenario(
            label="null_data_clears_buffer_current_zero",
            index=1,
            selectors=default_selectors,
            current=0,
            initial_requested=5,
            initial_buffer=0x20004000,
            initial_buffer_size=0x20,
            has_data=False,
            payload=b"\x00" * 0x20,
        ),
        Scenario(
            label="non_null_data_negative_current",
            index=4,
            selectors=default_selectors,
            current=-1,
            initial_requested=0,
            initial_buffer=0,
            initial_buffer_size=0,
            has_data=True,
            payload=bytes(range(0x20)),
        ),
        Scenario(
            label="non_null_data_active_current",
            index=3,
            selectors=default_selectors,
            current=6,
            initial_requested=1,
            initial_buffer=0,
            initial_buffer_size=0,
            has_data=True,
            payload=b"SMT4SEQ!" * 3,
        ),
    ]
    for idx in range(extra_cases):
        sel_list = [rng.choice((0, 1, 2)) for _ in range(TABLE_COUNT)]
        entry_idx = rng.randrange(TABLE_COUNT)
        has_data = rng.choice((False, True))
        size = rng.randint(1, 64) if has_data else rng.randint(0, 32)
        payload = bytes(rng.randint(0, 255) for _ in range(size))
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                index=entry_idx,
                selectors=tuple(sel_list),
                current=rng.choice((-2, -1, 0, 1, 4, 7)),
                initial_requested=rng.randint(0, 7),
                initial_buffer=rng.choice((0, 0x20003000)),
                initial_buffer_size=rng.randint(0, 64),
                has_data=has_data,
                payload=payload,
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 2,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"Output already exists (use --overwrite): {report_path}")
    output.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(f"pinned image hash mismatch: {actual_sha} != {REFERENCE_SHA256}")

    cand_code, cand_rodata, meta = compile_candidate()
    rng = random.Random(seed)
    scenarios = build_test_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "index": scenario.index,
                "current": scenario.current,
                "has_data": scenario.has_data,
                "size": len(scenario.payload),
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "ignore_selector_zero",
            "if (state->table[index].selector == 0u) {",
            "if (false && state->table[index].selector == 0u) {",
            scenarios[0],
        ),
        (
            "skip_null_buffer_clear",
            "state->buffer = nullptr;",
            "// skip buffer clear",
            scenarios[1],
        ),
        (
            "wrong_current_sign_check",
            "if (state->current >= 0) {",
            "if (state->current > 0) {",
            scenarios[1],
        ),
        (
            "wrong_alloc_flag",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, size, 1u);",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, size, 0u);",
            scenarios[3],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
            controls.append({"name": name, "detected": not states_equal(orig_ref, m_res)})

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": all_passed,
        "direct": {
            "passed": all(x["passed"] for x in direct_results),
            "cases": len(direct_results),
            "results": direct_results,
        },
        "negative_controls": controls,
        "caller": {
            "status": "not_run",
            "reason": "54 callers across crt/engine/script/btl/flow pass (index, data, size) to AsdSequence_func_002c59b8; selector gating, requested/buffer/buffer_size updates, AsdMem_Alloc/AsdMem_Copy args, and conditional current callback dispatch are verified directly.",
        },
        "limitations": [
            "Extern callees (AsdMem_Alloc at 0x002C4B84 and AsdMem_Copy at 0x002C5FF4) and synthetic sequence callbacks are stubbed in Unicorn with deterministic memory/return effects and argument/order tracing.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument(
        "--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT
    )
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=2)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(
        args.image,
        args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
