#!/usr/bin/env python3
"""Differential test for ui_func_002f74ec (0x002f74ec, 288B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002f74ec.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002F74EC
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

MGR_ADDR = 0x09000000
ENTRIES_ADDR = 0x09006000
FALLBACK_OBJ_ADDR = 0x09010000

CALLEES = {
    0x00296F60: "engine_func_00296f60",
    0x00249BAC: "ui_func_00249bac",
    0x00249B54: "func_00249b54",
    0x00293C98: "ui_func_00293c98",
    0x00249B0C: "battle_func_00249b0c",
    0x0028DF54: "battle_func_0028df54",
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
        if name == "ui_func_002f74ec" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("ui_func_002f74ec not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, slot: int, start: int, count: int,
             match_idx: int, match_val: int, flag49c5: int, fb_obj_ptr: int,
             fb_val: int, cand_text: bytes = None):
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

    uc.mem_write(MGR_ADDR, b"\x00" * 0x5000)
    uc.mem_write(MGR_ADDR + 0x1FC0, struct.pack("<I", ENTRIES_ADDR))
    uc.mem_write(MGR_ADDR + 0x49C5, struct.pack("<B", flag49c5))

    uc.mem_write(ENTRIES_ADDR, b"\x00" * (16 * 0x288))
    # Entry 0: 0x11 flag (skipped)
    uc.mem_write(ENTRIES_ADDR + 0 * 0x288, struct.pack("<I", 0x11))
    uc.mem_write(ENTRIES_ADDR + 0 * 0x288 + slot * 2 + 0x1F2, struct.pack("<H", 0x0000))
    # Entry 1: 0x41 flag (skipped)
    uc.mem_write(ENTRIES_ADDR + 1 * 0x288, struct.pack("<I", 0x41))
    uc.mem_write(ENTRIES_ADDR + 1 * 0x288 + slot * 2 + 0x1F2, struct.pack("<H", 0x0000))
    # Entry 2: 0x00 flag (bit 0 clear -> skipped)
    uc.mem_write(ENTRIES_ADDR + 2 * 0x288, struct.pack("<I", 0x00))
    uc.mem_write(ENTRIES_ADDR + 2 * 0x288 + slot * 2 + 0x1F2, struct.pack("<H", 0x0000))

    if match_idx >= 0:
        e = ENTRIES_ADDR + match_idx * 0x288
        uc.mem_write(e, struct.pack("<I", 0x01))
        uc.mem_write(e + slot * 2 + 0x1F2, struct.pack("<H", match_val))

    uc.mem_write(FALLBACK_OBJ_ADDR, b"\x00" * 0x300)
    uc.mem_write(FALLBACK_OBJ_ADDR + slot * 2 + 0x1F2, struct.pack("<H", fb_val))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            if address == 0x00296F60:
                calls.append(("engine_func_00296f60", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, slot if r0 == 0 else 0)
            elif address == 0x00249BAC:
                calls.append(("ui_func_00249bac",))
                uc_inst.reg_write(UC_ARM_REG_R0, 5)
            elif address == 0x00249B54:
                calls.append(("func_00249b54", r0))
                uc_inst.mem_write(r1, struct.pack("<i", start))
                uc_inst.mem_write(r2, struct.pack("<i", count))
            elif address == 0x00293C98:
                calls.append(("ui_func_00293c98",))
                uc_inst.reg_write(UC_ARM_REG_R0, MGR_ADDR)
            elif address == 0x00249B0C:
                calls.append(("battle_func_00249b0c", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, fb_obj_ptr)
            elif address == 0x0028DF54:
                calls.append(("battle_func_0028df54", r0))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    return ret, calls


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
        ("loop_match_top0", 3, 0, 5, 3, 0x0001, 0, 0, 0),
        ("loop_match_top2", 3, 0, 5, 3, 0x0805, 0, 0, 0),
        ("loop_skip_top1_and_flags", 3, 0, 4, 3, 0x0400, 0, 0, 0),
        ("fallback_match_top0", 2, 0, 0, -1, 0, 1, FALLBACK_OBJ_ADDR, 0x000F),
        ("fallback_match_top2", 2, 0, 0, -1, 0, 1, FALLBACK_OBJ_ADDR, 0x0800),
        ("fallback_null", 2, 0, 0, -1, 0, 1, 0, 0),
        ("fallback_mismatch_top1", 2, 0, 0, -1, 0, 1, FALLBACK_OBJ_ADDR, 0x0400),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret={c_res[0]} result={c_res[1][-1]}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 8:
        print(f"Expected >= 8 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Mut 1: skip engine_func_00296f60(0)
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_arg0", bytes(m1), (3, 0, 5, 3, 0x0001, 0, 0, 0)))

    # Mut 2: skip engine_func_00296f60(1)
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offs[1], 0xE1A00000)
    mutations.append(("mut2_skip_arg1", bytes(m2), (3, 0, 5, 3, 0x0001, 0, 0, 0)))

    # Mut 3: skip func_00249b54
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offs[3], 0xE1A00000)
    mutations.append(("mut3_skip_b54", bytes(m3), (3, 0, 5, 3, 0x0001, 0, 0, 0)))

    # Mut 4: skip battle_func_00249b0c
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + bl_offs[-3], 0xE1A00000)
    mutations.append(("mut4_skip_fb_call", bytes(m4), (2, 0, 0, -1, 0, 1, FALLBACK_OBJ_ADDR, 0x000F)))

    # Mut 5: skip last bl (battle_func_0028df54)
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + bl_offs[-1], 0xE1A00000)
    mutations.append(("mut5_skip_last_bl", bytes(m5), (2, 0, 0, -1, 0, 1, 0, 0)))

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
