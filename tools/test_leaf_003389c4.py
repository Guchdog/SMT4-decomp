#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_003389c4 (0x003389c4)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "camp_func_003389c4"
ORIG_ADDR = 0x003389C4
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0x8B0A, 0xED2D, 0xD014, 0xE24D, 0x0088, 0xE590,
    0x0001, 0xE350, 0x000A, 0x1350, 0x00F1, 0x1A00, 0x1001, 0xE3A0,
    0x9AF5, 0xED9F, 0x000D, 0xE1A0, 0x8A49, 0xEEB0, 0x8A48, 0xEEF0,
    0x2DE9, 0xEBFD, 0x9AF1, 0xEDDF, 0xAAF1, 0xED9F, 0xAAF1, 0xEDDF,
    0xBAF1, 0xED9F, 0xBAF1, 0xEDDF, 0x4000, 0xE3A0, 0x900D, 0xE1A0,
    0x0084, 0xE089, 0x00B0, 0xE1D0, 0x0000, 0xE350, 0x0019, 0x0A00,
    0x2DA3, 0xEBFD, 0x0000, 0xE350, 0xF000, 0xE320, 0x0015, 0x0A00,
    0x0038, 0xE590, 0x0D80, 0xE1A0, 0x0EA0, 0xE1A0, 0x0006, 0xE350,
    0xF100, 0x379F, 0x000F, 0xEA00, 0x8A8C, 0x0033, 0x8A64, 0x0033,
    0x8A6C, 0x0033, 0x8A74, 0x0033, 0x8A80, 0x0033, 0x8A88, 0x0033,
    0x8AA9, 0xEE78, 0x0007, 0xEA00, 0x8A0A, 0xEE38, 0x0005, 0xEA00,
    0x8A6B, 0xEEB0, 0x8A48, 0xEEF0, 0x0002, 0xEA00, 0x8AAA, 0xEE78,
    0x0000, 0xEA00, 0x8A0B, 0xEE38, 0x4001, 0xE284, 0x0009, 0xE354,
    0xFFDE, 0xBAFF, 0x8AC9, 0xEEF4, 0xB334, 0xE59F, 0xFA10, 0xEEF1,
    0x8A49, 0x3EF0, 0x0002, 0x3A00, 0x0A90, 0xEE18, 0x000B, 0xE150,
    0x8A6B, 0xCEF0, 0x8AC9, 0xEEB4, 0xFA10, 0xEEF1, 0x8A49, 0x3EB0,
    0x0002, 0x3A00, 0x0A10, 0xEE18, 0x000B, 0xE150, 0x8A6B, 0xCEB0,
    0x0001, 0xE3A0, 0x7533, 0xEBFD, 0xCABE, 0xED9F, 0x0000, 0xE350,
    0xA000, 0xE3A0, 0x0030, 0x1A00, 0x000A, 0xE3A0, 0x752D, 0xEBFD,
    0x0000, 0xE350, 0xF000, 0xE320, 0x002B, 0x1A00, 0x0002, 0xE3A0,
    0x7528, 0xEBFD, 0x0000, 0xE350, 0xF000, 0xE320, 0x0026, 0x1A00,
    0x52A6, 0xEBFD, 0x4000, 0xE1A0, 0xF000, 0xE320, 0xEDD1, 0xEBFF,
    0x0A10, 0xEE00, 0x0AC0, 0xEEB8, 0x0A28, 0xEE20, 0x0A0C, 0xEE20,
    0x0AC0, 0xEEBD, 0x0A10, 0xEE10, 0x0004, 0xE080, 0x4070, 0xE6BF,
    0x0004, 0xE1A0, 0xEDA9, 0xEBFF, 0x0000, 0xE354, 0xF000, 0xE320,
    0x0001, 0x1A00, 0xF6E3, 0xEBFD, 0xA2BA, 0xE1C0, 0xF000, 0xE320,
    0xED9E, 0xEBFF, 0x4000, 0xE1A0, 0xF000, 0xE320, 0xEDC1, 0xEBFF,
    0x0A10, 0xEE00, 0x0AC0, 0xEEB8, 0x0A08, 0xEE20, 0x0A0C, 0xEE20,
    0x0AC0, 0xEEBD, 0x0A10, 0xEE10, 0x0004, 0xE080, 0x4070, 0xE6BF,
    0x0004, 0xE1A0, 0xEDA0, 0xEBFF, 0x0000, 0xE354, 0xF000, 0xE320,
    0x0001, 0x1A00, 0xF6CF, 0xEBFD, 0xA2BC, 0xE1C0, 0xF000, 0xE320,
    0xBF93, 0xEBFD, 0x0A09, 0xE280, 0x810B, 0xE5D0, 0xBF90, 0xEBFD,
    0x0000, 0xE358, 0x6000, 0xE1A0, 0x5000, 0xE3A0, 0x0074, 0xDA00,
    0x8A49, 0xEEB0, 0x0005, 0xE086, 0x0A09, 0xE280, 0x0FD0, 0xE1D0,
    0x8A48, 0xEEF0, 0x0000, 0xE350, 0x006A, 0xBA00, 0xBF7B, 0xEBFD,
    0x7000, 0xE1B0, 0xF000, 0xE320, 0x0066, 0x0A00, 0x100D, 0xE1A0,
    0xA000, 0xE58D, 0xA004, 0xE58D, 0xA008, 0xE58D, 0xA00C, 0xE58D,
    0xA010, 0xE58D, 0x3EC9, 0xEBFC, 0x4000, 0xE3A0, 0x0084, 0xE089,
    0x00B0, 0xE1D0, 0x0000, 0xE350, 0x0019, 0x0A00, 0x2D20, 0xEBFD,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0015, 0x0A00, 0x0038, 0xE590,
    0x0D80, 0xE1A0, 0x0EA0, 0xE1A0, 0x0006, 0xE350, 0xF100, 0x379F,
    0x000F, 0xEA00, 0x8C98, 0x0033, 0x8C70, 0x0033, 0x8C78, 0x0033,
    0x8C80, 0x0033, 0x8C8C, 0x0033, 0x8C94, 0x0033, 0x8A29, 0xEE38,
    0x0007, 0xEA00, 0x8A8A, 0xEE78, 0x0005, 0xEA00, 0x8A6B, 0xEEB0,
    0x8A48, 0xEEF0, 0x0002, 0xEA00, 0x8A2A, 0xEE38, 0x0000, 0xEA00,
    0x8A8B, 0xEE78, 0x4001, 0xE284, 0x0009, 0xE354, 0xFFDE, 0xBAFF,
    0x8AC9, 0xEEB4, 0xFA10, 0xEEF1, 0x8A49, 0x3EB0, 0x0002, 0x3A00,
    0x0A10, 0xEE18, 0x000B, 0xE150, 0x8A6B, 0xCEB0, 0x8AC9, 0xEEF4,
    0xFA10, 0xEEF1, 0x8A49, 0x3EF0, 0x0002, 0x3A00, 0x0A90, 0xEE18,
    0x000B, 0xE150, 0x8A6B, 0xCEF0, 0x1001, 0xE3A0, 0x0007, 0xE1A0,
    0x9858, 0xEBFD, 0x0000, 0xE350, 0xF000, 0xE320, 0x0029, 0x1A00,
    0x100A, 0xE3A0, 0x0007, 0xE1A0, 0x9852, 0xEBFD, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0023, 0x1A00, 0x1002, 0xE3A0, 0x0007, 0xE1A0,
    0x984C, 0xEBFD, 0x0000, 0xE350, 0xF000, 0xE320, 0x001D, 0x1A00,
    0x00FE, 0xE1D7, 0x12BA, 0xE1D7, 0x0A10, 0xEE00, 0x0AC0, 0xEEB8,
    0x0A08, 0xEE20, 0x0A0C, 0xEE20, 0x0AC0, 0xEEBD, 0x0A10, 0xEE10,
    0x0001, 0xE080, 0x4070, 0xE6BF, 0x1004, 0xE1A0, 0x0007, 0xE1A0,
    0x17AC, 0xEBFC, 0x0000, 0xE354, 0xA2BA, 0x01C7, 0x01F0, 0xE1D7,
    0x12BC, 0xE1D7, 0x0A10, 0xEE00, 0x0AC0, 0xEEB8, 0x0A28, 0xEE20,
    0x0A0C, 0xEE20, 0x0AC0, 0xEEBD, 0x0A10, 0xEE10, 0x0001, 0xE080,
    0x4070, 0xE6BF, 0x1004, 0xE1A0, 0x0007, 0xE1A0, 0x0F86, 0xEB02,
    0x0000, 0xE354, 0xA2BC, 0x01C7, 0x5001, 0xE285, 0x0008, 0xE155,
    0xFF8A, 0xBAFF, 0x0001, 0xE3A0, 0x747E, 0xEBFD, 0x0000, 0xE350,
    0xF000, 0xE320, 0x000F, 0x0A00, 0x0007, 0xEA00, 0x0000, 0x0000,
    0x0000, 0x4120, 0x0000, 0x40E0, 0x0000, 0x40A0, 0x0000, 0x4060,
    0x0000, 0x42C8, 0x0000, 0x42C8, 0xD70A, 0x3C23, 0x0002, 0xE3A0,
    0xA617, 0xEBFC, 0xD014, 0xE28D, 0x0001, 0xE3A0, 0x8B0A, 0xECBD,
    0x4FF0, 0xE8BD, 0xECFD, 0xEAFF, 0xD014, 0xE28D, 0x8B0A, 0xECBD,
    0x8FF0, 0xE8BD,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

