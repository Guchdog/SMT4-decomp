#!/usr/bin/env python3
"""Offline ARMv6K Unicorn differential experiment for 0x002d966c."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

import unicorn
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

FUNC = 0x002D966C
FUNC_END = 0x002DAB44
ORIG_SIZE = FUNC_END - FUNC  # 5336 bytes

TEXT = 0x00100000
TEXT_SIZE = 0x00400000
DATA = 0x02000000
DATA_SIZE = 0x00020000
RODATA = 0x03000000
RODATA_SIZE = 0x00010000
INJECT = 0x04000000
INJECT_SIZE = 0x00010000
STACK = 0x08000000
STACK_SIZE = 0x00010000
SP = STACK + 0x8000
RETURN = INJECT + 0xF000

GLOBAL_RENDER_PTR = 0x0044EA00
RENDER_STATE = DATA + 0x18000
RENDER_CB = 0x00410000

WORK_PTR = DATA + 0x0000
UI_STATE_PTR = DATA + 0xA000
DEMON_ENTRY_BASE = DATA + 0xB000
FUSION_INFO_BASE = DATA + 0xC000
LAYOUT_NODE_BASE = DATA + 0xD000
STR_RACE = DATA + 0xE000
STR_NAME = DATA + 0xE100

CALLEE_SENTINELS = {
    "r4": 0x11111111,
    "r5": 0x22222222,
    "r6": 0x33333333,
    "r7": 0x44444444,
    "r8": 0x55555555,
    "r9": 0x66666666,
    "r10": 0x77777777,
    "r11": 0x88888888,
}
VFP_SENTINELS = {
    "d8": 0x3FF0000000000001,
    "d9": 0x4000000000000002,
    "d10": 0x4008000000000003,
    "d11": 0x4010000000000004,
    "d12": 0x4014000000000005,
    "d13": 0x4018000000000006,
    "d14": 0x401C000000000007,
    "d15": 0x4020000000000008,
}

CALLEE_ADDRS = {
    0x00262A44: "func_00262a44",
    0x002A0FAC: "camp_func_002a0fac",
    0x002B9364: "camp_func_002b9364",
    0x0029FA74: "camp_func_0029fa74",
    0x0029BA58: "camp_func_0029ba58",
    0x0029ED08: "camp_func_0029ed08",
    0x002B0824: "camp_func_002b0824",
    0x0029E080: "camp_func_0029e080",
    0x002BD020: "script_vm_func_002bd020",
    0x002BD258: "camp_func_002bd258",
    0x0029D8FC: "ui_func_0029d8fc",
    0x0029F260: "camp_func_0029f260",
    0x0029F248: "camp_func_0029f248",
    0x0029D8E4: "camp_func_0029d8e4",
    0x0029EBDC: "camp_func_0029ebdc",
    0x0028D260: "camp_func_0028d260",
    0x0029EBA8: "engine_func_0029eba8",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002BF460: "ui_func_002bf460",
    0x002BF558: "func_002bf558",
    0x002BE7FC: "ui_func_002be7fc",
    0x002BE77C: "ui_func_002be77c",
    0x002B7118: "engine_func_002b7118",
    0x002BE16C: "engine_func_002be16c",
    0x002BF710: "ui_func_002bf710",
    0x0029A418: "func_0029a418",
    0x002B6A98: "ui_func_002b6a98",
    0x00258308: "camp_func_00258308",
    0x0028F2EC: "camp_func_0028f2ec",
    0x002BE4DC: "func_002be4dc",
    0x002BEF14: "script_vm_func_002bef14",
    0x002BEF70: "shop_func_002bef70",
    0x002BEF7C: "ui_func_002bef7c",
    0x002C5FA4: "battle_func_002c5fa4",
    0x00290C38: "camp_func_00290c38",
    RENDER_CB: "render_cb",
}


def extract_rodata_and_apply_relocs(obj_path: Path, symbol: str, target_addr: int, rodata_addr: int):
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize = struct.unpack_from("<H", data, 46)[0]
    e_shnum = struct.unpack_from("<H", data, 48)[0]
    e_shstrndx = struct.unpack_from("<H", data, 50)[0]
    sections = [struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    rodata_chunks = []
    rodata_map: dict[str, int] = {}
    cursor = 0
    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rodata"):
            align = max(1, s[8])
            pad = (-cursor) & (align - 1)
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[name] = cursor
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    rodata = b"".join(rodata_chunks)

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, relocs = symbols[symbol]
    mutable = bytearray(code_bytes)

    default_rodata_off = next(iter(rodata_map.values()), 0)
    for rel in relocs:
        name = rel.symbol_name
        if not name or name == ".rodata" or name.startswith(".rodata."):
            sym_val = rodata_addr + rodata_map.get(name, default_rodata_off)
        else:
            raise ValueError(f"unresolved non-rodata relocation: {rel}")
        if rel.relocation_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
            orig = struct.unpack_from("<I", mutable, rel.offset)[0]
            struct.pack_into("<I", mutable, rel.offset, (sym_val + orig) & 0xFFFFFFFF)
        else:
            raise ValueError(f"unsupported relocation type {rel.relocation_type}: {rel}")
    return bytes(mutable), rodata


def compile_candidate(out: Path, source: Path | None = None, name: str = "candidate"):
    source = source or (ROOT / "experiments/semantic_equivalence/h18_002d966c_candidate.cpp")
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_002d966c_candidate", INJECT, RODATA)
    return code, rodata, {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
        "rodata_size": len(rodata),
    }


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("shift_jis", errors="replace")


def execute_case(image: bytes, code: bytes | None, rodata: bytes, case: dict) -> dict:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
    if hasattr(arm, "UC_ARM_REG_FPEXC"):
        uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(TEXT, image)
    uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(RODATA, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if rodata:
        uc.mem_write(RODATA, rodata)
    uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if code is not None:
        uc.mem_write(INJECT, code)
    uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

    # Global render state pointer and callbacks
    uc.mem_write(GLOBAL_RENDER_PTR, struct.pack("<I", RENDER_STATE))
    for off in (0x12AC, 0x130C):
        uc.mem_write(RENDER_STATE + off + 0x18, struct.pack("<B", case.get("render_dirty", 1)))
        uc.mem_write(RENDER_STATE + off + 0x1C, struct.pack("<I", RENDER_CB))

    # Work struct
    uc.mem_write(WORK_PTR, struct.pack("<I", 0xCAFE0001))
    uc.mem_write(WORK_PTR + 0x44, struct.pack("<f", 0.625))
    uc.mem_write(WORK_PTR + 0x472, struct.pack("<hhh", 10, 20, 30))
    uc.mem_write(WORK_PTR + 0x438, struct.pack("<4h", 1, 3, 6, 0))
    uc.mem_write(WORK_PTR + 0x9338, struct.pack("<H", len(case["fusion_map"])))
    for i, k in enumerate(case["fusion_map"]):
        uc.mem_write(WORK_PTR + 0x933C + i * 2, struct.pack("<H", k))
        uc.mem_write(FUSION_INFO_BASE + k * 0x20 + 0x1A, struct.pack("<H", case["fusion_map"][k]))

    for idx, demon_id in enumerate(case["ids"]):
        uc.mem_write(WORK_PTR + 0x6278 + idx * 2, struct.pack("<H", demon_id))
        lv = case["demon_levels"].get(demon_id, 10)
        uc.mem_write(DEMON_ENTRY_BASE + demon_id * 0x10, struct.pack("<HBB", demon_id, 0, lv))

    # UI state
    uc.mem_write(UI_STATE_PTR + 0x1C + 0x18, struct.pack("<B", case["header_vis"]))
    uc.mem_write(STR_RACE, b"Beast\x00")
    uc.mem_write(STR_NAME, b"Pixie\x00")

    # Pre-populate layout nodes
    for nid in range(0x200):
        node_addr = LAYOUT_NODE_BASE + nid * 0x10
        bounds_addr = LAYOUT_NODE_BASE + 0x4000 + nid * 4
        uc.mem_write(node_addr + 8, struct.pack("<hhI", (nid % 17) - 4, (nid % 11) - 2, bounds_addr))
        uc.mem_write(bounds_addr, struct.pack("<hh", 120, 24))

    for reg_name, val in CALLEE_SENTINELS.items():
        uc.reg_write(getattr(arm, f"UC_ARM_REG_{reg_name.upper()}"), val)
    for reg_name, val in VFP_SENTINELS.items():
        uc.reg_write(getattr(arm, f"UC_ARM_REG_{reg_name.upper()}"), val)

    uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(arm.UC_ARM_REG_R0, case["x"] & 0xFFFFFFFF)
    uc.reg_write(arm.UC_ARM_REG_R1, case["y"] & 0xFFFFFFFF)
    uc.reg_write(arm.UC_ARM_REG_R2, case["list_mode"] & 0xFFFFFFFF)
    uc.reg_write(arm.UC_ARM_REG_R3, case["hide_selected"] & 0xFFFFFFFF)
    uc.reg_write(arm.UC_ARM_REG_SP, SP)
    uc.reg_write(arm.UC_ARM_REG_LR, RETURN)

    log: list[tuple] = []
    fault: dict | None = None
    stop_seen = False

    def ret_to_lr(u: unicorn.Uc):
        lr = u.reg_read(arm.UC_ARM_REG_LR)
        cpsr = u.reg_read(arm.UC_ARM_REG_CPSR)
        u.reg_write(arm.UC_ARM_REG_CPSR, (cpsr & ~0x20) | (0x20 if (lr & 1) else 0))
        u.reg_write(arm.UC_ARM_REG_PC, lr & ~1)

    def sp_args(u: unicorn.Uc, count: int) -> tuple[int, ...]:
        cur_sp = u.reg_read(arm.UC_ARM_REG_SP)
        return struct.unpack_from(f"<{count}I", bytes(u.mem_read(cur_sp, count * 4)))

    def on_code(u: unicorn.Uc, address: int, size: int, _):
        nonlocal stop_seen
        if address == RETURN:
            stop_seen = True
            u.emu_stop()
            return
        name = CALLEE_ADDRS.get(address)
        if name is None:
            return
        r0 = u.reg_read(arm.UC_ARM_REG_R0)
        r1 = u.reg_read(arm.UC_ARM_REG_R1)
        r2 = u.reg_read(arm.UC_ARM_REG_R2)
        r3 = u.reg_read(arm.UC_ARM_REG_R3)

        if name == "func_00262a44":
            log.append((name,))
            u.reg_write(arm.UC_ARM_REG_R0, 0 if case["null_work"] else WORK_PTR)
        elif name == "camp_func_002a0fac":
            log.append((name,))
            u.reg_write(arm.UC_ARM_REG_R0, UI_STATE_PTR)
        elif name == "camp_func_002b9364":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, DEMON_ENTRY_BASE + (r0 & 0xFFFF) * 0x10)
        elif name == "camp_func_0029fa74":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, FUSION_INFO_BASE + (r0 & 0xFFFF) * 0x20)
        elif name == "camp_func_0029ba58":
            log.append((name, r0, r1))
            u.reg_write(arm.UC_ARM_REG_R0, case["compendium_known"])
        elif name == "camp_func_0029ed08":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, 0 if (r0 in case["unregistered_ids"]) else 1)
        elif name == "camp_func_002b0824":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, 1 if (r0 in case["restricted_ids"]) else 0)
        elif name == "camp_func_0029e080":
            log.append((name,))
            u.reg_write(arm.UC_ARM_REG_R0, case["player_lv"])
        elif name == "script_vm_func_002bd020":
            log.append((name, r0, r1))
            u.reg_write(arm.UC_ARM_REG_R0, STR_RACE)
        elif name == "camp_func_002bd258":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, STR_NAME)
        elif name == "ui_func_0029d8fc":
            log.append((name, s32(r0)))
            u.reg_write(arm.UC_ARM_REG_R0, r0)
        elif name == "camp_func_0029f260":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, case["base_a"])
        elif name == "camp_func_0029f248":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, case["cursor_a"])
        elif name == "camp_func_0029d8e4":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, case["count_a"])
        elif name == "camp_func_0029ebdc":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, case["base_b"])
        elif name == "camp_func_0028d260":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, case["count_b"])
        elif name == "engine_func_0029eba8":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, case["sel_off_b"])
        elif name == "camp_func_002bf6d0":
            log.append((name, r0, r1))
            u.reg_write(arm.UC_ARM_REG_R0, LAYOUT_NODE_BASE + (r1 & 0x1FF) * 0x10)
        elif name in ("ui_func_002bf460", "func_002bf558"):
            s0, s1 = sp_args(u, 2)
            log.append((name, r0, r1, r2, s32(r3), s32(s0), s1))
        elif name == "ui_func_002be7fc":
            fmt = bytes(u.mem_read(r1, 64)).split(b"\x00", 1)[0]
            if fmt == b"%s":
                arg = bytes(u.mem_read(r2, 64)).split(b"\x00", 1)[0]
                out_b = arg
            else:
                out_b = fmt
            u.mem_write(r0, out_b + b"\x00")
            log.append((name, out_b.decode("shift_jis", errors="replace")))
        elif name == "ui_func_002be77c":
            fs = tuple(u.reg_read(getattr(arm, f"UC_ARM_REG_S{i}")) for i in range(5))
            log.append((name, r0, r1, read_cstr(u, r2), fs))
        elif name == "engine_func_002b7118":
            text = read_cstr(u, r0)
            log.append((name, text, r1))
            u.reg_write(arm.UC_ARM_REG_R0, len(text) * 8)
        elif name == "engine_func_002be16c":
            a0, a1, a2, a3 = sp_args(u, 4)
            log.append((name, r0, s32(r1), s32(r2), r3, a0, a1, read_cstr(u, a2), a3))
        elif name == "ui_func_002bf710":
            log.append((name, u.reg_read(arm.UC_ARM_REG_S0)))
        elif name == "func_0029a418":
            (a0,) = sp_args(u, 1)
            log.append((name, s32(r0), s32(r1), s32(r2), s32(r3), a0))
        elif name in ("ui_func_002b6a98", "camp_func_0028f2ec"):
            (a0,) = sp_args(u, 1)
            log.append((name, s32(r0), s32(r1), s32(r2), r3, a0))
        elif name == "camp_func_00258308":
            log.append((name, r0, s32(r1), s32(r2), r3))
        elif name == "func_002be4dc":
            log.append((name, r0))
        elif name == "script_vm_func_002bef14":
            log.append((name,))
        elif name == "shop_func_002bef70":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, 12)
        elif name == "ui_func_002bef7c":
            log.append((name, r0))
            u.reg_write(arm.UC_ARM_REG_R0, 8)
        elif name == "battle_func_002c5fa4":
            log.append((name, r0, r1, r2))
            u.reg_write(arm.UC_ARM_REG_R0, (r1 << 4) | r0)
        elif name == "camp_func_00290c38":
            tail = sp_args(u, 12)
            log.append((name, r0, s32(r1), s32(r2), r3, tail))
        elif name == "render_cb":
            log.append((name, r0))
        ret_to_lr(u)

    def on_invalid(u: unicorn.Uc, access: int, address: int, size: int, value: int, _):
        nonlocal fault
        fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, on_invalid)

    start_pc = FUNC if code is None else INJECT
    try:
        uc.emu_start(start_pc, RETURN + 4, timeout=5_000_000, count=300_000)
    except unicorn.UcError as exc:
        if not stop_seen:
            fault = fault or {"error": str(exc), "pc": hex(uc.reg_read(arm.UC_ARM_REG_PC))}

    abi_ok = (uc.reg_read(arm.UC_ARM_REG_SP) == SP)
    abi_diffs = {}
    if not abi_ok:
        abi_diffs["sp"] = (hex(SP), hex(uc.reg_read(arm.UC_ARM_REG_SP)))
    for reg_name, expected in CALLEE_SENTINELS.items():
        actual = uc.reg_read(getattr(arm, f"UC_ARM_REG_{reg_name.upper()}"))
        if actual != expected:
            abi_ok = False
            abi_diffs[reg_name] = (hex(expected), hex(actual))
    for reg_name, expected in VFP_SENTINELS.items():
        actual = uc.reg_read(getattr(arm, f"UC_ARM_REG_{reg_name.upper()}"))
        if actual != expected:
            abi_ok = False
            abi_diffs[reg_name] = (hex(expected), hex(actual))

    render_mem = (
        bytes(uc.mem_read(RENDER_STATE + 0x12AC, 0x20)),
        bytes(uc.mem_read(RENDER_STATE + 0x130C, 0x20)),
    )
    return {
        "stop_seen": stop_seen,
        "fault": fault,
        "abi_ok": abi_ok,
        "abi_diffs": abi_diffs,
        "log": log,
        "render_mem": render_mem,
    }


def build_cases() -> list[dict]:
    base_levels = {1: 5, 2: 20, 3: 10, 4: 15}
    base_fusion = {0: 1, 1: 2, 2: 3}
    return [
        {
            "name": "null_work_early_return",
            "null_work": True, "header_vis": 1, "x": 10, "y": 20,
            "list_mode": 0, "hide_selected": 0,
            "base_a": 0, "cursor_a": 0, "count_a": 0,
            "base_b": 0, "count_b": 0, "sel_off_b": 0,
            "ids": [1], "demon_levels": base_levels, "fusion_map": base_fusion,
            "compendium_known": 1, "unregistered_ids": set(), "restricted_ids": set(), "player_lv": 12,
        },
        {
            "name": "branch_a_empty_list0_hide0",
            "null_work": False, "header_vis": 1, "x": -12, "y": 34,
            "list_mode": 0, "hide_selected": 0,
            "base_a": 0, "cursor_a": 0, "count_a": 0,
            "base_b": 0, "count_b": 0, "sel_off_b": 0,
            "ids": [1, 2], "demon_levels": base_levels, "fusion_map": base_fusion,
            "compendium_known": 1, "unregistered_ids": set(), "restricted_ids": set(), "player_lv": 12,
        },
        {
            "name": "branch_a_populated_list0_hide1_known",
            "null_work": False, "header_vis": 1, "x": 16, "y": 24,
            "list_mode": 0, "hide_selected": 1,
            "base_a": 0, "cursor_a": 1, "count_a": 3,
            "base_b": 0, "count_b": 0, "sel_off_b": 0,
            "ids": [1, 2, 3], "demon_levels": base_levels, "fusion_map": base_fusion,
            "compendium_known": 1, "unregistered_ids": {1, 3}, "restricted_ids": {3}, "player_lv": 12,
        },
        {
            "name": "branch_a_populated_list1_hide1_unknown",
            "null_work": False, "header_vis": 1, "x": 0, "y": 0,
            "list_mode": 1, "hide_selected": 1,
            "base_a": 1, "cursor_a": 2, "count_a": 3,
            "base_b": 0, "count_b": 0, "sel_off_b": 0,
            "ids": [1, 2, 3, 4], "demon_levels": base_levels, "fusion_map": base_fusion,
            "compendium_known": 0, "unregistered_ids": {2}, "restricted_ids": {1}, "player_lv": 10,
        },
        {
            "name": "branch_b_empty_list0_hide0",
            "null_work": False, "header_vis": 0, "x": 8, "y": -6,
            "list_mode": 0, "hide_selected": 0,
            "base_a": 0, "cursor_a": 0, "count_a": 0,
            "base_b": 0, "count_b": 0, "sel_off_b": 0,
            "ids": [1], "demon_levels": base_levels, "fusion_map": base_fusion,
            "compendium_known": 1, "unregistered_ids": set(), "restricted_ids": set(), "player_lv": 12,
        },
        {
            "name": "branch_b_populated_list1_hide1_unknown",
            "null_work": False, "header_vis": 0, "x": 40, "y": 12,
            "list_mode": 1, "hide_selected": 1,
            "base_a": 0, "cursor_a": 0, "count_a": 0,
            "base_b": 0, "count_b": 2, "sel_off_b": 1,
            "ids": [1, 2, 3], "demon_levels": base_levels, "fusion_map": base_fusion,
            "compendium_known": 0, "unregistered_ids": {1}, "restricted_ids": {2}, "player_lv": 12,
        },
        {
            "name": "branch_b_populated_list0_hide1_known",
            "null_work": False, "header_vis": 0, "x": 5, "y": 15,
            "list_mode": 0, "hide_selected": 1,
            "base_a": 0, "cursor_a": 0, "count_a": 0,
            "base_b": 1, "count_b": 2, "sel_off_b": 0,
            "ids": [1, 2, 3], "demon_levels": base_levels, "fusion_map": base_fusion,
            "compendium_known": 1, "unregistered_ids": {2, 3}, "restricted_ids": {3}, "player_lv": 12,
        },
    ]


def compare_outcomes(orig: dict, cand: dict) -> str | None:
    if not orig["stop_seen"] or orig["fault"] is not None:
        return f"original failed: stop={orig['stop_seen']} fault={orig['fault']}"
    if not cand["stop_seen"] or cand["fault"] is not None:
        return f"candidate failed: stop={cand['stop_seen']} fault={cand['fault']}"
    if not orig["abi_ok"] or not cand["abi_ok"]:
        return f"ABI violation: orig={orig['abi_diffs']} cand={cand['abi_diffs']}"
    if orig["render_mem"] != cand["render_mem"]:
        return "render_state memory mismatch"
    if orig["log"] != cand["log"]:
        for idx, (a, b) in enumerate(zip(orig["log"], cand["log"])):
            if a != b:
                return f"call log mismatch at index {idx}: orig={a} cand={b}"
        return f"call log length mismatch: orig={len(orig['log'])} cand={len(cand['log'])}"
    return None


def run(image_path: Path, output_dir: Path, overwrite: bool = False) -> dict:
    if output_dir.exists() and not overwrite:
        raise FileExistsError(f"output directory already exists (use --overwrite): {output_dir}")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    orig_off = FUNC - TEXT
    orig_slice = image[orig_off : orig_off + ORIG_SIZE]
    if len(orig_slice) != ORIG_SIZE:
        raise ValueError(f"unexpected original slice size: {len(orig_slice)}")

    code, rodata, compile_info = compile_candidate(output_dir)
    cases = build_cases()
    results = []
    for case in cases:
        orig_res = execute_case(image, None, b"", case)
        cand_res = execute_case(image, code, rodata, case)
        reason = compare_outcomes(orig_res, cand_res)
        results.append({
            "name": case["name"],
            "passed": reason is None,
            "reason": reason,
            "calls": len(cand_res["log"]),
            "abi_ok": cand_res["abi_ok"],
        })

    source_path = ROOT / "experiments/semantic_equivalence/h18_002d966c_candidate.cpp"
    source_text = source_path.read_text(encoding="utf-8")
    mutant_specs = [
        (
            "mutant_wrong_list_mode",
            "const u8* list_a = (list_mode == 0u) ? (work + 0x61B0u) : (work + 0x9270u);",
            "const u8* list_a = (list_mode == 0u) ? (work + 0x61B0u) : (work + 0x61B0u);",
            "branch_a_populated_list1_hide1_unknown",
        ),
        (
            "mutant_skip_hide_selected",
            "        if (hide_selected != 0u) {\n            const u32 is_unknown = resolve_unknown_flag(work, list_mode, sel_id, matched_id, out_buf);",
            "        if (hide_selected == 999u) {\n            const u32 is_unknown = resolve_unknown_flag(work, list_mode, sel_id, matched_id, out_buf);",
            "branch_a_populated_list0_hide1_known",
        ),
        (
            "mutant_wrong_header_scale",
            "0.55f, 0.0f, 1.0f",
            "0.25f, 0.0f, 1.0f",
            "branch_a_empty_list0_hide0",
        ),
    ]
    case_by_name = {c["name"]: c for c in cases}
    negative_controls = []
    for m_name, old_s, new_s, target_case in mutant_specs:
        if source_text.count(old_s) != 1:
            raise ValueError(f"mutant anchor not unique: {m_name}")
        m_src = output_dir / f"{m_name}.cpp"
        m_src.write_text(source_text.replace(old_s, new_s), encoding="utf-8")
        m_code, m_rodata, _ = compile_candidate(output_dir, m_src, m_name)
        c = case_by_name[target_case]
        orig_res = execute_case(image, None, b"", c)
        bad_res = execute_case(image, m_code, m_rodata, c)
        reason = compare_outcomes(orig_res, bad_res)
        negative_controls.append({
            "name": m_name,
            "case": target_case,
            "detected": reason is not None,
            "reason": reason,
        })

    passed = all(r["passed"] for r in results) and all(n["detected"] for n in negative_controls)
    report = {
        "schema": 1,
        "address": hex(FUNC),
        "orig_size": ORIG_SIZE,
        "orig_sha256": hashlib.sha256(orig_slice).hexdigest(),
        "passed": passed,
        **compile_info,
        "cases": results,
        "negative_controls": negative_controls,
        "first_failure": next((r for r in results if not r["passed"]), None),
    }
    (output_dir / "report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    p.add_argument("--output-dir", "--output", dest="output_dir", type=Path, required=True)
    p.add_argument("--overwrite", action="store_true", help="Allow reusing an existing output directory")
    args = p.parse_args()
    try:
        report = run(args.image, args.output_dir, overwrite=args.overwrite)
    except FileExistsError as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 2
    print(json.dumps({"passed": report["passed"], "candidate_size": report["candidate_size"], "report": str(args.output_dir / "report.json")}))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
