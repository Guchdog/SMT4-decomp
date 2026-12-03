#!/usr/bin/env python3
"""Differential test for engine_func_0036f1b8 (0x0036f1b8, 288B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0036f1b8.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0036F1B8
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

NOTIFY_PTR_ADDR = 0x0044E334
FAKE_RELEASE_FN = 0x00F00100
FAKE_NOTIFY_FN = 0x00F00200

SELF_ADDR = 0x09000000
HEADER_ADDR = 0x09000100
GROUP_PTRS_ADDR = 0x09000200
OBJ_ADDR = 0x09008000
VTBL_ADDR = 0x09008100

CALLEES = {
    0x002C4B30: "engine_func_002c4b30",
    FAKE_RELEASE_FN: "release_fn",
    FAKE_NOTIFY_FN: "notify_fn",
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
        if name == "engine_func_0036f1b8" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_0036f1b8 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, groups_spec, cand_text: bytes = None):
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

    uc.mem_write(NOTIFY_PTR_ADDR, struct.pack("<I", FAKE_NOTIFY_FN))
    uc.mem_write(OBJ_ADDR, struct.pack("<I", VTBL_ADDR))
    uc.mem_write(VTBL_ADDR + 0x0C, struct.pack("<I", FAKE_RELEASE_FN))

    uc.mem_write(SELF_ADDR, struct.pack("<I", HEADER_ADDR))
    outer_count = len(groups_spec)
    uc.mem_write(HEADER_ADDR + 0x0C, struct.pack("<I", outer_count))
    if outer_count > 0:
        uc.mem_write(HEADER_ADDR + 0x10, struct.pack("<i", GROUP_PTRS_ADDR - (HEADER_ADDR + 0x10)))
    else:
        uc.mem_write(HEADER_ADDR + 0x10, struct.pack("<i", 0))

    for g_idx, items in enumerate(groups_spec):
        g_addr = 0x09001000 + g_idx * 0x1000
        slot = GROUP_PTRS_ADDR + g_idx * 4
        uc.mem_write(slot, struct.pack("<i", g_addr - slot))

        inner_count = len(items)
        item_ptrs = g_addr + 0x40
        id_arr = g_addr + 0x80
        uc.mem_write(g_addr + 0x00, struct.pack("<I", inner_count))
        uc.mem_write(g_addr + 0x04, struct.pack("<i", item_ptrs - (g_addr + 0x04)))
        uc.mem_write(g_addr + 0x0C, struct.pack("<i", id_arr - (g_addr + 0x0C)))
        uc.mem_write(g_addr + 0x10, struct.pack("<I", 0x80000003))
        uc.mem_write(g_addr + 0x14, struct.pack("<I", OBJ_ADDR + g_idx * 0x10))
        if g_idx > 0:
            uc.mem_write(OBJ_ADDR + g_idx * 0x10, struct.pack("<I", VTBL_ADDR))

        for j, (res_h, fld1c, notify_v, cb_arg, id_v) in enumerate(items):
            item_addr = g_addr + 0x200 + j * 0x40
            i_slot = item_ptrs + j * 4
            uc.mem_write(i_slot, struct.pack("<i", item_addr - i_slot))
            uc.mem_write(id_arr + j * 4, struct.pack("<I", id_v))
            uc.mem_write(item_addr + 0x18, struct.pack("<I", res_h))
            uc.mem_write(item_addr + 0x1C, struct.pack("<I", fld1c))
            uc.mem_write(item_addr + 0x20, struct.pack("<I", notify_v))
            uc.mem_write(item_addr + 0x24, struct.pack("<I", cb_arg))

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002C4B30:
                calls.append(("engine_func_002c4b30", r0, r1))
            elif address == FAKE_RELEASE_FN:
                calls.append(("release_fn", r0, r1))
            elif address == FAKE_NOTIFY_FN:
                calls.append(("notify_fn", r0, r1, r2, r3))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    mem_snap = bytes(uc.mem_read(DATA_BASE, 0x4000))
    return calls, mem_snap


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
        ("empty_outer", []),
        ("empty_inner", [[]]),
        ("single_group_mixed", [[
            (0x11, 0x99, 0x77, 0x22, 1001),
            (0x00, 0x88, 0x66, 0x33, 1002),
            (0x44, 0x55, 0x44, 0x00, 1003),
        ]]),
        ("two_groups", [
            [(0x01, 0x02, 0x03, 0x04, 10)],
            [(0x00, 0x00, 0x05, 0x06, 20), (0x07, 0x08, 0x09, 0x00, 30)],
        ]),
    ]

    for label, spec in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, spec)
        c_res = run_func(code_bytes, cand_entry, spec, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig_calls={o_res[0]}\n  cand_calls={c_res[0]}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if len(bl_offs) < 1 or len(blx_offs) < 2:
        print(f"Expected >= 1 bl and >= 2 blx insns, got bl={len(bl_offs)} blx={len(blx_offs)}")
        return 1

    mixed = scenarios[2][1]
    mutations = []
    # Mut 1: skip release blx
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_release_blx", bytes(m1), mixed))

    # Mut 2: skip notify blx
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + blx_offs[1], 0xE1A00000)
    mutations.append(("mut2_skip_notify_blx", bytes(m2), mixed))

    # Mut 3: skip engine_func_002c4b30
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offs[0], 0xE1A00000)
    mutations.append(("mut3_skip_memzero", bytes(m3), mixed))

    # Mut 4: skip bic rX, rX, #1
    bic_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0DF00FFF) == 0x01C00001
    ]
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + bic_offs[0], 0xE1A00000)
    mutations.append(("mut4_skip_bic1", bytes(m4), mixed))

    # Mut 5: skip outer loop branch
    branch_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0E000000) == 0x0A000000
    ]
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + branch_offs[0], 0xE1A00000)
    mutations.append(("mut5_skip_outer_branch", bytes(m5), scenarios[0][1]))

    for mname, mtext, spec in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, spec)
        try:
            m_res = run_func(code_bytes, cand_entry, spec, cand_text=mtext)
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
