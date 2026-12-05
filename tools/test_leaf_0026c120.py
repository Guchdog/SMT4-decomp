#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for battle_func_0026c120 (0x0026c120)."""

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

FUNC_NAME = "battle_func_0026c120"
ORIG_ADDR = 0x0026C120
ORIG_HALFWORDS = [
    0x4FFF, 0xE92D, 0x5000, 0xE3A0, 0x4005, 0xE1A0, 0xA002, 0xE1A0,
    0xB000, 0xE1A0, 0x9005, 0xE1A0, 0x8B04, 0xED2D, 0xD00C, 0xE24D,
    0x8A14, 0xED9D, 0x9ED3, 0xEB00, 0x0901, 0xE280, 0x0E4A, 0xE280,
    0x0000, 0xE590, 0x0B01, 0xE310, 0x9001, 0x13A0, 0x9ECD, 0xEB00,
    0x8000, 0xE1A0, 0x0C49, 0xE280, 0x66F8, 0xE1D0, 0x76FA, 0xE1D0,
    0x0000, 0xE356, 0x1001, 0x03A0, 0x1000, 0x13A0, 0x0007, 0xE156,
    0x0001, 0xB3A0, 0x0000, 0xA3A0, 0x0018, 0xE35A, 0xF10A, 0x379F,
    0x0096, 0xEA00, 0xC1F4, 0x0026, 0xC210, 0x0026, 0xC220, 0x0026,
    0xC220, 0x0026, 0xC1F4, 0x0026, 0xC22C, 0x0026, 0xC22C, 0x0026,
    0xC2B4, 0x0026, 0xC2B4, 0x0026, 0xC1F4, 0x0026, 0xC3F0, 0x0026,
    0xC210, 0x0026, 0xC1F4, 0x0026, 0xC1F4, 0x0026, 0xC2B4, 0x0026,
    0xC2B4, 0x0026, 0xC2E4, 0x0026, 0xC2EC, 0x0026, 0xC2F4, 0x0026,
    0xC2FC, 0x0026, 0xC304, 0x0026, 0xC310, 0x0026, 0xC35C, 0x0026,
    0xC3A8, 0x0026, 0x0000, 0xE350, 0x0001, 0x0A00, 0x4000, 0xE3E0,
    0x007A, 0xEA00, 0x5000, 0xE3E0, 0x4005, 0xE1A0, 0x0077, 0xEA00,
    0x0000, 0xE350, 0xFFF8, 0x1AFF, 0x5000, 0xE3E0, 0x0073, 0xEA00,
    0x0000, 0xE351, 0xFFFB, 0x0AFF, 0xFFF3, 0xEAFF, 0x0000, 0xE350,
    0x0007, 0x0A00, 0x0009, 0xE047, 0x1002, 0xE240, 0x0006, 0xE151,
    0x2001, 0xE3E0, 0x0006, 0xB040, 0x4009, 0xE042, 0x5002, 0xB240,
    0x0002, 0xEA00, 0x0001, 0xE3E0, 0x4009, 0xE040, 0x5004, 0xE1A0,
    0x0008, 0xE1A0, 0x9C9A, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320,
    0x005E, 0x1A00, 0x01F8, 0xE59F, 0x0008, 0xE790, 0x0A01, 0xE310,
    0x005A, 0x1A00, 0x0000, 0xE3A0, 0x3000, 0xE1A0, 0x0000, 0xE58D,
    0x0004, 0xE58D, 0x0008, 0xE58D, 0x21D8, 0xE59F, 0x1020, 0xE59D,
    0x000B, 0xE1A0, 0x9155, 0xEBFF, 0xF000, 0xE320, 0xF000, 0xE320,
    0x004E, 0xEA00, 0x4009, 0xE3E0, 0x5004, 0xE1A0, 0x0008, 0xE1A0,
    0x9C83, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320, 0x0047, 0x1A00,
    0x019C, 0xE59F, 0x0008, 0xE790, 0x0A01, 0xE310, 0x0043, 0x1A00,
    0xFFE7, 0xEAFF, 0x4001, 0xE3A0, 0x0040, 0xEA00, 0x4002, 0xE3A0,
    0x003E, 0xEA00, 0x4003, 0xE3A0, 0x003C, 0xEA00, 0x4004, 0xE3A0,
    0x003A, 0xEA00, 0x0000, 0xE350, 0xFFBD, 0x0AFF, 0xFFBA, 0xEAFF,
    0x0000, 0xE350, 0x4001, 0x03E0, 0x5004, 0x01A0, 0x0004, 0x0A00,
    0x0002, 0xE247, 0x0000, 0xE156, 0x0006, 0xC047, 0x4001, 0xE3E0,
    0x5002, 0xC240, 0x0008, 0xE1A0, 0x9C65, 0xEB00, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0029, 0x1A00, 0x0124, 0xE59F, 0x0008, 0xE790,
    0x0A01, 0xE310, 0x0025, 0x1A00, 0xFFC9, 0xEAFF, 0x0000, 0xE350,
    0x4002, 0x03E0, 0x5004, 0x01A0, 0x0004, 0x0A00, 0x0003, 0xE247,
    0x0000, 0xE156, 0x0006, 0xC047, 0x4002, 0xE3E0, 0x5003, 0xC240,
    0x0008, 0xE1A0, 0x9C52, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0016, 0x1A00, 0x00D8, 0xE59F, 0x0008, 0xE790, 0x0A01, 0xE310,
    0x0012, 0x1A00, 0xFFB6, 0xEAFF, 0x0000, 0xE350, 0x4003, 0x03E0,
    0x5004, 0x01A0, 0x0004, 0x0A00, 0x0004, 0xE247, 0x0000, 0xE156,
    0x0006, 0xC047, 0x4003, 0xE3E0, 0x5004, 0xC240, 0x0008, 0xE1A0,
    0x9C3F, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320, 0x0003, 0x1A00,
    0x008C, 0xE59F, 0x0008, 0xE790, 0x0A01, 0xE310, 0xFFA4, 0x0AFF,
    0x0C49, 0xE288, 0x3020, 0xE59D, 0x16F8, 0xE1D0, 0x06FA, 0xE1D0,
    0x2005, 0xE081, 0x0009, 0xE352, 0x5009, 0xC261, 0x1004, 0xE080,
    0x0009, 0xE351, 0x4009, 0xC260, 0x5A10, 0xEE00, 0x4A90, 0xEE00,
    0x0054, 0xE59F, 0x107B, 0xE6BF, 0x2000, 0xE3A0, 0x8AC0, 0xEEF8,
    0x9AE0, 0xEEB8, 0x0000, 0xE590, 0xE9BB, 0xEBFE, 0x0AE8, 0xEEBD,
    0x0AC9, 0xEEFD, 0x301E, 0xE3A0, 0x3004, 0xE5C0, 0x1A10, 0xEE10,
    0x2A90, 0xEE10, 0x12B4, 0xE1C0, 0x22B6, 0xE1C0, 0x8A0A, 0xED80,
    0xD00C, 0xE28D, 0x0001, 0xE3A0, 0x8B04, 0xECBD, 0xD010, 0xE28D,
    0x8FF0, 0xE8BD, 0x44A0, 0x0000, 0x0175, 0x0100, 0x4290, 0x0043,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "00293c98": 0x00293C98,
    "002934d4": 0x002934D4,
    "00250800": 0x00250800,
    "00226b2c": 0x00226B2C,
}

