#!/usr/bin/env python3
"""Differential test for engine_func_002c5e3c (0x002c5e3c, 284B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002c5e3c.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002C5E3C
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

G_FLAG_ADDR = 0x00465040
PATH_ADDR = 0x09000100
OUT_SZ_ADDR = 0x09000200
FILE_ADDR = 0x09001000
FILE_DATA_ADDR = 0x09002000

CALLEES = {
    0x002C3B44: "camp_func_002c3b44",
    0x002B0614: "engine_func_002b0614",
    0x002BE7FC: "ui_func_002be7fc",
    0x002B0434: "AsdFile_func_002b0434",
    0x002B0418: "engine_func_002b0418",
    0x0014E744: "engine_func_0014e744",
    0x001181B0: "engine_func_001181b0",
    0x0014E634: "engine_func_0014e634",
    0x002B0408: "engine_func_002b0408",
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
        if name == "engine_func_002c5e3c" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_002c5e3c not found in .symtab")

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


def read_cstr(uc: Uc, addr: int, maxlen: int = 64) -> bytes:
    raw = bytes(uc.mem_read(addr, maxlen))
    end = raw.find(b"\x00")
    return raw[:end] if end >= 0 else raw


def run_func(code_bytes: bytes, rodata_bytes: bytes, rodata_base: int, entry_addr: int,
             g_flag: int, b0614_ret: int, flags: int, a3: int, e634_ret: int,
             pass_out_sz: bool, cand_text: bytes = None):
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

    uc.mem_write(G_FLAG_ADDR, struct.pack("<B", g_flag))
    uc.mem_write(PATH_ADDR, b"data/test.bin\x00")
    uc.mem_write(OUT_SZ_ADDR, struct.pack("<I", 0xDEADBEEF))
    uc.mem_write(FILE_ADDR, b"\x00" * 0x40)
    uc.mem_write(FILE_ADDR + 0x0C, struct.pack("<I", FILE_DATA_ADDR))
    uc.mem_write(FILE_ADDR + 0x18, struct.pack("<I", 0x1234))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            if address == 0x002C3B44:
                calls.append(("camp_func_002c3b44", r1))
                uc_inst.mem_write(r0, b"\x00" * r1)
            elif address == 0x002B0614:
                calls.append(("engine_func_002b0614", read_cstr(uc_inst, r0)))
                uc_inst.reg_write(UC_ARM_REG_R0, b0614_ret)
            elif address == 0x002BE7FC:
                fmt = read_cstr(uc_inst, r1)
                if fmt == b"rom:/%s":
                    s = b"rom:/" + read_cstr(uc_inst, r2)
                else:
                    s = fmt
                calls.append(("ui_func_002be7fc", s))
                uc_inst.mem_write(r0, s + b"\x00")
            elif address == 0x002B0434:
                calls.append(("AsdFile_func_002b0434", read_cstr(uc_inst, r0), r1))
                uc_inst.reg_write(UC_ARM_REG_R0, FILE_ADDR)
            elif address == 0x002B0418:
                calls.append(("engine_func_002b0418", r0, r1))
            elif address == 0x0014E744:
                calls.append(("engine_func_0014e744", r0, r1))
            elif address == 0x001181B0:
                calls.append(("engine_func_001181b0", r0))
            elif address == 0x0014E634:
                calls.append(("engine_func_0014e634", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, e634_ret)
            elif address == 0x002B0408:
                calls.append(("engine_func_002b0408", r0))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR) & ~1)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, PATH_ADDR)
    uc.reg_write(UC_ARM_REG_R1, OUT_SZ_ADDR if pass_out_sz else 0)
    uc.reg_write(UC_ARM_REG_R2, flags)
    uc.reg_write(UC_ARM_REG_R3, a3)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_sz = struct.unpack("<I", uc.mem_read(OUT_SZ_ADDR, 4))[0]
    file_0c = struct.unpack("<I", uc.mem_read(FILE_ADDR + 0x0C, 4))[0]
    return ret, out_sz, file_0c, calls


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items()}
    cand_text, rodata_bytes, rodata_base, func_off, func_size = load_cand_elf(
        CAND_OBJ.read_bytes(), addr_map
    )
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("gflag_1_success", 1, 0, 3, 0x77, 0, True),
        ("b0614_1_null_sz", 0, 1, 1, 0x88, 0, False),
        ("rom_prefix_fail", 0, 0, 2, 0x99, 1, True),
        ("rom_prefix_fail_null", 0, 0, 0, 0xAA, 1, False),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, b"", 0, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, rodata_bytes, rodata_base, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret=0x{c_res[0]:08x} out_sz=0x{c_res[1]:x}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 9:
        print(f"Expected >= 9 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Skip calls: 002c3b44 (0), 002b0418 (5), 0014e744 (6), 001181b0 (7), 002b0408 (last)
    for idx, (bl_i, mname, m_args) in enumerate([
        (0, "skip_memzero", (1, 0, 3, 0x77, 0, True)),
        (5, "skip_b0418", (1, 0, 3, 0x77, 0, True)),
        (6, "skip_14e744", (1, 0, 3, 0x77, 0, True)),
        (7, "skip_1181b0", (1, 0, 3, 0x77, 0, True)),
        (-1, "skip_err_dtor", (0, 0, 2, 0x99, 1, True)),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+1}_{mname}", bytes(m), m_args))

    for mname, mtext, m_args in mutations:
        o_res = run_func(code_bytes, b"", 0, FUNC_ADDR, *m_args)
        m_res = run_func(code_bytes, rodata_bytes, rodata_base, cand_entry, *m_args, mtext)
        if m_res == o_res:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
