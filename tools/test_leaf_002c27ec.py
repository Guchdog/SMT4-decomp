#!/usr/bin/env python3
"""Differential test for battle_func_002c27ec (0x002c27ec, 264B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002c27ec.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002C27EC
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

TABLE_ADDR = 0x004C6290
ALLOC_FN_PTR_ADDR = 0x0044E330
ALLOC_STUB_ADDR = 0x00F10000
NEW_NODE_ADDR = 0x09002000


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
        if name == "battle_func_002c27ec" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("battle_func_002c27ec not found in .symtab")

    for sname, (_, sh) in sec_by_name.items():
        if not sname.startswith(".rel") or sh[7] != text_idx:
            continue
        rel_off, rel_sz = sh[4], sh[5]
        for off in range(rel_off, rel_off + rel_sz, 8):
            r_offset, r_info = struct.unpack_from("<II", elf_bytes, off)
            if not (func_off <= r_offset < func_off + func_size):
                continue
            raise RuntimeError(f"Unexpected relocation in battle_func_002c27ec: type={r_info & 0xFF}")

    return bytes(text_bytes), func_off, func_size


def run_func(code_bytes: bytes, entry_addr: int, key: int, chain_keys: list, slot_idx: int,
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

    # Clear table area
    uc.mem_write(TABLE_ADDR, b"\x00" * 0x200)
    uc.mem_write(TABLE_ADDR + 0x124, struct.pack("<I", slot_idx))
    uc.mem_write(ALLOC_FN_PTR_ADDR, struct.pack("<I", ALLOC_STUB_ADDR))

    # Build initial sorted chain in bucket (key & 0x1F)
    bucket = key & 0x1F
    node_addrs = []
    for idx, k in enumerate(chain_keys):
        addr = DATA_BASE + 0x100 + idx * 0x20
        node_addrs.append(addr)
    for idx, (k, addr) in enumerate(zip(chain_keys, node_addrs)):
        nxt = node_addrs[idx + 1] if idx + 1 < len(node_addrs) else 0
        uc.mem_write(addr, struct.pack("<7I", k, 0x11, 0x22, 0x33, 0x44, 0x55, nxt))
    head = node_addrs[0] if node_addrs else 0
    uc.mem_write(TABLE_ADDR + 0xA4 + bucket * 4, struct.pack("<I", head))

    # Pre-fill NEW_NODE_ADDR with sentinel
    uc.mem_write(NEW_NODE_ADDR, struct.pack("<7I", *([0xDEADBEEF] * 7)))

    alloc_calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address == ALLOC_STUB_ADDR:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            alloc_calls.append((r0, r1, r2, r3))
            uc_inst.reg_write(UC_ARM_REG_R0, NEW_NODE_ADDR)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, key)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    slot_val = struct.unpack("<I", uc.mem_read(TABLE_ADDR + 0x128 + slot_idx * 4, 4))[0]
    new_node_bytes = bytes(uc.mem_read(NEW_NODE_ADDR, 28))

    # Walk resulting chain
    out_chain = []
    cur = struct.unpack("<I", uc.mem_read(TABLE_ADDR + 0xA4 + bucket * 4, 4))[0]
    while cur != 0 and len(out_chain) < 16:
        k, _, _, _, _, _, nxt = struct.unpack("<7I", uc.mem_read(cur, 28))
        out_chain.append((cur, k))
        cur = nxt

    return ret, slot_val, out_chain, new_node_bytes, alloc_calls


def main() -> int:
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL: {res.stderr}")
        return 1

    code_bytes = CODE_BIN.read_bytes()
    cand_text, func_off, func_size = load_cand_elf(CAND_OBJ.read_bytes())
    cand_entry = CAND_BASE + func_off

    scenarios = [
        ("key_zero", 0, [0x20, 0x40], 2),
        ("empty_bucket", 0x25, [], 0),
        ("hit_existing", 0x45, [0x25, 0x45, 0x85], 3),
        ("insert_head", 0x05, [0x25, 0x85], 1),
        ("insert_mid", 0x45, [0x25, 0x85], 4),
        ("insert_tail", 0xA5, [0x25, 0x85], 5),
    ]

    for label, key, chain_keys, slot_idx in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, key, chain_keys, slot_idx)
        c_res = run_func(code_bytes, cand_entry, key, chain_keys, slot_idx, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: ret=0x{c_res[0]:08x} chain={[hex(k) for _, k in c_res[2]]}")

    # 5 negative mutation controls
    mutations = []

    # Mut 1: skip blx alloc call
    blx_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0FFFFFF0) == 0x012FFF30
    ]
    if not blx_offs:
        print("No blx insn found")
        return 1
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + blx_offs[0], 0xE1A00000)
    mutations.append(("mut1_skip_alloc", bytes(m1), (0x25, [], 0)))

    # Mut 2: change bucket mask #0x1f -> #0x0f (and rX, rY, #0x1f = 0xe20_X01f)
    m2 = bytearray(cand_text)
    patched = False
    for off in range(0, func_size, 4):
        w = struct.unpack_from("<I", m2, func_off + off)[0]
        if (w & 0x0FF00FFF) == 0x0200001F:
            struct.pack_into("<I", m2, func_off + off, (w & 0xFFFFFF00) | 0x0F)
            patched = True
            break
    if not patched:
        print("Could not find and #0x1f for mut2")
        return 1
    mutations.append(("mut2_wrong_mask", bytes(m2), (0x35, [0x35], 0)))

    # Mut 3: break slot_idx store (last str before pop)
    m3 = bytearray(cand_text)
    str_offs = [
        off for off in range(func_size - 16, func_size, 4)
        if (struct.unpack_from("<I", m3, func_off + off)[0] & 0x0E500000) == 0x04000000
    ]
    if not str_offs:
        print("Could not find final str for mut3")
        return 1
    struct.pack_into("<I", m3, func_off + str_offs[-1], 0xE1A00000)
    mutations.append(("mut3_skip_slot_store", bytes(m3), (0x45, [0x25, 0x45, 0x85], 3)))

    # Mut 4: invert head->key > key comparison (bhi/bls/bgt/ble)
    m4 = bytearray(cand_text)
    patched_cmp = False
    for off in range(0, func_size, 4):
        w = struct.unpack_from("<I", m4, func_off + off)[0]
        cond = (w >> 28) & 0xF
        if (w & 0x0F000000) == 0x0A000000 and cond in (0x8, 0x9):  # bhi / bls
            struct.pack_into("<I", m4, func_off + off, (w & 0x0FFFFFFF) | ((cond ^ 1) << 28))
            patched_cmp = True
            break
    if not patched_cmp:
        print("Could not find unsigned branch for mut4")
        return 1
    mutations.append(("mut4_invert_sort_cmp", bytes(m4), (0x05, [0x25, 0x85], 1)))

    # Mut 5: corrupt return value (mov r0, #0 before pop)
    m5 = bytearray(cand_text)
    pop_off = func_size - 4
    while pop_off > 0:
        w = struct.unpack_from("<I", m5, func_off + pop_off)[0]
        if (w & 0x0FFF0000) == 0x08BD0000:
            break
        pop_off -= 4
    if pop_off <= 4:
        print("Could not find pop for mut5")
        return 1
    struct.pack_into("<I", m5, func_off + pop_off - 4, 0xE3A00000)
    mutations.append(("mut5_corrupt_return", bytes(m5), (0x45, [0x25, 0x45, 0x85], 3)))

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
