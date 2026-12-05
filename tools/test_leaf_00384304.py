#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_00384304 (0x00384304)."""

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

FUNC_NAME = "engine_func_00384304"
ORIG_ADDR = 0x00384304
ORIG_HALFWORDS = [
    0x4BF0, 0xE92D, 0x5000, 0xE1A0, 0x8B02, 0xED2D, 0x0071, 0xE6AF,
    0xDF46, 0xE24D, 0x0010, 0xE5C5, 0x2011, 0xE5C5, 0x000B, 0xE350,
    0xB000, 0xE3A0, 0x3021, 0xE5C5, 0x0058, 0x0A00, 0x0054, 0xCA00,
    0x0001, 0xE350, 0xB018, 0x05C5, 0x0006, 0x0A00, 0x0009, 0xE350,
    0x0002, 0x03A0, 0x0052, 0x0A00, 0x000A, 0xE350, 0x004F, 0x0A00,
    0x0001, 0xE3A0, 0x0018, 0xE5C5, 0x12B8, 0xE59F, 0x8AAE, 0xED9F,
    0x8AAE, 0xEDDF, 0x0E15, 0xE281, 0x115C, 0xE591, 0x000D, 0xE890,
    0x4000, 0xE3A0, 0x100C, 0xE58D, 0x900D, 0xE1A0, 0x000D, 0xE88D,
    0x3001, 0xE284, 0x0018, 0xE5D5, 0x1FA5, 0xE28F, 0x2100, 0xE799,
    0x0090, 0xE28D, 0xE917, 0xFAFC, 0x1007, 0xE3A0, 0x0090, 0xE28D,
    0x5E8C, 0xEBFC, 0x8104, 0xE085, 0x6ED1, 0xE288, 0x1001, 0xE3A0,
    0x0D10, 0xE588, 0x70C2, 0xEBFC, 0x0A48, 0xEEB0, 0x0000, 0xE596,
    0x1000, 0xE3A0, 0xE9EB, 0xEBFA, 0x0A48, 0xEEB0, 0x0000, 0xE596,
    0x44E9, 0xEBFD, 0x0000, 0xE596, 0x1000, 0xE3A0, 0x7375, 0xEBFD,
    0x0018, 0xE5D5, 0x3001, 0xE284, 0x1F91, 0xE28F, 0x2100, 0xE799,
    0x0090, 0xE28D, 0xE8FF, 0xFAFC, 0x1007, 0xE3A0, 0x0090, 0xE28D,
    0x5E74, 0xEBFC, 0x7B03, 0xE288, 0x7F4A, 0xE287, 0x1001, 0xE3A0,
    0x0D28, 0xE588, 0x70AA, 0xEBFC, 0x0A48, 0xEEB0, 0x0000, 0xE597,
    0x1000, 0xE3A0, 0xE9D3, 0xEBFA, 0x0A68, 0xEEB0, 0x0000, 0xE597,
    0x44D1, 0xEBFD, 0x0000, 0xE596, 0x1001, 0xE3A0, 0x735D, 0xEBFD,
    0x0000, 0xE597, 0x4001, 0xE284, 0x0006, 0xE354, 0x1000, 0xE590,
    0x1002, 0xE381, 0x1000, 0xE580, 0x0008, 0xE590, 0x002C, 0xE590,
    0xB1F6, 0xE5C0, 0xFFC5, 0x3AFF, 0x0B03, 0xE285, 0x0A75, 0xED9F,
    0x0A51, 0xED80, 0x0021, 0xE5D5, 0x0002, 0xE350, 0x0019, 0x1A00,
    0x0005, 0xEA00, 0x000C, 0xE350, 0x000D, 0x1350, 0xFFAF, 0x1AFF,
    0x0003, 0xE3A0, 0x0018, 0xE5C5, 0xFFAE, 0xEAFF, 0x0018, 0xE5D5,
    0x1F69, 0xE28F, 0x2100, 0xE799, 0x0090, 0xE28D, 0xE8D1, 0xFAFC,
    0x1007, 0xE3A0, 0x0090, 0xE28D, 0x5E46, 0xEBFC, 0x1001, 0xE3A0,
    0x0FB8, 0xE585, 0x707E, 0xEBFC, 0x0018, 0xE5D5, 0x1D06, 0xE28F,
    0x2100, 0xE799, 0x0090, 0xE28D, 0xE8C6, 0xFAFC, 0x1000, 0xE3A0,
    0x0090, 0xE28D, 0x71D9, 0xEBFC, 0x6170, 0xE59F, 0x100A, 0xE1A0,
    0x0006, 0xE1A0, 0xF7BE, 0xEBFC, 0x4000, 0xE1B0, 0xF000, 0xE320,
    0x0006, 0x0A00, 0x1006, 0xE1A0, 0x0187, 0xEBFD, 0x0B01, 0xE284,
    0x00CC, 0xE280, 0xF7B1, 0xEBFC, 0x0B01, 0xE240, 0x00CC, 0xE240,
    0x4B03, 0xE285, 0x4FEB, 0xE284, 0x0FAC, 0xE585, 0xC3AC, 0xEBFA,
    0x0018, 0xE5D5, 0x2000, 0xE3A0, 0x1100, 0xE799, 0x0000, 0xE594,
    0xC2EA, 0xEBFA, 0x0000, 0xE594, 0x1000, 0xE3A0, 0xC2D1, 0xEBFA,
    0x21D0, 0xE1D5, 0x1F42, 0xE28F, 0x0010, 0xE28D, 0xE8A5, 0xFAFC,
    0x21D0, 0xE1D5, 0x1F47, 0xE28F, 0x0050, 0xE28D, 0xE8A1, 0xFAFC,
    0x1B01, 0xE285, 0x2000, 0xE3A0, 0x1F6B, 0xE281, 0x0010, 0xE28D,
    0x4C5E, 0xEBFC, 0x2000, 0xE3A0, 0x1E5B, 0xE285, 0x0050, 0xE28D,
    0x4C5A, 0xEBFC, 0x0018, 0xE5D5, 0x0002, 0xE350, 0x0003, 0x1350,
    0x000B, 0x0A00, 0x0CEF, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320,
    0xF55A, 0xEBFF, 0x0000, 0xE350, 0xF000, 0xE320, 0x0004, 0x0A00,
    0x0018, 0xE5D5, 0x0CE7, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320,
    0xF5BD, 0xEBFF, 0x0018, 0xE5D5, 0xC3F2, 0xEBFA, 0x0000, 0xE350,
    0x0000, 0x13A0, 0x0C68, 0x1BFC, 0x10FF, 0xE3A0, 0x0000, 0xE3A0,
    0xFA1C, 0xEBFB, 0x10FF, 0xE3A0, 0x0001, 0xE3A0, 0xFA19, 0xEBFB,
    0x1001, 0xE3A0, 0x001C, 0xE3A0, 0x5EBA, 0xEBFC, 0xDF46, 0xE28D,
    0x8B02, 0xECBD, 0x8BF0, 0xE8BD, 0x5808, 0x0040, 0x0000, 0x0000,
    0x0000, 0x3F80, 0x7325, 0x6E5F, 0x6370, 0x6425, 0x622E, 0x6D61,
    0x0000, 0x0000, 0x7325, 0x6E5F, 0x6370, 0x6425, 0x615F, 0x6464,
    0x2E31, 0x6162, 0x006D, 0x0000, 0x0000, 0x41F0, 0x7325, 0x622E,
    0x6D61, 0x0000, 0x7325, 0x622E, 0x6563, 0x766E, 0x0000, 0x0000,
    0x17F0, 0x0000, 0x7571, 0x7365, 0x5F74, 0x6563, 0x746E, 0x7265,
    0x632F, 0x6E65, 0x6574, 0x2F72, 0x6563, 0x746E, 0x7265, 0x3025,
    0x6432, 0x622E, 0x0066, 0x0000, 0x7571, 0x7365, 0x5F74, 0x6563,
    0x746E, 0x7265, 0x632F, 0x6E65, 0x6574, 0x2F72, 0x6563, 0x746E,
    0x7265, 0x3025, 0x6432, 0x6D2E, 0x6D62, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

SPRINTF_THUMB_ADDR = 0x002BE7FC
CALLEE_ARM_ADDRS = [
    0x0023509C,
    0x002350F4,
    0x002353E8,
    0x002355AC,
    0x0023EB7C,
    0x00282E6C,
    0x00287790,
    0x0028796C,
    0x00297704,
    0x0029BDDC,
    0x0029C0FC,
    0x002A06C8,
    0x002A0C54,
    0x002C23E4,
    0x002C23F8,
    0x002C4B30,
    0x002D5780,
    0x002E11BC,
    0x00381B24,
    0x00381CD0,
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


def read_cstr(uc: Uc, addr: int, max_len: int = 128) -> str:
    raw = uc.mem_read(addr, max_len)
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.decode("latin1")


def format_sprintf(uc: Uc, fmt: str, regs: list[int]) -> str:
    out = []
    i = 0
    ri = 0
    while i < len(fmt):
        if fmt[i] == "%":
            j = i + 1
            pad_zero = False
            width = 0
            if j < len(fmt) and fmt[j] == "0":
                pad_zero = True
                j += 1
            while j < len(fmt) and fmt[j].isdigit():
                width = width * 10 + int(fmt[j])
                j += 1
            if j < len(fmt):
                spec = fmt[j]
                val = regs[ri]
                ri += 1
                if spec == "s":
                    out.append(read_cstr(uc, val))
                elif spec == "d":
                    sval = struct.unpack("<i", struct.pack("<I", val))[0]
                    s = str(sval)
                    if pad_zero and len(s) < width:
                        s = ("0" * (width - len(s))) + s
                    out.append(s)
                i = j + 1
                continue
        out.append(fmt[i])
        i += 1
    return "".join(out)


def run_func(code_bytes, extra_sections, entry_addr, base_addr, case):
    arg1, arg2, arg3, alloc_nonnull, ret_381b24, ret_2355ac = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00200000, 0x00210000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    uc.mem_write(SPRINTF_THUMB_ADDR, struct.pack("<H", 0x4770))
    for addr in CALLEE_ARM_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    str_base = 0x00406000
    names = [b"area0\x00", b"area1\x00", b"area2\x00", b"area3\x00"]
    off = 0
    for idx, nm in enumerate(names):
        uc.mem_write(str_base + off, nm)
        uc.mem_write(0x00405958 + idx * 4, struct.pack("<I", str_base + off))
        off += 16

    self_ptr = OBJ_BASE
    uc.mem_write(self_ptr, b"\x00" * 0x1000)
    uc.mem_write(self_ptr + 0xFAC + 0x4C, struct.pack("<I", 0x01905000))
    res_pool = OBJ_BASE + 0x10000
    next_res = [res_pool]

    sp = STACK_BASE + 0x80000
    ret_sentinel = 0x0040F000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)
    uc.reg_write(UC_ARM_REG_R0, self_ptr)
    uc.reg_write(UC_ARM_REG_R1, arg1 & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R2, arg2 & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R3, arg3 & 0xFFFFFFFF)

    events = []
    callee_set = set(CALLEE_ARM_ADDRS) | {SPRINTF_THUMB_ADDR}

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        r2 = u.reg_read(UC_ARM_REG_R2)
        r3 = u.reg_read(UC_ARM_REG_R3)
        s0 = u.reg_read(UC_ARM_REG_S0)
        if address == SPRINTF_THUMB_ADDR:
            s = format_sprintf(u, read_cstr(u, r1), [r2, r3])
            u.mem_write(r0, s.encode("latin1") + b"\x00")
            u.reg_write(UC_ARM_REG_R0, len(s))
        elif address == 0x0029BDDC:
            nm = read_cstr(u, r0)
            handle = next_res[0]
            next_res[0] += 0x100
            sub8 = handle + 0x40
            sub2c = handle + 0x80
            u.mem_write(handle, struct.pack("<I", 0x10))
            u.mem_write(handle + 8, struct.pack("<I", sub8))
            u.mem_write(sub8 + 0x2C, struct.pack("<I", sub2c))
            u.mem_write(sub2c + 0x1F6, b"\x99")
            events.append(("29bddc", nm, r1))
            u.reg_write(UC_ARM_REG_R0, handle)
        elif address in (0x002A06C8, 0x0023EB7C, 0x002E11BC, 0x0023509C):
            if address == 0x0023EB7C:
                events.append((f"{address:08x}", r0, r1, s0))
            else:
                events.append((f"{address:08x}", r0, r1))
        elif address == 0x002D5780:
            events.append(("2d5780", r0, s0))
        elif address == 0x002A0C54:
            events.append(("2a0c54", read_cstr(u, r0), r1))
        elif address == 0x002C23F8:
            events.append(("2c23f8", r0))
            u.reg_write(UC_ARM_REG_R0, 0x01920000 if alloc_nonnull else 0)
        elif address == 0x002C4B30:
            events.append(("2c4b30", r0, r1))
        elif address == 0x002C23E4:
            events.append(("2c23e4", r0))
            u.reg_write(UC_ARM_REG_R0, r0)
        elif address == 0x002353E8:
            events.append(("2353e8",))
        elif address == 0x002350F4:
            events.append(("2350f4", r0, read_cstr(u, r1), r2))
        elif address == 0x00297704:
            events.append(("297704", read_cstr(u, r0), r1 - self_ptr, r2))
        elif address == 0x0028796C:
            events.append(("28796c", r0))
        elif address == 0x00381B24:
            events.append(("381b24",))
            u.reg_write(UC_ARM_REG_R0, ret_381b24)
        elif address == 0x00381CD0:
            events.append(("381cd0",))
        elif address == 0x002355AC:
            events.append(("2355ac", r0))
            u.reg_write(UC_ARM_REG_R0, ret_2355ac)
        elif address == 0x00287790:
            events.append(("287790", r0))
        elif address in (0x00282E6C, 0x0029C0FC):
            events.append((f"{address:08x}", r0, r1))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00230000, end=0x00390000)
    uc.emu_start(entry_addr, ret_sentinel, count=100000)

    out_10 = self_ptr_b(uc, self_ptr, 0x10)
    out_11 = self_ptr_b(uc, self_ptr, 0x11)
    out_18 = self_ptr_b(uc, self_ptr, 0x18)
    out_21 = self_ptr_b(uc, self_ptr, 0x21)
    out_d44 = struct.unpack("<I", uc.mem_read(self_ptr + 0xD44, 4))[0]
    out_fac = struct.unpack("<I", uc.mem_read(self_ptr + 0xFAC, 4))[0]
    out_fb8 = struct.unpack("<I", uc.mem_read(self_ptr + 0xFB8, 4))[0]
    slots_d10 = tuple(struct.unpack("<6I", uc.mem_read(self_ptr + 0xD10, 24)))
    slots_d28 = tuple(struct.unpack("<6I", uc.mem_read(self_ptr + 0xD28, 24)))
    sub_flags = tuple(
        (
            struct.unpack("<I", uc.mem_read(h, 4))[0],
            uc.mem_read(h + 0x80 + 0x1F6, 1)[0],
        )
        if h != 0
        else (0, 0)
        for h in slots_d28
    )
    return (
        tuple(events),
        out_10,
        out_11,
        out_18,
        out_21,
        out_d44,
        out_fac,
        out_fb8,
        slots_d10,
        slots_d28,
        sub_flags,
    )


