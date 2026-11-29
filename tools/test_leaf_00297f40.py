#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_00297f40 (0x00297f40)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "camp_func_00297f40"
ORIG_ADDR = 0x00297F40
ORIG_HALFWORDS = [
    0x5FF0, 0xE92D, 0x0000, 0xE351, 0x5A03, 0xE280, 0x9000, 0xE1A0,
    0x0003, 0x0A00, 0x0048, 0xE595, 0x0006, 0xE350, 0x000B, 0x03A0,
    0x0085, 0x0A00, 0xF000, 0xE320, 0x42A6, 0xEB00, 0xA000, 0xE3A0,
    0x8C91, 0xE280, 0x400A, 0xE1A0, 0x8007, 0xE288, 0xBB0E, 0xE289,
    0x005C, 0xE595, 0x0000, 0xE350, 0x1001, 0x03A0, 0x1000, 0x13A0,
    0x00FF, 0xE204, 0xEB1A, 0xEBFF, 0x6000, 0xE1A0, 0x005C, 0xE595,
    0x7000, 0xE3A0, 0x0000, 0xE350, 0x0009, 0x0A00, 0x00D8, 0xE190,
    0x0000, 0xE350, 0x0006, 0xBA00, 0x4292, 0xEB00, 0x105C, 0xE595,
    0x0C91, 0xE280, 0x0007, 0xE280, 0x00D0, 0xE191, 0x4284, 0xEB00,
    0x7000, 0xE1A0, 0x0000, 0xE356, 0x004A, 0x0A00, 0x0001, 0xE5D6,
    0x0001, 0xE350, 0x0047, 0x1A00, 0x05BC, 0xE1D6, 0x0000, 0xE350,
    0x0003, 0x0A00, 0xA2EB, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0040, 0x0A00, 0x05BE, 0xE1D6, 0x0000, 0xE350, 0x0003, 0x0A00,
    0xEC6D, 0xEBFF, 0x0000, 0xE350, 0xF000, 0xE320, 0x0039, 0x0A00,
    0x005B, 0xE5D6, 0x0000, 0xE350, 0x0005, 0x0A00, 0xEF19, 0xEBFF,
    0x0901, 0xE280, 0x0E4A, 0xE280, 0x0000, 0xE590, 0x0701, 0xE310,
    0x0030, 0x1A00, 0x0000, 0xE5D6, 0x0005, 0xE350, 0x0002, 0x0A00,
    0x0002, 0xE350, 0x0012, 0x1A00, 0x0003, 0xEA00, 0x00D1, 0xE5DB,
    0x0000, 0xE350, 0x0027, 0x1A00, 0x001E, 0xEA00, 0xF000, 0xE320,
    0xEF08, 0xEBFF, 0xF000, 0xE320, 0xF000, 0xE320, 0xEEEA, 0xEBFF,
    0x0000, 0xE350, 0xF000, 0xE320, 0x001E, 0x0A00, 0xEF01, 0xEBFF,
    0x0901, 0xE280, 0x0E4A, 0xE280, 0x0000, 0xE590, 0x0701, 0xE310,
    0x0018, 0x1A00, 0x0000, 0xE5D6, 0x0003, 0xE350, 0x0009, 0x1A00,
    0x005C, 0xE595, 0x0000, 0xE350, 0x000D, 0x0A00, 0x0000, 0xE357,
    0x0021, 0x0A00, 0x0007, 0xE1A0, 0xEABA, 0xEBFF, 0x0000, 0xE350,
    0xF000, 0xE320, 0x000B, 0x0A00, 0x0000, 0xE5D6, 0x0006, 0xE350,
    0x0008, 0x1350, 0x0018, 0x0A00, 0x005C, 0xE595, 0x0000, 0xE350,
    0x0015, 0x1A00, 0xF000, 0xE320, 0x9745, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0010, 0x0A00, 0x4001, 0xE284, 0x0009, 0xE354,
    0xFF9A, 0xBAFF, 0x0000, 0xE356, 0x0024, 0x0A00, 0x0000, 0xE5D6,
    0x0008, 0xE350, 0xF100, 0x379F, 0x0020, 0xEA00, 0x81B0, 0x0029,
    0x8178, 0x0029, 0x8180, 0x0029, 0x8188, 0x0029, 0x8190, 0x0029,
    0x8198, 0x0029, 0x81A0, 0x0029, 0x81A8, 0x0029, 0x005C, 0xE595,
    0x1180, 0xE080, 0x0200, 0xE081, 0x0100, 0xE089, 0x0A03, 0xE280,
    0x0088, 0xE280, 0x1A8F, 0xEB00, 0x000A, 0xE150, 0xA001, 0x128A,
    0xFFE4, 0x1AFF, 0xFFE8, 0xEAFF, 0x0001, 0xE3A0, 0x9FF0, 0xE8BD,
    0x0002, 0xE3A0, 0x9FF0, 0xE8BD, 0x0007, 0xE3A0, 0x9FF0, 0xE8BD,
    0x0003, 0xE3A0, 0x9FF0, 0xE8BD, 0x000A, 0xE3A0, 0x9FF0, 0xE8BD,
    0x0009, 0xE3A0, 0x9FF0, 0xE8BD, 0x0004, 0xE3A0, 0x9FF0, 0xE8BD,
    0x0005, 0xE3A0, 0x9FF0, 0xE8BD,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "camp_func_002a8a08": 0x002A8A08,
    "camp_func_00292c04": 0x00292C04,
    "camp_func_002a89e4": 0x002A89E4,
    "script_vm_func_002c0ba8": 0x002C0BA8,
    "battle_func_002931cc": 0x002931CC,
    "ui_func_00293c98": 0x00293C98,
    "camp_func_00293c2c": 0x00293C2C,
    "camp_func_00292bb8": 0x00292BB8,
    "battle_func_0023de14": 0x0023DE14,
    "engine_func_0029eba8": 0x0029EBA8,
}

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
    uc.mem_map(0x00200000, 0x00200000, UC_PROT_ALL)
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
    a8a08 = DATA_BASE + 0x10000
    mgr = DATA_BASE + 0x20000
    r7_obj = DATA_BASE + 0x30000

    uc.mem_write(a0 + 0x3048, struct.pack("<I", cfg.get("f3048", 0)))
    uc.mem_write(a0 + 0x305C, struct.pack("<I", cfg.get("f305c", 0)))
    uc.mem_write(a0 + 0x38D1, bytes([cfg.get("b38d1", 0)]))

    f5c = cfg.get("f305c", 0)
    uc.mem_write(a8a08 + 0x9107 + f5c, struct.pack("<b", cfg.get("idx8", 2)))
    uc.mem_write(mgr + 0x44A0, struct.pack("<I", cfg.get("mgr_44a0", 0)))

    items = {}
    for i in range(9):
        item_addr = DATA_BASE + 0x40000 + i * 0x80
        spec = cfg.get("items", {}).get(i)
        if spec is not None:
            b0, b1, b5b, h5c, h5e = spec
            uc.mem_write(item_addr + 0x0, bytes([b0, b1]))
            uc.mem_write(item_addr + 0x5B, bytes([b5b]))
            uc.mem_write(item_addr + 0x5C, struct.pack("<HH", h5c, h5e))
            items[i] = item_addr
        else:
            items[i] = 0

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, a0)
    uc.reg_write(UC_ARM_REG_R1, cfg.get("a1", 0))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        if address == STUBS["camp_func_002a8a08"]:
            calls.append(("2a8a08",))
            uc_inst.reg_write(UC_ARM_REG_R0, a8a08)
        elif address == STUBS["camp_func_00292c04"]:
            calls.append(("292c04", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, items.get(r0, 0))
        elif address == STUBS["camp_func_002a89e4"]:
            calls.append(("2a89e4", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, r7_obj if cfg.get("has_r7", True) else 0)
        elif address == STUBS["script_vm_func_002c0ba8"]:
            calls.append(("2c0ba8", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_2c0ba8", 1))
        elif address == STUBS["battle_func_002931cc"]:
            calls.append(("2931cc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_2931cc", 1))
        elif address == STUBS["ui_func_00293c98"]:
            calls.append(("293c98",))
            uc_inst.reg_write(UC_ARM_REG_R0, mgr)
        elif address == STUBS["camp_func_00293c2c"]:
            calls.append(("293c2c", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_293c2c", 1))
        elif address == STUBS["camp_func_00292bb8"]:
            calls.append(("292bb8", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_292bb8", 1))
        elif address == STUBS["battle_func_0023de14"]:
            calls.append(("23de14",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_23de14", 1))
        elif address == STUBS["engine_func_0029eba8"]:
            calls.append(("29eba8", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_29eba8", 0))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)
    return uc.reg_read(UC_ARM_REG_R0), calls


CASES = [
    {"a1": 1, "f3048": 6},
    {"a1": 1, "f3048": 5},
    {"f305c": 0, "items": {0: (1, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 0, "items": {0: (2, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 0, "items": {0: (3, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 0, "items": {0: (4, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 0, "items": {0: (5, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 0, "items": {0: (6, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 0, "items": {0: (7, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 0, "items": {0: (8, 1, 0, 0, 0)}, "ret_23de14": 0},
    {"f305c": 1, "idx8": -1, "items": {0: (1, 0, 0, 0, 0), 1: (1, 1, 1, 10, 20), 2: (5, 1, 0, 0, 0)}, "b38d1": 1, "ret_29eba8": 1},
    {"f305c": 1, "idx8": 1, "items": {0: (3, 1, 0, 0, 0)}, "ret_292bb8": 0, "ret_29eba8": 0},
    {"f305c": 0, "items": {0: (2, 1, 0, 0, 0)}, "ret_293c2c": 0},
    {"f305c": 0, "items": {0: (2, 1, 0, 0, 0)}, "mgr_44a0": 0x40000},
    {"f305c": 0, "items": {0: (7, 1, 1, 0, 0)}, "mgr_44a0": 0x40000},
    {"f305c": 0, "items": {0: (1, 1, 0, 10, 0)}, "ret_2c0ba8": 0},
    {"f305c": 0, "items": {0: (1, 1, 0, 0, 20)}, "ret_2931cc": 0},
    {"f305c": 0, "items": {0: (4, 1, 0, 0, 0)}, "ret_23de14": 0},
]


class TestCampFunc00297f40(unittest.TestCase):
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
            ("wrong_early_ret", "return 0xb;", "return 0xa;"),
            ("wrong_40000_mask", "mgr + 0x44a0) & 0x40000u", "mgr + 0x44a0) & 0x20000u"),
            ("wrong_b38d1", "b0 == 5 && b38d1 != 0", "b0 == 5 && b38d1 == 99"),
            ("wrong_case3_ret", "case 3:\n            return 7;", "case 3:\n            return 6;"),
            ("wrong_stride", "cur5c * 100u", "cur5c * 104u"),
        ]
        src_text = (REPO_ROOT / "src/engine/leaf_batch46_a.cpp").read_text(
            encoding="utf-8"
        )
        orig_all = [run_case(ORIG_BYTES, ORIG_ADDR, True, c) for c in CASES]

        with tempfile.TemporaryDirectory() as td:
            td_path = pathlib.Path(td)
            for name, old, new in mutants:
                self.assertIn(old, src_text, f"Mutant target missing: {name}")
                mut_src = src_text.replace(old, new) if name == "wrong_stride" else src_text.replace(old, new, 1)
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestCampFunc00297f40)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestCampFunc00297f40.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
