#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for shop_func_003a2e64 (0x003a2e64)."""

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

FUNC_NAME = "shop_func_003a2e64"
ORIG_ADDR = 0x003A2E64
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x4000, 0xE1A0, 0x5A15, 0xE284, 0x0008, 0xE590,
    0x6B02, 0xE284, 0x8000, 0xE3A0, 0x0006, 0xE350, 0x7003, 0xE3A0,
    0x5ED2, 0xE285, 0x6028, 0xE286, 0xF100, 0x379F, 0x81F0, 0xE8BD,
    0x2EAC, 0x003A, 0x2F18, 0x003A, 0x2F7C, 0x003A, 0x2FD8, 0x003A,
    0x304C, 0x003A, 0x3100, 0x003A, 0x0160, 0xE594, 0x1FB2, 0xE28F,
    0xB857, 0xEBFB, 0x2168, 0xE594, 0x1000, 0xE1A0, 0x0002, 0xE1A0,
    0xD0C6, 0xEBFB, 0x0168, 0xE594, 0xF000, 0xE320, 0xEC39, 0xEBF7,
    0x02B4, 0xE59F, 0x800C, 0xE584, 0x1000, 0xE3E0, 0xC00D, 0xE240,
    0x3009, 0xE240, 0x8004, 0xE78C, 0x5005, 0xE240, 0xC001, 0xE240,
    0x8004, 0xE783, 0x8004, 0xE785, 0x6003, 0xE280, 0x8004, 0xE7CC,
    0x8000, 0xE7C4, 0x2001, 0xE3A0, 0x1004, 0xE786, 0x2008, 0xE584,
    0x81F0, 0xE8BD, 0x0168, 0xE594, 0xEC26, 0xEBF7, 0x000C, 0xE594,
    0x0001, 0xE280, 0x000A, 0xE350, 0x000C, 0xE584, 0xFFD6, 0xBAFF,
    0x7074, 0xEBFB, 0x0000, 0xE350, 0xF000, 0xE320, 0x0004, 0x1A00,
    0x0168, 0xE594, 0xEC1B, 0xEBF7, 0x0002, 0xE350, 0xF000, 0xE320,
    0xFFCD, 0x1AFF, 0xF000, 0xE320, 0x3EB9, 0xEBFA, 0xF000, 0xE320,
    0xF000, 0xE320, 0xD06E, 0xEBFB, 0x4008, 0xE284, 0x0002, 0xE3A0,
    0x0101, 0xE884, 0x81F0, 0xE8BD, 0xF000, 0xE320, 0xF800, 0xEBFB,
    0x0000, 0xE350, 0xF000, 0xE320, 0xFFBF, 0x0AFF, 0x0160, 0xE594,
    0x1F7E, 0xE28F, 0xB81E, 0xEBFB, 0x2168, 0xE594, 0x1000, 0xE1A0,
    0x0002, 0xE1A0, 0xD08D, 0xEBFB, 0x0168, 0xE594, 0xF000, 0xE320,
    0xEC00, 0xEBF7, 0x1000, 0xE3A0, 0x0FEA, 0xE284, 0x4103, 0xEBFA,
    0x0077, 0xE3A0, 0xF000, 0xE320, 0x56E9, 0xEBFC, 0x7008, 0xE584,
    0x81F0, 0xE8BD, 0x6FF2, 0xE284, 0x1000, 0xE3A0, 0x0006, 0xE1A0,
    0x588D, 0xEBFC, 0x0006, 0xE1A0, 0xF000, 0xE320, 0x6FDE, 0xEBFC,
    0x7000, 0xE1A0, 0x0006, 0xE1A0, 0x6FDE, 0xEBFC, 0x1000, 0xE1A0,
    0x2007, 0xE1A0, 0x0D0E, 0xE284, 0x38F0, 0xEBFA, 0x0168, 0xE594,
    0xF000, 0xE320, 0xEBE7, 0xEBF7, 0x0006, 0xE1A0, 0xF000, 0xE320,
    0x08DA, 0xE1D0, 0x0000, 0xE350, 0xF000, 0xE320, 0xFF96, 0x0AFF,
    0x0000, 0xE595, 0x1000, 0xE3A0, 0xEE1F, 0xEBFB, 0x0004, 0xE3A0,
    0x0008, 0xE584, 0x81F0, 0xE8BD, 0x0168, 0xE594, 0xEBD9, 0xEBF7,
    0x1B27, 0xE284, 0x10A8, 0xE281, 0x7001, 0xE1A0, 0x0006, 0xE1A0,
    0x369F, 0xEBFA, 0x085C, 0xE594, 0x1000, 0xE590, 0x200C, 0xE591,
    0x1007, 0xE1A0, 0xFF32, 0xE12F, 0x0007, 0xE1A0, 0x4147, 0xEBFA,
    0x1002, 0xE3A0, 0x0FEA, 0xE284, 0x4111, 0xEBFA, 0x1003, 0xE3A0,
    0x0FEA, 0xE284, 0x410E, 0xEBFA, 0x0007, 0xE1A0, 0xF000, 0xE320,
    0x41BD, 0xEBFA, 0x0080, 0xE080, 0x0080, 0xE084, 0x0C9D, 0xE280,
    0x01BE, 0xE1D0, 0xBCC4, 0xEBFB, 0xF000, 0xE320, 0xF000, 0xE320,
    0x7010, 0xEBFB, 0x0000, 0xE350, 0xF000, 0xE320, 0xFF6E, 0x0AFF,
    0x3E5B, 0xEBFA, 0xF000, 0xE320, 0xF000, 0xE320, 0xD010, 0xEBFB,
    0x4008, 0xE284, 0x0005, 0xE3A0, 0x0101, 0xE884, 0x1000, 0xE3A0,
    0x0000, 0xE595, 0x41F0, 0xE8BD, 0xE576, 0xEAFB, 0xF000, 0xE320,
    0xF79F, 0xEBFB, 0x0000, 0xE350, 0xF000, 0xE320, 0xFF5E, 0x0AFF,
    0xE55C, 0xEBFB, 0x0001, 0xE350, 0xF000, 0xE320, 0xFF5A, 0x1AFF,
    0x0004, 0xE1A0, 0xF919, 0xEBFF, 0x085C, 0xE594, 0xF000, 0xE320,
    0x422B, 0xEBFA, 0x0006, 0xE1A0, 0xF000, 0xE320, 0x4219, 0xEBFA,
    0x6801, 0xE284, 0x6C5D, 0xE286, 0x5000, 0xE3A0, 0x05F0, 0xE1D6,
    0x0000, 0xE350, 0x0005, 0xDA00, 0xF000, 0xE320, 0x57A8, 0xEBFC,
    0x05F0, 0xE1D6, 0x5001, 0xE285, 0x0005, 0xE150, 0xFFF9, 0xCAFF,
    0x4004, 0xE284, 0x0180, 0xE884, 0x81F0, 0xE8BD, 0x6873, 0x706F,
    0x4B5F, 0x6E61, 0x6574, 0x3169, 0x0000, 0x0000, 0x5D65, 0x0001,
    0x6873, 0x706F, 0x4B5F, 0x6E61, 0x6574, 0x3269, 0x0000, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "00291018": 0x00291018,
    "002971e4": 0x002971E4,
    "0019dfbc": 0x0019DFBC,
    "0027f10c": 0x0027F10C,
    "00232a48": 0x00232A48,
    "00297128": 0x00297128,
    "002a0f88": 0x002A0F88,
    "002333d4": 0x002333D4,
    "002b8b78": 0x002B8B78,
    "002b9220": 0x002B9220,
    "002bef70": 0x002BEF70,
    "002bef7c": 0x002BEF7C,
    "002313d4": 0x002313D4,
    "0029e8c0": 0x0029E8C0,
    "00230ae8": 0x00230AE8,
    "002335a4": 0x002335A4,
    "002334d8": 0x002334D8,
    "002337a0": 0x002337A0,
    "shop_func_002923d0": 0x002923D0,
    "0029c6dc": 0x0029C6DC,
    "0029c68c": 0x0029C68C,
    "003a1594": 0x003A1594,
    "002339e8": 0x002339E8,
    "002339ac": 0x002339AC,
    "002b9008": 0x002B9008,
    "vfunc3": 0x00501000,
}

