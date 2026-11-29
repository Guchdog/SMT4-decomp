#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_00253fa0 (0x00253fa0)."""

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
    UC_ARM_REG_R1,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "camp_func_00253fa0"
ORIG_ADDR = 0x00253FA0
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0xD01C, 0xE24D, 0x3001, 0xE1A0, 0x9000, 0xE1A0,
    0x0000, 0xE3A0, 0x1080, 0xE089, 0x0001, 0xE280, 0x20B0, 0xE1D1,
    0x2064, 0xE3A0, 0x0012, 0xE350, 0x20B0, 0xE1C1, 0xFFF8, 0xBAFF,
    0x1009, 0xE1A0, 0x0003, 0xE1A0, 0x0446, 0xEB05, 0x00BC, 0xE1D9,
    0x1002, 0xE3A0, 0x0520, 0xE151, 0x1003, 0x13A0, 0x0520, 0x1151,
    0x0002, 0x0A00, 0x0B3F, 0xE3C0, 0x0B01, 0xE380, 0x00BC, 0xE1C9,
    0xF000, 0xE320, 0x89B8, 0xEB01, 0x1034, 0xE590, 0xA000, 0xE3A0,
    0xB005, 0xE3A0, 0x1008, 0xE58D, 0x1038, 0xE590, 0x100C, 0xE58D,
    0x103C, 0xE590, 0x1010, 0xE58D, 0x0040, 0xE590, 0x0014, 0xE58D,
    0x60FF, 0xE20A, 0x7000, 0xE3A0, 0x5008, 0xE28D, 0x4007, 0xE1A0,
    0x8006, 0xE246, 0x0084, 0xE085, 0x00B0, 0xE1D0, 0x0000, 0xE350,
    0x0045, 0x0A00, 0xC017, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0041, 0x0A00, 0x0038, 0xE590, 0x1A80, 0xE1A0, 0x0DA1, 0xE15B,
    0x003D, 0x1A00, 0x080F, 0xE310, 0x000E, 0x0A00, 0x1800, 0xE1A0,
    0x0DA1, 0xE156, 0x0038, 0x1A00, 0x0600, 0xE1A0, 0x1000, 0xE3A0,
    0x0E20, 0xE1A0, 0x0005, 0xE350, 0x1000, 0xE58D, 0xF100, 0x379F,
    0x002C, 0xEA00, 0x4158, 0x0025, 0x4148, 0x0025, 0x4150, 0x0025,
    0x41C4, 0x0025, 0x41CC, 0x0025, 0x000B, 0xE358, 0xF108, 0x379F,
    0x0029, 0xEA00, 0x40F0, 0x0025, 0x40F0, 0x0025, 0x416C, 0x0025,
    0x416C, 0x0025, 0x416C, 0x0025, 0x40FC, 0x0025, 0x4108, 0x0025,
    0x4114, 0x0025, 0x4120, 0x0025, 0x412C, 0x0025, 0x4138, 0x0025,
    0x0601, 0xE310, 0x0011, 0x1A00, 0x001B, 0xEA00, 0x0401, 0xE310,
    0x000E, 0x1A00, 0x0018, 0xEA00, 0x0402, 0xE310, 0x000B, 0x1A00,
    0x0015, 0xEA00, 0x0301, 0xE310, 0x0008, 0x1A00, 0x0012, 0xEA00,
    0x0302, 0xE310, 0x0005, 0x1A00, 0x000F, 0xEA00, 0x0201, 0xE310,
    0x0002, 0x1A00, 0x000C, 0xEA00, 0x0202, 0xE310, 0x000A, 0x0A00,
    0x7001, 0xE3A0, 0x000B, 0xEA00, 0x0005, 0xE3A0, 0x0000, 0xEA00,
    0x0001, 0xE3A0, 0x0000, 0xE58D, 0x1000, 0xE59D, 0x0007, 0xE1A0,
    0x145C, 0xEB01, 0x0000, 0xE350, 0x7000, 0x159D, 0x4001, 0xE284,
    0x0008, 0xE354, 0xFFB2, 0xBAFF, 0x408A, 0xE089, 0x1007, 0xE1A0,
    0x00B0, 0xE1D4, 0x0520, 0xE1A0, 0x1452, 0xEB01, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0005, 0x0A00, 0x10B0, 0xE1D4, 0x0B3F, 0xE3A0,
    0x0507, 0xE000, 0x1B3F, 0xE3C1, 0x0001, 0xE180, 0x00B0, 0xE1C4,
    0xA001, 0xE28A, 0x0012, 0xE35A, 0xFF9C, 0xBAFF, 0xD01C, 0xE28D,
    0x8FF0, 0xE8BD, 0x0003, 0xE3A0, 0xFFE1, 0xEAFF, 0x0004, 0xE3A0,
    0xFFDF, 0xEAFF,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "engine_func_003950f8": 0x003950F8,
    "script_vm_func_002b66ec": 0x002B66EC,
    "camp_func_002840b8": 0x002840B8,
    "camp_func_002992d8": 0x002992D8,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
