#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_0039b1b0 (0x0039b1b0)."""

from __future__ import annotations

import pathlib
import struct
import sys
import tempfile
import unittest

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, UC_PROT_ALL, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_0039b1b0"
ORIG_ADDR = 0x0039B1B0
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0x6000, 0xE1A0, 0x8B0C, 0xED2D, 0xD02C, 0xE24D,
    0x9E55, 0xEBFC, 0x4000, 0xE1A0, 0x000B, 0xE3A0, 0x0010, 0xE58D,
    0x0C01, 0xE286, 0x0062, 0xE280, 0x7000, 0xE3A0, 0x001C, 0xE58D,
    0x5B5C, 0xEBFA, 0x1D5A, 0xE5D4, 0x9C0D, 0xE284, 0x8A02, 0xEC90,
    0x000C, 0xE351, 0xB364, 0x059F, 0xB36C, 0x159F, 0x9AD8, 0x0D9F,
    0x9AD8, 0x0DDF, 0x9AD9, 0x1D9F, 0x9AD9, 0x1DDF, 0x3018, 0xE28D,
    0x2014, 0xE28D, 0x100B, 0xE1A0, 0x0013, 0xE3A0, 0xC475, 0xEBFA,
    0x0010, 0xE596, 0x0020, 0xE310, 0x001C, 0xE59D, 0x7001, 0x03A0,
    0x5D63, 0xEBFA, 0x1020, 0xE28D, 0x0F59, 0xE286, 0x5AC2, 0xEBFA,
    0x4000, 0xE3A0, 0xCACB, 0xED9F, 0xCACB, 0xEDDF, 0xDACB, 0xED9F,
    0xDACB, 0xEDDF, 0xA004, 0xE1A0, 0x5204, 0xE086, 0x06B2, 0xE1D5,
    0x0000, 0xE350, 0x00B7, 0x0A00, 0x001C, 0xE59D, 0x5D59, 0xEBFA,
    0x16F2, 0xE1D5, 0x0001, 0xE150, 0x00B2, 0x1A00, 0x05DA, 0xE1D9,
    0x000C, 0xE350, 0x06D4, 0xE1D5, 0x0180, 0xE086, 0x1B88, 0xE590,
    0x0B8C, 0xE590, 0x1A10, 0xEE00, 0x0A90, 0xEE00, 0x0AC0, 0xEEB8,
    0x0AE0, 0xEEF8, 0x0039, 0x0A00, 0x0A0D, 0xEE20, 0x0A8D, 0xEE60,
    0x0AC0, 0xEEBD, 0x0AE0, 0xEEFD, 0x0A10, 0xEE10, 0x1A90, 0xEE10,
    0x0070, 0xE6BF, 0x1071, 0xE6BF, 0x0A90, 0xEE00, 0x36FA, 0xE1D5,
    0x2A06, 0xEDDD, 0x26FC, 0xE1D5, 0x3A90, 0xEE01, 0x1A10, 0xEE00,
    0x2AE0, 0xEEB8, 0x0AE2, 0xEEF8, 0x2A90, 0xEE02, 0x1A05, 0xED9D,
    0x1AE1, 0xEEF8, 0x0AC0, 0xEEB8, 0x1AC1, 0xEEB8, 0x2AE2, 0xEEF8,
    0x2A89, 0xEE01, 0x0A89, 0xEE02, 0x1AC2, 0xEEFD, 0x0AC0, 0xEEBD,
    0x0A90, 0xEE11, 0x1A10, 0xEE10, 0x0070, 0xE6BF, 0x0A10, 0xEE00,
    0x1071, 0xE6BF, 0x1A90, 0xEE01, 0x2AC0, 0xEEB8, 0x0AE1, 0xEEB8,
    0x1A69, 0xEE72, 0x2A69, 0xEE30, 0x0AE1, 0xEEBD, 0x1AC2, 0xEEFD,
    0x0A10, 0xEE10, 0x1A90, 0xEE11, 0x0070, 0xE6BF, 0x0A10, 0xEE00,
    0x1071, 0xE6BF, 0x1A10, 0xEE02, 0x1AC0, 0xEEF8, 0x2AC2, 0xEEB8,
    0x0011, 0x1A00, 0x0D2E, 0xE286, 0x0003, 0xE890, 0x0A10, 0xEE00,
    0x1A90, 0xEE02, 0x3AC0, 0xEEB8, 0x0AE2, 0xEEB8, 0x2A48, 0xEE73,
    0x3A68, 0xEE30, 0x0AE2, 0xEEBD, 0x2AC3, 0xEEFD, 0x0014, 0xEA00,
    0x0AC0, 0xEEBD, 0x0AE0, 0xEEFD, 0x0A10, 0xEE10, 0x1A90, 0xEE10,
    0x0070, 0xE6BF, 0x1071, 0xE6BF, 0xFFC6, 0xEAFF, 0x0B80, 0xE596,
    0x0FA0, 0xE080, 0x00C0, 0xE1A0, 0x0A10, 0xEE00, 0x0B84, 0xE596,
    0x0FA0, 0xE080, 0x0AC0, 0xEEB8, 0x00C0, 0xE1A0, 0x0A90, 0xEE02,
    0x2AE2, 0xEEF8, 0x0A48, 0xEE30, 0x2AE8, 0xEE72, 0x0AC0, 0xEEBD,
    0x2AE2, 0xEEFD, 0xBAE0, 0xEEFC, 0x0AC0, 0xEEB8, 0xBAC1, 0xEEBC,
    0x0000, 0xE357, 0x0AE2, 0xEEF8, 0x1A4C, 0xEE30, 0x0AEC, 0xEE30,
    0x0AC1, 0xEE71, 0x0A40, 0xEE32, 0xAAE0, 0xEEBD, 0xAAC0, 0xEEFD,
    0x000B, 0x0A00, 0x001C, 0xE59D, 0x5CEE, 0xEBFA, 0x36F2, 0xE1D5,
    0x0003, 0xE150, 0x0005, 0x1A00, 0x06D8, 0xE1D5, 0x36D0, 0xE1D6,
    0x0003, 0xE150, 0x0001, 0x03A0, 0x0065, 0x05C5, 0x0000, 0x0A00,
    0xA065, 0xE5C5, 0x0065, 0xE5D5, 0x0000, 0xE350, 0x003D, 0x0A00,
    0x0069, 0xE5D5, 0x0000, 0xE350, 0x0A4D, 0x0EB0, 0x0A6D, 0x1EB0,
    0x90AA, 0xEBFC, 0x011C, 0xE59F, 0x1000, 0xE3A0, 0x5000, 0xE590,
    0x0001, 0xE3A0, 0xAAC0, 0xEBFC, 0x5A01, 0xE285, 0x5F93, 0xE285,
    0x3000, 0xE595, 0xC103, 0xE085, 0x3001, 0xE283, 0x8008, 0xE59C,
    0xC103, 0xE085, 0x3000, 0xE585, 0x0008, 0xE58C, 0x3018, 0xE5D5,
    0x0000, 0xE353, 0x0000, 0x0158, 0x0002, 0x0A00, 0x301C, 0xE595,
    0xFF33, 0xE12F, 0xA018, 0xE5C5, 0x1AEA, 0xEEB8, 0x0A09, 0xED9D,
    0x0A04, 0xEDDD, 0x0004, 0xE28D, 0x200B, 0xE1A0, 0x1013, 0xE3A0,
    0x0A01, 0xEE30, 0x0AC0, 0xEEBD, 0x0A00, 0xED8D, 0x0A03, 0xEDCD,
    0x0ACA, 0xEEF8, 0xBA02, 0xEC80, 0x0009, 0xE3A0, 0x0A08, 0xED9D,
    0x0A20, 0xEE30, 0x0AC0, 0xEEBD, 0x3A10, 0xEE10, 0x5501, 0xEBFC,
    0x0080, 0xE59F, 0x5000, 0xE590, 0x5A01, 0xE285, 0x5F93, 0xE285,
    0x0000, 0xE595, 0x1100, 0xE085, 0x0001, 0xE240, 0x1008, 0xE591,
    0x0000, 0xE585, 0x0100, 0xE085, 0x2018, 0xE5D5, 0x0008, 0xE590,
    0x0000, 0xE352, 0x0000, 0x0151, 0x0002, 0x0A00, 0x101C, 0xE595,
    0xFF31, 0xE12F, 0xA018, 0xE5C5, 0x4001, 0xE284, 0x0010, 0xE354,
    0xFF40, 0x3AFF, 0xD02C, 0xE28D, 0x8B0C, 0xECBD, 0x8FF0, 0xE8BD,
    0x1B65, 0x0000, 0x9BA6, 0x3CC4, 0x0000, 0x40E0, 0x1B8D, 0x0000,
    0x9BA6, 0x3C44, 0x0000, 0x4040, 0x0000, 0x4320, 0x0000, 0x42F0,
    0x0000, 0x3F00, 0x0000, 0x3F80, 0xEA00, 0x0044,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
