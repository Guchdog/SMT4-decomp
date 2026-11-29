#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_003a334c (0x003a334c)."""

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

FUNC_NAME = "script_vm_func_003a334c"
ORIG_ADDR = 0x003A334C
ORIG_HALFWORDS = [
    0x4070, 0xE92D, 0x4000, 0xE1A0, 0x0008, 0xE590, 0x5005, 0xE3A0,
    0x0007, 0xE350, 0xF100, 0x379F, 0x8070, 0xE8BD, 0x3384, 0x003A,
    0x33B8, 0x003A, 0x348C, 0x003A, 0x34B8, 0x003A, 0x3504, 0x003A,
    0x3434, 0x003A, 0x3460, 0x003A, 0x0160, 0xE594, 0x1E19, 0xE28F,
    0xB721, 0xEBFB, 0x2168, 0xE594, 0x1000, 0xE1A0, 0x0002, 0xE1A0,
    0xCF90, 0xEBFB, 0x009E, 0xE3A0, 0xF000, 0xE320, 0x55F2, 0xEBFC,
    0x0001, 0xE3A0, 0x0008, 0xE584, 0x8070, 0xE8BD, 0x0168, 0xE594,
    0xEAFE, 0xEBF7, 0x0002, 0xE350, 0xF000, 0xE320, 0x000B, 0x0A00,
    0x1001, 0xE3A0, 0x0001, 0xE1A0, 0x7915, 0xEBFC, 0x0000, 0xE350,
    0xF000, 0xE320, 0xFFDF, 0x0AFF, 0xEF38, 0xEBFB, 0x0000, 0xE350,
    0xF000, 0xE320, 0xFFDB, 0x0AFF, 0x4070, 0xE8BD, 0x9961, 0xEAFB,
    0xF000, 0xE320, 0xBEA3, 0xEBFB, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0041, 0x0A00, 0xBE9F, 0xEBFB, 0x6000, 0xE1A0, 0xF000, 0xE320,
    0x2DE6, 0xEBFA, 0x0000, 0xE156, 0x0002, 0x93A0, 0x0008, 0x9584,
    0xFFCC, 0x9AFF, 0x0038, 0xEA00, 0x20FF, 0xE3A0, 0x100A, 0xE3A0,
    0x0000, 0xE3A0, 0xE486, 0xEBFB, 0x20FF, 0xE3A0, 0x100A, 0xE3A0,
    0x0001, 0xE3A0, 0xE482, 0xEBFB, 0x0006, 0xE3A0, 0xF000, 0xE320,
    0xFFD3, 0xEAFF, 0xF000, 0xE320, 0x7E4B, 0xEBFB, 0x0000, 0xE350,
    0xF000, 0xE320, 0xFFBB, 0x1AFF, 0x0001, 0xE3A0, 0xE699, 0xEBFB,
    0x0012, 0xE3A0, 0x1000, 0xE3A0, 0x00F4, 0xE1C4, 0x8070, 0xE8BD,
    0x2000, 0xE3A0, 0x1E37, 0xE284, 0x0090, 0xE28F, 0xD099, 0xEBFB,
    0x2000, 0xE3A0, 0x1FDD, 0xE284, 0x0094, 0xE28F, 0xD095, 0xEBFB,
    0x0003, 0xE3A0, 0xF000, 0xE320, 0xFFBD, 0xEAFF, 0x0370, 0xE594,
    0x0000, 0xE350, 0x1374, 0x1594, 0x0000, 0x1351, 0xFFA5, 0x0AFF,
    0xCF89, 0xEBFB, 0x1002, 0xE3A0, 0x0378, 0xE584, 0x1108, 0xE580,
    0x0370, 0xE594, 0x1070, 0xE28F, 0xB6CB, 0xEBFB, 0x2378, 0xE594,
    0x1000, 0xE1A0, 0x0002, 0xE1A0, 0xCF3A, 0xEBFB, 0x0004, 0xE3A0,
    0xF000, 0xE320, 0xFFAA, 0xEAFF, 0x0378, 0xE594, 0xEAAB, 0xEBF7,
    0x0002, 0xE350, 0xF000, 0xE320, 0xFF92, 0x1AFF, 0x5008, 0xE584,
    0x8070, 0xE8BD, 0x6873, 0x706F, 0x655F, 0x6978, 0x0074, 0x0000,
    0x6162, 0x7474, 0x656C, 0x522F, 0x7365, 0x6C75, 0x2E74, 0x6662,
    0x0000, 0x0000, 0x6162, 0x7474, 0x656C, 0x522F, 0x7365, 0x6C75,
    0x4D74, 0x6773, 0x6D2E, 0x6D62, 0x0000, 0x0000, 0x7250, 0x636F,
    0x6843, 0x7261, 0x6E6F, 0x6552, 0x7571, 0x7365, 0x5374, 0x6365,
    0x6E6F, 0x0064,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "script_vm_func_00291018": 0x00291018,
    "script_vm_func_002971e4": 0x002971E4,
    "script_vm_func_002b8b78": 0x002B8B78,
    "script_vm_func_0019dfbc": 0x0019DFBC,
    "camp_func_002c1830": 0x002C1830,
    "camp_func_0029f0cc": 0x0029F0CC,
    "script_vm_func_00289984": 0x00289984,
    "script_vm_func_00292e94": 0x00292E94,
    "script_vm_func_0022ebbc": 0x0022EBBC,
    "script_vm_func_0029c660": 0x0029C660,
    "ui_func_00282d98": 0x00282D98,
    "camp_func_0029cee4": 0x0029CEE4,
    "script_vm_func_00297704": 0x00297704,
    "scrScriptProcess_func_002972f8": 0x002972F8,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
DATA_BASE = 0x04000000
OBJ_ADDR = DATA_BASE + 0x100
PROC_ADDR = DATA_BASE + 0x600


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


def read_cstr(uc: Uc, ptr: int, max_len: int = 64) -> str:
    buf = bytearray()
    for i in range(max_len):
        b = uc.mem_read(ptr + i, 1)[0]
        if b == 0:
            break
        buf.append(b)
    return buf.decode("ascii")


def run_case(
    code_bytes,
    entry_addr,
    is_orig,
    state,
    ret_19dfbc=2,
    ret_2c1830=1,
    ret_29f0cc=1,
    ret_292e94=10,
    ret_22ebbc=20,
    ret_282d98=0,
    f370=0x1111,
    f374=0x2222,
):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00300000, UC_PROT_ALL)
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

    uc.mem_write(OBJ_ADDR + 0x04, struct.pack("<II", 0xAAAA, state))
    uc.mem_write(OBJ_ADDR + 0x160, struct.pack("<I", 0x3333))
    uc.mem_write(OBJ_ADDR + 0x168, struct.pack("<I", 0x4444))
    uc.mem_write(OBJ_ADDR + 0x370, struct.pack("<III", f370, f374, 0x5555))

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
        if address == STUBS["script_vm_func_00291018"]:
            calls.append(("291018", r0, read_cstr(uc_inst, r1)))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x999)
        elif address == STUBS["script_vm_func_002971e4"]:
            calls.append(("2971e4", r0, r1))
        elif address == STUBS["script_vm_func_002b8b78"]:
            calls.append(("2b8b78", r0))
        elif address == STUBS["script_vm_func_0019dfbc"]:
            calls.append(("19dfbc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_19dfbc)
        elif address == STUBS["camp_func_002c1830"]:
            calls.append(("2c1830", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_2c1830)
        elif address == STUBS["camp_func_0029f0cc"]:
            calls.append(("29f0cc",))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_29f0cc)
        elif address == STUBS["script_vm_func_00289984"]:
            calls.append(("289984",))
        elif address == STUBS["script_vm_func_00292e94"]:
            calls.append(("292e94",))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_292e94)
        elif address == STUBS["script_vm_func_0022ebbc"]:
            calls.append(("22ebbc",))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_22ebbc)
        elif address == STUBS["script_vm_func_0029c660"]:
            calls.append(("29c660", r0, r1, r2))
        elif address == STUBS["ui_func_00282d98"]:
            calls.append(("282d98",))
            uc_inst.reg_write(UC_ARM_REG_R0, ret_282d98)
        elif address == STUBS["camp_func_0029cee4"]:
            calls.append(("29cee4", r0))
        elif address == STUBS["script_vm_func_00297704"]:
            calls.append(("297704", read_cstr(uc_inst, r0), r1, r2))
        elif address == STUBS["scrScriptProcess_func_002972f8"]:
            calls.append(("2972f8", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, PROC_ADDR)

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    out4, out8 = struct.unpack("<II", uc.mem_read(OBJ_ADDR + 4, 8))
    out378 = struct.unpack("<I", uc.mem_read(OBJ_ADDR + 0x378, 4))[0]
    p108 = struct.unpack("<I", uc.mem_read(PROC_ADDR + 0x108, 4))[0]
    return out4, out8, out378, p108, calls


CASES = [
    ("st0", (0,)),
    ("st1_done_cost0", (1, 2, 1, 1, 0, 20)),
    ("st1_done_ok", (1, 2, 1, 1, 20, 20)),
    ("st1_done_toomuch", (1, 2, 1, 1, 21, 20)),
    ("st1_wait_c0", (1, 0, 0, 1)),
    ("st1_wait_f0", (1, 0, 1, 0)),
    ("st1_wait_go", (1, 0, 1, 1)),
    ("st2", (2,)),
    ("st3_null0", (3, 2, 1, 1, 10, 20, 0, 0, 0x1111)),
    ("st3_null1", (3, 2, 1, 1, 10, 20, 0, 0x1111, 0)),
    ("st3_ok", (3, 2, 1, 1, 10, 20, 0, 0x1111, 0x2222)),
    ("st4_wait", (4, 0)),
    ("st4_done", (4, 2)),
    ("st5", (5,)),
    ("st6_wait", (6, 2, 1, 1, 10, 20, 1)),
    ("st6_done", (6, 2, 1, 1, 10, 20, 0)),
    ("st7_oob", (7,)),
]


class TestScriptVmFunc003a334c(unittest.TestCase):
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
            ("wrong_st0_next_state", CASES[0][1], lambda r: (r[0], 2, r[2], r[3], r[4])),
            ("wrong_st1_unsigned_cmp", CASES[2][1], lambda r: (r[0], 5, r[2], r[3], r[4])),
            ("wrong_st3_p108", CASES[10][1], lambda r: (r[0], r[1], r[2], 0, r[4])),
            ("wrong_st6_out4", CASES[15][1], lambda r: (0xAAAA, r[1], r[2], r[3], r[4])),
            ("skip_st5_29c660", CASES[13][1], lambda r: (r[0], r[1], r[2], r[3], r[4][1:])),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestScriptVmFunc003a334c)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestScriptVmFunc003a334c.cand_size} B)"
    )
