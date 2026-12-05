#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_001a1bf8 (0x001a1bf8)."""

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
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "script_vm_func_001a1bf8"
ORIG_ADDR = 0x001A1BF8
ORIG_HALFWORDS = [
    0x0260, 0xE59F, 0x4070, 0xE92D, 0xD010, 0xE24D, 0x4004, 0xE590,
    0x0000, 0xE354, 0x0001, 0x03A0, 0x0070, 0x0A00, 0x0050, 0xE594,
    0x0000, 0xE350, 0x1054, 0x1594, 0x0000, 0x1351, 0x0000, 0x03A0,
    0x006A, 0x0A00, 0x2058, 0xE594, 0x0000, 0xE352, 0x0003, 0x1A00,
    0xD5AE, 0xEB03, 0x1002, 0xE3A0, 0x0058, 0xE584, 0x1108, 0xE580,
    0x000C, 0xE594, 0x000B, 0xE350, 0xF100, 0x379F, 0x005B, 0xEA00,
    0x1C84, 0x001A, 0x1DC8, 0x001A, 0x1DC8, 0x001A, 0x1CC4, 0x001A,
    0x1DC8, 0x001A, 0x1DC8, 0x001A, 0x1CDC, 0x001A, 0x1DE0, 0x001A,
    0x1DC8, 0x001A, 0x1DC0, 0x001A, 0x1DA4, 0x001A, 0x51D4, 0xE59F,
    0x0004, 0xE595, 0x0004, 0xE590, 0x0001, 0xE350, 0x000A, 0x1A00,
    0x61C4, 0xE59F, 0x1000, 0xE3A0, 0x0006, 0xE1A0, 0x7AEA, 0xEB00,
    0x3008, 0xE595, 0x2000, 0xE3A0, 0x1006, 0xE3A0, 0x000E, 0xE88D,
    0x2006, 0xE1A0, 0x3000, 0xE3A0, 0x9F57, 0xEB05, 0x1000, 0xE5D4,
    0x0004, 0xE1A0, 0x06B3, 0xEB02, 0x0006, 0xE3A0, 0xF000, 0xE320,
    0x002F, 0xEA00, 0x2044, 0xE594, 0x0000, 0xE352, 0x0012, 0x0A00,
    0x1000, 0xE3A0, 0x0001, 0xE1A0, 0x5004, 0xE28D, 0x1000, 0xE58D,
    0x0005, 0xE885, 0x3001, 0xE1A0, 0x2001, 0xE3A0, 0x1008, 0xE28D,
    0x000C, 0xE28D, 0x897A, 0xEB04, 0x1FA0, 0xE1B0, 0x5000, 0xE1A0,
    0x8DD2, 0x1B04, 0x0144, 0xE59F, 0x0B05, 0xE150, 0x0001, 0x13A0,
    0x0000, 0x03A0, 0x0001, 0xE330, 0x0024, 0x1A00, 0x0004, 0xE1A0,
    0x0458, 0xEB05, 0x511C, 0xE59F, 0x0001, 0xE5D5, 0x0000, 0xE350,
    0x0007, 0x13A0, 0x0012, 0x1A00, 0x000C, 0xE595, 0x0001, 0xE370,
    0x0016, 0x0A00, 0x0001, 0xE3A0, 0x8EF8, 0xEB04, 0x0001, 0xE3A0,
    0xF000, 0xE320, 0x8EE9, 0xEB04, 0x0001, 0xE3A0, 0xF000, 0xE320,
    0x8ED3, 0xEB04, 0x000A, 0xE3A0, 0x000C, 0xE584, 0x0058, 0xE594,
    0x100C, 0xE595, 0xD514, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320,
    0x000A, 0xEA00, 0x000C, 0xE584, 0x0008, 0xEA00, 0x0058, 0xE594,
    0xF083, 0xEBFF, 0x0002, 0xE350, 0xF000, 0xE320, 0x0003, 0x1A00,
    0x0009, 0xE3A0, 0xFFF6, 0xEAFF, 0x0007, 0xE3A0, 0x000C, 0xE584,
    0x0010, 0xE594, 0x0001, 0xE280, 0x0010, 0xE584, 0x0000, 0xE3A0,
    0xD010, 0xE28D, 0x8070, 0xE8BD, 0x5078, 0xE59F, 0x0004, 0xE595,
    0x0004, 0xE590, 0x0001, 0xE350, 0x878A, 0x0BFD, 0x4004, 0xE595,
    0x0058, 0xE594, 0x0000, 0xE350, 0x0002, 0x0A00, 0x15D4, 0xEB04,
    0x0000, 0xE3A0, 0x0058, 0xE584, 0x0050, 0xE594, 0x0000, 0xE350,
    0x0002, 0x0A00, 0x894F, 0xEB04, 0x0000, 0xE3A0, 0x0050, 0xE584,
    0x0054, 0xE594, 0x0000, 0xE350, 0x0002, 0x0A00, 0x8949, 0xEB04,
    0x0000, 0xE3A0, 0x0054, 0xE584, 0x0004, 0xE595, 0x0000, 0xE350,
    0x8944, 0x1B04, 0x0000, 0xE3A0, 0x0004, 0xE585, 0xD010, 0xE28D,
    0x0001, 0xE3A0, 0x8070, 0xE8BD, 0xE310, 0x0043, 0xF2AE, 0x000F,
    0x0000, 0xFF80,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "scrScriptProcess_func_002972f8": 0x002972F8,
    "script_vm_func_001c0854": 0x001C0854,
    "script_vm_func_00309a24": 0x00309A24,
    "SaveLoad_Thread_func_002237a0": 0x002237A0,
    "engine_func_002c42fc": 0x002C42FC,
    "engine_func_002c5468": 0x002C5468,
    "engine_func_002e2ea0": 0x002E2EA0,
    "ui_func_002c5948": 0x002C5948,
    "camp_func_002c5918": 0x002C5918,
    "script_vm_func_002c58cc": 0x002C58CC,
    "script_vm_func_002971e4": 0x002971E4,
    "script_vm_func_0019dfbc": 0x0019DFBC,
    "script_vm_func_00103c20": 0x00103C20,
    "script_vm_func_002a755c": 0x002A755C,
    "engine_func_002c4360": 0x002C4360,
}

