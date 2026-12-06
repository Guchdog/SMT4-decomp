#!/usr/bin/env python3
"""Offline ARMv6K Unicorn differential validation for 0x002A465C aocTexCtrl_func_002a465c."""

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
    UC_ARM_REG_LR,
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
SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_002a465c_candidate.cpp"

ORIG_ADDR = 0x002A465C
ORIG_SIZE = 460
CAND_BASE = 0x00600000
CAND_MAP_SIZE = 0x00020000

SPRITE_ADDR = 0x08001000
SPRITE_SIZE = 0x40
BUFFER_ADDR = 0x08020000
BUFFER_SIZE = 0x100

TARGET_SYMBOLS: dict[str, int] = {
    "UiTMSpr_func_0014f3fc": 0x0014F3FC,
    "AsdWork_Alloc2": 0x002BF798,
    "UiTMSpr_func_0014f070": 0x0014F070,
    "UiTMSpr_func_0014f30c": 0x0014F30C,
    "UiTMSpr_func_0014f1cc": 0x0014F1CC,
    "AsdMem_Free": 0x002C4360,
}

CALLEE_NAMES: dict[int, str] = {addr: name for name, addr in TARGET_SYMBOLS.items()}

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
    e_phentsize, e_phnum, e_shentsize, e_shnum, _e_shstrndx = struct.unpack_from(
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
    for _sh_name, sh_type, _flags, _addr, sh_offset, sh_size, sh_link, _info, _align, sh_entsize in sh_headers:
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
    obj_path = out_dir / "h18_002a465c_candidate.o"
    elf_path = out_dir / "h18_002a465c_candidate.elf"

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
        "h18_002a465c_candidate",
    ]
    for sym, addr in sorted(TARGET_SYMBOLS.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes)


