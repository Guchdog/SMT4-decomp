#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_00299b9c (0x00299b9c)."""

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

FUNC_NAME = "engine_func_00299b9c"
ORIG_ADDR = 0x00299B9C
ORIG_HALFWORDS = [
    0x12B4, 0xE59F, 0x4070, 0xE92D, 0x0018, 0xE350, 0x4000, 0xE591,
    0xF100, 0x379F, 0x8070, 0xE8BD, 0x9BB0, 0x0029, 0x9BB0, 0x0029,
    0x9BB0, 0x0029, 0x9BB0, 0x0029, 0x9BB0, 0x0029, 0x9BB0, 0x0029,
    0x9BB0, 0x0029, 0x9BB0, 0x0029, 0x9BB0, 0x0029, 0x9C14, 0x0029,
    0x9C3C, 0x0029, 0x9C88, 0x0029, 0x9CB4, 0x0029, 0x9CE0, 0x0029,
    0x9BB0, 0x0029, 0x9BB0, 0x0029, 0x9BB0, 0x0029, 0x9D0C, 0x0029,
    0x9D38, 0x0029, 0x9D64, 0x0029, 0x9D90, 0x0029, 0x9DBC, 0x0029,
    0x9DF0, 0x0029, 0x9E24, 0x0029, 0x0F77, 0xE284, 0x1590, 0xEB00,
    0x5000, 0xE1A0, 0x0F77, 0xE284, 0x1587, 0xEB00, 0x0005, 0xE080,
    0x0180, 0xE084, 0x0E3C, 0xE590, 0x4070, 0xE8BD, 0x0BEB, 0xEA00,
    0x0D09, 0xE284, 0x1586, 0xEB00, 0x5000, 0xE1A0, 0x0D09, 0xE284,
    0x157D, 0xEB00, 0x0005, 0xE080, 0x0080, 0xE084, 0x0C1D, 0xE280,
    0x0BB4, 0xE1D0, 0x0000, 0xE350, 0x0003, 0x0A00, 0xBD18, 0xEBFF,
    0x4070, 0xE8BD, 0xF000, 0xE320, 0x0BDC, 0xEA00, 0x4070, 0xE8BD,
    0x0000, 0xE3A0, 0x11D4, 0xE59F, 0x1520, 0xEA00, 0x00B0, 0xE284,
    0x1573, 0xEB00, 0x5000, 0xE1A0, 0x00B0, 0xE284, 0x156A, 0xEB00,
    0x0005, 0xE080, 0x0080, 0xE084, 0x0B05, 0xE280, 0x07BC, 0xE1D0,
    0x4070, 0xE8BD, 0xE1C6, 0xEAFF, 0x0F45, 0xE284, 0x1568, 0xEB00,
    0x5000, 0xE1A0, 0x0F45, 0xE284, 0x155F, 0xEB00, 0x0005, 0xE080,
    0x0080, 0xE084, 0x0B05, 0xE280, 0x0FB4, 0xE1D0, 0x4070, 0xE8BD,
    0xE1BB, 0xEAFF, 0x0F5E, 0xE284, 0x155D, 0xEB00, 0x5000, 0xE1A0,
    0x0F5E, 0xE284, 0x1554, 0xEB00, 0x0005, 0xE080, 0x0080, 0xE084,
    0x0B07, 0xE280, 0x0CB4, 0xE1D0, 0x4070, 0xE8BD, 0xE1B0, 0xEAFF,
    0x0FA9, 0xE284, 0x1552, 0xEB00, 0x5000, 0xE1A0, 0x0FA9, 0xE284,
    0x1549, 0xEB00, 0x0005, 0xE080, 0x0080, 0xE084, 0x0C1E, 0xE280,
    0x07BC, 0xE1D0, 0x4070, 0xE8BD, 0xE1A5, 0xEAFF, 0x0FC2, 0xE284,
    0x1547, 0xEB00, 0x5000, 0xE1A0, 0x0FC2, 0xE284, 0x153E, 0xEB00,
    0x0005, 0xE080, 0x0080, 0xE084, 0x0C1F, 0xE280, 0x06BC, 0xE1D0,
    0x4070, 0xE8BD, 0xE19A, 0xEAFF, 0x0FDB, 0xE284, 0x153C, 0xEB00,
    0x5000, 0xE1A0, 0x0FDB, 0xE284, 0x1533, 0xEB00, 0x0005, 0xE080,
    0x0080, 0xE084, 0x0A02, 0xE280, 0x05BC, 0xE1D0, 0x4070, 0xE8BD,
    0xE18F, 0xEAFF, 0x0E3D, 0xE284, 0x1531, 0xEB00, 0x5000, 0xE1A0,
    0x0E3D, 0xE284, 0x1528, 0xEB00, 0x0005, 0xE080, 0x0080, 0xE084,
    0x0A02, 0xE280, 0x0CB0, 0xE1D0, 0x4070, 0xE8BD, 0xE184, 0xEAFF,
    0x0B01, 0xE284, 0x0034, 0xE280, 0x5000, 0xE1A0, 0x1524, 0xEB00,
    0x6000, 0xE1A0, 0x0005, 0xE1A0, 0x151B, 0xEB00, 0x0006, 0xE080,
    0x0080, 0xE084, 0x0C21, 0xE280, 0x0BB0, 0xE1D0, 0x4070, 0xE8BD,
    0xE177, 0xEAFF, 0x0B01, 0xE284, 0x0098, 0xE280, 0x5000, 0xE1A0,
    0x1517, 0xEB00, 0x6000, 0xE1A0, 0x0005, 0xE1A0, 0x150E, 0xEB00,
    0x0006, 0xE080, 0x0080, 0xE084, 0x0C22, 0xE280, 0x0AB0, 0xE1D0,
    0x4070, 0xE8BD, 0xE16A, 0xEAFF, 0x0B01, 0xE284, 0x00FC, 0xE280,
    0x5000, 0xE1A0, 0x150A, 0xEB00, 0x6000, 0xE1A0, 0x0005, 0xE1A0,
    0x1501, 0xEB00, 0x0006, 0xE080, 0x0080, 0xE084, 0x0C23, 0xE280,
    0x09B0, 0xE1D0, 0x4070, 0xE8BD, 0xE15D, 0xEAFF, 0xDA90, 0x0043,
    0x32FF, 0x3232,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "camp_func_0029f260": 0x0029F260,
    "camp_func_0029f248": 0x0029F248,
    "camp_func_0029cbec": 0x0029CBEC,
    "camp_func_002890d0": 0x002890D0,
    "camp_func_0029f10c": 0x0029F10C,
    "shop_func_002923d0": 0x002923D0,
}