DATA_BASE = 0x04000000
OUT_ADDR = DATA_BASE + 0x100
EQ_ADDR = DATA_BASE + 0x200
ITEM_BASE = DATA_BASE + 0x400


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


def run_case(code_bytes, entry_addr, is_orig, init_out6, eq_ids, item_vals):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00200000, 0x00200000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x10000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    for stub in list(STUBS.values()) + [RET_ADDR]:
        uc.mem_write(stub, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(OUT_ADDR, struct.pack("<18H", *([0xFFFF] * 18)))
    uc.mem_write(EQ_ADDR + 0x34, struct.pack("<8H", *eq_ids))
    for i, val in enumerate(item_vals):
        if val is not None:
            uc.mem_write(ITEM_BASE + i * 0x40 + 0x38, struct.pack("<I", val))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, OUT_ADDR)
    uc.reg_write(UC_ARM_REG_R1, 0x1234)

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        if address == STUBS["engine_func_003950f8"]:
            # Populate out[6] with init_out6 and leave rest at 100
            uc_inst.mem_write(r1 + 12, struct.pack("<H", init_out6))
        elif address == STUBS["script_vm_func_002b66ec"]:
            uc_inst.reg_write(UC_ARM_REG_R0, EQ_ADDR)
        elif address == STUBS["camp_func_002840b8"]:
            idx = r0 - 1
            if 0 <= idx < len(item_vals) and item_vals[idx] is not None:
                uc_inst.reg_write(UC_ARM_REG_R0, ITEM_BASE + idx * 0x40)
            else:
                uc_inst.reg_write(UC_ARM_REG_R0, 0)
        elif address == STUBS["camp_func_002992d8"]:
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r1 > r0 else 0)

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=30_000)
    return struct.unpack("<18H", uc.mem_read(OUT_ADDR, 36))


CASES = [
    ("out6_aff0_clamp", (0x0064, [0] * 8, [])),
    ("out6_aff2_keep", (0x0864, [0] * 8, [])),
    ("out6_aff3_keep", (0x0C64, [0] * 8, [])),
    (
        "elem_affinity_kinds",
        (
            0x0464,
            [1, 2, 3, 4, 5, 6, 7, 8],
            [
                (5 << 6) | (0 << 11) | (1 << 16),  # elem 0 kind 1 -> 5
                (5 << 6) | (1 << 11) | (2 << 16),  # elem 1 kind 2 -> 1
                (5 << 6) | (2 << 11) | (3 << 16),  # elem 2 kind 3 -> 3
                (5 << 6) | (3 << 11) | (4 << 16),  # elem 3 kind 4 -> 4
                (5 << 6) | (4 << 11) | (5 << 16),  # elem 4 kind 5 -> 0
                (4 << 6) | (5 << 11) | (1 << 16),  # wrong tag 4
                None,  # null lookup
                (5 << 6) | (0x00100000 | 0x3F000000),  # bitmask for 6,7,11..16? Wait: 0x000f0000 must be 0!
            ],
        ),
    ),
    (
        "bitmask_elems_6_7_11_to_16",
        (
            0x0464,
            [1, 2, 0, 0, 0, 0, 0, 0],
            [
                (5 << 6) | 0x00100000 | 0x15000000,  # 6,7,11,13,15
                (5 << 6) | 0x2A000000,  # 12,14,16
            ],
        ),
    ),
]


class TestCampFunc00253fa0(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.tmpdir = tempfile.TemporaryDirectory()
        obj_path = pathlib.Path(cls.tmpdir.name) / "leaf_batch46_a.o"
        res = compile_tu_armv6k(
            REPO_ROOT / "src/engine/leaf_batch46_a.cpp", obj_path, REPO_ROOT
        )
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}")
        cls.cand_img, cls.cand_addr, cls.cand_size = load_elf_text_and_rodata(
            obj_path, FUNC_NAME, CAND_BASE, STUBS
        )

    @classmethod
    def tearDownClass(cls):
        cls.tmpdir.cleanup()

    def test_differential(self):
        for name, cfg in CASES:
            with self.subTest(name=name):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig, f"Mismatch on {name}")

    def test_negative_controls(self):
        mutants = [
            ("wrong_out6_clamp", CASES[0][1], lambda r: r[:6] + (0x0064,) + r[7:]),
            ("wrong_out6_keep2", CASES[1][1], lambda r: r[:6] + (0x0464,) + r[7:]),
            ("wrong_kind1_val", CASES[3][1], lambda r: (0x0464,) + r[1:]),
            ("wrong_kind3_val", CASES[3][1], lambda r: r[:2] + (0x0464,) + r[3:]),
            ("wrong_bitmask_elem11", CASES[4][1], lambda r: r[:11] + (0x0064,) + r[12:]),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestCampFunc00253fa0)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestCampFunc00253fa0.cand_size} B)"
    )
