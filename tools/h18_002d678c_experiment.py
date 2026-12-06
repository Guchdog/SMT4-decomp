#!/usr/bin/env python3
"""Offline ARMv6K Unicorn differential validation for 0x002D678C CampCecEdit_func_002d678c."""

from __future__ import annotations

import argparse
from dataclasses import dataclass
import json
from pathlib import Path
import struct
import subprocess
import sys
from typing import Any

import unicorn
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_R4,
    UC_ARM_REG_R5,
    UC_ARM_REG_R6,
    UC_ARM_REG_R7,
    UC_ARM_REG_R8,
    UC_ARM_REG_R9,
    UC_ARM_REG_R10,
    UC_ARM_REG_R11,
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
    UC_CPU_ARM_11MPCORE,
)

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang
from tools.semantic_experiment_support import load_pinned_reference

CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
LEDGER_PATH = ROOT / "config/functions.csv"
SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_002d678c_candidate.cpp"

ORIG_ADDR = 0x002D678C
ORIG_SIZE = 1356
CAND_BASE = 0x00600000
CAND_MAP_SIZE = 0x00020000

G_CEC_EDIT_WORK_ADDR = 0x0043DAD0
CEC_EDIT_WORK_SIZE = 0x160

TARGET_SYMBOLS: dict[str, int] = {
    "AsdMem_Alloc": 0x002C4B84,
    "AsdMem_Zero": 0x002C4B30,
    "AsdTask_CreateCalc": 0x002C5978,
    "AsdTask_CreateDraw": 0x002C4C00,
    "AsdText_CreateDefault": 0x002BDA1C,
    "AsdText_SetAlpha": 0x002BDA10,
    "AsdText_SetColorAndScale": 0x002BDA00,
    "AsdWork_Zero": 0x002C3B48,
    "CampCecDraw_CreateListBlock": 0x0031B9AC,
    "CampCecDraw_CreateTextBlock": 0x00309DB8,
    "CampCecDraw_SetEntryText": 0x0026F474,
    "CampCecDraw_SetTextRow": 0x0026F174,
    "CampCecFieldMenu_Init": 0x0026F084,
    "CampCecFieldMenu_Reset": 0x0026F018,
    "CampCec_EntryTestFlag": 0x0029EE4C,
    "CampCec_GetFieldMenu": 0x002B66EC,
    "CampCec_GetMenuRoot": 0x0025487C,
    "CampCec_GetPanelBase": 0x0024ABFC,
    "CampCec_GetSaveEntry": 0x002A89E4,
    "CampCec_GetSaveHeader": 0x002A8A08,
    "ScriptVm_LoadTable": 0x00297704,
    "Sound_PlaySE": 0x002B8B78,
    "_ZN4smt44camp13g_CecEditWorkE": G_CEC_EDIT_WORK_ADDR,
    "_ZN4smt44camp16CampCecEdit_CalcEPv": 0x001C0DFC,
    "_ZN4smt44camp18CampCecEdit_DrawUpEPv": 0x001C0D9C,
    "_ZN4smt44camp20CampCecEdit_DrawBaseEPv": 0x001EBCCC,
    "_ZN4smt44camp20CampCecEdit_DrawDownEPv": 0x00210D3C,
}

CALLEE_NAMES: dict[int, str] = {
    0x002C4B84: "AsdMem_Alloc",
    0x002C4B30: "AsdMem_Zero",
    0x002C5978: "AsdTask_CreateCalc",
    0x002C4C00: "AsdTask_CreateDraw",
    0x002BDA1C: "AsdText_CreateDefault",
    0x002BDA10: "AsdText_SetAlpha",
    0x002BDA00: "AsdText_SetColorAndScale",
    0x002C3B48: "AsdWork_Zero",
    0x0031B9AC: "CampCecDraw_CreateListBlock",
    0x00309DB8: "CampCecDraw_CreateTextBlock",
    0x0026F474: "CampCecDraw_SetEntryText",
    0x0026F174: "CampCecDraw_SetTextRow",
    0x0026F084: "CampCecFieldMenu_Init",
    0x0026F018: "CampCecFieldMenu_Reset",
    0x0029EE4C: "CampCec_EntryTestFlag",
    0x002B66EC: "CampCec_GetFieldMenu",
    0x0025487C: "CampCec_GetMenuRoot",
    0x0024ABFC: "CampCec_GetPanelBase",
    0x002A89E4: "CampCec_GetSaveEntry",
    0x002A8A08: "CampCec_GetSaveHeader",
    0x00297704: "ScriptVm_LoadTable",
    0x002B8B78: "Sound_PlaySE",
}

