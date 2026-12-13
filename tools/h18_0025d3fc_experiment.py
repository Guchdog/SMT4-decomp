#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0025D3FC (Ui_BattleCommandMenu)."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_0025d3fc_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0025d3fc/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0025D3FC
FUNC_END = 0x0025F09C
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 7328 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
WORK_ADDR = DATA_ADDR + 0x00000        # 0x6000 bytes
CURSOR_ADDR = DATA_ADDR + 0x08000      # 0x0400 bytes
UI_STATE_ADDR = DATA_ADDR + 0x09000    # 0x5000 bytes (+0x44A8)
PARTY_ADDR = DATA_ADDR + 0x10000       # 0x1000 bytes
RENDER_BASE_ADDR = DATA_ADDR + 0x12000 # +0x130C
LAYOUT_NODES_ADDR = DATA_ADDR + 0x14000
SUB_COORDS_ADDR = DATA_ADDR + 0x18000
STR_BUF_ADDR = DATA_ADDR + 0x19000
CALLBACK_STUB_ADDR = DATA_ADDR + 0x1A000
INFO_BUF_ADDR = DATA_ADDR + 0x1B000

GLOBAL_44EA00 = 0x0044EA00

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
]
CALLEE_VFP_SENTINELS = [0x3FF0000000000000 + i * 0x0001000100010001 for i in range(2)]

CALLEE_ADDRS = [
    0x0023DE14,
    0x0024504C,
    0x0025CDF8,
    0x0025CE3C,
    0x0025CE6C,
    0x0025CE8C,
    0x0025CEC4,
    0x0028D27C,
    0x0028D4F0,
    0x0028D58C,
    0x0028FDE4,
    0x00290C38,
    0x002931CC,
    0x00293C98,
    0x00297F40,
    0x0029A418,
    0x0029ABC0,
    0x0029AC70,
    0x0029D8E4,
    0x0029D8FC,
    0x0029F0F4,
    0x0029F248,
    0x0029F260,
    0x002A89E4,
    0x002A8A08,
    0x002B6F74,
    0x002B70F0,
    0x002B9364,
    0x002BCFF0,
    0x002BE16C,
    0x002BE548,
    0x002BE77C,
    0x002BE7FC,
    0x002BE828,
    0x002BEF70,
    0x002BEF7C,
    0x002BF460,
    0x002BF6D0,
    0x002BF710,
    0x002C0BA8,
]

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


def s16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if (v & 0x8000) else v


