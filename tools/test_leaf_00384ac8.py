#!/usr/bin/env python3
"""Differential test for engine_func_00384ac8 (0x00384ac8, 280B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_00384ac8.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00384AC8
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000000
VTABLE_ADDR = 0x09001000
FAC_ADDR = 0x09001100
FAC1C_ADDR = 0x09001200
FAC1C_8_ADDR = 0x09001300
OBJS_BASE = 0x09002000

PMF_DIRECT = 0x00F10000
PMF_VIRT = 0x00F10010

CALLEES = {
    0x00234E70: "engine_func_00234e70",
    0x00341C74: "engine_func_00341c74",
    0x002BE7FC: "ui_func_002be7fc",
    0x002AE074: "engine_func_002ae074",
    0x0028C8A8: "engine_func_0028c8a8",
    PMF_DIRECT: "pmf_direct",
    PMF_VIRT: "pmf_virt",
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
        if name == "engine_func_00384ac8" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_00384ac8 not found in .symtab")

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
            elif r_type == 2:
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


def read_cstr(uc: Uc, addr: int, maxlen: int = 32) -> bytes:
    raw = bytes(uc.mem_read(addr, maxlen))
    end = raw.find(b"\x00")
    return raw[:end] if end >= 0 else raw


def run_func(code_bytes: bytes, rodata_bytes: bytes, rodata_base: int, entry_addr: int,
             pmf_fn: int, pmf_adj: int, flag21: int, flag_d40: int,
             fb4: int, fb0: int, cand_text: bytes = None):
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

    uc.mem_write(SELF_ADDR, b"\x00" * 0x1000)
    uc.mem_write(SELF_ADDR + 4, struct.pack("<I", 2))  # idx = 2
    uc.mem_write(SELF_ADDR + 4, struct.pack("<I", 2))
    # Set vtable pointer at self + 4 (for odd adj = 9 -> adj >> 1 = 4)
    # Wait: self + 4 is idx! If adj = 0x11 (adj >> 1 = 8), self + 8 holds VTABLE_ADDR
    uc.mem_write(SELF_ADDR + 8, struct.pack("<I", VTABLE_ADDR))
    uc.mem_write(VTABLE_ADDR + 8, struct.pack("<I", PMF_VIRT))

    uc.mem_write(SELF_ADDR + 0x5C8 + 2 * 8, struct.pack("<2I", pmf_fn, pmf_adj))
    uc.mem_write(SELF_ADDR + 0x21, struct.pack("<B", flag21))
    uc.mem_write(SELF_ADDR + 0xD40, struct.pack("<B", flag_d40))
    uc.mem_write(SELF_ADDR + 0xFAC, struct.pack("<3I", FAC_ADDR, fb0, fb4))

    uc.mem_write(FAC_ADDR + 0x1C, struct.pack("<I", FAC1C_ADDR))
    uc.mem_write(FAC1C_ADDR + 8, struct.pack("<I", FAC1C_8_ADDR))

    for i in range(6):
        a_obj = OBJS_BASE + i * 0x20
        b_obj = OBJS_BASE + 0x200 + i * 0x20
        uc.mem_write(SELF_ADDR + 0xD10 + i * 4, struct.pack("<I", a_obj))
        uc.mem_write(SELF_ADDR + 0xD28 + i * 4, struct.pack("<I", b_obj))
        uc.mem_write(a_obj + 8, struct.pack("<I", OBJS_BASE + 0x400 + i * 4))
        uc.mem_write(b_obj + 8, struct.pack("<I", OBJS_BASE + 0x500 + i * 4))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            if address in (PMF_DIRECT, PMF_VIRT):
                calls.append((CALLEES[address], r0))
            elif address == 0x00234E70:
                calls.append(("engine_func_00234e70", r0, r1, r2))
            elif address == 0x00341C74:
                calls.append(("engine_func_00341c74", r0))
            elif address == 0x002BE7FC:
                fmt = read_cstr(uc_inst, r1)
                calls.append(("ui_func_002be7fc", fmt, r2))
                uc_inst.mem_write(r0, f"D:{r2}\x00".encode("ascii"))
            elif address == 0x002AE074:
                s = read_cstr(uc_inst, r1)
                calls.append(("engine_func_002ae074", r0, s))
                uc_inst.mem_write(r2, struct.pack("<4I", 0x100 + len(calls), 2, 3, 4))
            elif address == 0x0028C8A8:
                vec = struct.unpack("<4I", uc_inst.mem_read(r2, 16))
                calls.append(("engine_func_0028c8a8", r0, r1, vec))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR) & ~1)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    out_fb4 = struct.unpack("<I", uc.mem_read(SELF_ADDR + 0xFB4, 4))[0]
    out_d40 = uc.mem_read(SELF_ADDR + 0xD40, 1)[0]
    return calls, out_fb4, out_d40


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items() if name.startswith(("engine_", "ui_"))}
    cand_text, rodata_bytes, rodata_base, func_off, func_size = load_cand_elf(
        CAND_OBJ.read_bytes(), addr_map
    )
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("pmf_null_flag21", 0, 0, 1, 0, 10, 20),
        ("pmf_direct_fb_diff", PMF_DIRECT, 8, 0, 1, 10, 20),
        ("pmf_virt_full_loop", 8, 0x11, 0, 0, 20, 20),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, b"", 0, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, rodata_bytes, rodata_base, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])} fb4={c_res[1]} d40={c_res[2]}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if len(bl_offs) < 5 or len(blx_offs) < 1:
        print(f"Expected >=5 bl and >=1 blx, got bl={len(bl_offs)} blx={len(blx_offs)}")
        return 1

    mutations = []
    # Mut 1: skip PMF blx
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_pmf", bytes(m1), (PMF_DIRECT, 8, 0, 1, 10, 20)))

    # Mut 2..5: skip bl calls (234e70, 341c74, 2ae074, 28c8a8)
    for idx, (bl_i, mname, args) in enumerate([
        (0, "skip_234e70", (PMF_DIRECT, 8, 0, 1, 10, 20)),
        (1, "skip_341c74", (PMF_DIRECT, 8, 0, 1, 10, 20)),
        (3, "skip_2ae074", (8, 0x11, 0, 0, 20, 20)),
        (4, "skip_28c8a8", (8, 0x11, 0, 0, 20, 20)),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+2}_{mname}", bytes(m), args))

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
