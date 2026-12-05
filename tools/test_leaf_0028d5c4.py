#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_0028d5c4 (0x0028d5c4)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "camp_func_0028d5c4"
ORIG_ADDR = 0x0028D5C4
ORIG_HALFWORDS = [
    0x5FF0, 0xE92D, 0x0000, 0xE350, 0x0019, 0x0A00, 0x8386, 0xEB00,
    0x7000, 0xE1B0, 0x0016, 0x0A00, 0x0028, 0xE597, 0x1002, 0xE3A0,
    0x0A80, 0xE1A0, 0x0F20, 0xE151, 0x1003, 0x13A0, 0x0F20, 0x1151,
    0x0002, 0x13A0, 0x000F, 0x1A00, 0x0023, 0xE5D7, 0x000B, 0xE350,
    0xF100, 0x379F, 0x000C, 0xEA00, 0xD660, 0x0028, 0xD660, 0x0028,
    0xD660, 0x0028, 0xD640, 0x0028, 0xD640, 0x0028, 0xD660, 0x0028,
    0xD660, 0x0028, 0xD640, 0x0028, 0xD640, 0x0028, 0xD640, 0x0028,
    0xD660, 0x0028, 0x0001, 0xE3A0, 0x9FF0, 0xE8BD, 0xF000, 0xE320,
    0x1993, 0xEB00, 0xA000, 0xE1A0, 0x0B11, 0xE280, 0x00A8, 0xE280,
    0x0000, 0xE590, 0x0402, 0xE310, 0x0001, 0x0A00, 0x0000, 0xE3A0,
    0x9FF0, 0xE8BD, 0x1028, 0xE597, 0x0000, 0xE3A0, 0x8000, 0xE1A0,
    0x9000, 0xE1A0, 0x1B81, 0xE1A0, 0xB000, 0xE1A0, 0x1E21, 0xE1A0,
    0x0009, 0xE351, 0xF101, 0x379F, 0x0013, 0xEA00, 0xD6B4, 0x0028,
    0xD6B4, 0x0028, 0xD6BC, 0x0028, 0xD6BC, 0x0028, 0xD6C4, 0x0028,
    0xD6CC, 0x0028, 0xD6CC, 0x0028, 0xD6D8, 0x0028, 0xD6D8, 0x0028,
    0x8001, 0xE3A0, 0x0008, 0xEA00, 0x0001, 0xE3A0, 0x0006, 0xEA00,
    0x9001, 0xE3A0, 0x0004, 0xEA00, 0x0001, 0xE3A0, 0x8000, 0xE1A0,
    0x0001, 0xEA00, 0x0001, 0xE3A0, 0xB000, 0xE1A0, 0x1038, 0xE597,
    0x4000, 0xE3A0, 0x0901, 0xE311, 0x9001, 0x13A0, 0x0000, 0xE350,
    0x0014, 0x0A00, 0x5D7F, 0xE28A, 0x6004, 0xE3A0, 0x0000, 0xE595,
    0x1204, 0xE084, 0x1304, 0xE081, 0x1181, 0xE7B0, 0x0002, 0xE311,
    0x0003, 0x1A00, 0x0001, 0xE311, 0x0007, 0x0A00, 0x0040, 0xE311,
    0x0005, 0x1A00, 0x2000, 0xE3A0, 0x1007, 0xE1A0, 0xBFAB, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0xFFBE, 0x0AFF, 0x4001, 0xE284,
    0x0004, 0xE156, 0xFFEC, 0xCAFF, 0x0000, 0xE358, 0x0013, 0x0A00,
    0x4004, 0xE3A0, 0x5D7F, 0xE28A, 0x6032, 0xE284, 0x0000, 0xE595,
    0x1204, 0xE084, 0x1304, 0xE081, 0x1181, 0xE7B0, 0x0001, 0xE311,
    0x0007, 0x0A00, 0x0040, 0xE311, 0x0005, 0x1A00, 0x2000, 0xE3A0,
    0x1007, 0xE1A0, 0xBF95, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0xFFA8, 0x0AFF, 0x4001, 0xE284, 0x0004, 0xE156, 0xFFEE, 0xCAFF,
    0x0000, 0xE359, 0x000C, 0x0A00, 0x0080, 0xE59F, 0x0000, 0xE590,
    0xC4F7, 0xEBFF, 0x0000, 0xE350, 0x0020, 0x1590, 0x0000, 0x1350,
    0x0005, 0x0A00, 0x2001, 0xE3A0, 0x1007, 0xE1A0, 0xBF83, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0xFF96, 0x0AFF, 0x0000, 0xE35B,
    0x0010, 0x0A00, 0x6C86, 0xEB00, 0x5A09, 0xE280, 0x4000, 0xE3E0,
    0x010B, 0xE5D5, 0x0001, 0xE370, 0x000A, 0xDA00, 0x2007, 0xE1A0,
    0x1000, 0xE3A0, 0x0004, 0xE1A0, 0xC0C0, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0xFF87, 0x0AFF, 0x010B, 0xE5D5, 0x4001, 0xE284,
    0x0004, 0xE150, 0xFFF4, 0xCAFF, 0x0003, 0xE3A0, 0x9FF0, 0xE8BD,
    0x427C, 0x0043,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "battle_func_002ae3f0": 0x002AE3F0,
    "ui_func_00293c98": 0x00293C98,
    "script_vm_func_0023d5e4": 0x0023D5E4,
    "script_vm_func_0027eb98": 0x0027EB98,
    "camp_func_002a8a08": 0x002A8A08,
    "script_vm_func_0023db14": 0x0023DB14,
}