G_PTR = 0x0043DA90
CAND_BASE = 0x01000000
DATA_BASE = 0x01800000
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
            if sym[0] in ext_addrs:
                S = ext_addrs[sym[0]]
            elif sym[4] in sec_addrs:
                S = sec_addrs[sym[4]] + sym[1]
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


def run_case(code_bytes, entry_addr, is_orig, cfg):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00200000, 0x00300000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    for stub in list(STUBS.values()) + [RET_ADDR]:
        uc.mem_write(stub, struct.pack("<I", 0xE12FFF1E))

    r4 = DATA_BASE + 0x1000
    uc.mem_write(G_PTR, struct.pack("<I", r4))

    idx = cfg.get("idx", 3)
    uc.mem_write(r4 + 0xE3C + idx * 8, struct.pack("<I", 0x9009))
    uc.mem_write(r4 + 0x1DB4 + idx * 2, struct.pack("<H", cfg.get("val10", 0x1010)))

    arr_offs = {
        11: 0x147C,
        12: 0x14F4,
        13: 0x1CC4,
        17: 0x1E7C,
        18: 0x1F6C,
        19: 0x205C,
        20: 0x20C0,
        21: 0x21B0,
        22: 0x22A0,
        23: 0x2390,
    }
    for k, off in arr_offs.items():
        uc.mem_write(r4 + off + idx * 2, struct.pack("<H", 0xA000 + k))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, cfg.get("kind", 0))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        if address == STUBS["camp_func_0029f260"]:
            calls.append(("29f260", r0 - r4))
            uc_inst.reg_write(UC_ARM_REG_R0, 1)
        elif address == STUBS["camp_func_0029f248"]:
            calls.append(("29f248", r0 - r4))
            uc_inst.reg_write(UC_ARM_REG_R0, idx - 1)
        elif address == STUBS["camp_func_0029cbec"]:
            calls.append(("29cbec", r0))
        elif address == STUBS["camp_func_002890d0"]:
            calls.append(("2890d0", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0xABCD0000 | r0)
        elif address == STUBS["camp_func_0029f10c"]:
            calls.append(("29f10c", r0, r1))
        elif address == STUBS["shop_func_002923d0"]:
            calls.append(("2923d0", r0))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)
    return calls


CASES = (
    [{"kind": k} for k in range(25)]
    + [{"kind": 10, "val10": 0}]
)


class TestEngineFunc00299b9c(unittest.TestCase):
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
            obj_path, FUNC_NAME, CAND_BASE, STUBS
        )

    @classmethod
    def tearDownClass(cls):
        cls.tmpdir.cleanup()

    def test_differential(self):
        for i, cfg in enumerate(CASES):
            with self.subTest(case=i):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, cfg)
                cand = run_case(self.cand_img, self.cand_entry, False, cfg)
                self.assertEqual(cand, orig)

    def test_negative_controls(self):
        mutants = [
            ("wrong_case9_stride", "idx * 8u", "idx * 4u"),
            ("wrong_case10_color", "0x323232ffu", "0x111111ffu"),
            ("wrong_case11_off", "{0x0b0u, 0x147cu}", "{0x0b0u, 0x147eu}"),
            ("wrong_case23_off", "{0x4fcu, 0x2390u}", "{0x4fcu, 0x2392u}"),
            ("wrong_bound", "kind >= 24u", "kind >= 23u"),
        ]
        src_text = (REPO_ROOT / "src/engine/leaf_batch46_a.cpp").read_text(
            encoding="utf-8"
        )
        orig_all = [run_case(ORIG_BYTES, ORIG_ADDR, True, c) for c in CASES]

        with tempfile.TemporaryDirectory() as td:
            td_path = pathlib.Path(td)
            for name, old, new in mutants:
                self.assertIn(old, src_text, f"Mutant target missing: {name}")
                mut_src = src_text.replace(old, new, 1)
                mut_cpp = td_path / f"{name}.cpp"
                mut_o = td_path / f"{name}.o"
                mut_cpp.write_text(mut_src, encoding="utf-8")
                res = compile_tu_armv6k(mut_cpp, mut_o, REPO_ROOT)
                self.assertEqual(res.returncode, 0, f"Mutant {name} failed to compile: {res.stderr}")
                m_img, m_entry, _ = load_elf_text_and_rodata(
                    mut_o, FUNC_NAME, CAND_BASE, STUBS
                )
                m_all = [run_case(m_img, m_entry, False, c) for c in CASES]
                self.assertNotEqual(
                    m_all, orig_all, f"Mutant {name} was not caught!"
                )


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestEngineFunc00299b9c)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestEngineFunc00299b9c.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
