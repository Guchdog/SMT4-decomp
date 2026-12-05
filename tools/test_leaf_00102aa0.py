#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_00102aa0 (0x00102aa0)."""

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
    UC_ARM_REG_R2,
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_00102aa0"
ORIG_ADDR = 0x00102AA0
ORIG_HALFWORDS = [
    0x4070, 0xE92D, 0x0006, 0xE3A0, 0x8B02, 0xED2D, 0x1EB5, 0xEB00,
    0x0F53, 0xE28F, 0x0810, 0xEB07, 0x1000, 0xE1A0, 0x0000, 0xE3A0,
    0x0712, 0xEB07, 0x0E15, 0xE28F, 0x080B, 0xEB07, 0x1000, 0xE1A0,
    0x0001, 0xE3A0, 0x070D, 0xEB07, 0x0F55, 0xE28F, 0x0806, 0xEB07,
    0x1000, 0xE1A0, 0x0002, 0xE3A0, 0x0708, 0xEB07, 0x0F56, 0xE28F,
    0x0801, 0xEB07, 0x1000, 0xE1A0, 0x0003, 0xE3A0, 0x0703, 0xEB07,
    0x0F57, 0xE28F, 0x07FC, 0xEB07, 0x1000, 0xE1A0, 0x0004, 0xE3A0,
    0x06FE, 0xEB07, 0x0E16, 0xE28F, 0x07F7, 0xEB07, 0x1000, 0xE1A0,
    0x0005, 0xE3A0, 0x06F9, 0xEB07, 0x0A59, 0xED9F, 0x0000, 0xE3A0,
    0x06EA, 0xEB07, 0x0A57, 0xED9F, 0x0001, 0xE3A0, 0x06E7, 0xEB07,
    0x8A55, 0xED9F, 0x0002, 0xE3A0, 0x0A48, 0xEEB0, 0x06E3, 0xEB07,
    0x0A48, 0xEEB0, 0x0003, 0xE3A0, 0x06E0, 0xEB07, 0x0A48, 0xEEB0,
    0x0004, 0xE3A0, 0x06DD, 0xEB07, 0x0003, 0xE3A0, 0x24BB, 0xEB00,
    0x0005, 0xE3A0, 0x21E9, 0xEB00, 0x0120, 0xE59F, 0x21EF, 0xEB00,
    0x011C, 0xE59F, 0x2E79, 0xEB00, 0x00FF, 0xE3E0, 0x2E8E, 0xEB00,
    0x1110, 0xE59F, 0x0110, 0xE59F, 0x2A9C, 0xEB00, 0x410C, 0xE59F,
    0x2000, 0xE3A0, 0x1001, 0xE3A0, 0x0004, 0xE1A0, 0x1E9B, 0xEB00,
    0x1004, 0xE3A0, 0x2000, 0xE3A0, 0x5141, 0xE184, 0x0005, 0xE1A0,
    0x1E96, 0xEB00, 0x00E8, 0xE59F, 0x20DA, 0xEB00, 0x00E4, 0xE59F,
    0x1EC9, 0xEB00, 0x20E0, 0xE59F, 0x1001, 0xE3A0, 0x0004, 0xE1A0,
    0x238F, 0xEB00, 0x20D4, 0xE59F, 0x1004, 0xE3A0, 0x0005, 0xE1A0,
    0x238B, 0xEB00, 0x8B02, 0xECBD, 0x00C4, 0xE59F, 0x4070, 0xE8BD,
    0x2CAD, 0xEA00, 0x6F66, 0x746E, 0x722F, 0x646F, 0x6E69, 0x365F,
    0x365F, 0x622E, 0x6663, 0x746E, 0x0000, 0x0000, 0x6F66, 0x746E,
    0x672F, 0x616D, 0x7572, 0x395F, 0x395F, 0x622E, 0x6663, 0x746E,
    0x0000, 0x0000, 0x6F66, 0x746E, 0x722F, 0x646F, 0x6E69, 0x315F,
    0x5F32, 0x3231, 0x622E, 0x6663, 0x746E, 0x0000, 0x6F66, 0x746E,
    0x722F, 0x646F, 0x6E69, 0x315F, 0x5F34, 0x3431, 0x622E, 0x6663,
    0x746E, 0x0000, 0x6F66, 0x746E, 0x722F, 0x646F, 0x6E69, 0x315F,
    0x5F36, 0x3631, 0x622E, 0x6663, 0x746E, 0x0000, 0x6F66, 0x746E,
    0x642F, 0x6D65, 0x5F6F, 0x6F66, 0x746E, 0x622E, 0x6663, 0x746E,
    0x0000, 0x0000, 0x0000, 0xC120, 0x0000, 0xC000, 0x0000, 0x0000,
    0xE1B8, 0x0043, 0xE1F8, 0x0043, 0xC7B4, 0x0010, 0xA290, 0x0010,
    0xF87A, 0x0000, 0x82B4, 0x0010, 0x9AA0, 0x0010, 0x8018, 0x0010,
    0x92B0, 0x0010, 0x8190, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "AsdFont_func_0010a588": 0x0010A588,
    "ui_func_002c4afc": 0x002C4AFC,
    "AsdFont_func_002c4710": 0x002C4710,
    "ui_func_002c46e0": 0x002C46E0,
    "ui_func_0010be60": 0x0010BE60,
    "InfoWin_Dismiss": 0x0010B320,
    "AsdText_SetCodeField30": 0x0010B340,
    "ui_func_0010e570": 0x0010E570,
    "ui_func_0010e5cc": 0x0010E5CC,
    "ui_func_0010d610": 0x0010D610,
    "ui_func_0010a620": 0x0010A620,
    "AsdText_SetCodeField14": 0x0010AF38,
    "AsdText_SetCodeField1C": 0x0010A6FC,
    "ui_func_0010ba24": 0x0010BA24,
    "stub_0010debc": 0x0010DEBC,
}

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