CALLEE_SENTINELS = {
    "r4": 0x44440004,
    "r5": 0x55550005,
    "r6": 0x66660006,
    "r7": 0x77770007,
    "r8": 0x88880008,
    "r9": 0x99990009,
    "r10": 0xAAAA000A,
    "r11": 0xBBBB000B,
}

REG_MAP = {
    "r4": UC_ARM_REG_R4,
    "r5": UC_ARM_REG_R5,
    "r6": UC_ARM_REG_R6,
    "r7": UC_ARM_REG_R7,
    "r8": UC_ARM_REG_R8,
    "r9": UC_ARM_REG_R9,
    "r10": UC_ARM_REG_R10,
    "r11": UC_ARM_REG_R11,
}


@dataclass(frozen=True)
class LinkedCandidate:
    segments: tuple[tuple[int, bytes], ...]
    symbols: dict[str, int]
    function_sizes: dict[str, int]


def _find_lld() -> Path:
    clang = find_clang()
    lld = clang.parent / ("ld.lld.exe" if clang.suffix.lower() == ".exe" else "ld.lld")
    if lld.is_file():
        return lld
    raise FileNotFoundError(f"ld.lld not found next to clang++ at {lld}")


def _parse_elf32(elf_bytes: bytes) -> tuple[tuple[tuple[int, bytes], ...], dict[str, int]]:
    if len(elf_bytes) < 52 or elf_bytes[:4] != b"\x7fELF":
        raise ValueError("Invalid ELF32 image")

    e_phoff, e_shoff = struct.unpack_from("<II", elf_bytes, 28)
    e_phentsize, e_phnum, e_shentsize, e_shnum, e_shstrndx = struct.unpack_from(
        "<HHHHH", elf_bytes, 42
    )

    segments: list[tuple[int, bytes]] = []
    for idx in range(e_phnum):
        off = e_phoff + idx * e_phentsize
        p_type, p_offset, p_vaddr, _p_paddr, p_filesz, p_memsz, _flags, _align = struct.unpack_from(
            "<IIIIIIII", elf_bytes, off
        )
        if p_type == 1 and p_memsz > 0:  # PT_LOAD
            data = elf_bytes[p_offset : p_offset + p_filesz]
            if p_memsz > len(data):
                data = data + b"\x00" * (p_memsz - len(data))
            segments.append((p_vaddr, data))

    sh_headers = [
        struct.unpack_from("<IIIIIIIIII", elf_bytes, e_shoff + idx * e_shentsize)
        for idx in range(e_shnum)
    ]
    symbols: dict[str, int] = {}
    for sh_name, sh_type, _flags, _addr, sh_offset, sh_size, sh_link, _info, _align, sh_entsize in sh_headers:
        if sh_type == 2 and sh_entsize >= 16:  # SHT_SYMTAB
            strtab_hdr = sh_headers[sh_link]
            strtab = elf_bytes[strtab_hdr[4] : strtab_hdr[4] + strtab_hdr[5]]
            for sym_off in range(sh_offset, sh_offset + sh_size, sh_entsize):
                st_name, st_value, _st_size, _st_info, _st_other, _st_shndx = struct.unpack_from(
                    "<IIIBBH", elf_bytes, sym_off
                )
                if st_name:
                    end = strtab.find(b"\x00", st_name)
                    name = strtab[st_name:end].decode("utf-8", errors="replace")
                    symbols[name] = st_value

    return tuple(segments), symbols


def build_candidate(out_dir: Path) -> LinkedCandidate:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj_path = out_dir / "h18_002d678c_candidate.o"
    elf_path = out_dir / "h18_002d678c_candidate.elf"

    compile_res = compile_tu_armv6k(SRC_PATH, obj_path, ROOT)
    if compile_res.returncode != 0:
        raise RuntimeError(f"Compilation failed:\n{compile_res.stderr}")

    extracted = extract_elf_functions_detailed(obj_path)
    function_sizes = {name: len(code) for name, (code, _relocs) in extracted.items()}

    lld = _find_lld()
    link_cmd = [
        str(lld),
        "-m",
        "armelf_linux_eabi",
        f"--Ttext=0x{CAND_BASE:08X}",
        f"--image-base=0x{CAND_BASE:08X}",
        "-e",
        "h18_002d678c_candidate",
    ]
    for sym, addr in sorted(TARGET_SYMBOLS.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes)


