#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_003d3b70 (0x003d3b70)."""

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

FUNC_NAME = "engine_func_003d3b70"
ORIG_ADDR = 0x003D3B70
ORIG_HALFWORDS = [
    0x43F8, 0xE92D, 0x5000, 0xE1A0, 0x7000, 0xE3A0, 0x4001, 0xE1A0,
    0x7570, 0xE581, 0x7574, 0xE581, 0x700C, 0xE581, 0x7584, 0xE581,
    0x7588, 0xE581, 0x758C, 0xE581, 0x756C, 0xE581, 0x701C, 0xE581,
    0x0007, 0xE1A0, 0x1085, 0xE3A0, 0x3000, 0xE3E0, 0x2180, 0xE084,
    0x2B01, 0xE282, 0x2F6A, 0xE282, 0x1001, 0xE251, 0x0088, 0xE882,
    0x0001, 0xE280, 0xFFF8, 0x1AFF, 0x759C, 0xE5C4, 0x0000, 0xE595,
    0x1084, 0xE590, 0x0005, 0xE1A0, 0x0C03, 0xEBFA, 0x1004, 0xE1A0,
    0x0005, 0xE1A0, 0x5017, 0xEBF9, 0x7594, 0xE584, 0x1000, 0xE595,
    0x01C8, 0xE59F, 0x0001, 0xE790, 0x0004, 0xE310, 0x0040, 0x0310,
    0x0C01, 0x0310, 0x001D, 0x1A00, 0x00E0, 0xE591, 0x0302, 0xE310,
    0x001A, 0x1A00, 0x0301, 0xE310, 0x1016, 0x13A0, 0x1594, 0x1584,
    0x0016, 0x1A00, 0x0028, 0xE594, 0x0C01, 0xE280, 0x14FC, 0xE1D0,
    0x0002, 0xE351, 0x0003, 0x1351, 0x04FE, 0x01D0, 0x0006, 0x0A00,
    0x0008, 0xE351, 0x000D, 0x1A00, 0x04FE, 0xE1D0, 0x8300, 0xEBFB,
    0x06B2, 0xE1D0, 0x0000, 0xE350, 0x0008, 0x0A00, 0x0000, 0xE350,
    0x0006, 0xDA00, 0x69E1, 0xEBFB, 0x0000, 0xE350, 0x0057, 0x15D0,
    0x0001, 0x1350, 0x0001, 0x0A00, 0x0000, 0xE350, 0x0594, 0x1584,
    0x0000, 0xE595, 0x9246, 0xEBFD, 0x8134, 0xE59F, 0x0000, 0xE598,
    0x1ED4, 0xEB00, 0x0000, 0xE598, 0xF000, 0xE320, 0x1B86, 0xEB00,
    0x1594, 0xE594, 0x0009, 0xE351, 0x0000, 0x0598, 0x18BB, 0x0B00,
    0x1004, 0xE1A0, 0x0005, 0xE1A0, 0xED00, 0xEBFF, 0x0000, 0xE598,
    0xF000, 0xE320, 0x1E36, 0xEB00, 0x0000, 0xE595, 0x6000, 0xE3A0,
    0x1001, 0xE3A0, 0xAB22, 0xEBFA, 0x0000, 0xE350, 0x6001, 0xA3A0,
    0x0000, 0xE598, 0x1006, 0xE1A0, 0x50DC, 0xEBF9, 0x0000, 0xE350,
    0x7000, 0xE58D, 0x0007, 0x0A00, 0x31B4, 0xE1D0, 0x21B2, 0xE1D0,
    0x1004, 0xE1A0, 0x0005, 0xE1A0, 0xAA5E, 0xEBF9, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0004, 0xEA00, 0x20A8, 0xE59F, 0x3000, 0xE3A0,
    0x1004, 0xE1A0, 0x0005, 0xE1A0, 0xAA56, 0xEBF9, 0x2000, 0xE3A0,
    0x1004, 0xE1A0, 0x0005, 0xE1A0, 0xE38C, 0xEBFF, 0x0000, 0xE598,
    0xF000, 0xE320, 0xA8B0, 0xEBFA, 0x007C, 0xE59F, 0x0000, 0xE590,
    0x1634, 0xE590, 0x1401, 0xE3C1, 0x1901, 0xE381, 0x1634, 0xE580,
    0x0028, 0xE594, 0x0C01, 0xE280, 0x04FC, 0xE1D0, 0x000C, 0xE350,
    0xF100, 0x379F, 0x0010, 0xEA00, 0x3DBC, 0x003D, 0x3DA8, 0x003D,
    0x3DA8, 0x003D, 0x3DA8, 0x003D, 0x3DBC, 0x003D, 0x3DBC, 0x003D,
    0x3DBC, 0x003D, 0x3DBC, 0x003D, 0x3DA8, 0x003D, 0x3DA8, 0x003D,
    0x3DA8, 0x003D, 0x3DA8, 0x003D, 0x0000, 0xE595, 0x101C, 0xE59F,
    0x1000, 0xE791, 0x43F8, 0xE8BD, 0xCC27, 0xEAF9, 0x83F8, 0xE8BD,
    0x44A0, 0x0000, 0x5D18, 0x0043, 0xFFFF, 0x0000, 0x42C8, 0x0043,
    0x49DC, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "script_vm_func_00256bec": 0x00256BEC,
    "ui_func_00227c48": 0x00227C48,
    "camp_func_002b4854": 0x002B4854,
    "battle_func_002ae3f0": 0x002AE3F0,
    "func_003385a4": 0x003385A4,
    "engine_func_003db7e8": 0x003DB7E8,
    "engine_func_003daabc": 0x003DAABC,
    "engine_func_003d9fa0": 0x003D9FA0,
    "battle_func_003cf0c0": 0x003CF0C0,
    "engine_func_003db5a4": 0x003DB5A4,
    "engine_func_0027e964": 0x0027E964,
    "engine_func_00228060": 0x00228060,
    "engine_func_0023e688": 0x0023E688,
    "ui_func_003ccb70": 0x003CCB70,
    "script_vm_func_0027e00c": 0x0027E00C,
    "func_00246e5c": 0x00246E5C,
}

