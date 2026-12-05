#!/usr/bin/env python3
"""Differential test for func_0031a858 (0x0031a858, 272B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0031a858.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0031A858
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09001000
POBJ_ADDR = 0x09001200
R5_ADDR = 0x09001400
R6_ADDR = 0x09001600
G_ADDR = 0x004EA81C

CALLEES = {
    0x002698F4: "func_002698f4",
    0x00246DF8: "func_00246df8",
    0x00246D40: "func_00246d40",
    0x00246D94: "func_00246d94",
    0x00246C68: "engine_func_00246c68",
    0x00256C90: "ui_func_00256c90",
}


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
        if name == "func_0031a858" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("func_0031a858 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, v0: int, v1: int, flag56: int,
             init_flags: int, arg28: int, color_ret: int, cand_text: bytes = None):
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

    uc.mem_write(SELF_ADDR, b"\x00" * 0x80)
    uc.mem_write(SELF_ADDR + 0x30, struct.pack("<5I", 0xAAAA0001, v0, 0, POBJ_ADDR, R6_ADDR))
    uc.mem_write(POBJ_ADDR + 4, struct.pack("<I", R5_ADDR))
    uc.mem_write(R5_ADDR, b"\x00" * 0x80)
    uc.mem_write(R5_ADDR, struct.pack("<H", init_flags))
    uc.mem_write(R6_ADDR, b"\x00" * 0x80)
    uc.mem_write(R6_ADDR + 0x28, struct.pack("<I", arg28))
    uc.mem_write(R6_ADDR + 0x34, struct.pack("<I", v1))
    uc.mem_write(R6_ADDR + 0x56, struct.pack("<B", flag56))

    uc.mem_write(G_ADDR + 0x100, struct.pack("<4I", 0x11111111, 0x22222222, 0x33333333, 0x44444444))
    uc.mem_write(G_ADDR + 0x110, b"\x00" * 16)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002698F4:
                calls.append(("func_002698f4", r0, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, 0xBBBB0002)
            elif address == 0x00246DF8:
                g_copy = bytes(uc_inst.mem_read(G_ADDR + 0x110, 16))
                calls.append(("func_00246df8", r0, g_copy))
            elif address == 0x00246D40:
                calls.append(("func_00246d40",))
            elif address == 0x00246D94:
                calls.append(("func_00246d94",))
                uc_inst.reg_write(UC_ARM_REG_R0, color_ret & 0xFFFFFFFF)
            elif address == 0x00246C68:
                color_stored = struct.unpack("<I", uc_inst.mem_read(R5_ADDR + 0x50, 4))[0]
                calls.append(("engine_func_00246c68", r0, r1, r2, r3, color_stored))
            elif address == 0x00256C90:
                flags_now = struct.unpack("<H", uc_inst.mem_read(R5_ADDR, 2))[0]
                calls.append(("ui_func_00256c90", r0, r1 & 0xFFFF, flags_now))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    r5_flags = struct.unpack("<H", uc.mem_read(R5_ADDR, 2))[0]
    r5_color = struct.unpack("<I", uc.mem_read(R5_ADDR + 0x50, 4))[0]
    g_dst = bytes(uc.mem_read(G_ADDR + 0x110, 16))
    return calls, r5_flags, r5_color, g_dst


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items()}
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes(), addr_map)
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("early_exit", 10, 5, 1, 0x0000, 0x1234, 0x11223344),
        ("v1_zero_runs", 10, 0, 1, 0x0000, 0x12345678, 0xAABBCCDD),
        ("v0_eq_v1_flag0", 5, 5, 0, 0xFFFF, 0xABCD, 0x55667788),
        ("v0_lt_v1_flag1", 2, 8, 1, 0x0055, 0x0001, 0x11223344),
    ]

    for label, v0, v1, flag56, init_flags, arg28, color_ret in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, v0, v1, flag56, init_flags, arg28, color_ret)
        c_res = run_func(code_bytes, cand_entry, v0, v1, flag56, init_flags, arg28, color_ret, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])} flags=0x{c_res[1]:04x}")

    # 5 negative mutation controls
    branch_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0E000000) == 0x0A000000
    ]
    bl_offs = [
        off for off in branch_offs
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0xFF000000) in (0xEB000000, 0xEA000000)
    ]
    if len(bl_offs) < 6:
        print(f"Expected >= 6 bl/b insns, got {len(bl_offs)}")
        return 1

    mutations = []
    for idx, (bl_i, mname) in enumerate([
        (1, "skip_df8_first"),
        (2, "skip_df8_second"),
        (3, "skip_d40"),
        (5, "skip_c68"),
        (6, "skip_tail_c90"),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+1}_{mname}", bytes(m)))

    for mname, mtext in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, 2, 8, 1, 0x0055, 0x0001, 0x11223344)
        try:
            m_res = run_func(code_bytes, cand_entry, 2, 8, 1, 0x0055, 0x0001, 0x11223344, mtext)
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