def _read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(0)
    if nul >= 0:
        raw = raw[:nul]
    return raw.decode("ascii", errors="replace")


def run_simulation(
    image: bytes,
    candidate: LinkedCandidate,
    entry_addr: int,
    arg: int,
    cec_slots: list[tuple[int, int]],
    preallocated_work: bool = False,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(UC_CPU_ARM_11MPCORE)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    # Map code.bin at 0x00100000 (covers .text and .data/.bss including 0x0043DAD0).
    uc.mem_map(0x00100000, 0x00480000, unicorn.UC_PROT_ALL)
    uc.mem_write(0x00100000, image)

    # Map candidate ELF segments.
    uc.mem_map(CAND_BASE, CAND_MAP_SIZE, unicorn.UC_PROT_ALL)
    for vaddr, seg_bytes in candidate.segments:
        uc.mem_write(vaddr, seg_bytes)

    # Map stack.
    stack_base = 0x0FFF0000
    sp_init = stack_base + 0x8000
    uc.mem_map(stack_base, 0x10000, unicorn.UC_PROT_ALL)

    # Map mock heap / save / UI regions.
    uc.mem_map(0x08000000, 0x00500000, unicorn.UC_PROT_ALL)
    work_alloc_addr = 0x08001000
    save_header_addr = 0x08400000
    save_entries_base = 0x08410000

    # Seed g_CecEditWork and dirty memory inside work_alloc_addr so zeroing is observable.
    uc.mem_write(work_alloc_addr, b"\xA5" * CEC_EDIT_WORK_SIZE)
    if preallocated_work:
        uc.mem_write(G_CEC_EDIT_WORK_ADDR, struct.pack("<I", work_alloc_addr))
    else:
        uc.mem_write(G_CEC_EDIT_WORK_ADDR, struct.pack("<I", 0))

    # Populate 0x18 CEC slot indices at save_header + 0x90F0 and entry flags at entry + 0x44.
    assert len(cec_slots) == 0x18
    for idx, (slot_val, entry_flags) in enumerate(cec_slots):
        uc.mem_write(save_header_addr + 0x90F0 + idx, struct.pack("<b", slot_val))
        if slot_val >= 0:
            entry_addr_i = save_entries_base + slot_val * 0x100
            uc.mem_write(entry_addr_i + 0x44, struct.pack("<H", entry_flags))

    # Original calls 0x002C3B44 (4-byte nop falling through to 0x002C3B48).
    uc.mem_write(0x002C3B44, struct.pack("<I", 0xE1A00000))
    for addr in CALLEE_NAMES:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))  # bx lr

    call_log: list[dict[str, Any]] = []
    state = {"task_seq": 0, "table_seq": 0}

    def hook_callee(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES[address]
        r0 = _uc.reg_read(UC_ARM_REG_R0)
        r1 = _uc.reg_read(UC_ARM_REG_R1)
        r2 = _uc.reg_read(UC_ARM_REG_R2)
        r3 = _uc.reg_read(UC_ARM_REG_R3)
        sp = _uc.reg_read(UC_ARM_REG_SP)

        entry: dict[str, Any] = {"name": name}
        if name == "AsdMem_Alloc":
            entry["args"] = [r0, r1, r2, r3, struct.unpack("<I", _uc.mem_read(sp, 4))[0]]
            _uc.reg_write(UC_ARM_REG_R0, work_alloc_addr)
        elif name in ("AsdMem_Zero", "AsdWork_Zero"):
            entry["args"] = [r0, r1]
            _uc.mem_write(r0, b"\x00" * r1)
        elif name == "AsdTask_CreateCalc":
            stack_args = struct.unpack("<III", _uc.mem_read(sp, 12))
            state["task_seq"] += 1
            handle = 0x08100000 + state["task_seq"]
            entry["args"] = [_read_cstr(_uc, r0), r1, r2, r3, *stack_args]
            _uc.reg_write(UC_ARM_REG_R0, handle)
        elif name == "AsdTask_CreateDraw":
            stack_args = struct.unpack("<IIII", _uc.mem_read(sp, 16))
            state["task_seq"] += 1
            handle = 0x08100000 + state["task_seq"]
            entry["args"] = [_read_cstr(_uc, r0), r1, r2, r3, *stack_args]
            _uc.reg_write(UC_ARM_REG_R0, handle)
        elif name == "ScriptVm_LoadTable":
            state["table_seq"] += 1
            handle = 0x08200000 + state["table_seq"]
            entry["args"] = [_read_cstr(_uc, r0), r1, r2]
            _uc.mem_write(r1, struct.pack("<I", handle))
        elif name == "CampCec_GetPanelBase":
            _uc.reg_write(UC_ARM_REG_R0, 0x08300100)
        elif name == "CampCec_GetMenuRoot":
            _uc.reg_write(UC_ARM_REG_R0, 0x08300200)
        elif name == "CampCecDraw_CreateTextBlock":
            _uc.reg_write(UC_ARM_REG_R0, 0x08300300)
        elif name == "CampCecDraw_CreateListBlock":
            _uc.reg_write(UC_ARM_REG_R0, 0x08300400)
        elif name == "CampCec_GetFieldMenu":
            _uc.reg_write(UC_ARM_REG_R0, 0x08300500)
        elif name == "AsdText_CreateDefault":
            entry["args"] = [r0]
            _uc.reg_write(UC_ARM_REG_R0, 0x08300600)
        elif name == "AsdText_SetColorAndScale":
            s0_bits = _uc.reg_read(UC_ARM_REG_S0)
            entry["args"] = [r0, r1, r2, s0_bits]
        elif name == "CampCec_GetSaveHeader":
            _uc.reg_write(UC_ARM_REG_R0, save_header_addr)
        elif name == "CampCec_GetSaveEntry":
            entry["args"] = [r0]
            _uc.reg_write(UC_ARM_REG_R0, save_entries_base + r0 * 0x100)
        elif name == "CampCec_EntryTestFlag":
            flags = struct.unpack("<H", _uc.mem_read(r0 + 0x44, 2))[0]
            res = 1 if (flags & (1 << r1)) != 0 else 0
            entry["args"] = [r0, r1]
            entry["ret"] = res
            _uc.reg_write(UC_ARM_REG_R0, res)
        elif name in ("CampCecDraw_SetTextRow", "AsdText_SetAlpha", "CampCecFieldMenu_Init"):
            entry["args"] = [r0, r1]
        elif name == "CampCecDraw_SetEntryText":
            entry["args"] = [r0, r1, r2]
        elif name in ("Sound_PlaySE", "CampCecFieldMenu_Reset"):
            entry["args"] = [r0]
        else:
            entry["args"] = []

        call_log.append(entry)

    for addr in CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_callee, begin=addr, end=addr)

    for reg_name, val in CALLEE_SENTINELS.items():
        uc.reg_write(REG_MAP[reg_name], val)
    uc.reg_write(UC_ARM_REG_SP, sp_init)
    uc.reg_write(UC_ARM_REG_R0, arg)
    return_addr = 0x00100004
    uc.reg_write(UC_ARM_REG_LR, return_addr)

    uc.emu_start(entry_addr, return_addr, timeout=1_000_000, count=20_000)

    abi_ok = (
        uc.reg_read(UC_ARM_REG_SP) == sp_init
        and all(uc.reg_read(REG_MAP[r]) == v for r, v in CALLEE_SENTINELS.items())
    )
    work_ptr = struct.unpack("<I", uc.mem_read(G_CEC_EDIT_WORK_ADDR, 4))[0]
    work_bytes = bytes(uc.mem_read(work_ptr, CEC_EDIT_WORK_SIZE)) if work_ptr else b""
    available_count = (
        struct.unpack_from("<I", work_bytes, 0x11C)[0] if len(work_bytes) == CEC_EDIT_WORK_SIZE else None
    )
    arg_129 = work_bytes[0x129] if len(work_bytes) == CEC_EDIT_WORK_SIZE else None

    return {
        "work_ptr": work_ptr,
        "work_bytes": work_bytes,
        "available_count": available_count,
        "arg_129": arg_129,
        "abi_preserved": abi_ok,
        "call_log": call_log,
    }


