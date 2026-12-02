#!/usr/bin/env python3
"""Differential test for engine_func_002c37b4 (0x002c37b4, 288B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002c37b4.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002C37B4
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

G_ADDR = 0x004E39E0
TABLE_ADDR = 0x004C6290
ALLOC_FN_PTR_ADDR = 0x0044E330
ALLOC_STUB_ADDR = 0x00F10000
NEW_NODE_ADDR = 0x09002000

CALLEES = {
    0x0011A178: "engine_func_0011a178",
    0x002BC828: "engine_func_002bc828",
    0x002C2A2C: "battle_func_002c2a2c",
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
    b27ec_off = None
    for _, (name, val, sz, _, shndx) in syms.items():
        if name == "engine_func_002c37b4" and shndx == text_idx:
            func_off = val
            func_size = sz
        elif name == "battle_func_002c27ec" and shndx == text_idx:
            b27ec_off = val
    if func_off is None:
        raise RuntimeError("engine_func_002c37b4 not found in .symtab")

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

    return bytes(text_bytes), func_off, func_size, (CAND_BASE + b27ec_off if b27ec_off is not None else None)


def run_func(code_bytes: bytes, entry_addr: int, mode: int, g84: int, fmt: int,
             flag200: int, flag201: int, f1f4: int, cand_text: bytes = None,
             cand_b27ec: int = None):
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

    uc.mem_write(G_ADDR, b"\x00" * 0x220)
    uc.mem_write(TABLE_ADDR, b"\x00" * 0x200)
    uc.mem_write(ALLOC_FN_PTR_ADDR, struct.pack("<I", ALLOC_STUB_ADDR))
    uc.mem_write(G_ADDR + 0x84, struct.pack("<I", g84))
    uc.mem_write(G_ADDR + 0x16C, struct.pack("<2I", 0x004E39E0, 0x004E3A68))
    uc.mem_write(G_ADDR + 0x1F4, struct.pack("<I", f1f4))
    uc.mem_write(G_ADDR + 0x200, struct.pack("<2B", flag200, flag201))

    # Populate p170 candidates (+0x88, 0x004E3AA4, 0x004E3AE0)
    for off_p, (w, h) in [(0x88, (400, 240)), (0xC4, (320, 240)), (0x100, (512, 256))]:
        uc.mem_write(G_ADDR + off_p + 0x30, struct.pack("<3I", w, h, fmt))

    # Populate p16c candidates (G_ADDR, 0x004E3A0C, 0x004E3A38)
    for off_p, base_key in [(0x00, 0x100), (0x2C, 0x200), (0x58, 0x300)]:
        uc.mem_write(G_ADDR + off_p, struct.pack("<I", base_key))
        uc.mem_write(G_ADDR + off_p + 0x14, struct.pack("<I", 1))
        uc.mem_write(G_ADDR + off_p + 0x0C, struct.pack("<I", base_key + 42))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES or address == ALLOC_STUB_ADDR:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x0011A178:
                calls.append(("engine_func_0011a178", r0, r1, r2, r3))
            elif address == 0x002BC828:
                calls.append(("engine_func_002bc828", r0, r1, r2, r3))
            elif address == 0x002C2A2C:
                calls.append(("battle_func_002c2a2c", r0))
            elif address == ALLOC_STUB_ADDR:
                calls.append(("alloc_node", r0, r1, r2, r3))
                uc_inst.reg_write(UC_ARM_REG_R0, NEW_NODE_ADDR)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, mode)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    out_ptrs = struct.unpack("<2I", uc.mem_read(G_ADDR + 0x16C, 8))
    slot_val = struct.unpack("<I", uc.mem_read(TABLE_ADDR + 0x128, 4))[0]
    return out_ptrs, slot_val, calls


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items()}
    cand_text, func_off, func_size, cand_b27ec = load_cand_elf(CAND_OBJ.read_bytes(), addr_map)
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("mode0_501_f0_1f4_1", 0, 0, 0x501, 0, 1, 1),
        ("mode1_502_f1_1f4_0", 1, 0, 0x502, 1, 0, 0),
        ("mode2_g84_1_502_f0", 2, 1, 0x502, 1, 0, 1),
        ("mode2_g84_0_500", 2, 0, 0x500, 0, 0, 1),
        ("mode3_passthrough", 3, 0, 0x502, 0, 0, 1),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text, cand_b27ec=cand_b27ec)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ptrs={[hex(x) for x in c_res[0]]} slot=0x{c_res[1]:x} calls={len(c_res[2])}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if len(bl_offs) < 3 or len(blx_offs) < 1:
        print(f"Expected >= 3 bl and >= 1 blx insns, got bl={len(bl_offs)} blx={len(blx_offs)}")
        return 1

    mutations = []
    for idx, (bl_i, mname, args) in enumerate([
        (0, "skip_11a178", (0, 0, 0x501, 0, 1, 1)),
        (1, "skip_2bc828", (0, 0, 0x501, 0, 1, 1)),
        (2, "skip_2c2a2c", (0, 0, 0x501, 0, 1, 1)),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+1}_{mname}", bytes(m), args))

    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut4_skip_alloc_blx", bytes(m4), (0, 0, 0x501, 0, 1, 1)))

    # Mut 5: skip first str storing g + 0x16C / g + 0x170
    m5 = bytearray(cand_text)
    str_offs = [
        off for off in range(0, min(func_size, 128), 4)
        if (struct.unpack_from("<I", m5, func_off + off)[0] & 0x0E500000) == 0x04000000
    ]
    if not str_offs:
        print("Could not find str for mut5")
        return 1
    struct.pack_into("<I", m5, func_off + str_offs[0], 0xE1A00000)
    mutations.append(("mut5_skip_ptr_str", bytes(m5), (1, 0, 0x502, 1, 0, 0)))

    for mname, mtext, args in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        try:
            m_res = run_func(code_bytes, cand_entry, *args, cand_text=mtext, cand_b27ec=cand_b27ec)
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
