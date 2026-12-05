#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_0029a03c (0x0029a03c)."""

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
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "engine_func_0029a03c"
ORIG_ADDR = 0x0029A03C
ORIG_HALFWORDS = [
    0x47F0, 0xE92D, 0xD008, 0xE24D, 0xA000, 0xE1A0, 0x01F4, 0xE59F,
    0x0000, 0xE590, 0x1033, 0xE5D0, 0x0000, 0xE351, 0x0077, 0x1A00,
    0x1011, 0xE24A, 0x0007, 0xE351, 0xF101, 0x379F, 0x0073, 0xEA00,
    0xA088, 0x0029, 0xA0AC, 0x0029, 0xA0D0, 0x0029, 0xA0F4, 0x0029,
    0xA114, 0x0029, 0xA13C, 0x0029, 0xA164, 0x0029, 0x8B07, 0xE280,
    0x403D, 0xE3A0, 0x50B4, 0xE3A0, 0x8F9F, 0xE288, 0x9FA9, 0xE280,
    0x7192, 0xEB00, 0x60B0, 0xE1D0, 0xF000, 0xE320, 0x0035, 0xEA00,
    0x8B07, 0xE280, 0x40B5, 0xE3A0, 0x5F4B, 0xE3A0, 0x8FDB, 0xE288,
    0x9FC2, 0xE280, 0x7189, 0xEB00, 0x60B2, 0xE1D0, 0xF000, 0xE320,
    0x002C, 0xEA00, 0x4170, 0xE59F, 0x8A02, 0xE280, 0x805C, 0xE288,
    0x5031, 0xE284, 0x9FDB, 0xE280, 0x7180, 0xEB00, 0x60B4, 0xE1D0,
    0xF000, 0xE320, 0x0023, 0xEA00, 0x4150, 0xE59F, 0x5F69, 0xE3A0,
    0x8D83, 0xE280, 0x9E3D, 0xE280, 0x7178, 0xEB00, 0x60B6, 0xE1D0,
    0xF000, 0xE320, 0x001B, 0xEA00, 0x8A02, 0xE280, 0x9B01, 0xE280,
    0x412C, 0xE59F, 0x5F87, 0xE3A0, 0x8E1B, 0xE288, 0x9034, 0xE289,
    0x716E, 0xEB00, 0x60B8, 0xE1D0, 0xF000, 0xE320, 0x0011, 0xEA00,
    0x8A02, 0xE280, 0x9B01, 0xE280, 0x4108, 0xE59F, 0x5FA5, 0xE3A0,
    0x8E2A, 0xE288, 0x9098, 0xE289, 0x7164, 0xEB00, 0x60BA, 0xE1D0,
    0xF000, 0xE320, 0x0007, 0xEA00, 0x8A02, 0xE280, 0x9B01, 0xE280,
    0x40E4, 0xE59F, 0x5FC3, 0xE3A0, 0x8E39, 0xE288, 0x90FC, 0xE289,
    0x715A, 0xEB00, 0x60BC, 0xE1D0, 0x0000, 0xE359, 0x002B, 0x0A00,
    0x0005, 0xE154, 0x7000, 0xE3A0, 0x000A, 0xCA00, 0x0004, 0xE1A0,
    0xD2B5, 0xEBFF, 0x0000, 0xE350, 0xF000, 0xE320, 0x0002, 0x0A00,
    0x0087, 0xE088, 0x7001, 0xE287, 0x40B0, 0xE1C0, 0x4001, 0xE284,
    0x0005, 0xE154, 0xFFF4, 0xDAFF, 0x0001, 0xE3A0, 0x1000, 0xE3A0,
    0x00F0, 0xE1CD, 0x3000, 0xE1A0, 0x2009, 0xE3A0, 0x1007, 0xE1A0,
    0x0009, 0xE1A0, 0x1640, 0xEB00, 0x000A, 0xE1A0, 0xF000, 0xE320,
    0xA3FF, 0xEBFF, 0x1001, 0xE287, 0x0000, 0xE351, 0x0000, 0xE3A0,
    0x1000, 0xC3A0, 0x2001, 0xC287, 0x0005, 0xDA00, 0x30B2, 0xE0D8,
    0x0006, 0xE153, 0x0001, 0x01A0, 0x2001, 0xE252, 0x1001, 0xE281,
    0xFFF9, 0x1AFF, 0x1000, 0xE1A0, 0x0009, 0xE1A0, 0x12F3, 0xEB00,
    0xD008, 0xE28D, 0x0009, 0xE1A0, 0x47F0, 0xE8BD, 0xE60D, 0xEAFF,
    0xD008, 0xE28D, 0x87F0, 0xE8BD, 0xDA90, 0x0043, 0x030D, 0x0000,
    0x012D, 0x0000, 0x01A5, 0x0000, 0x021D, 0x0000, 0x0295, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "script_vm_func_002b66ec": 0x002B66EC,
    "battle_func_0028ec78": 0x0028EC78,
    "camp_func_0029fae8": 0x0029FAE8,
    "camp_func_002831f0": 0x002831F0,
    "camp_func_0029edfc": 0x0029EDFC,
    "script_vm_func_00293a74": 0x00293A74,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
GLOBAL_PTR = 0x0043DA90
BASE_ADDR = 0x00450000
EQUIP_ADDR = 0x00460000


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


def run_case(code_bytes, entry_addr, is_orig, slot, flag33, owned_ids, equip_ids):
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

    uc.mem_write(GLOBAL_PTR, struct.pack("<I", BASE_ADDR))
    uc.mem_write(BASE_ADDR + 0x33, struct.pack("<B", flag33))
    uc.mem_write(EQUIP_ADDR, struct.pack("<7H", *equip_ids))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, slot)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        if address == STUBS["script_vm_func_002b66ec"]:
            calls.append(("2b66ec",))
            uc_inst.reg_write(UC_ARM_REG_R0, EQUIP_ADDR)
        elif address == STUBS["battle_func_0028ec78"]:
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in owned_ids else 0)
        elif address == STUBS["camp_func_0029fae8"]:
            cur_sp = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<II", uc_inst.mem_read(cur_sp, 8))
            calls.append(("29fae8", r0, r1, r2, r3, s0, s1))
        elif address == STUBS["camp_func_002831f0"]:
            calls.append(("2831f0", r0))
        elif address == STUBS["camp_func_0029edfc"]:
            calls.append(("29edfc", r0, r1))
        elif address == STUBS["script_vm_func_00293a74"]:
            calls.append(("293a74", r0))

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=20_000)
    return calls


