#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001FFAF4..0x001FFF20 (CampCec_func_001ffaf4)."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_001ffaf4_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/batch-h18/h18-001ffaf4-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x001FFAF4
FUNC_END = 0x001FFF20
FUNC_SIZE = FUNC_END - FUNC_ADDR  # 1068 bytes
CODE_BIN_OFFSET = FUNC_ADDR - CODE_BASE  # 0x000FFAF4

GLOBAL_WORK_PTR_ADDR = 0x0043DAA8

ASD_MEM_ALLOC_ADDR = 0x002C4B84
ASD_MEM_ZERO_ADDR = 0x002C4B30
ASD_TASK_CREATE_CALC_ADDR = 0x002C5978
ASD_TASK_CREATE_DRAW_ADDR = 0x002C4C00
CAMP_CEC_IS_MODE_ONE_ADDR = 0x0035A238
CAMP_CEC_IS_MODE_ZERO_ADDR = 0x0035A1A0
SCRIPT_VM_LOAD_TABLE_ADDR = 0x00297704
SOUND_PLAY_SE_ADDR = 0x002B8B78
CAMP_CEC_SETUP_INPUT_ADDR = 0x00257BF0
STATUS_INIT_ENVIRONMENT_ADDR = 0x002D72C4
SOUND_SET_SEQUENCE_STATE_ADDR = 0x001A7F30
SOUND_REQUEST_BGM_ADDR = 0x002A0640
RUN_WIN_INIT_ADDR = 0x002027DC
RUN_WIN_OPEN_DEFAULT_ADDR = 0x0032FEF4
UI_INPUT_SET_MODE_ADDR = 0x0026B7EC
UI_INPUT_SET_MODE_B_ADDR = 0x002594CC
ASD_WORK_ALLOC_ADDR = 0x002C34A4
ASD_MEMORY_ALLOC_SMALL_ADDR = 0x002C23F8
ASD_HEAP_INIT_ADDR = 0x002BCF34
ASD_THREAD_CREATE_ADDR = 0x002BCE50
ASD_KERNEL_ABORT_ADDR = 0x002C5468

CALLEE_ADDRS = {
    ASD_MEM_ALLOC_ADDR,
    ASD_MEM_ZERO_ADDR,
    ASD_TASK_CREATE_CALC_ADDR,
    ASD_TASK_CREATE_DRAW_ADDR,
    CAMP_CEC_IS_MODE_ONE_ADDR,
    CAMP_CEC_IS_MODE_ZERO_ADDR,
    SCRIPT_VM_LOAD_TABLE_ADDR,
    SOUND_PLAY_SE_ADDR,
    CAMP_CEC_SETUP_INPUT_ADDR,
    STATUS_INIT_ENVIRONMENT_ADDR,
    SOUND_SET_SEQUENCE_STATE_ADDR,
    SOUND_REQUEST_BGM_ADDR,
    RUN_WIN_INIT_ADDR,
    RUN_WIN_OPEN_DEFAULT_ADDR,
    UI_INPUT_SET_MODE_ADDR,
    UI_INPUT_SET_MODE_B_ADDR,
    ASD_WORK_ALLOC_ADDR,
    ASD_MEMORY_ALLOC_SMALL_ADDR,
    ASD_HEAP_INIT_ADDR,
    ASD_THREAD_CREATE_ADDR,
    ASD_KERNEL_ABORT_ADDR,
}

WORK_SIZE = 0xD7C
THREAD_BUFFER_SIZE = 0x1000
HEAP_SIZE = 0x18
GUARD_SIZE = 0x10

CANDIDATE_ADDR = 0x01000000
RODATA_ADDR = 0x01010000
RETURN_ADDR = 0x01020000

DATA_BASE = 0x02000000
DATA_SIZE = 0x00020000
ALLOC_WORK_ADDR = 0x02001000
PREFILLED_WORK_ADDR = 0x02004000
THREAD_BUFFER_ADDR = 0x02008000
HEAP_ADDR = 0x0200C000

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
    "wrong_thread_affinity": {
        "define": "MUTANT_WRONG_THREAD_AFFINITY",
        "reference_case": "cold_mode0_thread_ok",
    },
    "wrong_alloc_size": {
        "define": "MUTANT_WRONG_ALLOC_SIZE",
        "reference_case": "cold_mode0_thread_ok",
    },
    "wrong_mode1_state": {
        "define": "MUTANT_WRONG_MODE1_STATE",
        "reference_case": "cold_mode1_tables",
    },
    "wrong_abort_mask": {
        "define": "MUTANT_WRONG_ABORT_MASK",
        "reference_case": "cold_mode0_thread_masked_neg",
    },
}


