#!/usr/bin/env python3
"""Differential test for func_003fc1fc (0x003fc1fc, 260B)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch38_b.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003fc1fc.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003FC1FC
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

SELF_ADDR = 0x09000100
ALLOC_ADDR = 0x09000200
VTABLE_ADDR = 0x09000300
OLD_BUF_ADDR = 0x09001000
NEW_BUF_ADDR = 0x09002000

VT_ALLOC = 0x00F10000
VT_FREE = 0x00F10010
VT_OOM = 0x00F10020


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


def load_cand_elf(elf_bytes: bytes):
    sec_by_name, syms = parse_elf_sections_and_syms(elf_bytes)
    text_idx, text_sh = sec_by_name[".text"]
    text_bytes = bytearray(elf_bytes[text_sh[4] : text_sh[4] + text_sh[5]])

    func_off = None
    func_size = None
    for _, (name, val, sz, _, shndx) in syms.items():
        if name == "func_003fc1fc" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("func_003fc1fc not found in .symtab")

    for sname, (_, sh) in sec_by_name.items():
        if not sname.startswith(".rel") or sh[7] != text_idx:
            continue
        rel_off, rel_sz = sh[4], sh[5]
        for off in range(rel_off, rel_off + rel_sz, 8):
            r_offset, r_info = struct.unpack_from("<II", elf_bytes, off)
            if not (func_off <= r_offset < func_off + func_size):
                continue
            raise RuntimeError(f"Unexpected relocation in func_003fc1fc: type={r_info & 0xFF}")

    return bytes(text_bytes), func_off, func_size


def run_func(code_bytes: bytes, entry_addr: int, old_data: bytes, cap: int, new_cap: int,
             alloc_succeeds: bool, cand_text: bytes = None):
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

    old_ptr = OLD_BUF_ADDR if old_data else 0
    uc.mem_write(VTABLE_ADDR, struct.pack("<3I", VT_ALLOC, VT_FREE, VT_OOM))
    uc.mem_write(ALLOC_ADDR, struct.pack("<I", VTABLE_ADDR))
    uc.mem_write(SELF_ADDR, struct.pack("<4I", ALLOC_ADDR, old_ptr, cap, len(old_data)))
    if old_data:
        uc.mem_write(OLD_BUF_ADDR, old_data)
    uc.mem_write(NEW_BUF_ADDR, b"\xAA" * 64)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in (VT_ALLOC, VT_FREE, VT_OOM):
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            if address == VT_ALLOC:
                calls.append(("alloc", r0, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, NEW_BUF_ADDR if alloc_succeeds else 0)
            elif address == VT_FREE:
                calls.append(("free", r0, r1))
            elif address == VT_OOM:
                calls.append(("on_oom", r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_R1, new_cap)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    self_end = struct.unpack("<4I", uc.mem_read(SELF_ADDR, 16))
    new_buf_end = bytes(uc.mem_read(NEW_BUF_ADDR, max(len(old_data), 16)))
    return ret, self_end, new_buf_end, calls


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes())
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("cap_eq", b"ABCD", 16, 16, True),
        ("cap_gt", b"ABCD", 32, 8, True),
        ("alloc_fail", b"ABCD", 8, 16, False),
        ("grow_empty", b"", 0, 16, True),
        ("grow_copy_8", bytes(range(0x11, 0x19)), 8, 32, True),
        ("grow_copy_odd_5", b"\xDE\xAD\xBE\xEF\x42", 5, 17, True),
    ]

    for label, old_data, cap, new_cap, alloc_ok in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, old_data, cap, new_cap, alloc_ok)
        c_res = run_func(code_bytes, cand_entry, old_data, cap, new_cap, alloc_ok, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret={c_res[0]} calls={len(c_res[3])}")

    # 5 negative mutation controls
    mutations = []
    # Mut 1: invert first conditional branch (capacity check)
    m1 = bytearray(cand_text)
    patched = False
    for off in range(0, min(func_size, 48), 4):
        w = struct.unpack_from("<I", m1, func_off + off)[0]
        cond = (w >> 28) & 0xF
        if (w & 0x0F000000) == 0x0A000000 and cond in (0x2, 0x3, 0x8, 0x9):  # bhs/blo/bhi/bls
            new_cond = cond ^ 1
            struct.pack_into("<I", m1, func_off + off, (w & 0x0FFFFFFF) | (new_cond << 28))
            patched = True
            break
    if not patched:
        print("Could not find capacity branch for mut1")
        return 1
    mutations.append(("mut1_invert_cap_branch", bytes(m1), (b"ABCD", 16, 16, True)))

    # Mut 2..4: NOP out blx calls (alloc, on_oom, free)
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if len(blx_offs) < 3:
        print(f"Expected >= 3 blx insns, got {len(blx_offs)}")
        return 1

    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + blx_offs[1], 0xE1A00000)  # skip on_oom
    mutations.append(("mut2_skip_oom", bytes(m2), (b"ABCD", 8, 16, False)))

    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + blx_offs[0], 0xE1A00000)  # skip alloc
    mutations.append(("mut3_skip_alloc", bytes(m3), (b"ABCD", 8, 32, True)))

    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + blx_offs[2], 0xE1A00000)  # skip free
    mutations.append(("mut4_skip_free", bytes(m4), (b"ABCD", 8, 32, True)))

    # Mut 5: skip byte copy store (strb -> nop)
    m5 = bytearray(cand_text)
    strb_patched = False
    for off in range(0, func_size, 4):
        w = struct.unpack_from("<I", m5, func_off + off)[0]
        # ARM strb: bits [27:26]=01, bit 22=1 (B), bit 20=0 (store) -> 0x04400000 / 0x06400000
        if (w & 0x0D500000) == 0x04400000:
            struct.pack_into("<I", m5, func_off + off, 0xE1A00000)
            strb_patched = True
            break
    if not strb_patched:
        print("Could not find strb for mut5")
        return 1
    mutations.append(("mut5_skip_copy_strb", bytes(m5), (b"\x11\x22\x33\x44", 8, 32, True)))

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
