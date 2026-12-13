#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00208CE8 (Map_Field3DManager)."""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import random
import struct
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00208ce8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00208ce8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x00208CE8
FUNC_END = 0x0020CE84
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 16796 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000

# Fixed data layout inside DATA_ADDR
WORK_ADDR = DATA_ADDR + 0x00000
WORK_SIZE = 0x030F4
VIEW_PLAYER_ADDR = DATA_ADDR + 0x04000
UI_CTX_ADDR = DATA_ADDR + 0x05000
UI_CTX_SIZE = 0x01200
MODEL_BASE_ADDR = DATA_ADDR + 0x07000
MODEL_INNER_ADDR = DATA_ADDR + 0x08000
MODEL_CLONE_ADDR = DATA_ADDR + 0x09000
BTL_ROW_ADDR = DATA_ADDR + 0x0A000

# Pinned globals in code.bin BSS/data
G_MAP_ENEMY_WORK_PTR = 0x00447600
G_VIEW_PLAYER_PTR = 0x00447E88
G_FIELD_STATE_91C = 0x0049F91C
G_FIELD_STATE_B1C = 0x0049FB1C
G_SPAWN_PARAM_TABLE = 0x00448CA8
G_ENEMY_SPAWN_MAP = 0x00447620

CALLEE_REGS = [
    A.UC_ARM_REG_R4,
    A.UC_ARM_REG_R5,
    A.UC_ARM_REG_R6,
    A.UC_ARM_REG_R7,
    A.UC_ARM_REG_R8,
    A.UC_ARM_REG_R9,
    A.UC_ARM_REG_R10,
    A.UC_ARM_REG_R11,
]
CALLEE_SENTINELS = [0x44440004 + i * 0x01010101 for i in range(8)]
VFP_CALLEE_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
    A.UC_ARM_REG_D12,
]
VFP_CALLEE_SENTINELS = [0x1122334455667788 + i * 0x0101010101010101 for i in range(5)]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

ARM_CALLEE_NAMES = {
    0x00152AF8: "script_vm_func_00152af8",
    0x00253634: "camp_func_00253634",
    0x00253814: "engine_func_00253814",
    0x0025382C: "engine_func_0025382c",
    0x0025387C: "engine_func_0025387c",
    0x00253AA0: "engine_func_00253aa0",
    0x00253BA8: "engine_func_00253ba8",
    0x00253DE0: "engine_func_00253de0",
    0x00253EB0: "engine_func_00253eb0",
    0x00256790: "engine_func_00256790",
    0x0025B6E8: "engine_func_0025b6e8",
    0x0025C064: "engine_func_0025c064",
    0x0025C294: "camp_func_0025c294",
    0x0027F150: "script_vm_func_0027f150",
    0x002820A4: "ui_func_002820a4",
    0x00282600: "script_vm_func_00282600",
    0x0028277C: "script_vm_func_0028277c",
    0x0028549C: "engine_func_0028549c",
    0x00287C44: "script_vm_func_00287c44",
    0x00287CE0: "script_vm_func_00287ce0",
    0x00287D54: "engine_func_00287d54",
    0x00287D74: "script_vm_func_00287d74",
    0x00287E4C: "script_vm_func_00287e4c",
    0x002A06C8: "engine_func_002a06c8",
    0x002A7AA0: "script_vm_func_002a7aa0",
    0x002B087C: "battle_func_002b087c",
    0x002C0BA8: "script_vm_func_002c0ba8",
    0x002C0BCC: "engine_func_002c0bcc",
    0x002C2B1C: "UiEngine_GetContext",
    0x002DF8D4: "engine_func_002df8d4",
    0x002DFAD4: "engine_func_002dfad4",
}