EQUIPS = (0x40, 0xB7, 0x310, 0x130, 0x1A6, 0x220, 0x299)
OWNED = {0x3E, 0x40, 0xB5, 0xB7, 0x30E, 0x310, 0x12E, 0x130, 0x1A5, 0x1A6, 0x21E, 0x220, 0x295, 0x299}

CASES = [
    ("flag33_nonzero", (0x11, 1, OWNED, EQUIPS)),
    ("slot_oob_low", (0x10, 0, OWNED, EQUIPS)),
    ("slot_oob_high", (0x18, 0, OWNED, EQUIPS)),
    ("slot_0x11_empty", (0x11, 0, set(), EQUIPS)),
    ("slot_0x11_miss_equip", (0x11, 0, {0x3E, 0x41}, EQUIPS)),
] + [(f"slot_{s:#x}", (s, 0, OWNED, EQUIPS)) for s in range(0x11, 0x18)]


class TestEngineFunc0029a03c(unittest.TestCase):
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
            ("wrong_count", CASES[5][1], lambda c: [c[0], ("29fae8",) + (c[1][1], 99) + c[1][3:]] + c[2:]),
            ("wrong_sel_index", CASES[5][1], lambda c: c[:-2] + [("29edfc", c[-2][1], 99), c[-1]]),
            ("wrong_list_ptr", CASES[7][1], lambda c: c[:-1] + [("293a74", c[-1][1] + 4)]),
            ("skip_2831f0", CASES[5][1], lambda c: [x for x in c if x[0] != "2831f0"]),
            ("skip_tail_293a74", CASES[5][1], lambda c: c[:-1]),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestEngineFunc0029a03c)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestEngineFunc0029a03c.cand_size} B)"
    )
