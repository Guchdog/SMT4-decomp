#!/usr/bin/env python3
"""Differential test for script_vm_func_0033a8a4 (0x0033a8a4, 272B)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0033a8a4.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0033A8A4
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00030000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000000
ENTRIES_ADDR = 0x09003000
MGR_ADDR = 0x09015000
P1_ADDR = 0x09020000
P2_ADDR = 0x09020100
P3_ADDR = 0x09020200
P4_ADDR = 0x09020300
P5_ADDR = 0x09020400
OBJ_M1_ADDR = 0x09020500
Q0_ADDR = 0x09020600
Q2_ADDR = 0x09020700

CALLEES = {
    0x0023E634: "script_vm_func_0023e634",
    0x002A8A08: "camp_func_002a8a08",
    0x002B66EC: "script_vm_func_002b66ec",
    0x002A89E4: "camp_func_002a89e4",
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
        if name == "script_vm_func_0033a8a4" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("script_vm_func_0033a8a4 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, populate_entries: bool, mgr_count: int,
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

    uc.mem_write(SELF_ADDR + 0x1FC0, struct.pack("<I", ENTRIES_ADDR))
    uc.mem_write(ENTRIES_ADDR, b"\x00" * (0x6D * 0x288))
    uc.mem_write(MGR_ADDR + 0x910B, struct.pack("<B", mgr_count))

    for addr in (P1_ADDR, P2_ADDR, P3_ADDR, P4_ADDR, P5_ADDR, OBJ_M1_ADDR, Q0_ADDR, Q2_ADDR):
        uc.mem_write(addr, b"\x00" * 0x100)

    if populate_entries:
        # i=0: +0x278 = P1, bit 2 set in +0x72 -> clears +0x2A
        e0 = ENTRIES_ADDR + 0 * 0x288
        uc.mem_write(e0, struct.pack("<I", 0x01))
        uc.mem_write(e0 + 0x278, struct.pack("<I", P1_ADDR))
        uc.mem_write(P1_ADDR + 0x72, struct.pack("<H", 0x0002))
        uc.mem_write(P1_ADDR + 0x2A, struct.pack("<H", 0x1234))

        # i=1: +0x278 = P2, bit 2 clear in +0x72 -> keeps +0x2A
        e1 = ENTRIES_ADDR + 1 * 0x288
        uc.mem_write(e1, struct.pack("<I", 0x01))
        uc.mem_write(e1 + 0x278, struct.pack("<I", P2_ADDR))
        uc.mem_write(P2_ADDR + 0x72, struct.pack("<H", 0x0001))
        uc.mem_write(P2_ADDR + 0x2A, struct.pack("<H", 0x5678))

        # i=2: flags 0x41 -> skipped
        e2 = ENTRIES_ADDR + 2 * 0x288
        uc.mem_write(e2, struct.pack("<I", 0x41))
        uc.mem_write(e2 + 0x278, struct.pack("<I", P1_ADDR))

        # i=3: flags 0x11 -> skipped
        e3 = ENTRIES_ADDR + 3 * 0x288
        uc.mem_write(e3, struct.pack("<I", 0x11))
        uc.mem_write(e3 + 0x278, struct.pack("<I", P1_ADDR))

        # i=4: +0x278=0, +0x27C = P3, bit 2 set in +0x44 -> clears +0x2A
        e4 = ENTRIES_ADDR + 4 * 0x288
        uc.mem_write(e4, struct.pack("<I", 0x01))
        uc.mem_write(e4 + 0x27C, struct.pack("<I", P3_ADDR))
        uc.mem_write(P3_ADDR + 0x44, struct.pack("<H", 0x0002))
        uc.mem_write(P3_ADDR + 0x2A, struct.pack("<H", 0x9ABC))

        # i=5: +0x278=0, +0x27C=0, +0x280 = P4
        e5 = ENTRIES_ADDR + 5 * 0x288
        uc.mem_write(e5, struct.pack("<I", 0x01))
        uc.mem_write(e5 + 0x280, struct.pack("<I", P4_ADDR))

        # i=108 (0x6C): +0x278 = P5
        e108 = ENTRIES_ADDR + 108 * 0x288
        uc.mem_write(e108, struct.pack("<I", 0x01))
        uc.mem_write(e108 + 0x278, struct.pack("<I", P5_ADDR))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            if address == 0x0023E634:
                calls.append(("script_vm_func_0023e634", r0))
            elif address == 0x002A8A08:
                calls.append(("camp_func_002a8a08",))
                uc_inst.reg_write(UC_ARM_REG_R0, MGR_ADDR)
            elif address == 0x002B66EC:
                calls.append(("script_vm_func_002b66ec",))
                uc_inst.reg_write(UC_ARM_REG_R0, OBJ_M1_ADDR)
            elif address == 0x002A89E4:
                calls.append(("camp_func_002a89e4", r0))
                ret_map = {0: Q0_ADDR, 1: 0, 2: Q2_ADDR}
                uc_inst.reg_write(UC_ARM_REG_R0, ret_map.get(r0, Q0_ADDR))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=100000)

    p_vals = tuple(
        struct.unpack("<H", uc.mem_read(a + 0x2A, 2))[0]
        for a in (P1_ADDR, P2_ADDR, P3_ADDR)
    )
    return calls, p_vals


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
        ("empty_entries_mgr0", False, 0),
        ("empty_entries_mgr3", False, 3),
        ("mixed_entries_mgr0", True, 0),
        ("mixed_entries_mgr3", True, 3),
    ]

    for label, pop_entries, mgr_count in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, pop_entries, mgr_count)
        c_res = run_func(code_bytes, cand_entry, pop_entries, mgr_count, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])} p_vals={[hex(x) for x in c_res[1]]}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 6:
        print(f"Expected >= 6 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Skip first 4 distinct bl sites + strh clearing +0x2A
    for idx, (bl_i, mname) in enumerate([
        (0, "skip_bl0"),
        (1, "skip_bl1"),
        (2, "skip_bl2"),
        (3, "skip_bl3"),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+1}_{mname}", bytes(m)))

    # Mut 5: skip strh (halfword store clearing +0x2A)
    m5 = bytearray(cand_text)
    strh_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m5, func_off + off)[0] & 0x0E1000F0) == 0x000000B0
    ]
    if not strh_offs:
        print("Could not find strh for mut5")
        return 1
    struct.pack_into("<I", m5, func_off + strh_offs[0], 0xE1A00000)
    mutations.append(("mut5_skip_strh_2a", bytes(m5)))

    for mname, mtext in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, True, 3)
        try:
            m_res = run_func(code_bytes, cand_entry, True, 3, mtext)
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
