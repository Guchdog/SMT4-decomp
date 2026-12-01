#!/usr/bin/env python3
"""Differential test for camp_func_003c9dbc (0x003c9dbc, 256B)."""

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
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003c9dbc.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003C9DBC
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
        if name == "camp_func_003c9dbc" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("camp_func_003c9dbc not found in .symtab")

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

    return bytes(text_bytes), bytes(rodata_bytes), CAND_BASE + func_off, func_size, rodata_base


STUB_ADDRS = [0x003C8E54, 0x003C9224, 0x003C9344, 0x002B9364, 0x0031EF10]


def setup_uc(code_bytes: bytes, cand_tuple, scenario: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)
    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(0x00FFF000, 0x1000)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(CAND_BASE, CAND_SIZE)

    a3_addr = DATA_BASE
    d1_addr = DATA_BASE + 0x100
    d2_addr = DATA_BASE + 0x200
    res_addr = DATA_BASE + 0x300

    uc.mem_write(a3_addr, struct.pack("<II", scenario["w0"], scenario["w1"]))
    uc.mem_write(d1_addr, b"\x00\x00" + bytes([scenario["b1"], 0]))
    uc.mem_write(d2_addr, b"\x00\x00" + bytes([scenario["b2"], 0]))
    uc.mem_write(res_addr, struct.pack("<HH", 0, scenario["res_h2"]))

    if cand_tuple is not None:
        text_bytes, rodata_bytes, entry_addr, _, rodata_base = cand_tuple
        uc.mem_write(CAND_BASE, text_bytes)
        if rodata_bytes:
            uc.mem_write(rodata_base, rodata_bytes)
    else:
        entry_addr = FUNC_ADDR

    logs = []
    for a in STUB_ADDRS:
        uc.mem_write(a, b"\x1e\xff\x2f\xe1")

    def hook_code(uc_inst, address, size, user_data):
        if address == 0x003C8E54:
            logs.append(("8e54", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2), uc_inst.reg_read(UC_ARM_REG_R3)))
            uc_inst.reg_write(UC_ARM_REG_R0, scenario["mode"])
        elif address == 0x003C9224:
            logs.append(("9224", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2), uc_inst.reg_read(UC_ARM_REG_R3)))
            uc_inst.reg_write(UC_ARM_REG_R0, 77)
        elif address == 0x003C9344:
            logs.append(("9344", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2), uc_inst.reg_read(UC_ARM_REG_R3)))
            uc_inst.reg_write(UC_ARM_REG_R0, 88)
        elif address == 0x002B9364:
            arg = uc_inst.reg_read(UC_ARM_REG_R0)
            logs.append(("b9364", arg))
            uc_inst.reg_write(UC_ARM_REG_R0, d1_addr if arg == scenario["a1"] else d2_addr)
        elif address == 0x0031EF10:
            logs.append(("1ef10", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, 0 if scenario["res_null"] else res_addr)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.reg_write(UC_ARM_REG_R0, scenario["a0"])
    uc.reg_write(UC_ARM_REG_R1, scenario["a1"])
    uc.reg_write(UC_ARM_REG_R2, scenario["a2"])
    uc.reg_write(UC_ARM_REG_R3, a3_addr)

    try:
        uc.emu_start(entry_addr, HALT_ADDR, count=100000)
    except Exception as e:
        raise RuntimeError(f"{e} at PC=0x{uc.reg_read(UC_ARM_REG_PC):08x}") from e

    return uc.reg_read(UC_ARM_REG_R0), struct.unpack("<II", uc.mem_read(a3_addr, 8)), tuple(logs)


def make_scenarios():
    return [
        {"name": "mode0_noop", "mode": 0, "a0": 1, "a1": 10, "a2": 20, "w0": 0xFFFFFFFF, "w1": 0xFFFFFFFF, "b1": 1, "b2": 2, "res_h2": 0x1234, "res_null": False},
        {"name": "mode1_call_9224", "mode": 1, "a0": 2, "a1": 11, "a2": 21, "w0": 0, "w1": 0, "b1": 1, "b2": 2, "res_h2": 0, "res_null": False},
        {"name": "mode2_call_9344", "mode": 2, "a0": 3, "a1": 12, "a2": 22, "w0": 0, "w1": 0, "b1": 1, "b2": 2, "res_h2": 0, "res_null": False},
        {"name": "mode3_call_9344", "mode": 3, "a0": 4, "a1": 13, "a2": 23, "w0": 0, "w1": 0, "b1": 1, "b2": 2, "res_h2": 0, "res_null": False},
        {"name": "mode4_pack_bits", "mode": 4, "a0": 5, "a1": 0x8123, "a2": 0x1234, "w0": 0xC0000000, "w1": 0xFFFE0003, "b1": 7, "b2": 9, "res_h2": 0xABCD, "res_null": False},
        {"name": "mode4_same_id", "mode": 4, "a0": 5, "a1": 100, "a2": 100, "w0": 0, "w1": 0, "b1": 7, "b2": 7, "res_h2": 0x1234, "res_null": False},
        {"name": "mode4_null_res", "mode": 4, "a0": 5, "a1": 100, "a2": 101, "w0": 0, "w1": 0, "b1": 7, "b2": 8, "res_h2": 0, "res_null": True},
        {"name": "mode5_oob", "mode": 5, "a0": 6, "a1": 10, "a2": 20, "w0": 0, "w1": 0, "b1": 1, "b2": 2, "res_h2": 0, "res_null": False},
    ]


def run_diff(cand_tuple, code_bytes):
    for sc in make_scenarios():
        ref = setup_uc(code_bytes, None, sc)
        try:
            got = setup_uc(code_bytes, cand_tuple, sc)
        except Exception as e:
            return False, f"{sc['name']} fault: {e}"
        if ref != got:
            return False, f"{sc['name']} mismatch: ref={ref} got={got}"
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
        "camp_func_003c8e54": 0x003C8E54,
        "camp_func_003c9224": 0x003C9224,
        "camp_func_003c9344": 0x003C9344,
        "camp_func_002b9364": 0x002B9364,
        "camp_func_0031ef10": 0x0031EF10,
    }
    cand_tuple = load_cand_elf(elf_bytes, addr_map)

    ok, detail = run_diff(cand_tuple, code_bytes)
    if not ok:
        print(f"DIFF FAIL: {detail}")
        sys.exit(1)
    print(f"DIFF PASS: {len(make_scenarios())} scenarios matched")

    text_bytes, rodata_bytes, entry_addr, func_size, rodata_base = cand_tuple
    entry_off = entry_addr - CAND_BASE
    mut_offsets = [0x10, 0x30, 0x50, 0x70, 0x90]
    for i, delta in enumerate(mut_offsets, 1):
        if delta >= func_size:
            delta = func_size - 4 * i
        mut_text = bytearray(text_bytes)
        mut_text[entry_off + delta : entry_off + delta + 4] = b"\x00\x00\xa0\xe1"
        mok, mdetail = run_diff((bytes(mut_text), rodata_bytes, entry_addr, func_size, rodata_base), code_bytes)
        if mok:
            print(f"NEGATIVE CONTROL FAIL (mut{i} +0x{delta:x}): mutation unexpectedly passed!")
            sys.exit(1)
        print(f"NEGATIVE CONTROL PASS (mut{i} +0x{delta:x}): detected {mdetail}")

    print("ALL PASS")


if __name__ == "__main__":
    main()
