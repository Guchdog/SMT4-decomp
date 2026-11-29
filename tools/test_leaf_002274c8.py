#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_002274c8 (0x002274c8)."""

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

FUNC_NAME = "ui_func_002274c8"
ORIG_ADDR = 0x002274C8
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0x02C0, 0xE59F, 0x4003, 0xE1A0, 0xC2BC, 0xE59F,
    0xD044, 0xE24D, 0x3020, 0xE590, 0xA001, 0xE3A0, 0xE06C, 0xE59D,
    0x0B32, 0xE283, 0x0F79, 0xE280, 0x6CC9, 0xE283, 0xA003, 0xE7CC,
    0x710A, 0xE18C, 0x1000, 0xE580, 0xB028, 0xE3A0, 0x8004, 0xE287,
    0x2EB8, 0xE1C6, 0x9000, 0xE3A0, 0xB003, 0xE787, 0x9003, 0xE788,
    0x9000, 0xE5CD, 0x0000, 0xE590, 0x5009, 0xE1A0, 0x000D, 0xE350,
    0xF100, 0x379F, 0x0091, 0xEA00, 0x7778, 0x0022, 0x7564, 0x0022,
    0x76B4, 0x0022, 0x76B4, 0x0022, 0x7778, 0x0022, 0x7778, 0x0022,
    0x7778, 0x0022, 0x7778, 0x0022, 0x76EC, 0x0022, 0x7720, 0x0022,
    0x7720, 0x0022, 0x7760, 0x0022, 0x7720, 0x0022, 0x0000, 0xE354,
    0x001E, 0x0A00, 0x4B15, 0xE283, 0x4F9E, 0xE284, 0x0004, 0xE1A0,
    0xDF38, 0xEB01, 0x6000, 0xE1A0, 0x0004, 0xE1A0, 0xDF2F, 0xEB01,
    0x0006, 0xE090, 0xF000, 0xE320, 0x0002, 0x0A00, 0x0001, 0xE350,
    0x0009, 0x0A00, 0x003F, 0xEA00, 0x1F7D, 0xE28F, 0x000D, 0xE1A0,
    0x5C93, 0xFA02, 0xF000, 0xE320, 0xF000, 0xE320, 0xD642, 0xEB00,
    0xF000, 0xE320, 0xF000, 0xE320, 0x0035, 0xEA00, 0x1F76, 0xE28F,
    0x000D, 0xE1A0, 0x5C8A, 0xFA02, 0xF000, 0xE320, 0xF000, 0xE320,
    0xD623, 0xEB00, 0xF000, 0xE320, 0xF000, 0xE320, 0x002C, 0xEA00,
    0x0000, 0xE35E, 0x001A, 0x0A00, 0x3E1A, 0xEB02, 0x0C06, 0xE280,
    0x40B6, 0xE1D0, 0x3E17, 0xEB02, 0x0C06, 0xE280, 0x1004, 0xE1A0,
    0x00F4, 0xE1D0, 0x3DE0, 0xEB02, 0x0008, 0xE590, 0x1001, 0xE3A0,
    0x0500, 0xE1A0, 0x0DA0, 0xE151, 0x0005, 0x0A00, 0x1E17, 0xE28F,
    0x000D, 0xE1A0, 0x5C72, 0xFA02, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0002, 0xEA00, 0x1E16, 0xE28F, 0x000D, 0xE1A0, 0x5C6C, 0xFA02,
    0xF000, 0xE320, 0xD1A2, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320,
    0x000F, 0xEA00, 0x0068, 0xE59D, 0x473F, 0xEB02, 0x000A, 0xE5D0,
    0x0001, 0xE350, 0x0005, 0x0A00, 0x1F49, 0xE28F, 0x000D, 0xE1A0,
    0x5C5F, 0xFA02, 0xF000, 0xE320, 0xF000, 0xE320, 0x0002, 0xEA00,
    0x1F45, 0xE28F, 0x000D, 0xE1A0, 0x5C59, 0xFA02, 0x0068, 0xE59D,
    0x766B, 0xEB00, 0x5000, 0xE1A0, 0x0075, 0xE6BF, 0x97FD, 0xEB02,
    0xF000, 0xE320, 0xF000, 0xE320, 0x0030, 0xEA00, 0x0EB8, 0xE1D6,
    0x564C, 0xEB02, 0x2000, 0xE1A0, 0x10E4, 0xE28F, 0x000D, 0xE1A0,
    0x5C4B, 0xFA02, 0x0000, 0xE354, 0x0EF8, 0xE1D6, 0x1001, 0x13A0,
    0x1000, 0x03A0, 0xA822, 0xEBFF, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0022, 0xEA00, 0x0EB8, 0xE1D6, 0x1000, 0xE3A0, 0x5C4B, 0xEB02,
    0x2000, 0xE1A0, 0x10A8, 0xE28F, 0x000D, 0xE1A0, 0x5C3C, 0xFA02,
    0x0EF8, 0xE1D6, 0xF000, 0xE320, 0x6452, 0xEBFF, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0015, 0xEA00, 0x0000, 0xE352, 0x0007, 0x0A00,
    0x1080, 0xE28F, 0x000D, 0xE1A0, 0x5C31, 0xFA02, 0xF000, 0xE320,
    0x14B3, 0xEB01, 0xF000, 0xE320, 0xF000, 0xE320, 0x000B, 0xEA00,
    0x1068, 0xE28F, 0x000D, 0xE1A0, 0x5C29, 0xFA02, 0xF000, 0xE320,
    0xF000, 0xE320, 0xFFF4, 0xEAFF, 0x1058, 0xE28F, 0x000D, 0xE1A0,
    0x5C23, 0xFA02, 0xF000, 0xE320, 0xF000, 0xE320, 0x14A4, 0xEB01,
    0x000D, 0xE1A0, 0x14A8, 0xEB01, 0x0000, 0xE3A0, 0xF000, 0xE320,
    0x1496, 0xEB01, 0xD044, 0xE28D, 0x8FF0, 0xE8BD, 0x9C88, 0x0043,
    0xC9D8, 0x0000, 0x7441, 0x6174, 0x6B63, 0x0000, 0x6853, 0x6F6F,
    0x0074, 0x0000, 0x7325, 0x0000, 0x6552, 0x7574, 0x6E72, 0x0000,
    0x7553, 0x6D6D, 0x6E6F, 0x0000, 0x7552, 0x006E,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "camp_func_0029f260": 0x0029F260,
    "camp_func_0029f248": 0x0029F248,
    "002be7fc": 0x002BE7FC,
    "0025cec4": 0x0025CEC4,
    "0025ce6c": 0x0025CE6C,
    "002b6e60": 0x002B6E60,
    "002b6d94": 0x002B6D94,
    "0031bcdc": 0x0031BCDC,
    "002b9364": 0x002B9364,
    "0024504c": 0x0024504C,
    "002cd6a0": 0x002CD6A0,
    "002bcff0": 0x002BCFF0,
    "0021176c": 0x0021176C,
    "script_vm_func_002be828": 0x002BE828,
    "00200860": 0x00200860,
    "0026ca0c": 0x0026CA0C,
    "0026ca24": 0x0026CA24,
    "0026c9e8": 0x0026C9E8,
}

