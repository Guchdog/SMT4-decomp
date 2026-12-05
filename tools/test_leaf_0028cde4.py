#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_0028cde4 (0x0028cde4)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "camp_func_0028cde4"
ORIG_ADDR = 0x0028CDE4
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0xD018, 0xE24D, 0x7000, 0xE1A0, 0x4001, 0xE1A0,
    0x5002, 0xE1A0, 0x6000, 0xE3A0, 0x1BA5, 0xEB00, 0x0901, 0xE280,
    0x0E4A, 0xE280, 0x8007, 0xE3A0, 0x0000, 0xE590, 0x0C02, 0xE310,
    0x80B0, 0x11C4, 0x80B0, 0x11C5, 0x0066, 0x1A00, 0x1001, 0xE3A0,
    0x0007, 0xE1A0, 0x2C44, 0xEB00, 0x0001, 0xE280, 0x000D, 0xE350,
    0xF100, 0x379F, 0x005F, 0xEA00, 0xD030, 0x0028, 0xCFE8, 0x0028,
    0xCE70, 0x0028, 0xCF00, 0x0028, 0xCF14, 0x0028, 0xD050, 0x0028,
    0xCFD8, 0x0028, 0xCFE8, 0x0028, 0xCFF8, 0x0028, 0xD030, 0x0028,
    0xD040, 0x0028, 0xD060, 0x0028, 0xD070, 0x0028, 0x0A03, 0xE287,
    0x0F86, 0xE280, 0x6000, 0xE1A0, 0x48F7, 0xEB00, 0x8000, 0xE1A0,
    0x0006, 0xE1A0, 0x48EE, 0xEB00, 0x6A03, 0xE287, 0x0008, 0xE080,
    0x105C, 0xE596, 0x0000, 0xE351, 0x0002, 0x0A00, 0x0000, 0xE350,
    0x000F, 0x0A00, 0x0012, 0xEA00, 0x0000, 0xE350, 0x000C, 0x0A00,
    0x0001, 0xE350, 0x000E, 0x1A00, 0x0E41, 0xE3A0, 0xCF38, 0xEB00,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0009, 0x0A00, 0xA605, 0xEB00,
    0x10B2, 0xE1D0, 0x0000, 0xE351, 0x00B4, 0x11D0, 0x0000, 0x1350,
    0x0003, 0x0A00, 0x0001, 0xE3A0, 0x00B0, 0xE1C4, 0x0068, 0xE596,
    0x002F, 0xEA00, 0x0002, 0xE3A0, 0xFFFA, 0xEAFF, 0x1180, 0xE59F,
    0x0003, 0xE3A0, 0x00B0, 0xE1C4, 0x0007, 0xE791, 0x0028, 0xEA00,
    0x80B0, 0xE1C4, 0x1B5E, 0xEB00, 0x0B11, 0xE280, 0x00A8, 0xE280,
    0x0000, 0xE590, 0x0A01, 0xE310, 0x0009, 0x0A00, 0x0A03, 0xE287,
    0x0FD1, 0xE280, 0x4000, 0xE1A0, 0x48C7, 0xEB00, 0x6000, 0xE1A0,
    0x0004, 0xE1A0, 0x48BE, 0xEB00, 0x0006, 0xE080, 0xF000, 0xE320,
    0x0017, 0xEA00, 0x412C, 0xE59F, 0x7A03, 0xE287, 0x7FD1, 0xE287,
    0x0FB5, 0xE284, 0x42E8, 0xE594, 0x100F, 0xE890, 0x4014, 0xE58D,
    0x4000, 0xE3A0, 0x100F, 0xE88D, 0x002E, 0xE284, 0x1891, 0xEB00,
    0x0000, 0xE350, 0xF000, 0xE320, 0x000C, 0x0A00, 0x0007, 0xE1A0,
    0x48B1, 0xEB00, 0x8000, 0xE1A0, 0x0007, 0xE1A0, 0x48A8, 0xEB00,
    0x0008, 0xE080, 0x0006, 0xE150, 0x6001, 0x1286, 0x0003, 0x1A00,
    0x0104, 0xE79D, 0x00B0, 0xE1C5, 0xD018, 0xE28D, 0x81F0, 0xE8BD,
    0x4001, 0xE284, 0x0006, 0xE354, 0xFFEA, 0xBAFF, 0xD018, 0xE28D,
    0x81F0, 0xE8BD, 0x1006, 0xE3A0, 0x0000, 0xE3A0, 0x10B0, 0xE1C4,
    0xFFF3, 0xEAFF, 0x1001, 0xE3A0, 0x0000, 0xE3A0, 0x10B0, 0xE1C4,
    0xFFEF, 0xEAFF, 0x0008, 0xE3A0, 0x00B0, 0xE1C4, 0x0A03, 0xE287,
    0x0E2E, 0xE280, 0x4000, 0xE1A0, 0x4893, 0xEB00, 0x6000, 0xE1A0,
    0x0004, 0xE1A0, 0x488A, 0xEB00, 0x0006, 0xE080, 0x0080, 0xE087,
    0x0B0D, 0xE280, 0x08B0, 0xE1D0, 0xFFE1, 0xEAFF, 0x1005, 0xE3A0,
    0x0000, 0xE3A0, 0x10B0, 0xE1C4, 0xFFDD, 0xEAFF, 0x1004, 0xE3A0,
    0x0000, 0xE3A0, 0x10B0, 0xE1C4, 0xFFD9, 0xEAFF, 0x100D, 0xE3A0,
    0x0000, 0xE3A0, 0x10B0, 0xE1C4, 0xFFD5, 0xEAFF, 0x1009, 0xE3A0,
    0x0000, 0xE3A0, 0x10B0, 0xE1C4, 0xFFD1, 0xEAFF, 0x100E, 0xE3A0,
    0x0000, 0xE3A0, 0x10B0, 0xE1C4, 0x00B0, 0xE1C5, 0xD018, 0xE28D,
    0x81F0, 0xE8BD, 0x3068, 0x0000, 0x0FE4, 0x0040,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "ui_func_00293c98": 0x00293C98,
    "camp_func_00297f40": 0x00297F40,
    "camp_func_0029f260": 0x0029F260,
    "camp_func_0029f248": 0x0029F248,
    "script_vm_func_002c0ba8": 0x002C0BA8,
    "script_vm_func_002b66ec": 0x002B66EC,
    "battle_func_002931cc": 0x002931CC,
}

