#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_002462a0 (0x002462a0)."""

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

FUNC_NAME = "ui_func_002462a0"
ORIG_ADDR = 0x002462A0
ORIG_HALFWORDS = [
    0x47F0, 0xE92D, 0x4000, 0xE1A0, 0x0003, 0xE242, 0x0007, 0xE350,
    0xD018, 0xE24D, 0x7001, 0xE1A0, 0x6002, 0xE1A0, 0x9003, 0xE1A0,
    0x5000, 0xE3A0, 0xF100, 0x379F, 0x0009, 0xEA00, 0x62E8, 0x0024,
    0x62E8, 0x0024, 0x62F4, 0x0024, 0x62F4, 0x0024, 0x62E8, 0x0024,
    0x62E8, 0x0024, 0x62E8, 0x0024, 0xD018, 0xE28D, 0x0064, 0xE3A0,
    0x87F0, 0xE8BD, 0xF000, 0xE320, 0x3666, 0xEB01, 0x1004, 0xE1A0,
    0xF000, 0xE320, 0xF222, 0xEB00, 0x0006, 0xE357, 0x0007, 0x1357,
    0xA000, 0xE3A0, 0x8000, 0xE1A0, 0x000F, 0x1A00, 0x365D, 0xEB01,
    0x1004, 0xE1A0, 0xF000, 0xE320, 0xF219, 0xEB00, 0x0000, 0xE350,
    0x09FA, 0x11D0, 0x0000, 0x1350, 0x5801, 0xC3A0, 0x3655, 0xEB01,
    0x1004, 0xE1A0, 0xF000, 0xE320, 0xF211, 0xEB00, 0x0000, 0xE350,
    0x09F8, 0x11D0, 0x0000, 0x1350, 0x5802, 0xC385, 0x0011, 0xE357,
    0x001E, 0x0A00, 0x0000, 0xE356, 0x0002, 0x0A00, 0x0001, 0xE356,
    0x001A, 0x1A00, 0x000C, 0xEA00, 0xF000, 0xE320, 0x3645, 0xEB01,
    0x1004, 0xE1A0, 0xF000, 0xE320, 0xF201, 0xEB00, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0011, 0x0A00, 0x09F6, 0xE1D0, 0x0000, 0xE350,
    0x000E, 0xDA00, 0x5802, 0xE385, 0x000C, 0xEA00, 0x0000, 0xE359,
    0x0001, 0xBA00, 0x0011, 0xE359, 0x0008, 0x0A00, 0xF000, 0xE320,
    0x3634, 0xEB01, 0x1004, 0xE1A0, 0xF000, 0xE320, 0xF1F0, 0xEB00,
    0x0000, 0xE350, 0x09F8, 0x11D0, 0x0000, 0x1350, 0xFFF0, 0xCAFF,
    0x100D, 0xE1A0, 0x0007, 0xE1A0, 0xA000, 0xE58D, 0x922A, 0xEBFF,
    0x0000, 0xE59D, 0x1001, 0xE3A0, 0x9007, 0xE1A0, 0x7000, 0xE3A0,
    0x0080, 0xE088, 0x0C01, 0xE280, 0x00F2, 0xE280, 0x00B0, 0xE1D0,
    0x6B3F, 0xE3C0, 0x0520, 0xE151, 0x5801, 0x0385, 0x1004, 0xE3A0,
    0x0520, 0xE151, 0x5701, 0x0385, 0x1003, 0xE3A0, 0x0520, 0xE151,
    0x5802, 0x0385, 0x1002, 0xE3A0, 0x0520, 0xE151, 0x5102, 0x0385,
    0x1005, 0xE3A0, 0x0520, 0xE151, 0x5702, 0x0385, 0x3611, 0xEB01,
    0x1004, 0xE1A0, 0xF000, 0xE320, 0xF1CD, 0xEB00, 0x1004, 0xE28D,
    0xA004, 0xE58D, 0xA008, 0xE58D, 0xA00C, 0xE58D, 0xA010, 0xE58D,
    0xA014, 0xE58D, 0x923E, 0xEBFF, 0x4000, 0xE3A0, 0xA004, 0xE28D,
    0x0084, 0xE08A, 0x00B0, 0xE1D0, 0x0000, 0xE350, 0x0014, 0x0A00,
    0xF708, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320, 0x0010, 0x0A00,
    0x0038, 0xE590, 0x1800, 0xE1A0, 0x0DA1, 0xE159, 0x000C, 0x1A00,
    0x0600, 0xE1A0, 0x0E20, 0xE1A0, 0x0001, 0xE350, 0x7702, 0x0387,
    0x0007, 0x0A00, 0x0002, 0xE350, 0x7801, 0x0387, 0x0004, 0x0A00,
    0x0003, 0xE350, 0x7802, 0x0387, 0x0001, 0x0A00, 0x0004, 0xE350,
    0x7701, 0x0387, 0x4001, 0xE284, 0x0009, 0xE354, 0xFFE3, 0xBAFF,
    0x10C4, 0xE598, 0x0005, 0xE187, 0x0000, 0xE351, 0x0006, 0xDA00,
    0x2000, 0xE59D, 0x0011, 0xE352, 0x0003, 0x0A00, 0x1001, 0xE241,
    0x0002, 0xE151, 0x0501, 0x0380, 0x0822, 0x1380, 0x0702, 0xE310,
    0x0005, 0x0A00, 0x2032, 0xE3A0, 0x1020, 0xE59F, 0x0296, 0xE002,
    0x2291, 0xE0C1, 0x22C1, 0xE1A0, 0x6FC1, 0xE042, 0x0820, 0xE1A0,
    0xD018, 0xE28D, 0x0800, 0xE1A0, 0x0006, 0xE180, 0x87F0, 0xE8BD,
    0x851F, 0x51EB,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "ui_func_00293c98": 0x00293C98,
    "ui_func_00282b94": 0x00282B94,
    "func_0022ac9c": 0x0022AC9C,
    "func_0022ad74": 0x0022AD74,
    "camp_func_002840b8": 0x002840B8,
}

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

    mgr = DATA_BASE + 0x1000
    r8 = DATA_BASE + 0x2000
    idx = cfg.get("idx", 2)

    uc.mem_write(r8 + 0x96, struct.pack("<h", cfg.get("h96", 0)))
    uc.mem_write(r8 + 0x98, struct.pack("<h", cfg.get("h98", 0)))
    uc.mem_write(r8 + 0x9A, struct.pack("<h", cfg.get("h9a", 0)))
    uc.mem_write(r8 + 0xC4, struct.pack("<i", cfg.get("c4", 0)))
    uc.mem_write(r8 + 0x1F2 + idx * 2, struct.pack("<H", cfg.get("val", 100)))

    infos = {}
    for k, (elem, sub) in cfg.get("infos", {}).items():
        addr = DATA_BASE + 0x10000 + k * 0x80
        uc.mem_write(addr + 0x38, struct.pack("<I", ((sub & 0xF) << 16) | ((elem & 0x1F) << 11)))
        infos[k] = addr

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, cfg.get("a0", 1))
    uc.reg_write(UC_ARM_REG_R1, cfg.get("a1", 6))
    uc.reg_write(UC_ARM_REG_R2, cfg.get("a2", 0))
    uc.reg_write(UC_ARM_REG_R3, cfg.get("a3", 0))

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        if address == STUBS["ui_func_00293c98"]:
            uc_inst.reg_write(UC_ARM_REG_R0, mgr)
        elif address == STUBS["ui_func_00282b94"]:
            uc_inst.reg_write(UC_ARM_REG_R0, r8)
        elif address == STUBS["func_0022ac9c"]:
            uc_inst.mem_write(r1, struct.pack("<I", idx))
        elif address == STUBS["func_0022ad74"]:
            ids = (cfg.get("ids", []) + [0] * 10)[:10]
            uc_inst.mem_write(r1, struct.pack("<10H", *ids))
        elif address == STUBS["camp_func_002840b8"]:
            uc_inst.reg_write(UC_ARM_REG_R0, infos.get(r0, 0))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)
    return uc.reg_read(UC_ARM_REG_R0)


