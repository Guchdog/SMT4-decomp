#!/usr/bin/env python3
"""Offline ARMv6K Unicorn differential validation for 0x0011D9FC func_0011d9fc."""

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
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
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
SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_0011d9fc_candidate.cpp"

ORIG_ADDR = 0x0011D9FC
ORIG_SIZE = 6920
TABLE_VTABLE_ADDR = 0x00420D30
TABLE_SIZE = 0xF8

CAND_BASE = 0x00600000
CAND_MAP_SIZE = 0x00020000

STUB_BASE = 0x00700000
STUB_MAP_SIZE = 0x00001000
ALLOC_STUB_ADDR = STUB_BASE + 0x0000
RELEASE_STUB_ADDR = STUB_BASE + 0x0004
RETURN_ADDR = STUB_BASE + 0x0010

DATA_BASE = 0x08000000
DATA_MAP_SIZE = 0x00020000
OWNER_ADDR = DATA_BASE + 0x1000
OWNER_VTABLE_ADDR = DATA_BASE + 0x2000
COUNTS_ADDR = DATA_BASE + 0x3000

ALLOC_ARENA_BASE = 0x08100000
ALLOC_ARENA_SIZE = 0x00100000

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
    obj_path = out_dir / "h18_0011d9fc_candidate.o"
    elf_path = out_dir / "h18_0011d9fc_candidate.elf"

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
        "h18_0011d9fc_candidate",
        str(obj_path),
        "-o",
        str(elf_path),
    ]

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes)


def pack_counts(active: int, counts15: list[int]) -> bytes:
    if len(counts15) != 15:
        raise ValueError(f"Expected 15 counts, got {len(counts15)}")
    return struct.pack("<B3x15I", active & 0xFF, *(c & 0xFFFFFFFF for c in counts15))


