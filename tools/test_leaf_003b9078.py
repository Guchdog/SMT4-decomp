#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_003b9078 (0x003b9078)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "engine_func_003b9078"
ORIG_ADDR = 0x003B9078
ORIG_HALFWORDS = [
    0x43F0, 0xE92D, 0x4000, 0xE1A0, 0x002C, 0xE590, 0x53A8, 0xE59F,
    0xD024, 0xE24D, 0x0015, 0xE350, 0x7000, 0xE3A0, 0x6005, 0xE3A0,
    0x00A1, 0x0A00, 0x0025, 0xCA00, 0x1000, 0xE285, 0x000A, 0xE350,
    0x1000, 0xE591, 0x9014, 0xE3A0, 0x8001, 0xE3A0, 0x002C, 0x0A00,
    0x0009, 0xAA00, 0x0000, 0xE350, 0x0001, 0x0280, 0x0076, 0x0A00,
    0x0001, 0xE350, 0x0024, 0x1A00, 0x0000, 0xE3A0, 0x7000, 0xE585,
    0x735A, 0xEBFB, 0x000A, 0xE3A0, 0x006F, 0xEA00, 0x000B, 0xE350,
    0x0039, 0x0A00, 0x0014, 0xE350, 0x001B, 0x1A00, 0x0000, 0xE351,
    0x0001, 0xE3A0, 0x003C, 0x0A00, 0xB90E, 0xEBFB, 0x0004, 0xE1A0,
    0xF000, 0xE320, 0xC839, 0xEBF9, 0x009C, 0xE284, 0xF000, 0xE320,
    0xC82C, 0xEBF9, 0x009C, 0xE284, 0xF000, 0xE320, 0xC9CB, 0xEBF9,
    0x76CC, 0xE5C4, 0x0028, 0xE3A0, 0x7000, 0xE585, 0x005A, 0xEA00,
    0x001E, 0xE350, 0x0080, 0x0A00, 0x001F, 0xE350, 0x009D, 0x0A00,
    0x0028, 0xE350, 0x00A7, 0x0A00, 0x0063, 0xE350, 0x0002, 0x1A00,
    0x1D60, 0xE594, 0x0004, 0xE1A0, 0xFD2F, 0xEBFF, 0xD024, 0xE28D,
    0x83F0, 0xE8BD, 0x0000, 0xE351, 0x00A3, 0x1A00, 0x0D60, 0xE594,
    0x106C, 0xE5D0, 0x0030, 0xE351, 0x0018, 0x0A00, 0x206C, 0xE280,
    0x1FAA, 0xE28F, 0x000D, 0xE1A0, 0x1599, 0xFAFC, 0x0D6C, 0xE594,
    0x100D, 0xE1A0, 0x5F9D, 0xEBFB, 0x5000, 0xE1A0, 0x0000, 0xE3A0,
    0xB8E4, 0xEBFB, 0x0090, 0xE3A0, 0xF000, 0xE320, 0xFE6F, 0xEBFB,
    0x0D74, 0xE594, 0x1005, 0xE1A0, 0x7807, 0xEBFB, 0x002C, 0xE594,
    0x86CC, 0xE5C4, 0x0001, 0xE280, 0x0033, 0xEA00, 0x0D74, 0xE594,
    0x9377, 0xEBF7, 0x0002, 0xE350, 0xF000, 0xE320, 0xFFDE, 0x1AFF,
    0x902C, 0xE584, 0xD024, 0xE28D, 0x83F0, 0xE8BD, 0xF000, 0xE320,
    0xB8D0, 0xEBFB, 0x0D60, 0xE594, 0x007C, 0xE5D0, 0x0000, 0xE350,
    0x0011, 0x0A00, 0x5D20, 0xEBFB, 0x0000, 0xE350, 0xF000, 0xE320,
    0x000D, 0x0A00, 0x0D9C, 0xE594, 0x1034, 0xE3A0, 0x77EE, 0xEBFB,
    0x06CC, 0xE5D4, 0x0000, 0xE350, 0x0090, 0xE3A0, 0x86CC, 0x05C4,
    0xFE4E, 0xEBFB, 0x11F8, 0xE59F, 0x0000, 0xE3A0, 0x97B0, 0xEBFB,
    0x001E, 0xE3A0, 0xF000, 0xE320, 0x0013, 0xEA00, 0x0E58, 0xE5D4,
    0x0000, 0xE350, 0x000D, 0x0A00, 0x14FC, 0xE1D4, 0x009C, 0xE284,
    0xC857, 0xEBF9, 0x6000, 0xE1A0, 0x03FC, 0xE1D4, 0x5B03, 0xE284,
    0x5F97, 0xE285, 0x0004, 0xE350, 0x0003, 0x1350, 0x0009, 0x0A00,
    0x0E5C, 0xE594, 0x22DA, 0xE1D6, 0x12F8, 0xE1D6, 0xC7AF, 0xEBF9,
    0x002C, 0xE594, 0x7038, 0xE584, 0x0001, 0xE280, 0x002C, 0xE584,
    0xD024, 0xE28D, 0x83F0, 0xE8BD, 0x22DA, 0xE1D6, 0x0000, 0xE352,
    0x0006, 0x1352, 0x0009, 0x0A00, 0x12F8, 0xE1D6, 0x0E5C, 0xE594,
    0xC7A2, 0xEBF9, 0x0000, 0xE595, 0x1000, 0xE3A0, 0xC83F, 0xEBF9,
    0x0000, 0xE595, 0x1001, 0xE3A0, 0xEF6D, 0xEBF9, 0xFFEB, 0xEAFF,
    0x0E5C, 0xE594, 0x106B, 0xEBFA, 0x22DA, 0xE1D6, 0x12F8, 0xE1D6,
    0x0000, 0xE595, 0xC795, 0xEBF9, 0x0000, 0xE595, 0x1F4D, 0xE28F,
    0x223D, 0xEBFE, 0x0000, 0xE595, 0x1001, 0xE3A0, 0xC82F, 0xEBF9,
    0x0000, 0xE595, 0x1000, 0xE3A0, 0xFFEE, 0xEAFF, 0x0038, 0xE594,
    0x0001, 0xE280, 0x000F, 0xE350, 0x0038, 0xE584, 0x0063, 0xA3A0,
    0x002C, 0xA584, 0xD024, 0xE28D, 0x83F0, 0xE8BD, 0x0000, 0xE3A0,
    0xB87C, 0xEBFB, 0x0D9C, 0xE594, 0xF000, 0xE320, 0x9318, 0xEBF7,
    0x0002, 0xE350, 0xF000, 0xE320, 0xFF7F, 0x1AFF, 0x001F, 0xE3A0,
    0x002C, 0xE584, 0x0004, 0xE1A0, 0xC7A0, 0xEBF9, 0x009C, 0xE284,
    0xF000, 0xE320, 0xC793, 0xEBF9, 0x009C, 0xE284, 0xF000, 0xE320,
    0xC932, 0xEBF9, 0x76CC, 0xE5C4, 0x0001, 0xE3A0, 0x7000, 0xE585,
    0xA957, 0xEBFA, 0x1000, 0xE3A0, 0x0001, 0xE1A0, 0x158E, 0xEBFB,
    0x0D5C, 0xE594, 0x103F, 0xE5D0, 0x0D80, 0xE594, 0x159A, 0xEBFB,
    0xD024, 0xE28D, 0x83F0, 0xE8BD, 0x009C, 0xE284, 0xC7C5, 0xEBF9,
    0x0000, 0xE350, 0xF000, 0xE320, 0xFF63, 0x0AFF, 0x0001, 0xE3A0,
    0xB858, 0xEBFB, 0x62F8, 0xE1C4, 0x7000, 0xE585, 0x76CE, 0xE5C4,
    0xD024, 0xE28D, 0x83F0, 0xE8BD, 0x009C, 0xE284, 0xC7B9, 0xEBF9,
    0x0000, 0xE350, 0xF000, 0xE320, 0xFF57, 0x0AFF, 0x1000, 0xE3A0,
    0x0001, 0xE1A0, 0x62F8, 0xE1C4, 0x1573, 0xEBFB, 0x0D5C, 0xE594,
    0x103F, 0xE5D0, 0x0D80, 0xE594, 0x157F, 0xEBFB, 0x7000, 0xE585,
    0x76CE, 0xE5C4, 0xD024, 0xE28D, 0x83F0, 0xE8BD, 0xCFB8, 0x0044,
    0x7325, 0x0000, 0x32FF, 0x3232, 0x696D, 0x616B, 0x6F64, 0x612F,
    0x796B, 0x7275, 0x5F61, 0x6170, 0x6B72, 0x675F, 0x7461, 0x0065,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

THUMB_STUBS = {0x002BE7FC}
STUB_ADDRS = {
    0x0019DFBC: "fn_0019dfbc",
    0x0022B158: "fn_0022b158",
    0x0022B1D0: "fn_0022b1d0",
    0x0022B1F8: "fn_0022b1f8",
    0x0022B2E0: "fn_0022b2e0",
    0x0022B3CC: "fn_0022b3cc",
    0x0022B3D8: "fn_0022b3d8",
    0x0022B858: "fn_0022b858",
    0x0023509C: "fn_0023509c",
    0x0023D4A0: "fn_0023d4a0",
    0x002638FC: "fn_002638fc",
    0x0027E9E4: "fn_0027e9e4",
    0x0027EA24: "fn_0027ea24",
    0x00290694: "fn_00290694",
    0x00291018: "fn_00291018",
    0x00295E48: "fn_00295e48",
    0x002971E4: "fn_002971e4",
    0x0029F10C: "fn_0029f10c",
    0x002A7540: "fn_002a7540",
    0x002B8B78: "fn_002b8b78",
    0x002BE7FC: "fn_002be7fc",
    0x00341C04: "fn_00341c04",
    0x003B8624: "fn_003b8624",
}

SELF_ADDR = 0x00710000
D5C_ADDR = 0x00720000
D60_ADDR = 0x00721000
ITEM_ADDR = 0x00722000
G_44CFB8 = 0x0044CFB8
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
    base = {
        "g_44cfb8": 0,
        "s38": 3,
        "s3c": 0,
        "s4c": 5,
        "s6cc": 0,
        "s6ce": 1,
        "e58": 0,
        "d60_6c": b"test\x00",
        "d60_7c": 0,
        "item_28": 0x123,
        "item_2a": 2,
        "ret_19dfbc": 2,
        "ret_290694": 0,
        "ret_22b2e0": 1,
    }
    cases = []
    for st in [0, 1, 11, 21, 99, 77]:
        c = dict(base, state=st)
        if st == 21:
            c["s38"] = 14
        cases.append(c)
    cases.append(dict(base, state=21, s38=5))
    cases.append(dict(base, state=10, g_44cfb8=1))
    cases.append(dict(base, state=10, g_44cfb8=0, d60_6c=b"0\x00"))
    cases.append(dict(base, state=10, g_44cfb8=0, d60_6c=b"abc\x00"))
    cases.append(dict(base, state=11, ret_19dfbc=1))
    cases.append(dict(base, state=20, g_44cfb8=1))
    cases.append(dict(base, state=20, g_44cfb8=0, d60_7c=1, ret_290694=1))
    cases.append(dict(base, state=20, g_44cfb8=0, e58=1, s3c=2))
    cases.append(dict(base, state=20, g_44cfb8=0, e58=1, s3c=3, item_2a=2))
    cases.append(dict(base, state=20, g_44cfb8=0, e58=1, s3c=4, item_2a=6))
    cases.append(dict(base, state=30, ret_19dfbc=2))
    cases.append(dict(base, state=31, ret_22b2e0=1))
    cases.append(dict(base, state=40, ret_22b2e0=1))
    return cases


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00190000, 0x002B0000, UC_PROT_ALL)
    uc.mem_map(0x00440000, 0x00020000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(SELF_ADDR, 0x00030000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        if addr in THUMB_STUBS:
            uc.mem_write(addr, struct.pack("<HH", 0x4770, 0x4770))
        else:
            uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(G_44CFB8, struct.pack("<I", case["g_44cfb8"]))
    uc.mem_write(D5C_ADDR + 0x3F, struct.pack("<B", 0x42))
    uc.mem_write(D60_ADDR + 0x6C, case["d60_6c"])
    uc.mem_write(D60_ADDR + 0x7C, struct.pack("<B", case["d60_7c"]))
    uc.mem_write(ITEM_ADDR + 0x28, struct.pack("<hb", case["item_28"], case["item_2a"]))

    uc.mem_write(SELF_ADDR + 0x2C, struct.pack("<i", case["state"]))
    uc.mem_write(SELF_ADDR + 0x38, struct.pack("<i", case["s38"]))
    uc.mem_write(SELF_ADDR + 0x3C, struct.pack("<h", case["s3c"]))
    uc.mem_write(SELF_ADDR + 0x4C, struct.pack("<h", case["s4c"]))
    uc.mem_write(SELF_ADDR + 0x6CC, struct.pack("<B", case["s6cc"]))
    uc.mem_write(SELF_ADDR + 0x6CE, struct.pack("<B", case["s6ce"]))
    uc.mem_write(SELF_ADDR + 0xD5C, struct.pack("<I", D5C_ADDR))
    uc.mem_write(SELF_ADDR + 0xD60, struct.pack("<I", D60_ADDR))
    uc.mem_write(SELF_ADDR + 0xD6C, struct.pack("<I", 0x11110001))
    uc.mem_write(SELF_ADDR + 0xD74, struct.pack("<I", 0x22220002))
    uc.mem_write(SELF_ADDR + 0xD80, struct.pack("<I", 0x33330003))
    uc.mem_write(SELF_ADDR + 0xD9C, struct.pack("<I", 0x44440004))
    uc.mem_write(SELF_ADDR + 0xE58, struct.pack("<B", case["e58"]))
    uc.mem_write(SELF_ADDR + 0xE5C, struct.pack("<I", 0x55550005))

    log: list[tuple] = []

    def read_cstr(addr: int) -> bytes:
        data = bytes(uc.mem_read(addr, 48))
        return data.split(b"\x00", 1)[0]

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if name == "fn_002be7fc":
            fmt = read_cstr(r1)
            arg = read_cstr(r2)
            out = (arg + b"\x00")
            uc_inst.mem_write(r0, out)
            log.append((name, fmt, arg))
        elif name == "fn_00291018":
            log.append((name, r0, read_cstr(r1)))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x7777)
        elif name == "fn_0019dfbc":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, case["ret_19dfbc"])
        elif name == "fn_00290694":
            log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, case["ret_290694"])
        elif name == "fn_0022b3cc":
            log.append((name, r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, ITEM_ADDR)
        elif name == "fn_0022b2e0":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, case["ret_22b2e0"])
        elif name == "fn_00341c04":
            log.append((name, r0, read_cstr(r1)))
        elif name in ("fn_0022b158", "fn_0027e9e4", "fn_0027ea24", "fn_002971e4", "fn_0029f10c", "fn_0022b3d8", "fn_0023509c", "fn_003b8624"):
            log.append((name, r0, r1, r2) if name == "fn_0022b158" else (name, r0, r1))
        else:
            log.append((name, r0))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)

    out_28, out_2c, out_38 = struct.unpack("<iii", uc.mem_read(SELF_ADDR + 0x28, 12))
    out_6cc, _, out_6ce = uc.mem_read(SELF_ADDR + 0x6CC, 3)
    out_g, = struct.unpack("<I", uc.mem_read(G_44CFB8, 4))
    return {"log": log, "s": (out_28, out_2c, out_38, out_6cc, out_6ce, out_g)}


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


class TestEngineFunc003b9078(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_state10_snd", "0x002b8b78)(0x90u);", "0x002b8b78)(0x91u);"),
            ("wrong_state20_snd", "*reinterpret_cast<const uint32_t*>(self + 0xd9c), 0x34u);", "*reinterpret_cast<const uint32_t*>(self + 0xd9c), 0x35u);"),
            ("wrong_gate_str", '"mikado/akyura_park_gate"', '"mikado/akyura_park_exit"'),
            ("wrong_wait_limit", "if (cnt >= 15)", "if (cnt >= 16)"),
            ("wrong_state31_reset", "*reinterpret_cast<uint32_t*>(self + 0x28) = 5u;", "*reinterpret_cast<uint32_t*>(self + 0x28) = 6u;"),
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
