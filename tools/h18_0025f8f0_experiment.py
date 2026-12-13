#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0025F8F0 (Ui_MiniMapRender)."""
from __future__ import annotations

import argparse
import hashlib
import json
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0025f8f0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0025f8f0/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0025F8F0
FUNC_END = 0x002623EC
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 11004 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000
CB_MODE_ADDR = INJECT_ADDR + 0xE000
CB_COLOR_ADDR = INJECT_ADDR + 0xE010

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000

WORK_ADDR = DATA_ADDR + 0x00000
WORK_SIZE = 0x06000
RENDER_ADDR = DATA_ADDR + 0x08000
RENDER_SIZE = 0x02000
LAYOUT_BASE = DATA_ADDR + 0x10000
UNIT_PLAYER_ADDR = DATA_ADDR + 0x20000
UNIT_DEMON_BASE = DATA_ADDR + 0x21000
B6E60_ADDR = DATA_ADDR + 0x24000
G93C98_ADDR = DATA_ADDR + 0x28000
ITEM_ADDR = DATA_ADDR + 0x30000
STR_NAME_ADDR = DATA_ADDR + 0x32000

G_00435E00 = 0x00435E00
G_0044EA00_PTR = 0x0044EA00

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9, A.UC_ARM_REG_D10]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x2233445566778899, 0x33445566778899AA]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)

ARM_CALLEE_NAMES = {
    0x00257890: "func_00257890",
    0x00262664: "func_00262664",
    0x00269E54: "func_00269e54",
    0x0026E910: "func_0026e910",
    0x002889F8: "func_002889f8",
    0x00288AAC: "func_00288aac",
    0x00288B10: "func_00288b10",
    0x00289010: "func_00289010",
    0x00289044: "func_00289044",
    0x0028DE4C: "func_0028de4c",
    0x0028F2EC: "func_0028f2ec",
    0x00293C98: "func_00293c98",
    0x002941B4: "func_002941b4",
    0x0029A418: "ui_scissor_set_rect",
    0x0029A504: "func_0029a504",
    0x002A89E4: "func_002a89e4",
    0x002B0788: "func_002b0788",
    0x002B2808: "func_002b2808",
    0x002B66EC: "func_002b66ec",
    0x002B6A98: "func_002b6a98",
    0x002B6C80: "func_002b6c80",
    0x002B6D94: "func_002b6d94",
    0x002B6E10: "func_002b6e10",
    0x002B6E60: "func_002b6e60",
    0x002B7118: "func_002b7118",
    0x002B740C: "func_002b740c",
    0x002BD13C: "func_002bd13c",
    0x002BD258: "func_002bd258",
    0x002BD3EC: "func_002bd3ec",
    0x002BE16C: "func_002be16c",
    0x002BE4DC: "func_002be4dc",
    0x002BE77C: "func_002be77c",
    0x002BEAE4: "func_002beae4",
    0x002BEF14: "func_002bef14",
    0x002BEF70: "func_002bef70",
    0x002BEF7C: "func_002bef7c",
    0x002BF460: "ui_sprite_draw_panel_direct",
    0x002BF558: "func_002bf558",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002BF710: "ui_sprite_set_global_alpha",
    0x002C5FA4: "battle_func_002c5fa4",
}

THUMB_SPRINTF_ADDR = 0x002BE7FC

