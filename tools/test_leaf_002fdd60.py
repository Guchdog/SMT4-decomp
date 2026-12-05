#!/usr/bin/env python3
"""Differential test for ui_func_002fdd60 (0x002fdd60, 304B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002fdd60.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002FDD60
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

LIMIT_ADDR = 0x00433278
TABLE_BASE = 0x00478000
REC_BASE = 0x09000000
ITEMS_ADDR = 0x09004000

CALLEES = {
    0x002BCF58: "ui_func_002bcf58",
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
        if name == "ui_func_002fdd60" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("ui_func_002fdd60 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, limit: int, idx: int,
             hdr_vals, items_spec, cand_text: bytes = None):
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

    uc.mem_write(LIMIT_ADDR, struct.pack("<i", limit))

    if 0 <= idx < 10:
        entry = TABLE_BASE + idx * 0x148
        uc.mem_write(entry, b"\x00" * 0x148)
        for k, v in enumerate(hdr_vals):
            uc.mem_write(entry + 0x30 + k * 0x18, struct.pack("<I", v))
        uc.mem_write(entry + 0x24, struct.pack("<I", REC_BASE))
        uc.mem_write(entry + 0x28, struct.pack("<i", len(items_spec)))
        uc.mem_write(entry + 0x13C, struct.pack("<I", ITEMS_ADDR))

        for i, (rec_idx, b, a, kind, fc_val, v16c_val) in enumerate(items_spec):
            it = ITEMS_ADDR + i * 20
            uc.mem_write(it, struct.pack("<Ihh", rec_idx, b, a) + b"\x00" * 12)
            rec = REC_BASE + rec_idx * 0x348
            uc.mem_write(rec, b"\x00" * 0x348)
            uc.mem_write(rec + 0xFC, struct.pack("<H", fc_val & 0xFFFF))
            uc.mem_write(rec + 0x16C, struct.pack("<H", v16c_val & 0xFFFF))
            uc.mem_write(rec + 0x344, struct.pack("<B", kind))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            if address == 0x002BCF58:
                calls.append(("ui_func_002bcf58", r1, r2))
                uc_inst.mem_write(r0, bytes(uc_inst.mem_read(r1, r2)))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, idx)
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

    mixed_items = [
        (0, 5, 3, 0, 25, 0),
        (1, -2, 4, 1, 0, 30),
        (2, 10, 0, 2, 0, 40),
        (3, 0, 3, 3, 0, 50),
        (4, 200, 10, 4, 99, 99),
    ]

    scenarios = [
        ("oob_idx", 3, 3, [0] * 6, []),
        ("max_from_header", 3, 1, [10, 20, 50, 30, 80, 40], []),
        ("items_mixed_kinds", 3, 1, [10, 10, 10, 10, 10, 10], mixed_items),
        ("header_beats_items", 3, 2, [500, 0, 0, 0, 0, 0], mixed_items[:4]),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret={c_res[0]} calls={len(c_res[1])}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 1:
        print(f"Expected >= 1 bl insn, got {len(bl_offs)}")
        return 1

    mutations = []
    # Mut 1: skip ui_func_002bcf58
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_copy", bytes(m1), (3, 1, [10] * 6, mixed_items)))

    # Mut 2: skip bounds check (first conditional branch / bxlt)
    cond_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0xF0000000) != 0xE0000000
    ]
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + cond_offs[0], 0xE1A00000)
    mutations.append(("mut2_skip_bounds", bytes(m2), (3, 1, [10, 20, 50, 30, 80, 40], [])))

    # Mut 3: skip header max conditional moves
    m3 = bytearray(cand_text)
    for off in cond_offs[1:8]:
        insn = struct.unpack_from("<I", cand_text, func_off + off)[0]
        if (insn & 0x0FE00000) == 0x01A00000:  # mov<cc>
            struct.pack_into("<I", m3, func_off + off, 0xE1A00000)
    mutations.append(("mut3_skip_hdr_max", bytes(m3), (3, 1, [10, 20, 50, 30, 80, 40], [])))

    # Mut 4: corrupt multiply or add (smlabb / mul / mla)
    mul_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F0000F0) == 0x00000090
        or (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FF00090) == 0x01000080
    ]
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + mul_offs[0], 0xE1A00000)
    mutations.append(("mut4_skip_mul", bytes(m4), (3, 1, [10] * 6, mixed_items)))

    # Mut 5: skip loop back-edge (last conditional branch)
    b_cond_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0E000000) == 0x0A000000
        and (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0xF0000000) != 0xE0000000
    ]
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + b_cond_offs[-1], 0xE1A00000)
    mutations.append(("mut5_skip_loop_back", bytes(m5), (3, 1, [10] * 6, mixed_items)))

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
