#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_00251fd8 (0x00251fd8)."""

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
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_S3,
    UC_ARM_REG_S4,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_00251fd8"
ORIG_ADDR = 0x00251FD8
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x4000, 0xE1A0, 0x8B02, 0xED2D, 0x002C, 0xE280,
    0x5022, 0xE5D4, 0x1001, 0xE890, 0x8A40, 0xEEB0, 0x0000, 0xE355,
    0xD030, 0xE24D, 0x6002, 0xE080, 0x5003, 0xE08C, 0x002D, 0x1A00,
    0x0000, 0xE351, 0x0065, 0xE3A0, 0x0011, 0x0A00, 0x0001, 0xE351,
    0x001B, 0x0A00, 0x0002, 0xE351, 0x0036, 0x0A00, 0x0003, 0xE351,
    0x007E, 0x0A00, 0x0004, 0xE351, 0x0022, 0x1A00, 0x0020, 0xE5D4,
    0x7000, 0xE3A0, 0x0000, 0xE350, 0x001E, 0x1A00, 0x0034, 0xE594,
    0x0000, 0xE350, 0x00BC, 0xAA00, 0x91A5, 0xEB01, 0x7076, 0xE5D0,
    0x00BD, 0xEA00, 0x1025, 0xE5D4, 0x3006, 0xE1A0, 0x0000, 0xE351,
    0x1027, 0x05D4, 0x0004, 0xE58D, 0x0002, 0xE3A0, 0x0000, 0x0351,
    0x2001, 0x13A0, 0x2000, 0x03A0, 0x1019, 0xE3A0, 0x5000, 0xE58D,
    0x000B, 0xEA00, 0x1020, 0xE5D4, 0x706F, 0xE3A0, 0x0000, 0xE351,
    0x000B, 0x0A00, 0x0021, 0xE5D4, 0x0000, 0xE350, 0x0005, 0x0A00,
    0x3006, 0xE1A0, 0x200E, 0xE3A0, 0x1019, 0xE3A0, 0x0002, 0xE3A0,
    0x00A0, 0xE88D, 0xB4E7, 0xEB01, 0xD030, 0xE28D, 0x8B02, 0xECBD,
    0x81F0, 0xE8BD, 0x2002, 0xE3A0, 0x0004, 0xE58D, 0x3006, 0xE1A0,
    0x1019, 0xE3A0, 0x0002, 0xE1A0, 0x5000, 0xE58D, 0xB4DD, 0xEB01,
    0x3006, 0xE1A0, 0x2003, 0xE3A0, 0x1019, 0xE3A0, 0x0002, 0xE3A0,
    0x00A0, 0xE88D, 0xFFEE, 0xEAFF, 0x0020, 0xE5D4, 0x8000, 0xE3A0,
    0x0000, 0xE350, 0xFFEB, 0x1AFF, 0x0034, 0xE594, 0x0000, 0xE350,
    0x0003, 0xAA00, 0x9172, 0xEB01, 0x8000, 0xE3E0, 0xF000, 0xE320,
    0x0003, 0xEA00, 0xF000, 0xE320, 0x5A2B, 0xEB01, 0x0000, 0xE350,
    0x84F6, 0x11D0, 0x0023, 0xE5D4, 0x7000, 0xE3E0, 0x0000, 0xE350,
    0x001A, 0x1A00, 0x0034, 0xE594, 0x0000, 0xE350, 0x0003, 0xAA00,
    0x9163, 0xEB01, 0x27B2, 0xE1D0, 0xF000, 0xE320, 0x0002, 0xEA00,
    0xF000, 0xE320, 0x5A1C, 0xEB01, 0x24B4, 0xE1D0, 0x0001, 0xE3A0,
    0x1000, 0xE3A0, 0x3000, 0xE1A0, 0x0013, 0xE112, 0x0008, 0x0A00,
    0xC01C, 0xE594, 0x0001, 0xE15C, 0x1001, 0x1281, 0x0004, 0x1A00,
    0x0070, 0xE6BF, 0x7979, 0xEB01, 0x7000, 0xE1A0, 0xF000, 0xE320,
    0x0002, 0xEA00, 0x0001, 0xE280, 0x000B, 0xE350, 0xFFF1, 0xBAFF,
    0x0007, 0xE1A0, 0xB0C6, 0xEB01, 0x0023, 0xE5D4, 0x0000, 0xE350,
    0x0002, 0x0A00, 0x0A75, 0xED9F, 0x0A00, 0xEE28, 0xB54D, 0xEB01,
    0x1013, 0xE3A0, 0x0019, 0xE3A0, 0xB53A, 0xEB01, 0x1000, 0xE3A0,
    0x1000, 0xE58D, 0x10FA, 0xE1D0, 0x00F8, 0xE1D0, 0x306A, 0xE3A0,
    0x2005, 0xE081, 0x1006, 0xE080, 0x0008, 0xE1A0, 0x9223, 0xEB01,
    0x0023, 0xE5D4, 0x0000, 0xE350, 0xFFAA, 0x0AFF, 0xD030, 0xE28D,
    0x0A48, 0xEEB0, 0x8B02, 0xECBD, 0x41F0, 0xE8BD, 0xB539, 0xEA01,
    0x0020, 0xE5D4, 0x0000, 0xE350, 0xFFA2, 0x1AFF, 0x0034, 0xE594,
    0x0000, 0xE350, 0x000A, 0xAA00, 0x9129, 0xEB01, 0xF000, 0xE320,
    0xF000, 0xE320, 0xAC66, 0xEB01, 0x2000, 0xE1A0, 0x1E15, 0xE28F,
    0x000D, 0xE1A0, 0xB166, 0xFA01, 0xF000, 0xE320, 0xF000, 0xE320,
    0x000A, 0xEA00, 0xF000, 0xE320, 0x59DB, 0xEB01, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0005, 0x0A00, 0x04B6, 0xE1D0, 0xABF3, 0xEB01,
    0x2000, 0xE1A0, 0x1F46, 0xE28F, 0x000D, 0xE1A0, 0xB158, 0xFA01,
    0x1011, 0xE3A0, 0x0019, 0xE3A0, 0xB50A, 0xEB01, 0x7000, 0xE1A0,
    0x1001, 0xE3A0, 0x000D, 0xE1A0, 0x9398, 0xEB01, 0x200C, 0xE597,
    0x10F8, 0xE1D7, 0x20F0, 0xE1D2, 0x0000, 0xE042, 0x0FA0, 0xE080,
    0x80C0, 0xE081, 0x0034, 0xE594, 0x4000, 0xE3E0, 0x0000, 0xE350,
    0x0003, 0xAA00, 0x9102, 0xEB01, 0x07B2, 0xE1D0, 0xF000, 0xE320,
    0x0002, 0xEA00, 0xF000, 0xE320, 0x59BB, 0xEB01, 0x04B4, 0xE1D0,
    0x10FA, 0xE1D7, 0x2A48, 0xEEB0, 0x0002, 0xE310, 0x0008, 0xE086,
    0x1005, 0xE081, 0x0A10, 0xEE00, 0x1A90, 0xEE00, 0x4094, 0x159F,
    0x200D, 0xE1A0, 0x1A24, 0xEDDF, 0x1004, 0xE1A0, 0x0AC0, 0xEEB8,
    0x0AE0, 0xEEF8, 0x0001, 0xE3A0, 0x1A20, 0xED9F, 0xB110, 0xEB01,
    0xD030, 0xE28D, 0x8B02, 0xECBD, 0x81F0, 0xE8BD, 0xF000, 0xE320,
    0x59A5, 0xEB01, 0x0000, 0xE350, 0x7048, 0x15D0, 0x1060, 0xE28F,
    0x0010, 0xE28D, 0x2007, 0xE1A0, 0xB125, 0xFA01, 0x1015, 0xE3A0,
    0x0019, 0xE3A0, 0xB4D7, 0xEB01, 0x2079, 0xE3A0, 0x1002, 0xE3A0,
    0x3010, 0xE28D, 0x000E, 0xE88D, 0x3001, 0xE3A0, 0x10FA, 0xE1D0,
    0x00F8, 0xE1D0, 0x2005, 0xE081, 0x1006, 0xE080, 0x0000, 0xE3A0,
    0xAF73, 0xEB01, 0xD030, 0xE28D, 0x8B02, 0xECBD, 0x81F0, 0xE8BD,
    0xD70A, 0x3EA3, 0x7325, 0x0000, 0x14FF, 0xDC0F, 0x0000, 0x0000,
    0x999A, 0x3F19, 0x6425, 0x0000,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