STUB_ADDRS = {
    0x002C2B1C: "fn_002c2b1c",
    0x00231F58: "fn_00231f58",
    0x0024C3F8: "fn_0024c3f8",
    0x002327C4: "fn_002327c4",
    0x00231D4C: "fn_00231d4c",
    0x002327D8: "fn_002327d8",
    0x002BF710: "fn_002bf710",
    0x002C5F7C: "fn_002c5f7c",
    0x002B0908: "fn_002b0908",
    0x00820000: "stk_cb",
}

CODE_BASE = 0x00200000
CODE_SIZE = 0x00240000
GLOBAL_PTR_PAGE = 0x0044E000
GLOBAL_OBJ_ADDR = 0x00710000
MGR_ADDR = 0x00720000
PAIR_ADDR = 0x00730000
SELF_ADDR = 0x00740000
CB_PAGE = 0x00820000
STACK_TOP = 0x08001000
SENTINEL = 0x00008000


def make_test_cases() -> list[dict]:
    cases = []
    # Case 1: mode == 0xc, flags & 0x20 == 0, mixed entries (0, matching state, mismatching state, active/inactive, alpha 0/1)
    cases.append({
        "name": "mode_0c_update_flags",
        "mode": 0xC,
        "pair": (10.5, -4.25),
        "flags": 0x00,
        "self_60": 3,
        "state_ret": 7,
        "out_w": 64,
        "out_h": 32,
        "out_vec": (12.0, -6.0),
        "tok_ret": 5,
        "base_xy": (100, 80),
        "pos_table": [(40, 20), (-30, 50), (15, -10)],
        "stk_cnt": 1,
        "stk_vals": [0, 2, 0, 0],
        "stk_dirty": 0,
        "entries": [
            (0, 0, 0, 0, 0, 0, 0),
            (7, 0, 0, 3, 0, 100, -200),
            (7, 1, 0, 3, 1, -150, 250),
            (7, 2, 1, 9, 1, 50, 50),
            (8, 0, 1, 3, 0, 0, 0),
        ],
    })
    # Case 2: mode != 0xc (e.g. 0x03), flags & 0x20 != 0 (preserves entry+0x65), odd negative base_xy
    cases.append({
        "name": "mode_03_keep_flags",
        "mode": 0x03,
        "pair": (-3.5, 2.0),
        "flags": 0x20,
        "self_60": -1,
        "state_ret": 12,
        "out_w": 48,
        "out_h": 24,
        "out_vec": (-4.5, 8.25),
        "tok_ret": 2,
        "base_xy": (-101, 75),
        "pos_table": [(-15, 33), (21, -7)],
        "stk_cnt": 2,
        "stk_vals": [0, 1, 2, 0],
        "stk_dirty": 0,
        "entries": [
            (12, 0, 1, 9, 0, 100, -50),
            (12, 1, 0, -1, 1, 0, 0),
            (12, 1, 1, -1, 1, -40, 80),
        ],
    })
    # Case 3: stk_dirty = 1 and matching tok_ret == prev (tests dirty branch on push/pop)
    cases.append({
        "name": "stk_dirty_and_same_tok",
        "mode": 0xC,
        "pair": (0.0, 0.0),
        "flags": 0x00,
        "self_60": 1,
        "state_ret": 4,
        "out_w": 16,
        "out_h": 16,
        "out_vec": (0.0, 0.0),
        "tok_ret": 9,
        "base_xy": (0, 0),
        "pos_table": [(10, 10)],
        "stk_cnt": 0,
        "stk_vals": [0, 9, 0, 0],
        "stk_dirty": 1,
        "entries": [
            (4, 0, 0, 1, 1, 0, 0),
        ],
    })
    return cases


