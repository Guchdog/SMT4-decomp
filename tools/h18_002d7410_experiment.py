#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002D7410..0x002D7804 (CampCecView_func_002d7410)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
import tempfile
from pathlib import Path
from typing import Any

import capstone
import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SRC = ROOT / "experiments/semantic_equivalence/h18_002d7410_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/batch-h18/h18-002d7410-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002D7410
FUNC_END = 0x002D7804
FUNC_SIZE = FUNC_END - FUNC_ADDR  # 1012 bytes
CODE_BIN_OFFSET = FUNC_ADDR - CODE_BASE  # 0x001D7410

GLOBAL_WORK_PTR_ADDR = 0x0043DB10

ASD_MEM_ALLOC_ADDR = 0x002C4B84
ASD_MEM_ZERO_ADDR = 0x002C4B30
ASD_TASK_CREATE_CALC_ADDR = 0x002C5978
ASD_TASK_CREATE_DRAW_ADDR = 0x002C4C00
CAMP_CEC_MESSAGE_GET_ROW_ADDR = 0x0026F25C
SCRIPT_VM_LOAD_TABLE_ADDR = 0x00297704
CAMP_CEC_GET_PANEL_BASE_ADDR = 0x0024ABFC
CAMP_CEC_DRAW_CREATE_TEXT_BLOCK_ADDR = 0x00309DB8
CAMP_CEC_DRAW_CREATE_LIST_BLOCK_ADDR = 0x0031B9AC
CAMP_CEC_DRAW_SET_TEXT_ROW_ADDR = 0x0026F174
CAMP_CEC_DRAW_SET_ENTRY_TEXT_ADDR = 0x0026F474
CAMP_CEC_ROW_APPLY_TEMPLATE_ADDR = 0x0030A818
CAMP_CEC_DRAW_CREATE_SPRITE_ADDR = 0x0026F9F4
CAMP_CEC_FIELD_MENU_INIT_ADDR = 0x0026F084
CAMP_CEC_FIELD_MENU_RESET_ADDR = 0x0026F018
CAMP_CEC_DRAW_FINISH_SPRITE_ADDR = 0x0026FA70
ASD_WORK_ZERO_ADDR = 0x002C3B44
SOUND_PLAY_SE_ADDR = 0x002B8B78

CALLEE_ADDRS = {
    ASD_MEM_ALLOC_ADDR,
    ASD_MEM_ZERO_ADDR,
    ASD_TASK_CREATE_CALC_ADDR,
    ASD_TASK_CREATE_DRAW_ADDR,
    CAMP_CEC_MESSAGE_GET_ROW_ADDR,
    SCRIPT_VM_LOAD_TABLE_ADDR,
    CAMP_CEC_GET_PANEL_BASE_ADDR,
    CAMP_CEC_DRAW_CREATE_TEXT_BLOCK_ADDR,
    CAMP_CEC_DRAW_CREATE_LIST_BLOCK_ADDR,
    CAMP_CEC_DRAW_SET_TEXT_ROW_ADDR,
    CAMP_CEC_DRAW_SET_ENTRY_TEXT_ADDR,
    CAMP_CEC_ROW_APPLY_TEMPLATE_ADDR,
    CAMP_CEC_DRAW_CREATE_SPRITE_ADDR,
    CAMP_CEC_FIELD_MENU_INIT_ADDR,
    CAMP_CEC_FIELD_MENU_RESET_ADDR,
    CAMP_CEC_DRAW_FINISH_SPRITE_ADDR,
    ASD_WORK_ZERO_ADDR,
    SOUND_PLAY_SE_ADDR,
}

WORK_SIZE = 0x16C
ROW_TEMPLATE_SIZE = 0x8C
ROW_STRIDE = 0x50
GUARD_SIZE = 0x10

CANDIDATE_ADDR = 0x01000000
RODATA_ADDR = 0x01010000
RETURN_ADDR = 0x01020000

DATA_BASE = 0x02000000
DATA_SIZE = 0x00020000
ALLOC_WORK_ADDR = 0x02001000
PREFILLED_WORK_ADDR = 0x02004000
ROWS_BASE_ADDR = 0x02008000

STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = 0x08008000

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

MUTANTS = {
    "wrong_alloc_size": {
        "define": "MUTANT_WRONG_ALLOC_SIZE",
        "reference_case": "cold_zero_rows_sprite_1",
    },
    "wrong_grid_b_default": {
        "define": "MUTANT_WRONG_GRID_B_DEFAULT",
        "reference_case": "cold_mixed_rows_sprite_1",
    },
    "skip_visible_count": {
        "define": "MUTANT_SKIP_VISIBLE_COUNT",
        "reference_case": "cold_mixed_rows_sprite_1",
    },
    "wrong_se_id": {
        "define": "MUTANT_WRONG_SE_ID",
        "reference_case": "cold_zero_rows_sprite_1",
    },
}


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.decode("ascii", errors="replace")


def extract_symbol_and_rodata(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes, int]:
    """Extract symbol machine code and .rodata, applying ARM ELF relocations."""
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

    def sym_info(sym_idx: int) -> tuple[str, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, _st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        return str_data[st_name:end].decode("ascii", errors="replace"), st_value, st_shndx

    sym_offset = None
    for idx in range(symtab[5] // 16):
        s_name, s_val, _s_shndx = sym_info(idx)
        if s_name == symbol:
            sym_offset = s_val
            break
    if sym_offset is None:
        raise ValueError(f"candidate symbol missing: {symbol}")

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing in detailed map: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    rel_count = 0
    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            if not (sym_offset <= r_off < sym_offset + len(mutable)):
                continue
            local_off = r_off - sym_offset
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
                    f"unresolved relocation at 0x{local_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                orig = struct.unpack_from("<I", mutable, local_off)[0]
                struct.pack_into("<I", mutable, local_off, (sym_base + orig) & 0xFFFFFFFF)
                rel_count += 1
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{local_off:x}")

    return bytes(mutable), rodata, rel_count


def validate_candidate_code(code: bytes) -> None:
    cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    instructions = list(cs.disasm(code, CANDIDATE_ADDR))
    if not instructions:
        raise ValueError("candidate has no executable ARM instructions")
    has_exit = any(
        (ins.mnemonic == "pop" and "pc" in ins.op_str)
        or (ins.mnemonic == "bx")
        or (ins.mnemonic == "b" and ins.op_str.startswith("0x"))
        for ins in instructions
    )
    if not has_exit:
        raise ValueError("candidate lacks a return or tail-branch instruction")


def compile_candidate(
    source: Path,
    output_dir: Path,
    *,
    name: str = "candidate",
    extra_defines: list[str] | None = None,
) -> tuple[bytes, bytes, dict[str, Any]]:
    compile_src = source
    if extra_defines:
        compile_src = output_dir / f"{name}.cpp"
        prefix = "".join(f"#define {d} 1\n" for d in extra_defines)
        compile_src.write_text(prefix + source.read_text(encoding="utf-8"), encoding="utf-8")
    obj = output_dir / f"{name}.o"
    result = compile_tu_armv6k(compile_src, obj, ROOT)
    (output_dir / f"{name}.compile.log").write_text(
        result.stdout + "\n" + result.stderr, encoding="utf-8"
    )
    if result.returncode != 0:
        raise RuntimeError(f"candidate compile failed ({result.returncode}): {result.stderr}")
    code, rodata, rel_count = extract_symbol_and_rodata(
        obj, "h18_002d7410_candidate", CANDIDATE_ADDR, RODATA_ADDR
    )
    validate_candidate_code(code)
    if name == "candidate":
        (output_dir / "candidate.bin").write_bytes(code)
        (output_dir / "candidate.rodata.bin").write_bytes(rodata)
    return code, rodata, {
        "compiled_size": len(code),
        "rodata_size": len(rodata),
        "slot_size": FUNC_SIZE,
        "fits_slot": len(code) <= FUNC_SIZE,
        "size_delta": len(code) - FUNC_SIZE,
        "relocation_count": rel_count,
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "code_sha256": hashlib.sha256(code).hexdigest(),
    }


def run_case(
    orig_code: bytes,
    cand_code: bytes,
    cand_rodata: bytes,
    *,
    is_candidate: bool,
    initial_work_ptr: int,
    prefill_byte: int | None,
    r0_arg: int,
    row_flags: list[int],
    create_sprite_ret: int,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00400000)
    uc.mem_map(0x01000000, 0x00100000)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(STACK_BASE, STACK_SIZE)

    entry = CANDIDATE_ADDR if is_candidate else FUNC_ADDR
    if is_candidate:
        uc.mem_write(CANDIDATE_ADDR, cand_code)
        if cand_rodata:
            uc.mem_write(RODATA_ADDR, cand_rodata)
    else:
        uc.mem_write(FUNC_ADDR, orig_code)

    uc.mem_write(GLOBAL_WORK_PTR_ADDR, struct.pack("<I", initial_work_ptr))
    if initial_work_ptr != 0:
        fill = prefill_byte if prefill_byte is not None else 0
        uc.mem_write(initial_work_ptr - GUARD_SIZE, b"\xCC" * GUARD_SIZE)
        uc.mem_write(initial_work_ptr, bytes([fill]) * WORK_SIZE)
        uc.mem_write(initial_work_ptr + WORK_SIZE, b"\xCC" * GUARD_SIZE)

    for idx in range(13):
        row_addr = ROWS_BASE_ADDR + idx * ROW_STRIDE
        uc.mem_write(row_addr, b"\x00" * ROW_STRIDE)
        flag = row_flags[idx] if idx < len(row_flags) else 0
        uc.mem_write(row_addr + 0x48, struct.pack("<H", flag & 0xFFFF))

    uc.reg_write(A.UC_ARM_REG_R0, r0_arg)
    uc.reg_write(A.UC_ARM_REG_R1, 0x11111111)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    uc.reg_write(A.UC_ARM_REG_R12, 0x12121212)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, sentinel in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, sentinel)

    trace: list[dict[str, Any]] = []
    draw_count = 0
    text_block_count = 0
    table_count = 0
    last_pc = [entry]

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user_data: Any) -> None:
        nonlocal draw_count, text_block_count, table_count
        last_pc[0] = addr
        if addr not in CALLEE_ADDRS:
            return
        sp = u.reg_read(A.UC_ARM_REG_SP)
        lr = u.reg_read(A.UC_ARM_REG_LR)
        r0 = u.reg_read(A.UC_ARM_REG_R0)
        r1 = u.reg_read(A.UC_ARM_REG_R1)
        r2 = u.reg_read(A.UC_ARM_REG_R2)
        r3 = u.reg_read(A.UC_ARM_REG_R3)

        if addr == ASD_MEM_ALLOC_ADDR:
            stack0 = struct.unpack_from("<I", u.mem_read(sp, 4), 0)[0]
            trace.append(
                {
                    "fn": "AsdMem_Alloc",
                    "align": r0,
                    "heap": r1,
                    "flags": r2,
                    "size": r3,
                    "count": stack0,
                }
            )
            u.mem_write(ALLOC_WORK_ADDR - GUARD_SIZE, b"\xCC" * GUARD_SIZE)
            u.mem_write(ALLOC_WORK_ADDR, b"\xAA" * max(WORK_SIZE, r3))
            u.mem_write(ALLOC_WORK_ADDR + max(WORK_SIZE, r3), b"\xCC" * GUARD_SIZE)
            u.reg_write(A.UC_ARM_REG_R0, ALLOC_WORK_ADDR)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_MEM_ZERO_ADDR:
            work_ptr = struct.unpack_from("<I", u.mem_read(GLOBAL_WORK_PTR_ADDR, 4), 0)[0]
            trace.append(
                {
                    "fn": "AsdMem_Zero",
                    "is_work_ptr": r0 == work_ptr,
                    "size": r1,
                }
            )
            u.mem_write(r0, b"\x00" * r1)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_TASK_CREATE_CALC_ADDR:
            cb, arg5, arg6 = struct.unpack_from("<3I", u.mem_read(sp, 12), 0)
            trace.append(
                {
                    "fn": "AsdTask_CreateCalc",
                    "name": read_cstr(u, r0),
                    "prio": r1,
                    "arg2": r2,
                    "arg3": r3,
                    "cb": cb,
                    "arg5": arg5,
                    "arg6": arg6,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, 0x20010000)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_TASK_CREATE_DRAW_ADDR:
            draw_count += 1
            cb, arg5, arg6, parent = struct.unpack_from("<4I", u.mem_read(sp, 16), 0)
            trace.append(
                {
                    "fn": "AsdTask_CreateDraw",
                    "name": read_cstr(u, r0),
                    "prio": r1,
                    "arg2": r2,
                    "arg3": r3,
                    "cb": cb,
                    "arg5": arg5,
                    "arg6": arg6,
                    "parent": parent,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, 0x20020000 + draw_count * 0x100)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_MESSAGE_GET_ROW_ADDR:
            trace.append({"fn": "CampCecMessage_GetRow", "idx": r0})
            clamped = min(r0, 12)
            u.reg_write(A.UC_ARM_REG_R0, ROWS_BASE_ADDR + clamped * ROW_STRIDE)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == SCRIPT_VM_LOAD_TABLE_ADDR:
            table_count += 1
            work_ptr = struct.unpack_from("<I", u.mem_read(GLOBAL_WORK_PTR_ADDR, 4), 0)[0]
            trace.append(
                {
                    "fn": "ScriptVm_LoadTable",
                    "path": read_cstr(u, r0),
                    "out_offset": r1 - work_ptr,
                    "flags": r2,
                }
            )
            u.mem_write(r1, struct.pack("<I", 0x30000000 + table_count))
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_GET_PANEL_BASE_ADDR:
            trace.append({"fn": "CampCec_GetPanelBase"})
            u.reg_write(A.UC_ARM_REG_R0, 0x20050000)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_DRAW_CREATE_TEXT_BLOCK_ADDR:
            text_block_count += 1
            trace.append({"fn": "CampCecDraw_CreateTextBlock"})
            u.reg_write(A.UC_ARM_REG_R0, 0x20030000 + text_block_count * 0x100)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_DRAW_CREATE_LIST_BLOCK_ADDR:
            trace.append({"fn": "CampCecDraw_CreateListBlock"})
            u.reg_write(A.UC_ARM_REG_R0, 0x20040000)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_DRAW_SET_TEXT_ROW_ADDR:
            trace.append({"fn": "CampCecDraw_SetTextRow", "text_block": r0, "row": r1})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_DRAW_SET_ENTRY_TEXT_ADDR:
            trace.append(
                {
                    "fn": "CampCecDraw_SetEntryText",
                    "list_block": r0,
                    "row": r1,
                    "mbm": r2,
                }
            )
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_ROW_APPLY_TEMPLATE_ADDR:
            trace.append(
                {
                    "fn": "CampCecRow_ApplyTemplate",
                    "row": r0,
                    "template_nonnull": r1 != 0,
                }
            )
            pattern = bytes(((i * 7 + (r0 & 0xFF)) & 0xFF) for i in range(ROW_TEMPLATE_SIZE))
            u.mem_write(r1, pattern)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_DRAW_CREATE_SPRITE_ADDR:
            trace.append({"fn": "CampCecDraw_CreateSprite", "panel_base": r0})
            u.reg_write(A.UC_ARM_REG_R0, create_sprite_ret & 0xFFFFFFFF)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_FIELD_MENU_INIT_ADDR:
            tpl_hash = hashlib.sha256(bytes(u.mem_read(r1, ROW_TEMPLATE_SIZE))).hexdigest()
            trace.append(
                {
                    "fn": "CampCecFieldMenu_Init",
                    "panel_base": r0,
                    "template_sha256": tpl_hash,
                }
            )
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_FIELD_MENU_RESET_ADDR:
            trace.append({"fn": "CampCecFieldMenu_Reset", "panel_base": r0})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_DRAW_FINISH_SPRITE_ADDR:
            trace.append({"fn": "CampCecDraw_FinishSprite", "panel_base": r0, "arg1": r1})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_WORK_ZERO_ADDR:
            work_ptr = struct.unpack_from("<I", u.mem_read(GLOBAL_WORK_PTR_ADDR, 4), 0)[0]
            trace.append({"fn": "AsdWork_Zero", "offset": r0 - work_ptr, "size": r1})
            u.mem_write(r0, b"\x00" * r1)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == SOUND_PLAY_SE_ADDR:
            trace.append({"fn": "Sound_PlaySE", "se_id": r0})
            u.reg_write(A.UC_ARM_REG_PC, lr)

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    try:
        uc.emu_start(entry, RETURN_ADDR, count=4000)
    except unicorn.UcError as exc:
        raise RuntimeError(
            f"Unicorn error (is_candidate={is_candidate}): {exc} at {last_pc[0]:#x}"
        ) from exc

    if uc.reg_read(A.UC_ARM_REG_PC) != RETURN_ADDR:
        raise RuntimeError(f"did not return to RETURN_ADDR; last PC={last_pc[0]:#x}")

    work_ptr = struct.unpack_from("<I", uc.mem_read(GLOBAL_WORK_PTR_ADDR, 4), 0)[0]
    work_bytes = bytes(uc.mem_read(work_ptr, WORK_SIZE)) if work_ptr else b""
    guard_ok = (
        work_ptr != 0
        and bytes(uc.mem_read(work_ptr - GUARD_SIZE, GUARD_SIZE)) == b"\xCC" * GUARD_SIZE
        and bytes(uc.mem_read(work_ptr + WORK_SIZE, GUARD_SIZE)) == b"\xCC" * GUARD_SIZE
    )

    return {
        "work_ptr_nonzero": work_ptr != 0,
        "work_bytes_hex": work_bytes.hex(),
        "visible_count": struct.unpack_from("<I", work_bytes, 0x148)[0] if work_bytes else -1,
        "guard_ok": guard_ok,
        "trace": trace,
        "sp_restored": uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT,
        "callee_saved_restored": [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS,
    }


def compare_runs(orig_res: dict[str, Any], cand_res: dict[str, Any]) -> dict[str, Any]:
    abi_ok = bool(
        orig_res["sp_restored"]
        and orig_res["callee_saved_restored"]
        and cand_res["sp_restored"]
        and cand_res["callee_saved_restored"]
    )
    trace_ok = orig_res["trace"] == cand_res["trace"]
    memory_ok = orig_res["work_bytes_hex"] == cand_res["work_bytes_hex"]
    guard_ok = bool(orig_res["guard_ok"] and cand_res["guard_ok"])
    passed = abi_ok and trace_ok and memory_ok and guard_ok and cand_res["work_ptr_nonzero"]
    return {
        "pass": passed,
        "abi_ok": abi_ok,
        "trace_ok": trace_ok,
        "memory_ok": memory_ok,
        "guard_ok": guard_ok,
    }


def run_suite(output_dir: Path) -> dict[str, Any]:
    orig_code = BIN.read_bytes()[CODE_BIN_OFFSET : CODE_BIN_OFFSET + FUNC_SIZE]
    if len(orig_code) != FUNC_SIZE:
        raise RuntimeError(f"unexpected original slice size: {len(orig_code)}")

    cand_code, cand_rodata, cand_meta = compile_candidate(SRC, output_dir, name="candidate")

    cases_spec = [
        {
            "name": "cold_zero_rows_sprite_1",
            "initial_work_ptr": 0,
            "prefill_byte": None,
            "r0_arg": 0xDEADBEEF,
            "row_flags": [0] * 12,
            "create_sprite_ret": 1,
        },
        {
            "name": "cold_mixed_rows_sprite_1",
            "initial_work_ptr": 0,
            "prefill_byte": None,
            "r0_arg": 0x12345678,
            "row_flags": [1, 0, 2, 0, 0, 3, 0, 0, 0, 0, 0, 4],
            "create_sprite_ret": 1,
        },
        {
            "name": "warm_mixed_rows_sprite_0",
            "initial_work_ptr": PREFILLED_WORK_ADDR,
            "prefill_byte": 0xA5,
            "r0_arg": 0,
            "row_flags": [0, 5, 0, 6, 0, 0, 0, 7, 0, 0, 0, 0],
            "create_sprite_ret": 0,
        },
        {
            "name": "warm_all_rows_sprite_1",
            "initial_work_ptr": PREFILLED_WORK_ADDR,
            "prefill_byte": 0x5A,
            "r0_arg": 0,
            "row_flags": [1] * 12,
            "create_sprite_ret": 1,
        },
    ]

    cases: list[dict[str, Any]] = []
    failures: list[str] = []
    orig_by_name: dict[str, dict[str, Any]] = {}
    spec_by_name = {spec["name"]: spec for spec in cases_spec}

    for spec in cases_spec:
        orig_res = run_case(
            orig_code,
            cand_code,
            cand_rodata,
            is_candidate=False,
            initial_work_ptr=spec["initial_work_ptr"],
            prefill_byte=spec["prefill_byte"],
            r0_arg=spec["r0_arg"],
            row_flags=spec["row_flags"],
            create_sprite_ret=spec["create_sprite_ret"],
        )
        cand_res = run_case(
            orig_code,
            cand_code,
            cand_rodata,
            is_candidate=True,
            initial_work_ptr=spec["initial_work_ptr"],
            prefill_byte=spec["prefill_byte"],
            r0_arg=spec["r0_arg"],
            row_flags=spec["row_flags"],
            create_sprite_ret=spec["create_sprite_ret"],
        )
        orig_by_name[spec["name"]] = orig_res
        cmp_res = compare_runs(orig_res, cand_res)
        if not cmp_res["pass"]:
            failures.append(spec["name"])
        cases.append(
            {
                "name": spec["name"],
                **cmp_res,
                "visible_count": cand_res["visible_count"],
                "callee_count": len(cand_res["trace"]),
            }
        )

    negative_controls: dict[str, Any] = {}
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for m_name, m_cfg in MUTANTS.items():
            m_define = m_cfg["define"]
            ref_name = m_cfg["reference_case"]
            ref_spec = spec_by_name[ref_name]
            m_code, m_rodata, m_meta = compile_candidate(
                SRC, tmp_dir, name=m_name, extra_defines=[m_define]
            )
            m_res = run_case(
                orig_code,
                m_code,
                m_rodata,
                is_candidate=True,
                initial_work_ptr=ref_spec["initial_work_ptr"],
                prefill_byte=ref_spec["prefill_byte"],
                r0_arg=ref_spec["r0_arg"],
                row_flags=ref_spec["row_flags"],
                create_sprite_ret=ref_spec["create_sprite_ret"],
            )
            m_cmp = compare_runs(orig_by_name[ref_name], m_res)
            negative_controls[m_name] = {
                "define": m_define,
                "reference_case": ref_name,
                "compiled_size": m_meta["compiled_size"],
                "detected": not m_cmp["pass"],
                "trace_ok": m_cmp["trace_ok"],
                "memory_ok": m_cmp["memory_ok"],
            }
            if m_cmp["pass"]:
                failures.append(f"mutant_undetected:{m_name}")

    report = {
        "function": "CampCecView_func_002d7410",
        "address_range": f"0x{FUNC_ADDR:08X}..0x{FUNC_END:08X}",
        "orig_size": FUNC_SIZE,
        "orig_sha256": hashlib.sha256(orig_code).hexdigest(),
        "candidate_meta": cand_meta,
        "case_count": len(cases),
        "cases": cases,
        "negative_controls": negative_controls,
        "failures": failures,
        "passed": len(failures) == 0,
    }
    (output_dir / "differential.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for CampCecView_func_002d7410 (0x002D7410..0x002D7804)."
    )
    parser.add_argument(
        "--output",
        "--output-dir",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write compiled artifacts and differential.json.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow writing into an existing output directory.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    output_dir: Path = args.output_dir
    if output_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {output_dir}", file=sys.stderr)
        return 1
    output_dir.mkdir(parents=True, exist_ok=True)
    report = run_suite(output_dir)
    meta = report["candidate_meta"]
    print(
        f"h18_002d7410: passed={report['passed']} cases={report['case_count']} "
        f"size={meta['compiled_size']}+{meta['rodata_size']} B (slot {meta['slot_size']} B) "
        f"mutants_detected={sum(1 for m in report['negative_controls'].values() if m['detected'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