THUMB_STUBS = {0x002BE7FC}
STUB_ADDRS = {
    0x002A89E4: "fn_002a89e4",
    0x002B0788: "fn_002b0788",
    0x002B66EC: "fn_002b66ec",
    0x002B6A98: "fn_002b6a98",
    0x002B7118: "fn_002b7118",
    0x002BD258: "fn_002bd258",
    0x002BD3EC: "fn_002bd3ec",
    0x002BE16C: "fn_002be16c",
    0x002BE4DC: "fn_002be4dc",
    0x002BE77C: "fn_002be77c",
    0x002BE7FC: "fn_002be7fc",
    0x002BF460: "fn_002bf460",
    0x002BF6D0: "fn_002bf6d0",
    0x002BF710: "fn_002bf710",
}

SELF_ADDR = 0x00710000
NEG_OBJ_ADDR = 0x00720000
POS_OBJ_ADDR = 0x00721000
INFO_ADDR = 0x00722000
BOX_W_ADDR = 0x00723000
STR_NEG_ADDR = 0x00724000
STR_POS_ADDR = 0x00724100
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
        "kind": 0, "dx": 10, "dy": -4, "alpha": 0.85,
        "s1c": 1, "s20": 0, "s21": 0, "s22": 0, "s23": 0, "s25": 0, "s27": 0,
        "base_xy": (100, 50), "s34": 3,
        "neg_72": 0x0016, "neg_76": 42,
        "pos_44": 0x002A, "pos_46": 0x1234, "pos_48": 99, "pos_null": False,
    }
    return [
        dict(base, kind=0, s22=1),
        dict(base, kind=0, s25=0, s27=0),
        dict(base, kind=0, s25=1, s27=0),
        dict(base, kind=1, s20=1, s21=1),
        dict(base, kind=1, s20=0),
        dict(base, kind=2, s34=-1, s23=1),
        dict(base, kind=2, s34=3, s23=0, s1c=1),
        dict(base, kind=3, s34=-1),
        dict(base, kind=3, s34=3, pos_44=0x0002),
        dict(base, kind=3, s34=3, pos_44=0x0000),
        dict(base, kind=4, s34=-1),
        dict(base, kind=4, s34=3),
        dict(base, kind=5),
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> list:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00240000, 0x000A0000, UC_PROT_ALL)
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

    uc.mem_write(NEG_OBJ_ADDR + 0x72, struct.pack("<H", case["neg_72"]))
    uc.mem_write(NEG_OBJ_ADDR + 0x76, struct.pack("<B", case["neg_76"]))
    uc.mem_write(POS_OBJ_ADDR + 0x44, struct.pack("<HhB", case["pos_44"], case["pos_46"], case["pos_48"]))
    uc.mem_write(BOX_W_ADDR, struct.pack("<h", 80))
    uc.mem_write(INFO_ADDR + 8, struct.pack("<hhI", 6, -4, BOX_W_ADDR))
    uc.mem_write(STR_NEG_ADDR, b"Hero\x00")
    uc.mem_write(STR_POS_ADDR, b"Demon\x00")

    uc.mem_write(SELF_ADDR + 0x1C, struct.pack("<i", case["s1c"]))
    uc.mem_write(SELF_ADDR + 0x20, struct.pack("<BBBBBBBB", case["s20"], case["s21"], case["s22"], case["s23"], 0, case["s25"], 0, case["s27"]))
    uc.mem_write(SELF_ADDR + 0x2C, struct.pack("<iii", case["base_xy"][0], case["base_xy"][1], case["s34"]))

    log: list[tuple] = []

    def read_cstr(addr: int) -> bytes:
        return bytes(uc.mem_read(addr, 32)).split(b"\x00", 1)[0]

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        if name == "fn_002b66ec":
            log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, NEG_OBJ_ADDR)
        elif name == "fn_002a89e4":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0 if case["pos_null"] else POS_OBJ_ADDR)
        elif name == "fn_002b0788":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x300 + r0)
        elif name == "fn_002bf6d0":
            log.append((name, r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, INFO_ADDR)
        elif name == "fn_002bd3ec":
            log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, STR_NEG_ADDR)
        elif name == "fn_002bd258":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, STR_POS_ADDR)
        elif name == "fn_002be7fc":
            fmt = read_cstr(r1)
            if fmt == b"%s":
                out = read_cstr(r2) + b"\x00"
            else:
                out = f"{r2}".encode() + b"\x00"
            uc_inst.mem_write(r0, out)
            log.append((name, fmt, out[:-1]))
        elif name == "fn_002b7118":
            s = read_cstr(r0)
            log.append((name, s, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, len(s) * 8)
        elif name == "fn_002bf460":
            sargs = struct.unpack("<2I", uc_inst.mem_read(sp, 8))
            log.append((name, r0, r1, r2, r3, sargs))
        elif name == "fn_002b6a98":
            s0, = struct.unpack("<I", uc_inst.mem_read(sp, 4))
            log.append((name, r0, r1, r2, r3, s0))
        elif name == "fn_002bf710":
            log.append((name, uc_inst.reg_read(UC_ARM_REG_S0)))
        elif name == "fn_002be77c":
            svals = tuple(uc_inst.reg_read(reg) for reg in (UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2, UC_ARM_REG_S3, UC_ARM_REG_S4))
            log.append((name, r0, r1, read_cstr(r2), svals))
        elif name == "fn_002be16c":
            s0, s1, s2 = struct.unpack("<3I", uc_inst.mem_read(sp, 12))
            log.append((name, r0, r1, r2, r3, s0, s1, read_cstr(s2)))
        else:
            log.append((name, r0))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_R1, case["kind"])
    uc.reg_write(UC_ARM_REG_R2, case["dx"])
    uc.reg_write(UC_ARM_REG_R3, case["dy"])
    uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", case["alpha"]))[0])
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)
    return log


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


class TestUiFunc00251fd8(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_frame_id", "0x002bf460)(2u, 0x19u, a2, x, y, 0x65u);", "0x002bf460)(2u, 0x19u, a2, x, y, 0x66u);"),
            ("wrong_dim_scale", "alpha * 0.32f", "alpha * 0.50f"),
            ("wrong_icon_arg", "0x6au,\n                0u);", "0x6bu,\n                0u);"),
            ("wrong_text_color", "0xdc0f14ffu : 0xffffffffu;", "0x11223344u : 0xffffffffu;"),
            ("wrong_case4_arg", "0x79u,\n                buf);", "0x7au,\n                buf);"),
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
