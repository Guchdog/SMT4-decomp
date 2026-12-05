#!/usr/bin/env python3
"""Differential test for script_vm_func_003b84e4 (0x003b84e4, 320B)."""

import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003b84e4.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003B84E4
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000000

CALLEES = {
    0x002A6214: "camp_func_002a6214",
    0x002BE7FC: "ui_func_002be7fc",
    0x00297704: "script_vm_func_00297704",
    0x002C5E2C: "script_vm_func_002c5e2c",
    0x002972F8: "scrScriptProcess_func_002972f8",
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
    rodata_idx, rodata_sh = sec_by_name.get(".rodata", (None, None))
    rodata_bytes = (
        bytearray(elf_bytes[rodata_sh[4] : rodata_sh[4] + rodata_sh[5]])
        if rodata_sh is not None
        else bytearray()
    )
    RODATA_BASE = CAND_BASE + 0x80000

    func_off = None
    func_size = None
    for _, (name, val, sz, _, shndx) in syms.items():
        if name == "script_vm_func_003b84e4" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("script_vm_func_003b84e4 not found in .symtab")

    for sname, (_, sh) in sec_by_name.items():
        if not sname.startswith(".rel"):
            continue
        target_sec_idx = sh[7]
        if target_sec_idx == text_idx:
            buf = text_bytes
            sec_base = CAND_BASE
        elif rodata_idx is not None and target_sec_idx == rodata_idx:
            buf = rodata_bytes
            sec_base = RODATA_BASE
        else:
            continue
        rel_off, rel_sz = sh[4], sh[5]
        for off in range(rel_off, rel_off + rel_sz, 8):
            r_offset, r_info = struct.unpack_from("<II", elf_bytes, off)
            if target_sec_idx == text_idx and not (func_off <= r_offset < func_off + func_size):
                continue
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            sym_name, sym_val, _, _, sym_shndx = syms[r_sym]
            if sym_name in addr_map:
                target = addr_map[sym_name]
            elif sym_shndx == text_idx:
                target = CAND_BASE + sym_val
            elif rodata_idx is not None and sym_shndx == rodata_idx:
                target = RODATA_BASE + sym_val
            else:
                raise RuntimeError(f"Unresolved reloc symbol: {sym_name}")

            insn_addr = sec_base + r_offset
            insn = struct.unpack_from("<I", buf, r_offset)[0]
            if r_type in (28, 29):
                imm24 = ((target - insn_addr - 8) >> 2) & 0xFFFFFF
                insn = (insn & 0xFF000000) | imm24
                struct.pack_into("<I", buf, r_offset, insn)
            elif r_type == 2:
                struct.pack_into("<I", buf, r_offset, (insn + target) & 0xFFFFFFFF)
            else:
                raise RuntimeError(f"Unsupported reloc type {r_type} for {sym_name}")

    return (bytes(text_bytes), bytes(rodata_bytes)), func_off, func_size


def run_func(code_bytes: bytes, entry_addr: int, mode: int, cand_blobs=None):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)

    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(CAND_BASE, CAND_SIZE)
    if cand_blobs is not None:
        cand_text_b, cand_rodata_b = cand_blobs
        uc.mem_write(CAND_BASE, cand_text_b)
        if cand_rodata_b:
            uc.mem_write(CAND_BASE + 0x80000, cand_rodata_b)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(0x00F00000, 0x00100000)

    uc.mem_write(SELF_ADDR, b"\x00" * 0xE00)
    uc.mem_write(SELF_ADDR + 0x20, struct.pack("<I", 0x10000005))
    uc.mem_write(SELF_ADDR + 0x3C, struct.pack("<h", mode))
    uc.mem_write(SELF_ADDR + 0x90, struct.pack("<II", 0xAAAA, 0xBBBB))

    calls = []
    h_idx = [0]

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002A6214:
                calls.append(("camp_func_002a6214", r0, r1))
            elif address == 0x002BE7FC:
                calls.append(("ui_func_002be7fc", r1, r2, r3))
                uc_inst.mem_write(r0, f"F_{r1:08x}_{r2}".encode("ascii") + b"\x00")
            elif address == 0x00297704:
                s = uc_inst.mem_read(r0, 16).split(b"\x00", 1)[0]
                calls.append(("script_vm_func_00297704", s, r1, r2))
            elif address == 0x002C5E2C:
                calls.append(("script_vm_func_002c5e2c", r0))
                h_idx[0] += 1
                uc_inst.reg_write(UC_ARM_REG_R0, 0x5000 + h_idx[0])
            elif address == 0x002972F8:
                calls.append(("scrScriptProcess_func_002972f8", r0, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, 0xCAFE0001)

            cpsr = uc_inst.reg_read(UC_ARM_REG_CPSR)
            lr = uc_inst.reg_read(UC_ARM_REG_LR)
            if (lr & 1) == 0:
                uc_inst.reg_write(UC_ARM_REG_CPSR, cpsr & ~0x20)
            uc_inst.reg_write(UC_ARM_REG_PC, lr & ~1)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    w20 = struct.unpack("<I", uc.mem_read(SELF_ADDR + 0x20, 4))[0]
    w90, w94 = struct.unpack("<II", uc.mem_read(SELF_ADDR + 0x90, 8))
    d94, d98, d9c = struct.unpack("<III", uc.mem_read(SELF_ADDR + 0xD94, 12))
    return calls, w20, w90, w94, d94, d98, d9c


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items()}
    cand_blobs, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes(), addr_map)
    cand_text, cand_rodata = cand_blobs
    cand_entry = CAND_BASE + func_off

    for mode in range(7):
        label = f"mode_{mode}"
        o_res = run_func(code_bytes, FUNC_ADDR, mode)
        c_res = run_func(code_bytes, cand_entry, mode, cand_blobs=cand_blobs)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: w20=0x{c_res[1]:08x} w90={c_res[2]} w94={c_res[3]}")

    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 8:
        print(f"Expected >= 8 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    for idx, name in enumerate(["mut1_a6214", "mut2_be7fc", "mut3_97704", "mut4_c5e2c", "mut5_972f8"]):
        bl_i = [0, 1, 3, 5, -1][idx]
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((name, bytes(m), 2))

    for mname, mtext, mode in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, mode)
        try:
            m_res = run_func(code_bytes, cand_entry, mode, cand_blobs=(mtext, cand_rodata))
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
