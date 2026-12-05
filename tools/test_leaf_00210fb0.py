#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_00210fb0 (0x00210fb0)."""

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

FUNC_NAME = "script_vm_func_00210fb0"
ORIG_ADDR = 0x00210FB0
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x4000, 0xE1A0, 0x5B03, 0xE280, 0x0D38, 0xE590,
    0xD088, 0xE24D, 0x5F4E, 0xE285, 0x000B, 0xE350, 0x6000, 0xE3A0,
    0xF100, 0x379F, 0x00B6, 0xEA00, 0x1004, 0x0021, 0x1034, 0x0021,
    0x1060, 0x0021, 0x1154, 0x0021, 0x1180, 0x0021, 0x11FC, 0x0021,
    0x12B4, 0x0021, 0x12B4, 0x0021, 0x12B4, 0x0021, 0x12B4, 0x0021,
    0x1288, 0x0021, 0xF000, 0xE320, 0x1224, 0xEB02, 0x0000, 0xE350,
    0xF000, 0xE320, 0x00A6, 0x0A00, 0x0D08, 0xE594, 0x1001, 0xE3A0,
    0x186F, 0xEB02, 0x0D38, 0xE594, 0x0001, 0xE280, 0x0000, 0xE585,
    0x009F, 0xEA00, 0x0D08, 0xE594, 0x33DF, 0xEBFE, 0x0002, 0xE350,
    0xF000, 0xE320, 0x009A, 0x1A00, 0x1D38, 0xE594, 0x0000, 0xE3A0,
    0x1001, 0xE281, 0x1000, 0xE585, 0x0D50, 0xE584, 0x0094, 0xEA00,
    0x0258, 0xE59F, 0x5ED5, 0xE284, 0x0000, 0xE590, 0x0080, 0xE58D,
    0x0D50, 0xE594, 0x0100, 0xE084, 0x7D48, 0xE590, 0x0000, 0xE357,
    0x0003, 0xDA00, 0x2263, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0006, 0x0A00, 0xF000, 0xE320, 0x225E, 0xEB01, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0022, 0x0A00, 0x0004, 0xE3A0, 0x0026, 0xEA00,
    0x3000, 0xE3A0, 0x2000, 0xE3E0, 0x1007, 0xE1A0, 0x0001, 0xE3A0,
    0x37F0, 0xEB02, 0x0D50, 0xE594, 0x8080, 0xE28D, 0x1001, 0xE3A0,
    0x0080, 0xE088, 0x00B0, 0xE1D0, 0xB5D2, 0xEB02, 0x1000, 0xE1A0,
    0x000D, 0xE1A0, 0xB9E0, 0xEB02, 0x100D, 0xE1A0, 0x0000, 0xE3A0,
    0x1203, 0xEB02, 0x0D04, 0xE594, 0x100F, 0xE3A0, 0x1838, 0xEB02,
    0x0003, 0xE3A0, 0x0D38, 0xE584, 0x0000, 0xE595, 0x1007, 0xE1A0,
    0x0080, 0xE088, 0x00B0, 0xE1D0, 0x12E7, 0xEB02, 0x0001, 0xE3A0,
    0xF000, 0xE320, 0x186F, 0xEB02, 0xF000, 0xE320, 0xF000, 0xE320,
    0x005F, 0xEA00, 0x0D50, 0xE594, 0x0001, 0xE280, 0x0002, 0xE350,
    0x0000, 0xE585, 0xFFD7, 0xAAFF, 0x0002, 0xE3A0, 0x0D38, 0xE584,
    0x0057, 0xEA00, 0x0D04, 0xE594, 0x3397, 0xEBFE, 0x0002, 0xE350,
    0xF000, 0xE320, 0x0052, 0x1A00, 0x1D50, 0xE594, 0x1001, 0xE281,
    0x0002, 0xE351, 0x1D50, 0xE584, 0xFFF2, 0xBAFF, 0xFFC9, 0xEAFF,
    0x1D3C, 0xE594, 0x0000, 0xE3A0, 0x0000, 0xE351, 0x0024, 0xDA00,
    0x2080, 0xE084, 0x2C0D, 0xE282, 0x20BC, 0xE1D2, 0x0000, 0xE352,
    0x001C, 0x0A00, 0x0080, 0xE084, 0x7C0D, 0xE280, 0x1001, 0xE3A0,
    0x00BC, 0xE1D7, 0xB59B, 0xEB02, 0x1000, 0xE1A0, 0x000D, 0xE1A0,
    0xB9A9, 0xEB02, 0x100D, 0xE1A0, 0x0000, 0xE3A0, 0x11CC, 0xEB02,
    0x00BC, 0xE1D7, 0x1001, 0xE3A0, 0x12B7, 0xEB02, 0x0000, 0xE3A0,
    0x00BC, 0xE1C7, 0x0D04, 0xE594, 0x100E, 0xE3A0, 0x17FC, 0xEB02,
    0x0D38, 0xE594, 0x0001, 0xE280, 0x0000, 0xE585, 0x0D04, 0xE594,
    0x336D, 0xEBFE, 0x0002, 0xE350, 0x0D38, 0x0594, 0x0001, 0x0240,
    0x0027, 0x1A00, 0xFF84, 0xEAFF, 0x0001, 0xE280, 0x0000, 0xE151,
    0xFFDA, 0xCAFF, 0x0D58, 0xE594, 0x0002, 0xE3C0, 0x0008, 0xE310,
    0x0D58, 0xE584, 0x0002, 0x13A0, 0x0003, 0x0A00, 0x1000, 0xE3A0,
    0x6002, 0xE3A0, 0x1D38, 0xE584, 0x0018, 0xEA00, 0x0001, 0xE310,
    0x0003, 0x13A0, 0xFFF8, 0x1AFF, 0x0004, 0xE310, 0x0004, 0x13A0,
    0xFFF5, 0x1AFF, 0x0002, 0xE310, 0x0005, 0x13A0, 0xFFF2, 0x1AFF,
    0x000A, 0xE3A0, 0x0D38, 0xE584, 0xEBAF, 0xEB01, 0xF000, 0xE320,
    0xF000, 0xE320, 0x000A, 0xEA00, 0xF000, 0xE320, 0x47B4, 0xEB01,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0005, 0x0A00, 0x0000, 0xE3A0,
    0x0D38, 0xE584, 0xEBBA, 0xEB01, 0x0006, 0xE3A0, 0x6002, 0xE3A0,
    0x0D2C, 0xE584, 0xD088, 0xE28D, 0x0006, 0xE1A0, 0x81F0, 0xE8BD,
    0x28A0, 0x0040,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "002958a0": 0x002958A0,
    "002971e4": 0x002971E4,
    "0019dfbc": 0x0019DFBC,
    "00259a18": 0x00259A18,
    "0029f088": 0x0029F088,
    "script_vm_func_002be828": 0x002BE828,
    "002bf86c": 0x002BF86C,
    "00295904": 0x00295904,
    "00295cbc": 0x00295CBC,
    "002972e8": 0x002972E8,
    "0028c13c": 0x0028C13C,
    "00263164": 0x00263164,
    "0028c194": 0x0028C194,
}

