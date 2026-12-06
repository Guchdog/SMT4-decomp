#!/usr/bin/env python3
"""Offline ARMv6K Unicorn differential validation for 0x0020F35C (btlTalk_Dtor) and 0x0020F3FC (btlUI_DrawNumber_impl)."""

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
SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_0020f35c_candidate.cpp"
DEFAULT_OUTPUT_DIR = ROOT / "build/agent-work/h18-0020f35c-candidate/run-001"

DTOR_ORIG_ADDR = 0x0020F35C
DTOR_ORIG_SIZE = 160
DRAW_ORIG_ADDR = 0x0020F3FC
DRAW_ORIG_SIZE = 136
SPAN_ORIG_SIZE = DTOR_ORIG_SIZE + DRAW_ORIG_SIZE  # 296 bytes

CAND_BASE = 0x00600000
CAND_MAP_SIZE = 0x00020000
RETURN_ADDR = 0x0057F000

GLOBAL_BTL_TALK_BUFFER = 0x00439B58
GLOBAL_00439CA8 = 0x00439CA8
GLOBAL_BTL_UI_MANAGER = 0x00439C88

HEAP_BASE = 0x08000000
HEAP_MAP_SIZE = 0x00020000
TASK_CTX_ADDR = HEAP_BASE + 0x0100
WORK_ADDR = HEAP_BASE + 0x0200
TALK_TASK_ADDR = HEAP_BASE + 0x0300
TALK_BUF_ADDR = HEAP_BASE + 0x0400
FIELD_08_ADDR = HEAP_BASE + 0x0500
FIELD_0C_ADDR = HEAP_BASE + 0x0600
FIELD_10_ADDR = HEAP_BASE + 0x0700
FIELD_14_ADDR = HEAP_BASE + 0x0800
SCRIPT_OBJ_ADDR = HEAP_BASE + 0x0900
UI_BUF_ADDR = HEAP_BASE + 0x1000

GLOBAL_SYMBOLS: dict[str, int] = {
    "g_pBtlTalkBuffer": GLOBAL_BTL_TALK_BUFFER,
    "g_00439CA8": GLOBAL_00439CA8,
    "g_BtlUIManager": GLOBAL_BTL_UI_MANAGER,
}

CALLEE_SYMBOLS: dict[str, int] = {
    "ui_func_002c0ac8": 0x002C0AC8,
    "script_vm_func_0026ca8c": 0x0026CA8C,
    "engine_func_002c4360": 0x002C4360,
    "script_vm_func_002a755c": 0x002A755C,
    "battle_func_002c45b8": 0x002C45B8,
    "ui_func_002a63f8": 0x002A63F8,
    "ui_func_00224e7c": 0x00224E7C,
}

CALLEE_NAMES: dict[int, str] = {addr: name for name, addr in CALLEE_SYMBOLS.items()}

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
    obj_path = out_dir / "h18_0020f35c_candidate.o"
    elf_path = out_dir / "h18_0020f35c_candidate.elf"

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
        "btlTalk_Dtor",
    ]
    for sym, addr in sorted({**GLOBAL_SYMBOLS, **CALLEE_SYMBOLS}.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes)


