#!/usr/bin/env python3
"""Differential test for 3dEventModelMap_func_00310b70 (0x00310b70, 264B)."""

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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_00310b70.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00310B70
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00010000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

OBJ_ADDR = 0x09001000
OBJ5_ADDR = 0x09002000

CALLEES = {
    0x002C4B84: "engine_func_002c4b84",
    0x002C4B30: "engine_func_002c4b30",
    0x002C2210: "engine_func_002c2210",
    0x0018A004: "battle_func_0018a004",
    0x002C1F28: "engine_func_002c1f28",
    0x002BE7FC: "ui_func_002be7fc",
    0x002A0C54: "engine_func_002a0c54",
    0x0029A2D0: "engine_func_0029a2d0",
    0x002C5978: "engine_func_002c5978",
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
        if name == "3dEventModelMap_func_00310b70" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("3dEventModelMap_func_00310b70 not found in .symtab")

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


def read_cstr(uc: Uc, addr: int, maxlen: int = 64) -> bytes:
    raw = bytes(uc.mem_read(addr, maxlen))
    end = raw.find(b"\x00")
    return raw[:end] if end >= 0 else raw


def run_func(code_bytes: bytes, entry_addr: int, a0: int, a1: int, early_ret: int,
             handle_ret: int, cand_text: bytes = None):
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

    uc.mem_write(OBJ_ADDR, b"\xCC" * 0x550)

    calls = []

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)

            if address == 0x002C4B84:
                sp0 = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
                calls.append(("engine_func_002c4b84", r0, r1, r2, r3, sp0))
                uc_inst.reg_write(UC_ARM_REG_R0, OBJ_ADDR)
            elif address == 0x002C4B30:
                calls.append(("engine_func_002c4b30", r0, r1))
                uc_inst.mem_write(r0, b"\x00" * r1)
            elif address == 0x002C2210:
                calls.append(("engine_func_002c2210", r0, r1))
            elif address == 0x0018A004:
                calls.append(("battle_func_0018a004", r0))
            elif address == 0x002C1F28:
                calls.append(("engine_func_002c1f28",))
                uc_inst.reg_write(UC_ARM_REG_R0, early_ret & 0xFFFFFFFF)
            elif address == 0x002BE7FC:
                calls.append(("ui_func_002be7fc", r1, r2, r3))
                msg = f"FMT:{r1:08x}:{r2}:{r3}\x00".encode("ascii")
                uc_inst.mem_write(r0, msg)
            elif address == 0x002A0C54:
                calls.append(("engine_func_002a0c54", read_cstr(uc_inst, r0), r1))
            elif address == 0x0029A2D0:
                calls.append(("engine_func_0029a2d0", read_cstr(uc_inst, r0), r1))
                uc_inst.reg_write(UC_ARM_REG_R0, handle_ret & 0xFFFFFFFF)
            elif address == 0x002C5978:
                sp0, sp1, sp2 = struct.unpack("<3I", uc_inst.mem_read(sp, 12))
                snap = bytes(uc_inst.mem_read(OBJ_ADDR, 0x24))
                calls.append(("engine_func_002c5978", r0, r1, r2, r3, sp0, sp1, sp2, snap))
                uc_inst.reg_write(UC_ARM_REG_R0, OBJ5_ADDR)

            lr = uc_inst.reg_read(UC_ARM_REG_LR)
            uc_inst.reg_write(UC_ARM_REG_PC, lr & ~1)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, a0)
    uc.reg_write(UC_ARM_REG_R1, a1)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    obj_end = bytes(uc.mem_read(OBJ_ADDR, 0x24))
    return calls, obj_end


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
        ("early_exit", 10, 20, 1, 0xDEADBEEF),
        ("early_neg", 0, 5, -1, 0x12345678),
        ("full_basic", 1, 2, 0, 0xCAFEBABE),
        ("full_large_ids", 0x1234, 0x5678, 0, 0x00112233),
        ("full_zeros", 0, 0, 0, 0x00000000),
    ]

    for label, a0, a1, early_ret, handle_ret in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, a0, a1, early_ret, handle_ret)
        c_res = run_func(code_bytes, cand_entry, a0, a1, early_ret, handle_ret, cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res}\n  cand={c_res}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])}")

    # 5 negative mutation controls
    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 9:
        print(f"Expected >= 9 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Skip calls: engine_func_002c4b30 (1), engine_func_002c2210 (2), battle_func_0018a004 (3),
    # engine_func_002a0c54 (6), engine_func_0029a2d0 (8)
    for idx, (bl_i, mname) in enumerate([
        (1, "skip_memset"),
        (2, "skip_c2210"),
        (3, "skip_b18a004"),
        (6, "skip_2a0c54"),
        (8, "skip_29a2d0"),
    ]):
        m = bytearray(cand_text)
        struct.pack_into("<I", m, func_off + bl_offs[bl_i], 0xE1A00000)
        mutations.append((f"mut{idx+1}_{mname}", bytes(m)))

    for mname, mtext in mutations:
        o_res = run_func(code_bytes, FUNC_ADDR, 1, 2, 0, 0xCAFEBABE)
        m_res = run_func(code_bytes, cand_entry, 1, 2, 0, 0xCAFEBABE, mtext)
        if m_res == o_res:
            print(f"NEG FAIL [{mname}]: mutation unexpectedly matched!")
            return 1
        print(f"NEG PASS [{mname}]: detected mismatch")

    print("ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
