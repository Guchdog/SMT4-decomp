#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0024c828 (Battle Target-Selection Helper)."""
from __future__ import annotations

import argparse
import hashlib
import json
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

SRC = ROOT / "experiments/semantic_equivalence/h18_0024c828_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0024c828-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0024C828
FUNC_END = 0x0024D648
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 3616 bytes

INJECT_ADDR = 0x00500000
INJECT_SIZE = 0x00010000
RODATA_ADDR = 0x00520000
RODATA_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
CTX_ADDR = DATA_ADDR + 0x0000
WORK_ADDR = DATA_ADDR + 0x0100
SLOT_ADDR = DATA_ADDR + 0x3000
INPUT_ADDR = DATA_ADDR + 0x4000
ACTOR_STATE_ADDR = DATA_ADDR + 0x4100
ROW_ADDR = DATA_ADDR + 0x4400
UI_ADDR = DATA_ADDR + 0x5000
ACTORS_ADDR = DATA_ADDR + 0x10000

ACTOR_COUNT = 0x6D
ACTOR_STRIDE = 0x288
ACTORS_BYTES = ACTOR_COUNT * ACTOR_STRIDE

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

ALL_VFP_REGS = [
    A.UC_ARM_REG_D0,
    A.UC_ARM_REG_D1,
    A.UC_ARM_REG_D2,
    A.UC_ARM_REG_D3,
    A.UC_ARM_REG_D4,
    A.UC_ARM_REG_D5,
    A.UC_ARM_REG_D6,
    A.UC_ARM_REG_D7,
] + CALLEE_VFP_REGS

CALLEE_SYMBOLS: dict[str, int] = {
    "script_vm_func_00229b2c": 0x00229B2C,
    "script_vm_func_0023ec3c": 0x0023EC3C,
    "camp_func_002475e4": 0x002475E4,
    "script_vm_func_0027eb98": 0x0027EB98,
    "_ZN4smt46script23script_vm_func_0027eb98EPNS0_19ScriptBattleContextE": 0x0027EB98,
    "ui_func_00293c98": 0x00293C98,
    "camp_func_002b4854": 0x002B4854,
    "script_vm_func_003c8608": 0x003C8608,
    "script_vm_func_003cf3d4": 0x003CF3D4,
    "script_vm_func_003cfa28": 0x003CFA28,
    "script_vm_func_003d038c": 0x003D038C,
    "battle_func_003d0e18": 0x003D0E18,
    "script_vm_func_003d11f8": 0x003D11F8,
}
CALLEE_ADDRS = sorted(CALLEE_SYMBOLS.values())
BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


