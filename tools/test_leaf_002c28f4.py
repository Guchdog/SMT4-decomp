#!/usr/bin/env python3
"""Differential test for battle_func_002c28f4 (0x002c28f4, 312B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002c28f4.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002C28F4
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

TABLE_BASE = 0x004C6290
STATE_BASE = 0x0044E330
FAKE_ALLOC_FN = 0x00F00100
OUT_IDS_ADDR = 0x09000000
PRE_NODES_ADDR = 0x09001000
ALLOC_POOL_ADDR = 0x09004000

CALLEES = {
    FAKE_ALLOC_FN: "alloc_fn",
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
        if name == "battle_func_002c28f4" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("battle_func_002c28f4 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, count: int, next_id: int,
             pre_bucket5_ids, cand_text: bytes = None):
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

    uc.mem_write(STATE_BASE + 0x00, struct.pack("<I", FAKE_ALLOC_FN))
    uc.mem_write(STATE_BASE + 0x0C, struct.pack("<I", next_id))
    uc.mem_write(TABLE_BASE + 0xA4, b"\x00" * (32 * 4))

    if pre_bucket5_ids:
        for idx, nid in enumerate(pre_bucket5_ids):
            node_addr = PRE_NODES_ADDR + idx * 0x20
            nxt = (PRE_NODES_ADDR + (idx + 1) * 0x20) if idx + 1 < len(pre_bucket5_ids) else 0
            uc.mem_write(node_addr, struct.pack("<I", nid) + b"\x00" * 0x14 + struct.pack("<I", nxt))
        uc.mem_write(TABLE_BASE + 0xA4 + 5 * 4, struct.pack("<I", PRE_NODES_ADDR))

    uc.mem_write(OUT_IDS_ADDR, b"\xAA" * 0x40)
    uc.mem_write(ALLOC_POOL_ADDR, b"\xFF" * 0x400)

    calls = []
    alloc_idx = [0]

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            calls.append(("alloc_fn", r0, r1, r2, r3))
            ptr = ALLOC_POOL_ADDR + alloc_idx[0] * 0x20
            alloc_idx[0] += 1
            uc_inst.reg_write(UC_ARM_REG_R0, ptr)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, count & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R1, OUT_IDS_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=30000)

    out_ids = list(struct.unpack("<8I", uc.mem_read(OUT_IDS_ADDR, 32)))
    new_next_id = struct.unpack("<I", uc.mem_read(STATE_BASE + 0x0C, 4))[0]
    # Walk all 32 buckets
    buckets = {}
    for b in range(32):
        ptr = struct.unpack("<I", uc.mem_read(TABLE_BASE + 0xA4 + b * 4, 4))[0]
        chain = []
        while ptr != 0:
            nid = struct.unpack("<I", uc.mem_read(ptr, 4))[0]
            nxt = struct.unpack("<I", uc.mem_read(ptr + 0x18, 4))[0]
            chain.append((ptr, nid))
            ptr = nxt
        if chain:
            buckets[b] = chain
    return calls, out_ids, new_next_id, buckets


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
        ("count_zero", 0, 5, []),
        ("count_neg", -3, 5, []),
        ("empty_buckets_3", 3, 5, []),
        ("head_insert_before_37", 1, 5, [37]),
        ("middle_insert_37", 1, 37, [5, 69]),
        ("tail_insert_69", 1, 69, [5, 37]),
        ("collision_37_to_38", 2, 37, [5, 37, 69]),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: next_id={c_res[2]} buckets={list(c_res[3].keys())}")

    # 5 negative mutation controls
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    branch_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0E000000) == 0x0A000000
    ]
    if len(blx_offs) < 1 or len(branch_offs) < 3:
        print(f"Expected >= 1 blx and >= 3 branches, got blx={len(blx_offs)} br={len(branch_offs)}")
        return 1

    mutations = []
    # Mut 1: skip alloc blx
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_alloc", bytes(m1), (3, 5, [])))

    # Mut 2: skip count <= 0 guard
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + branch_offs[0], 0xE1A00000)
    mutations.append(("mut2_skip_count_guard", bytes(m2), (3, 5, [])))

    # Mut 3: skip outer loop back-edge (last conditional branch)
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + branch_offs[-1], 0xE1A00000)
    mutations.append(("mut3_skip_outer_loop", bytes(m3), (3, 5, [])))

    # Mut 4: skip inner loop branch
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + branch_offs[2], 0xE1A00000)
    mutations.append(("mut4_skip_inner_branch", bytes(m4), (2, 37, [5, 37, 69])))

    # Mut 5: skip storing new next_id (or skip +1 increment)
    add1_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FE00FFF) == 0x02800001
    ]
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + add1_offs[-1], 0xE1A00000)
    mutations.append(("mut5_skip_inc", bytes(m5), (2, 37, [5, 37, 69])))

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
