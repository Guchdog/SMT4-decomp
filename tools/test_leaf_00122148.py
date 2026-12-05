#!/usr/bin/env python3
"""Differential test for battle_func_00122148 (0x00122148, 2120B)."""

import os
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
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_00122148.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00122148
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0


def enable_vfp(uc: Uc) -> None:
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)


def parse_elf_sections_and_syms(data: bytes):
    e_shoff = struct.unpack_from("<I", data, 0x20)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sections.append(struct.unpack_from("<10I", data, off))
    shstr_off, shstr_sz = sections[e_shstrndx][4], sections[e_shstrndx][5]
    shstr = data[shstr_off : shstr_off + shstr_sz]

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
        if name == "battle_func_00122148" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("battle_func_00122148 not found in .symtab")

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
                target_addr = addr_map[sym_name]
            elif sym_shndx == text_idx:
                target_addr = CAND_BASE + sym_val
            elif sym_shndx in rodata_offsets:
                target_addr = rodata_offsets[sym_shndx] + sym_val
            else:
                raise RuntimeError(f"Unresolved relocation {sym_name} (shndx={sym_shndx})")

            place = CAND_BASE + r_offset
            insn = struct.unpack_from("<I", text_bytes, r_offset)[0]
            if r_type in (28, 29):
                delta = (target_addr - (place + 8)) >> 2
                insn = (insn & 0xFF000000) | (delta & 0x00FFFFFF)
                struct.pack_into("<I", text_bytes, r_offset, insn)
            elif r_type == 2:
                addend = struct.unpack_from("<i", text_bytes, r_offset)[0]
                struct.pack_into("<I", text_bytes, r_offset, (target_addr + addend) & 0xFFFFFFFF)
            elif r_type in (43, 44):
                val = target_addr if r_type == 43 else (target_addr >> 16)
                imm16 = val & 0xFFFF
                imm4 = (imm16 >> 12) & 0xF
                imm12 = imm16 & 0xFFF
                insn = (insn & 0xFFF0F000) | (imm4 << 16) | imm12
                struct.pack_into("<I", text_bytes, r_offset, insn)
            else:
                raise RuntimeError(f"Unhandled reloc type {r_type} for {sym_name}")

    return bytes(text_bytes), bytes(rodata_bytes), CAND_BASE + func_off, rodata_base


def build_stubs():
    bx_lr = b"\x1e\xff\x2f\xe1"

    def h_memset0(uc, logs):
        dst = uc.reg_read(UC_ARM_REG_R0)
        sz = uc.reg_read(UC_ARM_REG_R1)
        logs.append(("memset0", dst, sz))
        uc.mem_write(dst, b"\x00" * sz)

    def h_memcpy(tag):
        def _fn(uc, logs):
            dst = uc.reg_read(UC_ARM_REG_R0)
            src = uc.reg_read(UC_ARM_REG_R1)
            sz = uc.reg_read(UC_ARM_REG_R2)
            logs.append((tag, dst, src, sz))
            uc.mem_write(dst, bytes(uc.mem_read(src, sz)))
        return _fn

    return {
        0x002C4B30: (bx_lr, h_memset0),
        0x002BCF58: (bx_lr, h_memcpy("2bcf58")),
        0x002C5FF4: (bx_lr, h_memcpy("2c5ff4")),
    }


