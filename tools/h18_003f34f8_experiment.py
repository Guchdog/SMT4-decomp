#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003f34f8 (Ui_BattleMessageWindow)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003f34f8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003f34f8-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x003F34F8
FUNC_END = 0x003F36B0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 440 bytes

G_FLAG_ADDR = 0x0044E660
G_BLOCK_ADDR = 0x004D431C
G_BLOCK_SIZE = 0xD4  # 0x004D431C..0x004D43F0 (3 x 0x3C objs + 0x004D43D0 + 0x004D43E0)

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

UI_VEC_CTOR = 0x002C5F58
UI_INIT_SUBOBJ = 0x002C3B00
UI_INIT_MSGBUF = 0x002A4E50
ENGINE_AEABI_ATEXIT = 0x00225E4C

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x99AABBCCDDEEFF00]

CALLEE_NAMES = {
    UI_VEC_CTOR: "ui_func_002c5f58",
    UI_INIT_SUBOBJ: "ui_func_002c3b00",
    UI_INIT_MSGBUF: "ui_func_002a4e50",
    ENGINE_AEABI_ATEXIT: "engine_func_00225e4c",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass(frozen=True)
class Scenario:
    label: str
    arg0: int
    arg1: int
    init_flag: bytes
    init_block: bytes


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
    source: Path = SOURCE, symbol: str = "h18_003f34f8_candidate"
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

    uc.mem_write(G_FLAG_ADDR, scenario.init_flag)
    uc.mem_write(G_BLOCK_ADDR, scenario.init_block)

    uc.mem_write(UI_VEC_CTOR, BX_LR_THUMB)
    uc.mem_write(UI_INIT_SUBOBJ, BX_LR_ARM)
    uc.mem_write(UI_INIT_MSGBUF, BX_LR_ARM)
    uc.mem_write(ENGINE_AEABI_ATEXIT, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES.get(address)
        if name is None:
            return
        call_seq = len(trace)
        cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
        thumb_mode = (cpsr >> 5) & 1
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        entry: dict[str, Any] = {
            "name": name,
            "addr": address,
            "thumb_mode": thumb_mode,
        }
        if address == UI_VEC_CTOR:
            entry["args"] = [r0, r1, r2, r3]
            uc_inst.mem_write(r0, struct.pack("<I", 0x5F580000 | call_seq))
        elif address == UI_INIT_SUBOBJ:
            entry["args"] = [r0]
            uc_inst.mem_write(r0, struct.pack("<I", 0x3B000000 | call_seq))
        elif address == UI_INIT_MSGBUF:
            sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
            stack_args = list(struct.unpack("<II", uc_inst.mem_read(sp, 8)))
            entry["args"] = [r0, r1, r2, r3] + stack_args
            entry["pre_obj_bytes"] = bytes(uc_inst.mem_read(r0, 0x3C))
            uc_inst.mem_write(r0 + 0x28, struct.pack("<I", 0x4E500000 | call_seq))
        elif address == ENGINE_AEABI_ATEXIT:
            entry["args"] = [r0, r1, r2]
        trace.append(entry)

    uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, None, UI_VEC_CTOR, UI_VEC_CTOR + 1)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, None, UI_INIT_SUBOBJ, UI_INIT_SUBOBJ + 3)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, None, UI_INIT_MSGBUF, UI_INIT_MSGBUF + 3)
    uc.hook_add(
        unicorn.UC_HOOK_CODE, on_callee, None, ENGINE_AEABI_ATEXIT, ENGINE_AEABI_ATEXIT + 3
    )

    uc.reg_write(A.UC_ARM_REG_R0, scenario.arg0)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.arg1)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    start_addr = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(start_addr, RETURN_ADDR, timeout=5_000_000, count=20000)

    return {
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "d8_d9": [uc.reg_read(reg) for reg in VFP_CALLEE_REGS],
        "flag_bytes": bytes(uc.mem_read(G_FLAG_ADDR, 4)),
        "block_bytes": bytes(uc.mem_read(G_BLOCK_ADDR, G_BLOCK_SIZE)),
        "trace": trace,
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["flag_bytes"] == cand["flag_bytes"]
        and orig["block_bytes"] == cand["block_bytes"]
        and orig["trace"] == cand["trace"]
    )