def _zero_slots() -> list[tuple[int, int]]:
    return [(-1, 0) for _ in range(0x18)]


def _mixed_slots() -> tuple[list[tuple[int, int]], int]:
    # Mix negative slots, flag 0xA set, flag 1 set, both set, and valid entries.
    slots: list[tuple[int, int]] = []
    expected = 0
    for i in range(0x18):
        if i % 5 == 0:
            slots.append((-1, 0))
        elif i % 5 == 1:
            slots.append((i, 1 << 0xA))  # flag 0xA set -> excluded
        elif i % 5 == 2:
            slots.append((i, 1 << 1))    # flag 1 set -> excluded
        elif i % 5 == 3:
            slots.append((i, (1 << 0xA) | (1 << 1)))  # both set -> excluded
        else:
            slots.append((i, 0x0010))    # other unrelated bit -> counted
            expected += 1
    return slots, expected


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference(CODE_PATH, GAME_INFO_PATH, LEDGER_PATH)
    candidate = build_candidate(out_dir)

    cand_addr = candidate.symbols["h18_002d678c_candidate"]
    mut_arg_addr = candidate.symbols["h18_002d678c_mutant_wrong_arg"]
    mut_flag1_addr = candidate.symbols["h18_002d678c_mutant_skip_flag1"]

    mixed_slots, expected_mixed = _mixed_slots()
    scenarios = [
        ("arg0_zero_entries", 0, _zero_slots(), 0, False),
        ("arg1_zero_entries", 1, _zero_slots(), 0, False),
        ("argFF_zero_entries", 0xFF, _zero_slots(), 0, False),
        ("arg0_mixed_entries", 0, mixed_slots, expected_mixed, False),
        ("arg1_mixed_entries_prealloc", 1, mixed_slots, expected_mixed, True),
    ]

    case_results: list[dict[str, Any]] = []
    all_cases_passed = True
    for name, arg, slots, expected_count, prealloc in scenarios:
        orig = run_simulation(pinned.image, candidate, ORIG_ADDR, arg, slots, prealloc)
        cand = run_simulation(pinned.image, candidate, cand_addr, arg, slots, prealloc)

        work_match = (orig["work_ptr"] == cand["work_ptr"] and orig["work_bytes"] == cand["work_bytes"])
        calls_match = (orig["call_log"] == cand["call_log"])
        count_match = (
            orig["available_count"] == expected_count and cand["available_count"] == expected_count
        )
        arg_match = (orig["arg_129"] == (arg & 0xFF) and cand["arg_129"] == (arg & 0xFF))
        abi_match = orig["abi_preserved"] and cand["abi_preserved"]

        passed = work_match and calls_match and count_match and arg_match and abi_match
        if not passed:
            all_cases_passed = False

        case_results.append(
            {
                "name": name,
                "arg": arg,
                "preallocated_work": prealloc,
                "expected_available_count": expected_count,
                "orig_available_count": orig["available_count"],
                "cand_available_count": cand["available_count"],
                "work_match": work_match,
                "calls_match": calls_match,
                "abi_preserved": abi_match,
                "passed": passed,
            }
        )

    # Negative controls (compiled mutants).
    orig_arg1 = run_simulation(pinned.image, candidate, ORIG_ADDR, 1, mixed_slots, False)
    mut_arg = run_simulation(pinned.image, candidate, mut_arg_addr, 1, mixed_slots, False)
    mut_arg_detected = mut_arg["work_bytes"] != orig_arg1["work_bytes"]

    mut_flag1 = run_simulation(pinned.image, candidate, mut_flag1_addr, 1, mixed_slots, False)
    mut_flag1_detected = (
        mut_flag1["available_count"] != orig_arg1["available_count"]
        or mut_flag1["work_bytes"] != orig_arg1["work_bytes"]
    )

    negative_controls = [
        {
            "name": "mutant_wrong_arg",
            "detected": mut_arg_detected,
            "orig_arg_129": orig_arg1["arg_129"],
            "mutant_arg_129": mut_arg["arg_129"],
        },
        {
            "name": "mutant_skip_flag1",
            "detected": mut_flag1_detected,
            "orig_available_count": orig_arg1["available_count"],
            "mutant_available_count": mut_flag1["available_count"],
        },
    ]

    overall_passed = all_cases_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "CampCecEdit_func_002d678c",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": candidate.function_sizes["h18_002d678c_candidate"],
        "function_sizes": candidate.function_sizes,
        "cases": case_results,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for CampCecEdit_func_002d678c (0x002D678C)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/002d678c",
        help="Directory for compiled object/ELF artifacts and default report.",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help="Optional explicit path for the JSON report.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite an existing --output JSON report if present.",
    )
    args = parser.parse_args(argv)

    out_dir: Path = args.output_dir
    report_path: Path = args.output if args.output is not None else out_dir / "report.json"

    if report_path.exists() and not args.overwrite and args.output is not None:
        print(f"Error: output file already exists (use --overwrite): {report_path}", file=sys.stderr)
        return 2

    report = run_experiment(out_dir)
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    print(
        f"H18 CampCecEdit_func_002d678c: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
