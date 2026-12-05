#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_002bad80 (0x002bad80)."""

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

FUNC_NAME = "engine_func_002bad80"
ORIG_ADDR = 0x002BAD80
ORIG_HALFWORDS = [
    0x4038, 0xE92D, 0x5000, 0xE1A0, 0x1000, 0xE580, 0x4284, 0xE59F,
    0x0BFF, 0xE201, 0x2B01, 0xE1A0, 0x0A0D, 0xE350, 0xC000, 0xE3A0,
    0x3520, 0xE1A0, 0x2B22, 0xE1A0, 0x000F, 0x0A00, 0x0A0A, 0xE350,
    0x4B5A, 0x0282, 0x4F6E, 0x0284, 0x0089, 0x0A00, 0x0B2E, 0xE350,
    0x4B5A, 0x0282, 0x4F87, 0x0284, 0x0085, 0x0A00, 0xC248, 0xE59F,
    0x000C, 0xE151, 0x002F, 0x1A00, 0x0ECC, 0xE02C, 0x0001, 0xE090,
    0x4238, 0x059F, 0x007E, 0x0A00, 0x007C, 0xEA00, 0x0034, 0xE353,
    0x0011, 0x1A00, 0x0064, 0xE352, 0x000F, 0xBA00, 0x0F4B, 0xE352,
    0x000D, 0xAA00, 0x0218, 0xE59F, 0x0001, 0xE090, 0x400C, 0x01A0,
    0x0073, 0x0A00, 0x000D, 0xE1A0, 0x6BC0, 0xEBFA, 0x100F, 0xE1A0,
    0x2FA0, 0xE1B0, 0x19B2, 0x1B00, 0x0000, 0xE59D, 0x1CD9, 0xE240,
    0x1009, 0xE251, 0x4000, 0x11A0, 0x0069, 0xEA00, 0x01E4, 0xE59F,
    0x0000, 0xE151, 0x41E0, 0x059F, 0x2000, 0xE041, 0x0064, 0x0A00,
    0x0008, 0xCA00, 0x0502, 0xE282, 0x0001, 0xE290, 0x41CC, 0x059F,
    0x005F, 0x0A00, 0x11C8, 0xE59F, 0x0001, 0xE090, 0x41C4, 0x059F,
    0x005B, 0x0A00, 0x0059, 0xEA00, 0x01BC, 0xE59F, 0x0001, 0xE090,
    0x41B8, 0x059F, 0x0056, 0x0A00, 0x000F, 0xE350, 0x41B0, 0x059F,
    0x0053, 0x0A00, 0x0051, 0xEA00, 0x0B11, 0xE350, 0x0002, 0x0A00,
    0x004E, 0xE353, 0x0025, 0x0A00, 0x004C, 0xEA00, 0x0011, 0xE353,
    0x0004, 0x1A00, 0x0F41, 0xE352, 0x0002, 0xBA00, 0x0F46, 0xE352,
    0x4180, 0xB59F, 0x0046, 0xBA00, 0x0011, 0xE353, 0x0004, 0x1A00,
    0x0F46, 0xE352, 0x0002, 0xBA00, 0x0F55, 0xE352, 0x4168, 0xB59F,
    0x003F, 0xBA00, 0x0011, 0xE353, 0x0005, 0x1A00, 0x015C, 0xE59F,
    0x0000, 0xE152, 0x0002, 0xBA00, 0x0E19, 0xE352, 0x4150, 0xB59F,
    0x0037, 0xBA00, 0x414C, 0xE59F, 0x0011, 0xE353, 0x0003, 0x1A00,
    0x00DC, 0xE352, 0x0001, 0xBA00, 0x00E5, 0xE352, 0x0030, 0xDA00,
    0x0011, 0xE353, 0x0003, 0x1A00, 0x0064, 0xE352, 0x0001, 0xBA00,
    0x00B3, 0xE352, 0x002A, 0xDA00, 0x411C, 0xE59F, 0x0028, 0xEA00,
    0x0C01, 0xE352, 0x0025, 0xBA00, 0x0110, 0xE59F, 0x0000, 0xE151,
    0x410C, 0x059F, 0x2000, 0xE041, 0x0021, 0x0A00, 0x000A, 0xCA00,
    0x0008, 0xE282, 0x0007, 0xE350, 0xF100, 0x379F, 0x001B, 0xEA00,
    0xAFF0, 0x002B, 0xAFF8, 0x002B, 0xB000, 0x002B, 0xAFE0, 0x002B,
    0xB008, 0x002B, 0xAFE4, 0x002B, 0xB010, 0x002B, 0x20D4, 0xE59F,
    0x0002, 0xE151, 0x40D0, 0x059F, 0x0002, 0xE041, 0x0010, 0x0A00,
    0x0006, 0xCA00, 0x0002, 0xE370, 0x40C0, 0x059F, 0x000C, 0x0A00,
    0x0001, 0xE370, 0x40B8, 0x059F, 0x0009, 0x0A00, 0x0007, 0xEA00,
    0x00B0, 0xE59F, 0x0001, 0xE090, 0x40AC, 0x059F, 0x0004, 0x0A00,
    0x10A8, 0xE59F, 0x0001, 0xE090, 0x40A4, 0x059F, 0x0000, 0x0A00,
    0x4000, 0xE3A0, 0x0005, 0xE1A0, 0x4004, 0xE585, 0x8038, 0xE8BD,
    0x4090, 0xE59F, 0xFFFA, 0xEAFF, 0x408C, 0xE59F, 0xFFF8, 0xEAFF,
    0x4088, 0xE59F, 0xFFF6, 0xEAFF, 0x4084, 0xE59F, 0xFFF4, 0xEAFF,
    0x4080, 0xE59F, 0xFFF2, 0xEAFF, 0x64A3, 0x0001, 0x8035, 0xC8A0,
    0x7F36, 0x0001, 0x2F57, 0x1F5F, 0xD019, 0xC920, 0x6AFA, 0x0001,
    0x7FFE, 0x0001, 0x0001, 0xFF80, 0x6AFB, 0x0001, 0x2FF4, 0x369F,
    0x6AFD, 0x0001, 0x6AFC, 0x0001, 0x6F79, 0x0001, 0x6F7A, 0x0001,
    0x0186, 0x0000, 0x7F3F, 0x0001, 0x6F78, 0x0001, 0x6F7F, 0x0001,
    0x3908, 0xC8A1, 0x6B43, 0x0001, 0x3912, 0xC941, 0x6957, 0x0001,
    0x6379, 0x0001, 0x67C4, 0x0001, 0xC6E6, 0x369E, 0x7FFF, 0x0001,
    0x0017, 0xD000, 0x6447, 0x0001, 0x6440, 0x0001, 0x6441, 0x0001,
    0x6442, 0x0001, 0x6443, 0x0001, 0x6446, 0x0001,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "00155d20": 0x00155D20,
    "002c14f4": 0x002C14F4,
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


def run_case(entry: int, code_base: int, code_bytes: bytes, data_chunks, key: int, rc_155d20: int, val_155d20: int):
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

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["00155d20"]:
            ptr = uc_inst.reg_read(UC_ARM_REG_R0)
            uc_inst.mem_write(ptr, struct.pack("<I", val_155d20))
            call_log.append(("155d20",))
            uc_inst.reg_write(UC_ARM_REG_R0, rc_155d20 & 0xFFFFFFFF)
        elif address == STUBS["002c14f4"]:
            call_log.append(("2c14f4", uc_inst.reg_read(UC_ARM_REG_R0)))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    out_ptr = 0x01900000
    uc.reg_write(UC_ARM_REG_R0, out_ptr)
    uc.reg_write(UC_ARM_REG_R1, key)

    uc.emu_start(entry, halt_addr, count=20000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    out0, out1 = struct.unpack("<II", uc.mem_read(out_ptr, 8))
    return ret == out_ptr, out0, out1, call_log


CASES = [
    (0x0000A005, 0, 0),
    (0x0000B807, 0, 0),
    (0xC8A08035, 0, 0),
    (0xE0A0D0A9, 0, 0),
    (0x0000D064, 0, 0x12345),
    (0x0000D064, 0, 0xD909),
    (0x0000D064, -1, 0x55555),
    (0xC920D019, 0, 0),
    (0xC8A0D018, 0, 0),
    (0xC920D017, 0, 0),
    (0xC960D00C, 0, 0),
    (0xC960D01B, 0, 0),
    (0x0000D001, 0, 0),
    (0x00004504, 0, 0),
    (0x00004518, 0, 0),
    (0x00004586, 0, 0),
    (0x000044DC, 0, 0),
    (0x00004464, 0, 0),
    (0x00004401, 0, 0),
    (0x00013801, 0, 0),
    (0xC8A13900, 0, 0),
    (0xC8A13901, 0, 0),
    (0xC8A13902, 0, 0),
    (0xC8A13903, 0, 0),
    (0xC8A13904, 0, 0),
    (0xC8A13905, 0, 0),
    (0xC8A13906, 0, 0),
    (0xC8A13908, 0, 0),
    (0xC9413910, 0, 0),
    (0xC9413911, 0, 0),
    (0xC9413912, 0, 0),
    (0xC961391A, 0, 0),
    (0xF9613903, 0, 0),
    (0x00000000, 0, 0),
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestEngineFunc002bad80(unittest.TestCase):
    def test_differential(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        entry, _, text, data_chunks = compile_candidate(src)
        for i, (k, rc, val) in enumerate(CASES):
            with self.subTest(case=i, key=hex(k)):
                orig_out = run_case(ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], k, rc, val)
                cand_out = run_case(entry, CAND_BASE, text, data_chunks, k, rc, val)
                self.assertEqual(cand_out, orig_out)

    def test_negative_controls(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        base_src = src.read_text(encoding="utf-8")
        orig_all = [run_case(ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], k, rc, val) for k, rc, val in CASES]

        mutants = [
            ("wrong_a000", "0x169b8u + r2", "0x169b9u + r2"),
            ("wrong_b800", "0x16a1cu + r2", "0x16a1du + r2"),
            ("wrong_d909", "0xd909u", "0xd90au"),
            ("wrong_f7f", "0x16f7fu", "0x16f7eu"),
            ("wrong_default", "0x164a3u", "0x164a4u"),
        ]
        with tempfile.TemporaryDirectory() as td:
            for name, old, new in mutants:
                self.assertIn(old, base_src, f"Missing mutant target {name}")
                mut_path = pathlib.Path(td) / f"{name}.cpp"
                mut_path.write_text(base_src.replace(old, new, 1), encoding="utf-8")
                entry, _, text, data_chunks = compile_candidate(mut_path)
                cand_all = [run_case(entry, CAND_BASE, text, data_chunks, k, rc, val) for k, rc, val in CASES]
                self.assertNotEqual(cand_all, orig_all, f"Mutant {name} was not caught!")


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestEngineFunc002bad80)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
