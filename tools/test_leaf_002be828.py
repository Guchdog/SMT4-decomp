#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_002be828 (0x002be828)."""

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

FUNC_NAME = "script_vm_func_002be828"
ORIG_ADDR = 0x002BE828
ORIG_HALFWORDS = [
    0x4070, 0xE92D, 0x4000, 0xE1B0, 0xD060, 0xE24D, 0x5001, 0xE1A0,
    0x00A1, 0x0A00, 0xD83A, 0xEBFF, 0x1000, 0xE1B0, 0x0000, 0xE3A0,
    0x0008, 0x15D1, 0x000C, 0xE350, 0xF100, 0x379F, 0x009A, 0xEA00,
    0xE888, 0x002B, 0xE90C, 0x002B, 0xE92C, 0x002B, 0xE92C, 0x002B,
    0xE92C, 0x002B, 0xE92C, 0x002B, 0xE92C, 0x002B, 0xE92C, 0x002B,
    0xE92C, 0x002B, 0xE954, 0x002B, 0xE9D0, 0x002B, 0xEA4C, 0x002B,
    0x0240, 0xE59F, 0x45B8, 0xE1CD, 0x1004, 0xE1A0, 0x0000, 0xE590,
    0x23A0, 0xE590, 0x0000, 0xE352, 0x0003, 0x0A00, 0x09BC, 0xEBFA,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0010, 0x1A00, 0x1000, 0xE3A0,
    0x0008, 0xE3A0, 0x0980, 0xEB00, 0x4000, 0xE1B0, 0xF000, 0xE320,
    0x007D, 0x0A00, 0x0972, 0xEB00, 0x6000, 0xE1A0, 0x0004, 0xE1A0,
    0x095B, 0xEB00, 0x11F0, 0xE59F, 0x2000, 0xE1A0, 0x3058, 0xE3A0,
    0x1000, 0xE58D, 0x1006, 0xE1A0, 0x0008, 0xE28D, 0xD7F8, 0xFAFF,
    0x0000, 0xE350, 0x0070, 0x0A00, 0x0000, 0xE355, 0x0010, 0x0A00,
    0x000E, 0xEA00, 0x0004, 0xE1A0, 0xD7CF, 0xEBFF, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0068, 0x0A00, 0x0000, 0xE355, 0x0008, 0x0A00,
    0x0006, 0xEA00, 0x0004, 0xE1A0, 0xD7A5, 0xEBFF, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0060, 0x0A00, 0x0000, 0xE355, 0x0000, 0x0A00,
    0x0020, 0xE280, 0xD060, 0xE28D, 0x8070, 0xE8BD, 0x0174, 0xE59F,
    0x42B4, 0xE1CD, 0x1004, 0xE1A0, 0x0000, 0xE590, 0x23C4, 0xE590,
    0x0000, 0xE352, 0x0003, 0x0A00, 0xCB5D, 0xEBF9, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0010, 0x1A00, 0x1003, 0xE3A0, 0x0008, 0xE3A0,
    0x094D, 0xEB00, 0x4000, 0xE1B0, 0xF000, 0xE320, 0x004A, 0x0A00,
    0x093F, 0xEB00, 0x5000, 0xE1A0, 0x0004, 0xE1A0, 0x0928, 0xEB00,
    0x1128, 0xE59F, 0x2000, 0xE1A0, 0x303C, 0xE3A0, 0x1000, 0xE58D,
    0x1005, 0xE1A0, 0x0004, 0xE28D, 0xD7C5, 0xFAFF, 0x0000, 0xE350,
    0xFFDF, 0x1AFF, 0x003C, 0xEA00, 0x00F8, 0xE59F, 0x42B8, 0xE1CD,
    0x1004, 0xE1A0, 0x0000, 0xE590, 0x23D0, 0xE590, 0x0000, 0xE352,
    0x0003, 0x0A00, 0xCB72, 0xEBF9, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0010, 0x1A00, 0x1004, 0xE3A0, 0x0008, 0xE3A0, 0x092E, 0xEB00,
    0x4000, 0xE1B0, 0xF000, 0xE320, 0x002B, 0x0A00, 0x0920, 0xEB00,
    0x5000, 0xE1A0, 0x0004, 0xE1A0, 0x0909, 0xEB00, 0x10B0, 0xE59F,
    0x2000, 0xE1A0, 0x3030, 0xE3A0, 0x1000, 0xE58D, 0x1005, 0xE1A0,
    0x0008, 0xE28D, 0xD7A6, 0xFAFF, 0x0000, 0xE350, 0xFFC0, 0x1AFF,
    0x001D, 0xEA00, 0x007C, 0xE59F, 0x42B4, 0xE1CD, 0x1004, 0xE1A0,
    0x0000, 0xE590, 0x23DC, 0xE590, 0x0000, 0xE352, 0x0003, 0x0A00,
    0xD71E, 0xEBFF, 0x0000, 0xE350, 0xF000, 0xE320, 0x0010, 0x1A00,
    0x1005, 0xE3A0, 0x0008, 0xE3A0, 0x090F, 0xEB00, 0x4000, 0xE1B0,
    0xF000, 0xE320, 0x000C, 0x0A00, 0x0901, 0xEB00, 0x5000, 0xE1A0,
    0x0004, 0xE1A0, 0x08EA, 0xEB00, 0x1038, 0xE59F, 0x2000, 0xE1A0,
    0x302C, 0xE3A0, 0x1000, 0xE58D, 0x1005, 0xE1A0, 0x0004, 0xE28D,
    0xD787, 0xFAFF, 0x0000, 0xE350, 0xFFA1, 0x1AFF, 0xD060, 0xE28D,
    0x0000, 0xE3A0, 0x8070, 0xE8BD, 0x3158, 0x0043, 0x8868, 0x0013,
    0x5D78, 0x0012, 0x6470, 0x0012, 0x63D8, 0x0012,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "camp_func_002b492c": 0x002B492C,
    "script_vm_func_00140f9c": 0x00140F9C,
    "Tbb_GetGlobalSubTable": 0x002C0EC4,
    "Tbb_GetPayloadData": 0x002C0E9C,
    "Tbb_GetRowCount": 0x002C0E4C,
    "script_vm_func_002b48dc": 0x002B48DC,
    "camp_func_002b4854": 0x002B4854,
    "engine_func_002b47cc": 0x002B47CC,
    "script_vm_func_001316ec": 0x001316EC,
    "script_vm_func_001317bc": 0x001317BC,
    "camp_func_002b46e8": 0x002B46E8,
}

