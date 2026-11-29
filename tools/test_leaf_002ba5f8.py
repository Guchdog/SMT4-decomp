#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for battle_func_002ba5f8 (0x002ba5f8)."""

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

FUNC_NAME = "battle_func_002ba5f8"
ORIG_ADDR = 0x002BA5F8
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0xD014, 0xE24D, 0x6250, 0xE59F, 0x0018, 0xE5D6,
    0x0001, 0xE350, 0x008C, 0x0A00, 0x50A0, 0xE596, 0x0024, 0xE595,
    0x1020, 0xE595, 0x0000, 0xE151, 0x0087, 0xDA00, 0x7001, 0xE3A0,
    0xB002, 0xE3A0, 0x8A07, 0xE3A0, 0x9801, 0xE3A0, 0x2028, 0xE595,
    0x1014, 0xE596, 0x1002, 0xE081, 0x0000, 0xE151, 0x007E, 0xDA00,
    0x1018, 0xE595, 0x0180, 0xE060, 0x4100, 0xE081, 0x0000, 0xE5D4,
    0x0005, 0xE350, 0xF100, 0x379F, 0x006E, 0xEA00, 0xA678, 0x002B,
    0xA69C, 0x002B, 0xA6BC, 0x002B, 0xA714, 0x002B, 0xA7C8, 0x002B,
    0x0010, 0xE594, 0x1004, 0xE594, 0x3000, 0xE1C7, 0x0008, 0xE284,
    0x0005, 0xE890, 0x20A5, 0xEBFA, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0060, 0xEA00, 0x000C, 0xE594, 0x3001, 0xE200, 0x2120, 0xE1C7,
    0x00D4, 0xE1C4, 0x346B, 0xEBFA, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0058, 0xEA00, 0x1018, 0xE594, 0x3C03, 0xE3A0, 0x0010, 0xE284,
    0xC7A1, 0xE003, 0x0005, 0xE890, 0x1481, 0xE1A0, 0xC001, 0xE38C,
    0x14A1, 0xE1A0, 0x1000, 0xE081, 0x1007, 0xE88D, 0x0004, 0xE284,
    0x100C, 0xE594, 0x0005, 0xE890, 0xC481, 0xE1A0, 0x37A1, 0xE003,
    0xC4AC, 0xE1A0, 0x100C, 0xE080, 0x3001, 0xE383, 0x2094, 0xEBFA,
    0xF000, 0xE320, 0xF000, 0xE320, 0x0042, 0xEA00, 0x100C, 0xE284,
    0x0014, 0xE594, 0x0006, 0xE891, 0x3000, 0xE3A0, 0xCC80, 0xE1A0,
    0xA071, 0xE6FF, 0xE072, 0xE6FF, 0x000A, 0xE15E, 0x3FAC, 0xE183,
    0xC822, 0x21A0, 0x0821, 0x215C, 0x3004, 0x3383, 0x3004, 0x23C3,
    0xCC07, 0xE3C3, 0x3C07, 0xE3A0, 0xA400, 0xE003, 0xC00A, 0xE18C,
    0xA480, 0xE008, 0xCA07, 0xE3CC, 0x3403, 0xE3A0, 0xC00A, 0xE18C,
    0x3880, 0xE003, 0xC403, 0xE3CC, 0x300C, 0xE183, 0xA801, 0xE3C3,
    0xC380, 0xE009, 0xC00A, 0xE18C, 0xA4A0, 0xE00B, 0x3020, 0xE3A0,
    0xC002, 0xE3CC, 0xC00A, 0xE18C, 0x0320, 0xE003, 0x2822, 0xE1A0,
    0x3020, 0xE3CC, 0x2004, 0xE58D, 0x0003, 0xE180, 0x0008, 0xE58D,
    0xE000, 0xE58D, 0x2821, 0xE1A0, 0x0009, 0xE994, 0x1071, 0xE6FF,
    0x205F, 0xEBFA, 0xF000, 0xE320, 0xF000, 0xE320, 0x0015, 0xEA00,
    0x3010, 0xE594, 0x0803, 0xE1A0, 0x0820, 0xE1B0, 0x0003, 0x1A00,
    0x0014, 0xE594, 0x0800, 0xE1A0, 0x0820, 0xE1B0, 0x0000, 0x0A00,
    0x0004, 0xE3A0, 0x1014, 0xE594, 0x2073, 0xE6FF, 0x0008, 0xE380,
    0xA004, 0xE28D, 0xC071, 0xE6FF, 0x1821, 0xE1A0, 0x000C, 0xE58D,
    0x2000, 0xE58D, 0x1002, 0xE88A, 0x1004, 0xE284, 0x3823, 0xE1A0,
    0x0007, 0xE891, 0x2056, 0xEBFA, 0x0024, 0xE595, 0x0001, 0xE280,
    0x0024, 0xE585, 0x1002, 0xE5D4, 0x0001, 0xE351, 0x0004, 0x0A00,
    0x1020, 0xE595, 0x0000, 0xE151, 0xFF7B, 0xCAFF, 0xD014, 0xE28D,
    0x8FF0, 0xE8BD, 0x7018, 0xE5C6, 0xD014, 0xE28D, 0x8FF0, 0xE8BD,
    0x6290, 0x004C,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "battle_func_00142928": 0x00142928,
    "battle_func_00147860": 0x00147860,
    "battle_func_0014295c": 0x0014295C,
    "battle_func_0014293c": 0x0014293C,
    "battle_func_0014297c": 0x0014297C,
}

