#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_002a8ab0 (0x002a8ab0)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "engine_func_002a8ab0"
ORIG_ADDR = 0x002A8AB0
ORIG_HALFWORDS = [
    0x4010, 0xE92D, 0x000A, 0xE351, 0x4000, 0xE1A0, 0x1024, 0xE580,
    0xF101, 0x379F, 0x0071, 0xEA00, 0x8C90, 0x002A, 0x8AF0, 0x002A,
    0x8B18, 0x002A, 0x8B4C, 0x002A, 0x8B78, 0x002A, 0x8BA0, 0x002A,
    0x8BB8, 0x002A, 0x8C08, 0x002A, 0x8C20, 0x002A, 0x8C5C, 0x002A,
    0x0000, 0xE352, 0x2A10, 0x1E00, 0x0A78, 0x0D9F, 0x0A78, 0xEDDF,
    0x0000, 0xE3A0, 0x0AC0, 0x1EB8, 0x0A1D, 0xED84, 0x0A0A, 0xEDC4,
    0x0030, 0xE5C4, 0x005D, 0xEA00, 0x0000, 0xE352, 0x0A71, 0x0D9F,
    0x003B, 0x1A00, 0x0A1D, 0xED84, 0x0A6F, 0xEDDF, 0x0001, 0xE3A0,
    0x0A0A, 0xEDC4, 0x0030, 0xE5C4, 0x0004, 0xE1A0, 0xFF8D, 0xEBFF,
    0xF000, 0xE320, 0xF000, 0xE320, 0x0050, 0xEA00, 0x0000, 0xE352,
    0x2A10, 0x1E00, 0x0001, 0xE3A0, 0x0A64, 0x0DDF, 0x008D, 0xE5C4,
    0x0AC0, 0x1EF8, 0x0A5E, 0xED9F, 0x0A1D, 0xEDC4, 0x0A0A, 0xED84,
    0x0A22, 0xED84, 0x0045, 0xEA00, 0x0000, 0xE352, 0x2A10, 0x1E00,
    0x0A58, 0x0D9F, 0x0A58, 0xEDDF, 0x1A55, 0xED9F, 0x0AC0, 0x1EB8,
    0x0A1D, 0xED84, 0x0A0A, 0xEDC4, 0x1A22, 0xED84, 0x003B, 0xEA00,
    0x0000, 0xE352, 0x2A10, 0x1E00, 0x0A51, 0x0D9F, 0x0AC0, 0x1EB8,
    0x0A1D, 0xED84, 0x0035, 0xEA00, 0x0000, 0xE352, 0x2A10, 0x1E00,
    0x0A4B, 0x0D9F, 0x0034, 0xE284, 0x0AC0, 0x1EB8, 0x0A1D, 0xED84,
    0x1008, 0xE594, 0xF160, 0xEBFF, 0x0001, 0xE3A0, 0x0A42, 0xED9F,
    0x0030, 0xE5C4, 0x0A17, 0xED84, 0x0A16, 0xED84, 0x0A18, 0xED84,
    0x0A0A, 0xED84, 0x0004, 0xE1A0, 0xFF5E, 0xEBFF, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0021, 0xEA00, 0x0000, 0xE352, 0x0A33, 0x0D9F,
    0xFFC3, 0x0AFF, 0x2A10, 0xEE00, 0x0AC0, 0xEEB8, 0xFFC0, 0xEAFF,
    0x0000, 0xE352, 0x2A10, 0x1E00, 0x0A32, 0x0DDF, 0x0001, 0xE3A0,
    0x0AC0, 0x1EF8, 0x0A2C, 0xED9F, 0x0A1D, 0xEDC4, 0x0030, 0xE5C4,
    0x0A0A, 0xED84, 0x0A0B, 0xED84, 0x0004, 0xE1A0, 0xFF49, 0xEBFF,
    0xF000, 0xE320, 0xF000, 0xE320, 0x000C, 0xEA00, 0x0000, 0xE352,
    0x2A10, 0x1E00, 0x0A23, 0x0D9F, 0x0A1D, 0xEDDF, 0x0001, 0xE3A0,
    0x1A1D, 0xED9F, 0x0AC0, 0x1EB8, 0x0A1D, 0xED84, 0x0A0A, 0xEDC4,
    0x0030, 0xE5C4, 0x1A0B, 0xED84, 0x0004, 0xE1A0, 0xFF39, 0xEBFF,
    0x0030, 0xE5D4, 0x0000, 0xE350, 0x000F, 0x0A00, 0x000C, 0xE594,
    0x0000, 0xE350, 0x000C, 0x1A00, 0x0014, 0xE594, 0x0001, 0xE370,
    0x0009, 0x1A00, 0x0004, 0xE594, 0x0000, 0xE350, 0x0006, 0x0A00,
    0x1001, 0xE3A0, 0x18A8, 0xEB00, 0x10B2, 0xE1D0, 0x0004, 0xE1A0,
    0x4010, 0xE8BD, 0x2000, 0xE3E0, 0x183B, 0xEA00, 0x8010, 0xE8BD,
    0x0000, 0x4080, 0x0000, 0x3F80, 0x0000, 0x4140, 0x0000, 0x0000,
    0x0000, 0x40C0, 0x0000, 0x4120, 0x0000, 0x42F0,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "func_002a8978": 0x002A8978,
    "engine_func_002a515c": 0x002A515C,
    "engine_func_002aef6c": 0x002AEF6C,
    "engine_func_002aedcc": 0x002AEDCC,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
DATA_BASE = 0x04000000
OBJ_ADDR = DATA_BASE + 0x100
ENTRY_ADDR = DATA_BASE + 0x400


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
    kind,
    frames,
    f04=0x1111,
    f0c=0,
    f14=-1,
    init_f30=0,
):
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

    uc.mem_write(OBJ_ADDR, b"\x55" * 0x90)
    uc.mem_write(OBJ_ADDR + 0x04, struct.pack("<IIIi", f04, 0x2222, f0c, f14))
    uc.mem_write(OBJ_ADDR + 0x30, struct.pack("<B", init_f30))
    uc.mem_write(ENTRY_ADDR, struct.pack("<HH", 0x1234, 0x5678))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, OBJ_ADDR)
    uc.reg_write(UC_ARM_REG_R1, kind)
    uc.reg_write(UC_ARM_REG_R2, frames & 0xFFFFFFFF)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if address == STUBS["func_002a8978"]:
            calls.append(("2a8978", r0))
        elif address == STUBS["engine_func_002a515c"]:
            calls.append(("2a515c", r0, r1))
        elif address == STUBS["engine_func_002aef6c"]:
            calls.append(("2aef6c", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, ENTRY_ADDR)
        elif address == STUBS["engine_func_002aedcc"]:
            calls.append(("2aedcc", r0, r1, r2))

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    return bytes(uc.mem_read(OBJ_ADDR, 0x90)), calls


CASES = (
    [(f"k{k}_f0", (k, 0)) for k in range(11)]
    + [(f"k{k}_f30", (k, 30)) for k in range(1, 10)]
    + [
        ("epi_f04_0", (2, 0, 0)),
        ("epi_f0c_1", (2, 0, 0x1111, 1)),
        ("epi_f14_0", (2, 0, 0x1111, 0, 0)),
    ]
)


class TestEngineFunc002a8ab0(unittest.TestCase):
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
            ("wrong_k1_default_frames", CASES[1][1], lambda r: (r[0][:0x74] + b"\x00\x00\x00\x00" + r[0][0x78:], r[1])),
            ("wrong_k3_f8d", CASES[3][1], lambda r: (r[0][:0x8D] + b"\x55" + r[0][0x8E:], r[1])),
            ("wrong_k6_call_2a515c", CASES[6][1], lambda r: (r[0], r[1][1:])),
            ("wrong_k8_default_frames", CASES[8][1], lambda r: (r[0][:0x74] + b"\x00\x00\x00\x00" + r[0][0x78:], r[1])),
            ("skip_epilogue_2aedcc", CASES[2][1], lambda r: (r[0], r[1][:-1])),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestEngineFunc002a8ab0)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestEngineFunc002a8ab0.cand_size} B)"
    )