CALLEE_ARG_COUNTS = {
    "func_00257890": 2,
    "func_00262664": 1,
    "func_00269e54": 1,
    "func_0026e910": 4,
    "func_002889f8": 4,
    "func_00288aac": 3,
    "func_00288b10": 4,
    "func_00289010": 2,
    "func_00289044": 2,
    "func_0028de4c": 1,
    "func_0028f2ec": 4,
    "func_00293c98": 0,
    "func_002941b4": 2,
    "ui_scissor_set_rect": 4,
    "func_0029a504": 1,
    "func_002a89e4": 1,
    "func_002b0788": 1,
    "func_002b2808": 3,
    "func_002b66ec": 0,
    "func_002b6a98": 4,
    "func_002b6c80": 4,
    "func_002b6d94": 2,
    "func_002b6e10": 0,
    "func_002b6e60": 0,
    "func_002b7118": 2,
    "func_002b740c": 0,
    "func_002bd13c": 1,
    "func_002bd258": 1,
    "func_002bd3ec": 0,
    "func_002be16c": 4,
    "func_002be4dc": 1,
    "func_002be77c": 3,
    "func_002beae4": 4,
    "func_002bef14": 0,
    "func_002bef70": 1,
    "func_002bef7c": 1,
    "ui_sprite_draw_panel_direct": 4,
    "func_002bf558": 4,
    "camp_func_002bf6d0": 2,
    "ui_sprite_set_global_alpha": 0,
    "battle_func_002c5fa4": 3,
}


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    if data[:4] != b"\x7fELF":
        raise ValueError(f"not an ELF object: {obj_path}")
    e_shoff, _, _, _, _, e_shnum, e_shstrndx = struct.unpack_from("<IIIHHHH", data, 0x20)
    sections = [
        struct.unpack_from("<10I", data, e_shoff + i * 40) for i in range(e_shnum)
    ]
    shstr_sec = sections[e_shstrndx]
    shstrtab = data[shstr_sec[4] : shstr_sec[4] + shstr_sec[5]]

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


def find_minimap_symbol(obj_path: Path) -> str:
    symbols = extract_elf_functions_detailed(obj_path)
    for name in symbols:
        if "Ui_MiniMapRender" in name:
            return name
    raise ValueError(f"Ui_MiniMapRender symbol not found in {list(symbols)}")