def s16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if (v & 0x8000) else v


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

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_name_by_idx(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
            if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                if s_name not in CALLEE_SYMBOLS:
                    raise ValueError(f"unexpected external call {s_name!r} at 0x{r_off:x}")
                callee_addr = CALLEE_SYMBOLS[s_name]
                insn = struct.unpack_from("<I", mutable, r_off)[0]
                pc = target_addr + r_off + 8
                disp = callee_addr - pc
                if disp < -0x02000000 or disp >= 0x02000000:
                    raise ValueError(f"branch out of range to {s_name} at 0x{r_off:x}: {disp:#x}")
                imm24 = (disp >> 2) & 0x00FFFFFF
                struct.pack_into("<I", mutable, r_off, (insn & 0xFF000000) | imm24)
            elif r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                if sec_name == ".text" or s_name == ".text":
                    sym_base = target_addr + s_val
                elif s_shndx in rodata_map:
                    sym_base = rodata_addr + rodata_map[s_shndx] + s_val
                else:
                    raise ValueError(
                        f"unresolved abs relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                    )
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
            obj, "h18_0024c828_candidate", INJECT_ADDR, RODATA_ADDR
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

    text_size = max(0x00400000, ((len(image) + 0xFFF) // 0x1000) * 0x1000)
    uc.mem_map(CODE_BASE, text_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Context, Work, Slot, Input, ActorState, Row, UI
    uc.mem_write(CTX_ADDR, struct.pack("<I", WORK_ADDR))
    uc.mem_write(WORK_ADDR + 0x1FC0, struct.pack("<I", ACTORS_ADDR))

    uc.mem_write(SLOT_ADDR + 0x20, struct.pack("<I", INPUT_ADDR))
    uc.mem_write(SLOT_ADDR + 0x28, struct.pack("<I", ACTOR_STATE_ADDR))
    uc.mem_write(SLOT_ADDR + 0x2C, struct.pack("<H", case.get("actor_index", 0) & 0xFFFF))

    uc.mem_write(INPUT_ADDR, struct.pack("<I", case.get("input_flags", 0)))
    uc.mem_write(ACTOR_STATE_ADDR + 0x14C, struct.pack("<h", case.get("command_id", 0)))
    uc.mem_write(ACTOR_STATE_ADDR + 0x14E, struct.pack("<h", case.get("unit_id", 10)))

    uc.mem_write(ROW_ADDR + 0x62, struct.pack("<H", case.get("row_target_count", 0)))
    uc.mem_write(ROW_ADDR + 0x6A, struct.pack("<B", case.get("row_flags", 0)))
    uc.mem_write(UI_ADDR + 0x1FC4, struct.pack("<H", case.get("ui_panel", 0)))

    # Populate actors
    for idx, actor_spec in enumerate(case.get("actors", [])):
        if idx >= ACTOR_COUNT:
            break
        base = ACTORS_ADDR + idx * ACTOR_STRIDE
        uc.mem_write(base + 0x000, struct.pack("<I", actor_spec.get("flags", 0)))
        uc.mem_write(base + 0x06E, struct.pack("<h", actor_spec.get("slot", idx)))
        uc.mem_write(base + 0x0CE, struct.pack("<H", actor_spec.get("target_id", 0)))
        uc.mem_write(base + 0x1B8, struct.pack("<h", actor_spec.get("rank_key", 0)))
        uc.mem_write(base + 0x1C6, struct.pack("<H", actor_spec.get("party_mask", 0)))
        for g_idx, g_val in actor_spec.get("group", {}).items():
            uc.mem_write(base + 0x072 + g_idx * 2, struct.pack("<h", g_val))
        for l_idx, l_val in actor_spec.get("lane", {}).items():
            uc.mem_write(base + 0x1F2 + l_idx * 2, struct.pack("<H", l_val))

    call_log: list[tuple[int, tuple[int, ...]]] = []
    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_BYTES)

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)

        if address == 0x0027EB98:
            call_log.append((address, (r0,)))
            uc_inst.reg_write(A.UC_ARM_REG_R0, SLOT_ADDR)
        elif address == 0x002475E4:
            call_log.append((address, (r1, r2)))
            out_val = case.get("camp_2475e4_out", 0) & 0xFFFF
            uc_inst.mem_write(r0, struct.pack("<H", out_val))
            uc_inst.reg_write(A.UC_ARM_REG_R0, out_val)
        elif address == 0x003D0E18:
            sp_cur = uc_inst.reg_read(A.UC_ARM_REG_SP)
            out_result_ptr = struct.unpack("<I", bytes(uc_inst.mem_read(sp_cur, 4)))[0]
            call_log.append((address, (r0, r1, s32(r2))))
            uc_inst.mem_write(r3, struct.pack("<i", case.get("d0e18_flag", 0)))
            uc_inst.mem_write(out_result_ptr, struct.pack("<i", case.get("d0e18_result", 0)))
        elif address == 0x002B4854:
            call_log.append((address, (s32(r0),)))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ROW_ADDR)
        elif address == 0x003C8608:
            call_log.append((address, ()))
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("c8608_ret", 0))
        elif address == 0x003D11F8:
            call_log.append((address, (r0, s32(r1))))
        elif address == 0x0023EC3C:
            call_log.append((address, (r0,)))
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("roll", 0))
        elif address == 0x00293C98:
            call_log.append((address, ()))
            uc_inst.reg_write(A.UC_ARM_REG_R0, UI_ADDR)
        elif address == 0x003D038C:
            call_log.append((address, (r0, s32(r1))))
        elif address in (0x003CF3D4, 0x00229B2C, 0x003CFA28):
            call_log.append((address, (r0,)))

    for addr in CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=addr, end=addr)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for idx, reg in enumerate(ALL_VFP_REGS):
        val = 0x3FF0000000000000 + idx * 0x0001000100010001
        uc.reg_write(reg, val)
    if hasattr(A, "UC_ARM_REG_FPSCR"):
        uc.reg_write(A.UC_ARM_REG_FPSCR, 0)

    uc.reg_write(A.UC_ARM_REG_R0, CTX_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, case.get("mode", 0) & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, case.get("param", 0) & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)

    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    regs_after = [uc.reg_read(r) for r in CALLEE_REGS]
    vfp_callee_after = [uc.reg_read(r) for r in CALLEE_VFP_REGS]
    vfp_all_after = [uc.reg_read(r) for r in ALL_VFP_REGS]
    fpscr_after = uc.reg_read(A.UC_ARM_REG_FPSCR) if hasattr(A, "UC_ARM_REG_FPSCR") else 0
    abi_ok = (
        sp_after == SP_INIT
        and regs_after == CALLEE_SENTINELS
        and vfp_callee_after == [0x3FF0000000000000 + (8 + i) * 0x0001000100010001 for i in range(8)]
    )

    actor_flags = [
        struct.unpack_from("<I", uc.mem_read(ACTORS_ADDR + i * ACTOR_STRIDE, 4))[0]
        for i in range(ACTOR_COUNT)
    ]
    selected_bytes = list(uc.mem_read(SLOT_ADDR + 0x38, ACTOR_COUNT))

    return {
        "abi_ok": abi_ok,
        "vfp_all": vfp_all_after,
        "fpscr": fpscr_after,
        "actor_flags": actor_flags,
        "selected": selected_bytes,
        "calls": call_log,
    }


