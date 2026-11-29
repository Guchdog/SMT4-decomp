#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_002c8804 (0x002c8804)."""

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
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "script_vm_func_002c8804"
ORIG_ADDR = 0x002C8804
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x8000, 0xE3A0, 0x1200, 0xE59F, 0x01F8, 0xE59F,
    0x21F8, 0xE59F, 0x61F0, 0xE59F, 0x1000, 0xE591, 0x022D, 0xE5D0,
    0x5000, 0xE592, 0x1903, 0xE281, 0x1EC7, 0xE281, 0x0000, 0xE350,
    0x00D1, 0xE1D1, 0x4903, 0xE285, 0x7001, 0xE3A0, 0x4EC7, 0xE284,
    0x0041, 0x0A00, 0x0000, 0xE350, 0x0018, 0x05D6, 0x0000, 0x0350,
    0x0007, 0x1A00, 0x01B8, 0xE59F, 0x0005, 0xE7D0, 0x0000, 0xE350,
    0x0003, 0x1A00, 0x1E23, 0xE286, 0x01A8, 0xE59F, 0x0A03, 0xEC91,
    0x261A, 0xEBFF, 0x0E23, 0xE286, 0x7001, 0xE5C4, 0x7002, 0xE5C4,
    0x0007, 0xE890, 0x300C, 0xE284, 0x0A63, 0xED9F, 0x1A90, 0xEE00,
    0x0007, 0xE883, 0x0A80, 0xEE30, 0x0A04, 0xED84, 0x023C, 0xE596,
    0x0018, 0xE584, 0x0240, 0xE596, 0x0012, 0xE350, 0xF100, 0x379F,
    0x0023, 0xEA00, 0x8948, 0x002C, 0x8948, 0x002C, 0x8900, 0x002C,
    0x890C, 0x002C, 0x8914, 0x002C, 0x8920, 0x002C, 0x8948, 0x002C,
    0x8948, 0x002C, 0x8948, 0x002C, 0x8948, 0x002C, 0x8928, 0x002C,
    0x8930, 0x002C, 0x8928, 0x002C, 0x8930, 0x002C, 0x8938, 0x002C,
    0x8940, 0x002C, 0x8938, 0x002C, 0x8940, 0x002C, 0x0003, 0xE3A0,
    0x001C, 0xE584, 0x0013, 0xEA00, 0x0006, 0xE3A0, 0x0000, 0xEA00,
    0x0007, 0xE3A0, 0x001C, 0xE584, 0x000E, 0xEA00, 0x0008, 0xE3A0,
    0xFFFB, 0xEAFF, 0x701C, 0xE584, 0x000A, 0xEA00, 0x0002, 0xE3A0,
    0xFFF7, 0xEAFF, 0x0004, 0xE3A0, 0xFFF5, 0xEAFF, 0x0005, 0xE3A0,
    0xFFF3, 0xEAFF, 0x801C, 0xE584, 0x0002, 0xEA00, 0x0000, 0xE350,
    0x8001, 0x15C4, 0x7002, 0x15C4, 0x0004, 0xE1A0, 0x2AA5, 0xEBFE,
    0x1038, 0xE596, 0x0B33, 0xE285, 0x0094, 0xE280, 0x0020, 0xE351,
    0x0011, 0x0A00, 0x000C, 0xAA00, 0x0005, 0xE351, 0x0019, 0x1351,
    0x000D, 0x0A00, 0x001A, 0xE351, 0x001F, 0x1351, 0x000A, 0x0A00,
    0x1001, 0xE5D0, 0x0000, 0xE351, 0x0001, 0x0A00, 0x8001, 0xE5C0,
    0x7002, 0xE5C0, 0x41F0, 0xE8BD, 0x2A92, 0xEAFE, 0x0021, 0xE351,
    0x0023, 0x1351, 0x0024, 0x1351, 0xFFF4, 0x1AFF, 0x1018, 0xE5D6,
    0x0000, 0xE351, 0x0003, 0x0A00, 0x1001, 0xE5D0, 0x0000, 0xE351,
    0xFFF3, 0x0AFF, 0xFFF0, 0xEAFF, 0x7001, 0xE5C0, 0x7002, 0xE5C0,
    0x1084, 0xE596, 0x0A0D, 0xED9F, 0x100C, 0xE580, 0x0A22, 0xEDD6,
    0x0A80, 0xEE30, 0x0A04, 0xED80, 0x108C, 0xE596, 0x1014, 0xE580,
    0x10A0, 0xE596, 0x1018, 0xE580, 0xFFE5, 0xEAFF, 0xF91C, 0x0049,
    0x7A78, 0x0044, 0xCCE0, 0x0000, 0x01FF, 0x0100, 0x0000, 0x4348,
    0x0000, 0x4120,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "script_vm_func_002920e4": 0x002920E4,
    "engine_func_002533fc": 0x002533FC,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
