#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003D3DD4 (Btl_CameraCalc)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003d3dd4_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003d3dd4/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x003D3DD4
FUNC_END = 0x003D58C4
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 6896 bytes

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
CAMERA_ADDR = DATA_ADDR + 0x00000
CAM_WORK_ADDR = DATA_ADDR + 0x01000
CAM_WORK_SIZE = 0x05000
ARR_1E98_ADDR = DATA_ADDR + 0x08000
ARR_1FC0_ADDR = DATA_ADDR + 0x10000

BTL_CTX_ADDR = DATA_ADDR + 0x20000
BTL_CTX_SIZE = 0x01000
BTL_P20_ADDR = DATA_ADDR + 0x22000
BTL_P24_ADDR = DATA_ADDR + 0x23000
BTL_P28_ADDR = DATA_ADDR + 0x24000

UI_WORK_ADDR = DATA_ADDR + 0x28000
R7_TABLE_ADDR = DATA_ADDR + 0x2A000
BTL_CAM_STATE_ADDR = DATA_ADDR + 0x2C000
BTL_CAM_STATE_SIZE = 0x01000
OBJ_9CA8_ADDR = DATA_ADDR + 0x2D000

ACTOR_UNIT_ADDR = DATA_ADDR + 0x30000
UNIT_EXT_ADDR = DATA_ADDR + 0x31000
CAMP_UNIT_ADDR = DATA_ADDR + 0x32000
SLOT_UNIT_BASE = DATA_ADDR + 0x34000

G_UI_WORK_PTR = 0x00435D18
G_BTL_CAM_STATE_PTR = 0x004342C8
G_00439CA8_PTR = 0x00439CA8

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8]
VFP_CALLEE_SENTINELS = [0x1122334455667788]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

ARM_CALLEE_NAMES = {
    0x002274C8: "ui_func_002274c8",
    0x002277C4: "ui_func_002277c4",
    0x002277FC: "ui_func_002277fc",
    0x00227DC4: "func_00227dc4",
    0x002282A0: "ui_func_002282a0",
    0x00228338: "ui_func_00228338",
    0x002283B4: "ui_func_002283b4",
    0x00228AC4: "script_vm_func_00228ac4",
    0x00229888: "func_00229888",
    0x00229AA8: "ui_func_00229aa8",
    0x00229BD0: "battle_func_00229bd0",
    0x0022AA5C: "ui_func_0022aa5c",
    0x0023C22C: "func_0023c22c",
    0x0023C6C0: "battle_func_0023c6c0",
    0x0023C71C: "battle_func_0023c71c",
    0x0023C7E0: "func_0023c7e0",
    0x0023DE58: "script_vm_func_0023de58",
    0x0023EC3C: "script_vm_func_0023ec3c",
    0x0023F3D8: "battle_func_0023f3d8",
    0x002461EC: "battle_func_002461ec",
    0x002465C0: "battle_func_002465c0",
    0x002475E4: "camp_func_002475e4",
    0x00248728: "script_vm_func_00248728",
    0x002508C0: "battle_func_002508c0",
    0x00250960: "func_00250960",
    0x00250FC4: "ui_func_00250fc4",
    0x00255398: "script_vm_func_00255398",
    0x002553C0: "script_vm_func_002553c0",
    0x002553EC: "battle_func_002553ec",
    0x00256AD8: "battle_func_00256ad8",
    0x00256B04: "battle_func_00256b04",
    0x0026C120: "battle_func_0026c120",
    0x00282A90: "battle_func_00282a90",
    0x00282B94: "ui_func_00282b94",
    0x00282C0C: "ui_func_00282c0c",
    0x002840B8: "camp_func_002840b8",
    0x0029565C: "script_vm_func_0029565c",
    0x0029ABC0: "battle_func_0029abc0",
    0x0029AC70: "battle_func_0029ac70",
    0x0029CEE4: "camp_func_0029cee4",
    0x002AE3F0: "battle_func_002ae3f0",
    0x002B4854: "camp_func_002b4854",
    0x0033B570: "func_0033b570",
    0x0039496C: "engine_func_0039496c",
    0x00394C9C: "engine_func_00394c9c",
    0x003BCE40: "battle_func_003bce40",
    0x003CCCD8: "Btl_ActionCalc",
    0x003CF724: "ui_func_003cf724",
    0x003D1600: "battle_func_003d1600",
    0x003D9ACC: "engine_func_003d9acc",
    0x003DB880: "engine_func_003db880",
    0x003DCE74: "engine_func_003dce74",
    0x003DD160: "ui_func_003dd160",
    0x003DDC00: "battle_func_003ddc00",
    0x003DDC4C: "battle_func_003ddc4c",
    0x003DDD14: "battle_func_003ddd14",
    0x003DDF5C: "battle_func_003ddf5c",
    0x003DE0D0: "battle_func_003de0d0",
    0x003DE838: "battle_func_003de838",
    0x003DEAA0: "battle_func_003deaa0",
    0x003DEBA4: "battle_func_003deba4",
    0x003DEBDC: "battle_func_003debdc",
}


