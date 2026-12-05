#!/usr/bin/env python3
"""Differential test for BustupEffect_func_002fe1b4 (0x002fe1b4, 260B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002fe1b4.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002FE1B4
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

BUF_ADDR = 0x09001000
OBJ5_ADDR = 0x09002000

CALLEES = {
    0x00296F60: "engine_func_00296f60",
    0x002C1F28: "engine_func_002c1f28",
    0x002C4B84: "engine_func_002c4b84",
    0x002467B0: "engine_func_002467b0",
    0x002C5978: "engine_func_002c5978",
    0x002C4C00: "camp_func_002c4c00",
    0x00249F1C: "ui_func_00249f1c",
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
        if name == "BustupEffect_func_002fe1b4" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("BustupEffect_func_002fe1b4 not found in .symtab")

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
            if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                imm24 = ((target - insn_addr - 8) >> 2) & 0xFFFFFF
                insn = (insn & 0xFF000000) | imm24
                struct.pack_into("<I", text_bytes, r_offset, insn)
            elif r_type == 2:  # R_ARM_ABS32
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
             v_ret: int, early_ret: int, handle_ret: int, cand_text: bytes = None):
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

    # Sentinel fill for buf
    uc.mem_write(BUF_ADDR, struct.pack("<4I", 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF, 0xDEADBEEF))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)

            if address == 0x00296F60:
                calls.append(("engine_func_00296f60", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, v_ret & 0xFFFFFFFF)
            elif address == 0x002C1F28:
                calls.append(("engine_func_002c1f28",))
                uc_inst.reg_write(UC_ARM_REG_R0, early_ret & 0xFFFFFFFF)
            elif address == 0x002C4B84:
                sp0 = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
                calls.append(("engine_func_002c4b84", r0, r1, r2, r3, sp0))
                uc_inst.reg_write(UC_ARM_REG_R0, BUF_ADDR)
            elif address == 0x002467B0:
                calls.append(("engine_func_002467b0", r0, r1, r2))
                uc_inst.reg_write(UC_ARM_REG_R0, handle_ret & 0xFFFFFFFF)
            elif address == 0x002C5978:
                sp0, sp1, sp2 = struct.unpack("<3I", uc_inst.mem_read(sp, 12))
                buf_snap = bytes(uc_inst.mem_read(BUF_ADDR, 12))
                calls.append(("engine_func_002c5978", r0, r1, r2, r3, sp0, sp1, sp2, buf_snap))
                uc_inst.reg_write(UC_ARM_REG_R0, OBJ5_ADDR)
            elif address == 0x002C4C00:
                sp0, sp1, sp2, sp3 = struct.unpack("<4I", uc_inst.mem_read(sp, 16))
                calls.append(("camp_func_002c4c00", r0, r1, r2, r3, sp0, sp1, sp2, sp3))
            elif address == 0x00249F1C:
                calls.append(("ui_func_00249f1c", r0))

            lr = uc_inst.reg_read(UC_ARM_REG_LR)
            uc_inst.reg_write(UC_ARM_REG_PC, lr)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    buf_end = bytes(uc.mem_read(BUF_ADDR, 12))
    return ret, calls, buf_end


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    elf_bytes = CAND_OBJ.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items()}
    cand_text, rodata_bytes, rodata_base, func_off, func_size = load_cand_elf(elf_bytes, addr_map)
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("early_exit_pos", 42, 1, 0x11223344),
        ("early_exit_neg", 0, -1, 0x11223344),
        ("full_v_zero", 0, 0, 0x11223344),
        ("full_v_pos", 123, 0, 0xAABBCCDD),
        ("full_v_neg", -45, 0, 0x55667788),
        ("full_v_large", 100000, 0, 0x00000001),
    ]

    for label, v_ret, early_ret, handle_ret in scenarios:
        o_ret, o_calls, o_buf = run_func(code_bytes, b"", 0, FUNC_ADDR, v_ret, early_ret, handle_ret)
        c_ret, c_calls, c_buf = run_func(code_bytes, rodata_bytes, rodata_base, cand_entry,
                                         v_ret, early_ret, handle_ret, cand_text)
        if (o_ret, o_calls, o_buf) != (c_ret, c_calls, c_buf):
            print(f"DIFF FAIL [{label}]:")
            print(f"  orig: ret={o_ret} buf={o_buf.hex()} calls={o_calls}")
            print(f"  cand: ret={c_ret} buf={c_buf.hex()} calls={c_calls}")
            return 1
        print(f"PASS [{label}]: ret={c_ret} calls={len(c_calls)}")

    # 5 negative mutation controls
    func_slice = bytearray(cand_text[func_off : func_off + func_size])

    # Find bl instructions inside candidate function
    bl_offsets = []
    for off in range(0, func_size, 4):
        w = struct.unpack_from("<I", func_slice, off)[0]
        if (w & 0x0F000000) == 0x0B000000:
            bl_offsets.append(off)
    if len(bl_offsets) < 7:
        print(f"Expected >= 7 bl insns in candidate, got {len(bl_offsets)}")
        return 1

    mutations = []
    # Mut 1: NOP out ui_func_00249f1c call (7th bl)
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offsets[6], 0xE1A00000)
    mutations.append(("mut1_skip_ui_func_00249f1c", bytes(m1), (123, 0, 0xAABBCCDD)))

    # Mut 2: NOP out engine_func_002467b0 call (4th bl)
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offsets[3], 0xE1A00000)
    mutations.append(("mut2_skip_engine_func_002467b0", bytes(m2), (123, 0, 0xAABBCCDD)))

    # Mut 3: NOP out camp_func_002c4c00 call (6th bl)
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offsets[5], 0xE1A00000)
    mutations.append(("mut3_skip_camp_func_002c4c00", bytes(m3), (123, 0, 0xAABBCCDD)))

    # Mut 4: Flip return instruction value by patching final mov r0, #1 -> mov r0, #0
    m4 = bytearray(cand_text)
    patched_ret = False
    for off in range(func_size - 4, -1, -4):
        w = struct.unpack_from("<I", m4, func_off + off)[0]
        if w == 0xE3A00001:  # mov r0, #1
            struct.pack_into("<I", m4, func_off + off, 0xE3A00000)
            patched_ret = True
            break
    if not patched_ret:
        print("Could not find mov r0, #1 for mut4")
        return 1
    mutations.append(("mut4_return_zero", bytes(m4), (42, 1, 0x11223344)))

    # Mut 5: Invert bne -> beq after engine_func_002c1f28
    m5 = bytearray(cand_text)
    patched_br = False
    for off in range(bl_offsets[1], min(func_size, bl_offsets[1] + 24), 4):
        w = struct.unpack_from("<I", m5, func_off + off)[0]
        if (w & 0xFF000000) == 0x1A000000:  # bne
            struct.pack_into("<I", m5, func_off + off, (w & 0x00FFFFFF) | 0x0A000000)  # beq
            patched_br = True
            break
        if (w & 0xFF000000) == 0x0A000000:  # beq
            struct.pack_into("<I", m5, func_off + off, (w & 0x00FFFFFF) | 0x1A000000)  # bne
            patched_br = True
            break
    if not patched_br:
        print("Could not find conditional branch after engine_func_002c1f28 for mut5")
        return 1
    mutations.append(("mut5_invert_branch", bytes(m5), (42, 1, 0x11223344)))

    for mname, mtext, (v_ret, early_ret, handle_ret) in mutations:
        o_res = run_func(code_bytes, b"", 0, FUNC_ADDR, v_ret, early_ret, handle_ret)
        try:
            m_res = run_func(code_bytes, rodata_bytes, rodata_base, cand_entry,
                             v_ret, early_ret, handle_ret, mtext)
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
