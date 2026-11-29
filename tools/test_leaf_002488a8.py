#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_002488a8 (0x002488a8)."""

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

FUNC_NAME = "camp_func_002488a8"
ORIG_ADDR = 0x002488A8
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x0008, 0xE351, 0xD008, 0xE24D, 0x5000, 0xE1A0,
    0x7001, 0xE1A0, 0x8000, 0xE3A0, 0x6001, 0xE3A0, 0x4C02, 0xE280,
    0xF101, 0x379F, 0x00C9, 0xEA00, 0x88F0, 0x0024, 0x89E8, 0x0024,
    0x8A50, 0x0024, 0x8BF8, 0x0024, 0x8BF8, 0x0024, 0x8B74, 0x0024,
    0x8BF8, 0x0024, 0x8BB8, 0x0024, 0x2000, 0xE3A0, 0x1002, 0xE1A0,
    0x0FB6, 0xE285, 0xD46F, 0xEB01, 0x82A8, 0xE585, 0x00B4, 0xE5D4,
    0x0000, 0xE350, 0x102E, 0x13A0, 0x1074, 0x1585, 0x0001, 0x0A00,
    0x62A8, 0xE585, 0x0024, 0xEA00, 0x00B5, 0xE5D4, 0x0000, 0xE350,
    0x0003, 0x0A00, 0x0018, 0xE3A0, 0x0074, 0xE585, 0x62A8, 0xE585,
    0x001D, 0xEA00, 0x00B7, 0xE5D4, 0x0000, 0xE350, 0x0076, 0x13A0,
    0x4001, 0x03A0, 0x0074, 0x1585, 0xFFF0, 0x1AFF, 0x0004, 0xE1A0,
    0x97AE, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320, 0x000F, 0x0A00,
    0x0004, 0xE1A0, 0x2A16, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0004, 0x1A00, 0x0004, 0xE1A0, 0xE8AF, 0xEB00, 0x0002, 0xE350,
    0xF000, 0xE320, 0x0005, 0x0A00, 0x12A8, 0xE595, 0x0101, 0xE085,
    0x4074, 0xE580, 0x02A8, 0xE595, 0x1001, 0xE280, 0x12A8, 0xE585,
    0x4001, 0xE284, 0x008D, 0xE354, 0xFFE7, 0x3AFF, 0x6000, 0xE58D,
    0x6004, 0xE58D, 0x12A8, 0xE595, 0x3001, 0xE3A0, 0x200A, 0xE3A0,
    0x0010, 0xE285, 0x5C45, 0xEB01, 0xF000, 0xE320, 0xF000, 0xE320,
    0xE535, 0xEBFF, 0xF000, 0xE320, 0xF000, 0xE320, 0x0083, 0xEA00,
    0x4001, 0xE3A0, 0x82A8, 0xE585, 0x0004, 0xE1A0, 0x29F4, 0xEB01,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0005, 0x0A00, 0x12A8, 0xE595,
    0x0101, 0xE085, 0x4074, 0xE580, 0x02A8, 0xE595, 0x1001, 0xE280,
    0x12A8, 0xE585, 0x4001, 0xE284, 0x008D, 0xE354, 0xFFF1, 0x3AFF,
    0x6000, 0xE58D, 0x6004, 0xE58D, 0x12A8, 0xE595, 0x3001, 0xE3A0,
    0x200A, 0xE3A0, 0x0010, 0xE285, 0x5C28, 0xEB01, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0069, 0xEA00, 0x82A8, 0xE585, 0x00B4, 0xE5D4,
    0x0000, 0xE350, 0x000B, 0x0A00, 0x402E, 0xE3A0, 0x0004, 0xE1A0,
    0x29D7, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320, 0x002E, 0x1A00,
    0x0004, 0xE1A0, 0xE870, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0029, 0x1A00, 0x000E, 0xEA00, 0x00B5, 0xE5D4, 0x0000, 0xE350,
    0x4001, 0x03A0, 0x0011, 0x0A00, 0x4018, 0xE3A0, 0x0004, 0xE1A0,
    0x29C7, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320, 0x001E, 0x1A00,
    0x0004, 0xE1A0, 0xE860, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0019, 0x1A00, 0x12A8, 0xE595, 0x0101, 0xE085, 0x4074, 0xE580,
    0x02A8, 0xE595, 0x1001, 0xE280, 0x12A8, 0xE585, 0x0012, 0xEA00,
    0x0004, 0xE1A0, 0x29B6, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x000A, 0x1A00, 0x0004, 0xE1A0, 0xE84F, 0xEB00, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0005, 0x1A00, 0x12A8, 0xE595, 0x0101, 0xE085,
    0x4074, 0xE580, 0x02A8, 0xE595, 0x1001, 0xE280, 0x12A8, 0xE585,
    0x4001, 0xE284, 0x008D, 0xE354, 0xFFEC, 0x3AFF, 0x6000, 0xE58D,
    0x6004, 0xE58D, 0x12A8, 0xE595, 0x3001, 0xE3A0, 0x200A, 0xE3A0,
    0x0010, 0xE285, 0x5BE5, 0xEB01, 0x02A8, 0xE595, 0x0000, 0xE350,
    0x0026, 0x1A00, 0x1008, 0xE595, 0x0005, 0xE1A0, 0xFF4F, 0xEBFF,
    0xD008, 0xE28D, 0x0000, 0xE3A0, 0x81F0, 0xE8BD, 0x0B01, 0xE285,
    0x007C, 0xE280, 0x1001, 0xE3A0, 0x4000, 0xE1A0, 0xD929, 0xEB01,
    0x0010, 0xE285, 0xF000, 0xE320, 0x59AC, 0xEB01, 0x2B01, 0xE280,
    0x200E, 0xE282, 0x101D, 0xE3A0, 0x0004, 0xE1A0, 0x356A, 0xEB01,
    0x1058, 0xE59F, 0x00A0, 0xE3A0, 0x00B5, 0xE181, 0x000F, 0xEA00,
    0x2000, 0xE3A0, 0x1001, 0xE3A0, 0x0FB6, 0xE285, 0xD3BD, 0xEB01,
    0x6C05, 0xE285, 0x4000, 0xE3A0, 0x02B4, 0xE1D6, 0x0000, 0xE350,
    0x0005, 0xDA00, 0xF000, 0xE320, 0xC108, 0xEB01, 0x02B4, 0xE1D6,
    0x4001, 0xE284, 0x0004, 0xE150, 0xFFF9, 0xCAFF, 0x82B4, 0xE1C6,
    0x7008, 0xE585, 0xD008, 0xE28D, 0x0001, 0xE3A0, 0x81F0, 0xE8BD,
    0x0494, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "002bdac0": 0x002BDAC0,
    "002ae818": 0x002AE818,
    "002931cc": 0x002931CC,
    "00282c44": 0x00282C44,
    "0029fae8": 0x0029FAE8,
    "00241eb4": 0x00241EB4,
    "002bf030": 0x002BF030,
    "camp_func_0029f248": 0x0029F248,
    "00296154": 0x00296154,
    "002b9008": 0x002B9008,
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
    uc.mem_write(state + 0x08, struct.pack("<I", cfg["cur_st"]))
    uc.mem_write(state + 0x2B4, bytes([cfg["b4"], cfg["b5"], 0, cfg["b7"]]))
    uc.mem_write(state + 0x524, struct.pack("<H", cfg["n_items"]))

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["002bdac0"]:
            call_log.append(("2bdac0", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2)))
        elif address == STUBS["002ae818"]:
            id_ = uc_inst.reg_read(UC_ARM_REG_R0)
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if id_ in cfg["s_818"] else 0)
        elif address == STUBS["002931cc"]:
            id_ = uc_inst.reg_read(UC_ARM_REG_R0)
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if id_ in cfg["s_1cc"] else 0)
        elif address == STUBS["00282c44"]:
            id_ = uc_inst.reg_read(UC_ARM_REG_R0)
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["map_c44"].get(id_, 0))
        elif address == STUBS["0029fae8"]:
            sp_cur = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<II", uc_inst.mem_read(sp_cur, 8))
            call_log.append((
                "29fae8",
                uc_inst.reg_read(UC_ARM_REG_R0) - state,
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
                s0,
                s1,
            ))
        elif address == STUBS["00241eb4"]:
            call_log.append(("241eb4",))
        elif address == STUBS["002bf030"]:
            call_log.append(("2bf030", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["camp_func_0029f248"]:
            call_log.append(("29f248", uc_inst.reg_read(UC_ARM_REG_R0) - state))
            uc_inst.reg_write(UC_ARM_REG_R0, 5)
        elif address == STUBS["00296154"]:
            call_log.append(("296154", uc_inst.reg_read(UC_ARM_REG_R0) - state, uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2)))
        elif address == STUBS["002b9008"]:
            call_log.append(("2b9008",))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    uc.reg_write(UC_ARM_REG_R0, state)
    uc.reg_write(UC_ARM_REG_R1, cfg["op"])

    uc.emu_start(entry, halt_addr, count=100000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    out_st = struct.unpack("<I", uc.mem_read(state + 8, 4))[0]
    cnt = struct.unpack("<I", uc.mem_read(state + 0x2A8, 4))[0]
    ids = list(struct.unpack("<" + "I" * min(cnt, 10), uc.mem_read(state + 0x74, 4 * min(cnt, 10))))
    h494 = struct.unpack("<H", uc.mem_read(state + 0x494, 2))[0]
    h524 = struct.unpack("<H", uc.mem_read(state + 0x524, 2))[0]
    return ret, call_log, out_st, cnt, ids, h494, h524


CASES = [
    {"op": 0, "cur_st": 0, "b4": 1, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": set(), "map_c44": {}, "n_items": 0},
    {"op": 0, "cur_st": 0, "b4": 0, "b5": 1, "b7": 0, "s_818": set(), "s_1cc": set(), "map_c44": {}, "n_items": 0},
    {"op": 0, "cur_st": 0, "b4": 0, "b5": 0, "b7": 1, "s_818": set(), "s_1cc": set(), "map_c44": {}, "n_items": 0},
    {"op": 0, "cur_st": 0, "b4": 0, "b5": 0, "b7": 0, "s_818": {1, 2, 3, 0x8C}, "s_1cc": {2}, "map_c44": {1: 0, 3: 2}, "n_items": 0},
    {"op": 1, "cur_st": 0, "b4": 0, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": {2, 5, 140}, "map_c44": {}, "n_items": 0},
    {"op": 2, "cur_st": 0, "b4": 1, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": set(), "map_c44": {0x2E: 0}, "n_items": 0},
    {"op": 2, "cur_st": 0, "b4": 0, "b5": 1, "b7": 0, "s_818": set(), "s_1cc": set(), "map_c44": {0x18: 0}, "n_items": 0},
    {"op": 2, "cur_st": 0, "b4": 0, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": {2}, "map_c44": {1: 1, 3: 0}, "n_items": 0},
    {"op": 2, "cur_st": 7, "b4": 1, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": {0x2E}, "map_c44": {}, "n_items": 0},
    {"op": 5, "cur_st": 0, "b4": 0, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": set(), "map_c44": {}, "n_items": 0},
    {"op": 7, "cur_st": 0, "b4": 0, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": set(), "map_c44": {}, "n_items": 3},
    {"op": 8, "cur_st": 0, "b4": 0, "b5": 0, "b7": 0, "s_818": set(), "s_1cc": set(), "map_c44": {}, "n_items": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestCampFunc002488a8(unittest.TestCase):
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
            ("wrong_2e", "0x2eu;", "0x2fu;"),
            ("wrong_76", "0x76u;", "0x77u;"),
            ("wrong_40e", "0x40eu +", "0x40fu +"),
            ("wrong_a0", "0xa0u;", "0xa1u;"),
            ("wrong_limit_8d", "i < 0x8du", "i < 0x8cu"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestCampFunc002488a8)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