def run_simulation(
    image: bytes,
    candidate: LinkedCandidate,
    entry_addr: int,
    active: int,
    counts15: list[int],
    fail_table_alloc: bool = False,
    fail_alloc_index: int | None = None,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(UC_CPU_ARM_11MPCORE)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00100000, 0x00480000, unicorn.UC_PROT_ALL)
    uc.mem_write(0x00100000, image)

    uc.mem_map(CAND_BASE, CAND_MAP_SIZE, unicorn.UC_PROT_ALL)
    for vaddr, seg_bytes in candidate.segments:
        uc.mem_write(vaddr, seg_bytes)

    uc.mem_map(STUB_BASE, STUB_MAP_SIZE, unicorn.UC_PROT_ALL)
    bx_lr = struct.pack("<I", 0xE12FFF1E)
    uc.mem_write(ALLOC_STUB_ADDR, bx_lr)
    uc.mem_write(RELEASE_STUB_ADDR, bx_lr)

    stack_base = 0x0FFF0000
    sp_init = stack_base + 0x8000
    uc.mem_map(stack_base, 0x10000, unicorn.UC_PROT_ALL)

    uc.mem_map(DATA_BASE, DATA_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(OWNER_ADDR, struct.pack("<I", OWNER_VTABLE_ADDR))
    uc.mem_write(
        OWNER_VTABLE_ADDR,
        struct.pack("<4I", 0, 0, ALLOC_STUB_ADDR, RELEASE_STUB_ADDR),
    )
    uc.mem_write(COUNTS_ADDR, pack_counts(active, counts15))

    uc.mem_map(ALLOC_ARENA_BASE, ALLOC_ARENA_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(ALLOC_ARENA_BASE, b"\x00" * 0x10000)

    call_log: list[dict[str, Any]] = []
    alloc_state = {"next_ptr": ALLOC_ARENA_BASE, "alloc_count": 0}

    def hook_alloc(_uc: unicorn.Uc, _address: int, _size: int, _user_data: Any) -> None:
        r0 = _uc.reg_read(UC_ARM_REG_R0)
        r1 = _uc.reg_read(UC_ARM_REG_R1)
        r2 = _uc.reg_read(UC_ARM_REG_R2)

        idx = alloc_state["alloc_count"]
        alloc_state["alloc_count"] += 1

        if (fail_table_alloc and r1 == TABLE_SIZE and r2 == 4) or (
            fail_alloc_index is not None and idx == fail_alloc_index
        ):
            ret_ptr = 0
        else:
            align = max(r2, 4)
            cur = alloc_state["next_ptr"]
            aligned = (cur + align - 1) & ~(align - 1)
            ret_ptr = aligned
            alloc_state["next_ptr"] = aligned + max(r1, 4)

        _uc.reg_write(UC_ARM_REG_R0, ret_ptr)
        call_log.append(
            {
                "op": "alloc",
                "owner": r0,
                "size": r1,
                "align": r2,
                "ret": ret_ptr,
            }
        )

    def hook_release(_uc: unicorn.Uc, _address: int, _size: int, _user_data: Any) -> None:
        r0 = _uc.reg_read(UC_ARM_REG_R0)
        r1 = _uc.reg_read(UC_ARM_REG_R1)
        call_log.append(
            {
                "op": "release",
                "owner": r0,
                "block": r1,
            }
        )

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_alloc, begin=ALLOC_STUB_ADDR, end=ALLOC_STUB_ADDR)
    uc.hook_add(unicorn.UC_HOOK_CODE, hook_release, begin=RELEASE_STUB_ADDR, end=RELEASE_STUB_ADDR)

    for reg_name, val in CALLEE_SENTINELS.items():
        uc.reg_write(REG_MAP[reg_name], val)
    uc.reg_write(UC_ARM_REG_SP, sp_init)
    uc.reg_write(UC_ARM_REG_R0, COUNTS_ADDR)
    uc.reg_write(UC_ARM_REG_R1, OWNER_ADDR)
    uc.reg_write(UC_ARM_REG_LR, RETURN_ADDR)

    uc.emu_start(entry_addr, RETURN_ADDR, timeout=1_000_000, count=50_000)

    ret_ptr = uc.reg_read(UC_ARM_REG_R0)
    abi_ok = (
        uc.reg_read(UC_ARM_REG_SP) == sp_init
        and all(uc.reg_read(REG_MAP[r]) == v for r, v in CALLEE_SENTINELS.items())
    )
    table_bytes = bytes(uc.mem_read(ret_ptr, TABLE_SIZE)) if ret_ptr != 0 else b""

    return {
        "ret_ptr": ret_ptr,
        "table_bytes": table_bytes,
        "abi_preserved": abi_ok,
        "call_log": call_log,
    }


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference(CODE_PATH, GAME_INFO_PATH, LEDGER_PATH)
    candidate = build_candidate(out_dir)

    cand_addr = candidate.symbols["h18_0011d9fc_candidate"]
    mut_order_addr = candidate.symbols["h18_0011d9fc_mutant_wrong_array_order"]
    mut_cap_addr = candidate.symbols["h18_0011d9fc_mutant_unmasked_capacity"]
    mut_rel_addr = candidate.symbols["h18_0011d9fc_mutant_forward_release_on_fail"]
    mut_gate_addr = candidate.symbols["h18_0011d9fc_mutant_ignore_active_gate"]

    full_15 = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]
    mixed_15 = [3, 0, 5, 0, 7, 11, 0, 2, 0, 13, 17, 0, 19, 0, 23]
    masked_15 = [
        0xC0000005,
        0x80000003,
        0x40000007,
        0,
        0xC0000009,
        0x40000001,
        0,
        0x80000002,
        0,
        0,
        0,
        0xC0000004,
        0,
        0,
        0x80000006,
    ]

    scenarios = [
        ("inactive_zero_counts", 0, [0] * 15, False, None, True),
        ("inactive_nonzero_counts", 0, full_15, False, None, True),
        ("active_all_zero_counts", 1, [0] * 15, False, None, True),
        ("active_mixed_counts_order", 1, mixed_15, False, None, True),
        ("active_full_15_arrays", 1, full_15, False, None, True),
        ("capacity_mask_high_bits", 1, masked_15, False, None, True),
        ("partial_array_alloc_null_continues", 1, full_15, False, 2, True),
        ("table_alloc_fail_reverse_teardown", 1, full_15, True, None, False),
        ("table_alloc_fail_inactive_no_release", 0, full_15, True, None, False),
    ]

    case_results: list[dict[str, Any]] = []
    all_cases_passed = True
    for name, active, counts15, fail_table, fail_idx, expect_nonnull in scenarios:
        orig = run_simulation(
            pinned.image, candidate, ORIG_ADDR, active, counts15, fail_table, fail_idx
        )
        cand = run_simulation(
            pinned.image, candidate, cand_addr, active, counts15, fail_table, fail_idx
        )

        if expect_nonnull:
            ret_match = (orig["ret_ptr"] != 0) and (orig["ret_ptr"] == cand["ret_ptr"])
            vtable_ok = (
                len(cand["table_bytes"]) == TABLE_SIZE
                and struct.unpack_from("<II", cand["table_bytes"], 0)
                == (TABLE_VTABLE_ADDR, OWNER_ADDR)
            )
            mem_match = vtable_ok and (orig["table_bytes"] == cand["table_bytes"])
        else:
            ret_match = orig["ret_ptr"] == 0 and cand["ret_ptr"] == 0
            mem_match = orig["table_bytes"] == cand["table_bytes"] == b""

        calls_match = orig["call_log"] == cand["call_log"]
        abi_match = orig["abi_preserved"] and cand["abi_preserved"]

        passed = ret_match and mem_match and calls_match and abi_match
        if not passed:
            all_cases_passed = False

        case_results.append(
            {
                "name": name,
                "active": active,
                "fail_table_alloc": fail_table,
                "fail_alloc_index": fail_idx,
                "orig_ret": f"0x{orig['ret_ptr']:08X}",
                "cand_ret": f"0x{cand['ret_ptr']:08X}",
                "alloc_calls": sum(1 for c in cand["call_log"] if c["op"] == "alloc"),
                "release_calls": sum(1 for c in cand["call_log"] if c["op"] == "release"),
                "ret_match": ret_match,
                "memory_match": mem_match,
                "calls_match": calls_match,
                "abi_preserved": abi_match,
                "passed": passed,
            }
        )

    # Negative controls (compiled mutants).
    orig_full = run_simulation(pinned.image, candidate, ORIG_ADDR, 1, full_15, False, None)
    mut_order = run_simulation(pinned.image, candidate, mut_order_addr, 1, full_15, False, None)
    mut_order_detected = (
        mut_order["call_log"] != orig_full["call_log"]
        or mut_order["table_bytes"] != orig_full["table_bytes"]
    )

    orig_masked = run_simulation(pinned.image, candidate, ORIG_ADDR, 1, masked_15, False, None)
    mut_cap = run_simulation(pinned.image, candidate, mut_cap_addr, 1, masked_15, False, None)
    mut_cap_detected = mut_cap["table_bytes"] != orig_masked["table_bytes"]

    orig_fail = run_simulation(pinned.image, candidate, ORIG_ADDR, 1, full_15, True, None)
    mut_rel = run_simulation(pinned.image, candidate, mut_rel_addr, 1, full_15, True, None)
    mut_rel_detected = mut_rel["call_log"] != orig_fail["call_log"]

    orig_inact = run_simulation(pinned.image, candidate, ORIG_ADDR, 0, full_15, False, None)
    mut_gate = run_simulation(pinned.image, candidate, mut_gate_addr, 0, full_15, False, None)
    mut_gate_detected = (
        mut_gate["call_log"] != orig_inact["call_log"]
        or mut_gate["table_bytes"] != orig_inact["table_bytes"]
    )

    negative_controls = [
        {"name": "mutant_wrong_array_order", "detected": mut_order_detected},
        {"name": "mutant_unmasked_capacity", "detected": mut_cap_detected},
        {"name": "mutant_forward_release_on_fail", "detected": mut_rel_detected},
        {"name": "mutant_ignore_active_gate", "detected": mut_gate_detected},
    ]

    overall_passed = all_cases_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "func_0011d9fc",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": candidate.function_sizes["h18_0011d9fc_candidate"],
        "function_sizes": candidate.function_sizes,
        "cases": case_results,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for func_0011d9fc (0x0011D9FC)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/0011d9fc",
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
        f"H18 func_0011d9fc: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
