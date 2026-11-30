#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_0029feac (0x0029feac)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "camp_func_0029feac"
ORIG_ADDR = 0x0029FEAC
ORIG_HALFWORDS = [
    0x5FF0, 0xE92D, 0xDE61, 0xE24D, 0x8000, 0xE1A0, 0x0024, 0xE358,
    0xA001, 0xE1A0, 0x03F0, 0xE59F, 0x9000, 0xE3A0, 0x4000, 0xE590,
    0xF108, 0x379F, 0x00F1, 0xEA00, 0x029C, 0x002A, 0x029C, 0x002A,
    0x029C, 0x002A, 0xFF98, 0x0029, 0x029C, 0x002A, 0x029C, 0x002A,
    0x029C, 0x002A, 0x029C, 0x002A, 0x029C, 0x002A, 0x029C, 0x002A,
    0x029C, 0x002A, 0xFFA4, 0x0029, 0x029C, 0x002A, 0xFFF4, 0x0029,
    0x029C, 0x002A, 0x015C, 0x002A, 0x029C, 0x002A, 0x029C, 0x002A,
    0x029C, 0x002A, 0x01C0, 0x002A, 0x029C, 0x002A, 0xFF6C, 0x0029,
    0x029C, 0x002A, 0x029C, 0x002A, 0x029C, 0x002A, 0x029C, 0x002A,
    0x020C, 0x002A, 0x0254, 0x002A, 0xFF6C, 0x0029, 0x029C, 0x002A,
    0x029C, 0x002A, 0x029C, 0x002A, 0x029C, 0x002A, 0x0278, 0x002A,
    0xFF64, 0x0029, 0xFF64, 0x0029, 0x0058, 0xE3A0, 0x000B, 0xEA00,
    0x009E, 0xE3A0, 0x6300, 0xEB00, 0x0001, 0xE3A0, 0xF000, 0xE320,
    0x03F9, 0xEB00, 0x0001, 0xE3A0, 0xF000, 0xE320, 0xF1CD, 0xEBFF,
    0xF000, 0xE320, 0xF000, 0xE320, 0x00C0, 0xEA00, 0x005C, 0xE3A0,
    0x62F5, 0xEB00, 0x00BD, 0xEA00, 0x0053, 0xE3A0, 0x62F2, 0xEB00,
    0x1002, 0xE3A0, 0x0024, 0xE3A0, 0x83C2, 0xEB00, 0x6000, 0xE1A0,
    0xF000, 0xE320, 0x83B5, 0xEB00, 0x5000, 0xE1A0, 0x0006, 0xE1A0,
    0x839E, 0xEB00, 0x0001, 0xE350, 0xF000, 0xE320, 0x0099, 0x8A00,
    0x009A, 0xEA00, 0x12D4, 0xE59F, 0xFC48, 0xEBFF, 0xF000, 0xE320,
    0xF000, 0xE320, 0x00A9, 0xEA00, 0x0054, 0xE3A0, 0x62DE, 0xEB00,
    0x0B1B, 0xE284, 0x007C, 0xE280, 0x5000, 0xE1A0, 0xFC94, 0xEBFF,
    0x6000, 0xE1A0, 0x0005, 0xE1A0, 0xFC8B, 0xEBFF, 0x0006, 0xE080,
    0x7B1B, 0xE284, 0x0080, 0xE084, 0x0B1B, 0xE280, 0x10E0, 0xE5D7,
    0x5EB2, 0xE1D0, 0x0000, 0xE351, 0x0013, 0x1A00, 0x0185, 0xE084,
    0x6A01, 0xE280, 0x0A01, 0xE280, 0x0E39, 0xE280, 0xB00D, 0xE1A0,
    0x0003, 0xE890, 0x1781, 0xE1A0, 0x08A0, 0xE181, 0x100B, 0xE1A0,
    0x08A0, 0xE1A0, 0xF7AB, 0xEBFF, 0x6E39, 0xE286, 0x300B, 0xE1A0,
    0x0003, 0xE896, 0x1781, 0xE1A0, 0x08A0, 0xE181, 0x1001, 0xE3A0,
    0x28A0, 0xE1A0, 0x0000, 0xE3A0, 0xF712, 0xEBFF, 0x00E0, 0xE5D7,
    0x0001, 0xE350, 0x0015, 0x1A00, 0x0185, 0xE084, 0x6A01, 0xE280,
    0x0390, 0xE596, 0x0880, 0xE1A0, 0x08A0, 0xE1A0, 0x41DD, 0xEB00,
    0x3000, 0xE1B0, 0xF000, 0xE320, 0x0006, 0x1A00, 0x0390, 0xE596,
    0xB00D, 0xE1A0, 0x100B, 0xE1A0, 0x0880, 0xE1A0, 0x08A0, 0xE1A0,
    0xF64F, 0xEBFF, 0x300B, 0xE1A0, 0x0390, 0xE596, 0x1001, 0xE3A0,
    0x2880, 0xE1A0, 0x0000, 0xE3A0, 0x28A2, 0xE1A0, 0xF6F9, 0xEBFF,
    0x00E0, 0xE5D7, 0x0002, 0xE350, 0x0068, 0x1A00, 0x0185, 0xE084,
    0x5A01, 0xE280, 0x0390, 0xE595, 0x0100, 0xE1A0, 0x08A0, 0xE1A0,
    0x41C4, 0xEB00, 0x3000, 0xE1B0, 0xF000, 0xE320, 0x0006, 0x1A00,
    0x0390, 0xE595, 0x600D, 0xE1A0, 0x1006, 0xE1A0, 0x0100, 0xE1A0,
    0x08A0, 0xE1A0, 0xF636, 0xEBFF, 0x3006, 0xE1A0, 0x0390, 0xE595,
    0x1001, 0xE3A0, 0x0100, 0xE1A0, 0x28A0, 0xE1A0, 0x0000, 0xE3A0,
    0xF6E0, 0xEBFF, 0xF000, 0xE320, 0xF000, 0xE320, 0x004F, 0xEA00,
    0x0400, 0xE594, 0x0010, 0xE350, 0x0011, 0x1350, 0x0012, 0x1350,
    0x004A, 0x0A00, 0x0055, 0xE3A0, 0x627F, 0xEB00, 0x0A09, 0xE284,
    0x0F81, 0xE280, 0x5000, 0xE1A0, 0xFC35, 0xEBFF, 0x6000, 0xE1A0,
    0x0005, 0xE1A0, 0xFC2C, 0xEBFF, 0x0006, 0xE080, 0x0080, 0xE084,
    0x0A09, 0xE280, 0x02B0, 0xE1D0, 0xF290, 0xEBFF, 0x000E, 0xE3A0,
    0xF000, 0xE320, 0xF799, 0xEBFF, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0036, 0xEA00, 0x005D, 0xE3A0, 0x626B, 0xEB00, 0x00F0, 0xE59F,
    0x0004, 0xE7D0, 0x0000, 0xE350, 0x0030, 0x0A00, 0x3001, 0xE3A0,
    0x2044, 0xE3A0, 0x1009, 0xE3A0, 0x0002, 0xE3A0, 0x6169, 0xEB00,
    0x2000, 0xE3A0, 0x3001, 0xE3A0, 0x1002, 0xE1A0, 0x0003, 0xE3A0,
    0x6164, 0xEB00, 0xF000, 0xE320, 0xF000, 0xE320, 0x0023, 0xEA00,
    0x0059, 0xE3A0, 0x6258, 0xEB00, 0x1002, 0xE3A0, 0x0024, 0xE3A0,
    0x8328, 0xEB00, 0x6000, 0xE1A0, 0xF000, 0xE320, 0x831B, 0xEB00,
    0x5000, 0xE1A0, 0x0006, 0xE1A0, 0x8304, 0xEB00, 0x0001, 0xE350,
    0xF000, 0xE320, 0x0001, 0x9A00, 0x0055, 0xE285, 0xFF64, 0xEAFF,
    0x0009, 0xE1A0, 0xFF62, 0xEAFF, 0x005A, 0xE3A0, 0x6246, 0xEB00,
    0x1058, 0xE59F, 0x0000, 0xE3A0, 0xFBA8, 0xEBFF, 0x0054, 0xE59F,
    0x1001, 0xE3A0, 0x1004, 0xE7C0, 0x0008, 0xEA00, 0x0400, 0xE594,
    0x2000, 0xE3A0, 0x1003, 0xE3A0, 0x0408, 0xE584, 0x0F72, 0xE284,
    0x760B, 0xEB00, 0x0001, 0xE3A0, 0xF000, 0xE320, 0x0332, 0xEB00,
    0x0000, 0xE35A, 0x0400, 0x1594, 0x0404, 0x1584, 0x93FC, 0xE5A4,
    0x8004, 0xE584, 0xDE61, 0xE28D, 0x9FF0, 0xE8BD, 0xDD68, 0x0043,
    0x32FF, 0x3232, 0x9431, 0x0000, 0x9430, 0x0000,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

STUB_ADDRS = {
    0x0029C6C4: "fn_0029c6c4",
    0x0029CBEC: "fn_0029cbec",
    0x0029DA10: "fn_0029da10",
    0x0029DCD4: "fn_0029dcd4",
    0x0029DF14: "fn_0029df14",
    0x0029E01C: "fn_0029e01c",
    0x0029F10C: "fn_0029f10c",
    0x0029F248: "fn_0029f248",
    0x0029F260: "fn_0029f260",
    0x002A0F68: "fn_002a0f68",
    0x002B0824: "fn_002b0824",
    0x002B8794: "fn_002b8794",
    0x002B8B78: "fn_002b8b78",
    0x002BDAC0: "fn_002bdac0",
    0x002C0E4C: "fn_002c0e4c",
    0x002C0E9C: "fn_002c0e9c",
    0x002C0EC4: "fn_002c0ec4",
}

G_CAMP_PTR = 0x0043DD68
CAMP_ADDR = 0x00710000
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
        "save_prev": 1, "cur_400": 7, "b_6ce0": 0, "b_9431": 1,
        "cnt_e4c": 2, "ret_b0824": 0,
    }
    return [
        dict(base, next_state=0, save_prev=0),
        dict(base, next_state=3),
        dict(base, next_state=11, cnt_e4c=2),
        dict(base, next_state=11, cnt_e4c=1),
        dict(base, next_state=13, b_6ce0=0),
        dict(base, next_state=13, b_6ce0=1, ret_b0824=0),
        dict(base, next_state=13, b_6ce0=1, ret_b0824=0x12345678),
        dict(base, next_state=13, b_6ce0=2, ret_b0824=0),
        dict(base, next_state=15, cur_400=16),
        dict(base, next_state=15, cur_400=5),
        dict(base, next_state=19, b_9431=0),
        dict(base, next_state=19, b_9431=1),
        dict(base, next_state=21),
        dict(base, next_state=26, cnt_e4c=3),
        dict(base, next_state=27),
        dict(base, next_state=28),
        dict(base, next_state=33),
        dict(base, next_state=34),
        dict(base, next_state=35),
        dict(base, next_state=40),
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00290000, 0x00040000, UC_PROT_ALL)
    uc.mem_map(0x00430000, 0x00020000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(CAMP_ADDR, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(G_CAMP_PTR, struct.pack("<I", CAMP_ADDR))
    uc.mem_write(CAMP_ADDR + 0x3FC, struct.pack("<III", 0xAAAA, case["cur_400"], 0xBBBB))
    uc.mem_write(CAMP_ADDR + 0x408, struct.pack("<I", 0xCCCC))
    uc.mem_write(CAMP_ADDR + 0x6CE0, struct.pack("<B", case["b_6ce0"]))
    uc.mem_write(CAMP_ADDR + 0x6CE2 + 5 * 2, struct.pack("<H", 3))
    uc.mem_write(CAMP_ADDR + 0x1390 + 3 * 8, struct.pack("<II", (0x123 << 15) | 0x456, 0x789 << 2))
    uc.mem_write(CAMP_ADDR + 0x9020 + 5 * 2, struct.pack("<H", 0x444))
    uc.mem_write(CAMP_ADDR + 0x9430, struct.pack("<BB", 0, case["b_9431"]))

    log: list[tuple] = []

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        if name == "fn_002c0ec4":
            log.append((name, r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x1111)
        elif name == "fn_002c0e9c":
            log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x10)
        elif name == "fn_002c0e4c":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, case["cnt_e4c"])
        elif name == "fn_0029f260":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 2)
        elif name == "fn_0029f248":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 3)
        elif name == "fn_002b0824":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, case["ret_b0824"])
        elif name in ("fn_0029df14", "fn_0029da10"):
            uc_inst.mem_write(r1, struct.pack("<I", 0xCAFE0000 | r0))
            log.append((name, r0))
        elif name == "fn_0029dcd4":
            val = struct.unpack("<I", uc_inst.mem_read(r3, 4))[0] if (0x07FF0000 <= r3 < 0x08010000) else r3
            log.append((name, r0, r1, r2, val))
        elif name in ("fn_0029f10c", "fn_002b8794", "fn_002bdac0"):
            args = (r0, r1, r2, r3) if name == "fn_002b8794" else ((r0, r1, r2) if name == "fn_002bdac0" else (r0, r1))
            log.append((name, args))
        else:
            log.append((name, r0))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, case["next_state"])
    uc.reg_write(UC_ARM_REG_R1, case["save_prev"])
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)

    out_4 = struct.unpack("<IIII", uc.mem_read(CAMP_ADDR + 0x3FC, 16))
    out_9430 = uc.mem_read(CAMP_ADDR + 0x9430, 1)[0]
    return {"log": log, "out_4": out_4, "out_9430": out_9430}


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


class TestCampFunc0029feac(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_case3_snd", "0x002b8b78)(0x5cu);", "0x002b8b78)(0x5du);"),
            ("wrong_case11_off", "msg + 0x55u", "msg + 0x56u"),
            ("wrong_case13_shift", "(p1 >> 2) & 0x7fffu", "(p1 >> 3) & 0x7fffu"),
            ("wrong_case19_arg", "0x002b8794)(2u, 9u, 0x44u, 1u);", "0x002b8794)(2u, 9u, 0x45u, 1u);"),
            ("wrong_case33_cmd", "g_camp + 0x1c8, 3u, 0u);", "g_camp + 0x1c8, 4u, 0u);"),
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