def build_test_scenarios(rng: random.Random, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="zero_mem_default",
            arg0=0,
            arg1=0,
            init_flag=b"\x00" * 4,
            init_block=b"\x00" * G_BLOCK_SIZE,
        ),
        Scenario(
            label="dirty_mem_ignored_args",
            arg0=0x12345678,
            arg1=0x9ABCDEF0,
            init_flag=b"\xAA" * 4,
            init_block=b"\xAA" * G_BLOCK_SIZE,
        ),
        Scenario(
            label="ff_mem_sentinel",
            arg0=0xFFFFFFFF,
            arg1=0xDEADBEEF,
            init_flag=b"\xFF" * 4,
            init_block=b"\xFF" * G_BLOCK_SIZE,
        ),
    ]
    for idx in range(random_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                arg0=rng.getrandbits(32),
                arg1=rng.getrandbits(32),
                init_flag=bytes(rng.getrandbits(8) for _ in range(4)),
                init_block=bytes(rng.getrandbits(8) for _ in range(G_BLOCK_SIZE)),
            )
        )
    return scenarios


def check_layout(res: dict[str, Any]) -> bool:
    trace = res["trace"]
    if len(trace) != 9:
        return False
    expected_names = [
        "ui_func_002c5f58",
        "ui_func_002c3b00",
        "ui_func_002a4e50",
        "ui_func_002c3b00",
        "ui_func_002a4e50",
        "ui_func_002c3b00",
        "ui_func_002a4e50",
        "ui_func_002c3b00",
        "engine_func_00225e4c",
    ]
    if [entry["name"] for entry in trace] != expected_names:
        return False
    if trace[0]["thumb_mode"] != 1:
        return False
    if any(entry["thumb_mode"] != 0 for entry in trace[1:]):
        return False
    for idx in (2, 4, 6):
        obj_bytes = trace[idx]["pre_obj_bytes"]
        vtable = struct.unpack_from("<I", obj_bytes, 0x00)[0]
        field_38 = struct.unpack_from("<i", obj_bytes, 0x38)[0]
        if vtable != 0x00420B9C or field_38 != -1:
            return False
    return True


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
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        layout_ok = check_layout(orig) and check_layout(cand)
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "arg0": scenario.arg0,
                "arg1": scenario.arg1,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_vec_ctor_count",
            "0x10u,\n        0x20u);",
            "0x10u,\n        0x10u);",
            scenarios[1],
        ),
        (
            "wrong_vtable",
            "constexpr u32 kVtableAddr = 0x00420B9Cu;",
            "constexpr u32 kVtableAddr = 0x00420BA0u;",
            scenarios[1],
        ),
        (
            "wrong_obj2_count",
            "kBuf2Addr,\n        0x100u);",
            "kBuf2Addr,\n        0x80u);",
            scenarios[1],
        ),
        (
            "wrong_obj3_stride",
            "kBuf3Addr,\n        0x80u);",
            "kBuf3Addr,\n        0x100u);",
            scenarios[1],
        ),
        (
            "wrong_field_38_sentinel",
            "obj->field_38 = -1;",
            "obj->field_38 = 0;",
            scenarios[1],
        ),
        (
            "wrong_atexit_dtor",
            "constexpr u32 kDtorAddr = 0x0014DBD0u;",
            "constexpr u32 kDtorAddr = 0x0014DBD4u;",
            scenarios[1],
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
            "reason": "Static initializer in .init_array with 0 direct callers in .text; ignores r0/r1 and initializes global battle message buffers.",
        },
        "limitations": [
            "All four extern callees (ui_func_002c5f58 at 0x002C5F58 [Thumb], ui_func_002c3b00 at 0x002C3B00 [ARM], ui_func_002a4e50 at 0x002A4E50 [ARM], and engine_func_00225e4c at 0x00225E4C [ARM]) are stubbed at their code.bin VAs with Thumb/ARM mode verification, deterministic memory markers, and argument/snapshot tracing.",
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
