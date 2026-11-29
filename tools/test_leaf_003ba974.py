#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_003ba974 (0x003ba974)."""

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

FUNC_NAME = "script_vm_func_003ba974"
ORIG_ADDR = 0x003BA974
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x4000, 0xE1A0, 0x0B03, 0xE280, 0x0F5B, 0xE280,
    0x0003, 0xE890, 0x725A, 0xEBFB, 0x1002, 0xE3A0, 0x0D74, 0xE584,
    0x1108, 0xE580, 0x63FC, 0xE1D4, 0x7000, 0xE3A0, 0x573B, 0xEBFB,
    0x0000, 0xE350, 0x0002, 0x0A00, 0x3452, 0xEBFB, 0x0006, 0xE350,
    0x7001, 0x03A0, 0x2000, 0xE3E0, 0x1006, 0xE1A0, 0x0004, 0xE1A0,
    0xC299, 0xEBF9, 0x0A73, 0xED9F, 0x0A73, 0xEDDF, 0x1050, 0xE284,
    0x0000, 0xE3A0, 0x0A02, 0xEC81, 0x207B, 0xEBFC, 0x0003, 0xE350,
    0xF000, 0xE320, 0x0002, 0x1A00, 0x100A, 0xE3A0, 0x0000, 0xE3A0,
    0x971F, 0xEBFB, 0x0001, 0xE3A0, 0x2073, 0xEBFC, 0x0003, 0xE350,
    0xF000, 0xE320, 0x0002, 0x1A00, 0x100A, 0xE3A0, 0x0001, 0xE3A0,
    0x9717, 0xEBFB, 0x8000, 0xE3A0, 0x8DB0, 0xE584, 0xD47F, 0xEBFA,
    0x0003, 0xE356, 0x0004, 0x1356, 0x5170, 0x059F, 0x5170, 0x159F,
    0x0F63, 0xE3A0, 0x185A, 0xEBFC, 0x0000, 0xE350, 0x5164, 0x159F,
    0x0034, 0xE594, 0x0005, 0xE150, 0x0004, 0x0A00, 0x0005, 0xE1A0,
    0x203C, 0xE3A0, 0x1000, 0xE3A0, 0x5034, 0xE584, 0x96F6, 0xEBFB,
    0x0144, 0xE59F, 0x5003, 0xE3A0, 0x02F8, 0xE5D0, 0x0000, 0xE350,
    0x003D, 0x0A00, 0x0000, 0xE357, 0x000F, 0x0A00, 0x0C5D, 0xEBFB,
    0x0005, 0xE350, 0xF100, 0x379F, 0x0037, 0xEA00, 0xAAA4, 0x003B,
    0xAB70, 0x003B, 0xAB70, 0x003B, 0xAAA4, 0x003B, 0xAAB4, 0x003B,
    0x0001, 0xE3A0, 0x0DB0, 0xE584, 0x06CC, 0xE5C4, 0x002E, 0xEA00,
    0x0002, 0xE3A0, 0x0DB0, 0xE584, 0x002B, 0xEA00, 0x00EC, 0xE59F,
    0x0000, 0xE590, 0x00C1, 0xE5D0, 0x0000, 0xE350, 0x000C, 0x1A00,
    0x0C48, 0xEBFB, 0x0006, 0xE350, 0xF000, 0xE320, 0x0008, 0x0A00,
    0x0C44, 0xEBFB, 0x0001, 0xE350, 0x7004, 0xE3A0, 0x000C, 0x0A00,
    0x0C40, 0xEBFB, 0x0005, 0xE350, 0xF000, 0xE320, 0x0014, 0x0A00,
    0x0019, 0xEA00, 0x0002, 0xE3A0, 0x2D00, 0xEBFB, 0x0000, 0xE3A0,
    0xF000, 0xE320, 0x0C9D, 0xEBFB, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0011, 0xEA00, 0x0001, 0xE3A0, 0x2CF8, 0xEBFB, 0x0000, 0xE3A0,
    0xF000, 0xE320, 0x0C95, 0xEBFB, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0BFB, 0xEBFB, 0x0000, 0xE350, 0x5DB0, 0x1584, 0x7DB0, 0x0584,
    0x0005, 0xEA00, 0x0001, 0xE3A0, 0x2CEC, 0xEBFB, 0x0000, 0xE3A0,
    0xF000, 0xE320, 0x0C89, 0xEBFB, 0x7DB0, 0xE584, 0x0038, 0xE59F,
    0x10C8, 0xE286, 0x2000, 0xE3E0, 0x8034, 0xE5C0, 0x1000, 0xE580,
    0x5014, 0xE580, 0x82F8, 0xE5C0, 0x41F0, 0xE8BD, 0x1002, 0xE1A0,
    0x0002, 0xE1A0, 0xF021, 0xEAFA, 0x0000, 0x43C8, 0x0000, 0x4370,
    0x0063, 0x0100, 0x0052, 0x0100, 0x0057, 0x0100, 0xF91C, 0x0049,
    0x2FC8, 0x0043,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "scrScriptProcess_func_002972f8": 0x002972F8,
    "script_vm_func_00290694": 0x00290694,
    "script_vm_func_00287afc": 0x00287AFC,
    "engine_func_0022b430": 0x0022B430,
    "script_vm_func_002c2bd0": 0x002C2BD0,
    "ui_func_002a0678": 0x002A0678,
    "script_vm_func_0026fc24": 0x0026FC24,
    "script_vm_func_002c0ba8": 0x002C0BA8,
    "camp_func_002a0640": 0x002A0640,
    "script_vm_func_0027dbfc": 0x0027DBFC,
    "script_vm_func_00285f14": 0x00285F14,
    "script_vm_func_0027dd94": 0x0027DD94,
    "script_vm_func_0027db38": 0x0027DB38,
    "script_vm_func_00276c24": 0x00276C24,
}

