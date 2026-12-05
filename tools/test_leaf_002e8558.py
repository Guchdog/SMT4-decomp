#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_002e8558 (0x002e8558)."""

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
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "script_vm_func_002e8558"
ORIG_ADDR = 0x002E8558
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x7000, 0xE1A0, 0x0178, 0xE59F, 0xD088, 0xE24D,
    0x8001, 0xE1A0, 0x5002, 0xE1A0, 0x6000, 0xE590, 0x4000, 0xE3A0,
    0x5E8B, 0xEBFF, 0x1000, 0xE1A0, 0x2006, 0xE247, 0x3001, 0xE3A0,
    0x0000, 0xE3A0, 0x3018, 0xE5C6, 0x0006, 0xE352, 0x7004, 0xE381,
    0x001C, 0xE586, 0xF102, 0x379F, 0x001D, 0xEA00, 0x8668, 0x002E,
    0x85BC, 0x002E, 0x85E4, 0x002E, 0x85E4, 0x002E, 0x8668, 0x002E,
    0x85E4, 0x002E, 0x1080, 0xE28D, 0x0005, 0xE1A0, 0xA138, 0xEBFD,
    0x2080, 0xE28D, 0x1E11, 0xE28F, 0x000D, 0xE1A0, 0x5888, 0xFAFF,
    0x4140, 0xE59F, 0xF000, 0xE320, 0x000D, 0xEA00, 0x1080, 0xE28D,
    0x0005, 0xE1A0, 0xA12E, 0xEBFD, 0x0008, 0xE1A0, 0xF000, 0xE320,
    0x5317, 0xEBFF, 0x1000, 0xE3A0, 0xF000, 0xE320, 0x52E9, 0xEBFF,
    0x2000, 0xE1A0, 0x3080, 0xE28D, 0x1F43, 0xE28F, 0x000D, 0xE1A0,
    0x5877, 0xFAFF, 0x000D, 0xE1A0, 0xABC4, 0xEBFD, 0x1001, 0xE3A0,
    0x0000, 0xE3A0, 0x58EC, 0xEBFE, 0x0000, 0xE354, 0xF000, 0xE320,
    0x000D, 0x0A00, 0xF000, 0xE320, 0x5E55, 0xEBFF, 0x0A3E, 0xED9F,
    0x2000, 0xE1A0, 0x3007, 0xE1A0, 0x0A40, 0xEEF0, 0x1004, 0xE1A0,
    0x0001, 0xE3A0, 0x5DE6, 0xEBFF, 0xD088, 0xE28D, 0x81F0, 0xE8BD,
    0x0018, 0xE5C6, 0xD088, 0xE28D, 0x81F0, 0xE8BD, 0x0000, 0xE355,
    0xFFF8, 0x0AFF, 0x0001, 0xE355, 0x40C0, 0x059F, 0xFFEC, 0x0AFF,
    0x0002, 0xE355, 0x40B8, 0x059F, 0xFFE9, 0x0AFF, 0x0003, 0xE355,
    0x40B0, 0x059F, 0xFFE6, 0x0AFF, 0x0004, 0xE355, 0x40A8, 0x059F,
    0xFFE3, 0x0AFF, 0x0005, 0xE355, 0x40A0, 0x059F, 0xFFE0, 0x0AFF,
    0x000A, 0xE355, 0x4098, 0x059F, 0xFFDD, 0x0AFF, 0x000F, 0xE355,
    0x4090, 0x059F, 0xFFDA, 0x0AFF, 0x0014, 0xE355, 0x4088, 0x059F,
    0x4088, 0x159F, 0xFFD6, 0xEAFF, 0x7A78, 0x0044, 0x7325, 0x4081,
    0x9482, 0x9982, 0x9082, 0x8582, 0x6981, 0x9382, 0x6A81, 0x4081,
    0x8F82, 0x8682, 0x4081, 0x8482, 0x8582, 0x8D82, 0x8F82, 0x8E82,
    0x4081, 0x9282, 0x8582, 0x8D82, 0x8182, 0x8982, 0x8E82, 0x8982,
    0x8E82, 0x8782, 0x4481, 0x0000, 0x1ABF, 0x0006, 0x7325, 0x4681,
    0x4081, 0x7325, 0x4081, 0x7182, 0x8582, 0x8D82, 0x8182, 0x8982,
    0x8E82, 0x8982, 0x8E82, 0x8782, 0x0000, 0x0000, 0xFDF4, 0x3F34,
    0xA8F0, 0x0007, 0xA8F1, 0x0007, 0xA8F2, 0x0007, 0xA8F3, 0x0007,
    0xA8F4, 0x0007, 0xA8F5, 0x0007, 0xA8F6, 0x0007, 0xA8F7, 0x0007,
    0xA8F8, 0x0007,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "script_vm_func_002bffac": 0x002BFFAC,
    "func_00250aac": 0x00250AAC,
    "ui_func_002be7fc": 0x002BE7FC,
    "script_vm_func_002bd25c": 0x002BD25C,
    "script_vm_func_002bd1b0": 0x002BD1B0,
    "engine_func_00253538": 0x00253538,
    "script_vm_func_0027e9e4": 0x0027E9E4,
    "script_vm_func_002bff9c": 0x002BFF9C,
    "script_vm_func_002bfdfc": 0x002BFDFC,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
