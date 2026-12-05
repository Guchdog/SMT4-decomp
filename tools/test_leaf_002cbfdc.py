#!/usr/bin/env python3
"""Differential test for script_vm_func_002cbfdc (0x002cbfdc, 308B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002cbfdc.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002CBFDC
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

BASE_ADDR = 0x004E1F68
R4_ADDR = BASE_ADDR + 0x784
P_ADDR = 0x09000000

CALLEES = {
    0x002BF85C: "engine_func_002bf85c",
    0x00141940: "engine_func_00141940",
    0x00266E10: "script_vm_func_00266e10",
    0x002C1F44: "func_002c1f44",
    0x002BCDF8: "func_002bcdf8",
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
        if name == "script_vm_func_002cbfdc" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("script_vm_func_002cbfdc not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, arg0: int, slot: int,
             flag11cc: int, p10: int, r_bf85c: int, r_141940: int,
             r_266e10: int, r_2c1f44: int, r_2bcdf8: int, b_val: int,
             cand_text: bytes = None):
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

    uc.mem_write(BASE_ADDR, b"\x00" * 0x1300)
    uc.mem_write(BASE_ADDR + 0x11CC, struct.pack("<B", flag11cc))
    uc.mem_write(BASE_ADDR + 0x1204, struct.pack("<I", P_ADDR))
    uc.mem_write(P_ADDR, b"\x00" * 0x40)
    uc.mem_write(P_ADDR + 0x10, struct.pack("<I", p10))
    uc.mem_write(R4_ADDR + 0xA40, struct.pack("<I", 0x0004))
    uc.mem_write(R4_ADDR + 0xA49, struct.pack("<B", b_val))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002BF85C:
                calls.append(("engine_func_002bf85c", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, r_bf85c)
            elif address == 0x00141940:
                calls.append(("engine_func_00141940", r0, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, r_141940)
            elif address == 0x00266E10:
                calls.append(("script_vm_func_00266e10", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, r_266e10)
            elif address == 0x002C1F44:
                calls.append(("func_002c1f44", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, r_2c1f44)
            elif address == 0x002BCDF8:
                calls.append(("func_002bcdf8", r0, r1, r2, r3))
                uc_inst.reg_write(UC_ARM_REG_R0, r_2bcdf8)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, arg0)
    uc.reg_write(UC_ARM_REG_R1, slot)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    float_bits = struct.unpack("<I", uc.mem_read(R4_ADDR + (slot if slot < 16 else 0) * 0x84 + 0x84, 4))[0]
    mask_a40 = struct.unpack("<I", uc.mem_read(R4_ADDR + 0xA40, 4))[0]
    return ret, calls, float_bits, mask_a40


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
        ("flag_zero", 7, 3, 0, 1, 1, 1, 0, 1, 0, 32),
        ("p10_zero", 7, 3, 1, 0, 1, 1, 0, 1, 0, 32),
        ("slot_oob", 7, 16, 1, 1, 1, 1, 0, 1, 0, 32),
        ("bf85c_zero", 7, 3, 1, 1, 0, 1, 0, 1, 0, 32),
        ("141940_zero", 7, 3, 1, 1, 1, 0, 0, 1, 0, 32),
        ("266e10_nonzero", 7, 3, 1, 1, 1, 1, 1, 1, 0, 32),
        ("2c1f44_zero", 7, 3, 1, 1, 1, 1, 0, 0, 0, 32),
        ("ok_b_zero", 7, 3, 1, 1, 1, 1, 0, 1, 0x100, 0),
        ("ok_b_32", 7, 3, 1, 1, 1, 1, 0, 1, 0, 32),
        ("ok_b_100_clamped", 7, 5, 1, 1, 1, 1, 0, 1, 0, 100),
        ("fail_res_nonzero", 7, 3, 1, 1, 1, 1, 0, 1, 1, 50),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret={c_res[0]} fbits=0x{c_res[2]:08x} a40=0x{c_res[3]:x}")

    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 5:
        print(f"Expected >= 5 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    for idx, name in enumerate(["mut1_bf85c", "mut2_141940", "mut3_266e10", "mut4_2c1f44", "mut5_2bcdf8"]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[idx], 0xE1A00000)
        mutations.append((name, bytes(m), (7, 3, 1, 1, 1, 1, 0, 1, 0, 32)))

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
