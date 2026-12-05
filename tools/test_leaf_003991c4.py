#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_003991c4 (0x003991c4)."""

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

FUNC_NAME = "camp_func_003991c4"
ORIG_ADDR = 0x003991C4
ORIG_HALFWORDS = [
    0x4FF8, 0xE92D, 0x4000, 0xE1A0, 0x6000, 0xE3A0, 0x7FAF, 0xEBFC,
    0x0001, 0xE350, 0x7000, 0xE1A0, 0x0002, 0x1357, 0x0006, 0x1357,
    0x00E4, 0x1A00, 0x7FAE, 0xEBFC, 0x1B01, 0xE284, 0x5000, 0xE1A0,
    0x1F47, 0xE281, 0x0003, 0xE3A0, 0x1000, 0xE58D, 0x1080, 0xE084,
    0x1B02, 0xE281, 0x12F0, 0xE1D1, 0x0005, 0xE151, 0x004F, 0x1A00,
    0x0000, 0xE355, 0x004D, 0xDA00, 0x1029, 0xE5D4, 0x8000, 0xE3A0,
    0x6003, 0xE240, 0x0000, 0xE351, 0x0024, 0x0A00, 0x0005, 0xE1A0,
    0x5996, 0xEBFC, 0x0000, 0xE350, 0x01D0, 0x11C4, 0xB33C, 0xE59F,
    0x9010, 0xE284, 0x01F8, 0x11C4, 0x0006, 0xE1A0, 0x1008, 0xE1A0,
    0x169B, 0xE0E0, 0x0600, 0xE899, 0x11C0, 0xE1A0, 0x0FC0, 0xE041,
    0x0180, 0xE040, 0x1080, 0xE086, 0x0000, 0xE59D, 0x00B8, 0xEBFC,
    0x0006, 0xE1A0, 0x869B, 0xE0E0, 0x6000, 0xE1A0, 0x01C0, 0xE1A0,
    0x1FC6, 0xE040, 0x0000, 0xE59D, 0x118B, 0xEBFC, 0x0000, 0xE59D,
    0xF000, 0xE320, 0x9F01, 0xEBFA, 0x0010, 0xE584, 0x0000, 0xE59D,
    0x1444, 0xEBFC, 0x1010, 0xE594, 0x6001, 0xE3A0, 0x0014, 0xE584,
    0x0009, 0xE151, 0x000A, 0x0150, 0x0027, 0x0A00, 0x001E, 0xEA00,
    0xB2BC, 0xE59F, 0x1008, 0xE1A0, 0x0006, 0xE1A0, 0x9010, 0xE284,
    0x169B, 0xE0E0, 0x0600, 0xE899, 0x8648, 0xE5C4, 0x11C0, 0xE1A0,
    0x0FC0, 0xE041, 0x0200, 0xE040, 0x1006, 0xE080, 0x0D16, 0xE284,
    0x0097, 0xEBFC, 0x1008, 0xE1A0, 0x169B, 0xE0E6, 0x0D16, 0xE284,
    0x11C6, 0xE1A0, 0x1FC6, 0xE041, 0x116B, 0xEBFC, 0x0D16, 0xE284,
    0xF000, 0xE320, 0x9EE1, 0xEBFA, 0x0010, 0xE584, 0x0D16, 0xE284,
    0x1424, 0xEBFC, 0x1010, 0xE594, 0x6001, 0xE3A0, 0x0014, 0xE584,
    0x0009, 0xE151, 0x000A, 0x0150, 0x0007, 0x0A00, 0x0244, 0xE59F,
    0x8BAD, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320, 0x0002, 0xEA00,
    0x0001, 0xE280, 0x008A, 0xE350, 0xFFA7, 0xBAFF, 0x008B, 0xE3A0,
    0x1080, 0xE084, 0x1B02, 0xE281, 0x12F0, 0xE1D1, 0x0005, 0xE151,
    0x0035, 0x1A00, 0x808B, 0xE240, 0x0B01, 0xE284, 0x0F79, 0xE280,
    0xA000, 0xE1A0, 0x9EC5, 0xEBFA, 0x9000, 0xE1A0, 0x000A, 0xE1A0,
    0x1408, 0xEBFC, 0x0D16, 0xE284, 0xF000, 0xE320, 0x1405, 0xEBFC,
    0x1029, 0xE5D4, 0x6070, 0xE6BF, 0x0000, 0xE351, 0x000E, 0x1A00,
    0x0001, 0xE3A0, 0x0648, 0xE5C4, 0x1006, 0xE3A0, 0x0D16, 0xE284,
    0x113D, 0xEBFC, 0x1008, 0xE1A0, 0x000A, 0xE1A0, 0x0060, 0xEBFC,
    0x0D16, 0xE284, 0xF000, 0xE320, 0x9EB0, 0xEBFA, 0x0010, 0xE584,
    0x0D16, 0xE284, 0x13F3, 0xEBFC, 0x0014, 0xE584, 0x0002, 0xE357,
    0x000A, 0x0A00, 0x0006, 0xE357, 0x0006, 0x0A00, 0x0005, 0xE1A0,
    0x5922, 0xEBFC, 0x0000, 0xE350, 0xF000, 0xE320, 0x0001, 0x0A00,
    0x0170, 0xE59F, 0x8B78, 0xEBFC, 0x6001, 0xE3A0, 0x000D, 0xEA00,
    0x000A, 0xE1A0, 0x9E9D, 0xEBFA, 0x0009, 0xE150, 0xF000, 0xE320,
    0xFFF6, 0x1AFF, 0x0D16, 0xE284, 0x13DE, 0xEBFC, 0x0006, 0xE150,
    0xF000, 0xE320, 0xFFF1, 0x1AFF, 0xFFF2, 0xEAFF, 0x0001, 0xE280,
    0x008E, 0xE350, 0xFFC1, 0xBAFF, 0x0029, 0xE5D4, 0x0000, 0xE350,
    0x02FC, 0x11D4, 0x007E, 0x1350, 0x003F, 0xDA00, 0x0B02, 0xE284,
    0x12F0, 0xE1D0, 0x0005, 0xE151, 0x000C, 0x1A00, 0x0000, 0xE59D,
    0x1775, 0xEBFC, 0x4000, 0xE1A0, 0x0000, 0xE59D, 0x176C, 0xEBFC,
    0x0004, 0xE080, 0x1001, 0xE240, 0x0000, 0xE351, 0x0000, 0xA59D,
    0x1654, 0xABFC, 0xF000, 0xE320, 0xF000, 0xE320, 0x002E, 0xEA00,
    0x12F2, 0xE1D0, 0x0005, 0xE151, 0x0011, 0x1A00, 0x0000, 0xE59D,
    0x1765, 0xEBFC, 0x4000, 0xE1A0, 0x0000, 0xE59D, 0x175C, 0xEBFC,
    0x0004, 0xE080, 0x4001, 0xE280, 0x0000, 0xE59D, 0x1703, 0xEBFC,
    0x0004, 0xE150, 0xF000, 0xE320, 0x001F, 0xDA00, 0x0000, 0xE59D,
    0x1004, 0xE1A0, 0x163F, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0019, 0xEA00, 0x02F4, 0xE1D0, 0x0005, 0xE150, 0x0016, 0x1A00,
    0x0000, 0xE59D, 0x16F5, 0xEBFC, 0x5000, 0xE1A0, 0x1068, 0xE59F,
    0x002E, 0xE3A0, 0x9868, 0xEBFC, 0x4000, 0xE1A0, 0xF000, 0xE320,
    0xA819, 0xEBF8, 0x10BA, 0xE1D4, 0x0001, 0xE040, 0x0070, 0xE6BF,
    0x0000, 0xE350, 0x0008, 0xBA00, 0x100C, 0xE594, 0x10F2, 0xE1D1,
    0x0000, 0xE151, 0x0004, 0xDA00, 0x0590, 0xE000, 0xB2FD, 0xEBFC,
    0x1070, 0xE6BF, 0x0000, 0xE59D, 0x1622, 0xEBFC, 0x0000, 0xE356,
    0x0007, 0x11A0, 0x0000, 0x1A00, 0x0000, 0xE3A0, 0x8FF8, 0xE8BD,
    0x2493, 0x9249, 0x8889, 0x8888, 0x016C, 0x0100, 0x014E, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

CALLEE_ADDRS = [
    0x001C35A0,
    0x00240EA4,
    0x00299558,
    0x0029D8C0,
    0x0029E3BC,
    0x0029EDFC,
    0x0029F0F4,
    0x0029F248,
    0x0029F260,
    0x002AF894,
    0x002B9094,
    0x002B90A8,
    0x002BC200,
    0x002BF6D0,
    0x002C615C,
]

CAND_BASE = 0x01000000
DATA_BASE = 0x01800000
OBJ_BASE = 0x01900000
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


def compile_candidate(source_text: str):
    with tempfile.TemporaryDirectory() as tmpdir:
        tmp = pathlib.Path(tmpdir)
        src_path = tmp / "cand.cpp"
        obj_path = tmp / "cand.o"
        src_path.write_text(source_text, encoding="utf-8")
        res = compile_tu_armv6k(src_path, obj_path)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj_path.read_bytes())


