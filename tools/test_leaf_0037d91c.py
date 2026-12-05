#!/usr/bin/env python3
"""Differential test for func_0037d91c (0x0037d91c, 280B)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0037d91c.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0037D91C
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000100
VTABLE_ADDR = 0x09000300
VT_STEP = 0x00F10000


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

    rodata_base = CAND_BASE + 0x40000
    rodata_bytes = bytearray()
    rodata_offsets = {}
    for sname, (idx, sh) in sec_by_name.items():
        if sname.startswith(".rodata"):
            while len(rodata_bytes) % 16 != 0:
                rodata_bytes.append(0)
            rodata_offsets[idx] = rodata_base + len(rodata_bytes)
            rodata_bytes.extend(elf_bytes[sh[4] : sh[4] + sh[5]])

    func_off = None
    func_size = None
    for _, (name, val, sz, _, shndx) in syms.items():
        if name == "func_0037d91c" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("func_0037d91c not found in .symtab")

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
            elif sym_shndx in rodata_offsets:
                target = rodata_offsets[sym_shndx] + sym_val
            else:
                raise RuntimeError(f"Unresolved reloc symbol: {sym_name}")

            insn_addr = CAND_BASE + r_offset
            insn = struct.unpack_from("<I", text_bytes, r_offset)[0]
            if r_type == 2:
                struct.pack_into("<I", text_bytes, r_offset, (insn + target) & 0xFFFFFFFF)
            elif r_type == 43:  # R_ARM_MOVW_ABS_NC
                val = target
                insn = (insn & 0xFFF0F000) | (((val >> 12) & 0xF) << 16) | (val & 0xFFF)
                struct.pack_into("<I", text_bytes, r_offset, insn)
            elif r_type == 44:  # R_ARM_MOVT_ABS
                val = (target >> 16) & 0xFFFF
                insn = (insn & 0xFFF0F000) | (((val >> 12) & 0xF) << 16) | (val & 0xFFF)
                struct.pack_into("<I", text_bytes, r_offset, insn)
            else:
                raise RuntimeError(f"Unsupported reloc type {r_type} for {sym_name}")

    return bytes(text_bytes), bytes(rodata_bytes), rodata_base, func_off, func_size


def run_func(code_bytes: bytes, rodata_bytes: bytes, rodata_base: int, entry_addr: int,
             flag5: int, flag4a: int, c4: int, timer: int, f20: int,
             pairs: tuple, step_mode: str, cand_text: bytes = None):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)

    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(CAND_BASE, CAND_SIZE)
    if cand_text is not None:
        uc.mem_write(CAND_BASE, cand_text)
    if rodata_bytes:
        uc.mem_write(rodata_base, rodata_bytes)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(0x00F00000, 0x00100000)

    uc.mem_write(VTABLE_ADDR, struct.pack("<3I", 0, 0, VT_STEP))
    uc.mem_write(SELF_ADDR, b"\x00" * 0x100)
    uc.mem_write(SELF_ADDR, struct.pack("<I", VTABLE_ADDR))
    uc.mem_write(SELF_ADDR + 5, struct.pack("<B", flag5))
    uc.mem_write(SELF_ADDR + 0x20, struct.pack("<I", f20))
    uc.mem_write(SELF_ADDR + 0x44, struct.pack("<i", timer))
    uc.mem_write(SELF_ADDR + 0x4A, struct.pack("<B", flag4a))
    uc.mem_write(SELF_ADDR + 0xC4, struct.pack("<I", c4))

    for off, (lim, cur) in zip((0x6E, 0x74, 0x7A, 0x80), pairs):
        uc.mem_write(SELF_ADDR + off, struct.pack("<2h", lim, cur))

    step_calls = [0]

    def hook_code(uc_inst, address, size, user_data):
        if address == VT_STEP:
            step_calls[0] += 1
            if step_mode == "ret_1":
                uc_inst.reg_write(UC_ARM_REG_R0, 1)
            elif step_mode == "set_timer_on_2":
                if step_calls[0] >= 2:
                    uc_inst.mem_write(SELF_ADDR + 0x44, struct.pack("<i", 2))
                uc_inst.reg_write(UC_ARM_REG_R0, 0)
            else:
                uc_inst.reg_write(UC_ARM_REG_R0, 0)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_R1, 0x12345678)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=500000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_pairs = tuple(
        struct.unpack("<2h", uc.mem_read(SELF_ADDR + off, 4))
        for off in (0x6E, 0x74, 0x7A, 0x80)
    )
    out_44 = struct.unpack("<i", uc.mem_read(SELF_ADDR + 0x44, 4))[0]
    out_4a = uc.mem_read(SELF_ADDR + 0x4A, 1)[0]
    return ret, step_calls[0], out_pairs, out_44, out_4a


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, rodata_bytes, rodata_base, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes())
    cand_entry = CAND_BASE + func_off

    default_pairs = ((10, 5), (5, 5), (-1, -5), (10, 12))
    scenarios = [
        ("disabled_flag5", 0, 1, 1, 5, 1, default_pairs, "ret_0"),
        ("flag4a_c4_nonzero", 1, 1, 1, 5, 1, default_pairs, "ret_0"),
        ("timer_gt_1", 1, 1, 0, 3, 1, default_pairs, "ret_0"),
        ("timer_to_0_no_20", 1, 0, 0, 1, 0, default_pairs, "ret_0"),
        ("step_sets_timer", 1, 0, 0, 0, 1, default_pairs, "set_timer_on_2"),
        ("step_returns_1", 1, 0, 0, 0, 1, default_pairs, "ret_1"),
        ("iters_overflow_10000", 1, 0, 0, 0, 1, default_pairs, "ret_0"),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, b"", 0, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, rodata_bytes, rodata_base, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret=0x{c_res[0]:08x} steps={c_res[1]}")

    # 5 negative mutation controls
    mutations = []
    # Mut 1: skip vtable blx
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if not blx_offs:
        print("No blx insn found")
        return 1
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_step_blx", bytes(m1), (1, 0, 0, 0, 1, default_pairs, "ret_1")))

    # Mut 2: invert first branch (self[5] == 0)
    m2 = bytearray(cand_text)
    patched = False
    for off in range(0, min(func_size, 32), 4):
        w = struct.unpack_from("<I", m2, func_off + off)[0]
        if (w & 0x0F000000) == 0x0A000000:
            cond = (w >> 28) & 0xF
            struct.pack_into("<I", m2, func_off + off, (w & 0x0FFFFFFF) | ((cond ^ 1) << 28))
            patched = True
            break
    if not patched:
        print("Could not find branch for mut2")
        return 1
    mutations.append(("mut2_invert_flag5", bytes(m2), (0, 1, 1, 5, 1, default_pairs, "ret_0")))

    # Mut 3: skip strh (counter pair increment)
    m3 = bytearray(cand_text)
    strh_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m3, func_off + off)[0] & 0x0E1000F0) == 0x000000B0
    ]
    if not strh_offs:
        print("Could not find strh for mut3")
        return 1
    struct.pack_into("<I", m3, func_off + strh_offs[0], 0xE1A00000)
    mutations.append(("mut3_skip_pair_inc", bytes(m3), (1, 1, 1, 5, 1, default_pairs, "ret_0")))

    # Mut 4: skip strb (clearing self[0x4A])
    m4 = bytearray(cand_text)
    strb_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m4, func_off + off)[0] & 0x0E500000) == 0x04400000
    ]
    if not strb_offs:
        print("Could not find strb for mut4")
        return 1
    struct.pack_into("<I", m4, func_off + strb_offs[0], 0xE1A00000)
    mutations.append(("mut4_skip_clear_4a", bytes(m4), (1, 1, 0, 3, 1, default_pairs, "ret_0")))

    # Mut 5: corrupt mvn r0, #0 (-1) -> mov r0, #1
    m5 = bytearray(cand_text)
    mvn_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m5, func_off + off)[0] & 0x0FFF0FFF) == 0x03E00000
    ]
    if not mvn_offs:
        print("Could not find mvn #0 for mut5")
        return 1
    struct.pack_into("<I", m5, func_off + mvn_offs[0], 0xE3A00001)
    mutations.append(("mut5_corrupt_ret_neg1", bytes(m5), (1, 0, 0, 0, 1, default_pairs, "ret_1")))

    for mname, mtext, args in mutations:
        o_res = run_func(code_bytes, b"", 0, FUNC_ADDR, *args)
        m_res = run_func(code_bytes, rodata_bytes, rodata_base, cand_entry, *args, cand_text=mtext)
        if m_res == o_res:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