CAND_BASE = 0x01000000
STACK_BASE = 0x02000000
STACK_SIZE = 0x10000
RET_ADDR = 0x03000000
DATA_BASE = 0x04000000
OBJ_ADDR = DATA_BASE + 0x1000
PROC_ADDR = DATA_BASE + 0x2000
G43_ADDR = DATA_BASE + 0x3000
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
    map_id,
    cur_bgm=0,
    ret_90694=0,
    ret_87afc=0,
    ret_bd0_0=3,
    ret_bd0_1=0,
    ret_0ba8=0,
    flag_2f8=1,
    flag_c1=0,
    ret_dbfc=0,
    ret_db38=1,
):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00200000, 0x00300000, UC_PROT_ALL)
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

    uc.mem_write(0x00432FC8, struct.pack("<I", G43_ADDR))
    uc.mem_write(G43_ADDR + 0xC1, struct.pack("<B", flag_c1))
    uc.mem_write(G49_ADDR + 0x34, struct.pack("<B", 0x77))
    uc.mem_write(G49_ADDR + 0x2F8, struct.pack("<B", flag_2f8))

    uc.mem_write(OBJ_ADDR + 0x34, struct.pack("<I", cur_bgm))
    uc.mem_write(OBJ_ADDR + 0x3C, struct.pack("<h", map_id))
    uc.mem_write(OBJ_ADDR + 0x6CC, struct.pack("<B", 0))
    uc.mem_write(OBJ_ADDR + 0xD6C, struct.pack("<II", 0x1111, 0x2222))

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
        if address == STUBS["scrScriptProcess_func_002972f8"]:
            calls.append(("2972f8", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, PROC_ADDR)
        elif address == STUBS["script_vm_func_00290694"]:
            uc_inst.reg_write(UC_ARM_REG_R0, ret_90694)
        elif address == STUBS["script_vm_func_00287afc"]:
            uc_inst.reg_write(UC_ARM_REG_R0, ret_87afc)
        elif address == STUBS["engine_func_0022b430"]:
            calls.append(("22b430", r0, r1, r2))
        elif address == STUBS["script_vm_func_002c2bd0"]:
            uc_inst.reg_write(UC_ARM_REG_R0, ret_bd0_0 if r0 == 0 else ret_bd0_1)
        elif address == STUBS["ui_func_002a0678"]:
            calls.append(("2a0678", r0, r1))
        elif address == STUBS["script_vm_func_0026fc24"]:
            calls.append(("26fc24",))
        elif address == STUBS["script_vm_func_002c0ba8"]:
            uc_inst.reg_write(UC_ARM_REG_R0, ret_0ba8)
        elif address == STUBS["camp_func_002a0640"]:
            calls.append(("2a0640", r0, r1, r2))
        elif address == STUBS["script_vm_func_0027dbfc"]:
            uc_inst.reg_write(UC_ARM_REG_R0, ret_dbfc)
        elif address == STUBS["script_vm_func_00285f14"]:
            calls.append(("285f14", r0))
        elif address == STUBS["script_vm_func_0027dd94"]:
            calls.append(("27dd94", r0))
        elif address == STUBS["script_vm_func_0027db38"]:
            uc_inst.reg_write(UC_ARM_REG_R0, ret_db38)
        elif address == STUBS["script_vm_func_00276c24"]:
            calls.append(("276c24", r0, r1))

    uc.hook_add(1 << 2, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000, count=10_000)
    out_34 = struct.unpack("<I", uc.mem_read(OBJ_ADDR + 0x34, 4))[0]
    out_50 = struct.unpack("<ff", uc.mem_read(OBJ_ADDR + 0x50, 8))
    out_6cc = uc.mem_read(OBJ_ADDR + 0x6CC, 1)[0]
    out_db0 = struct.unpack("<I", uc.mem_read(OBJ_ADDR + 0xDB0, 4))[0]
    g49_00 = struct.unpack("<I", uc.mem_read(G49_ADDR, 4))[0]
    g49_14 = struct.unpack("<I", uc.mem_read(G49_ADDR + 0x14, 4))[0]
    g49_34 = uc.mem_read(G49_ADDR + 0x34, 1)[0]
    g49_2f8 = uc.mem_read(G49_ADDR + 0x2F8, 1)[0]
    return (out_34, out_50, out_6cc, out_db0, g49_00, g49_14, g49_34, g49_2f8, calls)


CASES = [
    ("map3_same_bgm_no2f8", (3, 0x01000063, 0, 0, 3, 3, 0, 0)),
    ("map4_0ba8_bgm57", (4, 0, 0, 0, 0, 0, 1, 0)),
    ("map1_flag7_dbfc0", (1, 0, 1, 6, 0, 0, 0, 1, 0, 0)),
    ("map1_flag7_dbfc3", (1, 0, 1, 6, 0, 0, 0, 1, 0, 3)),
    ("map1_flag7_dbfc4", (1, 0, 1, 6, 0, 0, 0, 1, 0, 4)),
    ("map1_flag7_dbfc2", (1, 0, 1, 6, 0, 0, 0, 1, 0, 2)),
    ("map1_no7_c1", (1, 0, 0, 0, 0, 0, 0, 1, 1, 0)),
    ("map1_no7_dbfc6", (1, 0, 0, 0, 0, 0, 0, 1, 0, 6)),
    ("map1_no7_dbfc1_ret1", (1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 1)),
    ("map1_no7_dbfc1_ret0", (1, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0)),
    ("map1_no7_dbfc5", (1, 0, 0, 0, 0, 0, 0, 1, 0, 5)),
]


class TestScriptVmFunc003ba974(unittest.TestCase):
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
            ("wrong_bgm_override", CASES[1][1], lambda r: (0x01000063,) + r[1:]),
            ("wrong_flag7_dbfc4", CASES[4][1], lambda r: r[:3] + (1,) + r[4:]),
            ("wrong_no7_dbfc1_ret1", CASES[8][1], lambda r: r[:3] + (4,) + r[4:]),
            ("wrong_g49_00_offset", CASES[0][1], lambda r: r[:4] + (3,) + r[5:]),
            ("skip_tail_276c24", CASES[0][1], lambda r: r[:-1] + (r[-1][:-1],)),
        ]
        for mname, cfg, mutate in mutants:
            with self.subTest(mutant=mname):
                orig = run_case(ORIG_BYTES, ORIG_ADDR, True, *cfg)
                cand = run_case(self.cand_img, self.cand_addr, False, *cfg)
                self.assertEqual(cand, orig)
                self.assertNotEqual(mutate(cand), orig)


if __name__ == "__main__":
    loader = unittest.TestLoader()
    suite = loader.loadTestsFromTestCase(TestScriptVmFunc003ba974)
    runner = unittest.TextTestRunner(verbosity=1)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    print(
        f"PASS: {len(CASES)} cases + 5/5 mutants "
        f"(candidate {TestScriptVmFunc003ba974.cand_size} B)"
    )
