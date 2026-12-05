#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for func_0023780c (0x0023780c)."""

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

FUNC_NAME = "func_0023780c"
ORIG_ADDR = 0x0023780C
ORIG_HALFWORDS = [
    0x47F0, 0xE92D, 0x4000, 0xE1A0, 0x0000, 0xE3A0, 0x6000, 0xE1A0,
    0x3028, 0xE594, 0x0000, 0xE353, 0x0083, 0x0A00, 0x0008, 0xE594,
    0x8000, 0xE3A0, 0x302C, 0xE5B0, 0x0000, 0xE353, 0x0008, 0x01A0,
    0x0003, 0x1080, 0x0000, 0xE350, 0x9000, 0x03A0, 0x0003, 0x0A00,
    0x3028, 0xE5B0, 0x0000, 0xE353, 0x9000, 0x1083, 0x9008, 0x01A0,
    0x0000, 0xE591, 0x20FF, 0xE3C2, 0x5001, 0xE1A0, 0x7001, 0xE382,
    0x3008, 0xE590, 0x2004, 0xE3A0, 0x1068, 0xE3A0, 0x0005, 0xE1A0,
    0xFF33, 0xE12F, 0x0000, 0xE350, 0x0017, 0x0A00, 0x2004, 0xE1A0,
    0x3005, 0xE1A0, 0x1009, 0xE1A0, 0xFFA7, 0xEBFF, 0x5000, 0xE1A0,
    0x1077, 0xE6AF, 0xFC2C, 0xEBFF, 0x0102, 0xE210, 0xF000, 0xE320,
    0x0002, 0x4A00, 0x0000, 0xE355, 0x000D, 0x1A00, 0x000B, 0xEA00,
    0x0000, 0xE355, 0x0008, 0x0A00, 0x0000, 0xE595, 0x1000, 0xE590,
    0x0005, 0xE1A0, 0xFF31, 0xE12F, 0x0004, 0xE595, 0x1000, 0xE590,
    0x200C, 0xE591, 0x1005, 0xE1A0, 0xFF32, 0xE12F, 0x5008, 0xE1A0,
    0x6102, 0xE386, 0x0102, 0xE206, 0x0000, 0xE350, 0x0006, 0xB1A0,
    0x004D, 0xBA00, 0x5170, 0xE584, 0x0008, 0xE595, 0x1000, 0xE3A0,
    0xC010, 0xE590, 0x0000, 0xE35C, 0x0042, 0xDA00, 0x7109, 0xE3A0,
    0x904C, 0xE284, 0x5F53, 0xE284, 0x3170, 0xE594, 0x0008, 0xE593,
    0x2014, 0xE5B0, 0x0000, 0xE352, 0x0002, 0x1080, 0x0008, 0x01A0,
    0x0000, 0xE350, 0x2000, 0x03A0, 0x0004, 0x0A00, 0x0201, 0xE080,
    0x2028, 0xE5B0, 0x0000, 0xE352, 0x2000, 0x1082, 0x2008, 0x01A0,
    0x0004, 0xE1A0, 0xA010, 0xE592, 0xA009, 0xE24A, 0x0008, 0xE35A,
    0xF10A, 0x379F, 0x000D, 0xEA00, 0x79B8, 0x0023, 0x79AC, 0x0023,
    0x79AC, 0x0023, 0x7994, 0x0023, 0x79B4, 0x0023, 0x79B4, 0x0023,
    0x79B4, 0x0023, 0x79B4, 0x0023, 0x0008, 0xE594, 0x0000, 0xE350,
    0x0005, 0x0A00, 0xA000, 0xE590, 0xA00A, 0xE1D7, 0x0002, 0x0A00,
    0x0000, 0xE3A0, 0x0000, 0xEA00, 0x0008, 0xE594, 0x3034, 0xE593,
    0x0101, 0xE783, 0x3010, 0xE592, 0x0009, 0xE353, 0x3014, 0x0592,
    0x0000, 0x0353, 0x0019, 0x0A00, 0x3170, 0xE594, 0xA008, 0xE592,
    0x3044, 0xE593, 0x000A, 0xE080, 0x0101, 0xE783, 0x0170, 0xE594,
    0x0024, 0xE590, 0x8101, 0xE780, 0x0010, 0xE592, 0x0009, 0xE350,
    0x0012, 0x0A00, 0x3008, 0xE592, 0x2170, 0xE594, 0x0148, 0xE594,
    0x2054, 0xE592, 0x0003, 0xE080, 0x0101, 0xE782, 0x1001, 0xE281,
    0x000C, 0xE151, 0xFFBF, 0xBAFF, 0x1028, 0xE5B4, 0x0148, 0xE594,
    0x100C, 0xE591, 0x0000, 0xE581, 0x0006, 0xE1A0, 0x87F0, 0xE8BD,
    0x0170, 0xE594, 0x0044, 0xE590, 0x9101, 0xE780, 0xFFE6, 0xEAFF,
    0x0170, 0xE594, 0x0054, 0xE590, 0x5101, 0xE780, 0xFFEE, 0xEAFF,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "func_00237738": 0x00237738,
    "engine_func_00236958": 0x00236958,
    "vtable_alloc": 0x00401000,
    "vtable_dtor": 0x00401010,
    "vtable_free": 0x00401020,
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
    a1 = DATA_BASE + 0x2000
    a0_28 = DATA_BASE + 0x3000
    a0_28_c_target = DATA_BASE + 0x3100
    a0_8 = DATA_BASE + 0x4000
    rel2c_target = DATA_BASE + 0x4200
    sb_target = DATA_BASE + 0x4400
    a1_vtable = DATA_BASE + 0x5000

    r5_obj = DATA_BASE + 0x6000
    r5_vtable = DATA_BASE + 0x6200
    r5_4_obj = DATA_BASE + 0x6400
    r5_4_vtable = DATA_BASE + 0x6600
    r5_8 = DATA_BASE + 0x7000
    r5_8_14 = DATA_BASE + 0x7200

    arr_34 = DATA_BASE + 0x8000
    arr_44 = DATA_BASE + 0x8200
    arr_24 = DATA_BASE + 0x8400
    arr_54 = DATA_BASE + 0x8600

    uc.mem_write(a0 + 0x148, struct.pack("<I", cfg.get("a0_148", 0x11223344)))
    uc.mem_write(a0 + 0x170, struct.pack("<I", 0xDEADBEEF))
    uc.mem_write(a0 + 0x28, struct.pack("<I", a0_28 if cfg.get("has_a0_28", True) else 0))
    uc.mem_write(a0_28 + 0xC, struct.pack("<I", a0_28_c_target))
    uc.mem_write(a0_28_c_target, struct.pack("<I", 0xAAAAAAAA))

    if cfg.get("has_a0_8", True):
        uc.mem_write(a0 + 0x8, struct.pack("<I", a0_8))
        uc.mem_write(a0_8, struct.pack("<I", cfg.get("a0_8_flags", 0x40000002)))
        if cfg.get("rel2c_nonzero", True):
            uc.mem_write(a0_8 + 0x2C, struct.pack("<i", rel2c_target - (a0_8 + 0x2C)))
            if cfg.get("rel28_nonzero", True):
                uc.mem_write(
                    rel2c_target + 0x28,
                    struct.pack("<i", sb_target - (rel2c_target + 0x28)),
                )
    else:
        uc.mem_write(a0 + 0x8, struct.pack("<I", 0))

    uc.mem_write(a1, struct.pack("<I", a1_vtable))
    uc.mem_write(a1_vtable + 0x8, struct.pack("<I", STUBS["vtable_alloc"]))

    uc.mem_write(r5_obj, struct.pack("<II", r5_vtable, r5_4_obj))
    uc.mem_write(r5_vtable, struct.pack("<I", STUBS["vtable_dtor"]))
    uc.mem_write(r5_4_obj, struct.pack("<I", r5_4_vtable))
    uc.mem_write(r5_4_vtable + 0xC, struct.pack("<I", STUBS["vtable_free"]))

    uc.mem_write(r5_obj + 0x8, struct.pack("<I", r5_8))
    uc.mem_write(r5_obj + 0x34, struct.pack("<I", arr_34))
    uc.mem_write(r5_obj + 0x44, struct.pack("<I", arr_44))
    uc.mem_write(r5_obj + 0x24, struct.pack("<I", arr_24))
    uc.mem_write(r5_obj + 0x54, struct.pack("<I", arr_54))

    entries = cfg.get("entries", [])
    uc.mem_write(r5_8 + 0x10, struct.pack("<i", len(entries)))
    uc.mem_write(r5_8 + 0x14, struct.pack("<i", r5_8_14 - (r5_8 + 0x14)))
    for i, (kind, field8, field14) in enumerate(entries):
        slot = r5_8_14 + i * 0x10
        item = DATA_BASE + 0x9000 + i * 0x40
        uc.mem_write(slot + 0x28, struct.pack("<i", item - (slot + 0x28)))
        uc.mem_write(item + 0x8, struct.pack("<I", field8))
        uc.mem_write(item + 0x10, struct.pack("<I", kind))
        uc.mem_write(item + 0x14, struct.pack("<I", field14))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, a0)
    uc.reg_write(UC_ARM_REG_R1, a1)
    uc.reg_write(UC_ARM_REG_R2, cfg.get("a2", 0x12345678))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        if address == STUBS["vtable_alloc"]:
            calls.append(("alloc", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("alloc_ret", DATA_BASE + 0x6800))
        elif address == STUBS["func_00237738"]:
            calls.append(("237738", r0, r1, r2, r3))
            uc_inst.reg_write(
                UC_ARM_REG_R0, r5_obj if cfg.get("ret_237738_valid", True) else 0
            )
        elif address == STUBS["engine_func_00236958"]:
            calls.append(("236958", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_236958", 0))
        elif address == STUBS["vtable_dtor"]:
            calls.append(("dtor", r0))
        elif address == STUBS["vtable_free"]:
            calls.append(("free", r0, r1))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)

    ret_val = uc.reg_read(UC_ARM_REG_R0)
    out_170 = struct.unpack_from("<I", uc.mem_read(a0 + 0x170, 4))[0]
    out_c = struct.unpack_from("<I", uc.mem_read(a0_28_c_target, 4))[0]
    n = max(0, len(entries))
    arrs = []
    if n > 0:
        a34 = list(struct.unpack_from(f"<{n}I", uc.mem_read(arr_34, 4 * n)))
        a44 = list(struct.unpack_from(f"<{n}I", uc.mem_read(arr_44, 4 * n)))
        a24 = list(struct.unpack_from(f"<{n}I", uc.mem_read(arr_24, 4 * n)))
        a54 = list(struct.unpack_from(f"<{n}I", uc.mem_read(arr_54, 4 * n)))
        arrs = [a34, a44, a24, a54]
    return ret_val, calls, out_170, out_c, arrs


CASES = [
    {"has_a0_28": False},
    {"has_a0_28": True, "rel2c_nonzero": False, "alloc_ret": 0},
    {"has_a0_28": True, "rel2c_nonzero": True, "rel28_nonzero": False, "ret_237738_valid": False, "ret_236958": 0x80000000},
    {"has_a0_28": True, "ret_237738_valid": False, "ret_236958": 0},
    {"has_a0_28": True, "ret_237738_valid": True, "ret_236958": 0x80000000, "a2": 0xABCDEF00},
    {"has_a0_28": True, "entries": [], "a0_148": 0xCAFEBABE},
    {
        "has_a0_28": True,
        "a0_8_flags": 0x40000002,
        "a0_148": 0x55667788,
        "a2": 0x000000FF,
        "entries": [
            (8, 0x10, 0),
            (9, 0x20, 0),
            (9, 0x30, 1),
            (10, 0x40, 0),
            (11, 0x50, 1),
            (12, 0x60, 0),
            (13, 0x70, 0),
            (14, 0x80, 0),
            (15, 0x90, 0),
            (16, 0xA0, 0),
            (17, 0xB0, 0),
        ],
    },
    {
        "has_a0_28": True,
        "a0_8_flags": 0x40000000,
        "entries": [(12, 0x100, 0), (13, 0x200, 0)],
    },
    {
        "has_a0_28": True,
        "a0_8_flags": 0x00000002,
        "entries": [(12, 0x40, 0), (16, 0x80, 0)],
    },
]


class TestFunc0023780c(unittest.TestCase):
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
            ("wrong_null_28_ret", "return 0x80000000u;", "return 0;"),
            ("wrong_sxtb_arg", "engine_func_00236958(obj, 1)", "engine_func_00236958(obj, 0)"),
            ("wrong_kind12_mask", "0x40000002u", "0x40000000u"),
            ("skip_kind9_field14_zero", "kind == 9 && field14 == 0", "kind == 9 && field14 == 999"),
            ("skip_final_148_write", "**reinterpret_cast<u32* volatile*>(a0 + 0x28)", ""),
        ]
        src_text = (REPO_ROOT / "src/engine/leaf_batch46_a.cpp").read_text(
            encoding="utf-8"
        )
        orig_all = [run_case(ORIG_BYTES, ORIG_ADDR, True, c) for c in CASES]

        with tempfile.TemporaryDirectory() as td:
            td_path = pathlib.Path(td)
            for name, old, new in mutants:
                if name == "wrong_null_28_ret":
                    mut_src = src_text.replace(
                        "if (a0_28 == 0) {\n        return 0;\n    }",
                        "if (a0_28 == 0) {\n        return 0x80000000u;\n    }",
                        1,
                    )
                elif name == "skip_final_148_write":
                    mut_src = src_text.replace(
                        "*reinterpret_cast<u32*>(*reinterpret_cast<const u32*>(*reinterpret_cast<const u32*>(a0 + 0x28) + 0xc)) =\n        *reinterpret_cast<const u32*>(a0 + 0x170);",
                        "// mutated",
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestFunc0023780c)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestFunc0023780c.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
