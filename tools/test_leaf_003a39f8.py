#!/usr/bin/env python3
"""Differential test for ui_func_003a39f8 (0x003a39f8, 312B)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003a39f8.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003A39F8
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

G_PTR_ADDR = 0x0044EA00
G_OBJ_ADDR = 0x09000000
SELF_ADDR = 0x09002000
FAKE_NOTIFY_FN = 0x00F00100

CALLEES = {
    0x002C3BA8: "ui_func_002c3ba8",
    0x002BEF14: "script_vm_func_002bef14",
    0x002C5F7C: "ui_func_002c5f7c",
    0x002BF41C: "battle_func_002bf41c",
    0x002857F4: "ui_func_002857f4",
    0x002C1B64: "ui_func_002c1b64",
    0x002C1ABC: "ui_func_002c1abc",
    FAKE_NOTIFY_FN: "notify_fn",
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
        if name == "ui_func_003a39f8" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("ui_func_003a39f8 not found in .symtab")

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
            if sym_name in addr_map:
                target = addr_map[sym_name]
            elif sym_shndx == text_idx:
                target = CAND_BASE + sym_val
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


def run_func(code_bytes: bytes, entry_addr: int, mode: int, prev_val: int,
             new_val: int, flag18: int, f1: int, f2: int, cand_text: bytes = None):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)

    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(CAND_BASE, CAND_SIZE)
    if cand_text is not None:
        uc.mem_write(CAND_BASE, cand_text)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE + 0x10000)
    uc.mem_map(0x00F00000, 0x00100000)

    uc.mem_write(G_PTR_ADDR, struct.pack("<I", G_OBJ_ADDR))
    uc.mem_write(G_OBJ_ADDR, b"\x00" * 0x1400)
    stk = G_OBJ_ADDR + 0x124C
    uc.mem_write(stk + 0x00, struct.pack("<I", 1))
    uc.mem_write(stk + 0x08 + 4, struct.pack("<I", prev_val))
    uc.mem_write(stk + 0x18, struct.pack("<B", flag18))
    uc.mem_write(stk + 0x1C, struct.pack("<I", FAKE_NOTIFY_FN))

    uc.mem_write(SELF_ADDR, b"\x00" * 0x16000)
    uc.mem_write(SELF_ADDR + 4, struct.pack("<i", mode))
    uc.mem_write(SELF_ADDR + 0x15D40, struct.pack("<I", f1))
    uc.mem_write(SELF_ADDR + 0x15D44, struct.pack("<I", f2))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            if address == 0x002C3BA8:
                calls.append(("ui_func_002c3ba8", r0))
            elif address == 0x002BEF14:
                calls.append(("script_vm_func_002bef14",))
            elif address == 0x002C5F7C:
                calls.append(("ui_func_002c5f7c", r0, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, new_val)
            elif address == 0x002BF41C:
                calls.append(("battle_func_002bf41c", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 != 0 else 0)
            elif address == 0x002857F4:
                calls.append(("ui_func_002857f4", r0, r1, r2))
            elif address in (0x002C1B64, 0x002C1ABC, FAKE_NOTIFY_FN):
                calls.append((CALLEES[address], r0))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    stk_mem = bytes(uc.mem_read(stk, 0x24))
    return calls, stk_mem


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
        ("mode_zero", 0, 10, 20, 0, 100, 200),
        ("mode_18", 18, 10, 20, 0, 100, 200),
        ("mode5_diff_both", 5, 10, 20, 0, 100, 200),
        ("mode5_same_flag0_f2", 5, 20, 20, 0, 0, 200),
        ("mode5_same_flag1_f1", 5, 20, 20, 1, 100, 0),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res[0]}\n  cand={c_res[0]}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])}")

    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    branch_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0E000000) == 0x0A000000
    ]
    if len(bl_offs) < 8 or len(branch_offs) < 2:
        print(f"Expected >= 8 bl and >= 2 branches, got bl={len(bl_offs)} br={len(branch_offs)}")
        return 1

    mutations = []
    # Mut 1: skip ui_func_002c3ba8
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_c3ba8", bytes(m1), (5, 10, 20, 0, 100, 200)))

    # Mut 2: skip ui_func_002c5f7c
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offs[2], 0xE1A00000)
    mutations.append(("mut2_skip_c5f7c", bytes(m2), (5, 10, 20, 0, 100, 200)))

    # Mut 3: skip ui_func_002857f4
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offs[4], 0xE1A00000)
    mutations.append(("mut3_skip_2857f4", bytes(m3), (5, 10, 20, 0, 100, 200)))

    # Mut 4: skip ui_func_002c1b64
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + bl_offs[-1], 0xE1A00000)
    mutations.append(("mut4_skip_c1b64", bytes(m4), (5, 10, 20, 0, 100, 200)))

    # Mut 5: skip tail call ui_func_002c1abc
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + branch_offs[-1], 0xE12FFF1E)  # bx lr
    mutations.append(("mut5_skip_c1abc", bytes(m5), (5, 10, 20, 0, 100, 200)))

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
