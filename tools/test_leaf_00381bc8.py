#!/usr/bin/env python3
"""Differential test for engine_func_00381bc8 (0x00381bc8, 264B)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_00381bc8.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00381BC8
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09001000
CALLEE_ADDR = 0x002C0BCC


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
        if name == "engine_func_00381bc8" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_00381bc8 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, mask: int, alt: int, last: int, pick: int,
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

    init = bytearray(16)
    init[8] = mask
    init[9] = alt
    init[10] = last
    uc.mem_write(SELF_ADDR, bytes(init))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address == CALLEE_ADDR:
            calls.append(uc_inst.reg_read(UC_ARM_REG_R0))
            uc_inst.reg_write(UC_ARM_REG_R0, pick & 0xFFFFFFFF)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=20000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    end_bytes = bytes(uc.mem_read(SELF_ADDR + 8, 3))
    return ret, end_bytes, calls


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, func_off, func_size = load_cand_elf(
        CAND_OBJ.read_bytes(), {"engine_func_002c0bcc": CALLEE_ADDR}
    )
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("reset_0x0f_pick_0", 0x0F, 0x00, 0, 0),
        ("mask_0x03_pick_1_alt", 0x03, 0x08, 0, 1),
        ("wrap_around", 0x05, 0x00, 3, 2),
        ("pick_2_no_repeat", 0x00, 0x00, 2, 2),
        ("alt_zero", 0x0E, 0x0E, 1, 0),
        ("upper_mask_bits", 0x10, 0x02, 0, 1),
    ]

    for label, mask, alt, last, pick in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, mask, alt, last, pick)
        c_res = run_func(code_bytes, cand_entry, mask, alt, last, pick, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret={c_res[0]} end={c_res[1].hex()}")

    # 5 negative mutation controls
    mutations = []
    # Mut 1: NOP out bl engine_func_002c0bcc
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if not bl_offs:
        print("No bl insn found")
        return 1
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_rng", bytes(m1), (0x00, 0x00, 2, 2)))

    # Mut 2: change cmp rX, #0xf -> #0xe (break reset_0x0f)
    m2 = bytearray(cand_text)
    patched_cmp = False
    for off in range(0, min(func_size, 48), 4):
        w = struct.unpack_from("<I", m2, func_off + off)[0]
        if (w & 0x0FF0FFFF) == 0x0350000F:  # cmp rX, #0xf
            struct.pack_into("<I", m2, func_off + off, (w & 0xFFFFFF00) | 0x0E)
            patched_cmp = True
            break
    if not patched_cmp:
        print("Could not find cmp #0xf for mut2")
        return 1
    mutations.append(("mut2_wrong_0f_reset", bytes(m2), (0x0F, 0x00, 0, 0)))

    # Mut 3: change movne r0, #5 / moveq ... (#5 -> #4)
    m3 = bytearray(cand_text)
    patched_5 = False
    for off in range(0, func_size, 4):
        w = struct.unpack_from("<I", m3, func_off + off)[0]
        if (w & 0x0FFF0FFF) == 0x03A00005:  # movCOND rX, #5
            struct.pack_into("<I", m3, func_off + off, (w & 0xFFFFFF00) | 0x04)
            patched_5 = True
            break
    if not patched_5:
        print("Could not find mov #5 for mut3")
        return 1
    mutations.append(("mut3_wrong_alt_ret_5", bytes(m3), (0x03, 0x08, 0, 1)))

    # Mut 4: NOP out strb storing self[8] (or last strb before pop)
    m4 = bytearray(cand_text)
    strb_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m4, func_off + off)[0] & 0x0E500000) == 0x04400000
    ]
    if not strb_offs:
        print("Could not find strb for mut4")
        return 1
    struct.pack_into("<I", m4, func_off + strb_offs[-1], 0xE1A00000)
    mutations.append(("mut4_skip_last_strb", bytes(m4), (0x03, 0x08, 0, 1)))

    # Mut 5: NOP out first strb (self[8]=0 or self[10]=i)
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + strb_offs[0], 0xE1A00000)
    mutations.append(("mut5_skip_first_strb", bytes(m5), (0x0F, 0x00, 0, 0)))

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
