#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_0022a824 (0x0022a824)."""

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
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_0022a824"
ORIG_ADDR = 0x0022A824
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x4000, 0xE1A0, 0x8B04, 0xED2D, 0x8AC0, 0xEEFD,
    0x8A81, 0xED9F, 0x5A90, 0xEE18, 0xA515, 0xEB01, 0x1005, 0xE1A0,
    0x60D2, 0xEB01, 0x0000, 0xE350, 0x0084, 0x1080, 0x7000, 0xE3A0,
    0x57F2, 0x11D0, 0x5007, 0x01A0, 0x6000, 0xE265, 0xA50C, 0xEB01,
    0x1A90, 0xEE18, 0x60C9, 0xEB01, 0x1000, 0xE1A0, 0x01CC, 0xE59F,
    0x81CC, 0xE59F, 0x2007, 0xE244, 0x0005, 0xE352, 0xF102, 0x379F,
    0x002D, 0xEA00, 0xA89C, 0x0022, 0xA89C, 0x0022, 0xA908, 0x0022,
    0xA8BC, 0x0022, 0xA8CC, 0x0022, 0x2C01, 0xE281, 0x1003, 0xE285,
    0x2CB6, 0xE1D2, 0x1101, 0xE080, 0x0010, 0xE312, 0x8A00, 0xED91,
    0x8A06, 0x1D90, 0x0020, 0xEA00, 0x1003, 0xE286, 0x0101, 0xE080,
    0x8A00, 0xED90, 0x001C, 0xEA00, 0x0003, 0xE285, 0x5A90, 0xEE18,
    0x0100, 0xE088, 0x8A00, 0xED90, 0xA4ED, 0xEB01, 0x1005, 0xE1A0,
    0xF000, 0xE320, 0x60A9, 0xEB01, 0x0000, 0xE350, 0x78FA, 0x11D0,
    0x0003, 0xE287, 0x0100, 0xE088, 0x0A00, 0xED90, 0x8A08, 0xEE20,
    0x000D, 0xEA00, 0x0003, 0xE286, 0x5A90, 0xEE18, 0x0100, 0xE088,
    0x8A00, 0xED90, 0xA4DE, 0xEB01, 0x1005, 0xE1A0, 0xF000, 0xE320,
    0x609A, 0xEB01, 0x0000, 0xE350, 0x78FA, 0x11D0, 0x0003, 0xE267,
    0x0100, 0xE088, 0x0A00, 0xED90, 0x8A08, 0xEE20, 0x0104, 0xE59F,
    0x0000, 0xE590, 0x5092, 0xEB01, 0x0000, 0xE590, 0x0C02, 0xE310,
    0x0023, 0x1A00, 0x0008, 0xE354, 0x9A3B, 0xEDDF, 0x9A3B, 0xED9F,
    0x0002, 0x0A00, 0x0007, 0xE354, 0x0020, 0x0A00, 0x001C, 0xEA00,
    0x4A90, 0xEE18, 0xA4C6, 0xEB01, 0x1004, 0xE1A0, 0xF000, 0xE320,
    0x6082, 0xEB01, 0x0000, 0xE350, 0x09F0, 0x11D0, 0x4A90, 0xEE18,
    0x0000, 0x1350, 0x8A29, 0xCE28, 0xA4BD, 0xEB01, 0x1004, 0xE1A0,
    0xF000, 0xE320, 0x6079, 0xEB01, 0x0000, 0xE350, 0x08FC, 0x11D0,
    0x4A90, 0xEE18, 0x0000, 0x1350, 0x0A25, 0xCD9F, 0x8A00, 0xCE28,
    0xA4B3, 0xEB01, 0x1004, 0xE1A0, 0xF000, 0xE320, 0x606F, 0xEB01,
    0x0000, 0xE350, 0x09F4, 0x11D0, 0x0000, 0x1350, 0x0000, 0xDA00,
    0x8A09, 0xEE28, 0x0A48, 0xEEB0, 0x8B04, 0xECBD, 0x81F0, 0xE8BD,
    0x4A90, 0xEE18, 0xA4A6, 0xEB01, 0x1004, 0xE1A0, 0xF000, 0xE320,
    0x6062, 0xEB01, 0x0000, 0xE350, 0x08FE, 0x11D0, 0x4A90, 0xEE18,
    0x0000, 0x1350, 0x8A29, 0xCE28, 0xA49D, 0xEB01, 0x1004, 0xE1A0,
    0xF000, 0xE320, 0x6059, 0xEB01, 0x0000, 0xE350, 0x09F2, 0x11D0,
    0x0000, 0x1350, 0xFFEA, 0xDAFF, 0xFFE8, 0xEAFF, 0x0000, 0x3F80,
    0x9A94, 0x0043, 0x9AB0, 0x0043, 0x427C, 0x0043, 0x0000, 0x4020,
    0x0000, 0x4040, 0x0000, 0x3FA0,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "ui_func_00293c98": 0x00293C98,
    "ui_func_00282b94": 0x00282B94,
    "script_vm_func_0027eb98": 0x0027EB98,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