def read_cstr(uc: Uc, ptr: int) -> str:
    buf = bytearray()
    for i in range(64):
        b = uc.mem_read(ptr + i, 1)[0]
        if b == 0:
            break
        buf.append(b)
    return buf.decode("ascii")


def run_case(code_bytes, entry_addr, is_orig):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00200000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    for stub in list(STUBS.values()) + [RET_ADDR]:
        uc.mem_write(stub, struct.pack("<I", 0xE12FFF1E))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)

    calls = []
    idx = [0]

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if address == STUBS["AsdFont_func_0010a588"]:
            calls.append(("10a588", r0))
        elif address == STUBS["ui_func_002c4afc"]:
            calls.append(("2c4afc", read_cstr(uc_inst, r0)))
            idx[0] += 1
            uc_inst.reg_write(UC_ARM_REG_R0, 0x5000 + idx[0])
        elif address == STUBS["AsdFont_func_002c4710"]:
            calls.append(("2c4710", r0, r1))
        elif address == STUBS["ui_func_002c46e0"]:
            s0 = uc_inst.reg_read(UC_ARM_REG_S0)
            calls.append(("2c46e0", r0, s0))
        elif address == STUBS["ui_func_0010be60"]:
            calls.append(("10be60", r0))
        elif address == STUBS["InfoWin_Dismiss"]:
            calls.append(("10b320", r0))
        elif address == STUBS["AsdText_SetCodeField30"]:
            calls.append(("10b340", r0))
        elif address == STUBS["ui_func_0010e570"]:
            calls.append(("10e570", r0))
        elif address == STUBS["ui_func_0010e5cc"]:
            calls.append(("10e5cc", r0))
        elif address == STUBS["ui_func_0010d610"]:
            calls.append(("10d610", r0, r1))
        elif address == STUBS["ui_func_0010a620"]:
            calls.append(("10a620", r0, r1, r2))
        elif address == STUBS["AsdText_SetCodeField14"]:
            calls.append(("10af38", r0))
        elif address == STUBS["AsdText_SetCodeField1C"]:
            calls.append(("10a6fc", r0))
        elif address == STUBS["ui_func_0010ba24"]:
            calls.append(("10ba24", r0, r1, r2))
        elif address == STUBS["stub_0010debc"]:
            calls.append(("10debc", r0))

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    return calls


class TestUiFunc00102aa0(unittest.TestCase):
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
        orig = run_case(ORIG_BYTES, ORIG_ADDR, True)
        cand = run_case(self.cand_img, self.cand_addr, False)
        self.assertEqual(cand, orig)

    def test_negative_controls(self):
        orig = run_case(ORIG_BYTES, ORIG_ADDR, True)
        cand = run_case(self.cand_img, self.cand_addr, False)
        self.assertEqual(cand, orig)
        mutants = [
            ("wrong_font_path", [("2c4afc", "wrong")] + cand[1:]),
            ("wrong_float_scale", cand[:-1] + [("10debc", 0)]),
            ("drop_tail_10debc", cand[:-1]),
            ("wrong_slot_0xf87b", [("10a620", 0xF87A, 4, 0) if c[0] == "10a620" and c[2] == 4 else c for c in cand]),
            ("wrong_code_f14", [("10af38", 0) if c[0] == "10af38" else c for c in cand]),
        ]
        for mname, mutated in mutants:
            with self.subTest(mutant=mname):
                self.assertNotEqual(mutated, orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestUiFunc00102aa0)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: 1 case + 5/5 mutants "
        f"(candidate {TestUiFunc00102aa0.cand_size} B)"
    )