G_STATE = 0x004C6290
R5_ADDR = 0x01801000
ENTRIES_ADDR = 0x01802000
CAND_BASE = 0x01000000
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
    uc.mem_map(0x01800000, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_ALL)
    uc.mem_map(RET_ADDR, 0x1000, UC_PROT_ALL)

    if is_orig:
        uc.mem_write(ORIG_ADDR, code_bytes)
    else:
        uc.mem_write(CAND_BASE, code_bytes)

    for stub in list(STUBS.values()) + [RET_ADDR]:
        uc.mem_write(stub, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(G_STATE + 0x18, bytes([cfg.get("flag18", 0)]))
    uc.mem_write(G_STATE + 0x14, struct.pack("<i", cfg.get("g14", 10)))
    uc.mem_write(G_STATE + 0xA0, struct.pack("<I", R5_ADDR))

    entries = cfg.get("entries", [])
    uc.mem_write(R5_ADDR + 0x18, struct.pack("<I", ENTRIES_ADDR))
    uc.mem_write(R5_ADDR + 0x20, struct.pack("<i", cfg.get("count", len(entries))))
    uc.mem_write(R5_ADDR + 0x24, struct.pack("<i", cfg.get("idx", 0)))
    uc.mem_write(R5_ADDR + 0x28, struct.pack("<i", cfg.get("limit_off", 0)))

    for i, e in enumerate(entries):
        base = ENTRIES_ADDR + i * 28
        op, stop, w4, w8, wc, w10, w14, w18 = e
        uc.mem_write(base, struct.pack("<BBH6I", op, 0, stop, w4, w8, wc, w10, w14, w18))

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
        if address == STUBS["battle_func_00142928"]:
            calls.append(("2928", r0, r1, r2, r3))
        elif address == STUBS["battle_func_00147860"]:
            calls.append(("7860", r0, r1, r2, r3))
        elif address == STUBS["battle_func_0014295c"]:
            s = struct.unpack_from("<4I", uc_inst.mem_read(sp, 16))
            calls.append(("295c", r0, r1, r2, r3, s))
        elif address == STUBS["battle_func_0014293c"]:
            s = struct.unpack_from("<3I", uc_inst.mem_read(sp, 12))
            calls.append(("293c", r0, r1, r2, r3, s))
        elif address == STUBS["battle_func_0014297c"]:
            s = struct.unpack_from("<4I", uc_inst.mem_read(sp, 16))
            calls.append(("297c", r0, r1, r2, r3, s))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)

    out_flag18 = uc.mem_read(G_STATE + 0x18, 1)[0]
    out_idx = struct.unpack_from("<i", uc.mem_read(R5_ADDR + 0x24, 4))[0]
    return calls, out_flag18, out_idx


CASES = [
    {"flag18": 1, "entries": [(0, 0, 1, 2, 3, 0, 0, 0)]},
    {"flag18": 0, "idx": 2, "count": 2, "entries": [(0, 0, 1, 2, 3, 0, 0, 0)] * 2},
    {"flag18": 0, "idx": 1, "count": 3, "g14": 1, "limit_off": 0, "entries": [(0, 0, 1, 2, 3, 0, 0, 0)] * 3},
    {
        "flag18": 0,
        "g14": 20,
        "entries": [
            (0, 0, 0x11, 0x22, 0x33, 0, 0, 0),
            (0, 0, 0x44, 0x55, 0x66, 1, 0, 0),
            (1, 0, 0x77, 0x88, 0x0, 0, 0, 0),
            (1, 0, 0x99, 0xAA, 0x5, 0, 0, 0),
            (2, 0, 0x100, 0x200, (5 << 21) | 0x34, 0x400, 0x500, (3 << 21) | 0x78),
            (3, 0, 0x1000, 0x2000, (20 << 16) | 10, (25 << 16) | 15, 0xFFFFFFFF, 0),
            (3, 0, 0x1000, 0x2000, (20 << 16) | 10, (19 << 16) | 15, 0x00000000, 0),
            (3, 0, 0x1000, 0x2000, (20 << 16) | 10, (25 << 16) | 5, 0x00000E40, 0),
            (3, 0, 0x1000, 0x2000, (20 << 16) | 10, (20 << 16) | 10, 0x00000000, 0),
            (4, 0, 1, 2, 3, 0x00010000, 0x00020000, 0),
            (4, 0, 1, 2, 3, 0x00010005, 0x00020000, 0),
            (4, 0, 1, 2, 3, 0x00010000, 0x00020007, 0),
            (5, 0, 0, 0, 0, 0, 0, 0),
        ],
    },
    {
        "flag18": 0,
        "g14": 20,
        "entries": [
            (0, 1, 0xAA, 0xBB, 0xCC, 0, 0, 0),
            (0, 0, 0xDD, 0xEE, 0xFF, 0, 0, 0),
        ],
    },
]


class TestBattleFunc002ba5f8(unittest.TestCase):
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
            ("skip_flag18_check", "if (state[0x18] == 1) {", "if (state[0x18] == 99) {"),
            ("wrong_case0_a3", "(~w10) & 1u", "w10 & 1u"),
            ("wrong_case2_mask", "wc & 0x007FFFFFu", "wc & 0x00FFFFFFu"),
            ("wrong_case3_cmp", "r2_lo >= r1_lo && r2_hi >= r1_hi", "r2_lo > r1_lo && r2_hi >= r1_hi"),
            ("skip_stop_write", "state[0x18] = 1;", "state[0x18] = 0;"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestBattleFunc002ba5f8)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestBattleFunc002ba5f8.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
