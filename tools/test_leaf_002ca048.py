#!/usr/bin/env python3
"""Differential test for ui_func_002ca048 (0x002ca048, 1628B)."""

import os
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
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_S3,
    UC_ARM_REG_S4,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_002ca048.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002CA048
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0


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

    rodata_base = CAND_BASE + 0x40000
    rodata_bytes = bytearray()
    rodata_offsets = {}
    for sname, (idx, sh) in sec_by_name.items():
        if sname.startswith(".rodata"):
            while len(rodata_bytes) % 16 != 0:
                rodata_bytes.append(0)
            rodata_offsets[idx] = rodata_base + len(rodata_bytes)
            rodata_bytes.extend(elf_bytes[sh[4] : sh[4] + sh[5]])

    func_off = None
    func_size = None
    for _, (name, val, sz, _, shndx) in syms.items():
        if name == "ui_func_002ca048" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("ui_func_002ca048 not found in .symtab")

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
            if sym_name in addr_map:
                target_addr = addr_map[sym_name]
            elif sym_shndx == text_idx:
                target_addr = CAND_BASE + sym_val
            elif sym_shndx in rodata_offsets:
                target_addr = rodata_offsets[sym_shndx] + sym_val
            else:
                raise RuntimeError(f"Unresolved relocation {sym_name} (shndx={sym_shndx})")

            place = CAND_BASE + r_offset
            insn = struct.unpack_from("<I", text_bytes, r_offset)[0]
            if r_type in (28, 29):
                delta = (target_addr - (place + 8)) >> 2
                insn = (insn & 0xFF000000) | (delta & 0x00FFFFFF)
                struct.pack_into("<I", text_bytes, r_offset, insn)
            elif r_type == 2:
                addend = struct.unpack_from("<i", text_bytes, r_offset)[0]
                struct.pack_into("<I", text_bytes, r_offset, (target_addr + addend) & 0xFFFFFFFF)
            elif r_type in (43, 44):
                val = target_addr if r_type == 43 else (target_addr >> 16)
                imm16 = val & 0xFFFF
                imm4 = (imm16 >> 12) & 0xF
                imm12 = imm16 & 0xFFF
                insn = (insn & 0xFFF0F000) | (imm4 << 16) | imm12
                struct.pack_into("<I", text_bytes, r_offset, insn)
            else:
                raise RuntimeError(f"Unhandled reloc type {r_type} for {sym_name}")

    return bytes(text_bytes), bytes(rodata_bytes), CAND_BASE + func_off, func_size, rodata_base


STUB_ADDRS = [
    0x002C3BA8, 0x002C5F7C, 0x002BF710, 0x002BEF14, 0x002BF6D0,
    0x002BF460, 0x0025B8A8, 0x002BE7FC, 0x002BE77C, 0x002BF558,
    0x002BE548, 0x002BE828,
]