def run_simulation(
    image: bytes,
    candidate: LinkedCandidate,
    entry_addr: int,
    type_byte: int,
    flags: int,
    size_arg: int,
    work_size: int,
    null_alloc: bool = False,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(UC_CPU_ARM_11MPCORE)

    uc.mem_map(0x00100000, 0x00480000, unicorn.UC_PROT_ALL)
    uc.mem_write(0x00100000, image)

    uc.mem_map(CAND_BASE, CAND_MAP_SIZE, unicorn.UC_PROT_ALL)
    for vaddr, seg_bytes in candidate.segments:
        uc.mem_write(vaddr, seg_bytes)

    stack_base = 0x0FFF0000
    sp_init = stack_base + 0x8000
    uc.mem_map(stack_base, 0x10000, unicorn.UC_PROT_ALL)

    uc.mem_map(0x08000000, 0x00100000, unicorn.UC_PROT_ALL)
    sprite_init = bytearray(0xA5 ^ i for i in range(SPRITE_SIZE))
    sprite_init[0] = type_byte & 0xFF
    uc.mem_write(SPRITE_ADDR, bytes(sprite_init))
    uc.mem_write(BUFFER_ADDR, b"\xCC" * BUFFER_SIZE)

    for addr in CALLEE_NAMES:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))  # bx lr

    call_log: list[dict[str, Any]] = []

    def hook_callee(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES[address]
        r0 = _uc.reg_read(UC_ARM_REG_R0)
        r1 = _uc.reg_read(UC_ARM_REG_R1)
        r2 = _uc.reg_read(UC_ARM_REG_R2)
        r3 = _uc.reg_read(UC_ARM_REG_R3)
        sp = _uc.reg_read(UC_ARM_REG_SP)

        entry: dict[str, Any] = {"name": name}
        if name == "UiTMSpr_func_0014f3fc":
            entry["args"] = [r0]
            entry["ret"] = work_size
            _uc.reg_write(UC_ARM_REG_R0, work_size)
        elif name == "AsdWork_Alloc2":
            stack_args = struct.unpack("<II", _uc.mem_read(sp, 8))
            alloc_ptr = 0 if null_alloc else BUFFER_ADDR
            entry["args"] = [r0, r1, r2, r3, *stack_args]
            entry["ret"] = alloc_ptr
            _uc.reg_write(UC_ARM_REG_R0, alloc_ptr)
        elif name in ("UiTMSpr_func_0014f070", "UiTMSpr_func_0014f30c", "UiTMSpr_func_0014f1cc"):
            entry["args"] = [r0, r1]
            if r1 != 0:
                tag = {
                    "UiTMSpr_func_0014f070": 0x10101010,
                    "UiTMSpr_func_0014f30c": 0x20202020,
                    "UiTMSpr_func_0014f1cc": 0x30303030,
                }[name]
                spr_hdr = struct.unpack("<I", _uc.mem_read(r0, 4))[0]
                _uc.mem_write(r1, struct.pack("<II", tag, spr_hdr))
        elif name == "AsdMem_Free":
            entry["args"] = [r0]
        else:
            entry["args"] = []

        call_log.append(entry)

    for addr in CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_callee, begin=addr, end=addr)

    for reg_name, val in CALLEE_SENTINELS.items():
        uc.reg_write(REG_MAP[reg_name], val)
    uc.reg_write(UC_ARM_REG_SP, sp_init)
    uc.reg_write(UC_ARM_REG_R0, SPRITE_ADDR)
    uc.reg_write(UC_ARM_REG_R1, flags)
    uc.reg_write(UC_ARM_REG_R2, size_arg)
    return_addr = 0x00100004
    uc.reg_write(UC_ARM_REG_LR, return_addr)

    uc.emu_start(entry_addr, return_addr, timeout=1_000_000, count=20_000)

    ret_ptr = uc.reg_read(UC_ARM_REG_R0)
    abi_ok = (
        uc.reg_read(UC_ARM_REG_SP) == sp_init
        and all(uc.reg_read(REG_MAP[r]) == v for r, v in CALLEE_SENTINELS.items())
    )
    sprite_bytes = bytes(uc.mem_read(SPRITE_ADDR, SPRITE_SIZE))
    buffer_bytes = bytes(uc.mem_read(BUFFER_ADDR, BUFFER_SIZE))

    return {
        "ret_ptr": ret_ptr,
        "sprite_bytes": sprite_bytes,
        "buffer_bytes": buffer_bytes,
        "abi_preserved": abi_ok,
        "call_log": call_log,
    }


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference(CODE_PATH, GAME_INFO_PATH, LEDGER_PATH)
    candidate = build_candidate(out_dir)

    cand_addr = candidate.symbols["h18_002a465c_candidate"]
    mut_arena_addr = candidate.symbols["h18_002a465c_mutant_wrong_arena"]
    mut_free_addr = candidate.symbols["h18_002a465c_mutant_skip_free"]
    mut_upload_addr = candidate.symbols["h18_002a465c_mutant_wrong_upload"]

    scenarios = [
        ("invalid_type_00", 0x00, 0, 0x80, 0x200, False, SPRITE_ADDR),
        ("invalid_type_45", 0x45, 3, 0x80, 0x200, False, SPRITE_ADDR),
        ("zero_work_size", 0x13, 1, 0x80, 0, False, SPRITE_ADDR),
        ("type10_flags0", 0x15, 0, 0x80, 0x200, False, BUFFER_ADDR),
        ("type20_flags1", 0x2A, 1, 0x40, 0x100, False, BUFFER_ADDR),
        ("type30_flags2", 0x31, 2, 0x80, 0x400, False, BUFFER_ADDR),
        ("type20_flags3", 0x20, 3, 0x80, 0x180, False, BUFFER_ADDR),
        ("type10_flags3_null_alloc", 0x10, 3, 0x80, 0x100, True, 0),
    ]

    case_results: list[dict[str, Any]] = []
    all_cases_passed = True
    for name, type_byte, flags, size_arg, work_size, null_alloc, expected_ret in scenarios:
        orig = run_simulation(
            pinned.image, candidate, ORIG_ADDR, type_byte, flags, size_arg, work_size, null_alloc
        )
        cand = run_simulation(
            pinned.image, candidate, cand_addr, type_byte, flags, size_arg, work_size, null_alloc
        )

        ret_match = orig["ret_ptr"] == expected_ret and cand["ret_ptr"] == expected_ret
        mem_match = (
            orig["sprite_bytes"] == cand["sprite_bytes"]
            and orig["buffer_bytes"] == cand["buffer_bytes"]
        )
        calls_match = orig["call_log"] == cand["call_log"]
        abi_match = orig["abi_preserved"] and cand["abi_preserved"]

        passed = ret_match and mem_match and calls_match and abi_match
        if not passed:
            all_cases_passed = False

        case_results.append(
            {
                "name": name,
                "type_byte": f"0x{type_byte:02X}",
                "flags": flags,
                "size_arg": size_arg,
                "work_size": work_size,
                "null_alloc": null_alloc,
                "expected_ret": f"0x{expected_ret:08X}",
                "orig_ret": f"0x{orig['ret_ptr']:08X}",
                "cand_ret": f"0x{cand['ret_ptr']:08X}",
                "ret_match": ret_match,
                "memory_match": mem_match,
                "calls_match": calls_match,
                "abi_preserved": abi_match,
                "passed": passed,
            }
        )

    # Negative controls (compiled mutants).
    orig_t20_f1 = run_simulation(pinned.image, candidate, ORIG_ADDR, 0x2A, 1, 0x40, 0x100, False)
    mut_arena = run_simulation(pinned.image, candidate, mut_arena_addr, 0x2A, 1, 0x40, 0x100, False)
    mut_arena_detected = mut_arena["call_log"] != orig_t20_f1["call_log"]

    mut_free = run_simulation(pinned.image, candidate, mut_free_addr, 0x2A, 1, 0x40, 0x100, False)
    mut_free_detected = mut_free["call_log"] != orig_t20_f1["call_log"]

    mut_upload = run_simulation(pinned.image, candidate, mut_upload_addr, 0x2A, 1, 0x40, 0x100, False)
    mut_upload_detected = (
        mut_upload["call_log"] != orig_t20_f1["call_log"]
        or mut_upload["buffer_bytes"] != orig_t20_f1["buffer_bytes"]
    )

    negative_controls = [
        {
            "name": "mutant_wrong_arena",
            "detected": mut_arena_detected,
        },
        {
            "name": "mutant_skip_free",
            "detected": mut_free_detected,
        },
        {
            "name": "mutant_wrong_upload",
            "detected": mut_upload_detected,
        },
    ]

    overall_passed = all_cases_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "aocTexCtrl_func_002a465c",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": candidate.function_sizes["h18_002a465c_candidate"],
        "function_sizes": candidate.function_sizes,
        "cases": case_results,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for aocTexCtrl_func_002a465c (0x002A465C)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/002a465c",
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
        f"H18 aocTexCtrl_func_002a465c: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