def _std_actors() -> list[dict[str, Any]]:
    # 5 diverse actors + 1 filtered-out slots
    return [
        {"slot": -1, "flags": 0x01, "rank_key": 5, "party_mask": 0x03, "target_id": 7, "group": {0: 2, 1: -2}, "lane": {0: 1 << 10, 1: 3 << 10}},
        {"slot": 1, "flags": 0x01, "rank_key": 300, "party_mask": 0x01, "target_id": 7, "group": {0: 3, 1: 0}, "lane": {0: 3 << 10, 1: 1 << 10}},
        {"slot": 2, "flags": 0x11, "rank_key": 100, "party_mask": 0x02, "target_id": 9, "group": {0: -1, 1: 4}, "lane": {0: 4 << 10, 1: 2 << 10}},
        {"slot": 3, "flags": 0x21, "rank_key": 50, "party_mask": 0x04, "target_id": 7, "group": {0: 0, 1: -3}, "lane": {0: 1 << 10, 1: 4 << 10}},
        {"slot": 4, "flags": 0x01, "rank_key": 200, "party_mask": 0x08, "target_id": 12, "group": {0: 5, 1: -1}, "lane": {0: 2 << 10, 1: 5 << 10}},
        {"slot": 5, "flags": 0x41, "rank_key": 1, "party_mask": 0x0F, "target_id": 7, "group": {0: 9}, "lane": {0: 2 << 10}},
        {"slot": 6, "flags": 0x00, "rank_key": 1, "party_mask": 0x0F, "target_id": 7, "group": {0: 9}, "lane": {0: 2 << 10}},
    ]


