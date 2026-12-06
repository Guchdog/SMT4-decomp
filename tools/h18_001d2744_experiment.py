#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001d2744 (btlUnit_Init)."""
from __future__ import annotations

import argparse
import hashlib
import json
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang, get_armv6k_flags

SRC = ROOT / "experiments/semantic_equivalence/h18_001d2744_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001d2744-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x001D2744
FUNC_END = 0x001D29C8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 644 bytes (532 B code + 112 B pool/strings)

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000
WORK_ADDR = DATA_ADDR + 0x0000
PARENT_ADDR = DATA_ADDR + 0x0200
HEADER_ALLOC_ADDR = DATA_ADDR + 0x0400
LIST_NODE_0_ADDR = DATA_ADDR + 0x0600
LIST_NODE_1_ADDR = DATA_ADDR + 0x0640
UNIT_OBJ_0_ADDR = DATA_ADDR + 0x1000
UNIT_OBJ_1_ADDR = DATA_ADDR + 0x1200
OLD_HEAD_0_ADDR = DATA_ADDR + 0x1400
OLD_HEAD_1_ADDR = DATA_ADDR + 0x1440
CTX_0_ADDR = DATA_ADDR + 0x1600
CTX_1_ADDR = DATA_ADDR + 0x1640
TASK_CALC_ADDR = DATA_ADDR + 0x1800
TASK_DRAW_ADDR = DATA_ADDR + 0x1840

GLOBAL_439CE0 = 0x00439CE0
GLOBAL_49356C = 0x0049356C

FN_BTL_UNIT_CALC = 0x001B790C
FN_BATTLE_001C0898 = 0x001C0898
FN_UI_001E4C4C = 0x001E4C4C
FN_BATTLE_0020F484 = 0x0020F484
FN_ASD_ALLOC = 0x002C23F8
FN_ENGINE_GET_CTX = 0x002C31D8
FN_CAMP_CREATE_TASK = 0x002C4C00
FN_ENGINE_ALLOC_ALIGN = 0x002C54F0
FN_BATTLE_CREATE_UNIT = 0x0036773C

CALLEE_ADDRS = [
    FN_BATTLE_001C0898,
    FN_ASD_ALLOC,
    FN_ENGINE_GET_CTX,
    FN_CAMP_CREATE_TASK,
    FN_ENGINE_ALLOC_ALIGN,
    FN_BATTLE_CREATE_UNIT,
]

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

