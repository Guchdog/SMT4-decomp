#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c1df4 (AsdSoundSystem_func_002c1df4)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002c1df4_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c1df4/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002C1DF4
FUNC_END = 0x002C1F28
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 308 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

SOUND_SYS_ADDR = 0x004E1F68
SOUND_SYS_SIZE = 0x1210
SLOTS_OFF = 0x04BC
SLOT_STRIDE = 0x50
HANDLE_OFF = 0x10

ARM_CALLEE_NAMES = {
    0x002C54F0: "alloc_002c54f0",
    0x00121A98: "init_buf_00121a98",
    0x00121B50: "finalize_00121b50",
}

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9, A.UC_ARM_REG_D10, A.UC_ARM_REG_D11]
VFP_CALLEE_SENTINELS = [
    0x1122334455667788,
    0x99AABBCCDDEEFF00,
    0x0F1E2D3C4B5A6978,
    0x87654321FEDCBA98,
]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    slot_idx: int
    alloc_size: int
    handles: tuple[int, int, int, int]
    alloc_ret: int = 0x20004000
    init_sets_handle: int = 0
    finalize_ret: int = 0xCAFEBABE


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
            if r_type in (2, 38):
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
    source: Path = SOURCE, symbol: str = "h18_002c1df4_candidate"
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
    image: bytes, cand_code: bytes | None, rodata: bytes, scenario: Scenario
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    map_end = max(MIN_CODE_MAP_END, CODE_BASE + ((len(image) + 0xFFF) & ~0xFFF))
    uc.mem_map(CODE_BASE, map_end - CODE_BASE)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE)

    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        entry = INJECT_ADDR
    else:
        entry = FUNC_ADDR

    sys_buf = bytearray(SOUND_SYS_SIZE)
    for i, h in enumerate(scenario.handles):
        struct.pack_into("<I", sys_buf, SLOTS_OFF + i * SLOT_STRIDE + HANDLE_OFF, h & 0xFFFFFFFF)
    uc.mem_write(SOUND_SYS_ADDR, bytes(sys_buf))

    trace: list[dict[str, Any]] = []

    def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        name = ARM_CALLEE_NAMES.get(addr)
        if name is None:
            return
        if name == "alloc_002c54f0":
            sp = u.reg_read(A.UC_ARM_REG_SP)
            stack_arg = struct.unpack("<I", bytes(u.mem_read(sp, 4)))[0]
            trace.append(
                {
                    "fn": name,
                    "a0": u.reg_read(A.UC_ARM_REG_R0),
                    "a1": u.reg_read(A.UC_ARM_REG_R1),
                    "a2": u.reg_read(A.UC_ARM_REG_R2),
                    "a3": u.reg_read(A.UC_ARM_REG_R3),
                    "stack0": stack_arg,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, scenario.alloc_ret & 0xFFFFFFFF)
        elif name == "init_buf_00121a98":
            slot_ptr = u.reg_read(A.UC_ARM_REG_R0)
            mem_ptr = u.reg_read(A.UC_ARM_REG_R1)
            size = u.reg_read(A.UC_ARM_REG_R2)
            trace.append({"fn": name, "slot": slot_ptr, "mem": mem_ptr, "size": size})
            if scenario.init_sets_handle != 0:
                u.mem_write(slot_ptr + HANDLE_OFF, struct.pack("<I", scenario.init_sets_handle))
        elif name == "finalize_00121b50":
            slot_ptr = u.reg_read(A.UC_ARM_REG_R0)
            trace.append({"fn": name, "slot": slot_ptr})
            u.reg_write(A.UC_ARM_REG_R0, scenario.finalize_ret & 0xFFFFFFFF)

    hook = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.slot_idx & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.alloc_size & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    try:
        uc.emu_start(entry, RETURN_ADDR, count=10000)
    finally:
        uc.hook_del(hook)

    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS
        and [uc.reg_read(r) for r in VFP_CALLEE_REGS] == VFP_CALLEE_SENTINELS
    )

    out_sys = bytes(uc.mem_read(SOUND_SYS_ADDR, SOUND_SYS_SIZE))
    return {
        "ret": uc.reg_read(A.UC_ARM_REG_R0),
        "abi_ok": abi_ok,
        "sys_sha256": hashlib.sha256(out_sys).hexdigest(),
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return a["ret"] == b["ret"] and a["sys_sha256"] == b["sys_sha256"] and a["trace"] == b["trace"]


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario("oob_slot_4_reject", slot_idx=4, alloc_size=0x2000, handles=(0, 0, 0, 0)),
        Scenario(
            "occupied_slot_1_reject", slot_idx=1, alloc_size=0x2000, handles=(0, 0x1111, 0, 0)
        ),
        Scenario(
            "alloc_slot_0_no_active",
            slot_idx=0,
            alloc_size=0x4000,
            handles=(0, 0, 0, 0),
            init_sets_handle=0,
        ),
        Scenario(
            "alloc_slot_2_selects_slot_1",
            slot_idx=2,
            alloc_size=0x8000,
            handles=(0, 0x2222, 0, 0x4444),
            init_sets_handle=0x3333,
        ),
        Scenario(
            "alloc_slot_3_selects_self",
            slot_idx=3,
            alloc_size=0x1000,
            handles=(0, 0, 0, 0),
            init_sets_handle=0x5555,
        ),
    ]
    rng = random.Random(seed)
    for i in range(random_cases):
        handles = tuple(0 if rng.random() < 0.6 else rng.getrandbits(32) for _ in range(4))
        scenarios.append(
            Scenario(
                label=f"rand_{i:02d}",
                slot_idx=rng.choice([0, 1, 2, 3, 4, 0xFFFFFFFF]),
                alloc_size=rng.randint(0x100, 0x10000),
                handles=handles,  # type: ignore[arg-type]
                alloc_ret=rng.getrandbits(32),
                init_sets_handle=rng.choice([0, rng.getrandbits(32)]),
                finalize_ret=rng.getrandbits(32),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 6,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"missing image: {image_path}")
    image = image_path.read_bytes()
    sha = hashlib.sha256(image).hexdigest()
    if sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {sha} != {REFERENCE_SHA256}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"output already exists: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    cand_code, rodata, meta = compile_candidate(SOURCE)
    scenarios = build_scenarios(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for s in scenarios:
        orig_res = execute_case(image, None, b"", s)
        cand_res = execute_case(image, cand_code, rodata, s)
        parity_ok = states_equal(orig_res, cand_res)
        abi_ok = orig_res["abi_ok"] and cand_res["abi_ok"]
        entry: dict[str, Any] = {
            "label": s.label,
            "passed": parity_ok and abi_ok,
            "abi_ok": abi_ok,
            "parity_ok": parity_ok,
            "calls": len(orig_res["trace"]),
        }
        if not entry["passed"]:
            entry["orig"] = orig_res
            entry["cand"] = cand_res
        direct_results.append(entry)

    source_text = SOURCE.read_text(encoding="utf-8")
    by_label = {s.label: s for s in scenarios}
    mutants = [
        (
            "wrong_slot_count_3",
            "if (slot_idx >= kSlotCount) {",
            "if (slot_idx >= 3u) {",
            by_label["alloc_slot_3_selects_self"],
        ),
        (
            "wrong_field_48_const",
            "slot->field_48 = 0x40u;",
            "slot->field_48 = 0x20u;",
            by_label["alloc_slot_0_no_active"],
        ),
        (
            "skip_occupied_guard",
            "if (slot->handle != 0u) {\n        return 0u;\n    }",
            "/* no occupied check */",
            by_label["occupied_slot_1_reject"],
        ),
        (
            "wrong_alloc_stack_arg",
            "0x10000u, 0x100u, 0u, alloc_size, 1u",
            "0x10000u, 0x100u, 0u, alloc_size, 0u",
            by_label["alloc_slot_0_no_active"],
        ),
        (
            "no_break_picks_last_active",
            "            break;\n        }",
            "        }",
            by_label["alloc_slot_2_selects_slot_1"],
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
            "reason": "Direct differential harness covers bounds/occupied guards, 5-arg register+stack alloc, slot init/finalize, active-slot first-match selection, and callee-saved ABI.",
        },
        "limitations": [
            "All 3 direct callees (0x002C54F0, 0x00121A98, 0x00121B50) are stubbed with full register/stack tracing.",
            "Original binary contains unreachable i==-1 / i>=4 checks from an inlined active-slot helper; omitted cleanly since loop runs i in 0..3.",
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
    parser.add_argument("--cases", type=int, default=6)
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
                "address": result["address"],
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "direct_cases": result["direct"]["cases"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
