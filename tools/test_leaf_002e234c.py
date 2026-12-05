#!/usr/bin/env python3
"""Differential test for func_002e234c (0x002e234c, 264B)."""

import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002e234c.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002E234C
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

OBJ_ADDR = 0x09001000
G_PTR_ADDR = 0x0043E278
G_ADDR = 0x09002000
CALLEE_ADDR = 0x0024AE90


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


def load_cand_elf(elf_bytes: bytes, addr_map: dict):
    sec_by_name, syms = parse_elf_sections_and_syms(elf_bytes)
    text_idx, text_sh = sec_by_name[".text"]
    text_bytes = bytearray(elf_bytes[text_sh[4] : text_sh[4] + text_sh[5]])

    func_off = None
    func_size = None
    for _, (name, val, sz, _, shndx) in syms.items():
        if name == "func_002e234c" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("func_002e234c not found in .symtab")

    for sname, (_, sh) in sec_by_name.items():
        if not sname.startswith(".rel") or sh[7] != text_idx:
            continue
        rel_off, rel_sz = sh[4], sh[5]
        for off in range(rel_off, rel_off + rel_sz, 8):
            r_offset, r_info = struct.unpack_from("<II", elf_bytes, off)
            if not (func_off <= r_offset < func_off + func_size):
                continue
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            sym_name, sym_val, _, _, sym_shndx = syms[r_sym]
            if sym_shndx == text_idx:
                target = CAND_BASE + sym_val
            elif sym_name in addr_map:
                target = addr_map[sym_name]
            else:
                raise RuntimeError(f"Unresolved reloc symbol: {sym_name}")

            insn_addr = CAND_BASE + r_offset
            insn = struct.unpack_from("<I", text_bytes, r_offset)[0]
            if r_type in (28, 29):
                imm24 = ((target - insn_addr - 8) >> 2) & 0xFFFFFF
                insn = (insn & 0xFF000000) | imm24
                struct.pack_into("<I", text_bytes, r_offset, insn)
            else:
                raise RuntimeError(f"Unsupported reloc type {r_type} for {sym_name}")

    return bytes(text_bytes), func_off, func_size


def run_func(code_bytes: bytes, entry_addr: int, c0: int, c1: int, alpha: int,
             cand_text: bytes = None):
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

    uc.mem_write(OBJ_ADDR, b"\xAA" * 0x100)
    uc.mem_write(G_ADDR, b"\x55" * 0x1000)
    uc.mem_write(G_PTR_ADDR, struct.pack("<I", G_ADDR))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address == CALLEE_ADDR:
            calls.append(uc_inst.reg_read(UC_ARM_REG_R0))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, OBJ_ADDR)
    uc.reg_write(UC_ARM_REG_R1, c0)
    uc.reg_write(UC_ARM_REG_R2, c1)
    uc.reg_write(UC_ARM_REG_R3, alpha)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=20000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    obj_mem = bytes(uc.mem_read(OBJ_ADDR + 0x5C, 0x24))
    g_mem = bytes(uc.mem_read(G_ADDR + 0xE80, 0x60))
    return ret, calls, obj_mem, g_mem


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, func_off, func_size = load_cand_elf(
        CAND_OBJ.read_bytes(), {"func_0024ae90": CALLEE_ADDR}
    )
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("basic_rgba", 0x11223344, 0x55667788, 0x99),
        ("zeros", 0x00000000, 0x00000000, 0x00),
        ("high_alpha_bits", 0xAABBCCDD, 0x12345678, 0xDEAD00FF),
        ("ff_colors", 0xFFFFFFFF, 0xFFFFFF00, 0x40),
        ("mixed", 0x01020304, 0xF1F2F3F4, 0x00),
    ]

    for label, c0, c1, alpha in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, c0, c1, alpha)
        c_res = run_func(code_bytes, cand_entry, c0, c1, alpha, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret=0x{c_res[0]:08x}")

    # 5 negative mutation controls
    mutations = []
    # Mut 1: NOP out bl func_0024ae90
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if not bl_offs:
        print("No bl insn found")
        return 1
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_callee", bytes(m1)))

    # Mut 2: corrupt 403.0f -> 0.0f
    m2 = bytearray(cand_text)
    f403_off = m2.find(struct.pack("<f", 403.0), func_off, func_off + func_size)
    if f403_off < 0:
        print("Could not find 403.0f")
        return 1
    struct.pack_into("<f", m2, f403_off, 0.0)
    mutations.append(("mut2_zero_403", bytes(m2)))

    # Mut 3: NOP out a str instruction (e.g., store to g+0xE90 / g+0xEC8)
    m3 = bytearray(cand_text)
    str_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m3, func_off + off)[0] & 0x0E500000) == 0x04000000
    ]
    if not str_offs:
        print("Could not find str")
        return 1
    struct.pack_into("<I", m3, func_off + str_offs[-1], 0xE1A00000)
    mutations.append(("mut3_skip_str", bytes(m3)))

    # Mut 4: NOP out first str instruction (words[0x5C/4] store)
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + str_offs[0], 0xE1A00000)
    mutations.append(("mut4_skip_first_str", bytes(m4)))

    # Mut 5: NOP out a strb (0x04500000 -> strb has bits [27:26]=01, [22]=1, [20]=0)
    m5 = bytearray(cand_text)
    strb_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m5, func_off + off)[0] & 0x0E500000) == 0x04400000
    ]
    if not strb_offs:
        print("Could not find strb")
        return 1
    struct.pack_into("<I", m5, func_off + strb_offs[0], 0xE1A00000)
    mutations.append(("mut5_skip_strb", bytes(m5)))

    for mname, mtext in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, 0x11223344, 0x55667788, 0x99)
        m_res = run_func(code_bytes, cand_entry, 0x11223344, 0x55667788, 0x99, mtext)
        if m_res == o_res:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
