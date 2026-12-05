#!/usr/bin/env python3
"""Differential test for camp_func_0033d4dc (0x0033d4dc, 316B)."""

import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0033d4dc.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0033D4DC
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000000
SRC_ADDR = 0x09002000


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
        if name == "camp_func_0033d4dc" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("camp_func_0033d4dc not found in .symtab")

    return bytes(text_bytes), func_off, func_size


def run_func(code_bytes: bytes, entry_addr: int, count: int, items, cand_text: bytes = None):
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

    uc.mem_write(SELF_ADDR, b"\x55" * 0x400)
    uc.mem_write(SRC_ADDR, b"\x00" * (16 * 24))
    for i, (f40, kind, val, bits, tag) in enumerate(items):
        off = i * 24
        uc.mem_write(SRC_ADDR + off + 0x00, struct.pack("<I", tag))
        uc.mem_write(SRC_ADDR + off + 0x04, struct.pack("<B", f40))
        uc.mem_write(SRC_ADDR + off + 0x08, struct.pack("<I", kind))
        uc.mem_write(SRC_ADDR + off + 0x0C, struct.pack("<i", val))
        uc.mem_write(SRC_ADDR + off + 0x10, struct.pack("<H", bits))
        uc.mem_write(SRC_ADDR + off + 0x14, struct.pack("<I", 0x9900 + i))

    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_R1, SRC_ADDR)
    uc.reg_write(UC_ARM_REG_R2, count & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    return bytes(uc.mem_read(SELF_ADDR, 0x310))


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes())
    cand_entry = CAND_BASE + func_off

    items_2 = [
        (1, 1, 5, 0x0505, 0x1111),
        (1, 2, 7, 0x0803, 0x2222),
    ]
    items_12 = [
        (1 if i % 2 == 0 else 0, 1 if i % 3 == 0 else 0, i - 2, (1 << (i % 11)) | 1, 0xA00 + i)
        for i in range(12)
    ]

    scenarios = [
        ("count_zero", 0, items_2),
        ("count_2_mixed", 2, items_2),
        ("count_clamp_12_to_9", 12, items_12),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]")
            return 1
        c_2f4, c_2f8, c_2fc = struct.unpack_from("<Iii", c_res, 0x2F4)
        print(f"PASS [{label}]: count={c_2f4} max1+1={c_2f8} max2+1={c_2fc}")

    # 5 negative mutation controls
    branch_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0E000000) == 0x0A000000
    ]
    strb_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0C500000) == 0x04400000
    ]
    if len(branch_offs) < 4 or len(strb_offs) < 1:
        print(f"Expected >= 4 branches and >= 1 strb, got br={len(branch_offs)} strb={len(strb_offs)}")
        return 1

    mutations = []
    # Mut 1: skip clamp branch/movhi
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + branch_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_br0", bytes(m1), (0, items_2)))

    # Mut 2: skip branch_offs[1]
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + branch_offs[1], 0xE1A00000)
    mutations.append(("mut2_skip_br1", bytes(m2), (2, items_2)))

    # Mut 3: skip branch_offs[2]
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + branch_offs[2], 0xE1A00000)
    mutations.append(("mut3_skip_br2", bytes(m3), (2, items_2)))

    # Mut 4: skip last branch
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + branch_offs[-1], 0xE1A00000)
    mutations.append(("mut4_skip_last_br", bytes(m4), (2, items_2)))

    # Mut 5: skip strb slot[0x38] = 1
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + strb_offs[0], 0xE1A00000)
    mutations.append(("mut5_skip_strb38", bytes(m5), (2, items_2)))

    for mname, mtext, args in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        try:
            m_res = run_func(code_bytes, cand_entry, *args, cand_text=mtext)
        except Exception as exc:
            print(f"NEG PASS [{mname}]: trapped as expected ({exc})")
            continue
        if m_res == o_res:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
