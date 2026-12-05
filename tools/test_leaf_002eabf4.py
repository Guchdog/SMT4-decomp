#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_002eabf4 (0x002eabf4)."""

from __future__ import annotations

import pathlib
import struct
import sys
import tempfile
import unittest

from unicorn import UC_ARCH_ARM, UC_MODE_ARM, UC_PROT_ALL, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "script_vm_func_002eabf4"
ORIG_ADDR = 0x002EABF4
ORIG_HALFWORDS = [
    0x003D, 0xE350, 0xF100, 0x379F, 0x009C, 0xEA00, 0xACF4, 0x002E,
    0xACFC, 0x002E, 0xAD04, 0x002E, 0xADC4, 0x002E, 0xAD0C, 0x002E,
    0xAD14, 0x002E, 0xAD1C, 0x002E, 0xAD80, 0x002E, 0xADB4, 0x002E,
    0xADBC, 0x002E, 0xAE3C, 0x002E, 0xAE4C, 0x002E, 0xADF4, 0x002E,
    0xADF4, 0x002E, 0xAE74, 0x002E, 0xADF4, 0x002E, 0xADF4, 0x002E,
    0xAE74, 0x002E, 0xADC4, 0x002E, 0xADCC, 0x002E, 0xADD4, 0x002E,
    0xADFC, 0x002E, 0xADD4, 0x002E, 0xAE74, 0x002E, 0xADEC, 0x002E,
    0xADDC, 0x002E, 0xADE4, 0x002E, 0xADEC, 0x002E, 0xADEC, 0x002E,
    0xADF4, 0x002E, 0xADFC, 0x002E, 0xAE34, 0x002E, 0xAE04, 0x002E,
    0xAE0C, 0x002E, 0xAE14, 0x002E, 0xAE1C, 0x002E, 0xAE24, 0x002E,
    0xAE2C, 0x002E, 0xAE74, 0x002E, 0xAE74, 0x002E, 0xAE34, 0x002E,
    0xAE74, 0x002E, 0xAE3C, 0x002E, 0xAE44, 0x002E, 0xAE4C, 0x002E,
    0xAE4C, 0x002E, 0xAE54, 0x002E, 0xAE64, 0x002E, 0xAE64, 0x002E,
    0xAE64, 0x002E, 0xAE74, 0x002E, 0xAE74, 0x002E, 0xAE74, 0x002E,
    0xAE64, 0x002E, 0xAE5C, 0x002E, 0xAE64, 0x002E, 0xAE74, 0x002E,
    0xAE74, 0x002E, 0xAE74, 0x002E, 0xAE74, 0x002E, 0xAE6C, 0x002E,
    0x0001, 0xE3A0, 0xFF1E, 0xE12F, 0x0002, 0xE3A0, 0xFF1E, 0xE12F,
    0x0003, 0xE3A0, 0xFF1E, 0xE12F, 0x0006, 0xE3A0, 0xFF1E, 0xE12F,
    0x0009, 0xE3A0, 0xFF1E, 0xE12F, 0x1158, 0xE59F, 0x0000, 0xE591,
    0x0019, 0xE350, 0x001A, 0x1350, 0x0011, 0x0A00, 0x001B, 0xE350,
    0x001C, 0x1350, 0x000E, 0x0A00, 0x001D, 0xE350, 0x001E, 0x1350,
    0x000B, 0x0A00, 0x001F, 0xE350, 0x0020, 0x1350, 0x0008, 0x0A00,
    0x0021, 0xE350, 0x0022, 0x1350, 0x0023, 0x1350, 0x0004, 0x0A00,
    0x0005, 0xE350, 0x0004, 0x0591, 0x0006, 0x0350, 0x000E, 0x13A0,
    0xFFDF, 0x1AFF, 0x000F, 0xE3A0, 0xFF1E, 0xE12F, 0x00F4, 0xE59F,
    0x1000, 0xE590, 0x001A, 0xE351, 0x0006, 0x0A00, 0x0005, 0xE351,
    0x0002, 0x1A00, 0x0004, 0xE590, 0x0006, 0xE350, 0x0001, 0x0A00,
    0x0010, 0xE3A0, 0xFF1E, 0xE12F, 0x0011, 0xE3A0, 0xFF1E, 0xE12F,
    0x0012, 0xE3A0, 0xFF1E, 0xE12F, 0x0013, 0xE3A0, 0xFF1E, 0xE12F,
    0x0004, 0xE3A0, 0xFF1E, 0xE12F, 0x000C, 0xE3A0, 0xFF1E, 0xE12F,
    0x000D, 0xE3A0, 0xFF1E, 0xE12F, 0x0015, 0xE3A0, 0xFF1E, 0xE12F,
    0x0016, 0xE3A0, 0xFF1E, 0xE12F, 0x0014, 0xE3A0, 0xFF1E, 0xE12F,
    0x0020, 0xE3A0, 0xFF1E, 0xE12F, 0x000B, 0xE3A0, 0xFF1E, 0xE12F,
    0x0018, 0xE3A0, 0xFF1E, 0xE12F, 0x0019, 0xE3A0, 0xFF1E, 0xE12F,
    0x000A, 0xE3A0, 0xFF1E, 0xE12F, 0x001B, 0xE3A0, 0xFF1E, 0xE12F,
    0x001A, 0xE3A0, 0xFF1E, 0xE12F, 0x0005, 0xE3A0, 0xFF1E, 0xE12F,
    0x0017, 0xE3A0, 0xFF1E, 0xE12F, 0x0007, 0xE3A0, 0xFF1E, 0xE12F,
    0x0021, 0xE3A0, 0xFF1E, 0xE12F, 0x0008, 0xE3A0, 0xFF1E, 0xE12F,
    0x0022, 0xE3A0, 0xFF1E, 0xE12F, 0x0024, 0xE3A0, 0xFF1E, 0xE12F,
    0x0023, 0xE3A0, 0xFF1E, 0xE12F, 0x0027, 0xE3A0, 0xFF1E, 0xE12F,
    0x0000, 0xE3A0, 0xFF1E, 0xE12F, 0xF91C, 0x0049,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

G_ADDR = 0x0049F91C
CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000


def load_elf_text_and_rodata(
    obj_path: pathlib.Path, func_name: str, base_addr: int, ext_addrs: dict[str, int]
):
    data = obj_path.read_bytes()
    e_shoff, = struct.unpack_from("<I", data, 0x20)
    e_shentsize, e_shnum, _ = struct.unpack_from("<HHH", data, 0x2E)
    sections = [
        struct.unpack_from("<10I", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]

    symtab_idx = next(i for i, sh in enumerate(sections) if sh[1] == 2)
    strtab_off = sections[sections[symtab_idx][6]][4]
    sym_off, sym_size, sym_entsize = (
        sections[symtab_idx][4],
        sections[symtab_idx][5],
        sections[symtab_idx][9],
    )

    def get_sym_name(idx: int) -> str:
        end = data.index(b"\x00", strtab_off + idx)
        return data[strtab_off + idx : end].decode("ascii", errors="replace")

    symbols = []
    for off in range(sym_off, sym_off + sym_size, sym_entsize):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        symbols.append((get_sym_name(st_name), st_value, st_size, st_info, st_shndx))

    sec_addrs = {}
    image = bytearray()
    for i, sh in enumerate(sections):
        sh_type, sh_flags, _, sh_offset, sh_size, _, _, sh_addralign = sh[1:9]
        if (sh_flags & 0x2) and sh_size > 0:
            align = max(4, sh_addralign)
            image.extend(b"\x00" * ((-len(image)) % align))
            sec_addrs[i] = base_addr + len(image)
            if sh_type == 8:
                image.extend(b"\x00" * sh_size)
            else:
                image.extend(data[sh_offset : sh_offset + sh_size])

    target_sym = next(s for s in symbols if s[0] == func_name)
    target_addr = sec_addrs[target_sym[4]] + target_sym[1]
    target_size = target_sym[2]

    for sh in sections:
        if sh[1] != 9:
            continue
        target_sec = sh[7]
        if target_sec not in sec_addrs:
            continue
        rel_off, rel_size, rel_entsize = sh[4], sh[5], sh[9]
        for off in range(rel_off, rel_off + rel_size, rel_entsize):
            r_offset, r_info = struct.unpack_from("<II", data, off)
            r_type = r_info & 0xFF
            sym = symbols[r_info >> 8]
            if sym[4] in sec_addrs:
                S = sec_addrs[sym[4]] + sym[1]
            elif sym[0] in ext_addrs:
                S = ext_addrs[sym[0]]
            else:
                S = 0
            P = sec_addrs[target_sec] + r_offset
            img_off = P - base_addr
            if r_type in (2, 38):
                A, = struct.unpack_from("<I", image, img_off)
                struct.pack_into("<I", image, img_off, (S + A) & 0xFFFFFFFF)
            elif r_type in (28, 29):
                insn, = struct.unpack_from("<I", image, img_off)
                imm24 = insn & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                A = imm24 << 2
                val = ((S + A - P) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", image, img_off, (insn & 0xFF000000) | val)

    return bytes(image), target_addr, target_size


def run_case(code_bytes, entry_addr, is_orig, id_val, g0, g1):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00200000, 0x00300000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    uc.mem_write(RET_ADDR, struct.pack("<I", 0xE12FFF1E))
    uc.mem_write(G_ADDR, struct.pack("<II", g0, g1))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, id_val)

    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)
    return uc.reg_read(UC_ARM_REG_R0)


CASES = (
    [(i, 0, 0) for i in range(63)]
    + [(6, v, 0) for v in (0x18, 0x19, 0x1A, 0x23, 0x24, 5)]
    + [(6, 5, 6), (7, 0x19, 0), (7, 0x1A, 0), (7, 5, 5), (7, 5, 6), (0xFFFFFFFF, 0, 0)]
)


class TestScriptVmFunc002eabf4(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmpdir = tempfile.TemporaryDirectory()
        obj_path = pathlib.Path(cls.tmpdir.name) / "cand.o"
        res = compile_tu_armv6k(
            REPO_ROOT / "src/engine/leaf_batch46_a.cpp", obj_path, REPO_ROOT
        )
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed: {res.stderr}")
        cls.cand_img, cls.cand_entry, cls.cand_size = load_elf_text_and_rodata(
            obj_path, FUNC_NAME, CAND_BASE, {}
        )

    @classmethod
    def tearDownClass(cls):
        cls.tmpdir.cleanup()

    def test_differential(self):
        for i, (id_val, g0, g1) in enumerate(CASES):
            with self.subTest(case=i):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, id_val, g0, g1)
                cand = run_case(self.cand_img, self.cand_entry, False, id_val, g0, g1)
                self.assertEqual(cand, orig)

    def test_negative_controls(self):
        mutants = [
            ("wrong_bound", "id >= 61u", "id >= 60u"),
            ("wrong_id6_range", "g0 <= 0x23u", "g0 <= 0x22u"),
            ("wrong_id6_g1", "g0 == 5u && g[1] == 6u", "g0 == 5u && g[1] == 5u"),
            ("wrong_id7_g0", "g[0] == 0x1au", "g[0] == 0x19u"),
            ("wrong_table_60", "0x27u", "0x26u"),
        ]
        src_text = (REPO_ROOT / "src/engine/leaf_batch46_a.cpp").read_text(
            encoding="utf-8"
        )
        orig_all = [run_case(ORIG_BYTES, ORIG_ADDR, True, *c) for c in CASES]

        with tempfile.TemporaryDirectory() as td:
            td_path = pathlib.Path(td)
            for name, old, new in mutants:
                if name == "wrong_id6_g1":
                    mut_src = src_text.replace(old, new, 1)
                else:
                    self.assertIn(old, src_text, f"Mutant target missing: {name}")
                    mut_src = src_text.replace(old, new, 1)
                mut_cpp = td_path / f"{name}.cpp"
                mut_o = td_path / f"{name}.o"
                mut_cpp.write_text(mut_src, encoding="utf-8")
                res = compile_tu_armv6k(mut_cpp, mut_o, REPO_ROOT)
                self.assertEqual(res.returncode, 0, f"Mutant {name} failed to compile: {res.stderr}")
                m_img, m_entry, _ = load_elf_text_and_rodata(
                    mut_o, FUNC_NAME, CAND_BASE, {}
                )
                m_all = [run_case(m_img, m_entry, False, *c) for c in CASES]
                self.assertNotEqual(
                    m_all, orig_all, f"Mutant {name} was not caught!"
                )


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestScriptVmFunc002eabf4)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestScriptVmFunc002eabf4.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