STUB_ADDRS = {
    0x0023EC0C: "fn_0023ec0c",
    0x00248744: "fn_00248744",
    0x00262648: "fn_00262648",
    0x002840B8: "fn_002840b8",
    0x002841A0: "fn_002841a0",
    0x0028D5B4: "fn_0028d5b4",
    0x00295FAC: "fn_00295fac",
    0x0029EE4C: "fn_0029ee4c",
    0x002A89E4: "fn_002a89e4",
    0x002A8A08: "fn_002a8a08",
    0x002B66EC: "fn_002b66ec",
    0x003341E4: "fn_003341e4",
    0x003341F4: "fn_003341f4",
    0x00334220: "fn_00334220",
    0x0033426C: "fn_0033426c",
    0x0033427C: "fn_0033427c",
    0x003BCBB0: "fn_003bcbb0",
}

SELF_ADDR = 0x00710000
HERO_ADDR = 0x00711000
PARTY_ADDR = 0x00720000
DEMON_BASE = 0x00730000
SKILL_BASE = 0x00734000
STACK_TOP = 0x08001000
SENTINEL = 0x00008000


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


def make_test_cases() -> list[dict]:
    return [
        {"s88": 0, "hero_st": set(), "hero_ids": [1, 2], "demons": [], "hp": (100, 500), "mp": (50, 200)},
        {"s88": 1, "hero_st": set(), "hero_ids": [1, 2, 4, 5, 0], "demons": [(0, set(), [1, 2, 4, 5]), (-1, set(), []), (1, {1}, [3])], "hp": (100, 500), "mp": (50, 200)},
        {"s88": 10, "hero_st": set(), "hero_ids": [3], "demons": [(0, set(), [3])], "hp": (0, 500), "mp": (0, 200)},
        {"s88": 1, "hero_st": {1}, "hero_ids": [1], "demons": [], "hp": (0, 500), "mp": (0, 200)},
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00230000, 0x001A0000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(SELF_ADDR, 0x00040000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(SELF_ADDR + 0x88, struct.pack("<I", case["s88"]))
    uc.mem_write(HERO_ADDR + 0x2A, struct.pack("<HH", 123, 456))
    for k in range(6):
        uc.mem_write(SKILL_BASE + k * 0x40 + 0x38, struct.pack("<I", k << 2))

    uc.mem_write(PARTY_ADDR + 0x910B, struct.pack("<B", len(case["demons"])))
    for i, (idx, st, ids) in enumerate(case["demons"]):
        uc.mem_write(PARTY_ADDR + 0x90F0 + i, struct.pack("<b", idx))
        if idx >= 0:
            d_addr = DEMON_BASE + idx * 0x100
            uc.mem_write(d_addr + 0x0E, struct.pack("<hh", 400, 200))
            uc.mem_write(d_addr + 0x2A, struct.pack("<HH", 0 if 3 in ids else 100, 0 if 3 in ids else 50))

    log: list[tuple] = []

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        if name == "fn_002841a0":
            for j in range(9):
                val = case["hero_ids"][j] if j < len(case["hero_ids"]) else 0
                uc_inst.mem_write(r0 + j * 2, struct.pack("<H", val))
        elif name == "fn_002840b8":
            uc_inst.reg_write(UC_ARM_REG_R0, SKILL_BASE + r0 * 0x40 if 1 <= r0 <= 6 else 0)
        elif name == "fn_00295fac":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in case["hero_st"] else 0)
        elif name == "fn_0028d5b4":
            uc_inst.reg_write(UC_ARM_REG_R0, case["hp"][0])
        elif name == "fn_0033426c":
            uc_inst.reg_write(UC_ARM_REG_R0, case["hp"][1])
        elif name == "fn_003341e4":
            uc_inst.reg_write(UC_ARM_REG_R0, case["mp"][0])
        elif name == "fn_0033427c":
            uc_inst.reg_write(UC_ARM_REG_R0, case["mp"][1])
        elif name == "fn_002b66ec":
            uc_inst.reg_write(UC_ARM_REG_R0, HERO_ADDR)
        elif name == "fn_002a8a08":
            uc_inst.reg_write(UC_ARM_REG_R0, PARTY_ADDR)
        elif name == "fn_002a89e4":
            uc_inst.reg_write(UC_ARM_REG_R0, DEMON_BASE + r0 * 0x100)
        elif name == "fn_00248744":
            idx = (r0 - DEMON_BASE) // 0x100
            d_ids = next(ids for d_i, _, ids in case["demons"] if d_i == idx)
            for j, val in enumerate(d_ids):
                uc_inst.mem_write(r1 + j * 2, struct.pack("<H", val))
        elif name == "fn_0029ee4c":
            idx = (r0 - DEMON_BASE) // 0x100
            d_st = next(st for d_i, st, _ in case["demons"] if d_i == idx)
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r1 in d_st else 0)
        elif name in ("fn_0023ec0c", "fn_003bcbb0"):
            log.append((name, r0, r1))
        else:
            log.append((name, r0))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)

    hero_2a = struct.unpack("<HH", uc.mem_read(HERO_ADDR + 0x2A, 4))
    return {"log": log, "hero_2a": hero_2a}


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


class TestCampFunc003389c4(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_s88_check", "s88 == 1u || s88 == 10u", "s88 == 1u || s88 == 11u"),
            ("wrong_rate_10", "ra += 10.0f;", "ra += 20.0f;"),
            ("wrong_rate_3_5", "rb += 3.5f;", "rb += 1.5f;"),
            ("wrong_pct_scale", "hp_rate * 0.01f", "hp_rate * 0.02f"),
            ("wrong_final_hp", "0x003341f4)(1);", "0x003341f4)(2);"),
        ]
        killed = 0
        for mname, old, new in mutants:
            self.assertIn(old, src, f"Mutant target missing: {old}")
            msrc = src.replace(old, new, 1)
            mbytes, mextra, maddr, _ = build_candidate(msrc)
            mres = [run_case(mbytes, maddr, c, mextra) for c in cases]
            if any(o != r for o, r in zip(orig_res, mres)):
                killed += 1
        self.assertEqual(killed, len(mutants), f"Only killed {killed}/{len(mutants)} mutants")
        print(f"PASS: {len(cases)} cases + {killed}/{len(mutants)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    unittest.main()