def run_func(code_bytes, extra_sections, entry_addr, base_addr, case):
    ret_2b9094, ret_2b90a8, flag29, f2c, init10, init14, slot_idx, ret_2af894, ret_240ea4, ret_29e3bc, page_info, ret_1c35a0 = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x001C0000, 0x00240000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    self_ptr = OBJ_BASE
    uc.mem_write(self_ptr, b"\x00" * 0xA00)
    uc.mem_write(self_ptr + 0x10, struct.pack("<II", init10, init14))
    uc.mem_write(self_ptr + 0x29, bytes([flag29]))
    uc.mem_write(self_ptr + 0x2C, struct.pack("<h", f2c))
    if 0 <= slot_idx < 0x90:
        uc.mem_write(self_ptr + 0x820 + slot_idx * 2, struct.pack("<h", ret_2b90a8))

    desc_ptr = OBJ_BASE + 0x5000
    sub_desc = OBJ_BASE + 0x6000
    uc.mem_write(desc_ptr + 0x0A, struct.pack("<H", page_info[0]))
    uc.mem_write(desc_ptr + 0x0C, struct.pack("<I", sub_desc))
    uc.mem_write(sub_desc + 0x02, struct.pack("<h", page_info[1]))

    sp = STACK_BASE + 0x80000
    ret_sentinel = 0x003F0000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)
    uc.reg_write(UC_ARM_REG_R0, self_ptr)

    events = []
    idx_ea4 = [0]
    idx_3bc = [0]
    callee_set = set(CALLEE_ADDRS)

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        if address == 0x002B9094:
            events.append(("2b9094",))
            u.reg_write(UC_ARM_REG_R0, ret_2b9094)
        elif address == 0x002B90A8:
            events.append(("2b90a8",))
            u.reg_write(UC_ARM_REG_R0, ret_2b90a8 & 0xFFFFFFFF)
        elif address == 0x002AF894:
            events.append(("2af894", r0))
            u.reg_write(UC_ARM_REG_R0, ret_2af894)
        elif address == 0x00240EA4:
            val = ret_240ea4[min(idx_ea4[0], len(ret_240ea4) - 1)]
            idx_ea4[0] += 1
            events.append(("240ea4", r0 - self_ptr))
            u.reg_write(UC_ARM_REG_R0, val)
        elif address == 0x0029E3BC:
            val = ret_29e3bc[min(idx_3bc[0], len(ret_29e3bc) - 1)]
            idx_3bc[0] += 1
            events.append(("29e3bc", r0 - self_ptr))
            u.reg_write(UC_ARM_REG_R0, val)
        elif address in (0x00299558, 0x0029D8C0, 0x0029EDFC):
            events.append((f"{address:08x}", r0 - self_ptr, r1))
        elif address in (0x0029F0F4, 0x0029F248, 0x0029F260):
            events.append((f"{address:08x}", r0 - self_ptr))
            u.reg_write(UC_ARM_REG_R0, 3 if address == 0x0029F260 else (2 if address == 0x0029F248 else 10))
        elif address == 0x002BF6D0:
            events.append(("2bf6d0", r0, r1))
            u.reg_write(UC_ARM_REG_R0, desc_ptr)
        elif address == 0x001C35A0:
            events.append(("1c35a0",))
            u.reg_write(UC_ARM_REG_R0, ret_1c35a0)
        elif address == 0x002C615C:
            num = struct.unpack("<i", struct.pack("<I", r0))[0]
            den = struct.unpack("<i", struct.pack("<I", r1))[0]
            events.append(("2c615c", num, den))
            u.reg_write(UC_ARM_REG_R0, int(num / den) & 0xFFFFFFFF)
        elif address == 0x002BC200:
            events.append(("2bc200", r0))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x001C0000, end=0x002D0000)
    uc.emu_start(entry_addr, ret_sentinel, count=50000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_10, out_14, out_18, out_1c = struct.unpack("<4I", uc.mem_read(self_ptr + 0x10, 16))
    out_648 = uc.mem_read(self_ptr + 0x648, 1)[0]
    return (ret, tuple(events), out_10, out_14, out_18, out_1c, out_648)


def make_cases():
    return [
        # (ret_2b9094, ret_2b90a8, flag29, f2c, init10, init14, slot_idx, ret_2af894, ret_240ea4, ret_29e3bc, page_info, ret_1c35a0)
        (0, 1, 0, 0, 0, 0, 3, 0, [0], [0], (0, 1), 0),
        (1, 0, 0, 0, 0, 0, 3, 0, [0], [0], (0, 1), 0),
        (1, 5, 1, 0, 10, 20, 18, 1, [10, 10], [20, 20], (0, 1), 0),
        (1, 5, 1, 0, 10, 20, 18, 0, [99, 99], [88, 88], (0, 1), 0),
        (1, 5, 0, 0, 10, 20, 19, 0, [10, 10], [20, 20], (0, 1), 0),
        (1, 5, 0, 0, 10, 20, 19, 0, [99, 99], [88, 88], (0, 1), 0),
        (2, 5, 0, 0, 10, 20, 0x8C, 0, [11, 22], [33, 33], (0, 1), 0),
        (2, 5, 0, 0, 10, 20, 0x8C, 0, [11, 99], [33, 33], (0, 1), 0),
        (6, 5, 1, 0, 10, 20, 0x8C, 1, [11, 22], [33, 33], (0, 1), 0),
        (1, 5, 1, 0x7F, 10, 20, 0, 1, [10], [20], (0, 1), 0),
        (1, 5, 1, 0x7F, 10, 20, 1, 1, [10], [20], (0, 1), 0),
        (1, 5, 1, 0x7F, 10, 20, 2, 1, [10], [20], (2, 5), 4),
    ]


class TestCampFunc003991c4(unittest.TestCase):
    def test_equivalence_and_mutants(self):
        src_text = (REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp").read_text(encoding="utf-8")
        cand_text, cand_extra, cand_entry, cand_size = compile_candidate(src_text)
        cases = make_cases()

        for idx, case in enumerate(cases):
            with self.subTest(case=idx):
                orig_res = run_func(ORIG_BYTES, [], ORIG_ADDR, ORIG_ADDR, case)
                cand_res = run_func(cand_text, cand_extra, cand_entry, CAND_BASE, case)
                self.assertEqual(cand_res, orig_res)

        mutants = [
            ("wrong_cmd_6", "cmd != 6", "cmd != 7"),
            ("wrong_div14", "const s32 rem = rel % 14;", "const s32 rem = rel % 15;"),
            ("wrong_div15", "const s32 rem = rel % 15;", "const s32 rem = rel % 14;"),
            ("wrong_f2c_thresh", "if (self[0x29] != 0u && *reinterpret_cast<const s16*>(self + 0x2cu) > 0x7e)", "if (self[0x29] != 0u && *reinterpret_cast<const s16*>(self + 0x2cu) > 0x7f)"),
            ("wrong_desc_param", "u8* desc = fn_2bf6d0(0x2eu, 0x14eu);", "u8* desc = fn_2bf6d0(0x2eu, 0x14fu);"),
        ]
        killed = 0
        for mname, old, new in mutants:
            self.assertIn(old, src_text, f"Mutant target missing: {mname}")
            mut_src = src_text.replace(old, new, 1)
            m_text, m_extra, m_entry, _ = compile_candidate(mut_src)
            differs = False
            for case in cases:
                orig_res = run_func(ORIG_BYTES, [], ORIG_ADDR, ORIG_ADDR, case)
                mut_res = run_func(m_text, m_extra, m_entry, CAND_BASE, case)
                if mut_res != orig_res:
                    differs = True
                    break
            self.assertTrue(differs, f"Mutant survived: {mname}")
            killed += 1

        print(f"PASS: {len(cases)} cases + {killed}/{len(mutants)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    unittest.main()
