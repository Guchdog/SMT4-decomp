#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_0039d2ec (0x0039d2ec)."""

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

FUNC_NAME = "ui_func_0039d2ec"
ORIG_ADDR = 0x0039D2EC
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0x5000, 0xE1A0, 0x0F59, 0xE280, 0x8B02, 0xED2D,
    0xD01C, 0xE24D, 0x1010, 0xE28D, 0x5290, 0xEBFA, 0x040C, 0xE59F,
    0x940C, 0xE59F, 0x7A12, 0xE285, 0x03E0, 0xE590, 0x0000, 0xE350,
    0x0030, 0x1A00, 0x1001, 0xE3A0, 0x0001, 0xE1A0, 0xA313, 0xEBFC,
    0x2000, 0xE1A0, 0x0000, 0xE599, 0x1003, 0xE3A0, 0x8727, 0xEBFC,
    0x0000, 0xE599, 0x1000, 0xE3A0, 0x927C, 0xEBFC, 0x01B4, 0xE597,
    0x63D0, 0xE59F, 0x4000, 0xE3A0, 0x0000, 0xE350, 0x001E, 0xDA00,
    0x0084, 0xE084, 0x0200, 0xE085, 0x0A06, 0xE280, 0x0F6D, 0xE280,
    0x1000, 0xE5D0, 0x0000, 0xE351, 0x1001, 0x15D0, 0x0000, 0x1351,
    0x0011, 0x0A00, 0x1A08, 0xEDD0, 0x0A07, 0xEDD0, 0x1010, 0xE28D,
    0x1AE1, 0xEEF8, 0x3AE0, 0xEEF8, 0x2A02, 0xECD1, 0x3006, 0xE1A0,
    0x0A0A, 0xED90, 0x1A09, 0xED90, 0x2003, 0xE1A0, 0x2A0B, 0xED90,
    0x1A41, 0xEEB8, 0x1002, 0xE1A0, 0x0A83, 0xEE71, 0x1A40, 0xEEF8,
    0x0AA2, 0xEE33, 0x0001, 0xE1A0, 0x8DD4, 0xEBFC, 0x01B4, 0xE597,
    0x4001, 0xE284, 0x0004, 0xE150, 0xFFE0, 0xCAFF, 0x0000, 0xE599,
    0x1003, 0xE3A0, 0x86E8, 0xEBFC, 0x1000, 0xE3A0, 0x0003, 0xE3A0,
    0xA2E2, 0xEBFC, 0x2000, 0xE1A0, 0x0000, 0xE599, 0x1003, 0xE3A0,
    0x86F6, 0xEBFC, 0x8A06, 0xE285, 0x6000, 0xE3A0, 0x01B0, 0xE598,
    0x0000, 0xE350, 0x0027, 0xDA00, 0x0086, 0xE086, 0x0206, 0xE080,
    0x0100, 0xE085, 0x4A05, 0xE280, 0x4EA9, 0xE284, 0x03B4, 0xE1D4,
    0x0000, 0xE350, 0x001B, 0x0A00, 0x0048, 0xE594, 0x8427, 0xEBFC,
    0x0048, 0xE594, 0x00FF, 0xE200, 0xA593, 0xEBFA, 0x0A0F, 0xED94,
    0x1A05, 0xED9D, 0x1040, 0xE594, 0x0AC0, 0xEEB8, 0x0A11, 0xEDD4,
    0x0086, 0xE1A0, 0x000B, 0xE280, 0x0A01, 0xEE30, 0x0AC0, 0xEEBD,
    0x0A00, 0xED8D, 0x1004, 0xE58D, 0x0A02, 0xEDCD, 0x000C, 0xE58D,
    0x0A0E, 0xED94, 0x0A04, 0xEDDD, 0x23B6, 0xE1D4, 0x0AC0, 0xEEB8,
    0x1000, 0xE594, 0x0009, 0xE3A0, 0x0A20, 0xEE30, 0x0AC0, 0xEEBD,
    0x3A10, 0xEE10, 0x4D18, 0xEBFC, 0x01B0, 0xE598, 0x6001, 0xE286,
    0x0006, 0xE150, 0xFFD7, 0xCAFF, 0x0000, 0xE599, 0x1003, 0xE3A0,
    0x86B1, 0xEBFC, 0x0254, 0xE59F, 0x03E4, 0xE5D0, 0x0000, 0xE350,
    0x0057, 0x0A00, 0x1000, 0xE3A0, 0x0001, 0xE3A0, 0xA2A7, 0xEBFC,
    0x2000, 0xE1A0, 0x0000, 0xE599, 0x1003, 0xE3A0, 0x86BB, 0xEBFC,
    0x0000, 0xE599, 0x1000, 0xE3A0, 0x9210, 0xEBFC, 0x01B4, 0xE597,
    0x4000, 0xE3A0, 0x0000, 0xE350, 0x0046, 0xDA00, 0xA218, 0xE59F,
    0x8A86, 0xED9F, 0x6040, 0xE24A, 0xB86A, 0xE1A0, 0x88C6, 0xE08B,
    0x0084, 0xE084, 0x1200, 0xE085, 0x1A06, 0xE281, 0x1F6D, 0xE281,
    0x0000, 0xE5D1, 0x0000, 0xE350, 0x0001, 0x15D1, 0x0000, 0x1350,
    0x0019, 0x0A00, 0x0A08, 0xED91, 0x0A07, 0xEDD1, 0x1A0A, 0xED91,
    0x2A09, 0xEDD1, 0x3AC0, 0xEEF8, 0x0AE0, 0xEEB8, 0x1A41, 0xEEB8,
    0x2A62, 0xEEF8, 0x1A04, 0xEDDD, 0x3A05, 0xED9D, 0x0008, 0xE591,
    0x2A0B, 0xED91, 0x0001, 0xE370, 0x0A83, 0xEE73, 0x0A21, 0xEE30,
    0x1A48, 0xEE71, 0x1AC8, 0xEE32, 0x000A, 0x11A0, 0x000B, 0x01A0,
    0x3000, 0xE1A0, 0x2003, 0xE1A0, 0x1002, 0xE1A0, 0x8D5F, 0xEBFC,
    0xF000, 0xE320, 0xF000, 0xE320, 0x001A, 0xEA00, 0x00F6, 0xE1D1,
    0x26D0, 0xE1D5, 0x0002, 0xE150, 0x0016, 0x1A00, 0x2020, 0xE281,
    0x0A0A, 0xEDD1, 0x0A07, 0xED91, 0x0008, 0xE591, 0x2A0B, 0xED91,
    0x0AC0, 0xEEB8, 0x1A02, 0xEC92, 0x2010, 0xE28D, 0x0001, 0xE370,
    0x2A02, 0xECD2, 0x3AC1, 0xEEF8, 0x1A60, 0xEEB8, 0x0006, 0x11A0,
    0x0008, 0x01A0, 0x3000, 0xE1A0, 0x0A22, 0xEE30, 0x2003, 0xE1A0,
    0x1002, 0xE1A0, 0x0A83, 0xEE73, 0x3A61, 0xEEB8, 0x1A48, 0xEE71,
    0x1A48, 0xEE33, 0x8D41, 0xEBFC, 0x01B4, 0xE597, 0x4001, 0xE284,
    0x0004, 0xE150, 0xFFBD, 0xCAFF, 0x0000, 0xE599, 0x1003, 0xE3A0,
    0x8655, 0xEBFC, 0x1000, 0xE3A0, 0x0001, 0xE3A0, 0xA24F, 0xEBFC,
    0x2000, 0xE1A0, 0x0000, 0xE599, 0x1003, 0xE3A0, 0x8663, 0xEBFC,
    0x7B16, 0xE285, 0x7FA2, 0xE287, 0x6000, 0xE3A0, 0x0000, 0xE597,
    0x0000, 0xE350, 0x800B, 0xC3A0, 0x0024, 0xDA00, 0x0086, 0xE086,
    0x0206, 0xE080, 0x0100, 0xE085, 0x4B03, 0xE280, 0x4FA2, 0xE284,
    0x03B4, 0xE1D4, 0x0000, 0xE350, 0x0018, 0x0A00, 0x0048, 0xE594,
    0x8392, 0xEBFC, 0x0048, 0xE594, 0x00FF, 0xE200, 0xA4FE, 0xEBFA,
    0x0A0F, 0xED94, 0x0A05, 0xEDDD, 0x0044, 0xE594, 0x0AC0, 0xEEB8,
    0x1008, 0xE28D, 0x0A20, 0xEE30, 0x0A10, 0xEDD4, 0x0AC0, 0xEEBD,
    0x0A02, 0xEC8D, 0x0101, 0xE881, 0x0009, 0xE3A0, 0x0A0E, 0xED94,
    0x0A04, 0xEDDD, 0x23B6, 0xE1D4, 0x0AC0, 0xEEB8, 0x1000, 0xE594,
    0x0A20, 0xEE30, 0x0AC0, 0xEEBD, 0x3A10, 0xEE10, 0x4C86, 0xEBFC,
    0x0000, 0xE597, 0x6001, 0xE286, 0x0006, 0xE150, 0xFFDA, 0xCAFF,
    0xF000, 0xE320, 0x8603, 0xEBFC, 0x0000, 0xE599, 0x1003, 0xE3A0,
    0x861D, 0xEBFC, 0xD01C, 0xE28D, 0x8B02, 0xECBD, 0x8FF0, 0xE8BD,
    0xF91C, 0x0049, 0xEA00, 0x0044, 0x8000, 0xF080, 0x8080, 0xFF80,
    0x0000, 0x4000,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

