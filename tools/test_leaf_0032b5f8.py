#!/usr/bin/env python3
"""Differential test for nn_sdk_func_0032b5f8 (0x0032b5f8, 308B)."""

import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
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
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0032b5f8.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0032B5F8
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

PATH_ADDR = 0x09000000
FS_CTX_ADDR = 0x004C40E4
PLAYER_ADDR = 0x004C3B20

CALLEES = {
    0x002B9426: "init_conv",
    0x002B9408: "engine_func_002b9408",
    0x002C6388: "engine_func_002c6388",
    0x002BB8E4: "engine_func_002bb8e4",
    0x002BCE48: "engine_func_002bce48",
    0x0034E028: "helper_S4FsReader_func_0034e028",
    0x0034E344: "nn_sdk_func_0034e344",
    0x003F691C: "nn_sdk_func_003f691c",
    0x003516A8: "helper_S4Player_func_003516a8",
    0x00351698: "nn_sdk_func_00351698",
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
        if name == "nn_sdk_func_0032b5f8" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("nn_sdk_func_0032b5f8 not found in .symtab")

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


def run_func(code_bytes: bytes, entry_addr: int, path_bytes: bytes,
             fail_char_idx: int, res_bb8e4: int, statuses, cand_text: bytes = None):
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

    uc.mem_write(PATH_ADDR, path_bytes + b"\x00")
    uc.mem_write(FS_CTX_ADDR, b"\xAA" * 0x20)
    uc.mem_write(PLAYER_ADDR + 0x0C, struct.pack("<I", 0))

    calls = []
    conv_idx = [0]
    tick_idx = [0]

    def hook_code(uc_inst, address, size, user_data):
        if address in CALLEES:
            r0 = uc_inst.reg_read(UC_ARM_REG_R0)
            r1 = uc_inst.reg_read(UC_ARM_REG_R1)
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            r3 = uc_inst.reg_read(UC_ARM_REG_R3)
            if address == 0x002B9426:
                calls.append(("init_conv",))
            elif address == 0x002B9408:
                ch = uc_inst.mem_read(r0, 1)[0]
                calls.append(("engine_func_002b9408", ch, r1))
                uc_inst.reg_write(UC_ARM_REG_R0, 1 if ch != 0 else 0)
            elif address == 0x002C6388:
                ch = uc_inst.mem_read(r1, 1)[0]
                calls.append(("engine_func_002c6388", ch, r2))
                if conv_idx[0] == fail_char_idx:
                    uc_inst.reg_write(UC_ARM_REG_R0, 0)
                else:
                    uc_inst.mem_write(r0, struct.pack("<H", ch))
                    uc_inst.reg_write(UC_ARM_REG_R0, 1)
                conv_idx[0] += 1
            elif address == 0x002BB8E4:
                # Read null-terminated utf16 string at r1
                wchars = []
                off = 0
                while True:
                    w = struct.unpack("<H", uc_inst.mem_read(r1 + off, 2))[0]
                    if w == 0:
                        break
                    wchars.append(w)
                    off += 2
                calls.append(("engine_func_002bb8e4", r0, tuple(wchars), r2))
                uc_inst.reg_write(UC_ARM_REG_R0, res_bb8e4 & 0xFFFFFFFF)
            elif address == 0x002BCE48:
                calls.append(("engine_func_002bce48",))
            elif address == 0x0034E028:
                calls.append(("helper_S4FsReader_func_0034e028", r0, r1, r2))
            elif address == 0x0034E344:
                calls.append(("nn_sdk_func_0034e344", r0))
                uc_inst.reg_write(UC_ARM_REG_R0, 0x12345678)
            elif address == 0x003F691C:
                calls.append(("nn_sdk_func_003f691c", r0, r1, r2))
            elif address == 0x003516A8:
                sp = uc_inst.reg_read(UC_ARM_REG_SP)
                sp0, sp4 = struct.unpack("<II", uc_inst.mem_read(sp, 8))
                calls.append(("helper_S4Player_func_003516a8", r0, r1, r2, r3, sp0, sp4))
            elif address == 0x00351698:
                st = statuses[tick_idx[0]]
                tick_idx[0] += 1
                uc_inst.mem_write(PLAYER_ADDR + 0x0C, struct.pack("<I", st))
                calls.append(("nn_sdk_func_00351698", r0, st))

            cpsr = uc_inst.reg_read(UC_ARM_REG_CPSR)
            lr = uc_inst.reg_read(UC_ARM_REG_LR)
            if (lr & 1) == 0:
                uc_inst.reg_write(UC_ARM_REG_CPSR, cpsr & ~0x20)
            uc_inst.reg_write(UC_ARM_REG_PC, lr & ~1)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, PATH_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x8000)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.emu_start(entry_addr, HALT_ADDR, count=50000)

    fs_ctx = bytes(uc.mem_read(FS_CTX_ADDR, 0x20))
    return calls, fs_ctx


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
        ("empty_path_status1", b"", -1, 0, [1]),
        ("abc_err_status7", b"abc", -1, -1, [0, 3, 7]),
        ("conv_fail_midway", b"hello", 2, 1, [2, 1]),
    ]

    for label, *args in scenarios:
        o_res = run_func(code_bytes, FUNC_ADDR, *args)
        c_res = run_func(code_bytes, cand_entry, *args, cand_text=cand_text)
        if o_res != c_res:
            print(f"DIFF FAIL [{label}]:\n  orig={o_res[0]}\n  cand={c_res[0]}")
            return 1
        print(f"PASS [{label}]: calls={len(c_res[0])}")

    bl_offs = [
        off for off in range(0, func_size, 4)
        if (struct.unpack_from("<I", cand_text, func_off + off)[0] & 0x0F000000) == 0x0B000000
    ]
    if len(bl_offs) < 9:
        print(f"Expected >= 9 bl insns, got {len(bl_offs)}")
        return 1

    mutations = []
    # Mut 1: skip engine_func_002bb8e4 (bl_offs[2])
    m1 = bytearray(cand_text)
    struct.pack_into("<I", m1, func_off + bl_offs[2], 0xE1A00000)
    mutations.append(("mut1_skip_bb8e4", bytes(m1), (b"abc", -1, -1, [0, 3, 7])))

    # Mut 2: skip engine_func_002bce48 (bl_offs[3])
    m2 = bytearray(cand_text)
    struct.pack_into("<I", m2, func_off + bl_offs[3], 0xE1A00000)
    mutations.append(("mut2_skip_bce48", bytes(m2), (b"abc", -1, -1, [0, 3, 7])))

    # Mut 3: skip helper_S4FsReader_func_0034e028 (bl_offs[-5])
    m3 = bytearray(cand_text)
    struct.pack_into("<I", m3, func_off + bl_offs[-5], 0xE1A00000)
    mutations.append(("mut3_skip_34e028", bytes(m3), (b"abc", -1, -1, [0, 3, 7])))

    # Mut 4: skip nn_sdk_func_003f691c (bl_offs[-3])
    m4 = bytearray(cand_text)
    struct.pack_into("<I", m4, func_off + bl_offs[-3], 0xE1A00000)
    mutations.append(("mut4_skip_3f691c", bytes(m4), (b"abc", -1, -1, [0, 3, 7])))

    # Mut 5: skip helper_S4Player_func_003516a8 (bl_offs[-2])
    m5 = bytearray(cand_text)
    struct.pack_into("<I", m5, func_off + bl_offs[-2], 0xE1A00000)
    mutations.append(("mut5_skip_3516a8", bytes(m5), (b"abc", -1, -1, [0, 3, 7])))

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
