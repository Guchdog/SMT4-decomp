#!/usr/bin/env python3
"""Differential test for engine_func_003ee398 (0x003ee398, 2128B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003ee398.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003EE398
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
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
        if name == "engine_func_003ee398" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_003ee398 not found in .symtab")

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


def setup_uc(code_bytes: bytes, cand_tuple, scenario: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)
    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(0x00FFF000, 0x1000)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(CAND_BASE, CAND_SIZE)

    uc.mem_write(0x00408FD0, struct.pack("<I", scenario["arg1"]))
    uc.mem_write(0x0044E7B4, b"\xAA" * 8)

    if cand_tuple is not None:
        text_bytes, rodata_bytes, entry_addr, _, rodata_base = cand_tuple
        uc.mem_write(CAND_BASE, text_bytes)
        if rodata_bytes:
            uc.mem_write(rodata_base, rodata_bytes)
    else:
        entry_addr = FUNC_ADDR

    logs = []
    bx_lr = b"\x1e\xff\x2f\xe1"
    for a in (0x0015F764, 0x002C5468, 0x00225E4C):
        uc.mem_write(a, bx_lr)

    def hook_code(uc_inst, address, size, user_data):
        if address == 0x0015F764:
            out_ptr = uc_inst.reg_read(UC_ARM_REG_R0)
            a1 = uc_inst.reg_read(UC_ARM_REG_R1)
            logs.append(("15f764", a1))
            uc_inst.mem_write(out_ptr, struct.pack("<I", scenario["out_val"]))
            uc_inst.reg_write(UC_ARM_REG_R0, scenario["rc"])
        elif address == 0x002C5468:
            logs.append(("2c5468", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == 0x00225E4C:
            logs.append((
                "225e4c",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
            ))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    try:
        uc.emu_start(entry_addr, HALT_ADDR, count=100000)
    except Exception as e:
        raise RuntimeError(f"{e} at PC=0x{uc.reg_read(UC_ARM_REG_PC):08x}") from e

    return bytes(uc.mem_read(0x0044E7B4, 8)), tuple(logs)


def make_scenarios():
    return [
        {"name": "rc_zero", "arg1": 0x11223344, "out_val": 0x12345678, "rc": 0},
        {"name": "rc_pos_max", "arg1": 0x55667788, "out_val": 0xABCDEF01, "rc": 0x7FFFFFFF},
        {"name": "rc_neg_bit31", "arg1": 0x99AABBCC, "out_val": 0xCAFEBABE, "rc": 0x80000001},
        {"name": "rc_neg_one", "arg1": 0x00000000, "out_val": 0xDEADBEEF, "rc": 0xFFFFFFFF},
    ]


def run_diff(cand_tuple, code_bytes):
    for sc in make_scenarios():
        ref = setup_uc(code_bytes, None, sc)
        try:
            got = setup_uc(code_bytes, cand_tuple, sc)
        except Exception as e:
            return False, f"{sc['name']} fault: {e}"
        if ref != got:
            for idx, label in enumerate(["obj_44e7b4", "logs"]):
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
        "func_0015f764": 0x0015F764,
        "engine_func_002c5468": 0x002C5468,
        "engine_func_00225e4c": 0x00225E4C,
    }
    cand_tuple = load_cand_elf(elf_bytes, addr_map)

    ok, detail = run_diff(cand_tuple, code_bytes)
    if not ok:
        print(f"DIFF FAIL: {detail}")
        sys.exit(1)
    print(f"DIFF PASS: {len(make_scenarios())} scenarios matched")

    text_bytes, rodata_bytes, entry_addr, func_size, rodata_base = cand_tuple
    entry_off = entry_addr - CAND_BASE
    mut_offsets = [0x1C, 0x2C, 0x34, 0x40, 0x50]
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