def self_ptr_b(uc: Uc, base: int, off: int) -> int:
    return uc.mem_read(base + off, 1)[0]


def make_cases():
    return [
        # (arg1, arg2, arg3, alloc_nonnull, ret_381b24, ret_2355ac)
        (1, 5, 2, 1, 1, 1),
        (1, 5, 0, 0, 0, 0),
        (9, 2, 2, 1, 0, 1),
        (10, 3, 1, 1, 1, 0),
        (11, 4, 2, 0, 1, 1),
        (12, 7, 1, 1, 0, 0),
        (13, 8, 2, 1, 1, 1),
        (4, 9, 2, 1, 1, 1),
        (0xFF, 1, 0, 1, 1, 0),
    ]


class TestEngineFunc00384304(unittest.TestCase):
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
            ("wrong_area_9", "else if (area == 9) {\n        mode = 2;\n    }", "else if (area == 9) {\n        mode = 3;\n    }"),
            ("wrong_d44_float", "*reinterpret_cast<float*>(self + 0xd44u) = 30.0f;", "*reinterpret_cast<float*>(self + 0xd44u) = 31.0f;"),
            ("wrong_alloc_size", "u8* obj = fn_2c23f8(0x17f0u);", "u8* obj = fn_2c23f8(0x17f4u);"),
            ("wrong_npc_loop", "for (s32 i = 0; i < 6; ++i)", "for (s32 i = 0; i < 5; ++i)"),
            ("wrong_mode23_skip", "if (self[0x18] != 2u && self[0x18] != 3u)", "if (self[0x18] != 2u)"),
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