CALLEE_VFP_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
    A.UC_ARM_REG_D12,
    A.UC_ARM_REG_D13,
    A.UC_ARM_REG_D14,
    A.UC_ARM_REG_D15,
]
CALLEE_VFP_SENTINELS = [0x3FF0000000000000 + i * 0x0001000100010001 for i in range(8)]

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<NULL>"
    raw = bytes(uc_inst.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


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
    rodata = b"".join(rodata_chunks)

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_name_by_idx(sym_idx: int) -> tuple[str, int, int]:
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

    rel_text = next(
        (s for s in sections if sh_name(s[0]) == ".rel.text"),
        None,
    )
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_name_by_idx(r_sym)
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
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")
    return bytes(mutable), rodata


def compile_candidate(extra_defines: list[str] | None = None) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        if not extra_defines:
            res = compile_tu_armv6k(SRC, obj, repo_root=ROOT)
        else:
            clang = find_clang()
            flags = get_armv6k_flags(ROOT, clang) + [f"-D{d}" for d in extra_defines]
            cmd = [str(clang)] + flags + ["-c", str(SRC), "-o", str(obj)]
            res = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"compile failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(
            obj, "h18_001d2744_candidate", INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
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
    case: dict[str, Any],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    # Map code.bin + globals (.data/.bss up to 0x00500000)
    text_size = max(0x00400000, ((len(image) + 0xFFF) // 0x1000) * 0x1000)
    uc.mem_map(CODE_BASE, text_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(STACK_ADDR, b"\xaa" * STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    work_addr = case.get("work_addr", WORK_ADDR)
    parent_addr = case.get("parent_addr", PARENT_ADDR)
    uc.mem_write(work_addr, b"\x55" * 0x40)
    uc.mem_write(work_addr, struct.pack("<I", parent_addr))
    if "init_work_34" in case:
        uc.mem_write(work_addr + 0x34, struct.pack("<I", case["init_work_34"]))

    if "init_439ce4" in case:
        uc.mem_write(GLOBAL_439CE0 + 4, struct.pack("<I", case["init_439ce4"]))
    if "init_49356c" in case:
        uc.mem_write(GLOBAL_49356C, case["init_49356c"])

    # Pre-seed unit_obj old_head pointers (+0x14C) and state bytes (+0x148..+0x14A)
    old_heads = case.get("old_heads", [0, 0])
    for idx, (unit_addr, old_head) in enumerate(
        [(UNIT_OBJ_0_ADDR, old_heads[0]), (UNIT_OBJ_1_ADDR, old_heads[1])]
    ):
        uc.mem_write(unit_addr, b"\x77" * 0x160)
        uc.mem_write(unit_addr + 0x148, b"\xee\xee\xee\xee")
        uc.mem_write(unit_addr + 0x14C, struct.pack("<I", old_head))
        if old_head != 0:
            uc.mem_write(old_head, struct.pack("<4I", 0xDEADBEEF, 0x11223344, 0, 0))

    uc.mem_write(HEADER_ALLOC_ADDR, b"\x33" * 0x14)
    uc.mem_write(LIST_NODE_0_ADDR, b"\x44" * 0x0C)
    uc.mem_write(LIST_NODE_1_ADDR, b"\x44" * 0x0C)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_BYTES)

    call_log: list[dict[str, Any]] = []
    state = {"task_idx": 0, "node_idx": 0, "ctx_idx": 0, "unit_idx": 0}
    task_returns = case.get("task_returns", [TASK_CALC_ADDR, TASK_DRAW_ADDR])
    header_return = case.get("header_return", HEADER_ALLOC_ADDR)
    node_returns = case.get("node_returns", [LIST_NODE_0_ADDR, LIST_NODE_1_ADDR])
    ctx_returns = case.get("ctx_returns", [CTX_0_ADDR, CTX_1_ADDR])
    unit_returns = [UNIT_OBJ_0_ADDR, UNIT_OBJ_1_ADDR]

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)

        if address == FN_CAMP_CREATE_TASK:
            s0, s1, s2, s3 = struct.unpack_from("<4I", bytes(uc_inst.mem_read(sp, 16)))
            call_log.append(
                {
                    "addr": f"0x{address:08x}",
                    "name": read_cstr(uc_inst, r0),
                    "tag": r1,
                    "unk2": r2,
                    "unk3": r3,
                    "calc_fn": s0,
                    "dtor_fn": s1,
                    "work": s2,
                    "parent": s3,
                }
            )
            ret = task_returns[state["task_idx"]]
            state["task_idx"] += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif address == FN_ASD_ALLOC:
            call_log.append({"addr": f"0x{address:08x}", "size": r0})
            uc_inst.reg_write(A.UC_ARM_REG_R0, header_return)
        elif address == FN_ENGINE_ALLOC_ALIGN:
            s0 = struct.unpack_from("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            call_log.append(
                {
                    "addr": f"0x{address:08x}",
                    "arg0": r0,
                    "arg1": r1,
                    "arg2": r2,
                    "size": r3,
                    "priority": s0,
                }
            )
            ret = node_returns[state["node_idx"]]
            state["node_idx"] += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif address == FN_ENGINE_GET_CTX:
            call_log.append({"addr": f"0x{address:08x}"})
            ret = ctx_returns[state["ctx_idx"]]
            state["ctx_idx"] += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif address == FN_BATTLE_CREATE_UNIT:
            desc_raw = bytes(uc_inst.mem_read(r0, 0x18))
            u0, u1, u4, u8, uc_val, u10, u11, u12, u14 = struct.unpack_from(
                "<BB2xIII3BxI", desc_raw
            )
            call_log.append(
                {
                    "addr": f"0x{address:08x}",
                    "desc_fields": [u0, u1, u4, u8, uc_val, u10, u11, u12, u14],
                    "ctx": r1,
                }
            )
            ret = unit_returns[state["unit_idx"]]
            state["unit_idx"] += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif address == FN_BATTLE_001C0898:
            call_log.append({"addr": f"0x{address:08x}", "unit_obj": r0, "arg1": r1})

    for addr in CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=addr, end=addr)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, work_addr)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)

    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    regs_after = [uc.reg_read(r) for r in CALLEE_REGS]
    vfp_after = [uc.reg_read(r) for r in CALLEE_VFP_REGS]
    abi_ok = (
        sp_after == SP_INIT
        and regs_after == CALLEE_SENTINELS
        and vfp_after == CALLEE_VFP_SENTINELS
    )

    mem_snap = {
        "work": bytes(uc.mem_read(work_addr, 0x40)).hex(),
        "g439ce4": bytes(uc.mem_read(GLOBAL_439CE0 + 4, 4)).hex(),
        "g49356c": bytes(uc.mem_read(GLOBAL_49356C, 0x10)).hex(),
        "header": bytes(uc.mem_read(HEADER_ALLOC_ADDR, 0x14)).hex(),
        "list_node_0": bytes(uc.mem_read(LIST_NODE_0_ADDR, 0x0C)).hex(),
        "list_node_1": bytes(uc.mem_read(LIST_NODE_1_ADDR, 0x0C)).hex(),
        "unit_0": bytes(uc.mem_read(UNIT_OBJ_0_ADDR, 0x160)).hex(),
        "unit_1": bytes(uc.mem_read(UNIT_OBJ_1_ADDR, 0x160)).hex(),
        "old_head_0": bytes(uc.mem_read(OLD_HEAD_0_ADDR, 0x10)).hex(),
        "old_head_1": bytes(uc.mem_read(OLD_HEAD_1_ADDR, 0x10)).hex(),
    }

    return {
        "abi_ok": abi_ok,
        "call_log": call_log,
        "mem": mem_snap,
    }


