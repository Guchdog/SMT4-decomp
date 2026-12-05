#!/usr/bin/env python3
"""Differential test for engine_func_003b8d2c (0x003b8d2c, 308B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003b8d2c.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003B8D2C
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000000
GLOBAL_ADDR = 0x0049F91C

CALLEES = {
    0x002A755C: "script_vm_func_002a755c",
    0x002C4360: "engine_func_002c4360",
    0x002AEB2C: "script_vm_func_002aeb2c",
    0x002741F4: "engine_func_002741f4",
    0x002A4EF0: "engine_func_002a4ef0",
    0x002638DC: "PlaceWin_Dismiss",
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
        if name == "engine_func_003b8d2c" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_003b8d2c not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, fields_set: bool,
             e58: int, g34: int, dac: int, cand_text: bytes = None):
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

    uc.mem_write(GLOBAL_ADDR + 0x34, struct.pack("<B", g34))
    uc.mem_write(SELF_ADDR, b"\x00" * 0x1000)
    uc.mem_write(SELF_ADDR + 0x90, struct.pack("<I", 0x12345678))
    if fields_set:
        uc.mem_write(SELF_ADDR + 0xD74, struct.pack("<I", 0x1001))
        uc.mem_write(SELF_ADDR + 0xD6C, struct.pack("<I", 0x1002))
        uc.mem_write(SELF_ADDR + 0xD70, struct.pack("<I", 0x1003))
        uc.mem_write(SELF_ADDR + 0xD9C, struct.pack("<I", 0x1004))
        uc.mem_write(SELF_ADDR + 0xD94, struct.pack("<I", 0x1005))
        uc.mem_write(SELF_ADDR + 0xD98, struct.pack("<I", 0x1006))
        for i in range(0, 10, 2):
            uc.mem_write(SELF_ADDR + 0xE60 + i * 4, struct.pack("<I", 0x2000 + i))
    uc.mem_write(SELF_ADDR + 0xE58, struct.pack("<B", e58))
    uc.mem_write(SELF_ADDR + 0xE5C, struct.pack("<I", 0x33334444))
    uc.mem_write(SELF_ADDR + 0xDAC, struct.pack("<B", dac))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            if address == 0x002AEB2C:
                calls.append(("script_vm_func_002aeb2c", r0, r1))
            elif address in (0x002741F4, 0x002638DC):
                calls.append((CALLEES[address],))
            else:
                calls.append((CALLEES[address], r0))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    self_mem = bytes(uc.mem_read(SELF_ADDR + 0xD60, 0x130))
    return calls, self_mem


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
        ("all_zero_dismiss", False, 0, 0, 0),
        ("all_set_e58_active_nodismiss", True, 1, 0, 1),
        ("e58_blocked_by_g34", True, 1, 1, 0),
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
    if len(bl_offs) < 9 or len(branch_offs) < 1:
        print(f"Expected >= 9 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Mut 1: skip first bl (0x002a755c)
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_d74", bytes(m1), (True, 1, 0, 1)))

    # Mut 2: skip script_vm_func_002aeb2c (bl_offs[6])
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offs[6], 0xE1A00000)
    mutations.append(("mut2_skip_2aeb2c", bytes(m2), (False, 0, 0, 0)))

    # Mut 3: skip engine_func_002741f4 (bl_offs[7])
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offs[7], 0xE1A00000)
    mutations.append(("mut3_skip_2741f4", bytes(m3), (False, 0, 0, 0)))

    # Mut 4: skip engine_func_002a4ef0 (bl_offs[8])
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + bl_offs[8], 0xE1A00000)
    mutations.append(("mut4_skip_2a4ef0", bytes(m4), (True, 1, 0, 1)))

    # Mut 5: skip tail call PlaceWin_Dismiss (branch_offs[-1])
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + branch_offs[-1], 0xE12FFF1E)  # bx lr
    mutations.append(("mut5_skip_dismiss", bytes(m5), (False, 0, 0, 0)))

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