DATA_BASE = 0x00600000


def parse_elf(elf_bytes: bytes):
    e_shoff, = struct.unpack_from("<I", elf_bytes, 32)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        secs.append(struct.unpack_from("<10I", elf_bytes, off))

    shstr = secs[e_shstrndx]
    shstr_off = shstr[4]

    def sec_name(idx_off: int) -> str:
        end = elf_bytes.index(b"\x00", shstr_off + idx_off)
        return elf_bytes[shstr_off + idx_off : end].decode("ascii", "replace")

    sec_map = {sec_name(s[0]): (i, s) for i, s in enumerate(secs)}
    _, sym_sec = sec_map[".symtab"]
    _, str_sec = sec_map[".strtab"]
    str_off = str_sec[4]

    def sym_name(off: int) -> str:
        end = elf_bytes.index(b"\x00", str_off + off)
        return elf_bytes[str_off + off : end].decode("ascii", "replace")

    syms = []
    for j in range(sym_sec[5] // 16):
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", elf_bytes, sym_sec[4] + j * 16
        )
        syms.append((sym_name(st_name), st_value, st_size, st_info, st_shndx))

    return secs, sec_map, syms


def load_elf_text_and_rodata(elf_bytes: bytes):
    secs, sec_map, syms = parse_elf(elf_bytes)
    text_idx, text_sec = sec_map[".text"]
    text = bytearray(elf_bytes[text_sec[4] : text_sec[4] + text_sec[5]])

    sec_addrs = {text_idx: CAND_BASE}
    sec_bufs = {text_idx: text}
    next_data = DATA_BASE
    for name, (idx, sec) in sec_map.items():
        if idx == text_idx:
            continue
        if (sec[2] & 0x2) and sec[5] > 0:
            next_data = (next_data + 15) & ~15
            sec_addrs[idx] = next_data
            if sec[1] == 8:
                sec_bufs[idx] = bytearray(sec[5])
            else:
                sec_bufs[idx] = bytearray(elf_bytes[sec[4] : sec[4] + sec[5]])
            next_data += sec[5]

    for rname, (ridx, rsec) in sec_map.items():
        if rsec[1] != 9:
            continue
        target_idx = None
        if rname == ".rel.text":
            target_idx = text_idx
        elif rname.startswith(".rel.") and rname[4:] in sec_map:
            target_idx = sec_map[rname[4:]][0]
        if target_idx is None or target_idx not in sec_addrs:
            continue

        buf = sec_bufs[target_idx]
        for j in range(rsec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", elf_bytes, rsec[4] + j * 8)
            rtype = r_info & 0xFF
            rsym = r_info >> 8
            if rtype == 42:
                continue
            sname, sval, _, _, shndx = syms[rsym]
            if shndx in sec_addrs:
                target = sec_addrs[shndx] + sval
            else:
                target = 0x00100000

            place = sec_addrs[target_idx] + r_off
            if rtype in (28, 29):
                word = struct.unpack_from("<I", buf, r_off)[0]
                imm = ((target - (place + 8)) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, r_off, (word & 0xFF000000) | imm)
            elif rtype == 2:
                addend = struct.unpack_from("<i", buf, r_off)[0]
                struct.pack_into("<I", buf, r_off, (target + addend) & 0xFFFFFFFF)
            elif rtype == 43:
                word = struct.unpack_from("<I", buf, r_off)[0]
                lo = target & 0xFFFF
                imm = ((lo & 0xF000) << 4) | (lo & 0x0FFF)
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | imm)
            elif rtype == 44:
                word = struct.unpack_from("<I", buf, r_off)[0]
                hi = (target >> 16) & 0xFFFF
                imm = ((hi & 0xF000) << 4) | (hi & 0x0FFF)
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | imm)
            else:
                raise RuntimeError(f"Unhandled relocation type {rtype} for {sname}")

    func_off = None
    func_size = 0
    for sname, sval, ssize, _, shndx in syms:
        if sname == FUNC_NAME and shndx == text_idx:
            func_off = sval
            func_size = ssize
            break
    if func_off is None:
        raise RuntimeError(f"{FUNC_NAME} not found in ELF")

    extra_sections = [(sec_addrs[idx], bytes(buf)) for idx, buf in sec_bufs.items() if idx != text_idx]
    return bytes(text), extra_sections, CAND_BASE + func_off, func_size


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(CODE_BASE, CODE_SIZE, UC_PROT_ALL)
    uc.mem_map(GLOBAL_PTR_PAGE, 0x00002000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(GLOBAL_OBJ_ADDR, 0x00004000, UC_PROT_ALL)
    uc.mem_map(MGR_ADDR, 0x00002000, UC_PROT_ALL)
    uc.mem_map(PAIR_ADDR, 0x00001000, UC_PROT_ALL)
    uc.mem_map(SELF_ADDR, 0x00002000, UC_PROT_ALL)
    uc.mem_map(CB_PAGE, 0x00001000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)
    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))  # bx lr

    uc.mem_write(0x0044EA00, struct.pack("<I", GLOBAL_OBJ_ADDR))
    uc.mem_write(MGR_ADDR + 0xD5A, struct.pack("<B", case["mode"]))
    uc.mem_write(PAIR_ADDR, struct.pack("<2f", *case["pair"]))

    stk_addr = GLOBAL_OBJ_ADDR + 0x124C
    uc.mem_write(stk_addr, struct.pack("<I", case["stk_cnt"]))
    for idx, val in enumerate(case["stk_vals"]):
        uc.mem_write(stk_addr + 8 + idx * 4, struct.pack("<I", val))
    uc.mem_write(stk_addr + 0x18, struct.pack("<B3xI", case["stk_dirty"], 0x00820000))

    uc.mem_write(SELF_ADDR + 0x10, struct.pack("<I", case["flags"]))
    uc.mem_write(SELF_ADDR + 0x60, struct.pack("<b", case["self_60"]))
    uc.mem_write(SELF_ADDR + 0xB80, struct.pack("<2i", *case["base_xy"]))
    for idx, (px, py) in enumerate(case["pos_table"]):
        uc.mem_write(SELF_ADDR + 0xB88 + idx * 8, struct.pack("<2i", px, py))

    for i, (e62, e64, e65, e68, e69, e6a, e6c) in enumerate(case["entries"]):
        ent = SELF_ADDR + i * 16
        uc.mem_write(ent + 0x62, struct.pack("<hBB2xbBhh", e62, e64 & 0xFF, e65, e68, e69, e6a, e6c))

    log: list[tuple] = []

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        if name == "fn_002c2b1c":
            log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, MGR_ADDR)
        elif name == "fn_00231f58":
            log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, PAIR_ADDR)
        elif name == "fn_0024c3f8":
            log.append((name, r0, r1))
            uc_inst.mem_write(r2, struct.pack("<i", case["out_w"]))
            uc_inst.mem_write(r3, struct.pack("<i", case["out_h"]))
        elif name == "fn_002327c4":
            log.append((name, r0))
        elif name == "fn_00231d4c":
            log.append((name, r0))
            uc_inst.mem_write(r1, struct.pack("<2f", *case["out_vec"]))
        elif name == "fn_002327d8":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, case["state_ret"])
        elif name == "fn_002bf710":
            s0_bits = uc_inst.reg_read(UC_ARM_REG_S0)
            log.append((name, s0_bits))
        elif name == "fn_002c5f7c":
            log.append((name, r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, case["tok_ret"])
        elif name == "fn_002b0908":
            sargs = struct.unpack("<4I", uc_inst.mem_read(sp, 16))
            log.append((name, r0, r1, r2, r3, sargs))
        elif name == "stk_cb":
            log.append((name,))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)

    entries_out = bytes(uc.mem_read(SELF_ADDR + 0x60, 16 * 16 + 0x20))
    stk_out = bytes(uc.mem_read(stk_addr, 0x20))
    return {"log": log, "entries": entries_out, "stk": stk_out}