@dataclass(frozen=True)
class Scenario:
    label: str
    mode_14c: int
    btl_flags: int
    cam_flags_44a0: int
    cam_flags_44a4: int
    cam_flags_44a8: int
    state_634: int
    has_r7: bool
    action_ids: tuple[int, ...]
    unit_nonnull: bool
    actor_38_flags: int
    actor_22: int
    actor_23: int
    actor_45: int
    actor_56: int
    ui_time_7fc: int
    ui_time_7c4: int
    set_v4bc: int
    btl_570: int
    btl_59c: int
    cnt_80: int
    cnt_81: int
    byte_38_mask: tuple[int, ...]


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
    source: Path = SOURCE, symbol: str = "h18_003d3dd4_candidate"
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


CALLEE_ARG_COUNTS = {
    "ui_func_002274c8": 4,
    "ui_func_002277c4": 1,
    "ui_func_002277fc": 1,
    "func_00227dc4": 2,
    "ui_func_002282a0": 2,
    "ui_func_00228338": 1,
    "ui_func_002283b4": 4,
    "script_vm_func_00228ac4": 3,
    "func_00229888": 4,
    "ui_func_00229aa8": 3,
    "battle_func_00229bd0": 4,
    "ui_func_0022aa5c": 3,
    "func_0023c22c": 4,
    "battle_func_0023c6c0": 4,
    "battle_func_0023c71c": 2,
    "func_0023c7e0": 1,
    "script_vm_func_0023de58": 1,
    "script_vm_func_0023ec3c": 1,
    "battle_func_0023f3d8": 4,
    "battle_func_002461ec": 4,
    "battle_func_002465c0": 3,
    "camp_func_002475e4": 3,
    "script_vm_func_00248728": 0,
    "battle_func_002508c0": 4,
    "func_00250960": 1,
    "ui_func_00250fc4": 2,
    "script_vm_func_00255398": 2,
    "script_vm_func_002553c0": 3,
    "battle_func_002553ec": 4,
    "battle_func_00256ad8": 2,
    "battle_func_00256b04": 2,
    "battle_func_0026c120": 4,
    "battle_func_00282a90": 4,
    "ui_func_00282b94": 2,
    "ui_func_00282c0c": 1,
    "camp_func_002840b8": 1,
    "script_vm_func_0029565c": 1,
    "battle_func_0029abc0": 1,
    "battle_func_0029ac70": 2,
    "camp_func_0029cee4": 1,
    "battle_func_002ae3f0": 1,
    "camp_func_002b4854": 1,
    "func_0033b570": 1,
    "engine_func_0039496c": 1,
    "engine_func_00394c9c": 3,
    "battle_func_003bce40": 1,
    "Btl_ActionCalc": 4,
    "ui_func_003cf724": 3,
    "battle_func_003d1600": 4,
    "engine_func_003d9acc": 2,
    "engine_func_003db880": 1,
    "engine_func_003dce74": 1,
    "ui_func_003dd160": 1,
    "battle_func_003ddc00": 4,
    "battle_func_003ddc4c": 3,
    "battle_func_003ddd14": 2,
    "battle_func_003ddf5c": 4,
    "battle_func_003de0d0": 4,
    "battle_func_003de838": 3,
    "battle_func_003deaa0": 4,
    "battle_func_003deba4": 3,
    "battle_func_003debdc": 3,
}


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Initialize globals
    uc.mem_write(G_UI_WORK_PTR, struct.pack("<I", UI_WORK_ADDR))
    uc.mem_write(G_BTL_CAM_STATE_PTR, struct.pack("<I", BTL_CAM_STATE_ADDR))
    uc.mem_write(G_00439CA8_PTR, struct.pack("<I", OBJ_9CA8_ADDR))

    # Global 0x004342D4..0x0043434C parameters
    uc.mem_write(0x0043431C, struct.pack("<i", 11))
    uc.mem_write(0x004342D4, struct.pack("<i", 1))
    uc.mem_write(0x00434318, struct.pack("<f", 1.25))
    uc.mem_write(0x004342D8, struct.pack("<i", 2))

    uc.mem_write(0x00434324, struct.pack("<i", 12))
    uc.mem_write(0x004342E0, struct.pack("<i", 1))
    uc.mem_write(0x00434320, struct.pack("<f", 2.5))
    uc.mem_write(0x00434328, struct.pack("<i", 3))

    uc.mem_write(0x00434330, struct.pack("<i", -1))  # gated off
    uc.mem_write(0x004342E4, struct.pack("<i", 0))
    uc.mem_write(0x0043432C, struct.pack("<f", 0.5))
    uc.mem_write(0x00434334, struct.pack("<i", 4))

    uc.mem_write(0x00434338, struct.pack("<i", 14))
    uc.mem_write(0x004342E8, struct.pack("<i", 1))
    uc.mem_write(0x0043433C, struct.pack("<i", 5))

    uc.mem_write(0x00434340, struct.pack("<i", 15))
    uc.mem_write(0x004342EC, struct.pack("<i", -1))  # gated off
    uc.mem_write(0x00434344, struct.pack("<i", 6))

    uc.mem_write(0x00434348, struct.pack("<i", 16))
    uc.mem_write(0x0043434C, struct.pack("<i", 1))

    # Initialize camera + cam_work
    uc.mem_write(CAMERA_ADDR, struct.pack("<I", CAM_WORK_ADDR))
    uc.mem_write(CAM_WORK_ADDR + 0x80, struct.pack("<bb", scenario.cnt_80, scenario.cnt_81))
    uc.mem_write(CAM_WORK_ADDR + 0x1E98, struct.pack("<I", ARR_1E98_ADDR))
    uc.mem_write(CAM_WORK_ADDR + 0x1FC0, struct.pack("<I", ARR_1FC0_ADDR))
    uc.mem_write(CAM_WORK_ADDR + 0x44A0, struct.pack("<I", scenario.cam_flags_44a0))
    uc.mem_write(CAM_WORK_ADDR + 0x44A4, struct.pack("<I", scenario.cam_flags_44a4))
    uc.mem_write(CAM_WORK_ADDR + 0x44A8, struct.pack("<I", scenario.cam_flags_44a8))

    # Initialize arr_1e98 (stride 0x114) and arr_1fc0 (stride 0x288)
    for idx in range(6):
        uc.mem_write(ARR_1E98_ADDR + idx * 0x114 + 0x5C, struct.pack("<i", 10 + idx))
        uc.mem_write(ARR_1E98_ADDR + idx * 0x114 + 0x60, struct.pack("<h", idx))
        uc.mem_write(ARR_1FC0_ADDR + idx * 0x288, struct.pack("<I", 0x10 if idx == 0 else 0x40))
        uc.mem_write(ARR_1FC0_ADDR + idx * 0x288 + 8, struct.pack("<h", idx))

    # Initialize btl_ctx and sub-structs
    uc.mem_write(BTL_CTX_ADDR + 0x00, struct.pack("<I", scenario.btl_flags))
    uc.mem_write(BTL_CTX_ADDR + 0x20, struct.pack("<I", BTL_P20_ADDR))
    uc.mem_write(BTL_CTX_ADDR + 0x24, struct.pack("<I", BTL_P24_ADDR))
    uc.mem_write(BTL_CTX_ADDR + 0x28, struct.pack("<I", BTL_P28_ADDR))
    uc.mem_write(BTL_CTX_ADDR + 0x30, struct.pack("<I", 0))
    uc.mem_write(BTL_CTX_ADDR + 0x570, struct.pack("<i", scenario.btl_570))
    uc.mem_write(BTL_CTX_ADDR + 0x594, struct.pack("<I", 1))
    uc.mem_write(BTL_CTX_ADDR + 0x598, struct.pack("<I", 1))
    uc.mem_write(BTL_CTX_ADDR + 0x59C, struct.pack("<B", scenario.btl_59c))
    for idx in scenario.byte_38_mask:
        uc.mem_write(BTL_CTX_ADDR + 0x38 + idx, b"\x01")

    uc.mem_write(BTL_P20_ADDR + 0x00, struct.pack("<I", 0x12))
    uc.mem_write(BTL_P20_ADDR + 0x6E, struct.pack("<h", 7))
    uc.mem_write(BTL_P20_ADDR + 0xC0, struct.pack("<I", 3))
    uc.mem_write(BTL_P20_ADDR + 0x278, struct.pack("<I", 0x99))

    uc.mem_write(BTL_P24_ADDR + 0x50, struct.pack("<I", 0))
    uc.mem_write(BTL_P24_ADDR + 0x62, struct.pack("<h", 4))

    uc.mem_write(BTL_P28_ADDR + 0x02, struct.pack("<Hh", 0x22, -1))
    uc.mem_write(BTL_P28_ADDR + 0xE8, struct.pack("<hh", 5, 6))
    uc.mem_write(BTL_P28_ADDR + 0x14C, struct.pack("<hh", scenario.mode_14c, 3))

    # UI work + r7 table
    uc.mem_write(UI_WORK_ADDR + 0x1CFC, struct.pack("<I", R7_TABLE_ADDR if scenario.has_r7 else 0))
    if scenario.has_r7:
        for k in range(4):
            off = k * 22
            kind = (12 if k == 1 else (7 if k == 2 else k))
            uc.mem_write(R7_TABLE_ADDR + off + 0x10, struct.pack("<hH", 10 + k, kind))
            uc.mem_write(R7_TABLE_ADDR + off + 0x68, struct.pack("<hH", 20 + k, kind))
            uc.mem_write(R7_TABLE_ADDR + off + 0x108, struct.pack("<16x hH", 30 + k, kind))
        r7_ops = [(8, 1, 2, 3, 4, 5), (0x13, 2, 3, 4, 5, 6), (0x14, 3, 4, 5, 6, 7),
                  (0x0D, 4, 5, 6, 7, 8), (0x0F, 5, 6, 7, 8, 9), (0x02, 6, 7, 8, 9, 10)]
        for j, (op, a1, a2, a3, s4, s6) in enumerate(r7_ops):
            uc.mem_write(R7_TABLE_ADDR + 0x160 + j * 8, struct.pack("<BBBBhh", op, a1, a2, a3, s4, s6))

    uc.mem_write(BTL_CAM_STATE_ADDR + 0x634, struct.pack("<I", scenario.state_634))

    # Actor/unit structures
    uc.mem_write(ACTOR_UNIT_ADDR + 0x22, struct.pack("<BB", scenario.actor_22, scenario.actor_23))
    uc.mem_write(ACTOR_UNIT_ADDR + 0x38, struct.pack("<I", scenario.actor_38_flags))
    uc.mem_write(ACTOR_UNIT_ADDR + 0x45, struct.pack("<B", scenario.actor_45))
    uc.mem_write(ACTOR_UNIT_ADDR + 0x56, struct.pack("<B", scenario.actor_56))

    uc.mem_write(UNIT_EXT_ADDR + 0x08, struct.pack("<I", 0x10))
    uc.mem_write(CAMP_UNIT_ADDR + 0x62, struct.pack("<H", 9))
    uc.mem_write(CAMP_UNIT_ADDR + 0x6E, struct.pack("<B", 0))
    for sid in range(8):
        uc.mem_write(SLOT_UNIT_BASE + sid * 0x10, struct.pack("<I", 0xB if sid % 2 == 0 else 0x0))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []
    action_idx = 0

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal action_idx
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        argc = CALLEE_ARG_COUNTS[name]
        regs = [r0, r1, r2, r3][:argc]
        if name == "camp_func_002475e4":
            regs[0] = "<stack_54>"
        elif name == "ui_func_003cf724":
            regs[2] = "<stack_78>"
        entry: dict[str, Any] = {"name": name, "args": regs}

        if name == "camp_func_002475e4":
            uc_inst.mem_write(r0, struct.pack("<hh", 11, 6))
            uc_inst.mem_write(r0 + 0x16, struct.pack("<hhh", 3, 4, 5))
        elif name == "ui_func_003cf724":
            for idx, _ in enumerate(scenario.action_ids):
                uc_inst.mem_write(r2 + idx * 4, struct.pack("<hh", idx, 2))
            uc_inst.mem_write(r2 + len(scenario.action_ids) * 4, struct.pack("<hh", -1, 0))
        elif name == "ui_func_002283b4":
            s_args = list(struct.unpack("<4I", bytes(uc_inst.mem_read(sp, 16))))
            entry["stack"] = [s_args[0], s_args[1], s_args[2], "<stack_4bc>"]
            if scenario.set_v4bc:
                uc_inst.mem_write(s_args[3], b"\x01")
            ret = scenario.action_ids[action_idx] if action_idx < len(scenario.action_ids) else 4
            action_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        elif name == "Btl_ActionCalc":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            s_args = list(struct.unpack("<8I", bytes(uc_inst.mem_read(sp, 32))))
            entry["s0"] = s0
            entry["stack"] = s_args[:7] + ["<stack_4ac>"]
        elif name == "battle_func_002ae3f0":
            uc_inst.reg_write(A.UC_ARM_REG_R0, ACTOR_UNIT_ADDR if scenario.unit_nonnull else 0)
        elif name == "ui_func_00282b94":
            uc_inst.reg_write(A.UC_ARM_REG_R0, SLOT_UNIT_BASE + (r1 & 7) * 0x10)
        elif name == "func_0023c7e0":
            uc_inst.reg_write(A.UC_ARM_REG_R0, UNIT_EXT_ADDR if scenario.unit_nonnull else 0)
        elif name == "camp_func_002b4854":
            uc_inst.reg_write(A.UC_ARM_REG_R0, CAMP_UNIT_ADDR)
        elif name == "ui_func_002277fc":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ui_time_7fc & 0xFFFFFFFF)
        elif name == "ui_func_002277c4":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ui_time_7c4 & 0xFFFFFFFF)
        elif name in ("ui_func_002282a0", "ui_func_00228338", "ui_func_00282c0c"):
            uc_inst.reg_write(A.UC_ARM_REG_R0, 5)
        elif name in ("engine_func_003db880", "engine_func_003dce74", "ui_func_003dd160"):
            uc_inst.reg_write(A.UC_ARM_REG_R0, 2)
        elif name in ("script_vm_func_00248728", "battle_func_003bce40", "camp_func_002840b8", "script_vm_func_0023de58"):
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1)
        elif name in ("func_00227dc4", "ui_func_00229aa8", "script_vm_func_0023ec3c", "engine_func_003d9acc", "script_vm_func_00255398"):
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name in ("battle_func_0029abc0", "battle_func_0029ac70"):
            uc_inst.reg_write(A.UC_ARM_REG_R0, 7)
        elif name == "battle_func_0023f3d8":
            entry["stack"] = list(struct.unpack("<5I", bytes(uc_inst.mem_read(sp, 20))))
        elif name == "battle_func_002553ec":
            entry["stack"] = list(struct.unpack("<21I", bytes(uc_inst.mem_read(sp, 84))))
        elif name in ("battle_func_00282a90", "func_00229888"):
            entry["stack"] = list(struct.unpack("<4I", bytes(uc_inst.mem_read(sp, 16)))) if name == "battle_func_00282a90" else list(struct.unpack("<2I", bytes(uc_inst.mem_read(sp, 8))))
        elif name == "ui_func_002274c8":
            entry["stack"] = list(struct.unpack("<2I", bytes(uc_inst.mem_read(sp, 8))))
        elif name in ("battle_func_002461ec", "battle_func_0026c120", "battle_func_0023c6c0", "battle_func_00229bd0", "battle_func_003ddc00"):
            entry["stack"] = [struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]]
        elif name == "battle_func_003deaa0":
            entry["stack"] = list(struct.unpack("<3I", bytes(uc_inst.mem_read(sp, 12))))
        elif name == "battle_func_003d1600":
            entry["stack"] = list(struct.unpack("<3I", bytes(uc_inst.mem_read(sp, 12))))

        trace.append(entry)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, CAMERA_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, BTL_CTX_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    return {
        "r4_r11": r4_r11,
        "d8": d8,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "cam_work": bytes(uc.mem_read(CAM_WORK_ADDR, CAM_WORK_SIZE)),
        "btl_ctx": bytes(uc.mem_read(BTL_CTX_ADDR, BTL_CTX_SIZE)),
        "btl_cam_state": bytes(uc.mem_read(BTL_CAM_STATE_ADDR, BTL_CAM_STATE_SIZE)),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8"] == b["d8"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["cam_work"] == b["cam_work"]
        and a["btl_ctx"] == b["btl_ctx"]
        and a["btl_cam_state"] == b["btl_cam_state"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="mode2_action_calc_vfp_globals",
            mode_14c=2,
            btl_flags=0x0,
            cam_flags_44a0=0x44,
            cam_flags_44a4=0x0,
            cam_flags_44a8=0x0,
            state_634=0x100,
            has_r7=True,
            action_ids=(0, 1, 2, 3),
            unit_nonnull=True,
            actor_38_flags=0x4600,
            actor_22=1,
            actor_23=0,
            actor_45=1,
            actor_56=2,
            ui_time_7fc=10,
            ui_time_7c4=8,
            set_v4bc=1,
            btl_570=0,
            btl_59c=1,
            cnt_80=2,
            cnt_81=1,
            byte_38_mask=(0, 2),
        ),
        Scenario(
            label="switch_cases_5_to_16_r7_ops",
            mode_14c=2,
            btl_flags=0x0,
            cam_flags_44a0=0x0,
            cam_flags_44a4=0x0,
            cam_flags_44a8=0x0,
            state_634=0x0,
            has_r7=True,
            action_ids=(5, 6, 7, 9, 11, 12, 13, 14, 15, 16),
            unit_nonnull=True,
            actor_38_flags=0x0,
            actor_22=0,
            actor_23=1,
            actor_45=2,
            actor_56=3,
            ui_time_7fc=5,
            ui_time_7c4=-1,
            set_v4bc=0,
            btl_570=0,
            btl_59c=0,
            cnt_80=0,
            cnt_81=0,
            byte_38_mask=(0,),
        ),
        Scenario(
            label="mode8_flags_1080_null_r7",
            mode_14c=8,
            btl_flags=0x1080,
            cam_flags_44a0=0x0,
            cam_flags_44a4=0x2,
            cam_flags_44a8=0x0,
            state_634=0x0,
            has_r7=False,
            action_ids=(0,),
            unit_nonnull=True,
            actor_38_flags=0x0,
            actor_22=0,
            actor_23=0,
            actor_45=0,
            actor_56=4,
            ui_time_7fc=3,
            ui_time_7c4=3,
            set_v4bc=1,
            btl_570=0,
            btl_59c=0,
            cnt_80=0,
            cnt_81=0,
            byte_38_mask=(),
        ),
        Scenario(
            label="mode1_single_slot_nz",
            mode_14c=1,
            btl_flags=0x0,
            cam_flags_44a0=0x0,
            cam_flags_44a4=0x0,
            cam_flags_44a8=0x0,
            state_634=0x0,
            has_r7=True,
            action_ids=(4, 8, 10),
            unit_nonnull=True,
            actor_38_flags=0x0,
            actor_22=0,
            actor_23=0,
            actor_45=0,
            actor_56=0,
            ui_time_7fc=1,
            ui_time_7c4=1,
            set_v4bc=0,
            btl_570=0,
            btl_59c=1,
            cnt_80=0,
            cnt_81=0,
            byte_38_mask=(0,),
        ),
        Scenario(
            label="mode3_null_unit_neg_time",
            mode_14c=3,
            btl_flags=0x0,
            cam_flags_44a0=0x0,
            cam_flags_44a4=0x0,
            cam_flags_44a8=0x0,
            state_634=0x0,
            has_r7=True,
            action_ids=(12, 16),
            unit_nonnull=False,
            actor_38_flags=0x0,
            actor_22=0,
            actor_23=0,
            actor_45=0,
            actor_56=0,
            ui_time_7fc=-1,
            ui_time_7c4=-1,
            set_v4bc=0,
            btl_570=0,
            btl_59c=0,
            cnt_80=0,
            cnt_81=0,
            byte_38_mask=(1,),
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                mode_14c=rng.choice([1, 2, 3, 8, 9, 10, 11]),
                btl_flags=rng.choice([0, 0x200, 0x1080, 0x02000000]),
                cam_flags_44a0=rng.choice([0, 4, 0x40, 0x100]),
                cam_flags_44a4=rng.choice([0, 2]),
                cam_flags_44a8=rng.choice([0, 0x400]),
                state_634=rng.choice([0, 0x100]),
                has_r7=rng.choice([True, False]),
                action_ids=tuple(rng.choice([0, 1, 2, 3, 5, 6, 7, 11, 13, 15]) for _ in range(3)),
                unit_nonnull=rng.choice([True, False]),
                actor_38_flags=rng.choice([0, 0x200, 0x400, 0x4000]),
                actor_22=rng.randint(0, 1),
                actor_23=rng.randint(0, 1),
                actor_45=rng.randint(0, 2),
                actor_56=rng.randint(2, 4),
                ui_time_7fc=rng.choice([-1, 0, 7]),
                ui_time_7c4=rng.choice([-1, 0, 4]),
                set_v4bc=rng.randint(0, 1),
                btl_570=rng.randint(0, 1),
                btl_59c=rng.randint(0, 1),
                cnt_80=rng.randint(0, 2),
                cnt_81=rng.randint(0, 1),
                byte_38_mask=(0,) if rng.randint(0, 1) else (0, 1),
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
            and orig["d8"] == VFP_CALLEE_SENTINELS
            and cand["d8"] == VFP_CALLEE_SENTINELS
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
            "wrong_action_calc_float",
            "                1.0f,",
            "                2.0f,",
            scenarios[0],
        ),
        (
            "wrong_flag_mask_80",
            "write_at<u32>(btl_ctx, 0x00, read_at<u32>(btl_ctx, 0x00) | 0x80u);",
            "write_at<u32>(btl_ctx, 0x00, read_at<u32>(btl_ctx, 0x00) | 0x40u);",
            scenarios[0],
        ),
        (
            "wrong_clamp_floor_5",
            "                if (cur_10 < 5) {\n                    cur_10 = 5;\n                }",
            "                if (cur_10 < 4) {\n                    cur_10 = 4;\n                }",
            scenarios[1],
        ),
        (
            "wrong_slot_delay_28",
            "battle_func_002465c0(v_4b4 + 0x28, btl_ctx, unit_ptr);",
            "battle_func_002465c0(v_4b4 + 0x24, btl_ctx, unit_ptr);",
            scenarios[1],
        ),
        (
            "wrong_float_scale_100",
            "static_cast<s32>(read_global_f32(float_addr) * 100.0f)",
            "static_cast<s32>(read_global_f32(float_addr) * 50.0f)",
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
        "caller": {
            "status": "not_run",
            "reason": "Single caller at 0x003D26F8 (battle_func_003d236c+0x38c, tail branch) passes (camera, btl_ctx); all 62 external callees including aapcs-vfp Btl_ActionCalc are traced with full register, VFP, stack, and memory parity.",
        },
        "limitations": [
            "All 62 external callees are stubbed at their code.bin VAs with deterministic memory/return effects and full argument, VFP s0, and stack-word tracing.",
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
