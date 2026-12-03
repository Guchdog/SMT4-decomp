#!/usr/bin/env python3
"""Differential test for engine_func_002d1550 (0x002d1550, 292B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002d1550.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002D1550
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SRC_ADDR = 0x09000000
SRC_META_ADDR = 0x09000400
R6_ADDR = 0x09000800
DST_ADDR = 0x09002000
DST_META_ADDR = 0x09002400
NEW54_ADDR = 0x09003000
P1_ADDR = 0x09003200
P2_ADDR = 0x09003400
P3_ADDR = 0x09003800
P4_ADDR = 0x09003A00

CALLEES = {
    0x002C34A4: "engine_func_002c34a4",
    0x002C3B48: "engine_func_002c3b48",
    0x002BCF58: "ui_func_002bcf58",
    0x003137C4: "effObjectParticle_func_003137c4",
    0x002A7AA0: "script_vm_func_002a7aa0",
    0x0028549C: "engine_func_0028549c",
    0x0031CF9C: "engine_func_0031cf9c",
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
        if name == "engine_func_002d1550" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_002d1550 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, w: int, b8: int, h: int,
             kind: int, dst_meta8: int, old_54: int, cand_text: bytes = None):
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

    uc.mem_write(SRC_ADDR, b"\xAA" * 0xB0)
    uc.mem_write(SRC_ADDR + 0x0C, struct.pack("<H", kind))
    for off in range(0x10, 0x54, 4):
        uc.mem_write(SRC_ADDR + off, struct.pack("<I", 0x30000000 + off))
    uc.mem_write(SRC_ADDR + 0x54, struct.pack("<I", 0x54545454))
    uc.mem_write(SRC_ADDR + 0x9C, struct.pack("<I", SRC_META_ADDR))

    uc.mem_write(SRC_META_ADDR, b"\x00" * 0x40)
    uc.mem_write(SRC_META_ADDR + 0x00, struct.pack("<H", 0x1234))
    uc.mem_write(SRC_META_ADDR + 0x24, struct.pack("<I", R6_ADDR))

    uc.mem_write(R6_ADDR, b"\x00" * 0x100)
    uc.mem_write(R6_ADDR + 0x20, struct.pack("<I", w))
    uc.mem_write(R6_ADDR + 0x24, struct.pack("<I", h))
    uc.mem_write(R6_ADDR + 0xB8, struct.pack("<I", b8))

    uc.mem_write(DST_ADDR, b"\xFF" * 0xB0)
    uc.mem_write(DST_META_ADDR, b"\x00" * 0x20)
    uc.mem_write(DST_META_ADDR + 0x08, struct.pack("<I", dst_meta8))

    uc.mem_write(NEW54_ADDR, b"\x00" * 0x40)
    uc.mem_write(NEW54_ADDR + 0x08, struct.pack("<I", P1_ADDR))
    uc.mem_write(P1_ADDR, b"\x00" * 0x40)
    uc.mem_write(P1_ADDR + 0x2C, struct.pack("<I", P2_ADDR))
    uc.mem_write(P2_ADDR, b"\x00" * 0x240)
    uc.mem_write(P2_ADDR + 0x220, struct.pack("<I", P3_ADDR))
    uc.mem_write(P3_ADDR, b"\x00" * 0x20)
    uc.mem_write(P3_ADDR + 0x08, struct.pack("<I", P4_ADDR))
    uc.mem_write(P4_ADDR, b"\x00" * 0x40)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002C34A4:
                sp = uc_inst.reg_read(UC_ARM_REG_SP)
                sp0, sp4 = struct.unpack("<II", uc_inst.mem_read(sp, 8))
                calls.append(("engine_func_002c34a4", r0, r1, r2, r3, sp0, sp4))
                uc_inst.reg_write(UC_ARM_REG_R0, DST_ADDR)
            elif address == 0x002C3B48:
                calls.append(("engine_func_002c3b48", r0, r1))
                uc_inst.mem_write(r0, b"\x00" * r1)
            elif address == 0x002BCF58:
                calls.append(("ui_func_002bcf58", r0, r1, r2))
                uc_inst.mem_write(r0, bytes(uc_inst.mem_read(r1, r2)))
            elif address == 0x003137C4:
                calls.append(("effObjectParticle_func_003137c4", r0, r1, r2))
                uc_inst.mem_write(r0 + 0x9C, struct.pack("<I", DST_META_ADDR))
                uc_inst.mem_write(r0 + 0x54, struct.pack("<I", old_54))
            elif address == 0x002A7AA0:
                calls.append(("script_vm_func_002a7aa0", r0))
            elif address == 0x0028549C:
                calls.append(("engine_func_0028549c", r0, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, NEW54_ADDR)
            elif address == 0x0031CF9C:
                calls.append(("engine_func_0031cf9c", r0))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SRC_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    dst_mem = bytes(uc.mem_read(DST_ADDR, 0xB0))
    p4_mem = bytes(uc.mem_read(P4_ADDR, 0x40))
    return ret, calls, dst_mem, p4_mem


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
        ("dst_meta8_zero", 4, 0, 5, 3, 0, 0x11112222),
        ("clamp_w_zero_kind_other", 0, 20, 10, 2, 1, 0),
        ("kind3_with_old54", 3, 0, 7, 3, 1, 0x11112222),
        ("kind3_no_old54", 6, 0, 8, 3, 1, 0),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig_calls={o_res[1]}\n  cand_calls={c_res[1]}")
            return 1
        print(f"PASS [{label}]: ret=0x{c_res[0]:08x} calls={len(c_res[1])}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 7:
        print(f"Expected >= 7 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Mut 1: skip engine_func_002c34a4
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_alloc", bytes(m1), (3, 0, 7, 3, 1, 0x11112222)))

    # Mut 2: skip engine_func_002c3b48
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offs[1], 0xE1A00000)
    mutations.append(("mut2_skip_zero", bytes(m2), (3, 0, 7, 3, 1, 0x11112222)))

    # Mut 3: skip ui_func_002bcf58
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offs[2], 0xE1A00000)
    mutations.append(("mut3_skip_copy", bytes(m3), (3, 0, 7, 3, 1, 0x11112222)))

    # Mut 4: skip effObjectParticle_func_003137c4
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + bl_offs[3], 0xE1A00000)
    mutations.append(("mut4_skip_particle", bytes(m4), (3, 0, 7, 3, 1, 0x11112222)))

    # Mut 5: skip engine_func_0031cf9c (last bl)
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + bl_offs[-1], 0xE1A00000)
    mutations.append(("mut5_skip_finalize", bytes(m5), (3, 0, 7, 3, 1, 0x11112222)))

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