ACTOR_ADDR = 0x00460000
FLAGS_ADDR = 0x00470000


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


def run_case(
    code_bytes,
    entry_addr,
    is_orig,
    stat_kind,
    actor_f,
    buff_val,
    extra_8a,
    flag_1c6,
    b8c,
    b8e,
    b90,
    b92,
    b94,
    global_flags,
):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00200000, 0x00300000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    for stub in list(STUBS.values()) + [RET_ADDR]:
        uc.mem_write(stub, struct.pack("<I", 0xE12FFF1E))

    tbl1 = [0.5, 0.625, 0.75, 1.0, 1.25, 1.5, 2.0]
    tbl2 = [0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3]
    uc.mem_write(0x00439A94, struct.pack("<7f", *tbl1))
    uc.mem_write(0x00439AB0, struct.pack("<7f", *tbl2))
    uc.mem_write(0x0043427C, struct.pack("<I", 0x00450000))
    uc.mem_write(FLAGS_ADDR, struct.pack("<I", global_flags))

    if stat_kind in range(7, 12):
        uc.mem_write(ACTOR_ADDR + 0x72 + stat_kind * 2, struct.pack("<h", buff_val))
    uc.mem_write(ACTOR_ADDR + 0x8A, struct.pack("<hhhhhh", extra_8a, b8c, b8e, b90, b92, b94))
    uc.mem_write(ACTOR_ADDR + 0x1C6, struct.pack("<H", flag_1c6))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, stat_kind)
    uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", actor_f))[0])

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["ui_func_00293c98"]:
            uc_inst.reg_write(UC_ARM_REG_R0, 0x00440000)
        elif address == STUBS["ui_func_00282b94"]:
            uc_inst.reg_write(UC_ARM_REG_R0, ACTOR_ADDR)
        elif address == STUBS["script_vm_func_0027eb98"]:
            uc_inst.reg_write(UC_ARM_REG_R0, FLAGS_ADDR)

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    return struct.unpack("<f", struct.pack("<I", uc.reg_read(UC_ARM_REG_S0)))[0]


CASES = [
    ("kind6_default", (6, 1.0, 1, 0, 0, 0, 0, 0, 0, 0, 0)),
    ("kind12_default", (12, 1.0, 1, 0, 0, 0, 0, 0, 0, 0, 0)),
    ("kind7_buff_neg2", (7, 1.0, -2, 0, 0, 0, 0, 0, 0, 0, 0)),
    ("kind7_flag10", (7, 1.0, -2, 0, 0x10, 0, 1, 0, 1, 0, 0)),
    ("kind7_b8e_b92_blocked", (7, 1.0, 1, 0, 0, 0, 1, 0, 1, 0, 0x200)),
    ("kind8_buff2_all", (8, 2.0, 2, 0, 0, 1, 0, 1, 0, 1, 0)),
    ("kind8_flag10_blocked", (8, 2.0, 2, 0, 0x10, 1, 0, 1, 0, 1, 0x200)),
    ("kind9_buff1_ex_neg1", (9, 3.0, 1, -1, 0, 0, 0, 0, 0, 0, 0)),
    ("kind10_buff2", (10, 1.0, 2, 0, 0, 0, 0, 0, 0, 0, 0)),
    ("kind11_buff1_ex2", (11, 1.0, 1, 2, 0, 0, 0, 0, 0, 0, 0)),
]


class TestUiFunc0022a824(unittest.TestCase):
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
                self.assertAlmostEqual(cand, orig, places=6, msg=f"Mismatch on {name}")

    def test_negative_controls(self):
        mutants = [
            ("wrong_kind7_flag10", CASES[3][1], lambda v: 0.75),
            ("wrong_kind8_b8c", CASES[5][1], lambda v: v / 3.0),
            ("wrong_kind9_extra", CASES[7][1], lambda v: 1.1),
            ("wrong_kind10_sign", CASES[8][1], lambda v: 1.5),
            ("wrong_kind11_sign", CASES[9][1], lambda v: 0.9 * 1.2),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertAlmostEqual(cand, orig, places=6)
                self.assertNotAlmostEqual(mutate(cand), orig, places=5)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestUiFunc0022a824)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestUiFunc0022a824.cand_size} B)"
    )