CAND_BASE = 0x01000000
DATA_BASE = 0x01800000
STACK_BASE = 0x02000000


def parse_elf(elf_bytes: bytes):
    shoff = struct.unpack_from("<I", elf_bytes, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", elf_bytes, 0x2E)
    secs = []
    for i in range(shnum):
        off = shoff + i * shentsize
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_addralign, sh_entsize = struct.unpack_from(
            "<IIIIIIIIII", elf_bytes, off
        )
        secs.append((sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_entsize))

    shstr_off = secs[shstrndx][4]

    def sec_name(idx):
        n = secs[idx][0]
        end = elf_bytes.index(b"\x00", shstr_off + n)
        return elf_bytes[shstr_off + n : end].decode("ascii", "replace")

    sec_map = {sec_name(i): (i, secs[i]) for i in range(shnum)}
    sym_idx, sym_sec = sec_map[".symtab"]
    str_sec = secs[sym_sec[6]]
    str_off = str_sec[4]

    def sym_name(off):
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

    ext_addrs = dict(STUBS)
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
            sname, sval, _, _, shndx = syms[rsym]
            if sname in ext_addrs:
                target = ext_addrs[sname]
            elif shndx in sec_addrs:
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
            elif rtype == 42:
                continue
            else:
                raise RuntimeError(f"Unsupported reloc {rtype} for {sname}")

    func_sym = [s for s in syms if s[0] == FUNC_NAME][0]
    data_chunks = [(sec_addrs[idx], bytes(buf)) for idx, buf in sec_bufs.items() if idx != text_idx]
    return CAND_BASE + func_sym[1], func_sym[2], bytes(text), data_chunks


def read_cstr(uc: Uc, addr: int) -> str:
    raw = uc.mem_read(addr, 64)
    end = raw.find(b"\x00")
    return bytes(raw[:end] if end >= 0 else raw).decode("ascii", "replace")


def run_case(entry: int, code_base: int, code_bytes: bytes, data_chunks, cfg: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00100000, 0x00500000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    uc.mem_write(code_base, code_bytes)
    for daddr, dbytes in data_chunks:
        uc.mem_write(daddr, dbytes)

    state = 0x01900000
    uc.mem_write(state + 0x04, struct.pack("<III", 9, cfg["op"], cfg["cnt"]))
    uc.mem_write(state + 0x160, struct.pack("<II", 0x1111, 0x2222))
    uc.mem_write(state + 0x168, struct.pack("<I", 0x3333))
    vobj = 0x01940000
    vtable = 0x01941000
    uc.mem_write(state + 0x85C, struct.pack("<I", vobj))
    uc.mem_write(vobj, struct.pack("<I", vtable))
    uc.mem_write(vtable + 0x0C, struct.pack("<I", STUBS["vfunc3"]))
    uc.mem_write(state + 0x3C8 + 0x8A, struct.pack("<b", cfg["s8a"]))
    uc.mem_write(state + 0x9D1E + 2 * 6, struct.pack("<H", 0x4567))
    uc.mem_write(state + 0x15D20, struct.pack("<I", 0x7777))
    uc.mem_write(state + 0x15D50, struct.pack("<h", cfg["n_items"]))
    uc.mem_write(state + 0x15D58, struct.pack("<IIII", 1, 2, 3, 4))

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["00291018"]:
            call_log.append(("291018", uc_inst.reg_read(UC_ARM_REG_R0), read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R1))))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x55)
        elif address == STUBS["002971e4"]:
            call_log.append(("2971e4", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["0019dfbc"]:
            call_log.append(("19dfbc", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_fbc"])
        elif address == STUBS["0027f10c"]:
            call_log.append(("27f10c",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_10c"])
        elif address == STUBS["00232a48"]:
            call_log.append(("232a48",))
        elif address == STUBS["00297128"]:
            call_log.append(("297128",))
        elif address == STUBS["002a0f88"]:
            call_log.append(("2a0f88",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_f88"])
        elif address == STUBS["002333d4"]:
            call_log.append(("2333d4", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["002b8b78"]:
            call_log.append(("2b8b78", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["002b9220"]:
            call_log.append(("2b9220", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["002bef70"]:
            call_log.append(("2bef70", uc_inst.reg_read(UC_ARM_REG_R0) - state))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x11)
        elif address == STUBS["002bef7c"]:
            call_log.append(("2bef7c", uc_inst.reg_read(UC_ARM_REG_R0) - state))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x22)
        elif address == STUBS["002313d4"]:
            call_log.append(("2313d4", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2)))
        elif address == STUBS["0029e8c0"]:
            call_log.append(("29e8c0", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["00230ae8"]:
            call_log.append(("230ae8", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1) - state))
        elif address == STUBS["vfunc3"]:
            call_log.append(("vfunc3", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1) - state))
        elif address == STUBS["002335a4"]:
            call_log.append(("2335a4", uc_inst.reg_read(UC_ARM_REG_R0) - state))
        elif address == STUBS["002334d8"]:
            call_log.append(("2334d8", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["002337a0"]:
            call_log.append(("2337a0", uc_inst.reg_read(UC_ARM_REG_R0) - state))
            uc_inst.reg_write(UC_ARM_REG_R0, 2)
        elif address == STUBS["shop_func_002923d0"]:
            call_log.append(("2923d0", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["0029c6dc"]:
            call_log.append(("29c6dc", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["0029c68c"]:
            call_log.append(("29c68c",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_68c"])
        elif address == STUBS["003a1594"]:
            call_log.append(("3a1594", uc_inst.reg_read(UC_ARM_REG_R0) - state))
        elif address == STUBS["002339e8"]:
            call_log.append(("2339e8", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["002339ac"]:
            call_log.append(("2339ac", uc_inst.reg_read(UC_ARM_REG_R0) - state))
        elif address == STUBS["002b9008"]:
            call_log.append(("2b9008",))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    uc.reg_write(UC_ARM_REG_R0, state)

    uc.emu_start(entry, halt_addr, count=20000)
    hdr = bytes(uc.mem_read(state + 4, 12))
    tail = bytes(uc.mem_read(state + 0x15D58, 20))
    return call_log, hdr, tail


CASES = [
    {"op": 0, "cnt": 5, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 1, "cnt": 8, "ret_fbc": 2, "ret_10c": 1, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 1, "cnt": 9, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 1, "cnt": 9, "ret_fbc": 2, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 1, "cnt": 9, "ret_fbc": 0, "ret_10c": 1, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 2, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 2, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 1, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 3, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 3, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": -1, "ret_68c": 0, "n_items": 0},
    {"op": 4, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 4, "cnt": 0, "ret_fbc": 0, "ret_10c": 1, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 5, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 5, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 1, "s8a": 0, "ret_68c": 0, "n_items": 0},
    {"op": 5, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 1, "s8a": 0, "ret_68c": 1, "n_items": 3},
    {"op": 6, "cnt": 0, "ret_fbc": 0, "ret_10c": 0, "ret_f88": 0, "s8a": 0, "ret_68c": 0, "n_items": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestShopFunc003a2e64(unittest.TestCase):
    def test_differential(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        entry, _, text, data_chunks = compile_candidate(src)
        for i, cfg in enumerate(CASES):
            with self.subTest(case=i):
                orig_out = run_case(ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg)
                cand_out = run_case(entry, CAND_BASE, text, data_chunks, cfg)
                self.assertEqual(cand_out, orig_out)

    def test_negative_controls(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        base_src = src.read_text(encoding="utf-8")
        orig_all = [run_case(ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg) for cfg in CASES]

        mutants = [
            ("wrong_kantei1", '"shop_Kantei1"', '"shop_Kantei3"'),
            ("wrong_kantei2", '"shop_Kantei2"', '"shop_Kantei3"'),
            ("wrong_cnt10", "cnt < 10", "cnt < 11"),
            ("wrong_b78", "fn_2b8b78(0x77u);", "fn_2b8b78(0x78u);"),
            ("wrong_idx6", "idx * 6u", "idx * 4u"),
        ]
        with tempfile.TemporaryDirectory() as td:
            for name, old, new in mutants:
                self.assertIn(old, base_src, f"Missing mutant target {name}")
                mut_path = pathlib.Path(td) / f"{name}.cpp"
                mut_path.write_text(base_src.replace(old, new, 1), encoding="utf-8")
                entry, _, text, data_chunks = compile_candidate(mut_path)
                cand_all = [run_case(entry, CAND_BASE, text, data_chunks, cfg) for cfg in CASES]
                self.assertNotEqual(cand_all, orig_all, f"Mutant {name} was not caught!")


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestShopFunc003a2e64)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