G_STATE = 0x0043E310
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


def run_case(code_bytes, entry_addr, is_orig, cfg):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00400000, UC_PROT_ALL)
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

    r4 = DATA_BASE + 0x1000
    proc_new = DATA_BASE + 0x2000
    proc_existing = DATA_BASE + 0x3000

    uc.mem_write(G_STATE + 0x1, bytes([cfg.get("g1", 0)]))
    uc.mem_write(G_STATE + 0x4, struct.pack("<I", r4 if cfg.get("has_r4", True) else 0))
    uc.mem_write(G_STATE + 0x8, struct.pack("<I", 0xCAFE0008))
    uc.mem_write(G_STATE + 0xC, struct.pack("<i", cfg.get("gc", 3)))

    uc.mem_write(r4 + 0x0, bytes([0x55]))
    uc.mem_write(r4 + 0x4, struct.pack("<I", cfg.get("r4_4", 1)))
    uc.mem_write(r4 + 0xC, struct.pack("<I", cfg.get("state", 0)))
    uc.mem_write(r4 + 0x10, struct.pack("<I", cfg.get("cnt10", 7)))
    uc.mem_write(r4 + 0x44, struct.pack("<I", cfg.get("r4_44", 0)))
    uc.mem_write(r4 + 0x50, struct.pack("<I", cfg.get("f50", 0x1111)))
    uc.mem_write(r4 + 0x54, struct.pack("<I", cfg.get("f54", 0x2222)))
    uc.mem_write(r4 + 0x58, struct.pack("<I", proc_existing if cfg.get("has_f58", True) else 0))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        if address == STUBS["scrScriptProcess_func_002972f8"]:
            calls.append(("2972f8", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, proc_new)
        elif address == STUBS["script_vm_func_001c0854"]:
            calls.append(("1c0854", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, 0xABCD0001)
        elif address == STUBS["script_vm_func_00309a24"]:
            s = struct.unpack_from("<3I", uc_inst.mem_read(sp, 12))
            calls.append(("309a24", r0, r1, r2, r3, s))
        elif address == STUBS["SaveLoad_Thread_func_002237a0"]:
            calls.append(("2237a0", r0, r1))
        elif address == STUBS["engine_func_002c42fc"]:
            s = struct.unpack_from("<3I", uc_inst.mem_read(sp, 12))
            calls.append(("2c42fc", r2, r3, s))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_2c42fc", 0x3FE))
        elif address == STUBS["engine_func_002c5468"]:
            calls.append(("2c5468", r0, r1))
        elif address == STUBS["engine_func_002e2ea0"]:
            calls.append(("2e2ea0", r0))
        elif address == STUBS["ui_func_002c5948"]:
            calls.append(("2c5948", r0))
        elif address == STUBS["camp_func_002c5918"]:
            calls.append(("2c5918", r0))
        elif address == STUBS["script_vm_func_002c58cc"]:
            calls.append(("2c58cc", r0))
        elif address == STUBS["script_vm_func_002971e4"]:
            calls.append(("2971e4", r0, r1))
        elif address == STUBS["script_vm_func_0019dfbc"]:
            calls.append(("19dfbc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_19dfbc", 2))
        elif address == STUBS["script_vm_func_00103c20"]:
            calls.append(("103c20", r0))
        elif address == STUBS["script_vm_func_002a755c"]:
            calls.append(("2a755c", r0))
        elif address == STUBS["engine_func_002c4360"]:
            calls.append(("2c4360", r0))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)

    ret_val = uc.reg_read(UC_ARM_REG_R0)
    out_g4 = struct.unpack_from("<I", uc.mem_read(G_STATE + 4, 4))[0]
    out_c, out_10 = struct.unpack_from("<II", uc.mem_read(r4 + 0xC, 8))
    out_50, out_54, out_58 = struct.unpack_from("<3I", uc.mem_read(r4 + 0x50, 12))
    out_108 = struct.unpack_from("<I", uc.mem_read(proc_new + 0x108, 4))[0]
    return ret_val, calls, out_g4, out_c, out_10, out_50, out_54, out_58, out_108


CASES = [
    {"has_r4": False},
    {"f50": 0, "f54": 1},
    {"f50": 1, "f54": 0},
    {"has_f58": False, "state": 0, "r4_4": 1},
    {"has_f58": True, "state": 0, "r4_4": 2},
    {"state": 3},
    {"state": 6, "r4_44": 0x1234, "ret_2c42fc": 0x3FD},
    {"state": 6, "r4_44": 0x1234, "ret_2c42fc": 0x800003FE, "g1": 1},
    {"state": 6, "r4_44": 0, "g1": 0, "gc": -1},
    {"state": 6, "r4_44": 0, "g1": 0, "gc": 5},
    {"state": 7, "r4_4": 1},
    {"state": 7, "r4_4": 0, "has_f58": False, "f50": 0, "f54": 0},
    {"state": 9},
    {"state": 10, "ret_19dfbc": 1},
    {"state": 10, "ret_19dfbc": 2},
    {"state": 11},
]


class TestScriptVmFunc001a1bf8(unittest.TestCase):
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
            ("wrong_null_r4_ret", "if (r4 == 0) {\n        return 1;\n    }", "if (r4 == 0) {\n        return 0;\n    }"),
            ("wrong_proc_108", "*reinterpret_cast<u32*>(r4 + 0x58) = static_cast<u32>(reinterpret_cast<uintptr_t>(proc));\n        *reinterpret_cast<u32*>(proc + 0x108) = 2;", "*reinterpret_cast<u32*>(r4 + 0x58) = static_cast<u32>(reinterpret_cast<uintptr_t>(proc));\n        *reinterpret_cast<u32*>(proc + 0x108) = 1;"),
            ("wrong_2c42fc_mask", "0xff800000u", "0xff000000u"),
            ("wrong_case10_cmp", "r4 + 0x58)) == 2u)", "r4 + 0x58)) == 1u)"),
            ("skip_g4_clear", "g[1] = 0;", "g[1] = 1;"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestScriptVmFunc001a1bf8)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestScriptVmFunc001a1bf8.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
