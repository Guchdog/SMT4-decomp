#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_00124248 (0x00124248)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "engine_func_00124248"
ORIG_ADDR = 0x00124248
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x4000, 0xE1A0, 0x0034, 0xE590, 0x0008, 0xE310,
    0x0005, 0x1A00, 0x1044, 0xE5D4, 0x5248, 0xE59F, 0x8001, 0xE3A0,
    0x0006, 0xE351, 0x7000, 0xE3A0, 0xF101, 0x379F, 0x81F0, 0xE8BD,
    0x4274, 0x0012, 0x42A0, 0x0012, 0x4374, 0x0012, 0x447C, 0x0012,
    0x4490, 0x0012, 0x4290, 0x0012, 0x0030, 0xE594, 0x0001, 0xE280,
    0x0030, 0xE584, 0x81F0, 0xE8BD, 0x0080, 0xE310, 0x6000, 0xE3A0,
    0x0004, 0x1A00, 0x1024, 0xE595, 0x0004, 0xE1A0, 0xFF31, 0xE12F,
    0x0001, 0xE350, 0x0000, 0x1A00, 0x6001, 0xE3A0, 0x0020, 0xE594,
    0x5004, 0xE1A0, 0x0001, 0xE370, 0x0004, 0x0A00, 0x0000, 0xE356,
    0x0009, 0x0A00, 0x0034, 0xE595, 0x0002, 0xE310, 0x0006, 0x0A00,
    0x0005, 0xE1A0, 0x3C29, 0xEB06, 0x0000, 0xE350, 0xF000, 0xE320,
    0xFFFA, 0x0AFF, 0x80AD, 0xE5C5, 0x81F0, 0xE8BD, 0x0020, 0xE595,
    0x70AD, 0xE5C5, 0x0001, 0xE370, 0x000D, 0xAA00, 0x6000, 0xE260,
    0x0000, 0xE356, 0x4000, 0xE3A0, 0x0007, 0xDA00, 0x0005, 0xE1A0,
    0x3C1A, 0xEB06, 0x0000, 0xE350, 0xF000, 0xE320, 0x0002, 0x1A00,
    0x4001, 0xE284, 0x0006, 0xE154, 0xFFF7, 0xBAFF, 0x7024, 0xE585,
    0x81F0, 0xE8BD, 0x0024, 0xE595, 0x1020, 0xE595, 0x0001, 0xE280,
    0x0001, 0xE150, 0x0024, 0xE585, 0xFFC3, 0xDAFF, 0x0004, 0xE1A0,
    0x3C0A, 0xEB06, 0x7024, 0xE585, 0x81F0, 0xE8BD, 0x1030, 0xE594,
    0x6134, 0xE59F, 0x0020, 0xE310, 0x1001, 0xE281, 0x1030, 0xE584,
    0x1120, 0xE59F, 0x1028, 0xE591, 0x0019, 0x0A00, 0x3008, 0xE594,
    0x2000, 0xE594, 0x2283, 0xE082, 0x20B0, 0xE1D2, 0x0006, 0xE152,
    0x0040, 0x0380, 0x0034, 0x0584, 0xFFAF, 0x0AFF, 0x0080, 0xE310,
    0xFFAD, 0x1AFF, 0x0004, 0xE1A0, 0xFF31, 0xE12F, 0x0000, 0xE350,
    0xFFA9, 0x0AFF, 0x1008, 0xE594, 0x200C, 0xE284, 0x8044, 0xE5C4,
    0x0082, 0xE882, 0x0001, 0xE350, 0xFFA3, 0x1AFF, 0x0034, 0xE594,
    0x0B01, 0xE310, 0x1018, 0x1595, 0x0000, 0x1351, 0xFF9E, 0x0AFF,
    0x001C, 0xEA00, 0x0080, 0xE310, 0xFF9B, 0x1AFF, 0x0004, 0xE1A0,
    0xFF31, 0xE12F, 0x0000, 0xE350, 0xFF97, 0x0AFF, 0x1008, 0xE594,
    0x2000, 0xE594, 0x2281, 0xE082, 0x20B0, 0xE1D2, 0x0006, 0xE152,
    0x0005, 0x1A00, 0x2034, 0xE594, 0x1005, 0xE3A0, 0x1044, 0xE5C4,
    0x2010, 0xE382, 0x2034, 0xE584, 0x0002, 0xEA00, 0x200C, 0xE284,
    0x8044, 0xE5C4, 0x0082, 0xE882, 0x0001, 0xE350, 0xFF86, 0x1AFF,
    0x0034, 0xE594, 0x0B01, 0xE310, 0xFF83, 0x0AFF, 0x1018, 0xE595,
    0x0000, 0xE351, 0xFF80, 0x0AFF, 0x41F0, 0xE8BD, 0x0000, 0xE3A0,
    0xFF11, 0xE12F, 0x0000, 0xE3A0, 0x6ECD, 0xEB06, 0x0000, 0xE350,
    0x8044, 0x15C4, 0x81F0, 0xE8BD, 0x02D8, 0xE1C4, 0x0001, 0xE150,
    0x0001, 0xB280, 0x0028, 0xB584, 0x7028, 0xA584, 0x8044, 0xA5C4,
    0x702C, 0xA584, 0x81F0, 0xE8BD, 0x4D48, 0x0046, 0xFFFF, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "engine_func_002b3398": 0x002B3398,
    "ui_func_002bffbc": 0x002BFFBC,
    "vt_24": 0x00401000,
    "vt_28": 0x00401010,
    "vt_18": 0x00401020,
}

