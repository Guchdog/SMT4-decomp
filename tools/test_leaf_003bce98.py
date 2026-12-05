#!/usr/bin/env python3
"""Differential test for ui_func_003bce98 (0x003bce98, 304B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003bce98.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003BCE98
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SKILL_ADDR = 0x09000000
ITEM_ADDR = 0x09001000
MGR_ADDR = 0x09002000
UI_UNIT_ADDR = 0x09003000
CAMP_UNIT_ADDR = 0x09004000

CALLEES = {
    0x002AE3F0: "battle_func_002ae3f0",
    0x002B4854: "camp_func_002b4854",
    0x00293C98: "ui_func_00293c98",
    0x0027DCA0: "ui_func_0027dca0",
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
        if name == "ui_func_003bce98" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("ui_func_003bce98 not found in .symtab")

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
            if sym_shndx == text_idx:
                target = CAND_BASE + sym_val
            elif rodata_idx is not None and sym_shndx == rodata_idx:
                target = RODATA_BASE + sym_val
            elif sym_name in addr_map:
                target = addr_map[sym_name]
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


def run_func(code_bytes: bytes, entry_addr: int, has_skill: bool, skill_kind: int,
             has_item: bool, item_kind: int, unit_idx: int, unit_flags: int,
             cand_blobs=None):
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

    uc.mem_write(SKILL_ADDR, b"\x00" * 0x100)
    uc.mem_write(SKILL_ADDR + 0x38, struct.pack("<I", skill_kind))
    uc.mem_write(ITEM_ADDR, b"\x00" * 0x100)
    uc.mem_write(ITEM_ADDR + 0x6A, struct.pack("<B", item_kind & 0xFF))
    uc.mem_write(UI_UNIT_ADDR, b"\x00" * 0x200)
    uc.mem_write(UI_UNIT_ADDR + 0xFA, struct.pack("<H", unit_flags))
    uc.mem_write(CAMP_UNIT_ADDR, b"\x00" * 0x100)
    uc.mem_write(CAMP_UNIT_ADDR + 0x44, struct.pack("<H", unit_flags))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            if address == 0x002AE3F0:
                calls.append(("battle_func_002ae3f0", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, SKILL_ADDR if has_skill else 0)
            elif address == 0x002B4854:
                calls.append(("camp_func_002b4854", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, ITEM_ADDR if has_item else 0)
            elif address == 0x00293C98:
                calls.append(("ui_func_00293c98",))
                uc_inst.reg_write(UC_ARM_REG_R0, MGR_ADDR)
            elif address == 0x0027DCA0:
                calls.append(("ui_func_0027dca0", r0, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, UI_UNIT_ADDR)
            elif address == 0x002A89E4:
                calls.append(("camp_func_002a89e4", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, CAMP_UNIT_ADDR)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, 11)
    uc.reg_write(UC_ARM_REG_R1, 22)
    uc.reg_write(UC_ARM_REG_R2, 33)
    uc.reg_write(UC_ARM_REG_R3, unit_idx & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    return ret, calls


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

    scenarios = [
        ("both_null", False, 0, False, 0, 5, 0xFFFF),
        ("skill_zero_kind", True, 0x80, False, 0, 5, 0xFFFF),
        ("item_zero_kind", False, 0, True, 0x80, 5, 0xFFFF),
        ("skill_kind_12_ui_match", True, 12, False, 0, 5, 0x0040),
        ("skill_kind_14_ui_miss", True, 14, False, 0, 5, 0x0001),
        ("item_kind_17_camp_match", False, 0, True, 17, 0x70, 0x0002),
        ("skill_kind_18_camp_miss", True, 18, False, 0, 0x6D, 0x0020),
        ("skill_kind_21_ui_match", True, 21, False, 0, 10, 0x0200),
        ("skill_kind_3_default_match", True, 3, False, 0, 10, 0x0008),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_blobs=cand_blobs)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret=0x{c_res[0]:x} calls={len(c_res[1])}")

    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 5:
        print(f"Expected >= 5 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Mut 1: skip battle_func_002ae3f0
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_skill", bytes(m1), (True, 12, False, 0, 5, 0x0040)))

    # Mut 2: skip camp_func_002b4854
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offs[1], 0xE1A00000)
    mutations.append(("mut2_skip_item", bytes(m2), (False, 0, True, 17, 0x70, 0x0002)))

    # Mut 3: skip ui_func_00293c98
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offs[2], 0xE1A00000)
    mutations.append(("mut3_skip_mgr", bytes(m3), (True, 12, False, 0, 5, 0x0040)))

    # Mut 4: skip ui_func_0027dca0
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + bl_offs[3], 0xE1A00000)
    mutations.append(("mut4_skip_ui_unit", bytes(m4), (True, 12, False, 0, 5, 0x0040)))

    # Mut 5: skip camp_func_002a89e4
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + bl_offs[4], 0xE1A00000)
    mutations.append(("mut5_skip_camp_unit", bytes(m5), (False, 0, True, 17, 0x70, 0x0002)))

    for mname, mtext, args in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        try:
            m_res = run_func(code_bytes, cand_entry, *args, cand_blobs=(mtext, cand_rodata))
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
