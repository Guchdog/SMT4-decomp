#!/usr/bin/env python3
"""Differential test for effPolygonFlash_func_003203a0 (0x003203a0, 284B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003203a0.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003203A0
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000100
R6_ADDR = 0x09000200
R4_ADDR = 0x09000300
OUT_ADDR = 0x09001000
GEOM_ADDR = 0x09002000
G8_ADDR = 0x09002100
DST_ADDR = 0x09003000

CALLEES = {
    0x002C34A4: "engine_func_002c34a4",
    0x002691F0: "effGeometry_func_002691f0",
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
        if name == "effPolygonFlash_func_003203a0" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("effPolygonFlash_func_003203a0 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, count: int, v70: int, cand_text: bytes = None):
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

    uc.mem_write(SELF_ADDR + 0x3C, struct.pack("<2I", R6_ADDR, R4_ADDR))
    uc.mem_write(R6_ADDR + 4, struct.pack("<I", 0xCAFE0001))
    uc.mem_write(R4_ADDR + 0x38, struct.pack("<I", count))
    uc.mem_write(R4_ADDR + 0x70, struct.pack("<I", v70))
    uc.mem_write(GEOM_ADDR + 8, struct.pack("<I", G8_ADDR))
    uc.mem_write(G8_ADDR + 0x3C, struct.pack("<I", DST_ADDR))
    uc.mem_write(DST_ADDR, b"\xAA" * 0x100)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002C34A4:
                sp0, sp1 = struct.unpack("<2I", uc_inst.mem_read(sp, 8))
                calls.append(("engine_func_002c34a4", r0, r1, r2, r3, sp0, sp1))
                uc_inst.reg_write(UC_ARM_REG_R0, OUT_ADDR)
            elif address == 0x002691F0:
                calls.append(("effGeometry_func_002691f0", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, GEOM_ADDR)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_hdr = struct.unpack("<3I", uc.mem_read(OUT_ADDR, 12))
    out_v70 = struct.unpack("<I", uc.mem_read(R4_ADDR + 0x70, 4))[0]
    dst_bytes = bytes(uc.mem_read(DST_ADDR, max(16, count * 32)))
    return ret, out_hdr, out_v70, dst_bytes, calls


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
        ("count_0_v70_0", 0, 0),
        ("count_1_v70_1", 1, 1),
        ("count_4_v70_5", 4, 5),
    ]

    for label, cnt, v70 in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, cnt, v70)
        c_res = run_func(code_bytes, cand_entry, cnt, v70, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret=0x{c_res[0]:08x} v70={c_res[2]}")

    # 5 negative mutation controls
    mutations = []
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 2:
        print(f"Expected >= 2 bl insns, got {len(bl_offs)}")
        return 1

    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_alloc", bytes(m1), (4, 5)))

    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offs[1], 0xE1A00000)
    mutations.append(("mut2_skip_geom", bytes(m2), (4, 5)))

    # Mut 3: skip a vstr (VFP store: 0x0D000A00 / 0x0D400A00)
    m3 = bytearray(cand_text)
    vstr_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m3, func_off + off)[0] & 0x0F300F00) == 0x0D000A00
    ]
    if not vstr_offs:
        print("Could not find vstr for mut3")
        return 1
    struct.pack_into("<I", m3, func_off + vstr_offs[0], 0xE1A00000)
    mutations.append(("mut3_skip_vstr_0", bytes(m3), (4, 5)))

    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + vstr_offs[-1], 0xE1A00000)
    mutations.append(("mut4_skip_vstr_last", bytes(m4), (4, 5)))

    # Mut 5: corrupt return value (mov r0, #0 before pop)
    m5 = bytearray(cand_text)
    pop_off = func_size - 4
    while pop_off > 0:
        if (struct.unpack_from("<I", m5, func_off + pop_off)[0] & 0x0FFF0000) == 0x08BD0000:
            break
        pop_off -= 4
    struct.pack_into("<I", m5, func_off + pop_off - 4, 0xE3A00000)
    mutations.append(("mut5_corrupt_ret", bytes(m5), (0, 0)))

    for mname, mtext, (cnt, v70) in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, cnt, v70)
        try:
            m_res = run_func(code_bytes, cand_entry, cnt, v70, mtext)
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