def setup_uc(code_bytes: bytes, cand_tuple, scenario: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)
    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(0x00FFF000, 0x1000)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(CAND_BASE, CAND_SIZE)

    st_addr = DATA_BASE
    ea_addr = DATA_BASE + 0x1000
    g9f_addr = DATA_BASE + 0x3000
    cb_addr = DATA_BASE + 0x3200
    str1_addr = DATA_BASE + 0x3300
    str2_addr = DATA_BASE + 0x3400
    lay_base = DATA_BASE + 0x4000

    uc.mem_write(0x004475B8, struct.pack("<I", st_addr))
    uc.mem_write(0x0044EA00, struct.pack("<I", ea_addr))
    uc.mem_write(0x0049F91C, struct.pack("<I", g9f_addr))

    st_buf = bytearray(0x40)
    struct.pack_into("<i", st_buf, 0x0C, scenario["mode"])
    struct.pack_into("<i", st_buf, 0x18, scenario["state"])
    st_buf[0x20] = scenario["flag20"]
    struct.pack_into("<i", st_buf, 0x24, scenario["t"])
    uc.mem_write(st_addr, bytes(st_buf))

    ea_buf = bytearray(0x1300)
    mgr_off = 0x124C
    struct.pack_into("<I", ea_buf, mgr_off + 0x00, 1)  # cnt
    struct.pack_into("<I", ea_buf, mgr_off + 0x0C, 0)  # prev
    ea_buf[mgr_off + 0x18] = scenario.get("mgr_dirty", 0)
    struct.pack_into("<I", ea_buf, mgr_off + 0x1C, cb_addr)
    uc.mem_write(ea_addr, bytes(ea_buf))
    uc.mem_write(cb_addr, b"\x1e\xff\x2f\xe1")

    g9f_buf = bytearray(0x100)
    struct.pack_into("<I", g9f_buf, 0xA8, 0x77)
    uc.mem_write(g9f_addr, bytes(g9f_buf))

    uc.mem_write(str1_addr, b"ShopTitle\x00")
    uc.mem_write(str2_addr, b"Potion\x00")

    gfd = bytearray(0x100)
    struct.pack_into("<h", gfd, 0xA6, scenario["total"])
    for i in range(scenario["total"]):
        struct.pack_into("<h", gfd, 0x54 + i * 2, 10 + i)
        gfd[0x74 + i] = scenario["new_flags"][i]
        struct.pack_into("<h", gfd, 0x84 + i * 2, scenario["qtys"][i])
    uc.mem_write(0x0049FD38, bytes(gfd))

    if cand_tuple is not None:
        text_bytes, rodata_bytes, entry_addr, _, rodata_base = cand_tuple
        uc.mem_write(CAND_BASE, text_bytes)
        if rodata_bytes:
            uc.mem_write(rodata_base, rodata_bytes)
    else:
        entry_addr = FUNC_ADDR

    logs = []
    lay_idx = [0]
    bx_lr = b"\x1e\xff\x2f\xe1"
    for a in STUB_ADDRS:
        uc.mem_write(a, bx_lr)
    if cand_tuple is None:
        uc.mem_write(0x002BE7FC, b"\x70\x47")  # Thumb bx lr for blx in ref

    def read_cstr(ptr):
        b = bytes(uc.mem_read(ptr, 32))
        return b.split(b"\x00", 1)[0].decode("ascii", errors="replace")

    def read_f(reg):
        return round(struct.unpack("<f", struct.pack("<I", uc.reg_read(reg)))[0], 3)

    def hook_code(uc_inst, address, size, user_data):
        if address == cb_addr:
            logs.append(("cb",))
        elif address == 0x002C3BA8:
            logs.append(("2c3ba8", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == 0x002C5F7C:
            logs.append(("2c5f7c", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, scenario.get("ret_c5f7c", 2))
        elif address == 0x002BF710:
            logs.append(("2bf710", read_f(UC_ARM_REG_S0)))
        elif address == 0x002BEF14:
            logs.append(("2bef14",))
        elif address == 0x002BF6D0:
            a0 = uc_inst.reg_read(UC_ARM_REG_R0)
            a1 = uc_inst.reg_read(UC_ARM_REG_R1)
            lptr = lay_base + lay_idx[0] * 0x10
            lay_idx[0] += 1
            buf = bytearray(0x10)
            struct.pack_into("<hh", buf, 8, (a1 & 0xF) + 1, (a0 & 0xF) + 2)
            uc_inst.mem_write(lptr, bytes(buf))
            uc_inst.reg_write(UC_ARM_REG_R0, lptr)
        elif address in (0x002BF460, 0x002BF558):
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<ii", uc_inst.mem_read(sp, 8))
            tag = "2bf460" if address == 0x002BF460 else "2bf558"
            logs.append((tag, uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2), struct.unpack("<i", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_R3)))[0], s0, s1))
        elif address == 0x0025B8A8:
            logs.append(("25b8a8", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, str1_addr)
        elif address == 0x002BE828:
            logs.append(("2be828", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, str2_addr)
        elif address == 0x002BE7FC:
            dst = uc_inst.reg_read(UC_ARM_REG_R0)
            fmt = read_cstr(uc_inst.reg_read(UC_ARM_REG_R1))
            arg = read_cstr(uc_inst.reg_read(UC_ARM_REG_R2))
            uc_inst.mem_write(dst, (arg + "\x00").encode("ascii"))
        elif address == 0x002BE77C:
            logs.append(("2be77c", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), read_cstr(uc_inst.reg_read(UC_ARM_REG_R2)), read_f(UC_ARM_REG_S0), read_f(UC_ARM_REG_S1), read_f(UC_ARM_REG_S2), read_f(UC_ARM_REG_S3), read_f(UC_ARM_REG_S4)))
        elif address == 0x002BE548:
            logs.append(("2be548", uc_inst.reg_read(UC_ARM_REG_R0), struct.unpack("<i", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_R1)))[0], uc_inst.reg_read(UC_ARM_REG_R2), uc_inst.reg_read(UC_ARM_REG_R3)))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)

    try:
        uc.emu_start(entry_addr, HALT_ADDR, count=200000)
    except Exception as e:
        raise RuntimeError(f"{e} at PC=0x{uc.reg_read(UC_ARM_REG_PC):08x}") from e

    return (
        uc.reg_read(UC_ARM_REG_R0),
        bytes(uc.mem_read(ea_addr + mgr_off, 0x20)),
        tuple(logs),
    )