def build_cases() -> list[dict[str, Any]]:
    actors = _std_actors()
    return [
        {"name": "cmd0_mode0_noop", "command_id": 0, "mode": 0, "actors": actors},
        {"name": "cmd0_mode28_oob", "command_id": 0, "mode": 28, "actors": actors},
        {"name": "cmd1_flag0_res0", "command_id": 1, "input_flags": 0x00, "camp_2475e4_out": 0, "mode": 2, "actors": actors},
        {"name": "cmd1_flag10_res1_early", "command_id": 1, "input_flags": 0x10, "camp_2475e4_out": 5, "mode": 2, "actors": actors},
        {"name": "cmd2_early_result_2", "command_id": 2, "unit_id": 12, "d0e18_flag": 1, "d0e18_result": 2, "mode": 3, "actors": actors},
        {"name": "cmd3_normal_result_0", "command_id": 3, "unit_id": 14, "d0e18_flag": 0, "d0e18_result": 0, "c8608_ret": 1, "mode": 4, "actors": actors},
        {"name": "cmd8_nonzero_target_count", "command_id": 8, "unit_id": 20, "row_target_count": 3, "d0e18_flag": 1, "d0e18_result": 0, "mode": 2, "actors": actors},
        {"name": "cmd8_zero_target_count_flag10_row80", "command_id": 8, "unit_id": 21, "row_target_count": 0, "input_flags": 0x10, "row_flags": 0x80, "mode": 2, "actors": actors},
        {"name": "cmd11_direct_polarity", "command_id": 11, "input_flags": 0x10, "mode": 3, "actors": actors},
        {"name": "mode1_sel_ge3_roll_lt_1e", "command_id": 0, "c8608_ret": 1, "mode": 1, "roll": 0x10, "actors": actors},
        {"name": "mode1_sel_ge3_roll_lt_41", "command_id": 0, "c8608_ret": 1, "mode": 1, "roll": 0x25, "actors": actors},
        {"name": "mode1_sel_ge3_roll_ge_41", "command_id": 0, "c8608_ret": 1, "mode": 1, "roll": 0x50, "actors": actors},
        {"name": "mode1_sel_lt3_panel_ne2", "command_id": 0, "c8608_ret": 0, "ui_panel": 1, "mode": 1, "roll": 0x10, "actors": actors},
        {"name": "mode1_sel_lt3_panel2_roll_lt28", "command_id": 0, "c8608_ret": 0, "ui_panel": 2, "mode": 1, "roll": 0x22, "actors": actors},
        {"name": "mode1_sel_lt3_panel2_roll_ge28", "command_id": 0, "c8608_ret": 0, "ui_panel": 2, "mode": 1, "roll": 0x30, "actors": actors},
        {"name": "mode5_min_rank", "command_id": 0, "c8608_ret": 1, "mode": 5, "actors": actors},
        {"name": "mode5_empty_fallback", "command_id": 0, "mode": 5, "actors": []},
        {"name": "mode6_max_rank", "command_id": 0, "c8608_ret": 1, "mode": 6, "actors": actors},
        {"name": "mode6_empty_fallback", "command_id": 0, "mode": 6, "actors": []},
        {"name": "mode7_party_mask_set", "command_id": 0, "c8608_ret": 1, "mode": 7, "param": 2, "roll": 0, "actors": actors},
        {"name": "mode8_party_mask_clear", "command_id": 0, "c8608_ret": 1, "mode": 8, "param": 0, "roll": 0, "actors": actors},
        {"name": "mode9_party_mask_set", "command_id": 0, "c8608_ret": 1, "mode": 9, "param": 3, "roll": 0, "actors": actors},
        {"name": "mode10_party_mask_clear", "command_id": 0, "c8608_ret": 1, "mode": 10, "param": 2, "roll": 1, "actors": actors},
        {"name": "mode11_flag20_set", "command_id": 0, "c8608_ret": 1, "mode": 11, "roll": 0, "actors": actors},
        {"name": "mode12_flag20_clear", "command_id": 0, "c8608_ret": 1, "mode": 12, "roll": 1, "actors": actors},
        {"name": "mode13_target_eq", "command_id": 0, "c8608_ret": 1, "mode": 13, "param": 7, "roll": 1, "actors": actors},
        {"name": "mode14_target_ne", "command_id": 0, "c8608_ret": 1, "mode": 14, "param": 7, "roll": 0, "actors": actors},
        {"name": "mode15_self_index", "command_id": 0, "mode": 15, "actor_index": 2, "actors": actors},
        {"name": "mode16_exclude_self", "command_id": 0, "c8608_ret": 1, "mode": 16, "actor_index": 1, "roll": 0, "actors": actors},
        {"name": "mode17_lane_3", "command_id": 0, "c8608_ret": 1, "mode": 17, "param": 0, "roll": 0, "actors": actors},
        {"name": "mode18_lane_4", "command_id": 11, "input_flags": 0x10, "mode": 18, "param": 0, "roll": 0, "actors": actors},
        {"name": "mode19_lane_1", "command_id": 0, "c8608_ret": 1, "mode": 19, "param": 0, "roll": 0, "actors": actors},
        {"name": "mode20_lane_2", "command_id": 0, "c8608_ret": 1, "mode": 20, "param": 0, "roll": 0, "actors": actors},
        {"name": "mode21_lane_ne3", "command_id": 0, "c8608_ret": 1, "mode": 21, "param": 0, "roll": 0, "actors": actors},
        {"name": "mode22_lane_ne4", "command_id": 0, "c8608_ret": 1, "mode": 22, "param": 0, "roll": 1, "actors": actors},
        {"name": "mode23_lane_ne1", "command_id": 0, "c8608_ret": 1, "mode": 23, "param": 0, "roll": 1, "actors": actors},
        {"name": "mode24_lane_ne2", "command_id": 0, "c8608_ret": 1, "mode": 24, "param": 0, "roll": 0, "actors": actors},
        {"name": "mode25_group_pos", "command_id": 0, "c8608_ret": 1, "mode": 25, "param": 0, "roll": 1, "actors": actors},
        {"name": "mode26_group_neg", "command_id": 0, "c8608_ret": 1, "mode": 26, "param": 1, "roll": 0, "actors": actors},
        {"name": "mode27_lane_other", "command_id": 0, "c8608_ret": 1, "mode": 27, "param": 0, "roll": 0, "actors": actors},
    ]