def run_dtor_simulation(
    image: bytes,
    candidate: LinkedCandidate,
    entry_addr: int,
    *,
    has_buffer: bool,
    fields: tuple[int, int, int, int],
    tail_ret: int = 0x12340055,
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

    uc.mem_map(HEAP_BASE, HEAP_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(WORK_ADDR + 0x20, struct.pack("<I", TALK_TASK_ADDR))
    uc.mem_write(GLOBAL_00439CA8, struct.pack("<I", SCRIPT_OBJ_ADDR))
    if has_buffer:
        uc.mem_write(GLOBAL_BTL_TALK_BUFFER, struct.pack("<I", TALK_BUF_ADDR))
        uc.mem_write(
            TALK_BUF_ADDR + 0x08,
            struct.pack("<IIII", fields[0], fields[1], fields[2], fields[3]),
        )
    else:
        uc.mem_write(GLOBAL_BTL_TALK_BUFFER, struct.pack("<I", 0))

    bx_lr = struct.pack("<I", 0xE12FFF1E)
    for addr in CALLEE_NAMES:
        uc.mem_write(addr, bx_lr)
    uc.mem_write(RETURN_ADDR, bx_lr)

    call_log: list[dict[str, Any]] = []

    def hook_callee(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES[address]
        r0 = _uc.reg_read(UC_ARM_REG_R0)
        r1 = _uc.reg_read(UC_ARM_REG_R1)
        call_log.append({"callee": name, "r0": r0, "r1": r1})
        if name == "ui_func_002c0ac8":
            _uc.reg_write(UC_ARM_REG_R0, WORK_ADDR)
        elif name == "battle_func_002c45b8":
            _uc.reg_write(UC_ARM_REG_R0, tail_ret)

    for addr in CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_callee, begin=addr, end=addr)

    for reg_name, sentinel in CALLEE_SENTINELS.items():
        uc.reg_write(REG_MAP[reg_name], sentinel)
    uc.reg_write(UC_ARM_REG_SP, sp_init)
    uc.reg_write(UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(UC_ARM_REG_R0, TASK_CTX_ADDR)

    uc.emu_start(entry_addr, RETURN_ADDR, timeout=5_000_000, count=200_000)

    ret_r0 = uc.reg_read(UC_ARM_REG_R0)
    sp_after = uc.reg_read(UC_ARM_REG_SP)
    abi_preserved = sp_after == sp_init and all(
        uc.reg_read(REG_MAP[reg_name]) == sentinel
        for reg_name, sentinel in CALLEE_SENTINELS.items()
    )
    global_buf_after = struct.unpack("<I", uc.mem_read(GLOBAL_BTL_TALK_BUFFER, 4))[0]
    buf_fields_after = list(struct.unpack("<IIII", uc.mem_read(TALK_BUF_ADDR + 0x08, 16)))

    return {
        "ret_r0": ret_r0,
        "abi_preserved": abi_preserved,
        "global_buf_after": global_buf_after,
        "buf_fields_after": buf_fields_after,
        "calls": call_log,
    }


def run_draw_simulation(
    image: bytes,
    candidate: LinkedCandidate,
    entry_addr: int,
    *,
    has_buffer: bool,
    ready_mask: int,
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

    uc.mem_map(HEAP_BASE, HEAP_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(GLOBAL_BTL_UI_MANAGER + 0x20, struct.pack("<I", UI_BUF_ADDR if has_buffer else 0))

    bx_lr = struct.pack("<I", 0xE12FFF1E)
    for addr in CALLEE_NAMES:
        uc.mem_write(addr, bx_lr)
    uc.mem_write(RETURN_ADDR, bx_lr)

    call_log: list[dict[str, Any]] = []

    def hook_callee(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES[address]
        r0 = _uc.reg_read(UC_ARM_REG_R0)
        r1 = _uc.reg_read(UC_ARM_REG_R1)
        call_log.append({"callee": name, "r0": r0, "r1": r1})
        if name == "ui_func_002a63f8":
            slot_idx = r1 if r0 == 0x14 else (5 + r1)
            is_ready = 1 if ((ready_mask >> slot_idx) & 1) else 0
            _uc.reg_write(UC_ARM_REG_R0, is_ready)

    for addr in CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_callee, begin=addr, end=addr)

    for reg_name, sentinel in CALLEE_SENTINELS.items():
        uc.reg_write(REG_MAP[reg_name], sentinel)
    uc.reg_write(UC_ARM_REG_SP, sp_init)
    uc.reg_write(UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(UC_ARM_REG_R0, TASK_CTX_ADDR)

    uc.emu_start(entry_addr, RETURN_ADDR, timeout=5_000_000, count=200_000)

    ret_r0 = uc.reg_read(UC_ARM_REG_R0)
    sp_after = uc.reg_read(UC_ARM_REG_SP)
    abi_preserved = sp_after == sp_init and all(
        uc.reg_read(REG_MAP[reg_name]) == sentinel
        for reg_name, sentinel in CALLEE_SENTINELS.items()
    )
    mgr_buf_after = struct.unpack("<I", uc.mem_read(GLOBAL_BTL_UI_MANAGER + 0x20, 4))[0]

    return {
        "ret_r0": ret_r0,
        "abi_preserved": abi_preserved,
        "mgr_buf_after": mgr_buf_after,
        "calls": call_log,
    }


def _compare_dtor_case(
    name: str,
    image: bytes,
    candidate: LinkedCandidate,
    cand_sym: str,
    *,
    has_buffer: bool,
    fields: tuple[int, int, int, int],
) -> dict[str, Any]:
    orig = run_dtor_simulation(
        image, candidate, DTOR_ORIG_ADDR, has_buffer=has_buffer, fields=fields
    )
    cand = run_dtor_simulation(
        image, candidate, candidate.symbols[cand_sym], has_buffer=has_buffer, fields=fields
    )
    ret_match = orig["ret_r0"] == cand["ret_r0"]
    memory_match = (
        orig["global_buf_after"] == cand["global_buf_after"]
        and orig["buf_fields_after"] == cand["buf_fields_after"]
    )
    calls_match = orig["calls"] == cand["calls"]
    abi_preserved = orig["abi_preserved"] and cand["abi_preserved"]
    passed = ret_match and memory_match and calls_match and abi_preserved
    return {
        "name": name,
        "function": "btlTalk_Dtor",
        "passed": passed,
        "ret_match": ret_match,
        "memory_match": memory_match,
        "calls_match": calls_match,
        "abi_preserved": abi_preserved,
        "orig": orig,
        "cand": cand,
    }


def _compare_draw_case(
    name: str,
    image: bytes,
    candidate: LinkedCandidate,
    cand_sym: str,
    *,
    has_buffer: bool,
    ready_mask: int,
) -> dict[str, Any]:
    orig = run_draw_simulation(
        image, candidate, DRAW_ORIG_ADDR, has_buffer=has_buffer, ready_mask=ready_mask
    )
    cand = run_draw_simulation(
        image, candidate, candidate.symbols[cand_sym], has_buffer=has_buffer, ready_mask=ready_mask
    )
    ret_match = orig["ret_r0"] == cand["ret_r0"]
    memory_match = orig["mgr_buf_after"] == cand["mgr_buf_after"]
    calls_match = orig["calls"] == cand["calls"]
    abi_preserved = orig["abi_preserved"] and cand["abi_preserved"]
    passed = ret_match and memory_match and calls_match and abi_preserved
    return {
        "name": name,
        "function": "btlUI_DrawNumber_impl",
        "passed": passed,
        "ret_match": ret_match,
        "memory_match": memory_match,
        "calls_match": calls_match,
        "abi_preserved": abi_preserved,
        "orig": orig,
        "cand": cand,
    }


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference(CODE_PATH, GAME_INFO_PATH, LEDGER_PATH)
    candidate = build_candidate(out_dir)

    dtor_cases = [
        ("dtor_null_buffer", False, (0, 0, 0, 0)),
        ("dtor_all_fields_nonnull", True, (FIELD_08_ADDR, FIELD_0C_ADDR, FIELD_10_ADDR, FIELD_14_ADDR)),
        ("dtor_partial_fields_08_10_only", True, (FIELD_08_ADDR, 0, FIELD_10_ADDR, 0)),
        ("dtor_all_fields_null", True, (0, 0, 0, 0)),
    ]
    draw_cases = [
        ("draw_null_buffer", False, 0x1FF),
        ("draw_all_9_ready", True, 0x1FF),
        ("draw_8_of_9_ready_negative_boundary", True, 0x0FF),
        ("draw_0_of_9_ready", True, 0x000),
    ]

    cases: list[dict[str, Any]] = []
    for name, has_buffer, fields in dtor_cases:
        cases.append(
            _compare_dtor_case(
                name,
                pinned.image,
                candidate,
                "btlTalk_Dtor",
                has_buffer=has_buffer,
                fields=fields,
            )
        )
    for name, has_buffer, ready_mask in draw_cases:
        cases.append(
            _compare_draw_case(
                name,
                pinned.image,
                candidate,
                "btlUI_DrawNumber_impl",
                has_buffer=has_buffer,
                ready_mask=ready_mask,
            )
        )

    negative_controls: list[dict[str, Any]] = []

    ctrl1 = _compare_dtor_case(
        "mutant_dtor_skip_null_clear",
        pinned.image,
        candidate,
        "btlTalk_Dtor_mutant_skip_null_clear",
        has_buffer=True,
        fields=(FIELD_08_ADDR, FIELD_0C_ADDR, FIELD_10_ADDR, FIELD_14_ADDR),
    )
    negative_controls.append(
        {
            "name": "btlTalk_Dtor_mutant_skip_null_clear",
            "case": ctrl1["name"],
            "detected": not ctrl1["passed"],
            "ret_match": ctrl1["ret_match"],
            "memory_match": ctrl1["memory_match"],
            "calls_match": ctrl1["calls_match"],
        }
    )

    ctrl2 = _compare_dtor_case(
        "mutant_dtor_wrong_tail_arg",
        pinned.image,
        candidate,
        "btlTalk_Dtor_mutant_wrong_tail_arg",
        has_buffer=False,
        fields=(0, 0, 0, 0),
    )
    negative_controls.append(
        {
            "name": "btlTalk_Dtor_mutant_wrong_tail_arg",
            "case": ctrl2["name"],
            "detected": not ctrl2["passed"],
            "ret_match": ctrl2["ret_match"],
            "memory_match": ctrl2["memory_match"],
            "calls_match": ctrl2["calls_match"],
        }
    )

    ctrl3 = _compare_draw_case(
        "mutant_draw_wrong_threshold",
        pinned.image,
        candidate,
        "btlUI_DrawNumber_impl_mutant_wrong_threshold",
        has_buffer=True,
        ready_mask=0x0FF,
    )
    negative_controls.append(
        {
            "name": "btlUI_DrawNumber_impl_mutant_wrong_threshold",
            "case": ctrl3["name"],
            "detected": not ctrl3["passed"],
            "ret_match": ctrl3["ret_match"],
            "memory_match": ctrl3["memory_match"],
            "calls_match": ctrl3["calls_match"],
        }
    )

    ctrl4 = _compare_draw_case(
        "mutant_draw_wrong_pass",
        pinned.image,
        candidate,
        "btlUI_DrawNumber_impl_mutant_wrong_pass",
        has_buffer=True,
        ready_mask=0x1FF,
    )
    negative_controls.append(
        {
            "name": "btlUI_DrawNumber_impl_mutant_wrong_pass",
            "case": ctrl4["name"],
            "detected": not ctrl4["passed"],
            "ret_match": ctrl4["ret_match"],
            "memory_match": ctrl4["memory_match"],
            "calls_match": ctrl4["calls_match"],
        }
    )

    dtor_compiled_size = candidate.function_sizes.get("btlTalk_Dtor", 0)
    draw_compiled_size = candidate.function_sizes.get("btlUI_DrawNumber_impl", 0)
    passed = (
        all(case["passed"] for case in cases)
        and all(ctrl["detected"] for ctrl in negative_controls)
        and dtor_compiled_size > 0
        and draw_compiled_size > 0
    )

    return {
        "experiment": "h18_0020f35c_split",
        "span_addr": f"0x{DTOR_ORIG_ADDR:08X}",
        "span_orig_size": SPAN_ORIG_SIZE,
        "functions": {
            "btlTalk_Dtor": {
                "orig_addr": f"0x{DTOR_ORIG_ADDR:08X}",
                "orig_size": DTOR_ORIG_SIZE,
                "compiled_size": dtor_compiled_size,
            },
            "btlUI_DrawNumber_impl": {
                "orig_addr": f"0x{DRAW_ORIG_ADDR:08X}",
                "orig_size": DRAW_ORIG_SIZE,
                "compiled_size": draw_compiled_size,
            },
        },
        "passed": passed,
        "cases": cases,
        "negative_controls": negative_controls,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline ARMv6K Unicorn differential experiment for btlTalk_Dtor (0x0020F35C) and btlUI_DrawNumber_impl (0x0020F3FC)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=DEFAULT_OUTPUT_DIR,
        help="Directory for compiled artifacts and default report.json.",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help="Explicit path for the JSON report (defaults to <output-dir>/report.json).",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite an existing report file if present.",
    )
    args = parser.parse_args(argv)

    out_dir = args.output_dir
    report_path = args.output if args.output is not None else out_dir / "report.json"
    if report_path.exists() and not args.overwrite:
        print(f"Refusing to overwrite existing report: {report_path}", file=sys.stderr)
        return 1

    report = run_experiment(out_dir)
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(
        f"h18_0020f35c_experiment: passed={report['passed']} "
        f"btlTalk_Dtor={report['functions']['btlTalk_Dtor']['compiled_size']}B "
        f"btlUI_DrawNumber_impl={report['functions']['btlUI_DrawNumber_impl']['compiled_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