def compile_candidate(source: Path = SOURCE) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        sym = find_minimap_symbol(obj)
        code, rodata = extract_rodata_and_apply_relocs(obj, sym, INJECT_ADDR, RODATA_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


@dataclass
class Scenario:
    label: str
    a1: int
    a2: int
    a3: int
    a4: int
    w3084: int
    active_slot_305c: int
    w3040: int
    w3048: int
    w304c: int
    w3081: int
    base_x: int
    base_y: int
    slot_anim_25: tuple[int, int, int, int]
    slot_anim_val: tuple[int, int, int, int]
    slot_38d1: tuple[int, int, int, int]
    slot_38cc: tuple[int, int, int, int]
    slot_st50: tuple[int, int, int, int]
    slot_hp_delta: tuple[int, int, int, int]
    slot_mp_delta: tuple[int, int, int, int]
    slot_shake_cnt: tuple[int, int, int, int]
    slot_demon_idx: tuple[int, int, int, int]
    slot_3946: tuple[int, int, int, int]
    slot_18b5: tuple[int, int, int, int]
    hud_46: int
    g93_44a0: int
    b6e10_ret: int
    de4c_ret: int
    hud_shake_cnt: int
    w1344_alpha: float
    overlay_389c: tuple[int, int, int, int, int]


def write_u8(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<B", val & 0xFF))


def write_s16(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<h", val))


def write_u16(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<H", val & 0xFFFF))


def write_s32(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<i", val))


def write_u32(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<I", val & 0xFFFFFFFF))


def write_f32(uc: unicorn.Uc, addr: int, val: float) -> None:
    uc.mem_write(addr, struct.pack("<f", val))


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def execute_case(
    image: bytes, cand_code: bytes | None, cand_rodata: bytes, scenario: Scenario
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)

    code_map_size = max(MIN_CODE_MAP_END, (CODE_BASE + len(image) + 0xFFF) & ~0xFFF) - CODE_BASE
    uc.mem_map(CODE_BASE, code_map_size)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    uc.mem_write(CB_MODE_ADDR, BX_LR_ARM)
    uc.mem_write(CB_COLOR_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(THUMB_SPRINTF_ADDR, BX_LR_THUMB)

    # Initialize globals
    write_u32(uc, G_0044EA00_PTR, RENDER_ADDR)
    write_u8(uc, G_00435E00 + 0, 200)
    write_u8(uc, G_00435E00 + 1, 120)
    write_u8(uc, G_00435E00 + 2, 80)
    write_u8(uc, G_00435E00 + 3, 255)
    write_u32(uc, G_00435E00 + 4, 16)
    write_f32(uc, G_00435E00 + 8, 0.5)

    # Initialize render state blocks at RENDER_ADDR + 0x12AC and 0x130C
    write_s32(uc, RENDER_ADDR + 0x12AC + 0x00, 0)
    write_u32(uc, RENDER_ADDR + 0x12AC + 0x08, 0x11111111)
    write_u8(uc, RENDER_ADDR + 0x12AC + 0x18, 1)
    write_u32(uc, RENDER_ADDR + 0x12AC + 0x1C, CB_COLOR_ADDR)

    write_s32(uc, RENDER_ADDR + 0x130C + 0x00, 0)
    write_u32(uc, RENDER_ADDR + 0x130C + 0x08, 99)
    write_u8(uc, RENDER_ADDR + 0x130C + 0x18, 1)
    write_u32(uc, RENDER_ADDR + 0x130C + 0x1C, CB_MODE_ADDR)

    # Initialize layout table (pre-populate 0x200 layout entries)
    for lid in range(0x200):
        laddr = LAYOUT_BASE + lid * 0x20
        daddr = LAYOUT_BASE + 0x4000 + lid * 0x10
        write_u16(uc, laddr + 0x04, 16 + (lid & 7) * 4)
        write_u16(uc, laddr + 0x06, 18 + (lid & 3) * 4)
        write_s16(uc, laddr + 0x08, 10 + (lid & 0xF) * 3)
        write_s16(uc, laddr + 0x0A, 20 + (lid & 0x7) * 5)
        write_u32(uc, laddr + 0x0C, daddr)
        write_s16(uc, daddr + 0x00, 64 + (lid & 3) * 8)
        write_s16(uc, daddr + 0x02, 48 + (lid & 3) * 7)

    # Initialize WORK_ADDR
    write_u8(uc, WORK_ADDR + 0x3084, scenario.w3084)
    write_s32(uc, WORK_ADDR + 0x305C, scenario.active_slot_305c)
    write_s32(uc, WORK_ADDR + 0x3040, scenario.w3040)
    write_s32(uc, WORK_ADDR + 0x3048, scenario.w3048)
    write_s32(uc, WORK_ADDR + 0x304C, scenario.w304c)
    write_u8(uc, WORK_ADDR + 0x3081, scenario.w3081)
    write_s32(uc, WORK_ADDR + 0x3884, scenario.base_x)
    write_s32(uc, WORK_ADDR + 0x3888, scenario.base_y)

    # Position objects in work
    for obj_off, (px, py, al) in [
        (0x7C8, (5, 6, 0.75)),
        (0x96C, (9, 10, 0.8)),
        (0x9F8, (0, 0, 0.65)),
        (0x12B8, (12, 14, 1.0)),
        (0x1344, (15, 0, scenario.w1344_alpha)),
    ]:
        write_s32(uc, WORK_ADDR + obj_off + 0x0C, px << 12)
        write_s32(uc, WORK_ADDR + obj_off + 0x10, py << 12)
        write_f32(uc, WORK_ADDR + obj_off + 0x20, al)
    write_f32(uc, WORK_ADDR + 0xAC + 0x20, 0.45)

    write_u8(uc, WORK_ADDR + 0x38D1, 1)
    write_u8(uc, WORK_ADDR + 0x37C0, 1)
    write_u8(uc, WORK_ADDR + 0x380D, 0)
    write_u8(uc, WORK_ADDR + 0x3808, 0)
    write_s32(uc, WORK_ADDR + 0x37D8, 12)
    write_s16(uc, WORK_ADDR + 0x38DE, 250)
    write_s32(uc, WORK_ADDR + 0x3800, 300)
    write_s32(uc, WORK_ADDR + 0x386C, scenario.hud_shake_cnt)
    write_f32(uc, WORK_ADDR + 0x3880, 3.5)

    for slot in range(4):
        sbase = WORK_ADDR + slot * 0x8C
        write_s32(uc, sbase + 0x73C + 0x0C, (slot * 20) << 12)
        write_s32(uc, sbase + 0x73C + 0x10, (slot * 10) << 12)
        write_s32(uc, sbase + 0x9F8 + 0x0C, 3 << 12)
        write_s32(uc, sbase + 0x9F8 + 0x10, 4 << 12)
        write_f32(uc, sbase + 0x9F8 + 0x20, 0.7)
        write_u8(uc, sbase + 0x9F8 + 0x8A, 1)
        write_s32(uc, sbase + 0xC28 + 0x0C, 2 << 12)
        write_s32(uc, sbase + 0xC28 + 0x10, 3 << 12)
        write_f32(uc, sbase + 0xC28 + 0x20, 0.55)
        write_f32(uc, sbase + 0x13F0, 0.85)
        write_u8(uc, sbase + 0x18B5, scenario.slot_18b5[slot])
        write_s32(uc, WORK_ADDR + slot * 4 + 0x385C, scenario.slot_shake_cnt[slot])
        write_f32(uc, WORK_ADDR + slot * 4 + 0x3870, 4.0)

        write_u8(uc, WORK_ADDR + slot + 0x5925, scenario.slot_anim_25[slot])
        write_u8(uc, WORK_ADDR + slot + 0x594A, slot & 1)
        write_u8(uc, WORK_ADDR + slot + 0x5978, 1)
        write_s32(uc, WORK_ADDR + slot * 4 + 0x592C, scenario.slot_anim_val[slot])
        write_f32(uc, WORK_ADDR + slot * 4 + 0x5964, 0.6)

        write_u8(uc, WORK_ADDR + slot + 0x38D1, scenario.slot_38d1[slot])
        write_u8(uc, WORK_ADDR + slot + 0x38CC, scenario.slot_38cc[slot])
        write_u8(uc, WORK_ADDR + slot + 0x37BC, 1)
        write_u8(uc, WORK_ADDR + slot + 0x3804, slot & 1)
        write_s32(uc, WORK_ADDR + slot * 4 + 0x37C8, 5 + slot)
        write_s32(uc, WORK_ADDR + slot * 4 + 0x37DC, 2 + slot)
        write_s32(uc, WORK_ADDR + slot * 4 + 0x3460, scenario.slot_hp_delta[slot])
        write_s32(uc, WORK_ADDR + slot * 4 + 0x3470, scenario.slot_mp_delta[slot])
        write_s32(uc, WORK_ADDR + slot * 4 + 0x37F0, 120 + slot * 10)
        write_s32(uc, WORK_ADDR + slot * 4 + 0x351C, 0)
        write_s32(uc, WORK_ADDR + slot * 4 + 0x340C, 10 + slot)

        write_s16(uc, WORK_ADDR + slot * 2 + 0x38EA, 30 + slot * 5)
        write_s16(uc, WORK_ADDR + slot * 2 + 0x38F4, scenario.slot_demon_idx[slot])
        write_s16(uc, WORK_ADDR + slot * 2 + 0x38D6, 150 + slot * 10)
        write_s16(uc, WORK_ADDR + slot * 2 + 0x38E0, 60 + slot * 5)
        write_u16(uc, WORK_ADDR + slot * 2 + 0x5950, scenario.slot_st50[slot])
        write_u16(uc, WORK_ADDR + slot * 2 + 0x595A, 7)
        write_u16(uc, WORK_ADDR + slot * 2 + 0x59A6, 11)
        write_u16(uc, WORK_ADDR + slot * 2 + 0x59B0, 13)

        u604 = WORK_ADDR + slot * 0x604
        write_u16(uc, u604 + 0x3946, scenario.slot_3946[slot])
        write_u16(uc, u604 + 0x392A, 140 + slot)
        write_u16(uc, u604 + 0x392C, 55 + slot)
        write_s16(uc, u604 + 0x3910, 90 + slot)

    for i in range(5):
        write_u8(uc, WORK_ADDR + i + 0x389C, scenario.overlay_389c[i])
        write_s32(uc, WORK_ADDR + i * 4 + 0x38B8, 10 + i)
        write_s32(uc, WORK_ADDR + i * 4 + 0x38A4, 20 + i)

    # Player / Demon / HUD structs
    write_s16(uc, UNIT_PLAYER_ADDR + 0x1E, 100)
    write_u16(uc, UNIT_PLAYER_ADDR + 0x72, 0x0016)  # bits 1, 2, 4

    for idx in range(8):
        daddr = UNIT_DEMON_BASE + idx * 0x80
        write_s16(uc, daddr + 0x10, 80 + idx)
        write_u16(uc, daddr + 0x2A, 120 + idx)
        write_u16(uc, daddr + 0x2C, 40 + idx)
        write_u16(uc, daddr + 0x44, 0x001A)  # bits 1, 3, 4
        write_u16(uc, daddr + 0x46, 100 + idx)

    write_s16(uc, B6E60_ADDR + 0x0E, 400)
    write_u16(uc, B6E60_ADDR + 0x44, 0x0002)
    write_u16(uc, B6E60_ADDR + 0x46, scenario.hud_46)
    write_s16(uc, B6E60_ADDR + 0x604, 12)
    write_u16(uc, B6E60_ADDR + 0x606, 3)

    write_u32(uc, G93C98_ADDR + 0x44A0, scenario.g93_44a0)
    write_u16(uc, ITEM_ADDR + 0x5A, 77)
    uc.mem_write(STR_NAME_ADDR, b"Flynn\x00\x00\x00Demon\x00\x00\x00Skill\x00\x00\x00")

    trace: list[dict[str, Any]] = []

    def on_cb_mode(uc_inst: unicorn.Uc, addr: int, size: int, user_data: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        trace.append({"name": "cb_render_mode", "args": [r0]})

    def on_cb_color(uc_inst: unicorn.Uc, addr: int, size: int, user_data: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        trace.append({"name": "cb_render_color", "args": [r0]})

    def on_sprintf(uc_inst: unicorn.Uc, addr: int, size: int, user_data: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        fmt = read_cstr(uc_inst, r1)
        if fmt == "%d":
            val = struct.unpack("<i", struct.pack("<I", r2))[0]
            out = str(val).encode("ascii") + b"\x00"
            arg = val
        elif fmt == "%s":
            s = read_cstr(uc_inst, r2)
            out = s.encode("ascii") + b"\x00"
            arg = s
        else:
            out = fmt.encode("ascii") + b"\x00"
            arg = None
        uc_inst.mem_write(r0, out)
        trace.append({"name": "sprintf", "fmt": fmt, "arg": arg})

    def on_arm_callee(uc_inst: unicorn.Uc, addr: int, size: int, user_data: Any) -> None:
        name = ARM_CALLEE_NAMES[addr]
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        argc = CALLEE_ARG_COUNTS[name]
        regs = [r0, r1, r2, r3][:argc]
        entry: dict[str, Any] = {"name": name, "args": regs}

        if name == "func_002bef7c":
            val = struct.unpack("<i", bytes(uc_inst.mem_read(r0 + 0x0C, 4)))[0] >> 12
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif name == "func_002bef70":
            val = struct.unpack("<i", bytes(uc_inst.mem_read(r0 + 0x10, 4)))[0] >> 12
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif name == "camp_func_002bf6d0":
            uc_inst.reg_write(A.UC_ARM_REG_R0, LAYOUT_BASE + (r1 & 0x1FF) * 0x20)
        elif name == "battle_func_002c5fa4":
            col = ((r0 & 0xF) << 24) | ((r1 & 0xF) << 20) | ((r2 & 0xFF) << 8) | 0xFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, col & 0xFFFFFFFF)
        elif name == "ui_sprite_set_global_alpha":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            entry["s0"] = s0
        elif name == "ui_scissor_set_rect":
            entry["stack"] = [struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]]
        elif name in ("ui_sprite_draw_panel_direct", "func_002bf558"):
            entry["stack"] = list(struct.unpack("<2I", bytes(uc_inst.mem_read(sp, 8))))
        elif name == "func_002beae4":
            entry["stack"] = list(struct.unpack("<9I", bytes(uc_inst.mem_read(sp, 36))))
        elif name == "func_00288b10":
            entry["stack"] = list(struct.unpack("<8I", bytes(uc_inst.mem_read(sp, 32))))
        elif name in ("func_0028f2ec", "func_002b6a98"):
            entry["stack"] = [struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]]
        elif name == "func_002be16c":
            s0, s1, s2 = struct.unpack("<3I", bytes(uc_inst.mem_read(sp, 12)))
            regs_buf = read_cstr(uc_inst, s2)
            entry["stack"] = [s0, s1, regs_buf]
        elif name == "func_002be77c":
            entry["args"] = [r0, r1, read_cstr(uc_inst, r2)]
            entry["vfp"] = [
                uc_inst.reg_read(r) & 0xFFFFFFFF
                for r in (
                    A.UC_ARM_REG_S0,
                    A.UC_ARM_REG_S1,
                    A.UC_ARM_REG_S2,
                    A.UC_ARM_REG_S3,
                    A.UC_ARM_REG_S4,
                )
            ]
        elif name == "func_002b7118":
            entry["args"] = [read_cstr(uc_inst, r0), r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 32)
        elif name == "func_002b740c":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            entry["s0"] = s0
            uc_inst.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", 0.25))[0])
        elif name == "func_002b66ec":
            uc_inst.reg_write(A.UC_ARM_REG_R0, UNIT_PLAYER_ADDR)
        elif name == "func_002a89e4":
            uc_inst.reg_write(A.UC_ARM_REG_R0, UNIT_DEMON_BASE + (r0 & 7) * 0x80)
        elif name == "func_00262664":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 220)
        elif name == "func_00269e54":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 180)
        elif name == "func_002bd3ec":
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_NAME_ADDR)
        elif name == "func_002bd258":
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_NAME_ADDR + 8)
        elif name == "func_002bd13c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_NAME_ADDR + 16)
        elif name == "func_00289044":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1)
        elif name == "func_00289010":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "func_002941b4":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1)
        elif name == "func_002b0788":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0xFF00AA00 | (r0 & 0xFF))
        elif name == "func_0026e910":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            entry["stack"] = [s0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, (r0 + r1) >> 1)
        elif name == "func_002b6e60":
            uc_inst.reg_write(A.UC_ARM_REG_R0, B6E60_ADDR)
        elif name == "func_00293c98":
            uc_inst.reg_write(A.UC_ARM_REG_R0, G93C98_ADDR)
        elif name == "func_002b6e10":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.b6e10_ret)
        elif name == "func_0028de4c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.de4c_ret)
        elif name == "func_002b6d94":
            uc_inst.reg_write(A.UC_ARM_REG_R0, ITEM_ADDR)
        elif name == "func_002b2808":
            entry["args"] = [r0, struct.unpack("<h", struct.pack("<H", r1 & 0xFFFF))[0], struct.unpack("<h", struct.pack("<H", r2 & 0xFFFF))[0]]
            write_s16(uc_inst, r0 + 0x18, r1)
            write_s16(uc_inst, r0 + 0x1A, r2)

        trace.append(entry)

    uc.hook_add(unicorn.UC_HOOK_CODE, on_cb_mode, begin=CB_MODE_ADDR, end=CB_MODE_ADDR)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_cb_color, begin=CB_COLOR_ADDR, end=CB_COLOR_ADDR)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_sprintf, begin=THUMB_SPRINTF_ADDR, end=THUMB_SPRINTF_ADDR)
    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT - 4)
    write_s32(uc, SP_INIT - 4, scenario.a4)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.a1)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.a2)
    uc.reg_write(A.UC_ARM_REG_R3, scenario.a3)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=100000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d10 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    return {
        "r4_r11": r4_r11,
        "d8_d10": d8_d10,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "work": bytes(uc.mem_read(WORK_ADDR, WORK_SIZE)),
        "render": bytes(uc.mem_read(RENDER_ADDR, RENDER_SIZE)),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d10"] == b["d8_d10"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["work"] == b["work"]
        and a["render"] == b["render"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="a1_1_anim_fade_hud_item_overlays",
            a1=1,
            a2=0,
            a3=2,
            a4=0,
            w3084=0,
            active_slot_305c=1,
            w3040=3,
            w3048=0x1F,
            w304c=0,
            w3081=0,
            base_x=4,
            base_y=6,
            slot_anim_25=(1, 1, 1, 1),
            slot_anim_val=(3, 12, 25, 31),
            slot_38d1=(1, 1, 0, 0),
            slot_38cc=(1, 0, 1, 0),
            slot_st50=(5, 0, 5, 0),
            slot_hp_delta=(5, 0, -3, 0),
            slot_mp_delta=(2, 0, -1, 0),
            slot_shake_cnt=(3, 0, 2, 0),
            slot_demon_idx=(-1, 2, 3, -1),
            slot_3946=(0, 0, 1, 0),
            slot_18b5=(1, 0, 1, 0),
            hud_46=1,
            g93_44a0=0,
            b6e10_ret=1,
            de4c_ret=1,
            hud_shake_cnt=4,
            w1344_alpha=0.8,
            overlay_389c=(1, 0, 0, 0, 1),
        ),
        Scenario(
            label="a1_0_a4_1_shrink_clamp_hud_flag81",
            a1=0,
            a2=0,
            a3=7,
            a4=1,
            w3084=1,
            active_slot_305c=0,
            w3040=1,
            w3048=0,
            w304c=0x1F,
            w3081=1,
            base_x=-2,
            base_y=3,
            slot_anim_25=(0, 0, 0, 0),
            slot_anim_val=(0, 0, 0, 0),
            slot_38d1=(1, 0, 1, 0),
            slot_38cc=(1, 1, 0, 0),
            slot_st50=(5, 5, 0, 0),
            slot_hp_delta=(-4, 0, 2, 0),
            slot_mp_delta=(0, 3, 0, 0),
            slot_shake_cnt=(0, 5, 0, 0),
            slot_demon_idx=(-1, 0, -1, 4),
            slot_3946=(0, 1, 0, 0),
            slot_18b5=(0, 1, 0, 1),
            hud_46=1,
            g93_44a0=0,
            b6e10_ret=0,
            de4c_ret=0,
            hud_shake_cnt=0,
            w1344_alpha=1.0,
            overlay_389c=(0, 1, 0, 1, 0),
        ),
        Scenario(
            label="hud_masked_40000_no_anim",
            a1=1,
            a2=1,
            a3=0,
            a4=0,
            w3084=0,
            active_slot_305c=2,
            w3040=0,
            w3048=0,
            w304c=0,
            w3081=0,
            base_x=0,
            base_y=0,
            slot_anim_25=(0, 0, 0, 0),
            slot_anim_val=(0, 0, 0, 0),
            slot_38d1=(0, 0, 0, 1),
            slot_38cc=(0, 0, 0, 0),
            slot_st50=(0, 0, 0, 0),
            slot_hp_delta=(0, 0, 0, 0),
            slot_mp_delta=(0, 0, 0, 0),
            slot_shake_cnt=(0, 0, 0, 0),
            slot_demon_idx=(-1, 1, 2, 3),
            slot_3946=(0, 0, 0, 1),
            slot_18b5=(0, 0, 0, 0),
            hud_46=1,
            g93_44a0=0x40000,
            b6e10_ret=1,
            de4c_ret=0,
            hud_shake_cnt=2,
            w1344_alpha=0.1,
            overlay_389c=(0, 0, 1, 0, 0),
        ),
    ]

    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                a1=rng.randint(0, 1),
                a2=rng.randint(0, 1),
                a3=rng.randint(0, 8),
                a4=rng.randint(0, 1),
                w3084=rng.randint(0, 1),
                active_slot_305c=rng.randint(0, 4),
                w3040=rng.randint(0, 4),
                w3048=rng.choice([0, 0x1F]),
                w304c=rng.choice([0, 0x1F]),
                w3081=rng.randint(0, 1),
                base_x=rng.randint(-10, 10),
                base_y=rng.randint(-10, 10),
                slot_anim_25=tuple(rng.randint(0, 1) for _ in range(4)),  # type: ignore[arg-type]
                slot_anim_val=tuple(rng.choice([2, 10, 24, 33, 45]) for _ in range(4)),  # type: ignore[arg-type]
                slot_38d1=tuple(rng.randint(0, 1) for _ in range(4)),  # type: ignore[arg-type]
                slot_38cc=tuple(rng.randint(0, 1) for _ in range(4)),  # type: ignore[arg-type]
                slot_st50=tuple(rng.choice([0, 5]) for _ in range(4)),  # type: ignore[arg-type]
                slot_hp_delta=tuple(rng.choice([-5, 0, 5]) for _ in range(4)),  # type: ignore[arg-type]
                slot_mp_delta=tuple(rng.choice([-2, 0, 2]) for _ in range(4)),  # type: ignore[arg-type]
                slot_shake_cnt=tuple(rng.choice([0, 3]) for _ in range(4)),  # type: ignore[arg-type]
                slot_demon_idx=tuple(rng.choice([-1, 0, 2, 5]) for _ in range(4)),  # type: ignore[arg-type]
                slot_3946=tuple(rng.randint(0, 1) for _ in range(4)),  # type: ignore[arg-type]
                slot_18b5=tuple(rng.randint(0, 1) for _ in range(4)),  # type: ignore[arg-type]
                hud_46=rng.randint(0, 1),
                g93_44a0=rng.choice([0, 0x40000]),
                b6e10_ret=rng.randint(0, 1),
                de4c_ret=rng.randint(0, 1),
                hud_shake_cnt=rng.choice([0, 3]),
                w1344_alpha=rng.choice([0.1, 0.7, 1.0]),
                overlay_389c=tuple(rng.randint(0, 1) for _ in range(5)),  # type: ignore[arg-type]
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    *,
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

    expected_sp_end = SP_INIT - 4
    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d10"] == VFP_CALLEE_SENTINELS
            and cand["d8_d10"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == expected_sp_end
            and cand["sp"] == expected_sp_end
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
            "wrong_a4_arg_ignored",
            "            if (a4 != 0) {\n                hud_alpha = 0.5f;\n            }",
            "            if (a4 != 0) {\n                hud_alpha = 0.75f;\n            }",
            scenarios[1],
        ),
        (
            "wrong_shrink_clamp",
            "    if (shrink_y > 0x28) {\n        shrink_y = 0x28;\n    }",
            "    if (shrink_y > 0x20) {\n        shrink_y = 0x20;\n    }",
            scenarios[1],
        ),
        (
            "wrong_overlay_id_7d1",
            "                2, 0x15, i == 4 ? 0x7D1 : 0x7D0,",
            "                2, 0x15, i == 4 ? 0x7D3 : 0x7D0,",
            scenarios[0],
        ),
        (
            "wrong_fade_twelfth",
            "                cur_alpha = static_cast<f32>(static_cast<s32>(fade_idx)) * kOneTwelfth;",
            "                cur_alpha = static_cast<f32>(static_cast<s32>(fade_idx)) * kOneEighth;",
            scenarios[0],
        ),
        (
            "wrong_slot_stride_8c",
            "        u8* const slot_base = w + slot * 0x8C;",
            "        u8* const slot_base = w + slot * 0x88;",
            scenarios[0],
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
        "abi": "void Ui_MiniMapRender(UiMiniMapWork* work, s32 a1, s32 a2, s32 a3, s32 a4)",
        "limitations": [
            "All 42 direct callees (including Thumb sprintf at 0x002BE7FC) and both indirect GPU-state callbacks are stubbed at their code.bin VAs with deterministic memory/return effects and full register, VFP, stack, and memory tracing.",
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