def make_scenarios():
    return [
        {"name": "state_lt_2", "state": 1, "mode": 0, "flag20": 1, "t": 0, "total": 0, "new_flags": [], "qtys": []},
        {"name": "state_ge_11", "state": 11, "mode": 0, "flag20": 1, "t": 0, "total": 0, "new_flags": [], "qtys": []},
        {"name": "state_other", "state": 3, "mode": 0, "flag20": 1, "t": 0, "total": 0, "new_flags": [], "qtys": []},
        {"name": "state5_flag0", "state": 5, "mode": 0, "flag20": 0, "t": 0, "total": 0, "new_flags": [], "qtys": []},
        {"name": "state5_mode0_full", "state": 5, "mode": 0, "flag20": 1, "t": 4, "total": 2, "new_flags": [1, 0], "qtys": [27, 5]},
        {"name": "state6_mode2_blink_off", "state": 6, "mode": 2, "flag20": 1, "t": 25, "total": 1, "new_flags": [1], "qtys": [9]},
    ]


def run_diff(cand_tuple, code_bytes):
    for sc in make_scenarios():
        ref = setup_uc(code_bytes, None, sc)
        try:
            got = setup_uc(code_bytes, cand_tuple, sc)
        except Exception as e:
            return False, f"{sc['name']} fault: {e}"
        if ref != got:
            for idx, label in enumerate(["r0", "mgr", "logs"]):
                if ref[idx] != got[idx]:
                    return False, f"{sc['name']} mismatch in {label}: ref={ref[idx]} got={got[idx]}"
    return True, "ok"


def main():
    os.makedirs(REPO_ROOT / "build", exist_ok=True)
    res = compile_tu_armv6k(SRC_CPP, CAND_OBJ)
    if res.returncode != 0:
        print(f"COMPILE FAIL:\n{res.stdout}\n{res.stderr}")
        sys.exit(1)

    code_bytes = CODE_BIN.read_bytes()
    elf_bytes = CAND_OBJ.read_bytes()
    addr_map = {
        "ui_func_002c3ba8": 0x002C3BA8,
        "ui_func_002c5f7c": 0x002C5F7C,
        "ui_func_002bf710": 0x002BF710,
        "script_vm_func_002bef14": 0x002BEF14,
        "camp_func_002bf6d0": 0x002BF6D0,
        "ui_func_002bf460": 0x002BF460,
        "script_vm_func_0025b8a8": 0x0025B8A8,
        "ui_func_002be7fc": 0x002BE7FC,
        "ui_func_002be77c": 0x002BE77C,
        "func_002bf558": 0x002BF558,
        "script_vm_func_002be548": 0x002BE548,
        "script_vm_func_002be828": 0x002BE828,
        "__aeabi_idivmod": 0x002C6C10,
        "__aeabi_idiv": 0x002C6C10,
    }
    cand_tuple = load_cand_elf(elf_bytes, addr_map)

    ok, detail = run_diff(cand_tuple, code_bytes)
    if not ok:
        print(f"DIFF FAIL: {detail}")
        sys.exit(1)
    print(f"DIFF PASS: {len(make_scenarios())} scenarios matched")

    text_bytes, rodata_bytes, entry_addr, func_size, rodata_base = cand_tuple
    entry_off = entry_addr - CAND_BASE
    mut_offsets = [0x20, 0xA0, 0x120, 0x1E0, 0x2A0]
    for i, delta in enumerate(mut_offsets, 1):
        if delta >= func_size:
            delta = func_size - 4 * i
        mut_text = bytearray(text_bytes)
        mut_text[entry_off + delta : entry_off + delta + 4] = b"\x00\x00\xa0\xe1"
        mok, mdetail = run_diff((bytes(mut_text), rodata_bytes, entry_addr, func_size, rodata_base), code_bytes)
        if mok:
            print(f"NEGATIVE CONTROL FAIL (mut{i} +0x{delta:x}): mutation unexpectedly passed!")
            sys.exit(1)
        print(f"NEGATIVE CONTROL PASS (mut{i} +0x{delta:x}): detected {mdetail}")

    print("ALL PASS")


if __name__ == "__main__":
    main()