def u32_to_f32(v: int) -> float:
    return round(struct.unpack("<f", struct.pack("<I", v & 0xFFFFFFFF))[0], 5)


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.hex()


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
            obj, "h18_0025d3fc_candidate", INJECT_ADDR, RODATA_ADDR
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

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Initialize work struct (0x6000 bytes)
    mode_305c = case.get("mode_305c", 0)
    state_3048 = case.get("state_3048", 8)
    uc.mem_write(WORK_ADDR + 0x305C, struct.pack("<i", mode_305c))
    uc.mem_write(WORK_ADDR + 0x3048, struct.pack("<i", state_3048))
    uc.mem_write(WORK_ADDR + 0x3044, struct.pack("<i", case.get("limit_3044", 3)))
    uc.mem_write(WORK_ADDR + 0x307E, struct.pack("<B", case.get("visible_307e", 1)))
    uc.mem_write(WORK_ADDR + 0x340C, struct.pack("<I", CURSOR_ADDR))
    uc.mem_write(WORK_ADDR + 0x644, struct.pack("<f", case.get("sel_alpha", 0.85)))

    limit = case.get("cursor_count", 4)
    for i in range(8):
        uc.mem_write(WORK_ADDR + i * 0x8C + 0xE78, struct.pack("<f", 0.3 + i * 0.08))
        uc.mem_write(WORK_ADDR + i * 2 + 0x572C, struct.pack("<h", 30 + i))
    uc.mem_write(WORK_ADDR + limit * 0x8C + 0xDEC, struct.pack("<I", case.get("scale_bits", 0x3F800000)))

    for m in range(4):
        uc.mem_write(WORK_ADDR + m * 2 + 0x38F4, struct.pack("<h", case.get("gate_38f4", 1)))
        for r in range(12):
            uc.mem_write(WORK_ADDR + m * 16 + r * 2 + 0x341A, struct.pack("<h", 100 + m * 10 + r))

    for r in range(12):
        uc.mem_write(WORK_ADDR + r * 2 + 0x3480, struct.pack("<h", 200 + r))

    uc.mem_write(WORK_ADDR + 0x5726, struct.pack("<3h", 11, 22, 33))

    work_before = bytes(uc.mem_read(WORK_ADDR, 0x6000))

    # UI state (+0x44A8)
    uc.mem_write(UI_STATE_ADDR + 0x44A8, struct.pack("<I", case.get("ui_flags", 0)))

    # Party & slot lookup table
    uc.mem_write(PARTY_ADDR + 0x46, struct.pack("<H", case.get("party_46", 9)))
    uc.mem_write(PARTY_ADDR + 0x200 + mode_305c, struct.pack("<b", 2))
    uc.mem_write(INFO_BUF_ADDR + 0x0A, struct.pack("<B", case.get("demon_shoot", 0)))

    # Render state slots (+0x12AC and +0x130C)
    uc.mem_write(GLOBAL_44EA00, struct.pack("<I", RENDER_BASE_ADDR))
    for slot_off in (0x12AC, 0x130C):
        s_addr = RENDER_BASE_ADDR + slot_off
        uc.mem_write(s_addr + 0x00, struct.pack("<I", case.get("rs_index", 1)))
        uc.mem_write(s_addr + 0x08, struct.pack("<4I", 0, case.get("rs_init_val", 0), 0, 0))
        uc.mem_write(s_addr + 0x18, struct.pack("<B", case.get("rs_dirty", 0)))
        uc.mem_write(s_addr + 0x1C, struct.pack("<I", CALLBACK_STUB_ADDR))

    # Layout nodes & sub-coords
    uc.mem_write(SUB_COORDS_ADDR, struct.pack("<2h", 140, 24))
    for nid in range(0x200):
        n_addr = LAYOUT_NODES_ADDR + nid * 16
        nx = (nid & 0x3F) - 8
        ny = ((nid >> 2) & 0x3F) - 4
        uc.mem_write(n_addr + 0x08, struct.pack("<2hI", nx, ny, SUB_COORDS_ADDR))

    # Strings
    uc.mem_write(STR_BUF_ADDR + 0x00, b"SKILL\x00")
    uc.mem_write(STR_BUF_ADDR + 0x20, b"ITEM\x00")
    uc.mem_write(STR_BUF_ADDR + 0x40, b"TALK\x00")

    # Stubs
    for addr in CALLEE_ADDRS:
        if addr == 0x002BE7FC:
            uc.mem_write(addr, struct.pack("<HH", 0x4770, 0x4770))
        else:
            uc.mem_write(addr, BX_LR_BYTES)
    uc.mem_write(CALLBACK_STUB_ADDR, BX_LR_BYTES)

    trace: list[list[Any]] = []
    disabled_items = set(case.get("disabled_items", []))
    slot_mask = case.get("slot_mask", [1, 1, 1, 1, 1, 1])

    def stack_args(n: int) -> list[int]:
        sp = uc.reg_read(A.UC_ARM_REG_SP)
        return list(struct.unpack(f"<{n}I", bytes(uc.mem_read(sp, 4 * n))))

    def on_callee(uc_inst: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)

        if addr == 0x0023DE14:
            ret = case.get("gate_23de14", 0)
            trace.append(["battle_0023de14", ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0024504C:
            ret = 0x55
            trace.append(["camp_0024504c", r0 & 0xFFFF, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0025CDF8:
            trace.append(["camp_0025cdf8", r0 & 0xFF])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x40)
        elif addr == 0x0025CE3C:
            ret = 0 if (s32(r1) & 1) else 1
            trace.append(["func_0025ce3c", s32(r0), s32(r1), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0025CE6C:
            ret = 0x22
            trace.append(["script_0025ce6c", ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0025CE8C:
            ret = case.get("has_shoot", 1)
            trace.append(["script_0025ce8c", ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0025CEC4:
            ret = 0x11
            trace.append(["script_0025cec4", ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0028D27C:
            ret = 1 if s32(r0) in disabled_items else 0
            trace.append(["camp_0028d27c", s32(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0028D4F0:
            ret = 0x301
            trace.append(["camp_0028d4f0", r0 == UI_STATE_ADDR, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0028D58C:
            ret = 0x310 + s32(r1)
            trace.append(["camp_0028d58c", r0 == UI_STATE_ADDR, s32(r1), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0028FDE4:
            ret = (s32(r0) & 0xF) + 3
            trace.append(["camp_0028fde4", s32(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x00290C38:
            sa = stack_args(12)
            trace.append([
                "camp_00290c38",
                r0 == CURSOR_ADDR,
                s32(r1),
                s32(r2),
                r3,
                *sa[:7],
                s16(sa[7]),
                s16(sa[8]),
                s16(sa[9]),
                sa[10],
                sa[11],
            ])
        elif addr == 0x002931CC:
            idx = s32(r0) - 0x2E
            ret = slot_mask[idx] if 0 <= idx < len(slot_mask) else 0
            trace.append(["battle_002931cc", s32(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x00293C98:
            trace.append(["ui_00293c98"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, UI_STATE_ADDR)
        elif addr == 0x00297F40:
            ret = case.get("disp_mode", 1)
            trace.append(["camp_00297f40", r0 == WORK_ADDR, s32(r1), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029A418:
            sa = stack_args(1)
            trace.append(["func_0029a418", s32(r0), s32(r1), s32(r2), s32(r3), sa[0]])
        elif addr == 0x0029ABC0:
            ret = (s32(r0) & 0x1F) + 5
            trace.append(["battle_0029abc0", s32(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029AC70:
            ret = (s32(r0) & 0x1F) + s32(r1) + 2
            trace.append(["battle_0029ac70", s32(r0), s32(r1), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029D8E4:
            ret = case.get("cursor_count", 4)
            trace.append(["camp_0029d8e4", r0 == CURSOR_ADDR, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029D8FC:
            ret = case.get("touch_status", 0)
            trace.append(["ui_0029d8fc", s16(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029F0F4:
            ret = case.get("total_rows", 4)
            trace.append(["camp_0029f0f4", r0 == CURSOR_ADDR, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029F248:
            ret = case.get("sel_row", 1)
            trace.append(["camp_0029f248", r0 == CURSOR_ADDR, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029F260:
            ret = case.get("scroll_off", 0)
            trace.append(["camp_0029f260", r0 == CURSOR_ADDR, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x002A89E4:
            trace.append(["camp_002a89e4", s32(r0)])
            uc_inst.reg_write(A.UC_ARM_REG_R0, PARTY_ADDR)
        elif addr == 0x002A8A08:
            ret = (PARTY_ADDR + 0x200 - 0x9107) & 0xFFFFFFFF
            trace.append(["camp_002a8a08"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x002B6F74:
            sa = stack_args(2)
            trace.append(["camp_002b6f74", s32(r0), s32(r1), s32(r2), r3, sa[0], sa[1]])
        elif addr == 0x002B70F0:
            trace.append(["func_002b70f0", s32(r0), s32(r1), s32(r2), r3])
        elif addr == 0x002B9364:
            trace.append(["camp_002b9364", r0 & 0xFFFF])
            uc_inst.reg_write(A.UC_ARM_REG_R0, INFO_BUF_ADDR)
        elif addr == 0x002BCFF0:
            trace.append(["engine_002bcff0", s32(r0)])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x00)
        elif addr == 0x002BE16C:
            sa = stack_args(4)
            fmt_hex = read_cstr(uc_inst, sa[2])
            val = 0 if fmt_hex == "2a" else s32(sa[3])
            trace.append(["engine_002be16c", r0, s32(r1), s32(r2), r3, sa[0], sa[1], fmt_hex, val])
        elif addr == 0x002BE548:
            sa = stack_args(1)
            trace.append(["script_002be548", s32(r0), s32(r1), s32(r2), r3, sa[0]])
        elif addr == 0x002BE77C:
            txt_hex = read_cstr(uc_inst, r2)
            s_vals = [
                u32_to_f32(uc_inst.reg_read(reg))
                for reg in (A.UC_ARM_REG_S0, A.UC_ARM_REG_S1, A.UC_ARM_REG_S2, A.UC_ARM_REG_S3, A.UC_ARM_REG_S4)
            ]
            trace.append(["ui_002be77c", r0, r1, txt_hex] + s_vals)
        elif addr == 0x002BE7FC:
            fmt_hex = read_cstr(uc_inst, r1)
            if fmt_hex == "2573":
                src_hex = read_cstr(uc_inst, r2)
                out_bytes = bytes.fromhex(src_hex) + b"\x00"
            else:
                out_bytes = bytes.fromhex(fmt_hex) + b"\x00"
            uc_inst.mem_write(r0, out_bytes)
            trace.append(["ui_002be7fc", fmt_hex, out_bytes[:-1].hex()])
            lr = uc_inst.reg_read(A.UC_ARM_REG_LR)
            cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
            if lr & 1:
                uc_inst.reg_write(A.UC_ARM_REG_CPSR, cpsr | 0x20)
            else:
                uc_inst.reg_write(A.UC_ARM_REG_CPSR, cpsr & ~0x20)
            uc_inst.reg_write(A.UC_ARM_REG_PC, lr & ~1)
        elif addr == 0x002BE828:
            trace.append(["script_002be828", s32(r0), r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x20)
        elif addr == 0x002BEF70:
            val = -5 if r0 == WORK_ADDR + 0x6B0 else 4
            trace.append(["shop_002bef70", r0 - WORK_ADDR, val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif addr == 0x002BEF7C:
            val = 11 if r0 == WORK_ADDR + 0x6B0 else 7
            trace.append(["ui_002bef7c", r0 - WORK_ADDR, val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif addr == 0x002BF460:
            sa = stack_args(2)
            trace.append(["ui_002bf460", r0, r1, r2, s32(r3), s32(sa[0]), sa[1]])
        elif addr == 0x002BF6D0:
            trace.append(["camp_002bf6d0", r0, r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, LAYOUT_NODES_ADDR + (r1 & 0x1FF) * 16)
        elif addr == 0x002BF710:
            alpha = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            trace.append(["ui_002bf710", alpha])
        elif addr == 0x002C0BA8:
            ret = case.get("flag_525", 0)
            trace.append(["script_002c0ba8", r0, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == CALLBACK_STUB_ADDR:
            trace.append(["render_callback", r0])

    for addr in CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=CALLBACK_STUB_ADDR, end=CALLBACK_STUB_ADDR)

    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)

    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_REGS, CALLEE_SENTINELS))
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS))
    )
    work_readonly_ok = bytes(uc.mem_read(WORK_ADDR, 0x6000)) == work_before
    rs_12ac = bytes(uc.mem_read(RENDER_BASE_ADDR + 0x12AC, 0x20))
    rs_130c = bytes(uc.mem_read(RENDER_BASE_ADDR + 0x130C, 0x20))

    return {
        "abi_ok": abi_ok,
        "work_readonly_ok": work_readonly_ok,
        "rs_12ac": rs_12ac.hex(),
        "rs_130c": rs_130c.hex(),
        "trace": trace,
    }


def build_cases() -> list[dict[str, Any]]:
    return [
        {
            "name": "gate_blocked_mode0",
            "mode_305c": 0,
            "gate_23de14": 1,
        },
        {
            "name": "hidden_307e_zero",
            "mode_305c": 1,
            "visible_307e": 0,
        },
        {
            "name": "state_10_clamp_limit_no_detail",
            "mode_305c": 0,
            "state_3048": 0x10,
            "limit_3044": 1,
            "cursor_count": 5,
            "disp_mode": 1,
        },
        {
            "name": "disp1_mode0_flynn_flag525_flags40",
            "mode_305c": 0,
            "state_3048": 8,
            "scale_bits": 0x3F800000,
            "disp_mode": 1,
            "has_shoot": 1,
            "flag_525": 1,
            "ui_flags": 0x40,
            "cursor_count": 4,
            "sel_row": 1,
            "scroll_off": 0,
        },
        {
            "name": "disp1_mode1_demon_shoot_and_scrollbar",
            "mode_305c": 1,
            "state_3048": 0x0A,
            "scale_bits": 0x3F800000,
            "disp_mode": 1,
            "demon_shoot": 1,
            "ui_flags": 0,
            "cursor_count": 4,
            "sel_row": 2,
            "total_rows": 7,
        },
        {
            "name": "disp1_mode2_highlight_and_touch",
            "mode_305c": 2,
            "state_3048": 0x12,
            "scale_bits": 0x3F800000,
            "disp_mode": 1,
            "touch_status": 1,
            "cursor_count": 3,
            "sel_row": 0,
        },
        {
            "name": "disp2_flags40_and_dirty_rs",
            "mode_305c": 0,
            "state_3048": 0x0C,
            "scale_bits": 0x3F800000,
            "disp_mode": 2,
            "ui_flags": 0x40,
            "rs_dirty": 1,
            "cursor_count": 3,
            "sel_row": 1,
        },
        {
            "name": "disp7_items_enabled_and_disabled",
            "mode_305c": 0,
            "state_3048": 8,
            "scale_bits": 0x3F800000,
            "disp_mode": 7,
            "disabled_items": [201],
            "cursor_count": 3,
            "sel_row": 1,
        },
        {
            "name": "disp3_talk_flags1000",
            "mode_305c": 0,
            "state_3048": 8,
            "scale_bits": 0x3F800000,
            "disp_mode": 3,
            "ui_flags": 0x1000,
            "cursor_count": 3,
            "sel_row": 1,
        },
        {
            "name": "disp3_talk_filtered_slots",
            "mode_305c": 0,
            "state_3048": 8,
            "scale_bits": 0x3F800000,
            "disp_mode": 3,
            "ui_flags": 0,
            "slot_mask": [1, 0, 1, 0, 1, 1],
            "cursor_count": 3,
            "sel_row": 2,
        },
    ]


def run_differential(output_dir: Path, image_path: Path = BIN) -> dict[str, Any]:
    image = image_path.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    cases = build_cases()

    results = []
    failures = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        passed = (
            orig["abi_ok"]
            and cand["abi_ok"]
            and orig["work_readonly_ok"]
            and cand["work_readonly_ok"]
            and orig["rs_12ac"] == cand["rs_12ac"]
            and orig["rs_130c"] == cand["rs_130c"]
            and orig["trace"] == cand["trace"]
        )
        entry = {
            "name": case["name"],
            "pass": passed,
            "abi_ok": cand["abi_ok"],
            "work_readonly_ok": cand["work_readonly_ok"],
            "trace_len": len(cand["trace"]),
        }
        results.append(entry)
        if not passed:
            failures.append(case["name"])

    mutants = [
        ("mutant_skip_gate_detected", ["H18_MUTANT_SKIP_GATE"]),
        ("mutant_wrong_base_node_detected", ["H18_MUTANT_WRONG_BASE_NODE"]),
        ("mutant_wrong_render_slot_detected", ["H18_MUTANT_WRONG_RENDER_SLOT"]),
        ("mutant_wrong_alpha_detected", ["H18_MUTANT_WRONG_ALPHA"]),
        ("mutant_wrong_scrollbar_thresh_detected", ["H18_MUTANT_WRONG_SCROLLBAR_THRESH"]),
    ]
    neg_controls: dict[str, bool] = {}
    for label, defs in mutants:
        m_code, m_rodata, _ = compile_candidate(defs)
        detected = False
        for case in cases:
            orig = execute_case(image, None, b"", case)
            mut = execute_case(image, m_code, m_rodata, case)
            if (
                orig["trace"] != mut["trace"]
                or orig["rs_12ac"] != mut["rs_12ac"]
                or orig["rs_130c"] != mut["rs_130c"]
            ):
                detected = True
                break
        neg_controls[label] = detected

    report = {
        "target_address": f"0x{FUNC_ADDR:08x}",
        "target_symbol": "Ui_BattleCommandMenu",
        "original_size_bytes": ORIG_SIZE,
        "candidate_size_bytes": meta["candidate_size_bytes"],
        "rodata_size_bytes": meta["rodata_size_bytes"],
        "source_sha256": meta["source_sha256"],
        "object_sha256": meta["object_sha256"],
        "candidate_sha256": meta["candidate_sha256"],
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": neg_controls,
    }

    output_dir.mkdir(parents=True, exist_ok=True)
    (output_dir / "differential.json").write_text(
        json.dumps(report, indent=2), encoding="utf-8"
    )
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Output directory for differential.json",
    )
    p.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow overwriting an existing output directory",
    )
    return p.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    if args.output_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {args.output_dir}", file=sys.stderr)
        return 1
    report = run_differential(args.output_dir)
    ok = not report["failures"] and all(report["negative_controls"].values())
    print(
        f"0x{FUNC_ADDR:08x}: cases={report['case_count']} "
        f"failures={len(report['failures'])} "
        f"cand_size={report['candidate_size_bytes']}B "
        f"neg_controls={all(report['negative_controls'].values())}"
    )
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