RODATA_BASE = 0x00400FE4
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

    a0 = DATA_BASE + 0x1000
    out_a = DATA_BASE + 0x2000
    out_b = DATA_BASE + 0x2010
    mgr = DATA_BASE + 0x10000
    slots_obj = DATA_BASE + 0x20000

    uc.mem_write(out_a, struct.pack("<H", 0xAAAA))
    uc.mem_write(out_b, struct.pack("<H", 0xBBBB))
    uc.mem_write(mgr + 0x44A0, struct.pack("<I", cfg.get("mgr_44a0", 0)))
    uc.mem_write(mgr + 0x44A8, struct.pack("<I", cfg.get("mgr_44a8", 0)))

    uc.mem_write(a0 + 0x305C, struct.pack("<I", cfg.get("f305c", 0)))
    uc.mem_write(a0 + 0x3068, struct.pack("<I", cfg.get("f3068", 0x7777)))
    for i in range(6):
        uc.mem_write(a0 + 0x3480 + i * 2, struct.pack("<H", 0x500 + i))

    uc.mem_write(slots_obj + 2, struct.pack("<HH", cfg.get("slot2", 1), cfg.get("slot4", 1)))
    uc.mem_write(RODATA_BASE + 0x2D4, struct.pack("<6I", 101, 102, 103, 104, 105, 106))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, a0)
    uc.reg_write(UC_ARM_REG_R1, out_a)
    uc.reg_write(UC_ARM_REG_R2, out_b)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        if address == STUBS["ui_func_00293c98"]:
            calls.append(("293c98",))
            uc_inst.reg_write(UC_ARM_REG_R0, mgr)
        elif address == STUBS["camp_func_00297f40"]:
            calls.append(("297f40", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_297f40", 0))
        elif address == STUBS["camp_func_0029f260"]:
            calls.append(("29f260", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_f260", 0))
        elif address == STUBS["camp_func_0029f248"]:
            calls.append(("29f248", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_f248", 0))
        elif address == STUBS["script_vm_func_002c0ba8"]:
            calls.append(("2c0ba8", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_2c0ba8", 1))
        elif address == STUBS["script_vm_func_002b66ec"]:
            calls.append(("2b66ec",))
            uc_inst.reg_write(UC_ARM_REG_R0, slots_obj)
        elif address == STUBS["battle_func_002931cc"]:
            calls.append(("2931cc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_2931cc", 1))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)

    va = struct.unpack_from("<H", uc.mem_read(out_a, 2))[0]
    vb = struct.unpack_from("<H", uc.mem_read(out_b, 2))[0]
    return va, vb, calls


CASES = [
    {"mgr_44a0": 0x200, "ret_297f40": 1},
    {"ret_297f40": 1, "f305c": 1, "ret_f260": 0, "ret_f248": 0, "f3068": 0x1234},
    {"ret_297f40": 1, "f305c": 1, "ret_f260": 1, "ret_f248": 0},
    {"ret_297f40": 1, "f305c": 0, "ret_f260": 1, "ret_f248": 0, "ret_2c0ba8": 0},
    {"ret_297f40": 1, "f305c": 0, "ret_f260": 1, "ret_f248": 0, "ret_2c0ba8": 1, "slot2": 0, "slot4": 1},
    {"ret_297f40": 1, "f305c": 0, "ret_f260": 1, "ret_f248": 0, "ret_2c0ba8": 1, "slot2": 0, "slot4": 0},
    {"ret_297f40": 1, "f305c": 0, "ret_f260": 2, "ret_f248": 0},
    {"ret_297f40": 2, "f3068": 0x4321},
    {"ret_297f40": 3, "mgr_44a8": 0x1000, "ret_f260": 2, "ret_f248": 1},
    {"ret_297f40": 3, "mgr_44a8": 0, "ret_f260": 1, "ret_f248": 1, "ret_2931cc": 1},
    {"ret_297f40": 3, "mgr_44a8": 0, "ret_f260": 1, "ret_f248": 6, "ret_2931cc": 1},
    {"ret_297f40": 4},
    {"ret_297f40": 5},
    {"ret_297f40": 6},
    {"ret_297f40": 7, "ret_f260": 2, "ret_f248": 1},
    {"ret_297f40": 8},
    {"ret_297f40": 9},
    {"ret_297f40": 10},
    {"ret_297f40": 11},
]


class TestCampFunc0028cde4(unittest.TestCase):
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
            ("wrong_200_mask", "mgr + 0x44a0) & 0x200u", "mgr + 0x44a0) & 0x100u"),
            ("wrong_410_arg", "script_vm_func_002c0ba8(0x410u)", "script_vm_func_002c0ba8(0x411u)"),
            ("wrong_1000_mask", "mgr4 + 0x44a8) & 0x1000u", "mgr4 + 0x44a8) & 0x2000u"),
            ("wrong_loop_2e", "battle_func_002931cc(i + 0x2eu)", "battle_func_002931cc(i + 0x2fu)"),
            ("wrong_case11_ret", "*out_a = 0xe;", "*out_a = 0xf;"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestCampFunc0028cde4)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestCampFunc0028cde4.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