def to_s32(val: int) -> int:
    val &= 0xFFFFFFFF
    return val - 0x100000000 if (val & 0x80000000) else val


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
        obj, "h18_001ffaf4_candidate", CANDIDATE_ADDR, RODATA_ADDR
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
    mode_one_ret: int,
    mode_zero_ret: int,
    thread_create_ret: int,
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
    table_count = 0
    used_thread_buffer = False
    used_heap = False
    last_pc = [entry]

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user_data: Any) -> None:
        nonlocal draw_count, table_count, used_thread_buffer, used_heap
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
        elif addr == CAMP_CEC_IS_MODE_ONE_ADDR:
            trace.append({"fn": "CampCec_IsModeOne"})
            u.reg_write(A.UC_ARM_REG_R0, mode_one_ret & 0xFFFFFFFF)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_IS_MODE_ZERO_ADDR:
            trace.append({"fn": "CampCec_IsModeZero"})
            u.reg_write(A.UC_ARM_REG_R0, mode_zero_ret & 0xFFFFFFFF)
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
        elif addr == SOUND_PLAY_SE_ADDR:
            trace.append({"fn": "Sound_PlaySE", "se_id": r0})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == CAMP_CEC_SETUP_INPUT_ADDR:
            trace.append({"fn": "CampCec_SetupInput", "arg": r0})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == STATUS_INIT_ENVIRONMENT_ADDR:
            work_ptr = struct.unpack_from("<I", u.mem_read(GLOBAL_WORK_PTR_ADDR, 4), 0)[0]
            trace.append({"fn": "Status_InitEnvironment", "env_offset": r0 - work_ptr})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == SOUND_SET_SEQUENCE_STATE_ADDR:
            trace.append({"fn": "Sound_SetSequenceState", "state": r0})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == SOUND_REQUEST_BGM_ADDR:
            trace.append({"fn": "Sound_RequestBgm", "bgm_id": r0, "arg1": r1, "fade": r2})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == RUN_WIN_INIT_ADDR:
            trace.append({"fn": "RunWin_Init"})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == RUN_WIN_OPEN_DEFAULT_ADDR:
            trace.append({"fn": "RunWin_OpenDefault"})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == UI_INPUT_SET_MODE_ADDR:
            trace.append({"fn": "UiInput_SetMode", "mode": r0})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == UI_INPUT_SET_MODE_B_ADDR:
            trace.append({"fn": "UiInput_SetModeB", "mode": r0})
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_WORK_ALLOC_ADDR:
            align2, count = struct.unpack_from("<2I", u.mem_read(sp, 8), 0)
            trace.append(
                {
                    "fn": "AsdWork_Alloc",
                    "align": r0,
                    "heap": r1,
                    "flags": r2,
                    "size": r3,
                    "align2": align2,
                    "count": count,
                }
            )
            used_thread_buffer = True
            u.mem_write(THREAD_BUFFER_ADDR - GUARD_SIZE, b"\xCC" * GUARD_SIZE)
            u.mem_write(THREAD_BUFFER_ADDR, b"\x55" * max(THREAD_BUFFER_SIZE, r3))
            u.mem_write(THREAD_BUFFER_ADDR + max(THREAD_BUFFER_SIZE, r3), b"\xCC" * GUARD_SIZE)
            u.reg_write(A.UC_ARM_REG_R0, THREAD_BUFFER_ADDR)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_MEMORY_ALLOC_SMALL_ADDR:
            trace.append({"fn": "AsdMemory_AllocSmall", "size": r0})
            used_heap = True
            u.mem_write(HEAP_ADDR - GUARD_SIZE, b"\xCC" * GUARD_SIZE)
            u.mem_write(HEAP_ADDR, b"\xBB" * max(HEAP_SIZE, r0))
            u.mem_write(HEAP_ADDR + max(HEAP_SIZE, r0), b"\xCC" * GUARD_SIZE)
            u.reg_write(A.UC_ARM_REG_R0, HEAP_ADDR)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_HEAP_INIT_ADDR:
            pre_zeroed = bytes(u.mem_read(r0, 0x11)) == (b"\x00" * 0x11)
            trace.append(
                {
                    "fn": "AsdHeap_Init",
                    "is_heap_ptr": r0 == HEAP_ADDR,
                    "is_buffer_ptr": r1 == THREAD_BUFFER_ADDR,
                    "size": r2,
                    "pre_zeroed_17_bytes": pre_zeroed,
                }
            )
            u.mem_write(r0 + 0x08, struct.pack("<II", 0x400, 0x800))
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_THREAD_CREATE_ADDR:
            work_ptr = struct.unpack_from("<I", u.mem_read(GLOBAL_WORK_PTR_ADDR, 4), 0)[0]
            stack_size, prio, affinity_u32, flags = struct.unpack_from("<4I", u.mem_read(sp, 16), 0)
            desc_words = list(struct.unpack_from("<4I", u.mem_read(r1, 16), 0))
            thread_arg_val = struct.unpack_from("<I", u.mem_read(r3, 4), 0)[0]
            trace.append(
                {
                    "fn": "AsdThread_Create",
                    "out_offset": r0 - work_ptr,
                    "desc_words": desc_words,
                    "entry": r2,
                    "thread_arg_is_work": thread_arg_val == work_ptr,
                    "stack_size": stack_size,
                    "prio": prio,
                    "affinity": to_s32(affinity_u32),
                    "flags": flags,
                }
            )
            u.mem_write(r0, struct.pack("<II", 0x40000001, 0x40000002))
            u.reg_write(A.UC_ARM_REG_R0, thread_create_ret & 0xFFFFFFFF)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_KERNEL_ABORT_ADDR:
            trace.append({"fn": "AsdKernel_AbortOnFailure", "result": to_s32(r0)})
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
    if used_thread_buffer:
        guard_ok = (
            guard_ok
            and bytes(uc.mem_read(THREAD_BUFFER_ADDR - GUARD_SIZE, GUARD_SIZE))
            == b"\xCC" * GUARD_SIZE
            and bytes(uc.mem_read(THREAD_BUFFER_ADDR + THREAD_BUFFER_SIZE, GUARD_SIZE))
            == b"\xCC" * GUARD_SIZE
        )
    if used_heap:
        guard_ok = (
            guard_ok
            and bytes(uc.mem_read(HEAP_ADDR - GUARD_SIZE, GUARD_SIZE)) == b"\xCC" * GUARD_SIZE
            and bytes(uc.mem_read(HEAP_ADDR + HEAP_SIZE, GUARD_SIZE)) == b"\xCC" * GUARD_SIZE
        )

    return {
        "work_ptr_nonzero": work_ptr != 0,
        "work_bytes_hex": work_bytes.hex(),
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
            "name": "cold_mode0_thread_ok",
            "initial_work_ptr": 0,
            "prefill_byte": None,
            "r0_arg": 0xDEADBEEF,
            "mode_one_ret": 0,
            "mode_zero_ret": 1,
            "thread_create_ret": 0,
        },
        {
            "name": "warm_mode0_prefilled_work",
            "initial_work_ptr": PREFILLED_WORK_ADDR,
            "prefill_byte": 0x5A,
            "r0_arg": 0x12345678,
            "mode_one_ret": 0,
            "mode_zero_ret": 1,
            "thread_create_ret": 0,
        },
        {
            "name": "cold_mode0_thread_masked_neg",
            "initial_work_ptr": 0,
            "prefill_byte": None,
            "r0_arg": 0,
            "mode_one_ret": 0,
            "mode_zero_ret": 1,
            "thread_create_ret": 0x80600001,
        },
        {
            "name": "cold_mode0_thread_abort",
            "initial_work_ptr": 0,
            "prefill_byte": None,
            "r0_arg": 0,
            "mode_one_ret": 0,
            "mode_zero_ret": 1,
            "thread_create_ret": 0x80000001,
        },
        {
            "name": "cold_mode1_tables",
            "initial_work_ptr": 0,
            "prefill_byte": None,
            "r0_arg": 0,
            "mode_one_ret": 1,
            "mode_zero_ret": 1,
            "thread_create_ret": 0,
        },
        {
            "name": "warm_mode2_tables",
            "initial_work_ptr": PREFILLED_WORK_ADDR,
            "prefill_byte": 0xA5,
            "r0_arg": 0,
            "mode_one_ret": 0,
            "mode_zero_ret": 0,
            "thread_create_ret": 0,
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
            mode_one_ret=spec["mode_one_ret"],
            mode_zero_ret=spec["mode_zero_ret"],
            thread_create_ret=spec["thread_create_ret"],
        )
        cand_res = run_case(
            orig_code,
            cand_code,
            cand_rodata,
            is_candidate=True,
            initial_work_ptr=spec["initial_work_ptr"],
            prefill_byte=spec["prefill_byte"],
            r0_arg=spec["r0_arg"],
            mode_one_ret=spec["mode_one_ret"],
            mode_zero_ret=spec["mode_zero_ret"],
            thread_create_ret=spec["thread_create_ret"],
        )
        orig_by_name[spec["name"]] = orig_res
        cmp_res = compare_runs(orig_res, cand_res)
        if not cmp_res["pass"]:
            failures.append(spec["name"])
        cases.append(
            {
                "name": spec["name"],
                **cmp_res,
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
                mode_one_ret=ref_spec["mode_one_ret"],
                mode_zero_ret=ref_spec["mode_zero_ret"],
                thread_create_ret=ref_spec["thread_create_ret"],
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
        "function": "CampCec_func_001ffaf4",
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
        description="Offline Unicorn ARMv6K differential runner for CampCec_func_001ffaf4 (0x001FFAF4..0x001FFF20)."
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
        f"h18_001ffaf4: passed={report['passed']} cases={report['case_count']} "
        f"size={meta['compiled_size']}+{meta['rodata_size']} B (slot {meta['slot_size']} B) "
        f"mutants_detected={sum(1 for m in report['negative_controls'].values() if m['detected'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