def build_candidate(source_text: str | None = None):
    with tempfile.TemporaryDirectory() as td:
        td_path = pathlib.Path(td)
        tu = td_path / "cand.cpp"
        if source_text is None:
            source_text = TU_PATH.read_text(encoding="utf-8")
        tu.write_text(source_text, encoding="utf-8")
        obj = td_path / "cand.o"
        res = compile_tu_armv6k(tu, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestUiFunc0039b1b0(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for c, o, r in zip(cases, orig_res, cand_res):
            self.assertEqual(o, r, f"Mismatch on case {c['name']}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_sprite_id", "const uint32_t sprite_id = (mode_u8 == 0xcu) ? 0x1b65u : 0x1b8du;", "const uint32_t sprite_id = (mode_u8 == 0xcu) ? 0x1b66u : 0x1b8du;"),
            ("wrong_scale", "const float scale = (mode_u8 == 0xcu) ? 0.024f : 0.012f;", "const float scale = (mode_u8 == 0xcu) ? 0.048f : 0.012f;"),
            ("wrong_center_x", "static_cast<float>(bx) - 160.0f", "static_cast<float>(bx) - 161.0f"),
            ("wrong_alpha", "alpha = (*(entry + 0x69) == 0u) ? 0.5f : 1.0f;", "alpha = (*(entry + 0x69) == 0u) ? 0.25f : 1.0f;"),
            ("wrong_loop_bound", "for (uint32_t i = 0; i < 16u; ++i)", "for (uint32_t i = 0; i < 1u; ++i)"),
        ]
        killed = 0
        survived = []
        for mname, old, new in mutants:
            self.assertIn(old, src, f"Mutant target missing: {old}")
            msrc = src.replace(old, new, 1)
            mbytes, mextra, maddr, _ = build_candidate(msrc)
            mres = [run_case(mbytes, maddr, c, mextra) for c in cases]
            if any(o != r for o, r in zip(orig_res, mres)):
                killed += 1
            else:
                survived.append(mname)
        self.assertEqual(killed, len(mutants), f"Only killed {killed}/{len(mutants)} mutants; survived={survived}")
        print(f"PASS: {len(cases)} cases + {killed}/{len(mutants)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    unittest.main()