G_PTR = 0x00439C88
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


def run_case(is_orig: bool, entry: int, code_base: int, code_bytes: bytes, data_chunks, cfg: dict):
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

    r3_base = 0x01900000
    uc.mem_write(G_PTR + 0x20, struct.pack("<I", r3_base))
    obj_2b6e60 = 0x01920000
    uc.mem_write(obj_2b6e60 + 0x604, struct.pack("<hH", -3, 7))
    node_2b6d94 = 0x01921000
    uc.mem_write(node_2b6d94 + 8, struct.pack("<I", cfg["node_flags"]))
    info_2b9364 = 0x01922000
    uc.mem_write(info_2b9364 + 0xA, bytes([cfg["info_flag"]]))
    str_item = 0x01930000
    uc.mem_write(str_item, b"Potion\x00")
    str_skill = 0x01930100
    uc.mem_write(str_skill, b"Agi\x00")

    for name, saddr in STUBS.items():
        if name == "002be7fc" and is_orig:
            uc.mem_write(saddr, struct.pack("<HH", 0x4770, 0x4770))
        else:
            uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["camp_func_0029f260"]:
            call_log.append(("29f260", uc_inst.reg_read(UC_ARM_REG_R0) - r3_base))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["idx_a"])
        elif address == STUBS["camp_func_0029f248"]:
            call_log.append(("29f248", uc_inst.reg_read(UC_ARM_REG_R0) - r3_base))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["idx_b"])
        elif address == STUBS["002be7fc"]:
            dst = uc_inst.reg_read(UC_ARM_REG_R0)
            fmt = read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R1))
            if fmt == "%s":
                s = read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R2))
                out = s
            else:
                out = fmt
            uc_inst.mem_write(dst, out.encode("ascii") + b"\x00")
            call_log.append(("2be7fc", out))
        elif address == STUBS["0025cec4"]:
            call_log.append(("25cec4",))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x10001)
        elif address == STUBS["0025ce6c"]:
            call_log.append(("25ce6c",))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x2FFF5)
        elif address == STUBS["002b6e60"]:
            call_log.append(("2b6e60",))
            uc_inst.reg_write(UC_ARM_REG_R0, obj_2b6e60)
        elif address == STUBS["002b6d94"]:
            call_log.append(("2b6d94", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, node_2b6d94)
        elif address == STUBS["0031bcdc"]:
            call_log.append(("31bcdc",))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x1234)
        elif address == STUBS["002b9364"]:
            call_log.append(("2b9364", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, info_2b9364)
        elif address == STUBS["0024504c"]:
            call_log.append(("24504c", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x5678)
        elif address == STUBS["002cd6a0"]:
            call_log.append(("2cd6a0", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["002bcff0"]:
            call_log.append(("2bcff0", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, str_item)
        elif address == STUBS["0021176c"]:
            call_log.append(("21176c", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["script_vm_func_002be828"]:
            call_log.append(("2be828", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, str_skill)
        elif address == STUBS["00200860"]:
            call_log.append(("200860", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["0026ca0c"]:
            call_log.append(("26ca0c",))
        elif address == STUBS["0026ca24"]:
            call_log.append(("26ca24", read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R0))))
        elif address == STUBS["0026c9e8"]:
            call_log.append(("26c9e8", uc_inst.reg_read(UC_ARM_REG_R0)))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    sp = STACK_BASE + 0x00080000
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.mem_write(sp, struct.pack("<II", cfg["arg4"], cfg["arg5"]))
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    uc.reg_write(UC_ARM_REG_R0, 0)
    uc.reg_write(UC_ARM_REG_R1, cfg["op"])
    uc.reg_write(UC_ARM_REG_R2, cfg["arg2"])
    uc.reg_write(UC_ARM_REG_R3, cfg["arg3"])

    uc.emu_start(entry, halt_addr, count=20000)
    state_hdr = bytes(uc.mem_read(r3_base + 0xC9D8, 0x14))
    return call_log, state_hdr


CASES = [
    {"op": 0, "arg2": 0x1234, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 1, "arg2": 0, "arg3": 1, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 1, "arg2": 0, "arg3": 1, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 1, "node_flags": 0, "info_flag": 0},
    {"op": 1, "arg2": 0, "arg3": 1, "arg4": 0, "arg5": 0, "idx_a": 1, "idx_b": 1, "node_flags": 0, "info_flag": 0},
    {"op": 1, "arg2": 0, "arg3": 0, "arg4": 7, "arg5": 1, "idx_a": 0, "idx_b": 0, "node_flags": (1 << 17), "info_flag": 0},
    {"op": 1, "arg2": 0, "arg3": 0, "arg4": 7, "arg5": 1, "idx_a": 0, "idx_b": 0, "node_flags": (2 << 17), "info_flag": 0},
    {"op": 1, "arg2": 0, "arg3": 0, "arg4": 9, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 1},
    {"op": 1, "arg2": 0, "arg3": 0, "arg4": 9, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 2, "arg2": 0x8005, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 3, "arg2": 0x0042, "arg3": 1, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 5, "arg2": 0, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 8, "arg2": 0x8009, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 9, "arg2": 0, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 10, "arg2": 1, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 11, "arg2": 0, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 12, "arg2": 1, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
    {"op": 13, "arg2": 0, "arg3": 0, "arg4": 0, "arg5": 0, "idx_a": 0, "idx_b": 0, "node_flags": 0, "info_flag": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestUiFunc002274c8(unittest.TestCase):
    def test_differential(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        entry, _, text, data_chunks = compile_candidate(src)
        for i, cfg in enumerate(CASES):
            with self.subTest(case=i):
                orig_out = run_case(True, ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg)
                cand_out = run_case(False, entry, CAND_BASE, text, data_chunks, cfg)
                self.assertEqual(cand_out, orig_out)

    def test_negative_controls(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        base_src = src.read_text(encoding="utf-8")
        orig_all = [run_case(True, ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg) for cfg in CASES]

        mutants = [
            ("wrong_const28", "*reinterpret_cast<u32*>(r3 + 0xc9dcu) = 0x28u;", "*reinterpret_cast<u32*>(r3 + 0xc9dcu) = 0x29u;"),
            ("wrong_attack", '"Attack"', '"Attac2"'),
            ("wrong_run", '"Run"', '"Ru2"'),
            ("wrong_shift", "(flags >> 17u) & 0x1fu", "(flags >> 16u) & 0x1fu"),
            ("wrong_op_limit", "cur_op < 13u", "cur_op < 12u"),
        ]
        with tempfile.TemporaryDirectory() as td:
            for name, old, new in mutants:
                self.assertIn(old, base_src, f"Missing mutant target {name}")
                mut_path = pathlib.Path(td) / f"{name}.cpp"
                mut_path.write_text(base_src.replace(old, new, 1), encoding="utf-8")
                entry, _, text, data_chunks = compile_candidate(mut_path)
                cand_all = [run_case(False, entry, CAND_BASE, text, data_chunks, cfg) for cfg in CASES]
                self.assertNotEqual(cand_all, orig_all, f"Mutant {name} was not caught!")


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestUiFunc002274c8)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
