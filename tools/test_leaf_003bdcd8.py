#!/usr/bin/env python3
"""Differential test for camp_func_003bdcd8 (0x003bdcd8, 2180B)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_003bdcd8.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003BDCD8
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
        if name == "camp_func_003bdcd8" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("camp_func_003bdcd8 not found in .symtab")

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
    0x00293C98, 0x002AE3F0, 0x002B4854, 0x00282B94, 0x002475E4,
    0x0027DCA0, 0x002B47CC, 0x003BEDD0, 0x003BEB40, 0x002A89E4,
    0x002AE394, 0x0028412C, 0x003BDC10, 0x0029EE4C, 0x0023EC3C,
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

    # Layout in DATA_BASE:
    # 0x0000: ui (0x4600)
    # 0x5000: skill (0x80)
    # 0x5100: item (0x80)
    # 0x5200: primary_row (0x300)
    # 0x5500: secondary_row (0x300)
    # 0x5800: ctx2 (0x80)
    # 0x5900: rec_a89e4 (0x40)
    # 0x5A00: rec_7dca0 (0x100)
    ui_addr = DATA_BASE
    skill_addr = DATA_BASE + 0x5000
    item_addr = DATA_BASE + 0x5100
    prim_addr = DATA_BASE + 0x5200
    sec_addr = DATA_BASE + 0x5500
    ctx2_addr = DATA_BASE + 0x5800
    rec_a8_addr = DATA_BASE + 0x5900
    rec_7d_addr = DATA_BASE + 0x5A00

    ui_buf = bytearray(0x4600)
    struct.pack_into("<I", ui_buf, 0x00E0, scenario.get("ui_e0", 0))
    struct.pack_into("<I", ui_buf, 0x44A0, scenario.get("ui_44a0", 0))
    struct.pack_into("<I", ui_buf, 0x44AC, scenario.get("ui_44ac", 0))
    uc.mem_write(ui_addr, bytes(ui_buf))

    if scenario.get("has_skill", True):
        sk = bytearray(0x80)
        sk[0x23] = scenario.get("kind", 0)
        struct.pack_into("<H", sk, 0x2C, scenario.get("sk2c", 50))
        struct.pack_into("<H", sk, 0x36, scenario.get("sk36", 100))
        struct.pack_into("<I", sk, 0x38, scenario.get("sk38", 0))
        sk[0x43] = scenario.get("sk43", 0)
        sk[0x44] = scenario.get("sk44", 0)
        sk[0x47] = scenario.get("sk47", 0)
        sk[0x49] = scenario.get("sk49", 0)
        struct.pack_into("<H", sk, 0x4C, scenario.get("sk4c", 0))
        sk[0x4E] = scenario.get("sk4e", 0)
        uc.mem_write(skill_addr, bytes(sk))

    if scenario.get("has_item", False):
        it = bytearray(0x80)
        struct.pack_into("<H", it, 0x64, scenario.get("it64", 0))
        it[0x68] = scenario.get("it68", 0)
        uc.mem_write(item_addr, bytes(it))

    prim = bytearray(0x300)
    struct.pack_into("<I", prim, 0x00, scenario.get("prim_flags", 0))
    struct.pack_into("<H", prim, 0x1C6, scenario.get("prim_1c6", 0))
    uc.mem_write(prim_addr, bytes(prim))

    sec = bytearray(0x300)
    struct.pack_into("<h", sec, 0x1B4, scenario.get("sec_1b4", 200))
    struct.pack_into("<h", sec, 0x1B6, scenario.get("sec_1b6", 300))
    struct.pack_into("<H", sec, 0x1C6, scenario.get("sec_1c6", 0))
    for slot, w in scenario.get("sec_slots", {}).items():
        struct.pack_into("<H", sec, 0x1F2 + slot * 2, w)
    uc.mem_write(sec_addr, bytes(sec))

    ctx2 = bytearray(0x80)
    ctx2[0x52] = scenario.get("ctx2_52", 0)
    uc.mem_write(ctx2_addr, bytes(ctx2))

    rec_a8 = bytearray(0x40)
    struct.pack_into("<h", rec_a8, 0x0E, scenario.get("rec_a8_e", 250))
    uc.mem_write(rec_a8_addr, bytes(rec_a8))

    rec_7d = bytearray(0x100)
    struct.pack_into("<h", rec_7d, 0xEA, scenario.get("rec_7d_ea", 180))
    uc.mem_write(rec_7d_addr, bytes(rec_7d))

    if cand_tuple is not None:
        text_bytes, rodata_bytes, entry_addr, _, rodata_base = cand_tuple
        uc.mem_write(CAND_BASE, text_bytes)
        if rodata_bytes:
            uc.mem_write(rodata_base, rodata_bytes)
    else:
        entry_addr = FUNC_ADDR

    logs = []
    bx_lr = b"\x1e\xff\x2f\xe1"
    for a in STUB_ADDRS:
        uc.mem_write(a, bx_lr)

    def hook_code(uc_inst, address, size, user_data):
        if address == 0x00293C98:
            uc_inst.reg_write(UC_ARM_REG_R0, ui_addr)
        elif address == 0x002AE3F0:
            uc_inst.reg_write(UC_ARM_REG_R0, skill_addr if scenario.get("has_skill", True) else 0)
        elif address == 0x002B4854:
            uc_inst.reg_write(UC_ARM_REG_R0, item_addr if scenario.get("has_item", False) else 0)
        elif address == 0x00282B94:
            idx = struct.unpack("<i", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_R1)))[0]
            if idx == scenario["primary_id"]:
                uc_inst.reg_write(UC_ARM_REG_R0, prim_addr)
            elif scenario.get("sec_is_null"):
                uc_inst.reg_write(UC_ARM_REG_R0, 0)
            else:
                uc_inst.reg_write(UC_ARM_REG_R0, sec_addr)
        elif address == 0x002475E4:
            out = uc_inst.reg_read(UC_ARM_REG_R0)
            vbuf = bytearray(0x24)
            struct.pack_into("<H", vbuf, 0x02, scenario.get("view_2", 0))
            struct.pack_into("<h", vbuf, 0x0A, scenario.get("view_a", 10))
            vbuf[0x1D] = scenario.get("view_1d", 1)
            vbuf[0x1E] = scenario.get("view_1e", 0)
            vbuf[0x1F] = scenario.get("view_1f", 1) & 0xFF
            vbuf[0x20] = scenario.get("view_20", 2) & 0xFF
            uc_inst.mem_write(out, bytes(vbuf))
        elif address == 0x0027DCA0:
            uc_inst.reg_write(UC_ARM_REG_R0, rec_7d_addr)
        elif address == 0x002B47CC:
            uc_inst.reg_write(UC_ARM_REG_R0, ctx2_addr)
        elif address == 0x003BEDD0:
            s0 = struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_S0)))[0]
            s1 = struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_S1)))[0]
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            st0, st1, st2 = struct.unpack("<iii", uc_inst.mem_read(sp, 12))
            logs.append(("3bedd0", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), st0, st1, st2, round(s0, 3), round(s1, 3)))
            uc_inst.reg_write(UC_ARM_REG_R0, scenario.get("ret_3bedd0", 120))
        elif address == 0x003BEB40:
            s0 = struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_S0)))[0]
            s1 = struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_S1)))[0]
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            st0 = struct.unpack("<i", uc_inst.mem_read(sp, 4))[0]
            logs.append(("3beb40", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R3), st0, round(s0, 3), round(s1, 3)))
            uc_inst.reg_write(UC_ARM_REG_R0, scenario.get("ret_3beb40", 360))
        elif address == 0x002A89E4:
            logs.append(("2a89e4", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, rec_a8_addr)
        elif address == 0x002AE394:
            uc_inst.reg_write(UC_ARM_REG_R0, 7)
        elif address == 0x0028412C:
            logs.append(("28412c", uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2)))
            uc_inst.reg_write(UC_ARM_REG_R0, 15)
        elif address == 0x003BDC10:
            logs.append(("3bdc10", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", 1.25))[0])
        elif address == 0x0029EE4C:
            logs.append(("29ee4c", uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, scenario.get("ret_29ee4c", 0))
        elif address == 0x0023EC3C:
            logs.append(("23ec3c", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, 5)

    uc.hook_add(UC_HOOK_CODE, hook_code)

    sp_top = STACK_BASE + STACK_SIZE - 0x100
    uc.mem_write(sp_top, struct.pack("<iiii", scenario["primary_id"], scenario["secondary_id"], 0, scenario.get("a7", 0)))
    uc.reg_write(UC_ARM_REG_SP, sp_top)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.reg_write(UC_ARM_REG_R0, scenario.get("out_mode", 1))
    uc.reg_write(UC_ARM_REG_R1, 0x11)
    uc.reg_write(UC_ARM_REG_R2, 0x22)
    uc.reg_write(UC_ARM_REG_R3, 0x33)
    uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", scenario.get("scale", 100.0)))[0])

    try:
        uc.emu_start(entry_addr, HALT_ADDR, count=100000)
    except Exception as e:
        raise RuntimeError(f"{e} at PC=0x{uc.reg_read(UC_ARM_REG_PC):08x}") from e

    r0 = struct.unpack("<i", struct.pack("<I", uc.reg_read(UC_ARM_REG_R0)))[0]
    return r0, tuple(logs)


def make_scenarios():
    return [
        {"name": "early_view1d_0_view1e_1", "primary_id": 1, "secondary_id": 2, "view_1d": 0, "view_1e": 1},
        {"name": "skill_flag_abort", "primary_id": 1, "secondary_id": 2, "sk38": 0x8000},
        {
            "name": "kind0_slots_clamp",
            "primary_id": 1, "secondary_id": 2, "kind": 0, "sk4c": 300, "sk4e": 1,
            "sec_slots": {0: 0x0400, 1: 0x0800, 2: 0x1400, 3: 0x0C00, 9: 0x0C00, 17: 0x1000, 7: 0x1800},
            "sec_1b6": 9999,
        },
        {
            "name": "kind0_bedd0_affinities_rng",
            "primary_id": 1, "secondary_id": 2, "kind": 0, "sk4c": 0,
            "prim_1c6": 0x200, "sec_1c6": 0x80, "sec_1b6": 500, "scale": 150.0,
        },
        {"name": "kind1_half_hp", "primary_id": 1, "secondary_id": 2, "kind": 1, "sk49": 1, "sec_1b4": 101},
        {"name": "kind1_pct_hp", "primary_id": 1, "secondary_id": 2, "kind": 1, "sk47": 35, "sec_1b4": 200},
        {"name": "kind1_beb40_clamp100", "primary_id": 1, "secondary_id": 2, "kind": 1, "sk4c": 0, "ret_3beb40": 450},
        {"name": "kind3_fa0_out0", "primary_id": 1, "secondary_id": 2, "kind": 3, "sk36": 0x0FA0, "out_mode": 0, "sec_1c6": 8, "sec_1b6": 50},
        {"name": "kind3_curve_bonus_out0", "primary_id": 1, "secondary_id": 2, "kind": 3, "sk36": 80, "prim_flags": 2, "out_mode": 0},
        {"name": "kind8_a7_5", "primary_id": 1, "secondary_id": 2, "kind": 8, "sk44": 1, "a7": 5, "sec_1b4": 42},
        {"name": "kind8_a7_other", "primary_id": 1, "secondary_id": 2, "kind": 8, "sk44": 1, "a7": 0, "sec_1b4": 42},
        {"name": "item_pct_low_id", "primary_id": 1, "secondary_id": 5, "has_skill": False, "has_item": True, "it68": 50, "out_mode": 0},
        {"name": "item_pct_high_id", "primary_id": 1, "secondary_id": 0x70, "has_skill": False, "has_item": True, "it68": 40, "out_mode": 0, "ret_29ee4c": 1},
        {"name": "normal_attack_ctx2", "primary_id": 1, "secondary_id": 2, "has_skill": False, "has_item": False, "prim_flags": 2, "ctx2_52": 2},
    ]


def run_diff(cand_tuple, code_bytes):
    for sc in make_scenarios():
        ref = setup_uc(code_bytes, None, sc)
        try:
            got = setup_uc(code_bytes, cand_tuple, sc)
        except Exception as e:
            return False, f"{sc['name']} fault: {e}"
        if ref != got:
            return False, f"{sc['name']} mismatch: ref={ref} got={got}"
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
        "ui_func_00293c98": 0x00293C98,
        "battle_func_002ae3f0": 0x002AE3F0,
        "camp_func_002b4854": 0x002B4854,
        "ui_func_00282b94": 0x00282B94,
        "camp_func_002475e4": 0x002475E4,
        "ui_func_0027dca0": 0x0027DCA0,
        "engine_func_002b47cc": 0x002B47CC,
        "ui_func_003bedd0": 0x003BEDD0,
        "ui_func_003beb40": 0x003BEB40,
        "camp_func_002a89e4": 0x002A89E4,
        "script_vm_func_002ae394": 0x002AE394,
        "func_0028412c": 0x0028412C,
        "ui_func_003bdc10": 0x003BDC10,
        "camp_func_0029ee4c": 0x0029EE4C,
        "script_vm_func_0023ec3c": 0x0023EC3C,
    }
    cand_tuple = load_cand_elf(elf_bytes, addr_map)

    ok, detail = run_diff(cand_tuple, code_bytes)
    if not ok:
        print(f"DIFF FAIL: {detail}")
        sys.exit(1)
    print(f"DIFF PASS: {len(make_scenarios())} scenarios matched")

    text_bytes, rodata_bytes, entry_addr, func_size, rodata_base = cand_tuple
    entry_off = entry_addr - CAND_BASE
    mut_offsets = [0x40, 0x100, 0x1C0, 0x280, 0x3C0]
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