def setup_uc(code_bytes: bytes, cand_tuple, stubs: dict, scenario: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)
    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(0x00FFF000, 0x1000)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(CAND_BASE, CAND_SIZE)

    if scenario.get("empty_lists"):
        uc.mem_write(0x00409C00, struct.pack("<i", -1))
        uc.mem_write(0x0040AEA0, struct.pack("<i", -1))
        for addr in (0x004652BC, 0x0046531C, 0x00465334, 0x0046534C):
            uc.mem_write(addr, struct.pack("<I", 0xBD))

    if cand_tuple is not None:
        text_bytes, rodata_bytes, entry_addr, rodata_base = cand_tuple
        uc.mem_write(CAND_BASE, text_bytes)
        if rodata_bytes:
            uc.mem_write(rodata_base, rodata_bytes)
    else:
        entry_addr = FUNC_ADDR

    logs = []
    handlers = {}
    for addr, (code_stub, fn) in stubs.items():
        uc.mem_write(addr, code_stub)
        handlers[addr] = fn

    def hook_code(uc_inst, address, size, user_data):
        fn = handlers.get(address)
        if fn is not None:
            fn(uc_inst, logs)

    uc.hook_add(UC_HOOK_CODE, hook_code)

    uc.mem_write(DATA_BASE, bytes([scenario["fill"]]) * 0x1774)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.reg_write(UC_ARM_REG_R0, DATA_BASE)
    try:
        uc.emu_start(entry_addr, HALT_ADDR, count=500000)
    except Exception as e:
        raise RuntimeError(f"{e} at PC=0x{uc.reg_read(UC_ARM_REG_PC):08x}") from e

    return (
        uc.reg_read(UC_ARM_REG_R0),
        bytes(uc.mem_read(DATA_BASE, 0x1774)),
        bytes(uc.mem_read(0x004652AC, 0x10)),
        bytes(uc.mem_read(0x004E4168, 0x1128)),
        tuple(logs),
    )


def make_scenarios():
    return [
        {"name": "default_zero_fill", "fill": 0x00, "empty_lists": False},
        {"name": "default_aa_fill", "fill": 0xAA, "empty_lists": False},
        {"name": "empty_lists_ff_fill", "fill": 0xFF, "empty_lists": True},
    ]


def run_diff(cand_tuple, code_bytes, stubs):
    for sc in make_scenarios():
        ref = setup_uc(code_bytes, None, stubs, sc)
        try:
            got = setup_uc(code_bytes, cand_tuple, stubs, sc)
        except Exception as e:
            return False, f"{sc['name']} fault: {e}"
        if ref != got:
            for idx, label in enumerate(["r0", "a0_buf", "g_4652ac", "g_4e4168", "logs"]):
                if ref[idx] != got[idx]:
                    return False, f"{sc['name']} mismatch in {label}"
    return True, "ok"


def main():
    os.makedirs(REPO_ROOT / "build", exist_ok=True)
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL:\n{res.stdout}\n{res.stderr}")
        sys.exit(1)

    code_bytes = CODE_BIN.read_bytes()
    elf_bytes = CAND_OBJ.read_bytes()
    addr_map = {
        "engine_func_002c4b30": 0x002C4B30,
        "ui_func_002bcf58": 0x002BCF58,
        "engine_func_002c5ff4": 0x002C5FF4,
        "__aeabi_uidivmod": 0x002C6C10,
    }
    cand_tuple = load_cand_elf(elf_bytes, addr_map)
    stubs = build_stubs()

    ok, detail = run_diff(cand_tuple, code_bytes, stubs)
    if not ok:
        print(f"DIFF FAIL: {detail}")
        sys.exit(1)
    print(f"DIFF PASS: {len(make_scenarios())} scenarios matched")

    text_bytes, rodata_bytes, entry_addr, rodata_base = cand_tuple
    entry_off = entry_addr - CAND_BASE
    mut_specs = [
        ("neg1_nop_early", entry_off + 0x20),
        ("neg2_nop_mid1", entry_off + 0x100),
        ("neg3_nop_mid2", entry_off + 0x200),
        ("neg4_nop_mid3", entry_off + 0x300),
        ("neg5_nop_late", entry_off + 0x4A0),
    ]
    for mname, moff in mut_specs:
        mut_text = bytearray(text_bytes)
        mut_text[moff : moff + 4] = b"\x00\x00\xa0\xe1"
        mok, mdetail = run_diff((bytes(mut_text), rodata_bytes, entry_addr, rodata_base), code_bytes, stubs)
        if mok:
            print(f"NEGATIVE CONTROL FAIL ({mname}): mutation unexpectedly passed!")
            sys.exit(1)
        print(f"NEGATIVE CONTROL PASS ({mname}): detected {mdetail}")

    print("ALL PASS")


if __name__ == "__main__":
    main()