def run_differential(
    image: bytes, cand_code: bytes, cand_rodata: bytes, cases: list[dict[str, Any]]
) -> list[dict[str, Any]]:
    results = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        vfp_ok = orig["vfp_all"] == cand["vfp_all"] and orig["fpscr"] == cand["fpscr"]
        passed = (
            orig["actor_flags"] == cand["actor_flags"]
            and orig["selected"] == cand["selected"]
            and orig["calls"] == cand["calls"]
            and orig["abi_ok"]
            and cand["abi_ok"]
            and vfp_ok
        )
        results.append(
            {
                "name": case["name"],
                "pass": passed,
                "abi_ok": orig["abi_ok"] and cand["abi_ok"],
                "vfp_ok": vfp_ok,
                "call_count": len(orig["calls"]),
                "orig": orig if not passed else None,
                "cand": cand if not passed else None,
            }
        )
    return results


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential.json",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow writing into an existing output directory",
    )
    args = parser.parse_args()

    out_dir: Path = args.output_dir
    if out_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {out_dir}", file=sys.stderr)
        return 2
    out_dir.mkdir(parents=True, exist_ok=True)

    image = BIN.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    cases = build_cases()
    results = run_differential(image, cand_code, cand_rodata, cases)
    failures = [r for r in results if not r["pass"]]

    mutant_defs = [
        ("MUTANT_INVERT_CASE1_POLARITY", "mutant_invert_case1_polarity_detected"),
        ("MUTANT_SKIP_EARLY_OUT_RESULT_2", "mutant_skip_early_out_result_2_detected"),
        ("MUTANT_MODE1_WRONG_PANEL_THRESHOLD", "mutant_mode1_wrong_panel_threshold_detected"),
    ]
    mutants: dict[str, bool] = {}
    for define, key in mutant_defs:
        m_code, m_rodata, _ = compile_candidate([define])
        m_res = run_differential(image, m_code, m_rodata, cases)
        mutants[key] = any(not r["pass"] for r in m_res)

    report = {
        "target_address": "0x0024c828",
        "original_size_bytes": ORIG_SIZE,
        **meta,
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": mutants,
    }
    (out_dir / "differential.json").write_text(
        json.dumps(report, indent=2), encoding="utf-8"
    )

    if failures or not all(mutants.values()):
        print(
            json.dumps(
                {"failures": len(failures), "negative_controls": mutants}, indent=2
            ),
            file=sys.stderr,
        )
        return 1
    print(
        f"PASS: {len(results)}/{len(results)} cases matched, "
        f"size={meta['candidate_size_bytes']}+{meta['rodata_size_bytes']} B (orig {ORIG_SIZE} B), "
        f"mutants={sum(mutants.values())}/{len(mutants)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