G_PAIR = 0x004028A0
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

    uc.mem_write(G_PAIR, struct.pack("<HH", 0x0101, 0x0202))
    state = 0x01900000
    uc.mem_write(state + 0xD04, struct.pack("<II", 0x1111, 0x2222))
    for i, item in enumerate(cfg["items"]):
        uc.mem_write(state + 0xD0C + i * 2, struct.pack("<H", item))
    uc.mem_write(state + 0xD2C, struct.pack("<I", 0x99))
    uc.mem_write(state + 0xD38, struct.pack("<II", cfg["st"], len(cfg["items"])))
    uc.mem_write(state + 0xD48, struct.pack("<iiI", cfg["vals"][0], cfg["vals"][1], cfg["idx"]))
    uc.mem_write(state + 0xD58, struct.pack("<I", cfg["flags"]))

    str_buf = 0x01920000
    uc.mem_write(str_buf, b"ItemName\x00")

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []
    seq_a18 = list(cfg["seq_a18"])

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["002958a0"]:
            call_log.append(("2958a0",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_8a0"])
        elif address == STUBS["002971e4"]:
            call_log.append(("2971e4", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["0019dfbc"]:
            call_log.append(("19dfbc", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_fbc"])
        elif address == STUBS["00259a18"]:
            v = seq_a18.pop(0) if seq_a18 else 0
            call_log.append(("259a18", v))
            uc_inst.reg_write(UC_ARM_REG_R0, v)
        elif address == STUBS["0029f088"]:
            call_log.append((
                "29f088",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
            ))
        elif address == STUBS["script_vm_func_002be828"]:
            call_log.append(("2be828", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, str_buf)
        elif address == STUBS["002bf86c"]:
            dst = uc_inst.reg_read(UC_ARM_REG_R0)
            src = read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R1))
            uc_inst.mem_write(dst, src.encode("ascii") + b"\x00")
            call_log.append(("2bf86c", src))
        elif address == STUBS["00295904"]:
            call_log.append(("295904", uc_inst.reg_read(UC_ARM_REG_R0), read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R1))))
        elif address == STUBS["00295cbc"]:
            call_log.append(("295cbc", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["002972e8"]:
            call_log.append(("2972e8", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["0028c13c"]:
            call_log.append(("28c13c",))
        elif address == STUBS["00263164"]:
            call_log.append(("263164",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_164"])
        elif address == STUBS["0028c194"]:
            call_log.append(("28c194",))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    uc.reg_write(UC_ARM_REG_R0, state)

    uc.emu_start(entry, halt_addr, count=20000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    out_mem = bytes(uc.mem_read(state + 0xD0C, 0x50))
    return ret, call_log, out_mem


CASES = [
    {"st": 0, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0, 0], "ret_164": 0},
    {"st": 0, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 1, "ret_fbc": 0, "seq_a18": [0, 0], "ret_164": 0},
    {"st": 1, "items": [0], "vals": [0, 0], "idx": 1, "flags": 0, "ret_8a0": 0, "ret_fbc": 1, "seq_a18": [0, 0], "ret_164": 0},
    {"st": 1, "items": [0], "vals": [0, 0], "idx": 1, "flags": 0, "ret_8a0": 0, "ret_fbc": 2, "seq_a18": [0, 0], "ret_164": 0},
    {"st": 2, "items": [0], "vals": [5, 7], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 2, "items": [0], "vals": [5, 7], "idx": 1, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 2, "items": [0], "vals": [5, 7], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [1, 0], "ret_164": 0},
    {"st": 2, "items": [0], "vals": [0, 7], "idx": 1, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 2, "items": [0], "vals": [0, 7], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [1], "ret_164": 0},
    {"st": 3, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 2, "seq_a18": [0], "ret_164": 0},
    {"st": 3, "items": [0], "vals": [0, 0], "idx": 1, "flags": 0, "ret_8a0": 0, "ret_fbc": 2, "seq_a18": [0], "ret_164": 0},
    {"st": 3, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 1, "seq_a18": [0], "ret_164": 0},
    {"st": 4, "items": [0, 0x55], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 2, "seq_a18": [0], "ret_164": 0},
    {"st": 4, "items": [0, 0], "vals": [0, 0], "idx": 0, "flags": 0xA, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 4, "items": [0, 0], "vals": [0, 0], "idx": 0, "flags": 0x1, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 4, "items": [0, 0], "vals": [0, 0], "idx": 0, "flags": 0x4, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 4, "items": [0, 0], "vals": [0, 0], "idx": 0, "flags": 0x0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 5, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 2, "seq_a18": [0], "ret_164": 0},
    {"st": 10, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
    {"st": 10, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 1},
    {"st": 11, "items": [0], "vals": [0, 0], "idx": 0, "flags": 0, "ret_8a0": 0, "ret_fbc": 0, "seq_a18": [0], "ret_164": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestScriptVmFunc00210fb0(unittest.TestCase):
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
            ("wrong_const_f", "0xfu);", "0xeu);"),
            ("wrong_flag_clear", "flags &= ~2u;", "flags &= ~1u;"),
            ("wrong_ret2", "ret = 2u;", "ret = 1u;"),
            ("wrong_case10", "*reinterpret_cast<u32*>(state + 0xd38u) = 0xau;", "*reinterpret_cast<u32*>(state + 0xd38u) = 0x9u;"),
            ("wrong_next3", "*reinterpret_cast<u32*>(state + 0xd38u) = 3u;", "*reinterpret_cast<u32*>(state + 0xd38u) = 4u;"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestScriptVmFunc00210fb0)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