@dataclass(frozen=True)
class EntrySpec:
    slot_idx: int
    state: int
    pos: tuple[float, float, float]
    home: tuple[float, float, float]
    spawn_pos: tuple[float, float, float]
    flag_7c: int = 0
    flag_7d: int = 0
    flag_7e: int = 1
    flag_50: int = 0
    timer_88: int = 0
    timer_8c: int = 100
    timer_90: int = 0
    timer_a0: int = 0
    timer_a4: int = 1
    timer_bc: int = 0
    timer_cc: int = 10
    timer_fc: int = 0
    timer_100: int = 10
    timer_16c: int = 0
    spd_b4: float = 10.0
    spd_b8: float = 15.0
    spd_d4: float = 10.0
    spd_d8: float = 15.0
    flag_13c: int = 0
    flag_13d: int = 0
    flag_17d: int = 0
    eff_13a: int = 1
    has_model: bool = True
    spawn_idx: int = 0


@dataclass(frozen=True)
class Scenario:
    label: str
    entries: tuple[EntrySpec, ...]
    work_3038: int = 1
    work_303c: int = 0
    work_3040: int = 2
    work_3049: int = 0
    player_pos: tuple[float, float, float] = (100.0, 0.0, 100.0)
    work_14: tuple[float, float, float] = (100.0, 0.0, 100.0)
    state_91c_0: int = 0
    state_91c_26: int = 0
    state_91c_1c0: int = 0
    state_91c_1c4: int = 10
    los_ret: int = -1
    snap_ret: int = 0
    ba8_ret: int = 0
    de0_ret: int = 1
    fad4_ret: int = 1
    flag_ret: int = 1
    ui_flag_20_mask: int = 0
    ui_match_work_coords: bool = True
    rng_seed: int = 12345


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize = struct.unpack_from("<H", data, 46)[0]
    e_shnum = struct.unpack_from("<H", data, 48)[0]
    e_shstrndx = struct.unpack_from("<H", data, 50)[0]
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    rodata_chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for sec_idx, s in enumerate(sections):
        name = sh_name(s[0])
        if name.startswith(".rodata"):
            align = max(1, s[8])
            pad = (-cursor) & (align - 1)
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[sec_idx] = cursor
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    rodata = bytearray(b"".join(rodata_chunks))

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, _st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        return str_data[st_name:end].decode("ascii", errors="replace"), st_value, st_shndx

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
            if sec_name == ".text" or s_name == ".text":
                sym_base = target_addr + s_val
            elif s_shndx in rodata_map:
                sym_base = rodata_addr + rodata_map[s_shndx] + s_val
            else:
                raise ValueError(
                    f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec])

    return bytes(mutable), bytes(rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_00208ce8_candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(obj, symbol, INJECT_ADDR, RODATA_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def _f32_from_u32(val: int) -> float:
    return struct.unpack("<f", struct.pack("<I", val & 0xFFFFFFFF))[0]


def _u32_from_f32(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def _sreg_read_f32(uc: unicorn.Uc, reg: int) -> float:
    return _f32_from_u32(uc.reg_read(reg) & 0xFFFFFFFF)


def _sreg_write_f32(uc: unicorn.Uc, reg: int, val: float) -> None:
    uc.reg_write(reg, _u32_from_f32(val))


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)

    code_map_size = max(MIN_CODE_MAP_END - CODE_BASE, (len(image) + 0xFFF) & ~0xFFF)
    uc.mem_map(CODE_BASE, code_map_size)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_write(INJECT_ADDR, BX_LR_ARM * (INJECT_SIZE // 4))
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    # Global pointers
    uc.mem_write(G_MAP_ENEMY_WORK_PTR, struct.pack("<I", WORK_ADDR))
    uc.mem_write(G_VIEW_PLAYER_PTR, struct.pack("<I", VIEW_PLAYER_ADDR))

    # Field state globals
    uc.mem_write(G_FIELD_STATE_91C + 0x00, struct.pack("<i", scenario.state_91c_0))
    uc.mem_write(G_FIELD_STATE_91C + 0x26, struct.pack("<B", scenario.state_91c_26))
    uc.mem_write(G_FIELD_STATE_91C + 0x38, struct.pack("<I", 1))
    uc.mem_write(G_FIELD_STATE_91C + 0x1C0, struct.pack("<i", scenario.state_91c_1c0))
    uc.mem_write(G_FIELD_STATE_91C + 0x1C4, struct.pack("<i", scenario.state_91c_1c4))
    uc.mem_write(G_FIELD_STATE_91C + 0x268, struct.pack("<f", 400.0))
    uc.mem_write(G_FIELD_STATE_91C + 0x26C, struct.pack("<f", 150.0))
    uc.mem_write(G_FIELD_STATE_91C + 0x270, struct.pack("<f", 50.0))
    uc.mem_write(G_FIELD_STATE_91C + 0x274, struct.pack("<f", 800.0))

    uc.mem_write(G_FIELD_STATE_B1C + 0x78, struct.pack("<h", 50))

    for idx in range(8):
        off = idx * 16
        uc.mem_write(
            G_SPAWN_PARAM_TABLE + off,
            struct.pack("<hhhhhhhh", 10, 600, 10, 12, 10, 14, 10, 16),
        )
    for idx in range(64):
        uc.mem_write(G_ENEMY_SPAWN_MAP + idx, struct.pack("<B", idx % 4))

    # View/player object
    uc.mem_write(VIEW_PLAYER_ADDR + 0x1C, struct.pack("<fff", *scenario.player_pos))
    uc.mem_write(VIEW_PLAYER_ADDR + 0x180, struct.pack("<B", 1))

    # UI context
    for idx in range(16):
        rec_addr = UI_CTX_ADDR + 0xF00 + idx * 0x14
        flag_val = 0x10 | (scenario.ui_flag_20_mask if (idx % 2 == 0) else 0)
        uc.mem_write(rec_addr + 0x20, struct.pack("<B", flag_val))
        c21 = 7 if scenario.ui_match_work_coords else 99
        c22 = 11 if scenario.ui_match_work_coords else 88
        uc.mem_write(rec_addr + 0x21, struct.pack("<bb", c21, c22))
        uc.mem_write(rec_addr + 0x2C, struct.pack("<hhhh", 50 + idx, 0, 60 + idx, 90))
    uc.mem_write(UI_CTX_ADDR + 0x3A, struct.pack("<bb", 3, 4))

    # Model objects
    uc.mem_write(MODEL_BASE_ADDR + 0x08, struct.pack("<I", MODEL_INNER_ADDR))
    uc.mem_write(MODEL_CLONE_ADDR + 0x08, struct.pack("<I", MODEL_INNER_ADDR))
    uc.mem_write(MODEL_INNER_ADDR + 0x2C, struct.pack("<I", MODEL_INNER_ADDR + 0x100))
    uc.mem_write(BTL_ROW_ADDR + 0x02, struct.pack("<B", 2))

    # MapEnemyWork header
    uc.mem_write(WORK_ADDR + 0x0C, struct.pack("<ii", 7, 11))
    uc.mem_write(WORK_ADDR + 0x14, struct.pack("<fff", *scenario.work_14))
    uc.mem_write(WORK_ADDR + 0x20, struct.pack("<ff", 100.0, 45.0))
    uc.mem_write(WORK_ADDR + 0x28, struct.pack("<fff", 1.0, 0.0, 1.0))
    uc.mem_write(WORK_ADDR + 0x3038, struct.pack("<i", scenario.work_3038))
    uc.mem_write(WORK_ADDR + 0x303C, struct.pack("<i", scenario.work_303c))
    uc.mem_write(WORK_ADDR + 0x3040, struct.pack("<i", scenario.work_3040))
    uc.mem_write(WORK_ADDR + 0x3049, struct.pack("<B", scenario.work_3049))

    for idx in range(8):
        sp_addr = WORK_ADDR + 0x304C + idx * 8
        uc.mem_write(sp_addr + 0x00, struct.pack("<I", MODEL_BASE_ADDR))
        uc.mem_write(sp_addr + 0x05, struct.pack("<B", 1 if (idx % 2 == 1) else 0))

    for spec in scenario.entries:
        e_addr = WORK_ADDR + 0x34 + spec.slot_idx * 0x180
        uc.mem_write(e_addr + 0x00, struct.pack("<B", 1))
        uc.mem_write(e_addr + 0x04, struct.pack("<i", spec.slot_idx))
        uc.mem_write(e_addr + 0x08, struct.pack("<fff", *spec.home))
        uc.mem_write(e_addr + 0x14, struct.pack("<fff", *spec.spawn_pos))
        uc.mem_write(e_addr + 0x20, struct.pack("<fff", *spec.pos))
        uc.mem_write(e_addr + 0x2C, struct.pack("<f", 30.0))
        uc.mem_write(e_addr + 0x50, struct.pack("<B", spec.flag_50))
        uc.mem_write(e_addr + 0x54, struct.pack("<I", spec.slot_idx % 16))
        uc.mem_write(e_addr + 0x74, struct.pack("<I", 5))
        uc.mem_write(e_addr + 0x78, struct.pack("<I", 1))
        uc.mem_write(e_addr + 0x7C, struct.pack("<BBB", spec.flag_7c, spec.flag_7d, spec.flag_7e))
        uc.mem_write(e_addr + 0x84, struct.pack("<I", spec.state))
        uc.mem_write(e_addr + 0x88, struct.pack("<iiii", spec.timer_88, spec.timer_8c, spec.timer_90, 0))
        uc.mem_write(e_addr + 0xA0, struct.pack("<ii", spec.timer_a0, spec.timer_a4))
        uc.mem_write(e_addr + 0xA8, struct.pack("<fff", 50.0, 0.0, 50.0))
        uc.mem_write(e_addr + 0xB4, struct.pack("<ff", spec.spd_b4, spec.spd_b8))
        uc.mem_write(e_addr + 0xBC, struct.pack("<i", spec.timer_bc))
        uc.mem_write(e_addr + 0xC0, struct.pack("<fff", 90.0, 0.0, 90.0))
        uc.mem_write(e_addr + 0xCC, struct.pack("<i", spec.timer_cc))
        uc.mem_write(e_addr + 0xD0, struct.pack("<ff", 45.0, spec.spd_d4))
        uc.mem_write(e_addr + 0xD8, struct.pack("<f", spec.spd_d8))
        uc.mem_write(e_addr + 0xE8, struct.pack("<fff", 95.0, 0.0, 95.0))
        uc.mem_write(e_addr + 0xF4, struct.pack("<ff", 20.0, 10.0))
        uc.mem_write(e_addr + 0xFC, struct.pack("<ii", spec.timer_fc, spec.timer_100))
        uc.mem_write(e_addr + 0x104, struct.pack("<fff", 10.0, 0.0, 10.0))
        uc.mem_write(e_addr + 0x114, struct.pack("<ffff", 60.0, 0.0, 60.0, 45.0))
        uc.mem_write(e_addr + 0x124, struct.pack("<ffff", 10.0, 5.0, 0.0, 5.0))
        uc.mem_write(e_addr + 0x134, struct.pack("<f", 20.0))
        uc.mem_write(e_addr + 0x138, struct.pack("<h", 2))
        uc.mem_write(e_addr + 0x13A, struct.pack("<h", spec.eff_13a))
        uc.mem_write(e_addr + 0x13C, struct.pack("<BB", spec.flag_13c, spec.flag_13d))
        uc.mem_write(e_addr + 0x168, struct.pack("<I", DATA_ADDR + 0x0B000))
        uc.mem_write(e_addr + 0x16C, struct.pack("<i", spec.timer_16c))
        uc.mem_write(e_addr + 0x174, struct.pack("<I", spec.spawn_idx))
        uc.mem_write(e_addr + 0x178, struct.pack("<I", MODEL_BASE_ADDR if spec.has_model else 0))
        uc.mem_write(e_addr + 0x17D, struct.pack("<B", spec.flag_17d))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []
    rng_state = scenario.rng_seed & 0xFFFFFFFF

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal rng_state
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF

        entry: dict[str, Any] = {"name": name}
        if name == "UiEngine_GetContext":
            uc_inst.reg_write(A.UC_ARM_REG_R0, UI_CTX_ADDR)
        elif name == "engine_func_00287d54":
            ax = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S0)
            ay = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S1)
            az = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S2)
            bx = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S3)
            by = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S4)
            bz = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S5)
            d = math.sqrt((ax - bx) ** 2 + (ay - by) ** 2 + (az - bz) ** 2)
            entry["vfp"] = [_u32_from_f32(v) for v in (ax, ay, az, bx, by, bz)]
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, d)
        elif name == "ui_func_002820a4":
            y = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S0)
            x = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S1)
            entry["vfp"] = [_u32_from_f32(y), _u32_from_f32(x)]
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, math.atan2(y, x))
        elif name == "script_vm_func_0028277c":
            a = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S0)
            entry["vfp"] = [_u32_from_f32(a)]
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, math.sin(a))
        elif name == "script_vm_func_00282600":
            a = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S0)
            entry["vfp"] = [_u32_from_f32(a)]
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, math.cos(a))
        elif name == "engine_func_0025382c":
            cur = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S0)
            tgt = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S1)
            step = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S2)
            entry["vfp"] = [_u32_from_f32(cur), _u32_from_f32(tgt), _u32_from_f32(step)]
            diff = tgt - cur
            if abs(diff) <= step:
                res = tgt
            elif diff > 0:
                res = cur + step
            else:
                res = cur - step
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, res)
        elif name in ("script_vm_func_00287d74", "script_vm_func_0027f150"):
            a = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S0)
            b = _sreg_read_f32(uc_inst, A.UC_ARM_REG_S1)
            entry["vfp"] = [_u32_from_f32(a), _u32_from_f32(b)]
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, b - a)
        elif name == "script_vm_func_00287e4c":
            vals = [_sreg_read_f32(uc_inst, A.UC_ARM_REG_S0 + k) for k in range(6)]
            entry["vfp"] = [_u32_from_f32(v) for v in vals]
            ang = math.degrees(math.atan2(vals[3] - vals[0], vals[5] - vals[2]))
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, ang)
        elif name == "script_vm_func_00287ce0":
            vals = [_sreg_read_f32(uc_inst, A.UC_ARM_REG_S0 + k) for k in range(7)]
            entry["vfp"] = [_u32_from_f32(v) for v in vals]
            _sreg_write_f32(uc_inst, A.UC_ARM_REG_S0, 45.0)
        elif name == "engine_func_0025387c":
            entry["args"] = [r2]
            in_vec = bytes(uc_inst.mem_read(r0, 12))
            uc_inst.mem_write(r1, in_vec)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.snap_ret & 0xFFFFFFFF)
        elif name == "engine_func_0025b6e8":
            p0 = struct.unpack("<fff", bytes(uc_inst.mem_read(r0, 12)))
            p1 = struct.unpack("<fff", bytes(uc_inst.mem_read(r1, 12)))
            entry["p0"] = [_u32_from_f32(v) for v in p0]
            entry["p1"] = [_u32_from_f32(v) for v in p1]
            entry["has_out"] = r2 != 0
            if r2 != 0 and scenario.los_ret != -1:
                uc_inst.mem_write(r2, struct.pack("<fff", *p1))
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.los_ret & 0xFFFFFFFF)
        elif name == "engine_func_002c0bcc":
            entry["args"] = [r0]
            rng_state = (rng_state * 1664525 + 1013904223) & 0xFFFFFFFF
            val = (rng_state % r0) if r0 > 0 else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, val)
        elif name == "engine_func_00253ba8":
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ba8_ret & 0xFFFFFFFF)
        elif name == "engine_func_00253de0":
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.de0_ret & 0xFFFFFFFF)
        elif name == "engine_func_002dfad4":
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.fad4_ret & 0xFFFFFFFF)
        elif name == "script_vm_func_002c0ba8":
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.flag_ret & 0xFFFFFFFF)
        elif name == "engine_func_00256790":
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1)
        elif name == "camp_func_00253634":
            entry["args"] = [r0, r1, r2]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x1234)
        elif name == "camp_func_0025c294":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 3)
        elif name == "battle_func_002b087c":
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, BTL_ROW_ADDR)
        elif name == "engine_func_0028549c":
            entry["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, MODEL_CLONE_ADDR)
        elif name in ("engine_func_00253eb0", "script_vm_func_00152af8", "script_vm_func_002a7aa0"):
            entry["args"] = [r0]
        elif name in ("engine_func_00253aa0", "engine_func_002a06c8"):
            entry["args"] = [r0, r1]
        elif name == "script_vm_func_00287c44":
            entry["args"] = [r0, r1, r2]
        elif name in ("engine_func_00253814", "engine_func_002df8d4"):
            vals = [_sreg_read_f32(uc_inst, A.UC_ARM_REG_S0 + k) for k in range(3)]
            entry["vfp"] = [_u32_from_f32(v) for v in vals]
        elif name == "engine_func_0025c064":
            vals = [_sreg_read_f32(uc_inst, A.UC_ARM_REG_S0 + k) for k in range(3)]
            entry["args"] = [r0]
            entry["vfp"] = [_u32_from_f32(v) for v in vals]

        trace.append(entry)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=200000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d12 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    return {
        "r4_r11": r4_r11,
        "d8_d12": d8_d12,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "work": bytes(uc.mem_read(WORK_ADDR, WORK_SIZE)),
        "ui_ctx": bytes(uc.mem_read(UI_CTX_ADDR, UI_CTX_SIZE)),
        "model_base": bytes(uc.mem_read(MODEL_BASE_ADDR, 0x20)),
        "model_inner": bytes(uc.mem_read(MODEL_INNER_ADDR, 0x200)),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d12"] == b["d8_d12"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["work"] == b["work"]
        and a["ui_ctx"] == b["ui_ctx"]
        and a["model_base"] == b["model_base"]
        and a["model_inner"] == b["model_inner"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="cases_0_to_5_and_repulsion",
            entries=(
                EntrySpec(0, 0, (120.0, 0.0, 120.0), (120.0, 0.0, 120.0), (120.0, 0.0, 120.0), timer_88=14, timer_16c=29),
                EntrySpec(1, 1, (150.0, 0.0, 150.0), (150.0, 0.0, 150.0), (150.0, 0.0, 150.0)),
                EntrySpec(2, 2, (400.0, 0.0, 400.0), (400.0, 0.0, 400.0), (400.0, 0.0, 400.0), timer_a4=1, spawn_idx=0),
                EntrySpec(3, 3, (200.0, 0.0, 200.0), (200.0, 0.0, 200.0), (200.0, 0.0, 200.0), timer_88=60),
                EntrySpec(4, 4, (250.0, 0.0, 250.0), (250.0, 0.0, 250.0), (250.0, 0.0, 250.0)),
                EntrySpec(5, 5, (110.0, 0.0, 110.0), (110.0, 0.0, 110.0), (110.0, 0.0, 110.0), timer_88=3, timer_16c=29),
            ),
            player_pos=(105.0, 0.0, 105.0),
            work_14=(100.0, 0.0, 100.0),
            work_3040=1,
            los_ret=-1,
        ),
        Scenario(
            label="cases_6_to_12_chase_and_respawn",
            entries=(
                EntrySpec(0, 6, (130.0, 0.0, 130.0), (130.0, 0.0, 130.0), (130.0, 0.0, 130.0), timer_88=7),
                EntrySpec(1, 7, (140.0, 0.0, 140.0), (140.0, 0.0, 140.0), (140.0, 0.0, 140.0), timer_bc=0, timer_cc=0, spd_b4=12.0),
                EntrySpec(2, 8, (160.0, 0.0, 160.0), (160.0, 0.0, 160.0), (160.0, 0.0, 160.0), timer_bc=0, timer_cc=2),
                EntrySpec(3, 9, (170.0, 0.0, 170.0), (170.0, 0.0, 170.0), (170.0, 0.0, 170.0), timer_88=30, flag_7c=1),
                EntrySpec(4, 10, (180.0, 0.0, 180.0), (180.0, 0.0, 180.0), (180.0, 0.0, 180.0), timer_88=30, flag_7c=1),
                EntrySpec(5, 11, (190.0, 0.0, 190.0), (190.0, 0.0, 190.0), (190.0, 0.0, 190.0), timer_88=15, flag_7c=1, flag_7d=1),
                EntrySpec(6, 12, (200.0, 0.0, 200.0), (200.0, 0.0, 200.0), (200.0, 0.0, 200.0), timer_88=2, flag_17d=1),
            ),
            player_pos=(100.0, 0.0, 100.0),
            los_ret=-1,
        ),
        Scenario(
            label="cases_13_to_19_and_dispatch",
            entries=(
                EntrySpec(0, 13, (220.0, 0.0, 220.0), (220.0, 0.0, 220.0), (220.0, 0.0, 220.0), timer_fc=0, timer_100=0, spd_d4=12.0),
                EntrySpec(1, 14, (240.0, 0.0, 240.0), (240.0, 0.0, 240.0), (240.0, 0.0, 240.0), timer_fc=0, timer_100=5),
                EntrySpec(2, 15, (260.0, 0.0, 260.0), (260.0, 0.0, 260.0), (260.0, 0.0, 260.0), timer_bc=4, timer_cc=10),
                EntrySpec(3, 16, (280.0, 0.0, 280.0), (280.0, 0.0, 280.0), (280.0, 0.0, 280.0), timer_88=0),
                EntrySpec(4, 17, (300.0, 0.0, 300.0), (300.0, 0.0, 300.0), (300.0, 0.0, 300.0), flag_7c=1),
                EntrySpec(5, 18, (320.0, 0.0, 320.0), (320.0, 0.0, 320.0), (320.0, 0.0, 320.0), timer_88=30),
                EntrySpec(6, 19, (340.0, 0.0, 340.0), (340.0, 0.0, 340.0), (340.0, 0.0, 340.0)),
            ),
            ui_flag_20_mask=0x20,
            los_ret=-1,
        ),
        Scenario(
            label="cases_20_to_25_and_post_loop",
            entries=(
                EntrySpec(0, 20, (150.0, 0.0, 150.0), (150.0, 0.0, 150.0), (150.0, 0.0, 150.0)),
                EntrySpec(1, 21, (170.0, 0.0, 170.0), (170.0, 0.0, 170.0), (170.0, 0.0, 170.0), timer_88=25),
                EntrySpec(2, 22, (190.0, 0.0, 190.0), (190.0, 0.0, 190.0), (190.0, 0.0, 190.0), spawn_idx=1),
                EntrySpec(3, 23, (210.0, 0.0, 210.0), (210.0, 0.0, 210.0), (210.0, 0.0, 210.0)),
                EntrySpec(4, 24, (230.0, 0.0, 230.0), (230.0, 0.0, 230.0), (230.0, 0.0, 230.0), timer_88=20),
                EntrySpec(5, 25, (250.0, 0.0, 250.0), (250.0, 0.0, 250.0), (250.0, 0.0, 250.0), timer_88=5),
            ),
            player_pos=(100.0, 0.0, 100.0),
            los_ret=-1,
        ),
        Scenario(
            label="case21_early_return_skips_post_loop",
            entries=(
                EntrySpec(0, 21, (150.0, 0.0, 150.0), (150.0, 0.0, 150.0), (150.0, 0.0, 150.0), timer_88=0),
                EntrySpec(1, 0, (200.0, 0.0, 200.0), (200.0, 0.0, 200.0), (200.0, 0.0, 200.0)),
            ),
            fad4_ret=0,
        ),
    ]

    for idx in range(extra_cases):
        entries = []
        for s_idx in range(4):
            st = rng.randint(0, 25)
            px = float(rng.randint(50, 500))
            pz = float(rng.randint(50, 500))
            entries.append(
                EntrySpec(
                    slot_idx=s_idx,
                    state=st,
                    pos=(px, 0.0, pz),
                    home=(px + 10.0, 0.0, pz + 10.0),
                    spawn_pos=(px - 10.0, 0.0, pz - 10.0),
                    flag_7c=rng.randint(0, 1),
                    flag_7d=rng.randint(0, 1),
                    flag_7e=rng.randint(0, 1),
                    timer_88=rng.choice([0, 1, 6, 15, 30, 60]),
                    timer_bc=rng.choice([0, 2]),
                    timer_cc=rng.choice([0, 5]),
                    timer_fc=rng.choice([0, 2]),
                    spawn_idx=rng.randint(0, 3),
                )
            )
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                entries=tuple(entries),
                work_3038=rng.randint(0, 4),
                work_303c=rng.randint(0, 2),
                los_ret=rng.choice([-1, 0]),
                ba8_ret=rng.choice([0, 1]),
                de0_ret=rng.choice([0, 1]),
                ui_flag_20_mask=rng.choice([0, 0x20]),
                rng_seed=rng.randint(1, 999999),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 2,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"Output already exists (use --overwrite): {report_path}")
    output.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(f"pinned image hash mismatch: {actual_sha} != {REFERENCE_SHA256}")

    cand_code, cand_rodata, meta = compile_candidate()
    rng = random.Random(seed)
    scenarios = build_test_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d12"] == VFP_CALLEE_SENTINELS
            and cand["d8_d12"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_countdown_clamp",
            "if (countdown > 0) {\n        write_at<s32>(work, 0x3040, countdown - 1);\n    }",
            "if (countdown > 1) {\n        write_at<s32>(work, 0x3040, countdown - 1);\n    }",
            scenarios[0],
        ),
        (
            "wrong_ctx_flag_mask_10",
            "static_cast<u8>(read_at<u8>(rec, 0) & ~0x10u)",
            "static_cast<u8>(read_at<u8>(rec, 0) & ~0x08u)",
            scenarios[0],
        ),
        (
            "wrong_repulsion_scale_5",
            "pos.x -= ((other_pos.x - base_pos.x) * inv_d) * 5.0f;",
            "pos.x -= ((other_pos.x - base_pos.x) * inv_d) * 3.0f;",
            scenarios[1],
        ),
        (
            "wrong_case21_early_return",
            "write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(30u) + 30u));\n                    return;",
            "write_at<s32>(entry, 0x8C, static_cast<s32>(engine_func_002c0bcc(30u) + 30u));\n                    break;",
            scenarios[4],
        ),
        (
            "wrong_post_loop_dist_offset",
            "write_at<f32>(entry, 0x3C, dist);",
            "write_at<f32>(entry, 0x3C, dist + 1.0f);",
            scenarios[3],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
            controls.append({"name": name, "detected": not states_equal(orig_ref, m_res)})

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": all_passed,
        "direct": {
            "passed": all(x["passed"] for x in direct_results),
            "cases": len(direct_results),
            "results": direct_results,
        },
        "negative_controls": controls,
        "caller": {
            "status": "not_run",
            "reason": "Single caller at 0x001D30CC (script_vm_func_001d2f1c+0x1b0) calls Map_Field3DManager() with 0 args and void return; all 31 external ARM callees are stubbed and traced.",
        },
        "limitations": [
            "All 31 external callees are stubbed at their code.bin VAs with deterministic memory/return effects and full register/VFP tracing.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument(
        "--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT
    )
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=2)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(
        args.image,
        args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
