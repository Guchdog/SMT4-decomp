#!/usr/bin/env python3
"""Differential test for engine_func_0030dc74 (0x0030dc74, 2020B)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
CAND_OBJ = REPO_ROOT / "build" / "test_leaf_0030dc74.o"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0030DC74
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
DATA_BASE = 0x09000000
DATA_SIZE = 0x00020000
CAND_BASE = 0x00600000
CAND_SIZE = 0x00100000
HALT_ADDR = 0x00FFFFF0

STUB_BASE = 0x09010000
STUB_STATE = 0x09012000  # +0: rng_idx, +4: urng, +8: log_idx, +0x10..: logs


def enable_vfp(uc: Uc) -> None:
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)


def parse_elf_sections_and_syms(data: bytes):
    e_shoff = struct.unpack_from("<I", data, 0x20)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sh = struct.unpack_from("<10I", data, off)
        sections.append(sh)
    shstr_off = sections[e_shstrndx][4]
    shstr_sz = sections[e_shstrndx][5]
    shstr = data[shstr_off : shstr_off + shstr_sz]

    def get_str(tbl: bytes, idx: int) -> str:
        end = tbl.find(b"\x00", idx)
        return tbl[idx:end].decode("ascii", errors="replace")

    sec_by_name = {}
    for idx, sh in enumerate(sections):
        sec_by_name[get_str(shstr, sh[0])] = (idx, sh)

    symtab_sh = sec_by_name[".symtab"][1]
    strtab_sh = sec_by_name[".strtab"][1]
    strtab = data[strtab_sh[4] : strtab_sh[4] + strtab_sh[5]]
    sym_off, sym_sz, sym_entsize = symtab_sh[4], symtab_sh[5], symtab_sh[9]
    syms = {}
    for i in range(sym_sz // sym_entsize):
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, sym_off + i * sym_entsize
        )
        name = get_str(strtab, st_name)
        syms[i] = (name, st_value, st_size, st_info, st_shndx)
    return sections, sec_by_name, syms


def load_cand_elf(elf_bytes: bytes, addr_map: dict):
    sections, sec_by_name, syms = parse_elf_sections_and_syms(elf_bytes)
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
        if name == "engine_func_0030dc74" and shndx == text_idx:
            func_off = val
            func_size = sz
            break
    if func_off is None:
        raise RuntimeError("engine_func_0030dc74 not found in .symtab")

    for sname, (sidx, sh) in sec_by_name.items():
        if not sname.startswith(".rel"):
            continue
        target_sec = sh[7]
        if target_sec != text_idx:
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
            if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                delta = (target_addr - (place + 8)) >> 2
                insn = (insn & 0xFF000000) | (delta & 0x00FFFFFF)
                struct.pack_into("<I", text_bytes, r_offset, insn)
            elif r_type == 2:  # R_ARM_ABS32
                addend = struct.unpack_from("<i", text_bytes, r_offset)[0]
                struct.pack_into("<I", text_bytes, r_offset, (target_addr + addend) & 0xFFFFFFFF)
            elif r_type in (43, 44):  # R_ARM_MOVW_ABS_NC / R_ARM_MOVT_ABS
                val = target_addr if r_type == 43 else (target_addr >> 16)
                imm16 = val & 0xFFFF
                imm4 = (imm16 >> 12) & 0xF
                imm12 = imm16 & 0xFFF
                insn = (insn & 0xFFF0F000) | (imm4 << 16) | imm12
                struct.pack_into("<I", text_bytes, r_offset, insn)
            else:
                raise RuntimeError(f"Unhandled reloc type {r_type} for {sym_name}")

    return bytes(text_bytes), bytes(rodata_bytes), CAND_BASE + func_off, rodata_base


def build_stubs():
    """Return map of stub address -> handler(uc, state_dict)."""
    bx_lr = b"\x1e\xff\x2f\xe1"
    sqrtf_addr = 0x006F0000

    def h_rng_f(uc, st):
        idx = st["rng_idx"]
        st["rng_idx"] = idx + 1
        val = (idx & 0x3F) / 64.0
        uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", val))[0])

    def h_rng_u(uc, st):
        val = st["urng"]
        st["urng"] = (val + 1) & 0xFFFFFFFF
        uc.reg_write(UC_ARM_REG_R0, val)

    def h_dt(uc, st):
        uc.reg_write(UC_ARM_REG_R0, 1)

    def h_b9d0(uc, st):
        st["logs"].append((1, uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))

    def h_b874(uc, st):
        p = uc.reg_read(UC_ARM_REG_R0)
        cfg = uc.reg_read(UC_ARM_REG_R1)
        life = struct.unpack("<i", struct.pack("<I", uc.reg_read(UC_ARM_REG_R2)))[0]
        prev_ptr = uc.reg_read(UC_ARM_REG_R3)
        prev0, prev1 = struct.unpack("<ff", uc.mem_read(prev_ptr, 8))
        st["logs"].append((2, p, cfg, life, round(prev0, 4), round(prev1, 4)))
        uc.mem_write(p + 0x18, struct.pack("<ff", 1.5, 2.0))

    def h_curve(uc, st):
        curve = uc.reg_read(UC_ARM_REG_R0)
        frame = struct.unpack("<i", struct.pack("<I", uc.reg_read(UC_ARM_REG_R1)))[0]
        cnt = uc.reg_read(UC_ARM_REG_R2)
        st["logs"].append((3, curve, frame, cnt))
        val = (frame + 2) * 0.25
        uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", val))[0])

    def h_afec(uc, st):
        st["logs"].append((4, uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))

    def h_b804(uc, st):
        st["logs"].append((5, uc.reg_read(UC_ARM_REG_R0), uc.reg_read(UC_ARM_REG_R1)))

    def h_sqrtf(uc, st):
        import math
        s0_bits = uc.reg_read(UC_ARM_REG_S0)
        x = struct.unpack("<f", struct.pack("<I", s0_bits))[0]
        val = math.sqrt(x) if x >= 0.0 else 0.0
        uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", val))[0])

    return {
        0x0024BA44: (bx_lr, h_rng_f),
        0x0024B990: (bx_lr, h_rng_u),
        0x00269CB8: (bx_lr, h_dt),
        0x0024B9D0: (bx_lr, h_b9d0),
        0x0024B874: (bx_lr, h_b874),
        0x00269768: (bx_lr, h_curve),
        0x0024AFEC: (bx_lr, h_afec),
        0x0024B804: (bx_lr, h_b804),
        sqrtf_addr: (bx_lr, h_sqrtf),
    }


def setup_uc(code_bytes: bytes, cand_tuple, stubs: dict, scenario: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    enable_vfp(uc)
    uc.mem_map(CODE_BASE, 0x00500000)
    uc.mem_write(CODE_BASE, code_bytes)
    uc.mem_map(0x00FFF000, 0x1000)
    uc.mem_map(STACK_BASE, STACK_SIZE)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(CAND_BASE, CAND_SIZE)

    st = {"rng_idx": scenario["rng_idx"], "urng": scenario["urng"], "logs": []}
    handlers = {}
    for addr, (code_stub, fn) in stubs.items():
        uc.mem_write(addr, code_stub)
        handlers[addr] = fn

    def hook_code(uc_inst, address, size, user_data):
        fn = handlers.get(address)
        if fn is not None:
            fn(uc_inst, st)

    uc.hook_add(UC_HOOK_CODE, hook_code)

    if cand_tuple is not None:
        text_bytes, rodata_bytes, entry_addr, rodata_base = cand_tuple
        uc.mem_write(CAND_BASE, text_bytes)
        if rodata_bytes:
            uc.mem_write(rodata_base, rodata_bytes)
    else:
        entry_addr = FUNC_ADDR

    # Layout in DATA_BASE:
    # 0x0000: sys (0x40)
    # 0x0100: cfg (0x140)
    # 0x0400: particles (count * 0x28)
    # 0x0800: aux (count * 0x1c)
    sys_addr = DATA_BASE
    cfg_addr = DATA_BASE + 0x100
    part_addr = DATA_BASE + 0x400
    aux_addr = DATA_BASE + 0x800

    sys_buf = bytearray(0x40)
    struct.pack_into("<I", sys_buf, 0x04, scenario["count"])
    struct.pack_into("<I", sys_buf, 0x0C, scenario["sys_flags"])
    struct.pack_into("<i", sys_buf, 0x10, scenario["sys_time"])
    struct.pack_into("<f", sys_buf, 0x14, scenario["accum"])
    struct.pack_into("<I", sys_buf, 0x18, part_addr)
    struct.pack_into("<I", sys_buf, 0x1C, aux_addr)
    struct.pack_into("<I", sys_buf, 0x20, cfg_addr)
    uc.mem_write(sys_addr, bytes(sys_buf))

    cfg_buf = bytearray(0x140)
    for idx, val in enumerate(scenario["emitter_pos"]):
        struct.pack_into("<f", cfg_buf, idx * 4, val)
    struct.pack_into("<i", cfg_buf, 0x20, scenario["spawn_limit"])
    struct.pack_into("<I", cfg_buf, 0x24, scenario["spawn_rate"])
    struct.pack_into("<f", cfg_buf, 0x28, scenario["rate_rand"])
    struct.pack_into("<f", cfg_buf, 0x6C, scenario["scale_var"])
    struct.pack_into("<f", cfg_buf, 0x98, scenario["rot_var"])
    cfg_buf[0x9C] = scenario["shape_mode"]
    struct.pack_into("<i", cfg_buf, 0xB8, scenario["max_life"])
    cfg_buf[0xBD] = scenario["burst_byte"]
    struct.pack_into("<f", cfg_buf, 0xC8, scenario["dist_base"])
    struct.pack_into("<f", cfg_buf, 0xCC, scenario["dist_var"])
    struct.pack_into("<f", cfg_buf, 0xD0, scenario["spd_base"])
    struct.pack_into("<f", cfg_buf, 0xD4, scenario["spd_var"])
    struct.pack_into("<f", cfg_buf, 0xD8, scenario["drag"])
    struct.pack_into("<f", cfg_buf, 0xDC, scenario["gravity_y"])
    uc.mem_write(cfg_addr, bytes(cfg_buf))

    part_buf = bytearray(max(1, scenario["count"]) * 0x28)
    aux_buf = bytearray(max(1, scenario["count"]) * 0x1C)
    for i, p in enumerate(scenario["particles"]):
        poff = i * 0x28
        for j in range(4):
            struct.pack_into("<f", part_buf, poff + j * 4, p["pos"][j])
        struct.pack_into("<i", part_buf, poff + 0x10, p["life"])
        struct.pack_into("<f", part_buf, poff + 0x18, p.get("sx", 1.0))
        struct.pack_into("<f", part_buf, poff + 0x1C, p.get("rot", 0.0))
        aoff = i * 0x1C
        for j in range(7):
            struct.pack_into("<f", aux_buf, aoff + j * 4, p["aux"][j])
    uc.mem_write(part_addr, bytes(part_buf))
    uc.mem_write(aux_addr, bytes(aux_buf))

    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + STACK_SIZE - 0x100)
    uc.reg_write(UC_ARM_REG_LR, HALT_ADDR)
    uc.reg_write(UC_ARM_REG_R0, sys_addr)
    try:
        uc.emu_start(entry_addr, HALT_ADDR, count=500000)
    except Exception as e:
        raise RuntimeError(
            f"{e} at PC=0x{uc.reg_read(UC_ARM_REG_PC):08x} LR=0x{uc.reg_read(UC_ARM_REG_LR):08x} entry=0x{entry_addr:08x}"
        ) from e

    return (
        bytes(uc.mem_read(sys_addr, 0x40)),
        bytes(uc.mem_read(part_addr, max(1, scenario["count"]) * 0x28)),
        bytes(uc.mem_read(aux_addr, max(1, scenario["count"]) * 0x1C)),
        tuple(st["logs"]),
        (st["rng_idx"], st["urng"]),
    )


def make_scenarios():
    base_p = [
        {"pos": [1.0, 2.0, 3.0, 1.0], "life": 2, "aux": [0.5, 0.5, 0.0, 3.0, 1.1, 0.2, 0.9]},
        {"pos": [0.0, 0.0, 0.0, 0.0], "life": -1, "aux": [0.0] * 7},
        {"pos": [2.0, -1.0, 0.5, 1.0], "life": 10, "aux": [1.0, 0.0, 0.0, 2.0, 1.0, 0.0, 1.0]},
        {"pos": [0.0, 0.0, 0.0, 0.0], "life": -2, "aux": [0.0] * 7},
    ]
    return [
        # 1. Early exit max_life == 0
        {
            "name": "max_life_zero",
            "count": 2, "sys_flags": 0, "sys_time": 0, "accum": 0.0,
            "emitter_pos": [1.0, 2.0, 3.0, 1.0],
            "spawn_limit": 0, "spawn_rate": 1, "rate_rand": 0.0,
            "scale_var": 0.2, "rot_var": 0.3, "shape_mode": 0,
            "max_life": 0, "burst_byte": 0,
            "dist_base": 5.0, "dist_var": 0.2, "spd_base": 2.0, "spd_var": 0.1,
            "drag": -0.1, "gravity_y": 0.05,
            "particles": base_p[:2], "rng_idx": 1, "urng": 7,
        },
        # 2. Burst mode (sys_time == 0, burst_byte != 0, rate_rand > 0, shape_mode == 1)
        {
            "name": "burst_mode_shape1",
            "count": 4, "sys_flags": 0, "sys_time": 0, "accum": 0.25,
            "emitter_pos": [10.0, 20.0, 30.0, 1.0],
            "spawn_limit": 5, "spawn_rate": 2, "rate_rand": 0.25,
            "scale_var": 0.4, "rot_var": 0.5, "shape_mode": 1,
            "max_life": 10, "burst_byte": 1,
            "dist_base": 4.0, "dist_var": 0.5, "spd_base": -2.0, "spd_var": 0.2,
            "drag": -0.5, "gravity_y": 0.1,
            "particles": base_p, "rng_idx": 3, "urng": 15,
        },
        # 3. Normal mode with spawn_limit reached (spawn_limit <= sys_time)
        {
            "name": "spawn_limit_reached",
            "count": 4, "sys_flags": 1, "sys_time": 5, "accum": 1.5,
            "emitter_pos": [1.0, 2.0, 3.0, 1.0],
            "spawn_limit": 5, "spawn_rate": 3, "rate_rand": 0.0,
            "scale_var": 0.1, "rot_var": 0.2, "shape_mode": 2,
            "max_life": 10, "burst_byte": 1,
            "dist_base": 3.0, "dist_var": 0.0, "spd_base": 1.5, "spd_var": 0.0,
            "drag": -10.0, "gravity_y": 0.2,
            "particles": base_p, "rng_idx": 0, "urng": 2,
        },
        # 4. Accumulator spawn with rate_rand == 0, sys_flags & 1, shape_mode == 2
        {
            "name": "accum_spawn_shape2",
            "count": 4, "sys_flags": 1, "sys_time": 2, "accum": 0.75,
            "emitter_pos": [5.0, 5.0, 5.0, 1.0],
            "spawn_limit": 0, "spawn_rate": 2, "rate_rand": 0.0,
            "scale_var": 0.3, "rot_var": 0.3, "shape_mode": 2,
            "max_life": 10, "burst_byte": 0,
            "dist_base": 2.5, "dist_var": 0.4, "spd_base": 3.0, "spd_var": 0.2,
            "drag": 0.25, "gravity_y": -0.1,
            "particles": base_p, "rng_idx": 5, "urng": 9,
        },
        # 5. Accumulator spawn with rate_rand > 0, count == 0
        {
            "name": "count_zero_accum",
            "count": 0, "sys_flags": 0, "sys_time": 1, "accum": 0.5,
            "emitter_pos": [0.0] * 4,
            "spawn_limit": 0, "spawn_rate": 3, "rate_rand": 0.5,
            "scale_var": 0.0, "rot_var": 0.0, "shape_mode": 0,
            "max_life": 8, "burst_byte": 0,
            "dist_base": 1.0, "dist_var": 0.0, "spd_base": 1.0, "spd_var": 0.0,
            "drag": 0.0, "gravity_y": 0.0,
            "particles": [], "rng_idx": 2, "urng": 0,
        },
        # 6. Burst mode with rate_rand <= 0, rng_idx producing zero vector (len == 0)
        {
            "name": "burst_zero_len_vec",
            "count": 2, "sys_flags": 0, "sys_time": 0, "accum": 0.0,
            "emitter_pos": [1.0, 1.0, 1.0, 1.0],
            "spawn_limit": 0, "spawn_rate": 1, "rate_rand": 0.0,
            "scale_var": 0.1, "rot_var": 0.1, "shape_mode": 0,
            "max_life": 6, "burst_byte": 1,
            "dist_base": 2.0, "dist_var": 0.1, "spd_base": 1.0, "spd_var": 0.1,
            "drag": -5.0, "gravity_y": 0.5,
            "particles": [
                {"pos": [0.0] * 4, "life": -1, "aux": [0.0] * 7},
                {"pos": [0.0] * 4, "life": -1, "aux": [0.0] * 7},
            ],
            "rng_idx": 32, "urng": 4,
        },
    ]


def run_diff(cand_tuple, code_bytes, stubs):
    for sc in make_scenarios():
        ref = setup_uc(code_bytes, None, stubs, sc)
        try:
            got = setup_uc(code_bytes, cand_tuple, stubs, sc)
        except Exception as e:
            return False, f"{sc['name']} fault: {e}"
        if ref != got:
            for idx, label in enumerate(["sys", "particles", "aux", "logs", "rng"]):
                if ref[idx] != got[idx]:
                    return False, f"{sc['name']} mismatch in {label}"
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
        "engine_func_0024ba44": 0x0024BA44,
        "engine_func_0024b990": 0x0024B990,
        "func_0024b9d0": 0x0024B9D0,
        "ui_func_0024b874": 0x0024B874,
        "func_00269768": 0x00269768,
        "func_0024afec": 0x0024AFEC,
        "func_0024b804": 0x0024B804,
        "ui_func_00269cb8": 0x00269CB8,
        "ui_func_002c6c10": 0x002C6C10,
        "sqrtf": 0x006F0000,
    }
    cand_tuple = load_cand_elf(elf_bytes, addr_map)
    stubs = build_stubs()

    ok, detail = run_diff(cand_tuple, code_bytes, stubs)
    if not ok:
        print(f"DIFF FAIL: {detail}")
        sys.exit(1)
    print(f"DIFF PASS: {len(make_scenarios())} scenarios matched")

    # 5 unique negative/mutation controls
    text_bytes, rodata_bytes, entry_addr, rodata_base = cand_tuple
    entry_off = entry_addr - CAND_BASE
    mutations = [
        ("neg1_skip_early_ret", 0x0030DCA4, b"\x00\x00\xa0\xe1"),  # nop at beq 0x30df94? Wait: mutate cand!
    ]
    # Mutate compiled candidate instructions at distinct offsets from entry_off
    mut_specs = [
        ("neg1_nop_entry", entry_off + 0x10),
        ("neg2_nop_mid1", entry_off + 0x80),
        ("neg3_nop_mid2", entry_off + 0x160),
        ("neg4_nop_mid3", entry_off + 0x240),
        ("neg5_nop_late", entry_off + 0x320),
    ]
    for mname, moff in mut_specs:
        mut_text = bytearray(text_bytes)
        mut_text[moff : moff + 4] = b"\x00\x00\xa0\xe1"  # NOP
        mok, mdetail = run_diff((bytes(mut_text), rodata_bytes, entry_addr, rodata_base), code_bytes, stubs)
        if mok:
            print(f"NEGATIVE CONTROL FAIL ({mname}): mutation unexpectedly passed!")
            sys.exit(1)
        print(f"NEGATIVE CONTROL PASS ({mname}): detected {mdetail}")

    print("ALL PASS")


if __name__ == "__main__":
    main()