G_VT = 0x00464D48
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

    a0 = DATA_BASE + 0x1000
    arr = DATA_BASE + 0x2000
    uc.mem_write(arr + cfg.get("idx8", 2) * 32, struct.pack("<H", cfg.get("arr_val", 0x1234)))

    uc.mem_write(a0 + 0x00, struct.pack("<I", arr))
    uc.mem_write(a0 + 0x08, struct.pack("<I", cfg.get("idx8", 2)))
    uc.mem_write(a0 + 0x0C, struct.pack("<II", 0xAAAA, 0xBBBB))
    uc.mem_write(a0 + 0x20, struct.pack("<i", cfg.get("f20", 0)))
    uc.mem_write(a0 + 0x24, struct.pack("<i", cfg.get("f24", 0)))
    uc.mem_write(a0 + 0x28, struct.pack("<ii", cfg.get("f28", 0), cfg.get("f2c", 0)))
    uc.mem_write(a0 + 0x30, struct.pack("<I", cfg.get("f30", 10)))
    uc.mem_write(a0 + 0x34, struct.pack("<I", cfg.get("flags", 0)))
    uc.mem_write(a0 + 0x44, bytes([cfg.get("state", 0)]))
    uc.mem_write(a0 + 0xAD, bytes([0x77]))

    uc.mem_write(G_VT + 0x18, struct.pack("<I", STUBS["vt_18"] if cfg.get("has_vt18", True) else 0))
    uc.mem_write(G_VT + 0x24, struct.pack("<I", STUBS["vt_24"]))
    uc.mem_write(G_VT + 0x28, struct.pack("<I", STUBS["vt_28"]))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, a0)

    calls = []
    b3398_idx = [0]

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        if address == STUBS["engine_func_002b3398"]:
            calls.append(("2b3398", r0))
            seq = cfg.get("b3398_seq", [1])
            val = seq[min(b3398_idx[0], len(seq) - 1)]
            b3398_idx[0] += 1
            uc_inst.reg_write(UC_ARM_REG_R0, val)
        elif address == STUBS["ui_func_002bffbc"]:
            calls.append(("2bffbc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_2bffbc", 0))
        elif address == STUBS["vt_24"]:
            calls.append(("vt_24", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_vt24", 0))
        elif address == STUBS["vt_28"]:
            calls.append(("vt_28", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_vt28", 0))
        elif address == STUBS["vt_18"]:
            calls.append(("vt_18", r0))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)

    out_c, out_10 = struct.unpack_from("<II", uc.mem_read(a0 + 0xC, 8))
    out_24, out_28, out_2c, out_30, out_34 = struct.unpack_from("<iiIiI", uc.mem_read(a0 + 0x24, 20))
    out_44 = uc.mem_read(a0 + 0x44, 1)[0]
    out_ad = uc.mem_read(a0 + 0xAD, 1)[0]
    return calls, out_c, out_10, out_24, out_28, out_2c, out_30, out_34, out_44, out_ad


CASES = [
    {"state": 5, "flags": 8},
    {"state": 0, "flags": 0},
    {"state": 5, "flags": 0},
    {"state": 6, "flags": 0},
    {"state": 1, "flags": 0x80, "f20": -1, "b3398_seq": [0, 1]},
    {"state": 1, "flags": 0, "ret_vt24": 1, "f20": 5, "b3398_seq": [1]},
    {"state": 1, "flags": 2, "ret_vt24": 1, "f20": 5, "b3398_seq": [1]},
    {"state": 1, "flags": 0, "ret_vt24": 0, "f20": -3, "f24": 9, "b3398_seq": [0, 1]},
    {"state": 1, "flags": 0, "ret_vt24": 0, "f20": 3, "f24": 2},
    {"state": 1, "flags": 0, "ret_vt24": 0, "f20": 3, "f24": 3, "b3398_seq": [1]},
    {"state": 2, "flags": 0x20, "arr_val": 0xFFFF},
    {"state": 2, "flags": 0xA0, "arr_val": 0x1234},
    {"state": 2, "flags": 0x20, "arr_val": 0x1234, "ret_vt28": 0},
    {"state": 2, "flags": 0x420, "arr_val": 0x1234, "ret_vt28": 1, "has_vt18": True},
    {"state": 2, "flags": 0x420, "arr_val": 0x1234, "ret_vt28": 1, "has_vt18": False},
    {"state": 2, "flags": 0x80},
    {"state": 2, "flags": 0, "ret_vt28": 0},
    {"state": 2, "flags": 0, "arr_val": 0xFFFF, "ret_vt28": 2},
    {"state": 2, "flags": 0x400, "arr_val": 0x1234, "ret_vt28": 1, "has_vt18": True},
    {"state": 3, "ret_2bffbc": 0},
    {"state": 3, "ret_2bffbc": 1},
    {"state": 4, "f28": 2, "f2c": 4},
    {"state": 4, "f28": 4, "f2c": 4},
]


class TestEngineFunc00124248(unittest.TestCase):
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
            ("skip_flag8_guard", "(flags & 8u) != 0", "(flags & 4u) != 0"),
            ("wrong_case2_neg", "f20 < -1", "f20 < -10"),
            ("wrong_case3_ffff", "val == 0xffffu", "val == 0xfffeu"),
            ("wrong_case4_set", "*(u8*)(a0 + 0x44) = 1;", "*(u8*)(a0 + 0x44) = 2;"),
            ("wrong_case5_cmp", "cur < lim", "cur <= lim"),
        ]
        src_text = (REPO_ROOT / "src/engine/leaf_batch46_a.cpp").read_text(
            encoding="utf-8"
        )
        orig_all = [run_case(ORIG_BYTES, ORIG_ADDR, True, c) for c in CASES]

        with tempfile.TemporaryDirectory() as td:
            td_path = pathlib.Path(td)
            for name, old, new in mutants:
                if name == "wrong_case4_set":
                    mut_src = src_text.replace(
                        "if (ui_func_002bffbc(0) != 0) {\n                *reinterpret_cast<u8*>(a0 + 0x44) = 1;\n            }",
                        "if (ui_func_002bffbc(0) != 0) {\n                *reinterpret_cast<u8*>(a0 + 0x44) = 2;\n            }",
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestEngineFunc00124248)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestEngineFunc00124248.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