CASES = [
    {"a2": 3},
    {"a2": 4},
    {"a2": 7},
    {"a2": 8},
    {"a2": 9},
    {"a1": 6, "a2": 5, "h9a": 1, "h98": 0, "val": (1 << 10) | 80},
    {"a1": 7, "a2": 6, "h9a": 0, "h98": 2, "val": (2 << 10) | 90},
    {"a1": 17, "a2": 0, "h96": 5, "val": (3 << 10) | 100},
    {"a1": 5, "a2": 0, "h96": 5, "val": (4 << 10) | 120},
    {"a1": 5, "a2": 1, "a3": -1, "h98": 3, "val": (5 << 10) | 150},
    {"a1": 5, "a2": 1, "a3": 17, "h98": 3, "val": (0 << 10) | 100},
    {"a1": 5, "a2": 1, "a3": 2, "h98": 3, "ids": [1, 2, 3, 4, 5], "infos": {1: (5, 1), 2: (5, 2), 3: (5, 3), 4: (5, 4), 5: (6, 1)}, "val": 100},
    {"a1": 5, "a2": 2, "idx": 2, "c4": 3, "val": 100},
    {"a1": 5, "a2": 2, "idx": 1, "c4": 3, "val": 100},
    {"a1": 5, "a2": 2, "idx": 17, "c4": 18, "val": 100},
]


class TestUiFunc002462a0(unittest.TestCase):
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
            ("wrong_early_ret", "return 100u;", "return 0u;"),
            ("wrong_h9a_flag", "r5 = 0x10000u;", "r5 = 0x20000u;"),
            ("wrong_a3_17", "a3 != 0x11", "a3 != 0x10"),
            ("wrong_c4_match", "static_cast<u32>(c4 - 1) == idx", "static_cast<u32>(c4) == idx"),
            ("wrong_half", "(r6 * 50u) / 100u;", "r6;"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestUiFunc002462a0)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestUiFunc002462a0.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