GLOBAL_PTR = 0x00447A78
STATE_ADDR = 0x00450000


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


def read_cstr(uc: Uc, ptr: int, max_len: int = 80) -> bytes:
    buf = bytearray()
    for i in range(max_len):
        b = uc.mem_read(ptr + i, 1)[0]
        if b == 0:
            break
        buf.append(b)
    return bytes(buf)


def run_case(code_bytes, entry_addr, is_orig, arg0, arg1, arg2):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00200000, 0x00300000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    for name, stub in STUBS.items():
        if name == "ui_func_002be7fc" and is_orig:
            uc.mem_write(stub, struct.pack("<H", 0x4770))
        else:
            uc.mem_write(stub, struct.pack("<I", 0xE12FFF1E))
    uc.mem_write(RET_ADDR, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(GLOBAL_PTR, struct.pack("<I", STATE_ADDR))
    uc.mem_write(STATE_ADDR + 0x18, struct.pack("<B", 0x77))
    uc.mem_write(STATE_ADDR + 0x1C, struct.pack("<I", 0xDEADBEEF))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, arg0)
    uc.reg_write(UC_ARM_REG_R1, arg1)
    uc.reg_write(UC_ARM_REG_R2, arg2)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        if address == STUBS["script_vm_func_002bffac"]:
            calls.append(("2bffac",))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x10)
        elif address == STUBS["func_00250aac"]:
            calls.append(("250aac", r0))
            uc_inst.mem_write(r1, b"99\x00")
        elif address == STUBS["ui_func_002be7fc"]:
            fmt = read_cstr(uc_inst, r1)
            if arg0 == 7:
                calls.append(("2be7fc", fmt, read_cstr(uc_inst, r2)))
            else:
                calls.append(("2be7fc", fmt, read_cstr(uc_inst, r2), read_cstr(uc_inst, r3)))
            uc_inst.mem_write(r0, b"FORMATTED\x00")
        elif address == STUBS["script_vm_func_002bd25c"]:
            calls.append(("2bd25c", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x333)
        elif address == STUBS["script_vm_func_002bd1b0"]:
            calls.append(("2bd1b0", r0, r1))
            uc_inst.mem_write(0x00460000, b"NAME\x00")
            uc_inst.reg_write(UC_ARM_REG_R0, 0x00460000)
        elif address == STUBS["engine_func_00253538"]:
            calls.append(("253538", read_cstr(uc_inst, r0)))
        elif address == STUBS["script_vm_func_0027e9e4"]:
            calls.append(("27e9e4", r0, r1))
        elif address == STUBS["script_vm_func_002bff9c"]:
            calls.append(("2bff9c",))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x22)
        elif address == STUBS["script_vm_func_002bfdfc"]:
            s0 = uc_inst.reg_read(UC_ARM_REG_S0)
            s1 = uc_inst.reg_read(UC_ARM_REG_S1)
            calls.append(("2bfdfc", r0, r1, r2, r3, s0, s1))

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    f18 = uc.mem_read(STATE_ADDR + 0x18, 1)[0]
    f1c = struct.unpack("<I", uc.mem_read(STATE_ADDR + 0x1C, 4))[0]
    return f18, f1c, calls


CASES = [
    ("arg0_6_clear", (6, 5, 1)),
    ("arg0_10_clear", (10, 5, 1)),
    ("arg0_7", (7, 5, 1)),
    ("arg0_8", (8, 5, 1)),
    ("arg0_9", (9, 5, 1)),
    ("arg0_11", (11, 5, 1)),
    ("arg0_0_arg2_0", (0, 5, 0)),
    ("arg0_0_arg2_1", (0, 5, 1)),
    ("arg0_0_arg2_2", (0, 5, 2)),
    ("arg0_0_arg2_3", (0, 5, 3)),
    ("arg0_0_arg2_4", (0, 5, 4)),
    ("arg0_0_arg2_5", (0, 5, 5)),
    ("arg0_0_arg2_10", (0, 5, 10)),
    ("arg0_0_arg2_15", (0, 5, 15)),
    ("arg0_0_arg2_20", (0, 5, 20)),
    ("arg0_0_arg2_99", (0, 5, 99)),
]


class TestScriptVmFunc002e8558(unittest.TestCase):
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
            ("wrong_arg0_6_f18", CASES[0][1], lambda r: (1, r[1], r[2])),
            ("wrong_arg0_7_msg", CASES[2][1], lambda r: (r[0], r[1], r[2][:-1] + [("2bfdfc", 1, 0, 0x22, 0x14, r[2][-1][4], r[2][-1][5])])),
            ("wrong_arg2_10_msg", CASES[12][1], lambda r: (r[0], r[1], r[2][:-1] + [("2bfdfc", 1, 0x7A8F8, 0x22, 0x14, r[2][-1][4], r[2][-1][5])])),
            ("wrong_float_param", CASES[2][1], lambda r: (r[0], r[1], r[2][:-1] + [("2bfdfc", 1, 0x61ABF, 0x22, 0x14, 0x3F800000, 0x3F800000)])),
            ("skip_27e9e4", CASES[6][1], lambda r: (r[0], r[1], r[2][:-1])),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestScriptVmFunc002e8558)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestScriptVmFunc002e8558.cand_size} B)"
    )