G_PTR = 0x00433158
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
    if is_orig:
        uc.mem_write(STUBS["script_vm_func_002b48dc"], struct.pack("<HH", 0x4770, 0x4770))

    desc = DATA_BASE + 0x1000
    g_obj = DATA_BASE + 0x2000
    sub = DATA_BASE + 0x3000

    uc.mem_write(desc + 8, bytes([cfg.get("kind", 0)]))
    uc.mem_write(G_PTR, struct.pack("<I", g_obj))
    uc.mem_write(g_obj + 0x3A0, struct.pack("<I", cfg.get("f3a0", 0)))
    uc.mem_write(g_obj + 0x3C4, struct.pack("<I", cfg.get("f3c4", 0)))
    uc.mem_write(g_obj + 0x3D0, struct.pack("<I", cfg.get("f3d0", 0)))
    uc.mem_write(g_obj + 0x3DC, struct.pack("<I", cfg.get("f3dc", 0)))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, cfg.get("id", 0x123))
    uc.reg_write(UC_ARM_REG_R1, cfg.get("a1", 0))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        if address == STUBS["camp_func_002b492c"]:
            calls.append(("2b492c", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, desc if cfg.get("has_desc", True) else 0)
        elif address == STUBS["script_vm_func_00140f9c"]:
            calls.append(("140f9c", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_fast", 0))
        elif address == STUBS["script_vm_func_001316ec"]:
            calls.append(("1316ec", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_fast", 0))
        elif address == STUBS["script_vm_func_001317bc"]:
            calls.append(("1317bc", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_fast", 0))
        elif address == STUBS["camp_func_002b46e8"]:
            calls.append(("2b46e8", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_fast", 0))
        elif address == STUBS["Tbb_GetGlobalSubTable"]:
            calls.append(("sub", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, sub if cfg.get("has_sub", True) else 0)
        elif address == STUBS["Tbb_GetPayloadData"]:
            calls.append(("payload", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, DATA_BASE + 0x4000)
        elif address == STUBS["Tbb_GetRowCount"]:
            calls.append(("rows", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 7)
        elif address == STUBS["script_vm_func_002b48dc"]:
            s0, = struct.unpack_from("<I", uc_inst.mem_read(sp, 4))
            key_off = 0x50 if r3 == 0x58 else 0x20
            key_id, = struct.unpack_from("<H", uc_inst.mem_read(r0 + key_off, 2))
            calls.append(("2b48dc", key_id, r1, r2, r3, s0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_tbb", 0))
        elif address == STUBS["camp_func_002b4854"]:
            calls.append(("2b4854", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_direct", 0))
        elif address == STUBS["engine_func_002b47cc"]:
            calls.append(("2b47cc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_direct", 0))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)
    return uc.reg_read(UC_ARM_REG_R0), calls


CASES = [
    {"id": 0},
    {"has_desc": False},
    {"kind": 12},
    {"kind": 0, "f3a0": 0x1111, "ret_fast": 0x1000, "a1": 0},
    {"kind": 0, "f3a0": 0x1111, "ret_fast": 0x1000, "a1": 1},
    {"kind": 0, "f3a0": 0, "has_sub": False},
    {"kind": 0, "f3a0": 0, "ret_tbb": 0x2000, "a1": 1},
    {"kind": 1, "ret_direct": 0},
    {"kind": 1, "ret_direct": 0x3000, "a1": 0},
    {"kind": 1, "ret_direct": 0x3000, "a1": 1},
    {"kind": 2, "ret_direct": 0x4000, "a1": 1},
    {"kind": 8, "ret_direct": 0},
    {"kind": 9, "f3c4": 0x2222, "ret_fast": 0x5000, "a1": 1},
    {"kind": 9, "f3c4": 0, "ret_tbb": 0x5100, "a1": 1},
    {"kind": 9, "f3c4": 0, "ret_tbb": 0},
    {"kind": 10, "f3d0": 0x3333, "ret_fast": 0x6000, "a1": 1},
    {"kind": 10, "f3d0": 0, "ret_tbb": 0x6100, "a1": 1},
    {"kind": 11, "f3dc": 0x4444, "ret_fast": 0x7000, "a1": 1},
    {"kind": 11, "f3dc": 0, "ret_tbb": 0x7100, "a1": 1},
]


class TestScriptVmFunc002be828(unittest.TestCase):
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
            ("wrong_offset_20", "res + 0x20u", "res + 0x10u"),
            ("wrong_case0_stride", "0x58u, 0x00138868u", "0x54u, 0x00138868u"),
            ("wrong_case9_cmp", "0x00125d78u", "0x00125d79u"),
            ("wrong_case10_sub", "tbb_lookup(4, 0x20u, 0x30u, 0x00126470u)", "tbb_lookup(3, 0x20u, 0x30u, 0x00126470u)"),
            ("wrong_case11_cmp", "0x001263d8u", "0x001263d9u"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestScriptVmFunc002be828)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestScriptVmFunc002be828.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
