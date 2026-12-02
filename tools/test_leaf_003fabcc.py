#!/usr/bin/env python3
"""Differential test for func_003fabcc (0x003fabcc, 276B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003fabcc.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003FABCC
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

POOL_ADDR = 0x09000100
ALLOC_ADDR = 0x09000200
VTABLE_ADDR = 0x09000300
PREV_CHUNK_ADDR = 0x09000400
FREE0_ADDR = 0x09001000
FREE1_ADDR = 0x09001100
BUMP_CUR_ADDR = 0x09001200
BUMP_END_ADDR = 0x09001248
NEW_CHUNK_ADDR = 0x09002000
NEW_DATA_ADDR = 0x09003000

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
        if name == "func_003fabcc" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("func_003fabcc not found in .symtab")

    for sname, (_, sh) in sec_by_name.items():
        if not sname.startswith(".rel") or sh[7] != text_idx:
            continue
        rel_off, rel_sz = sh[4], sh[5]
        for off in range(rel_off, rel_off + rel_sz, 8):
            r_offset, r_info = struct.unpack_from("<II", elf_bytes, off)
            if not (func_off <= r_offset < func_off + func_size):
                continue
            raise RuntimeError(f"Unexpected relocation in func_003fabcc: type={r_info & 0xFF}")

    return bytes(text_bytes), func_off, func_size


def run_func(code_bytes: bytes, entry_addr: int, mode: str, prev_count: int = 0,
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

    uc.mem_write(VTABLE_ADDR, struct.pack("<3I", VT_ALLOC, VT_FREE, VT_OOM))
    uc.mem_write(ALLOC_ADDR, struct.pack("<I", VTABLE_ADDR))

    # Fill slots with sentinel 0xFF
    uc.mem_write(FREE0_ADDR, b"\xFF" * 0x24)
    uc.mem_write(FREE0_ADDR + 0xC, struct.pack("<I", FREE1_ADDR))
    uc.mem_write(BUMP_CUR_ADDR, b"\xFF" * 0x24)
    uc.mem_write(NEW_DATA_ADDR, b"\xFF" * 0x24)

    if mode == "free_list":
        uc.mem_write(POOL_ADDR, struct.pack("<5I", ALLOC_ADDR, PREV_CHUNK_ADDR, FREE0_ADDR, BUMP_CUR_ADDR, BUMP_END_ADDR))
    elif mode == "bump":
        uc.mem_write(POOL_ADDR, struct.pack("<5I", ALLOC_ADDR, PREV_CHUNK_ADDR, 0, BUMP_CUR_ADDR, BUMP_END_ADDR))
    elif mode == "first_chunk":
        uc.mem_write(POOL_ADDR, struct.pack("<5I", ALLOC_ADDR, 0, 0, BUMP_END_ADDR, BUMP_END_ADDR))
    elif mode == "grow_chunk":
        uc.mem_write(PREV_CHUNK_ADDR, struct.pack("<3I", 0, prev_count, 0x09001000))
        uc.mem_write(POOL_ADDR, struct.pack("<5I", ALLOC_ADDR, PREV_CHUNK_ADDR, 0, BUMP_END_ADDR, BUMP_END_ADDR))
    elif mode == "oom_chunk":
        uc.mem_write(POOL_ADDR, struct.pack("<5I", ALLOC_ADDR, 0, 0, BUMP_END_ADDR, BUMP_END_ADDR))

    calls = []
    alloc_idx = [0]

    def hook_code(uc_inst, address, size, user_data):
        if address in (VT_ALLOC, VT_OOM):
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            if address == VT_ALLOC:
                calls.append(("alloc", r0, r1))
                if mode == "oom_chunk" and alloc_idx[0] == 0:
                    uc_inst.reg_write(UC_ARM_REG_R0, 0)
                elif alloc_idx[0] == 0:
                    uc_inst.reg_write(UC_ARM_REG_R0, NEW_CHUNK_ADDR)
                else:
                    uc_inst.reg_write(UC_ARM_REG_R0, NEW_DATA_ADDR)
                alloc_idx[0] += 1
            elif address == VT_OOM:
                calls.append(("on_oom", r0, r1, r2))
                if mode == "oom_chunk":
                    uc_inst.emu_stop()
                    return
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, POOL_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=20000)

    if mode == "oom_chunk":
        return calls

    ret = uc.reg_read(UC_ARM_REG_R0)
    pool_end = struct.unpack("<5I", uc.mem_read(POOL_ADDR, 20))
    slot_bytes = bytes(uc.mem_read(ret, 16))
    chunk_bytes = bytes(uc.mem_read(NEW_CHUNK_ADDR, 12)) if mode in ("first_chunk", "grow_chunk") else b""
    return ret, pool_end, slot_bytes, chunk_bytes, calls


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes())
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("free_list", "free_list", 0),
        ("bump", "bump", 0),
        ("first_chunk", "first_chunk", 0),
        ("grow_small_32", "grow_chunk", 32),
        ("grow_large_128", "grow_chunk", 128),
        ("oom_chunk", "oom_chunk", 0),
    ]

    for label, mode, prev_cnt in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, mode, prev_cnt)
        c_res = run_func(code_bytes, cand_entry, mode, prev_cnt, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]")

    # 5 negative mutation controls
    mutations = []
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if len(blx_offs) < 4:
        print(f"Expected >= 4 blx insns, got {len(blx_offs)}")
        return 1

    # Mut 1: skip on_oom for chunk
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + blx_offs[1], 0xE1A00000)
    mutations.append(("mut1_skip_oom", bytes(m1), ("oom_chunk", 0)))

    # Mut 2: skip chunk alloc
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut2_skip_chunk_alloc", bytes(m2), ("first_chunk", 0)))

    # Mut 3: skip data alloc
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + blx_offs[2], 0xE1A00000)
    mutations.append(("mut3_skip_data_alloc", bytes(m3), ("first_chunk", 0)))

    # Mut 4: skip strb slot[0] = 0
    m4 = bytearray(cand_text)
    strb_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", m4, func_off + off)[0] & 0x0E500000) == 0x04400000
    ]
    if not strb_offs:
        print("Could not find strb for mut4")
        return 1
    struct.pack_into("<I", m4, func_off + strb_offs[-1], 0xE1A00000)
    mutations.append(("mut4_skip_strb_zero", bytes(m4), ("free_list", 0)))

    # Mut 5: change initial chunk count #0x20 -> #0x10
    m5 = bytearray(cand_text)
    patched_20 = False
    for off in range(0, func_size, 4):
        w = struct.unpack_from("<I", m5, func_off + off)[0]
        if (w & 0x0FFF0FFF) == 0x03A00020:  # movCOND rX, #0x20
            struct.pack_into("<I", m5, func_off + off, (w & 0xFFFFFF00) | 0x10)
            patched_20 = True
            break
    if not patched_20:
        print("Could not find mov #0x20 for mut5")
        return 1
    mutations.append(("mut5_wrong_init_count", bytes(m5), ("first_chunk", 0)))

    for mname, mtext, (mode, prev_cnt) in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, mode, prev_cnt)
        try:
            m_res = run_func(code_bytes, cand_entry, mode, prev_cnt, mtext)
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