G_434290 = 0x00434290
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

    r8_base = 0x01900000
    uc.mem_write(r8_base + 0x44A0, struct.pack("<I", cfg["f44a0"]))
    uc.mem_write(r8_base + 0x4968, struct.pack("<hh", cfg["hp"], cfg["mp"]))
    uc.mem_write(G_434290, struct.pack("<I", 0x55556666))
    out_obj = 0x01920000

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["00293c98"]:
            call_log.append(("293c98",))
            uc_inst.reg_write(UC_ARM_REG_R0, r8_base)
        elif address == STUBS["002934d4"]:
            call_log.append(("2934d4", uc_inst.reg_read(UC_ARM_REG_R0) == r8_base))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_4d4"])
        elif address == STUBS["00250800"]:
            sp_cur = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1, s2 = struct.unpack("<III", uc_inst.mem_read(sp_cur, 12))
            call_log.append((
                "250800",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
                s0,
                s1,
                s2,
            ))
        elif address == STUBS["00226b2c"]:
            call_log.append((
                "226b2c",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
            ))
            uc_inst.reg_write(UC_ARM_REG_R0, out_obj)

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    sp = STACK_BASE + 0x00080000
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.mem_write(sp, struct.pack("<I", 0x3F800000))
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    uc.reg_write(UC_ARM_REG_R0, 0x8001)
    uc.reg_write(UC_ARM_REG_R1, 7)
    uc.reg_write(UC_ARM_REG_R2, cfg["op"])
    uc.reg_write(UC_ARM_REG_R3, 0)

    uc.emu_start(entry, halt_addr, count=20000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    b4 = uc.mem_read(out_obj + 4, 1)[0]
    h24, h26, f28 = struct.unpack("<hhI", uc.mem_read(out_obj + 0x24, 8))
    return ret, call_log, b4, h24, h26, f28


CASES = [
    {"op": 0, "hp": 3, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 0, "hp": 5, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 1, "hp": 3, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 1, "hp": 5, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 2, "hp": 0, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 2, "hp": 3, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 5, "hp": 2, "mp": 6, "f44a0": 0, "ret_4d4": 0},
    {"op": 5, "hp": 4, "mp": 6, "f44a0": 0x400, "ret_4d4": 0},
    {"op": 5, "hp": 6, "mp": 5, "f44a0": 0x1000, "ret_4d4": 0},
    {"op": 7, "hp": 9, "mp": 9, "f44a0": 0, "ret_4d4": 1},
    {"op": 7, "hp": 9, "mp": 9, "f44a0": 0, "ret_4d4": 0},
    {"op": 10, "hp": 5, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 16, "hp": 9, "mp": 9, "f44a0": 0, "ret_4d4": 0},
    {"op": 17, "hp": 8, "mp": 8, "f44a0": 0, "ret_4d4": 0},
    {"op": 18, "hp": 5, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 19, "hp": 5, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 20, "hp": 3, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 21, "hp": 3, "mp": 7, "f44a0": 0, "ret_4d4": 0},
    {"op": 21, "hp": 6, "mp": 7, "f44a0": 0, "ret_4d4": 0},
    {"op": 22, "hp": 2, "mp": 7, "f44a0": 0, "ret_4d4": 0},
    {"op": 22, "hp": 6, "mp": 5, "f44a0": 0, "ret_4d4": 0},
    {"op": 23, "hp": 1, "mp": 7, "f44a0": 0, "ret_4d4": 0},
    {"op": 24, "hp": 5, "mp": 5, "f44a0": 0, "ret_4d4": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestBattleFunc0026c120(unittest.TestCase):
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
            ("wrong_se_id", "0x01000175u", "0x01000176u"),
            ("wrong_sb_bit", "fn_293c98() + 0x44a0u) & 0x400u", "fn_293c98() + 0x44a0u) & 0x800u"),
            ("wrong_cap9", "d_hp = 9 - mp;", "d_hp = 8 - mp;"),
            ("wrong_b4", "0x1eu;", "0x1fu;"),
            ("wrong_case18", "d_hp = 3;", "d_hp = 2;"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestBattleFunc0026c120)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
