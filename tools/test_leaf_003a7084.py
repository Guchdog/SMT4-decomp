#!/usr/bin/env python3
"""Differential test for shop_func_003a7084 (0x003a7084, 280B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003a7084.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003A7084
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09001000
OBJ_ADDR = 0x09010000
VTABLE_ADDR = 0x09010100
VT_FN = 0x00F10000

CALLEES = {
    0x002334D8: "shop_func_002334d8",
    0x002BEF70: "shop_func_002bef70",
    0x002BEF7C: "ui_func_002bef7c",
    0x002313D4: "shop_func_002313d4",
    0x002B8B78: "script_vm_func_002b8b78",
    0x0029DC00: "camp_func_0029dc00",
    0x002A0F68: "camp_func_002a0f68",
    0x00233804: "unite_func_00233804",
    VT_FN: "vtable_fn",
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
        if name == "shop_func_003a7084" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("shop_func_003a7084 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, idx: int, res_ret: int,
             flag5a4: int, flag5a5: int, cnt: int, cand_text: bytes = None):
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

    uc.mem_write(SELF_ADDR, b"\x00" * 0xB000)
    uc.mem_write(SELF_ADDR + 0x28, struct.pack("<i", cnt))
    uc.mem_write(SELF_ADDR + 0x590, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(SELF_ADDR + 0x5A4, struct.pack("<2B", flag5a4, flag5a5))
    uc.mem_write(SELF_ADDR + 0xA5B4, struct.pack("<h", idx))

    uc.mem_write(OBJ_ADDR, struct.pack("<IHH", VTABLE_ADDR, 0x0023, 0))
    uc.mem_write(VTABLE_ADDR, struct.pack("<3I", 0, 0, VT_FN))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002334D8:
                # sign-extend s16 in r1
                s16_r1 = struct.unpack("<h", struct.pack("<H", r1 & 0xFFFF))[0]
                calls.append(("shop_func_002334d8", r0, s16_r1))
                uc_inst.reg_write(UC_ARM_REG_R0, res_ret)
            elif address == 0x002BEF70:
                calls.append(("shop_func_002bef70", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, 0x1111)
            elif address == 0x002BEF7C:
                calls.append(("ui_func_002bef7c", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, 0x2222)
            elif address == 0x002313D4:
                calls.append(("shop_func_002313d4", r0, r1, r2))
            elif address == 0x002B8B78:
                calls.append(("script_vm_func_002b8b78", r0))
            elif address == 0x0029DC00:
                calls.append(("camp_func_0029dc00", r0))
            elif address == 0x002A0F68:
                calls.append(("camp_func_002a0f68", r0))
            elif address == VT_FN:
                calls.append(("vtable_fn", r0, r1))
            elif address == 0x00233804:
                calls.append(("unite_func_00233804", r0, r1, r2, r3))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    out_14_18 = struct.unpack("<2I", uc.mem_read(SELF_ADDR + 0x14, 8))
    out_56c = uc.mem_read(SELF_ADDR + 0x56C, 1)[0]
    obj_flags = struct.unpack("<H", uc.mem_read(OBJ_ADDR + 4, 2))[0]
    return calls, out_14_18, out_56c, obj_flags


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    addr_map = {name: addr for addr, name in CALLEES.items() if name != "vtable_fn"}
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes(), addr_map)
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("res_zero_early", 2, 0, 0, 0, 3),
        ("flag5a4_0_cnt_3", 0, 1, 0, 0, 3),
        ("flag5a4_1_5a5_1_cnt_15", 1, 1, 1, 1, 15),
        ("flag5a4_1_5a5_2_neg_idx", -1, 1, 1, 2, 10),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])} obj_flags=0x{c_res[3]:04x}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if len(bl_offs) < 9 or len(blx_offs) < 1:
        print(f"Expected >=9 bl and >=1 blx, got bl={len(bl_offs)} blx={len(blx_offs)}")
        return 1

    mutations = []
    # Skip vtable blx, skip 29dc00, skip 2a0f68, skip 233804, skip obj_flags |= 0x1000
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_vtable", bytes(m1)))

    for idx, (bl_i, mname) in enumerate([
        (5, "skip_29dc00"),
        (6, "skip_2a0f68"),
        (8, "skip_233804"),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+2}_{mname}", bytes(m)))

    m5 = bytearray(cand_text)
    strh_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m5, func_off + off)[0] & 0x0E1000F0) == 0x000000B0
    ]
    if not strh_offs:
        print("Could not find strh for mut5")
        return 1
    struct.pack_into("<I", m5, func_off + strh_offs[-1], 0xE1A00000)
    mutations.append(("mut5_skip_obj_flags_strh", bytes(m5)))

    for mname, mtext in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, 1, 1, 1, 1, 15)
        m_res = run_func(code_bytes, cand_entry, 1, 1, 1, 1, 15, mtext)
        if m_res == o_res:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
