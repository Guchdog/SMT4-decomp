#!/usr/bin/env python3
"""Differential test for ui_func_002d5854 (0x002d5854, 264B)."""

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
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_S3,
    UC_ARM_REG_S4,
    UC_ARM_REG_S5,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002d5854.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002D5854
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

CALLEES = {
    0x002B03B0: "ui_func_002b03b0",
    0x002575FC: "ui_func_002575fc",
    0x0025B988: "ui_func_0025b988",
}


def enable_vfp(uc: Uc) -> None:
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)


def f2bits(f: float) -> int:
    return struct.unpack("<I", struct.pack("<f", f))[0]


def bits2f(b: int) -> float:
    return struct.unpack("<f", struct.pack("<I", b & 0xFFFFFFFF))[0]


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
        if name == "ui_func_002d5854" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("ui_func_002d5854 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, p0: int, p1: int,
             x0: float, y0: float, x1: float, y1: float, z: float, width: float,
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

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            if address == 0x002B03B0:
                calls.append(("ui_func_002b03b0",))
            elif address == 0x002575FC:
                r0 = uc_inst.reg_read(UC_ARM_REG_R0)
                s0 = round(bits2f(uc_inst.reg_read(UC_ARM_REG_S0)), 5)
                s1 = round(bits2f(uc_inst.reg_read(UC_ARM_REG_S1)), 5)
                s2 = round(bits2f(uc_inst.reg_read(UC_ARM_REG_S2)), 5)
                calls.append(("ui_func_002575fc", r0, s0, s1, s2))
            elif address == 0x0025B988:
                calls.append(("ui_func_0025b988",))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, p0)
    uc.reg_write(UC_ARM_REG_R1, p1)
    uc.reg_write(UC_ARM_REG_S0, f2bits(x0))
    uc.reg_write(UC_ARM_REG_S1, f2bits(y0))
    uc.reg_write(UC_ARM_REG_S2, f2bits(x1))
    uc.reg_write(UC_ARM_REG_S3, f2bits(y1))
    uc.reg_write(UC_ARM_REG_S4, f2bits(z))
    uc.reg_write(UC_ARM_REG_S5, f2bits(width))
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=20000)
    return calls


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items()}
    addr_map["sqrtf"] = 0x00F10000
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes(), addr_map)
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("zero_len", 0x100, 0x200, 10.0, 20.0, 10.0, 20.0, 0.5, 4.0),
        ("no_swap_345", 0x100, 0x200, 10.0, 20.0, 6.0, 23.0, 1.5, 5.0),
        ("swap_by_x", 0x100, 0x200, 6.0, 20.0, 10.0, 23.0, 1.5, 5.0),
        ("swap_by_y", 0x100, 0x200, 10.0, 25.0, 6.0, 20.0, 2.0, 3.0),
        ("neg_width", 0x111, 0x222, 5.0, 1.0, 2.0, 5.0, -1.0, -2.5),
    ]

    for label, *args in scenarios:
        o_calls = run_func(code_bytes, FUNC_ADDR, *args)
        c_calls = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_calls != c_calls:
            print(f"DIFF FAIL [{label}]:\n  orig={o_calls}\n  cand={c_calls}")
            return 1
        print(f"PASS [{label}]: calls={len(c_calls)}")

    # 5 negative mutation controls
    branch_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0E000000) == 0x0A000000
    ]
    # Pick bl/b instructions
    bl_offs = [
        off for off in branch_offs
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0xFF000000) in (0xEB000000, 0xEA000000)
    ]
    if len(bl_offs) < 5:
        print(f"Expected >= 5 bl/b insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Mut 1..5: NOP out bl/b calls
    for idx, name in enumerate(["skip_begin", "skip_v0", "skip_v1", "skip_v2", "skip_v3"]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[idx], 0xE1A00000)
        mutations.append((f"mut{idx+1}_{name}", bytes(m), (0x100, 0x200, 10.0, 20.0, 6.0, 23.0, 1.5, 5.0)))

    for mname, mtext, args in mutations:
        o_calls = run_func(code_bytes, FUNC_ADDR, *args)
        m_calls = run_func(code_bytes, cand_entry, *args, cand_text=mtext)
        if m_calls == o_calls:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