G_CTX = 0x0043427C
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

    skill = DATA_BASE + 0x1000
    mgr = DATA_BASE + 0x10000
    arr = DATA_BASE + 0x20000
    eb98_obj = DATA_BASE + 0x40000
    eb98_20 = DATA_BASE + 0x41000
    a8a08_obj = DATA_BASE + 0x50000

    f28 = ((cfg.get("mode", 2) & 3) << 9) | ((cfg.get("sub", 0) & 0xF) << 5)
    uc.mem_write(skill + 0x23, bytes([cfg.get("b23", 3)]))
    uc.mem_write(skill + 0x28, struct.pack("<I", f28))
    uc.mem_write(skill + 0x38, struct.pack("<I", cfg.get("f38", 0)))

    uc.mem_write(mgr + 0x44A8, struct.pack("<I", cfg.get("mgr_44a8", 0)))
    uc.mem_write(mgr + 0x1FC0, struct.pack("<I", arr))

    for idx, flags in cfg.get("slots", {}).items():
        uc.mem_write(arr + idx * 648, struct.pack("<I", flags))

    uc.mem_write(G_CTX, struct.pack("<I", 0xCAFE427C))
    uc.mem_write(eb98_obj + 0x20, struct.pack("<I", eb98_20 if cfg.get("has_eb98_20", True) else 0))
    uc.mem_write(a8a08_obj + 0x910B, bytes([cfg.get("b910b", 2)]))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, cfg.get("id", 7))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if address == STUBS["battle_func_002ae3f0"]:
            calls.append(("2ae3f0", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, skill if cfg.get("has_skill", True) else 0)
        elif address == STUBS["ui_func_00293c98"]:
            calls.append(("293c98",))
            uc_inst.reg_write(UC_ARM_REG_R0, mgr)
        elif address == STUBS["script_vm_func_0023d5e4"]:
            calls.append(("23d5e4", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_23d5e4", {}).get((r0, r2), 1))
        elif address == STUBS["script_vm_func_0027eb98"]:
            calls.append(("27eb98", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, eb98_obj if cfg.get("has_eb98", True) else 0)
        elif address == STUBS["camp_func_002a8a08"]:
            calls.append(("2a8a08",))
            uc_inst.reg_write(UC_ARM_REG_R0, a8a08_obj)
        elif address == STUBS["script_vm_func_0023db14"]:
            calls.append(("23db14", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_23db14", {}).get(r0, 1))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)
    return uc.reg_read(UC_ARM_REG_R0), calls


ARR = DATA_BASE + 0x20000
EB98_20 = DATA_BASE + 0x41000

CASES = [
    {"id": 0},
    {"id": 5, "has_skill": False},
    {"mode": 1},
    {"mode": 2, "b23": 0},
    {"mode": 3, "b23": 11},
    {"mode": 2, "b23": 3, "mgr_44a8": 0x02000000},
    {"sub": 0, "slots": {4: 1, 5: 0x41, 6: 0, 53: 1}},
    {"sub": 2, "slots": {0: 2, 1: 1, 2: 0x41, 3: 0}},
    {"sub": 2, "slots": {0: 2}, "ret_23d5e4": {(ARR, 0): 0}},
    {"sub": 4, "has_eb98": False},
    {"sub": 4, "has_eb98_20": False},
    {"sub": 4, "ret_23d5e4": {(EB98_20, 1): 0}},
    {"sub": 5, "slots": {0: 2, 4: 1}, "ret_23d5e4": {(ARR + 4 * 648, 0): 0}},
    {"sub": 7, "b910b": 2, "ret_23db14": {0: 0}},
    {"sub": 8, "b910b": 2, "f38": 0x4000},
    {"sub": 9, "b910b": 1},
]


class TestCampFunc0028d5c4(unittest.TestCase):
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
            ("wrong_mode_ret", "return 2;\n    }", "return 1;\n    }"),
            ("wrong_mgr_44a8", "mgr + 0x44a8) & 0x02000000u", "mgr + 0x44a8) & 0x01000000u"),
            ("wrong_f38_bit", "skill + 0x38) & 0x4000u", "skill + 0x38) & 0x2000u"),
            ("wrong_loop2_end", "i < 54", "i < 53"),
            ("wrong_final_ret", "return 3;", "return 0;"),
        ]
        src_text = (REPO_ROOT / "src/engine/leaf_batch46_a.cpp").read_text(
            encoding="utf-8"
        )
        orig_all = [run_case(ORIG_BYTES, ORIG_ADDR, True, c) for c in CASES]

        with tempfile.TemporaryDirectory() as td:
            td_path = pathlib.Path(td)
            for name, old, new in mutants:
                if name == "wrong_final_ret":
                    mut_src = src_text.replace(
                        "if (script_vm_func_0023db14(i, 0, skill) == 0) {\n                return 0;\n            }\n        }\n    }\n\n    return 3;",
                        "if (script_vm_func_0023db14(i, 0, skill) == 0) {\n                return 0;\n            }\n        }\n    }\n\n    return 0;",
                        1,
                    )
                else:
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestCampFunc0028d5c4)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestCampFunc0028d5c4.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
