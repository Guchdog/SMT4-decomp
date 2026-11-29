#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_00240b9c (0x00240b9c)."""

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

FUNC_NAME = "script_vm_func_00240b9c"
ORIG_ADDR = 0x00240B9C
ORIG_HALFWORDS = [
    0x4070, 0xE92D, 0x5000, 0xE1A0, 0xD6D5, 0xEB01, 0x0000, 0xE350,
    0x0058, 0x0A00, 0x4C01, 0xE280, 0x09BE, 0xE1D4, 0x0000, 0xE350,
    0x0002, 0x0A00, 0xFFF8, 0xEB01, 0x0000, 0xE350, 0x0051, 0x0A00,
    0x0AB8, 0xE1D4, 0x0000, 0xE350, 0x0003, 0x0A00, 0xFFF2, 0xEB01,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0049, 0x1A00, 0x0AB0, 0xE1D4,
    0x0000, 0xE350, 0x0003, 0x0A00, 0x6130, 0xEB01, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0043, 0x0A00, 0x0AB2, 0xE1D4, 0x0000, 0xE350,
    0x0003, 0x0A00, 0x6129, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x003C, 0x0A00, 0x0AB4, 0xE1D4, 0x0000, 0xE350, 0x0003, 0x0A00,
    0x6122, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320, 0x0035, 0x0A00,
    0x0AB6, 0xE1D4, 0x0006, 0xE350, 0xF100, 0x379F, 0x0022, 0xEA00,
    0x0CD8, 0x0024, 0x0C64, 0x0024, 0x0C7C, 0x0024, 0x0C94, 0x0024,
    0x0CAC, 0x0024, 0x0CC4, 0x0024, 0xF000, 0xE320, 0x19B5, 0xEB00,
    0x0005, 0xE350, 0xF000, 0xE320, 0x0025, 0x1A00, 0x0016, 0xEA00,
    0xF000, 0xE320, 0x19AF, 0xEB00, 0x0004, 0xE350, 0xF000, 0xE320,
    0x001F, 0x1A00, 0x0010, 0xEA00, 0xF000, 0xE320, 0x19A9, 0xEB00,
    0x0001, 0xE350, 0xF000, 0xE320, 0x0019, 0x1A00, 0x000A, 0xEA00,
    0x0005, 0xE3A0, 0x345E, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0014, 0x0A00, 0x0004, 0xEA00, 0x0004, 0xE3A0, 0x3458, 0xEB00,
    0x0000, 0xE350, 0xF000, 0xE320, 0x000E, 0x0A00, 0x0ABA, 0xE1D4,
    0x0000, 0xE350, 0x0003, 0x0A00, 0x60F4, 0xEB01, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0006, 0x1A00, 0x0ABC, 0xE1D4, 0x0000, 0xE350,
    0x0005, 0x0A00, 0x60ED, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0001, 0x0A00, 0x0000, 0xE3A0, 0x8070, 0xE8BD, 0x0005, 0xE1A0,
    0xD677, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320, 0x002B, 0x0A00,
    0x0007, 0xE5D0, 0x0004, 0xE200, 0x0120, 0xE1B0, 0x0027, 0x0A00,
    0x00A0, 0xE59F, 0xFF98, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0022, 0x1A00, 0x0090, 0xE59F, 0xFF93, 0xEB01, 0x0000, 0xE350,
    0xF000, 0xE320, 0x001D, 0x1A00, 0x0080, 0xE59F, 0xFF8E, 0xEB01,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0018, 0x1A00, 0x0070, 0xE59F,
    0xFF89, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320, 0x0013, 0x1A00,
    0x0060, 0xE59F, 0xFF84, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x000E, 0x1A00, 0x0050, 0xE59F, 0xFF7F, 0xEB01, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0009, 0x1A00, 0x0040, 0xE59F, 0xFF7A, 0xEB01,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0004, 0x1A00, 0x0030, 0xE59F,
    0xFF75, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320, 0xFFCD, 0x0AFF,
    0x0001, 0xE3A0, 0x8070, 0xE8BD, 0x0675, 0x0000, 0x0676, 0x0000,
    0x0677, 0x0000, 0x0678, 0x0000, 0x0679, 0x0000, 0x067A, 0x0000,
    0x067B, 0x0000, 0x0674, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "script_vm_func_002b6700": 0x002B6700,
    "script_vm_func_002c0ba8": 0x002C0BA8,
    "script_vm_func_002990bc": 0x002990BC,
    "script_vm_func_00247344": 0x00247344,
    "script_vm_func_0024de30": 0x0024DE30,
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

    obj = DATA_BASE + 0x1000
    uc.mem_write(obj + 7, bytes([cfg.get("b7", 0)]))
    fields = cfg.get("fields", {})
    for off, val in fields.items():
        uc.mem_write(obj + 0x100 + off, struct.pack("<H", val))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, cfg.get("id", 42))

    calls = []
    b6700_idx = [0]

    def hook_code(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        if address == STUBS["script_vm_func_002b6700"]:
            calls.append(("2b6700", r0))
            b6700_idx[0] += 1
            ret_seq = cfg.get("b6700_rets", [obj, obj])
            uc_inst.reg_write(UC_ARM_REG_R0, ret_seq[b6700_idx[0] - 1])
        elif address == STUBS["script_vm_func_002c0ba8"]:
            calls.append(("2c0ba8", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("flags_2c0ba8", {}).get(r0, 0))
        elif address == STUBS["script_vm_func_002990bc"]:
            calls.append(("2990bc", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("flags_2990bc", {}).get(r0, 0))
        elif address == STUBS["script_vm_func_00247344"]:
            calls.append(("247344",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_247344", 0))
        elif address == STUBS["script_vm_func_0024de30"]:
            calls.append(("24de30", r0))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("ret_24de30", 0))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.emu_start(entry_addr, RET_ADDR, timeout=5_000_000)

    return uc.reg_read(UC_ARM_REG_R0), calls


CASES = [
    {"b6700_rets": [0]},
    {"fields": {0x9E: 10}, "flags_2c0ba8": {10: 0}},
    {"fields": {0x9E: 10, 0xA8: 11}, "flags_2c0ba8": {10: 1, 11: 1}},
    {"fields": {0xA0: 20}, "flags_2990bc": {20: 0}},
    {"fields": {0xA0: 20, 0xA2: 21}, "flags_2990bc": {20: 1, 21: 0}},
    {"fields": {0xA4: 22}, "flags_2990bc": {22: 0}},
    {"fields": {0xA6: 1}, "ret_247344": 4},
    {"fields": {0xA6: 1}, "ret_247344": 5},
    {"fields": {0xA6: 2}, "ret_247344": 3},
    {"fields": {0xA6: 2}, "ret_247344": 4},
    {"fields": {0xA6: 3}, "ret_247344": 2},
    {"fields": {0xA6: 3}, "ret_247344": 1},
    {"fields": {0xA6: 4}, "ret_24de30": 0},
    {"fields": {0xA6: 4}, "ret_24de30": 1},
    {"fields": {0xA6: 5}, "ret_24de30": 0},
    {"fields": {0xA6: 5}, "ret_24de30": 1},
    {"fields": {0xA6: 6, 0xAA: 30}, "flags_2990bc": {30: 1}},
    {"fields": {0xAC: 31}, "flags_2990bc": {31: 1}},
    {"b7": 0},
    {"b7": 4, "flags_2c0ba8": {}},
    {"b7": 4, "flags_2c0ba8": {0x674: 1}},
    {"b7": 4, "flags_2c0ba8": {0x678: 1}},
]


class TestScriptVmFunc00240b9c(unittest.TestCase):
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
            ("wrong_a8_sense", "script_vm_func_002c0ba8(fa8) != 0", "script_vm_func_002c0ba8(fa8) == 0"),
            ("wrong_case2_val", "script_vm_func_00247344() != 4", "script_vm_func_00247344() != 5"),
            ("wrong_case4_arg", "script_vm_func_0024de30(5)", "script_vm_func_0024de30(4)"),
            ("wrong_b7_bit", "(p2[7] & 4u)", "(p2[7] & 2u)"),
            ("skip_last_flag", "0x674u", "0x675u"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestScriptVmFunc00240b9c)
    result = unittest.TextTestRunner(verbosity=2).run(suite)
    if result.wasSuccessful():
        print(
            f"PASS: {len(CASES)} cases + 5/5 mutants "
            f"(candidate {TestScriptVmFunc00240b9c.cand_size} B)"
        )
    sys.exit(0 if result.wasSuccessful() else 1)
