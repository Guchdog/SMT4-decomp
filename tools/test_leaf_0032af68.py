#!/usr/bin/env python3
"""Differential test for battle_func_0032af68 (0x0032af68, 264B)."""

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
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0032af68.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0032AF68
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

IN_VEC_ADDR = 0x09001000
OUT_VEC_ADDR = 0x09002000

CALLEES = {
    0x002A7F04: "battle_func_002a7f04",
    0x002C0000: "battle_func_002c0000",
    0x002B22FC: "func_002b22fc",
    0x002B71F8: "script_vm_func_002b71f8",
    0x0026E9D8: "func_0026e9d8",
}


def enable_vfp(uc: Uc) -> None:
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)


def bits2f(b: int) -> float:
    return struct.unpack("<f", struct.pack("<I", b & 0xFFFFFFFF))[0]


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
        if name == "battle_func_0032af68" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("battle_func_0032af68 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, in_vec: tuple, rx: int, ry: int, rz: int,
             id_ret: int, cand_text: bytes = None):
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

    uc.mem_write(IN_VEC_ADDR, struct.pack("<3f", *in_vec))
    uc.mem_write(OUT_VEC_ADDR, b"\xAA" * 16)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)

            if address == 0x002A7F04:
                calls.append(("battle_func_002a7f04",))
                uc_inst.reg_write(UC_ARM_REG_R0, id_ret & 0xFFFFFFFF)
            elif address == 0x002C0000:
                calls.append(("battle_func_002c0000", r1))
                # Write deterministic 4x4 matrix tagged by id
                vals = [float(r1 + i) for i in range(16)]
                uc_inst.mem_write(r0, struct.pack("<16f", *vals))
            elif address == 0x002B22FC:
                s0 = round(bits2f(uc_inst.reg_read(UC_ARM_REG_S0)), 5)
                s1 = round(bits2f(uc_inst.reg_read(UC_ARM_REG_S1)), 5)
                s2 = round(bits2f(uc_inst.reg_read(UC_ARM_REG_S2)), 5)
                calls.append(("func_002b22fc", s0, s1, s2))
                vals = [s0 + i * 0.1 + s1 + s2 for i in range(16)]
                uc_inst.mem_write(r0, struct.pack("<16f", *vals))
            elif address == 0x002B71F8:
                m1 = struct.unpack("<16f", uc_inst.mem_read(r1, 64))
                m2 = struct.unpack("<16f", uc_inst.mem_read(r2, 64))
                calls.append(("script_vm_func_002b71f8", m1[0], m2[0]))
                out = [m1[i] + m2[i] for i in range(16)]
                uc_inst.mem_write(r0, struct.pack("<16f", *out))
            elif address == 0x0026E9D8:
                mat = struct.unpack("<16f", uc_inst.mem_read(r1, 64))
                vec = struct.unpack("<4f", uc_inst.mem_read(r2, 16))
                calls.append(("func_0026e9d8", mat[0], vec))
                out = [vec[0] + mat[0], vec[1] + mat[1], vec[2] + mat[2], vec[3]]
                uc_inst.mem_write(r0, struct.pack("<4f", *out))

            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    sp0 = STACK_BASE + 0x8000
    uc.mem_write(sp0, struct.pack("<i", rz))
    uc.reg_write(UC_ARM_REG_R0, OUT_VEC_ADDR)
    uc.reg_write(UC_ARM_REG_R1, IN_VEC_ADDR)
    uc.reg_write(UC_ARM_REG_R2, rx & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R3, ry & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_SP, sp0)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    out_vec = struct.unpack("<3f", uc.mem_read(OUT_VEC_ADDR, 12))
    return out_vec, calls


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
        ("zero_angles", (1.0, 2.0, 3.0), 0, 0, 0, 7),
        ("pos_angles", (10.0, -5.0, 2.5), 90, 180, 270, 3),
        ("neg_angles", (-1.5, 0.0, 4.25), -45, -90, -180, 11),
        ("large_angles", (0.5, 0.25, -0.75), 360, -720, 450, 0),
    ]

    for label, in_vec, rx, ry, rz, id_ret in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, in_vec, rx, ry, rz, id_ret)
        c_res = run_func(code_bytes, cand_entry, in_vec, rx, ry, rz, id_ret, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: out={c_res[0]} calls={len(c_res[1])}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 9:
        print(f"Expected >= 9 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    for idx, (bl_i, mname) in enumerate([
        (2, "skip_rot_x"),
        (4, "skip_rot_y"),
        (6, "skip_rot_z"),
        (7, "skip_mul_z"),
        (8, "skip_vec_mul"),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+1}_{mname}", bytes(m)))

    for mname, mtext in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, (10.0, -5.0, 2.5), 90, 180, 270, 3)
        m_res = run_func(code_bytes, cand_entry, (10.0, -5.0, 2.5), 90, 180, 270, 3, mtext)
        if m_res == o_res:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