G44_PTR = 0x00447A78
G44_ADDR = 0x00450000
G49_ADDR = 0x0049F91C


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
    flag22d,
    e1_1,
    flag18,
    flag_cce0,
    mode,
    v38,
    e2_1,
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

    uc.mem_write(G44_PTR, struct.pack("<I", G44_ADDR))
    uc.mem_write(G44_ADDR + 0xCC70 + 1, struct.pack("<BB", e1_1, 0))
    uc.mem_write(G44_ADDR + 0xCC94 + 1, struct.pack("<BB", e2_1, 0))
    uc.mem_write(G44_ADDR + 0xCCE0, struct.pack("<B", flag_cce0))

    uc.mem_write(G49_ADDR + 0x18, struct.pack("<B", flag18))
    uc.mem_write(G49_ADDR + 0x38, struct.pack("<i", v38))
    uc.mem_write(G49_ADDR + 0x84, struct.pack("<fff", 1.0, 2.5, 3.0))
    uc.mem_write(G49_ADDR + 0xA0, struct.pack("<I", 0xAABBCCDD))
    uc.mem_write(G49_ADDR + 0x22D, struct.pack("<B", flag22d))
    uc.mem_write(G49_ADDR + 0x230, struct.pack("<fffII", 10.0, 20.0, 30.0, 0x11223344, mode))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        if address == STUBS["script_vm_func_002920e4"]:
            s0 = uc_inst.reg_read(UC_ARM_REG_S0)
            s1 = uc_inst.reg_read(UC_ARM_REG_S1)
            s2 = uc_inst.reg_read(UC_ARM_REG_S2)
            calls.append(("2920e4", r0, s0, s1, s2))
        elif address == STUBS["engine_func_002533fc"]:
            calls.append(("2533fc", r0))

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    e1 = uc.mem_read(G44_ADDR + 0xCC70, 0x20)
    e2 = uc.mem_read(G44_ADDR + 0xCC94, 0x20)
    return bytes(e1), bytes(e2), calls


CASES = [
    ("off_e1_0_e2_0", (0, 0, 0, 0, 0, 0, 0)),
    ("off_e1_1_e2_1", (0, 1, 0, 0, 0, 0, 1)),
    ("on_spawn_sfx", (1, 0, 0, 0, 2, 5, 0)),
    ("on_no_sfx_e1_1", (1, 1, 0, 0, 3, 0x19, 1)),
    ("on_no_sfx_flag18", (1, 0, 1, 0, 4, 0x1A, 1)),
    ("on_no_sfx_cce0", (1, 0, 0, 1, 5, 0x1F, 0)),
    ("v38_0x20", (1, 0, 0, 0, 10, 0x20, 0)),
    ("v38_0x21", (1, 0, 0, 0, 11, 0x21, 0)),
    ("v38_0x23", (1, 0, 0, 0, 14, 0x23, 0)),
    ("v38_0x24", (1, 0, 0, 0, 15, 0x24, 0)),
    ("v38_0x22_other", (1, 0, 0, 0, 18, 0x22, 1)),
] + [(f"mode_{m}", (1, 1, 1, 1, m, 0, 0)) for m in range(19)]


class TestScriptVmFunc002c8804(unittest.TestCase):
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
            ("skip_spawn_sfx", CASES[2][1], lambda r: (r[0], r[1], r[2][1:])),
            ("wrong_mode_map", CASES[2][1], lambda r: (r[0][:0x1C] + b"\x00\x00\x00\x00" + r[0][0x20:], r[1], r[2])),
            ("wrong_e1_clear", CASES[1][1], lambda r: (b"\x00\x01" + r[0][2:], r[1], r[2])),
            ("wrong_e2_y_offset", CASES[6][1], lambda r: (r[0], r[1][:0x10] + b"\x00\x00\x00\x00" + r[1][0x14:], r[2])),
            ("skip_tail_2533fc", CASES[0][1], lambda r: (r[0], r[1], r[2][:-1])),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestScriptVmFunc002c8804)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestScriptVmFunc002c8804.cand_size} B)"
    )
