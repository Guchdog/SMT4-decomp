#!/usr/bin/env python3
"""Differential test for script_vm_func_003358f4 (0x003358f4, 256B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003358f4.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003358F4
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
        if name == "script_vm_func_003358f4" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("script_vm_func_003358f4 not found in .symtab")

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


STUB_ADDRS = [0x00388264, 0x00297704, 0x002972F8, 0x002971E4, 0x0019DFBC, 0x002A755C, 0x002C4360]


def setup_uc(code_bytes: bytes, cand_tuple, scenario: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)
    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(0x00FFF000, 0x1000)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(CAND_BASE, CAND_SIZE)

    self_addr = DATA_BASE
    mgr_addr = DATA_BASE + 0x1000
    proc_addr = DATA_BASE + 0x2000

    self_buf = bytearray(0x40)
    struct.pack_into("<III", self_buf, 0, scenario["h0"], scenario["proc"], 0)
    struct.pack_into("<I", self_buf, 0x0C, scenario["state"])
    uc.mem_write(self_addr, bytes(self_buf))

    uc.mem_write(0x00433158, struct.pack("<I", mgr_addr))
    mgr_buf = bytearray(0x450)
    struct.pack_into("<i", mgr_buf, 0x444, scenario["slot"])
    uc.mem_write(mgr_addr, bytes(mgr_buf))
    uc.mem_write(proc_addr, b"\x00" * 0x120)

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
        if address == 0x00388264:
            logs.append(("388264", uc_inst.reg_read(UC_ARM_REG_R0), struct.unpack("<i", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_R1)))[0], uc_inst.reg_read(UC_ARM_REG_R2), uc_inst.reg_read(UC_ARM_REG_R3)))
        elif address == 0x00297704:
            logs.append(("297704", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2)))
        elif address == 0x002972F8:
            logs.append(("2972f8", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, proc_addr)
        elif address == 0x002971E4:
            logs.append(("2971e4", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == 0x0019DFBC:
            logs.append(("19dfbc", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, scenario["ret_dfbc"])
        elif address == 0x002A755C:
            logs.append(("2a755c", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == 0x002C4360:
            logs.append(("2c4360", uc_inst.reg_read(UC_ARM_REG_R0)))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.reg_write(UC_ARM_REG_R0, self_addr)
    try:
        uc.emu_start(entry_addr, HALT_ADDR, count=100000)
    except Exception as e:
        raise RuntimeError(f"{e} at PC=0x{uc.reg_read(UC_ARM_REG_PC):08x}") from e

    return (
        uc.reg_read(UC_ARM_REG_R0),
        bytes(uc.mem_read(self_addr, 0x40)),
        bytes(uc.mem_read(mgr_addr + 0x440, 0x10)),
        bytes(uc.mem_read(proc_addr + 0x100, 0x10)),
        tuple(logs),
    )


def make_scenarios():
    return [
        {"name": "state0_noop", "state": 0, "h0": 0x111, "proc": 0, "slot": 3, "ret_dfbc": 0},
        {"name": "state1_slot_valid", "state": 1, "h0": 0x111, "proc": 0, "slot": 5, "ret_dfbc": 0},
        {"name": "state1_slot_neg1", "state": 1, "h0": 0x111, "proc": 0, "slot": -1, "ret_dfbc": 0},
        {"name": "state2_h0_nonzero", "state": 2, "h0": 0x222, "proc": 0, "slot": -1, "ret_dfbc": 0},
        {"name": "state2_h0_zero", "state": 2, "h0": 0, "proc": 0, "slot": -1, "ret_dfbc": 0},
        {"name": "state3_done", "state": 3, "h0": 0x222, "proc": DATA_BASE + 0x2000, "slot": -1, "ret_dfbc": 2},
        {"name": "state3_wait", "state": 3, "h0": 0x222, "proc": DATA_BASE + 0x2000, "slot": -1, "ret_dfbc": 1},
        {"name": "state4_cleanup", "state": 4, "h0": 0x333, "proc": DATA_BASE + 0x2000, "slot": -1, "ret_dfbc": 0},
        {"name": "state5_oob", "state": 5, "h0": 0x333, "proc": 0, "slot": -1, "ret_dfbc": 0},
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
        "engine_func_00388264": 0x00388264,
        "script_vm_func_00297704": 0x00297704,
        "scrScriptProcess_func_002972f8": 0x002972F8,
        "script_vm_func_002971e4": 0x002971E4,
        "script_vm_func_0019dfbc": 0x0019DFBC,
        "script_vm_func_002a755c": 0x002A755C,
        "engine_func_002c4360": 0x002C4360,
    }
    cand_tuple = load_cand_elf(elf_bytes, addr_map)

    ok, detail = run_diff(cand_tuple, code_bytes)
    if not ok:
        print(f"DIFF FAIL: {detail}")
        sys.exit(1)
    print(f"DIFF PASS: {len(make_scenarios())} scenarios matched")

    text_bytes, rodata_bytes, entry_addr, func_size, rodata_base = cand_tuple
    entry_off = entry_addr - CAND_BASE
    mut_offsets = [0x10, 0x38, 0x60, 0x88, 0xB0]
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
