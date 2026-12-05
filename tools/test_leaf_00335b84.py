#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_00335b84 (0x00335b84)."""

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

FUNC_NAME = "script_vm_func_00335b84"
ORIG_ADDR = 0x00335B84
ORIG_HALFWORDS = [
    0x4070, 0xE92D, 0x4000, 0xE1A0, 0x0000, 0xE590, 0x000A, 0xE350,
    0xF100, 0x379F, 0x0049, 0xEA00, 0x5BC4, 0x0033, 0x5BF4, 0x0033,
    0x5C28, 0x0033, 0x5C34, 0x0033, 0x5CA4, 0x0033, 0x5CB0, 0x0033,
    0x5CE0, 0x0033, 0x5CEC, 0x0033, 0x5D80, 0x0033, 0x5D8C, 0x0033,
    0x51CC, 0xE59F, 0x11C4, 0xE59F, 0x0000, 0xE595, 0x962B, 0xEB02,
    0x0001, 0xE3A0, 0x0000, 0xE584, 0x0000, 0xE595, 0x4527, 0xEBFC,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0035, 0x0A00, 0x0005, 0xEA00,
    0x019C, 0xE59F, 0x0000, 0xE590, 0x4520, 0xEBFC, 0x0000, 0xE350,
    0xF000, 0xE320, 0x002E, 0x0A00, 0x0000, 0xE3A0, 0x0008, 0xE584,
    0x1002, 0xE3A0, 0x0004, 0xE1A0, 0x1000, 0xE584, 0x4070, 0xE8BD,
    0xFF72, 0xEAFF, 0x0004, 0xE1A0, 0x4070, 0xE8BD, 0xFF6F, 0xEAFF,
    0x0004, 0xE594, 0x2000, 0xE3A0, 0x100C, 0xE284, 0x0001, 0xE310,
    0x0150, 0x059F, 0x0150, 0x159F, 0x86AC, 0xEBFD, 0x0004, 0xE594,
    0x2000, 0xE3A0, 0x1014, 0xE284, 0x0001, 0xE310, 0x013C, 0x059F,
    0x013C, 0x159F, 0x86A5, 0xEBFD, 0xF000, 0xE320, 0xF000, 0xE320,
    0x2BC6, 0xEBFE, 0x112C, 0xE59F, 0x0001, 0xE040, 0x1000, 0xE5D0,
    0x00FF, 0xE351, 0x1001, 0x3281, 0x1000, 0x35C0, 0x0004, 0xE3A0,
    0x0000, 0xE584, 0x0004, 0xE1A0, 0x4070, 0xE8BD, 0x2592, 0xEAFC,
    0x0004, 0xE1A0, 0x4070, 0xE8BD, 0x258F, 0xEAFC, 0x0018, 0xE594,
    0x25D8, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320, 0x0001, 0x0A00,
    0x0000, 0xE3A0, 0x8070, 0xE8BD, 0x0006, 0xE3A0, 0x0000, 0xE584,
    0x0004, 0xE1A0, 0x4070, 0xE8BD, 0x253B, 0xEAFC, 0x0004, 0xE1A0,
    0x4070, 0xE8BD, 0x2538, 0xEAFC, 0x0010, 0xE594, 0xA0B1, 0xEBF9,
    0x0002, 0xE350, 0x1000, 0x13A0, 0x0001, 0x0A00, 0x0001, 0xE1A0,
    0x8070, 0xE8BD, 0xF000, 0xE320, 0x6FB5, 0xEBFD, 0xF000, 0xE320,
    0xF000, 0xE320, 0x6F4F, 0xEBFD, 0xF000, 0xE320, 0xF000, 0xE320,
    0x77DB, 0xEBFD, 0x1004, 0xE594, 0x0001, 0xE311, 0x000A, 0x1A00,
    0x1074, 0xE59F, 0x1000, 0xE791, 0x0001, 0xE351, 0x0006, 0x0A00,
    0x0008, 0xE3A0, 0x0000, 0xE584, 0x0004, 0xE1A0, 0x245A, 0xEBFC,
    0x1000, 0xE1A0, 0xF000, 0xE320, 0xFFE7, 0xEAFF, 0x0B12, 0xE280,
    0x0F5E, 0xE280, 0x3001, 0xE3A0, 0x2009, 0xE3A0, 0x3000, 0xE580,
    0x1000, 0xE3E0, 0x2000, 0xE584, 0xFFDF, 0xEAFF, 0x0004, 0xE1A0,
    0x4070, 0xE8BD, 0x244C, 0xEAFC, 0x0000, 0xE3E0, 0x8070, 0xE8BD,
    0x0A54, 0x0040, 0x5D18, 0x0043, 0x0A18, 0x0040, 0x0A34, 0x0040,
    0x09D8, 0x0040, 0x09F8, 0x0040, 0xB4D7, 0xFFFD, 0x4978, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "engine_func_003db484": 0x003DB484,
    "script_vm_func_00247084": 0x00247084,
    "script_vm_func_003359f4": 0x003359F4,
    "script_vm_func_00297704": 0x00297704,
    "ui_func_002c0b94": 0x002C0B94,
    "nn_sdk_func_0023f2f0": 0x0023F2F0,
    "battle_func_002bf41c": 0x002BF41C,
    "camp_func_0023f1d0": 0x0023F1D0,
    "script_vm_func_0019dfbc": 0x0019DFBC,
    "script_vm_func_00291be8": 0x00291BE8,
    "script_vm_func_00291a5c": 0x00291A5C,
    "script_vm_func_00293c98": 0x00293C98,
    "engine_func_0023eec0": 0x0023EEC0,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
DATA_BASE = 0x04000000
OBJ_ADDR = DATA_BASE + 0x100
BASE_2C0B94 = DATA_BASE + 0x1000
BASE_293C98 = DATA_BASE + 0x30000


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


def to_s32(v: int) -> int:
    return v - 0x100000000 if (v & 0x80000000) else v


def run_case(
    code_bytes,
    entry_addr,
    is_orig,
    state,
    flags=0,
    ret_247084=1,
    byte_2c0b94=10,
    ret_2bf41c=0,
    ret_19dfbc=2,
    flag_4978=0,
):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00400000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x50000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    for stub in list(STUBS.values()) + [RET_ADDR]:
        uc.mem_write(stub, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(0x00435D18, struct.pack("<I", 0x00450000))
    uc.mem_write(OBJ_ADDR, struct.pack("<IIIIIII", state, flags, 0x99, 0, 0xAAAA, 0, 0xBBBB))
    uc.mem_write(BASE_2C0B94 + 0x24B29, struct.pack("<B", byte_2c0b94))
    uc.mem_write(BASE_293C98 + 0x4978, struct.pack("<I", flag_4978))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, OBJ_ADDR)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if address == STUBS["engine_func_003db484"]:
            calls.append(("3db484", r0, r1))
        elif address == STUBS["script_vm_func_00247084"]:
            calls.append(("247084", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_247084)
        elif address == STUBS["script_vm_func_003359f4"]:
            calls.append(("3359f4", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x111)
        elif address == STUBS["script_vm_func_00297704"]:
            calls.append(("297704", r0, r1, r2))
        elif address == STUBS["ui_func_002c0b94"]:
            calls.append(("2c0b94",))
            uc_inst.reg_write(UC_ARM_REG_R0, BASE_2C0B94)
        elif address == STUBS["nn_sdk_func_0023f2f0"]:
            calls.append(("23f2f0", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x222)
        elif address == STUBS["battle_func_002bf41c"]:
            calls.append(("2bf41c", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_2bf41c)
        elif address == STUBS["camp_func_0023f1d0"]:
            calls.append(("23f1d0", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x333)
        elif address == STUBS["script_vm_func_0019dfbc"]:
            calls.append(("19dfbc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_19dfbc)
        elif address == STUBS["script_vm_func_00291be8"]:
            calls.append(("291be8",))
        elif address == STUBS["script_vm_func_00291a5c"]:
            calls.append(("291a5c",))
        elif address == STUBS["script_vm_func_00293c98"]:
            calls.append(("293c98",))
            uc_inst.reg_write(UC_ARM_REG_R0, BASE_293C98)
        elif address == STUBS["engine_func_0023eec0"]:
            calls.append(("23eec0", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x444)

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    ret = to_s32(uc.reg_read(UC_ARM_REG_R0))
    out0, _, out8 = struct.unpack("<III", uc.mem_read(OBJ_ADDR, 12))
    out_byte = uc.mem_read(BASE_2C0B94 + 0x24B29, 1)[0]
    out_4978 = struct.unpack("<I", uc.mem_read(BASE_293C98 + 0x4978, 4))[0]
    return ret, out0, out8, out_byte, out_4978, calls


CASES = [
    ("st0_wait", (0, 0, 0)),
    ("st0_ready", (0, 0, 1)),
    ("st1_wait", (1, 0, 0)),
    ("st1_ready", (1, 0, 1)),
    ("st2", (2,)),
    ("st3_flag0", (3, 0, 1, 10)),
    ("st3_flag1_sat", (3, 1, 1, 255)),
    ("st4", (4,)),
    ("st5_wait", (5, 0, 1, 10, 1)),
    ("st5_ready", (5, 0, 1, 10, 0)),
    ("st6", (6,)),
    ("st7_wait", (7, 0, 1, 10, 0, 0, 0)),
    ("st7_done_go_8", (7, 0, 1, 10, 0, 2, 0)),
    ("st7_done_flag1", (7, 1, 1, 10, 0, 2, 0)),
    ("st7_done_4978_1", (7, 0, 1, 10, 0, 2, 1)),
    ("st8", (8,)),
    ("st9", (9,)),
    ("st10_oob", (10,)),
]


class TestScriptVmFunc00335b84(unittest.TestCase):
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
            ("wrong_st0_next", CASES[1][1], lambda r: (r[0], 1, r[2], r[3], r[4], r[5])),
            ("wrong_st3_sat", CASES[6][1], lambda r: (r[0], r[1], r[2], 0, r[4], r[5])),
            ("wrong_st7_go_8_ret", CASES[12][1], lambda r: (-1, r[1], r[2], r[3], r[4], r[5])),
            ("wrong_st7_done_4978", CASES[13][1], lambda r: (r[0], r[1], r[2], r[3], 0, r[5])),
            ("wrong_st9_ret", CASES[16][1], lambda r: (0, r[1], r[2], r[3], r[4], r[5])),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestScriptVmFunc00335b84)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestScriptVmFunc00335b84.cand_size} B)"
    )