STUB_ADDRS = {
    0x00231D4C: "fn_00231d4c",
    0x00246A98: "fn_00246a98",
    0x002B0908: "fn_002b0908",
    0x002BE4DC: "fn_002be4dc",
    0x002BEF14: "fn_002bef14",
    0x002BEF88: "fn_002bef88",
    0x002BEFDC: "fn_002befdc",
    0x002C0B1C: "fn_002c0b1c",
    0x002C1D3C: "fn_002c1d3c",
    0x002C5F7C: "fn_002c5f7c",
}

G_49F91C = 0x0049F91C
G_44EA00 = 0x0044EA00
SELF_ADDR = 0x00710000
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
    boxes = [
        (1, 1, 2, -1, 10, 20, 32, 16, 0.5),
        (1, 0, 2, 0, -5, 12, 24, 18, 0.75),
        (0, 1, 3, -1, 0, 0, 12, 12, 1.0),
    ]
    sprites = [
        (19, 1, 0x101, 20, 30, 48, 24, 0x200105),
        (19, 0, 0x102, 0, 0, 16, 16, 0),
    ]
    return [
        {"cfg_3e0": 0, "cfg_3e4": 1, "self_60": 2, "boxes": boxes, "sp2": sprites, "sp4": sprites},
        {"cfg_3e0": 1, "cfg_3e4": 0, "self_60": 2, "boxes": boxes, "sp2": [], "sp4": []},
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> list:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00230000, 0x00180000, UC_PROT_ALL)
    uc.mem_map(0x00440000, 0x00070000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(SELF_ADDR, 0x00020000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(G_44EA00, struct.pack("<I", 0x99990001))
    uc.mem_write(G_49F91C + 0x3E0, struct.pack("<IB", case["cfg_3e0"], case["cfg_3e4"]))
    uc.mem_write(SELF_ADDR + 0x60, struct.pack("<b", case["self_60"]))

    uc.mem_write(SELF_ADDR + 0x121B4, struct.pack("<i", len(case["boxes"])))
    for i, (b0, b1, s6, i8, ix, iy, uw, uh, fz) in enumerate(case["boxes"]):
        ent = SELF_ADDR + 0x61B4 + i * 48
        uc.mem_write(ent, struct.pack("<BB4xhiiiiiiiIIf", b0, b1, s6, i8, 0, 0, 0, 0, ix, iy, uw, uh, fz))

    uc.mem_write(SELF_ADDR + 0x61B0, struct.pack("<i", len(case["sp2"])))
    for i, (w0, h34, h36, ix, iy, w40, w44, w48) in enumerate(case["sp2"]):
        ent = SELF_ADDR + 0x5A90 + i * 76
        uc.mem_write(ent, struct.pack("<I", w0))
        uc.mem_write(ent + 0x34, struct.pack("<HHiiIII", h34, h36, ix, iy, w40, w44, w48))

    uc.mem_write(SELF_ADDR + 0x5A88, struct.pack("<i", len(case["sp4"])))
    for i, (w0, h34, h36, ix, iy, w40, w44, w48) in enumerate(case["sp4"]):
        ent = SELF_ADDR + 0xE88 + i * 76
        uc.mem_write(ent, struct.pack("<I", w0))
        uc.mem_write(ent + 0x34, struct.pack("<HHiiIII", h34, h36, ix, iy, w40, w44, w48))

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
        if name == "fn_00231d4c":
            uc_inst.mem_write(r1, struct.pack("<2f", 4.5, -2.5))
        elif name == "fn_002c5f7c":
            log.append((name, r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x300 + r0)
        elif name == "fn_002c0b1c":
            svals = tuple(uc_inst.reg_read(reg) for reg in (UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2, UC_ARM_REG_S3, UC_ARM_REG_S4))
            log.append((name, r0, r1, r2, r3, svals))
        elif name == "fn_002b0908":
            sargs = struct.unpack("<4I", uc_inst.mem_read(sp, 16))
            log.append((name, r0, r1, r2, r3, sargs))
        elif name in ("fn_002befdc",):
            log.append((name, r0, r1, r2))
        elif name in ("fn_002c1d3c", "fn_002bef88"):
            log.append((name, r0, r1))
        elif name == "fn_002bef14":
            log.append((name,))
        else:
            log.append((name, r0))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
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


class TestUiFunc0039d2ec(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_pass1_col", "0xf0808000u", "0xf0808001u"),
            ("wrong_pass2_layer", "i * 2 + 11", "i * 2 + 12"),
            ("wrong_pass3_col", "0x8080ff80u", "0x8080ff81u"),
            ("wrong_pass3_shrink", "draw_box(ent, neg ? 0x8080ff80u : 0xff808080u, 2.0f);", "draw_box(ent, neg ? 0x8080ff80u : 0xff808080u, 4.0f);"),
            ("wrong_pass4_layer", "per_idx_layer ? (i * 2 + 11) : 11", "per_idx_layer ? (i * 2 + 11) : 12"),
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
