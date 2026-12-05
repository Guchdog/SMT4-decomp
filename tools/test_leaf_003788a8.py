#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_003788a8 (0x003788a8)."""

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

FUNC_NAME = "ui_func_003788a8"
ORIG_ADDR = 0x003788A8
ORIG_HALFWORDS = [
    0x4FFF, 0xE92D, 0xD094, 0xE24D, 0x5000, 0xE1A0, 0x7003, 0xE1A0,
    0x9002, 0xE1A0, 0x40D0, 0xE59D, 0x1000, 0xE592, 0x00BC, 0xE590,
    0xB688, 0xEB01, 0xA000, 0xE1A0, 0x0000, 0xE597, 0x0000, 0xE354,
    0x6000, 0xE3A0, 0x0028, 0xE58D, 0x0014, 0xE597, 0x002C, 0xE58D,
    0x0014, 0x0A00, 0x0000, 0xE594, 0x0000, 0xE350, 0xA000, 0x11A0,
    0x100A, 0xE1A0, 0x0050, 0xE28D, 0x0D96, 0xEB00, 0x1004, 0xE594,
    0x0000, 0xE351, 0x000B, 0x0A00, 0x2028, 0xE28D, 0x0050, 0xE28D,
    0xB8CD, 0xEB01, 0x0000, 0xE350, 0x000F, 0x03A0, 0x0029, 0x0A00,
    0x0050, 0xE28D, 0x0004, 0xE590, 0x1028, 0xE59D, 0x202C, 0xE28D,
    0x1EAB, 0xEB00, 0x0028, 0xE58D, 0x0098, 0xE59D, 0xC080, 0xE28D,
    0x130C, 0xE59F, 0x8000, 0xE3A0, 0xB004, 0xE590, 0x0000, 0xE3E0,
    0x0041, 0xE88C, 0x3004, 0xE3A0, 0x2008, 0xE3A0, 0x0008, 0xE28D,
    0x357A, 0xFAFD, 0x12E8, 0xE59F, 0x3004, 0xE3A0, 0x2008, 0xE3A0,
    0x0030, 0xE28D, 0x3575, 0xFAFD, 0x0098, 0xE59D, 0x1080, 0xE28D,
    0x0000, 0xE35A, 0x009C, 0xE590, 0x0401, 0xE881, 0x0009, 0x0A00,
    0x0000, 0xE354, 0x000D, 0x0A00, 0x0008, 0xE594, 0x0008, 0xE58D,
    0x000C, 0xE594, 0x0010, 0xE58D, 0x0010, 0xE594, 0x0018, 0xE58D,
    0x0014, 0xE594, 0x000C, 0xEA00, 0x0000, 0xE35B, 0x0005, 0x03A0,
    0x8001, 0x13A0, 0xFFF1, 0x1AFF, 0xD0A4, 0xE28D, 0x8FF0, 0xE8BD,
    0x0004, 0xE597, 0x0008, 0xE58D, 0x0008, 0xE597, 0x0010, 0xE58D,
    0x000C, 0xE597, 0x0018, 0xE58D, 0x0010, 0xE597, 0x4000, 0xE3A0,
    0x0020, 0xE58D, 0x0000, 0xE3E0, 0x1008, 0xE28D, 0x6184, 0xE081,
    0x0068, 0xE58D, 0x0004, 0xE595, 0x1000, 0xE596, 0x2068, 0xE28D,
    0x5231, 0xEBF7, 0x0000, 0xE350, 0xF000, 0xE320, 0x0023, 0x0A00,
    0x1068, 0xE59D, 0x00BC, 0xE595, 0xB62E, 0xEB01, 0x2000, 0xE1B0,
    0x2004, 0xE586, 0x0012, 0x0A00, 0x00BC, 0xE595, 0x0000, 0xE350,
    0x000C, 0x1280, 0x0000, 0xE58D, 0x0078, 0xE28D, 0x1004, 0xE080,
    0x0030, 0xE28D, 0x3004, 0xE595, 0x0184, 0xE080, 0x0D72, 0xEB00,
    0x0002, 0xE280, 0x0005, 0xE350, 0xF100, 0x379F, 0x0055, 0xEA00,
    0x8BC4, 0x0037, 0x8AAC, 0x0037, 0x8AB8, 0x0037, 0x8AB8, 0x0037,
    0x8AA0, 0x0037, 0x0000, 0xE35B, 0x0006, 0x03A0, 0x8001, 0x13A0,
    0xFFCC, 0x0AFF, 0x0008, 0xEA00, 0x0000, 0xE35B, 0x0003, 0x0A00,
    0x0001, 0xEA00, 0x0000, 0xE35B, 0x0040, 0x0A00, 0x8001, 0xE3A0,
    0x4001, 0xE284, 0x0004, 0xE354, 0xFFCD, 0x3AFF, 0x10A0, 0xE595,
    0x0098, 0xE59D, 0x202C, 0xE59D, 0x3008, 0xE285, 0x0965, 0xEB00,
    0x0A04, 0xED99, 0x0A5F, 0xEDDF, 0x4098, 0xE59D, 0x0AC0, 0xEEB8,
    0x0004, 0xE1A0, 0x0A20, 0xEE20, 0x0407, 0xEB00, 0x1014, 0xE5D9,
    0x0004, 0xE1A0, 0x032F, 0xEB00, 0x1015, 0xE5D9, 0x0004, 0xE1A0,
    0xF16E, 0xEBFC, 0x1018, 0xE5D7, 0x0098, 0xE59D, 0x087F, 0xEB00,
    0x11D9, 0xE1D7, 0x0098, 0xE59D, 0x08E1, 0xEB00, 0x1018, 0xE595,
    0x0000, 0xE351, 0x0002, 0x0A00, 0x201C, 0xE595, 0x0098, 0xE59D,
    0x0939, 0xEB00, 0x00C8, 0xE59D, 0x0000, 0xE350, 0x0001, 0x03A0,
    0x0003, 0x0A00, 0x0001, 0xE350, 0x1000, 0x13A0, 0x0000, 0xE3A0,
    0x10CC, 0x158D, 0x1028, 0xE59D, 0x008C, 0xE5CD, 0x00CC, 0xE59D,
    0x0000, 0xE358, 0x1088, 0xE58D, 0x0090, 0xE58D, 0x0018, 0x0A00,
    0x0004, 0xE595, 0x2088, 0xE28D, 0x1050, 0xE28D, 0x0050, 0xE58D,
    0x00BC, 0xE595, 0x0054, 0xE58D, 0x0080, 0xE28D, 0x0058, 0xE58D,
    0x0008, 0xE28D, 0x005C, 0xE58D, 0x0098, 0xE59D, 0x086D, 0xEB00,
    0x0000, 0xE350, 0x0009, 0x03A0, 0xFF86, 0x0AFF, 0x0025, 0xEA00,
    0xD0A4, 0xE28D, 0x0008, 0xE3A0, 0x8FF0, 0xE8BD, 0xD0A4, 0xE28D,
    0x0012, 0xE3A0, 0x8FF0, 0xE8BD, 0xD0A4, 0xE28D, 0x00FF, 0xE3A0,
    0x8FF0, 0xE8BD, 0x000C, 0xE59D, 0xA050, 0xE58D, 0x2088, 0xE28D,
    0x0054, 0xE58D, 0x0034, 0xE59D, 0x1050, 0xE28D, 0x0064, 0xE58D,
    0x0078, 0xE5DD, 0x0074, 0xE5CD, 0x0014, 0xE59D, 0x0058, 0xE58D,
    0x003C, 0xE59D, 0x0068, 0xE58D, 0x0079, 0xE5DD, 0x0075, 0xE5CD,
    0x001C, 0xE59D, 0x005C, 0xE58D, 0x0044, 0xE59D, 0x006C, 0xE58D,
    0x007A, 0xE5DD, 0x0076, 0xE5CD, 0x0024, 0xE59D, 0x0060, 0xE58D,
    0x004C, 0xE59D, 0x0070, 0xE58D, 0x007B, 0xE5DD, 0x0077, 0xE5CD,
    0x0098, 0xE59D, 0x091B, 0xEB00, 0xD0A4, 0xE28D, 0x0000, 0xE3A0,
    0x8FF0, 0xE8BD, 0xC158, 0x0014, 0x0204, 0x3C01,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

MEMCLR_THUMB_ADDR = 0x002C5F58
CALLEE_ARM_ADDRS = [
    0x0014D2E4,
    0x002B50C8,
    0x003797C0,
    0x00379B14,
    0x0037AD18,
    0x0037AD60,
    0x0037AEAC,
    0x0037B024,
    0x0037B070,
    0x0037B0C0,
    0x0037BF60,
    0x0037C034,
    0x003803EC,
    0x003E62F0,
    0x003E6C54,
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
    (
        has_a6,
        a6_0,
        a6_4,
        a1_4,
        a0_18,
        a4,
        a5,
        main_obj,
        ret_3e6c54,
        slot_mask,
        slot_objs,
        slot_rets,
        ret_37ad60,
    ) = case

    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00140000, 0x002B0000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    uc.mem_write(MEMCLR_THUMB_ADDR, struct.pack("<H", 0x4770))
    for addr in CALLEE_ARM_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    a0 = OBJ_BASE
    a1 = OBJ_BASE + 0x1000
    a2 = OBJ_BASE + 0x2000
    a3 = OBJ_BASE + 0x3000
    a6 = (OBJ_BASE + 0x4000) if has_a6 else 0

    uc.mem_write(a0 + 0x04, struct.pack("<I", 0x01910000))
    uc.mem_write(a0 + 0x18, struct.pack("<I", a0_18))
    uc.mem_write(a0 + 0x1C, struct.pack("<I", 0x778899AA))
    uc.mem_write(a0 + 0xA0, struct.pack("<I", 0x01911000))
    uc.mem_write(a0 + 0xBC, struct.pack("<I", 0x01912000))

    uc.mem_write(a1 + 0x04, struct.pack("<I", a1_4))
    uc.mem_write(a1 + 0x9C, struct.pack("<I", 0x01913000))

    uc.mem_write(a2 + 0x00, struct.pack("<I", 0x22))
    uc.mem_write(a2 + 0x10, struct.pack("<i", 64))
    uc.mem_write(a2 + 0x14, bytes([0x33, 0x44]))

    uc.mem_write(a3 + 0x00, struct.pack("<5I", 0x100, 10, 20, 30, 40))
    uc.mem_write(a3 + 0x14, struct.pack("<I", 0x5555))
    uc.mem_write(a3 + 0x18, bytes([0x12, 0xFE & 0xFF]))

    if a6:
        uc.mem_write(a6 + 0x00, struct.pack("<6I", a6_0, a6_4, 101, 102, 103, 104))

    sp = STACK_BASE + 0x80000
    uc.mem_write(sp, struct.pack("<3I", a4, a5, a6))

    ret_sentinel = 0x003EF000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)
    uc.reg_write(UC_ARM_REG_R0, a0)
    uc.reg_write(UC_ARM_REG_R1, a1)
    uc.reg_write(UC_ARM_REG_R2, a2)
    uc.reg_write(UC_ARM_REG_R3, a3)

    events = []
    slot_idx = [0]
    callee_set = set(CALLEE_ARM_ADDRS) | {MEMCLR_THUMB_ADDR}

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        r2 = u.reg_read(UC_ARM_REG_R2)
        r3 = u.reg_read(UC_ARM_REG_R3)
        s0 = u.reg_read(UC_ARM_REG_S0)
        if address == MEMCLR_THUMB_ADDR:
            for k in range(r3):
                u.mem_write(r0 + k * r2, struct.pack("<II", 0, 0))
            events.append(("2c5f58", r1, r2, r3))
        elif address == 0x003E62F0:
            if r1 == 0x22:
                u.reg_write(UC_ARM_REG_R0, main_obj)
            else:
                idx = (r1 - 10) // 10 if r1 in (10, 20, 30, 40) else 0
                u.reg_write(UC_ARM_REG_R0, slot_objs[idx % 4])
            events.append(("3e62f0", r0, r1))
        elif address == 0x0037BF60:
            u.mem_write(r0 + 4, struct.pack("<I", 0x01914000))
            events.append(("37bf60", r1))
        elif address == 0x003E6C54:
            events.append(("3e6c54", r1, struct.unpack("<I", u.mem_read(r2, 4))[0]))
            u.reg_write(UC_ARM_REG_R0, ret_3e6c54)
        elif address == 0x003803EC:
            events.append(("3803ec", r0, r1))
            u.reg_write(UC_ARM_REG_R0, r1 + 7)
        elif address == 0x0014D2E4:
            idx = slot_idx[0]
            slot_idx[0] += 1
            if slot_mask & (1 << idx):
                u.mem_write(r2, struct.pack("<I", (idx + 1) * 10))
                u.reg_write(UC_ARM_REG_R0, 1)
            else:
                u.reg_write(UC_ARM_REG_R0, 0)
            events.append(("14d2e4", r0, r1))
        elif address == 0x0037C034:
            idx = r1 - (u.reg_read(UC_ARM_REG_SP) + 0x78)
            cur_sp = u.reg_read(UC_ARM_REG_SP)
            s_arg = struct.unpack("<I", u.mem_read(cur_sp, 4))[0]
            u.mem_write(r1, bytes([0xA0 + (len(events) & 0xF)]))
            u.mem_write(r0, struct.pack("<II", 0x1000 + len(events), 0x2000 + len(events)))
            events.append(("37c034", r2, r3, s_arg))
            u.reg_write(UC_ARM_REG_R0, slot_rets[min(len(events) & 3, 3)])
        elif address == 0x0037B070:
            events.append(("37b070", r0, r1, r2, r3 - a0))
        elif address == 0x00379B14:
            events.append(("379b14", r0, s0))
        elif address in (0x003797C0, 0x002B50C8, 0x0037AD18, 0x0037AEAC):
            events.append((f"{address:08x}", r0, r1))
        elif address == 0x0037B024:
            events.append(("37b024", r0, r1, r2))
        elif address == 0x0037AD60:
            p0, p1 = struct.unpack("<II", u.mem_read(r1, 8))
            m0, m1, m2 = struct.unpack("<IBI", u.mem_read(r2, 9))
            events.append(("37ad60", r0, p0, p1, m0, m1, m2))
            u.reg_write(UC_ARM_REG_R0, ret_37ad60)
        elif address == 0x0037B0C0:
            vals = struct.unpack("<9I4B", u.mem_read(r1, 40))
            m0, m1, m2 = struct.unpack("<IBI", u.mem_read(r2, 9))
            events.append(("37b0c0", r0, vals, m0, m1, m2))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00140000, end=0x003F0000)
    uc.emu_start(entry_addr, ret_sentinel, count=100000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    return (ret, tuple(events))


def make_cases():
    return [
        # (has_a6, a6_0, a6_4, a1_4, a0_18, a4, a5, main_obj, ret_3e6c54, slot_mask, slot_objs, slot_rets, ret_37ad60)
        (0, 0, 0, 0, 0, 0, 99, 0, 1, 0, [1, 1, 1, 1], [0, 0, 0, 0], 1),
        (0, 0, 0, 1, 0, 0, 99, 0, 1, 0xF, [1, 2, 3, 4], [0, 0, 0, 0], 1),
        (1, 0x777, 1, 0, 1, 1, 88, 0x555, 0, 0, [1, 1, 1, 1], [0, 0, 0, 0], 1),
        (1, 0x777, 1, 0, 1, 2, 88, 0x555, 1, 0xF, [0x11, 0x22, 0x33, 0x44], [0, 1, 0, 1], 1),
        (1, 0, 0, 0, 0, 0, 77, 0x555, 1, 0xF, [0x11, 0x22, 0, 0x44], [0, 0, 0, 0], 1),
        (1, 0, 0, 1, 0, 0, 77, 0x555, 1, 0xF, [0x11, 0, 0x33, 0x44], [0, 0, 0, 0], 0),
        (1, 0, 0, 0, 0, 0, 77, 0x555, 1, 0xF, [0x11, 0x22, 0x33, 0x44], [-1, 0, 0, 0], 1),
        (1, 0, 0, 1, 0, 0, 77, 0x555, 1, 0xF, [0x11, 0x22, 0x33, 0x44], [2, 0, 0, 0], 1),
        (1, 0, 0, 0, 0, 0, 77, 0x555, 1, 0xF, [0x11, 0x22, 0x33, 0x44], [-2, 0, 0, 0], 1),
        (1, 0, 0, 0, 0, 0, 77, 0x555, 1, 0xF, [0x11, 0x22, 0x33, 0x44], [5, 0, 0, 0], 1),
    ]


class TestUiFunc003788a8(unittest.TestCase):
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
            ("wrong_null_main_ret", "return 5u;", "return 4u;"),
            ("wrong_slot_fail_ret", "return 6u;", "return 7u;"),
            ("wrong_float_scale", "const float s = static_cast<float>(static_cast<s32>(*reinterpret_cast<const u32*>(a2 + 0x10u))) * 0.0078740157f;", "const float s = static_cast<float>(static_cast<s32>(*reinterpret_cast<const u32*>(a2 + 0x10u))) * 0.01f;"),
            ("wrong_neg2_ret", "case -2:\n                return 0x12u;", "case -2:\n                return 0x13u;"),
            ("wrong_ad60_fail_ret", "return 9u;", "return 10u;"),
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