def build_cases() -> list[dict[str, Any]]:
    return [
        {
            "name": "default_clean_units",
            "old_heads": [0, 0],
        },
        {
            "name": "existing_old_heads_unlinked",
            "old_heads": [OLD_HEAD_0_ADDR, OLD_HEAD_1_ADDR],
        },
        {
            "name": "null_header_alloc",
            "header_return": 0,
            "old_heads": [0, 0],
        },
        {
            "name": "distinct_work_parent_ctx_tasks",
            "work_addr": DATA_ADDR + 0x0080,
            "parent_addr": DATA_ADDR + 0x0280,
            "task_returns": [DATA_ADDR + 0x1900, DATA_ADDR + 0x1940],
            "ctx_returns": [DATA_ADDR + 0x1680, DATA_ADDR + 0x16C0],
            "old_heads": [OLD_HEAD_0_ADDR, 0],
        },
        {
            "name": "prepopulated_work_and_globals",
            "init_work_34": 0xCAFEBABE,
            "init_439ce4": 0xDEADC0DE,
            "init_49356c": struct.pack("<4I", 1, 2, 3, 4),
            "old_heads": [0, OLD_HEAD_1_ADDR],
        },
    ]


def run_differential(
    image: bytes, cand_code: bytes, cand_rodata: bytes, cases: list[dict[str, Any]]
) -> tuple[list[dict[str, Any]], list[str]]:
    results: list[dict[str, Any]] = []
    failures: list[str] = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)

        calls_match = orig["call_log"] == cand["call_log"]
        mem_match = orig["mem"] == cand["mem"]
        abi_ok = orig["abi_ok"] and cand["abi_ok"]
        passed = calls_match and mem_match and abi_ok
        if not passed:
            failures.append(case["name"])

        results.append(
            {
                "name": case["name"],
                "pass": passed,
                "abi_ok": abi_ok,
                "calls_match": calls_match,
                "mem_match": mem_match,
                "call_count": len(cand["call_log"]),
            }
        )
    return results, failures


def run_negative_controls(image: bytes, cases: list[dict[str, Any]]) -> dict[str, bool]:
    mutants = {
        "mutant_skip_drawup_task_detected": ["MUTANT_SKIP_DRAWUP_TASK"],
        "mutant_wrong_unit_type_tag_detected": ["MUTANT_WRONG_UNIT_TYPE_TAG"],
        "mutant_swap_list_node_vtables_detected": ["MUTANT_SWAP_LIST_NODE_VTABLES"],
    }
    controls: dict[str, bool] = {}
    for key, defines in mutants.items():
        m_code, m_rodata, _ = compile_candidate(defines)
        _, m_failures = run_differential(image, m_code, m_rodata, cases)
        controls[key] = len(m_failures) > 0
    return controls


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output",
        "--output-dir",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential.json and summary artifacts",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite output directory if it already exists",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    out_dir: Path = args.output_dir
    if out_dir.exists():
        if not args.overwrite:
            print(f"error: output directory already exists: {out_dir}", file=sys.stderr)
            return 2
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    image = BIN.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    cases = build_cases()
    results, failures = run_differential(image, cand_code, cand_rodata, cases)
    negative_controls = run_negative_controls(image, cases)

    all_controls_detected = all(negative_controls.values())
    passed = len(failures) == 0 and all_controls_detected

    report = {
        "target_address": f"0x{FUNC_ADDR:08x}",
        "target_name": "btlUnit_Init",
        "original_size_bytes": ORIG_SIZE,
        "original_code_size_bytes": 532,
        **meta,
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": negative_controls,
        "passed": passed,
    }

    (out_dir / "differential.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
    print(
        f"btlUnit_Init differential: {len(results) - len(failures)}/{len(results)} cases passed, "
        f"candidate_size={meta['candidate_size_bytes']} B, "
        f"negative_controls={negative_controls}"
    )
    return 0 if passed else 1


if __name__ == "__main__":
    raise SystemExit(main())
