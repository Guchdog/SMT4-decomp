#!/usr/bin/env python3
"""Differential test for engine_func_002c2be8 (0x002c2be8, 264B)."""

import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002c2be8.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002C2BE8
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0


def enable_vfp(uc: Uc) -> None:
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)


def parse_elf_sections_and_syms(data: bytes):
    e_shoff = struct.unpack_from("<I", data, 0x20)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    sections = [struct.unpack_from("<10I", data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = data[sections[e_shstrndx][4] : sections[e_shstrndx][4] + sections[e_shstrndx][5]]

    def get_str(tbl: bytes, idx: int) -> str:
        end = tbl.find(b"\x00", idx)
        return tbl[idx:end].decode("ascii", errors="replace")

    sec_by_name = {get_str(shstr, sh[0]): (idx, sh) for idx, sh in enumerate(sections)}
    symtab_sh = sec_by_name[".symtab"][1]
    strtab_sh = sec_by_name[".strtab"][1]
    strtab = data[strtab_sh[4] : strtab_sh[4] + strtab_sh[5]]
    sym_off, sym_sz, sym_entsize = symtab_sh[4], symtab_sh[5], symtab_sh[9]
    syms = {}
    for i in range(sym_sz // sym_entsize):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(
            "<IIIBBH", data, sym_off + i * sym_entsize
        )
        syms[i] = (get_str(strtab, st_name), st_value, st_size, st_info, st_shndx)
    return sec_by_name, syms


def load_cand_elf(elf_bytes: bytes):
    sec_by_name, syms = parse_elf_sections_and_syms(elf_bytes)
    text_idx, text_sh = sec_by_name[".text"]
    text_bytes = bytearray(elf_bytes[text_sh[4] : text_sh[4] + text_sh[5]])

    func_off = None
    func_size = None
    for _, (name, val, sz, _, shndx) in syms.items():
        if name == "engine_func_002c2be8" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_002c2be8 not found in .symtab")

    for sname, (_, sh) in sec_by_name.items():
        if not sname.startswith(".rel") or sh[7] != text_idx:
            continue
        rel_off, rel_sz = sh[4], sh[5]
        for off in range(rel_off, rel_off + rel_sz, 8):
            r_offset, r_info = struct.unpack_from("<II", elf_bytes, off)
            if not (func_off <= r_offset < func_off + func_size):
                continue
            raise RuntimeError(f"Unexpected relocation in engine_func_002c2be8: type={r_info & 0xFF}")

    return bytes(text_bytes), func_off, func_size


def run_func(code_bytes: bytes, entry_addr: int, rgba: tuple, cand_text: bytes = None) -> int:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)

    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(CAND_BASE, CAND_SIZE)
    if cand_text is not None:
        uc.mem_write(CAND_BASE, cand_text)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(0x00F00000, 0x00100000)

    uc.mem_write(DATA_BASE, struct.pack("<4f", *rgba))
    uc.reg_write(UC_ARM_REG_R0, DATA_BASE)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=10000)
    return uc.reg_read(UC_ARM_REG_R0)


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes())
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("zeros", (0.0, 0.0, 0.0, 0.0)),
        ("ones", (1.0, 1.0, 1.0, 1.0)),
        ("fractions", (0.5, 0.25, 0.75, 0.125)),
        ("clamp_out_of_range", (-0.5, 1.5, -100.0, 2.5)),
        ("round_edges", (0.001, 0.002, 0.998, 0.999)),
        ("mid_values", (0.2, 0.4, 0.6, 0.8)),
        ("infinities", (float("-inf"), float("inf"), -0.0, 1.0)),
    ]

    for label, rgba in scenarios:
        o_ret = run_func(code_bytes, FUNC_ADDR, rgba)
        c_ret = run_func(code_bytes, cand_entry, rgba, cand_text)
        if o_ret != c_ret:
            print(f"DIFF FAIL [{label}]: orig=0x{o_ret:08x} cand=0x{c_ret:08x}")
            return 1
        print(f"PASS [{label}]: 0x{c_ret:08x}")

    # 5 negative mutation controls
    mutations = []
    # Mut 1..3: corrupt orr shift packing instructions
    orr_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FE00000) == 0x01800000
    ]
    if len(orr_offs) < 3:
        print(f"Expected >= 3 orr insns, got {len(orr_offs)}")
        return 1
    for i in range(3):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + orr_offs[i], 0xE1A00000)
        mutations.append((f"mut{i+1}_skip_orr_{i}", bytes(m), (0.2, 0.4, 0.6, 0.8)))

    # Mut 4: corrupt float constant 0.5f -> 0.0f in literal pool
    m4 = bytearray(cand_text)
    f05_off = m4.find(struct.pack("<f", 0.5), func_off, func_off + func_size)
    if f05_off < 0:
        print("Could not find 0.5f literal for mut4")
        return 1
    struct.pack_into("<f", m4, f05_off, 0.0)
    mutations.append(("mut4_zero_half_const", bytes(m4), (0.002, 0.4, 0.6, 0.8)))

    # Mut 5: corrupt float constant 255.0f -> 0.0f in literal pool
    m5 = bytearray(cand_text)
    f255_off = m5.find(struct.pack("<f", 255.0), func_off, func_off + func_size)
    if f255_off < 0:
        print("Could not find 255.0f literal for mut5")
        return 1
    struct.pack_into("<f", m5, f255_off, 0.0)
    mutations.append(("mut5_zero_255_const", bytes(m5), (0.2, 0.4, 0.6, 0.8)))

    for mname, mtext, rgba in mutations:
        o_ret = run_func(code_bytes, FUNC_ADDR, rgba)
        m_ret = run_func(code_bytes, cand_entry, rgba, mtext)
        if m_ret == o_ret:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched (0x{m_ret:08x})!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch (orig=0x{o_ret:08x}, mut=0x{m_ret:08x})")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