G_5D18 = 0x00435D18
G_42C8 = 0x004342C8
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
    a0_p = DATA_BASE + 0x10000
    a1 = DATA_BASE + 0x20000
    a1_28 = DATA_BASE + 0x30000
    g8_obj = DATA_BASE + 0x40000
    gc8_obj = DATA_BASE + 0x42000
    b4854_obj = DATA_BASE + 0x44000
    ae3f0_obj = DATA_BASE + 0x46000
    res_obj = DATA_BASE + 0x48000

    uc.mem_write(a0, struct.pack("<I", a0_p))
    uc.mem_write(a0_p + 0x84, struct.pack("<I", 0xCAFE0084))
    uc.mem_write(a0_p + 0x44A0, struct.pack("<I", cfg.get("f44a0", 0)))
    uc.mem_write(a0_p + 0xE0, struct.pack("<I", cfg.get("fe0", 0)))
    uc.mem_write(a0_p + 0x49DC, struct.pack("<I", 0xDEAD49DC))

    uc.mem_write(a1 + 0x28, struct.pack("<I", a1_28))
    uc.mem_write(a1_28 + 0x14C, struct.pack("<hh", cfg.get("kind", 0), cfg.get("arg_id", 5)))

    uc.mem_write(G_5D18, struct.pack("<I", g8_obj))
    uc.mem_write(G_42C8, struct.pack("<I", gc8_obj))
    uc.mem_write(gc8_obj + 0x634, struct.pack("<I", 0x01000001))

    uc.mem_write(b4854_obj + 0x62, struct.pack("<H", cfg.get("b4854_val", 7)))
    uc.mem_write(ae3f0_obj + 0x57, bytes([cfg.get("ae3f0_b57", 9)]))
    uc.mem_write(res_obj + 0x12, struct.pack("<HH", 0x1234, 0x5678))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, a0)
    uc.reg_write(UC_ARM_REG_R1, a1)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        if address == STUBS["script_vm_func_00256bec"]:
            calls.append(("256bec", r0, r1))
        elif address == STUBS["ui_func_00227c48"]:
            calls.append(("227c48", r0, r1))
        elif address == STUBS["camp_func_002b4854"]:
            calls.append(("2b4854", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, b4854_obj)
        elif address == STUBS["battle_func_002ae3f0"]:
            calls.append(("2ae3f0", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, ae3f0_obj if cfg.get("ae3f0_nonnull", True) else 0)
        elif address == STUBS["func_003385a4"]:
            calls.append(("3385a4", r0))
        elif address == STUBS["engine_func_003db7e8"]:
            calls.append(("3db7e8", r0))
        elif address == STUBS["engine_func_003daabc"]:
            calls.append(("3daabc", r0))
        elif address == STUBS["engine_func_003d9fa0"]:
            calls.append(("3d9fa0", r0))
        elif address == STUBS["battle_func_003cf0c0"]:
            calls.append(("3cf0c0", r0, r1))
        elif address == STUBS["engine_func_003db5a4"]:
            calls.append(("3db5a4", r0))
        elif address == STUBS["engine_func_0027e964"]:
            calls.append(("27e964", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_27e964", 0))
        elif address == STUBS["engine_func_00228060"]:
            calls.append(("228060", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, res_obj if cfg.get("res_nonnull", True) else 0)
        elif address == STUBS["engine_func_0023e688"]:
            s0, = struct.unpack_from("<I", uc_inst.mem_read(sp, 4))
            calls.append(("23e688", r0, r1, r2, r3, s0))
        elif address == STUBS["ui_func_003ccb70"]:
            calls.append(("3ccb70", r0, r1, r2))
        elif address == STUBS["script_vm_func_0027e00c"]:
            calls.append(("27e00c", r0))
        elif address == STUBS["func_00246e5c"]:
            calls.append(("246e5c", r0, r1))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)

    out_594 = struct.unpack_from("<I", uc.mem_read(a1 + 0x594, 4))[0]
    out_59c = uc.mem_read(a1 + 0x59C, 1)[0]
    out_634 = struct.unpack_from("<I", uc.mem_read(gc8_obj + 0x634, 4))[0]
    pairs = list(struct.unpack_from("<" + "iI" * 0x85, uc.mem_read(a1 + 0x5A8, 0x85 * 8)))
    zeros = [
        struct.unpack_from("<I", uc.mem_read(a1 + off, 4))[0]
        for off in (0xC, 0x1C, 0x56C, 0x570, 0x574, 0x584, 0x588, 0x58C)
    ]
    return calls, out_594, out_59c, out_634, zeros, pairs[:6], pairs[-4:]


CASES = [
    {"f44a0": 0x104, "kind": 0},
    {"f44a0": 0, "fe0": 0x08000000, "kind": 1},
    {"f44a0": 0, "fe0": 0x04000000, "kind": 2, "ret_27e964": -1, "res_nonnull": False},
    {"f44a0": 0, "fe0": 0, "kind": 3, "arg_id": 10, "ae3f0_b57": 9},
    {"f44a0": 0, "fe0": 0, "kind": 2, "arg_id": 10, "ae3f0_b57": 1},
    {"f44a0": 0, "fe0": 0, "kind": 8, "arg_id": 3, "b4854_val": 0, "ae3f0_b57": 9},
    {"f44a0": 0, "fe0": 0, "kind": 8, "arg_id": 4, "b4854_val": 12, "ae3f0_nonnull": False},
    {"f44a0": 0, "fe0": 0, "kind": 11, "arg_id": 4, "ae3f0_b57": 5},
    {"f44a0": 0, "fe0": 0, "kind": 12, "arg_id": 4, "ae3f0_b57": 5},
]


class TestEngineFunc003d3b70(unittest.TestCase):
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
            ("wrong_pair_count", "i < 0x85u", "i < 0x84u"),
            ("wrong_0x16", "0x16u;", "0x15u;"),
            ("wrong_9_check", "a1 + 0x594) == 9u", "a1 + 0x594) == 8u"),
            ("wrong_634_mask", "& ~0x01000000u", "& ~0x00000000u"),
            ("skip_tail_call", "kind <= 11", "kind <= 10"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestEngineFunc003d3b70)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestEngineFunc003d3b70.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
