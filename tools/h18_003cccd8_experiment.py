#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003CCCD8 (Btl_ActionCalc)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
from dataclasses import dataclass, replace
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003cccd8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003cccd8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x003CCCD8
FUNC_END = 0x003CF0C0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 9192 bytes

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
ACTION_ADDR = DATA_ADDR + 0x00000
ACT_WORK_ADDR = DATA_ADDR + 0x01000
ACT_WORK_SIZE = 0x05000
ARR_1E98_ADDR = DATA_ADDR + 0x08000
ARR_1FC0_ADDR = DATA_ADDR + 0x10000

BTL_CTX_ADDR = DATA_ADDR + 0x20000
BTL_CTX_SIZE = 0x01000
BTL_P20_ADDR = DATA_ADDR + 0x22000
BTL_P28_ADDR = DATA_ADDR + 0x24000

UI_WORK_ADDR = DATA_ADDR + 0x28000
G_5D48_ADDR = DATA_ADDR + 0x29000
A3_OBJ_ADDR = DATA_ADDR + 0x2A000
OBJ_2840B8_ADDR = DATA_ADDR + 0x2B000
OBJ_23C7E0_ADDR = DATA_ADDR + 0x2C000
OBJ_249B0C_ADDR = DATA_ADDR + 0x2D000
OBJ_228060_ADDR = DATA_ADDR + 0x2E000
VM_TBL_ADDR = DATA_ADDR + 0x30000
UNIT_FLAGS_BASE = DATA_ADDR + 0x34000
OUT_S7_ADDR = DATA_ADDR + 0x38000

G_UI_WORK_PTR = 0x00435D18
G_00435D48_PTR = 0x00435D48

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x99AABBCCDDEEFF00]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

ARM_CALLEE_NAMES = {
    0x00227DC4: "func_00227dc4",
    0x00227DF4: "ui_func_00227df4",
    0x00227EAC: "ui_func_00227eac",
    0x00227F04: "ui_func_00227f04",
    0x00227F50: "engine_func_00227f50",
    0x00227FE0: "engine_func_00227fe0",
    0x00228060: "engine_func_00228060",
    0x00228140: "ui_func_00228140",
    0x00228244: "ui_func_00228244",
    0x002282A0: "ui_func_002282a0",
    0x00228338: "ui_func_00228338",
    0x002283B4: "ui_func_002283b4",
    0x0022899C: "ui_func_0022899c",
    0x00228AC4: "script_vm_func_00228ac4",
    0x00228B14: "func_00228b14",
    0x00228B30: "ui_func_00228b30",
    0x00229888: "func_00229888",
    0x00229AA8: "ui_func_00229aa8",
    0x00229BD0: "battle_func_00229bd0",
    0x0022AA5C: "ui_func_0022aa5c",
    0x0023C22C: "func_0023c22c",
    0x0023C2B0: "func_0023c2b0",
    0x0023C794: "script_vm_func_0023c794",
    0x0023C7E0: "func_0023c7e0",
    0x0023DE18: "script_vm_func_0023de18",
    0x0023DE58: "script_vm_func_0023de58",
    0x00240660: "battle_func_00240660",
    0x00245E2C: "script_vm_func_00245e2c",
    0x002461EC: "battle_func_002461ec",
    0x002475E4: "camp_func_002475e4",
    0x00249B0C: "battle_func_00249b0c",
    0x00250800: "battle_func_00250800",
    0x00255318: "script_vm_func_00255318",
    0x00255398: "script_vm_func_00255398",
    0x002553EC: "battle_func_002553ec",
    0x0027E1A0: "battle_func_0027e1a0",
    0x0027E658: "battle_func_0027e658",
    0x0027EB98: "script_vm_func_0027eb98",
    0x00282B94: "ui_func_00282b94",
    0x00282C0C: "ui_func_00282c0c",
    0x002840B8: "camp_func_002840b8",
    0x002934D4: "battle_func_002934d4",
    0x002AE3F0: "battle_func_002ae3f0",
    0x003BCE98: "ui_func_003bce98",
    0x003BCFC8: "func_003bcfc8",
    0x003BD34C: "ui_func_003bd34c",
    0x003BD400: "ui_func_003bd400",
    0x003BD508: "ui_func_003bd508",
    0x003BDCD8: "camp_func_003bdcd8",
    0x003BE55C: "ui_func_003be55c",
    0x003BEAF0: "ui_func_003beaf0",
    0x003BED80: "ui_func_003bed80",
    0x003C85DC: "script_vm_func_003c85dc",
    0x003D0CF4: "ui_func_003d0cf4",
    0x003DCCFC: "ui_func_003dccfc",
    0x003DDC80: "battle_func_003ddc80",
}

VFP_ARG_CALLEES = {
    "func_00228b14",
    "ui_func_00228b30",
    "ui_func_003bce98",
    "func_003bcfc8",
    "ui_func_003bd508",
    "camp_func_003bdcd8",
    "ui_func_003be55c",
}

CALLEE_ARG_COUNTS = {
    "func_00227dc4": 2,
    "ui_func_00227df4": 4,
    "ui_func_00227eac": 1,
    "ui_func_00227f04": 2,
    "engine_func_00227f50": 1,
    "engine_func_00227fe0": 1,
    "engine_func_00228060": 2,
    "ui_func_00228140": 1,
    "ui_func_00228244": 1,
    "ui_func_002282a0": 2,
    "ui_func_00228338": 1,
    "ui_func_002283b4": 4,
    "ui_func_0022899c": 3,
    "script_vm_func_00228ac4": 3,
    "func_00228b14": 2,
    "ui_func_00228b30": 4,
    "func_00229888": 4,
    "ui_func_00229aa8": 3,
    "battle_func_00229bd0": 4,
    "ui_func_0022aa5c": 3,
    "func_0023c22c": 4,
    "func_0023c2b0": 4,
    "script_vm_func_0023c794": 3,
    "func_0023c7e0": 1,
    "script_vm_func_0023de18": 0,
    "script_vm_func_0023de58": 1,
    "battle_func_00240660": 4,
    "script_vm_func_00245e2c": 1,
    "battle_func_002461ec": 4,
    "camp_func_002475e4": 3,
    "battle_func_00249b0c": 1,
    "battle_func_00250800": 4,
    "script_vm_func_00255318": 4,
    "script_vm_func_00255398": 2,
    "battle_func_002553ec": 4,
    "battle_func_0027e1a0": 4,
    "battle_func_0027e658": 3,
    "script_vm_func_0027eb98": 1,
    "ui_func_00282b94": 2,
    "ui_func_00282c0c": 1,
    "camp_func_002840b8": 1,
    "battle_func_002934d4": 1,
    "battle_func_002ae3f0": 1,
    "ui_func_003bce98": 4,
    "func_003bcfc8": 1,
    "ui_func_003bd34c": 1,
    "ui_func_003bd400": 2,
    "ui_func_003bd508": 4,
    "camp_func_003bdcd8": 4,
    "ui_func_003be55c": 4,
    "ui_func_003beaf0": 2,
    "ui_func_003bed80": 2,
    "script_vm_func_003c85dc": 0,
    "ui_func_003d0cf4": 4,
    "ui_func_003dccfc": 1,
    "battle_func_003ddc80": 4,
}

STACK_ARG_COUNTS = {
    "ui_func_00227df4": 1,
    "ui_func_002283b4": 4,
    "ui_func_00228b30": 2,
    "func_00229888": 2,
    "battle_func_00229bd0": 1,
    "func_0023c2b0": 1,
    "battle_func_00240660": 1,
    "battle_func_002461ec": 1,
    "battle_func_00250800": 3,
    "battle_func_002553ec": 21,
    "battle_func_0027e1a0": 9,
    "ui_func_003bce98": 1,
    "ui_func_003bd508": 2,
    "camp_func_003bdcd8": 4,
    "ui_func_003be55c": 3,
    "battle_func_003ddc80": 2,
}


@dataclass(frozen=True)
class Scenario:
    label: str
    mode: int
    a3: int
    s0_f: float
    arg_s0: int
    arg_s1: int
    arg_s2: int
    arg_s3: int
    arg_s4: int
    arg_s5: int
    arg_s6: int
    btl_flags: int
    btl_30: int
    btl_594: int
    btl_598: int
    act_44a0: int
    act_44a8: int
    act_44ac: int
    act_48b8: int
    act_4a50: int
    slot_d0: int
    slot_d4: int
    unit_flags: int
    unit_1c6: int
    u_282b94_flags: int
    hit_res_ret: int
    v104_ret: int
    v9c_ret: int
    hp_dmg_ret: int
    hp_heal_ret: int
    mp_dmg_ret: int
    mp_heal_ret: int
    drain_hp_f: float
    drain_mp_f: float
    ui_228338_ret: int
    ui_228140_ret: int
    ui_229aa8_ret: int
    btl_2934d4_ret: int
    vm_255398_ret: int
    a3_obj_nonnull: bool
    a3_23: int
    a3_28: int
    a3_32: int
    a3_33: int
    a3_34: int
    a3_35: int
    a3_44: int
    ret_2283b4: int
    sk_2: int
    sk_4: int
    obj_23c7e0_flags: int
    obj_2840b8_2d: int
    btl_27e658_ret: int
    init_s7: int = 0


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
    source: Path = SOURCE, symbol: str = "Btl_ActionCalc"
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

    # Globals
    uc.mem_write(G_UI_WORK_PTR, struct.pack("<I", UI_WORK_ADDR))
    uc.mem_write(G_00435D48_PTR, struct.pack("<I", G_5D48_ADDR))

    # Action + ActWork
    uc.mem_write(ACTION_ADDR, struct.pack("<I", ACT_WORK_ADDR))
    uc.mem_write(ACT_WORK_ADDR + 0xB8, struct.pack("<I", 1))
    uc.mem_write(ACT_WORK_ADDR + 0x1E98, struct.pack("<I", ARR_1E98_ADDR))
    uc.mem_write(ACT_WORK_ADDR + 0x1FC0, struct.pack("<I", ARR_1FC0_ADDR))
    uc.mem_write(ACT_WORK_ADDR + 0x44A0, struct.pack("<I", scenario.act_44a0))
    uc.mem_write(ACT_WORK_ADDR + 0x44A8, struct.pack("<I", scenario.act_44a8))
    uc.mem_write(ACT_WORK_ADDR + 0x44AC, struct.pack("<I", scenario.act_44ac))
    uc.mem_write(ACT_WORK_ADDR + 0x48B8, struct.pack("<I", scenario.act_48b8))
    uc.mem_write(ACT_WORK_ADDR + 0x4A50, struct.pack("<i", scenario.act_4a50))

    # Populate ARR_1E98 entries (every target 0..108)
    for idx in range(110):
        base_1e98 = ARR_1E98_ADDR + idx * 0x114
        unit_idx = idx % 8
        uc.mem_write(base_1e98 + 0x50, struct.pack("<I", 0x400 if (idx % 2 == 0) else 0))
        uc.mem_write(base_1e98 + 0x5C, struct.pack("<i", 20 + idx))
        uc.mem_write(base_1e98 + 0x60, struct.pack("<h", unit_idx))
        uc.mem_write(base_1e98 + 0x62, struct.pack("<h", unit_idx))

    # Populate ARR_1FC0 unit entries (stride 0x288)
    for u_idx in range(16):
        base_1fc0 = ARR_1FC0_ADDR + u_idx * 0x288
        uc.mem_write(base_1fc0 + 0x00, struct.pack("<I", scenario.unit_flags))
        uc.mem_write(base_1fc0 + 0xC8, struct.pack("<i", 0))
        uc.mem_write(base_1fc0 + 0x1B6, struct.pack("<h", 10 + u_idx))
        uc.mem_write(base_1fc0 + 0x1C6, struct.pack("<H", scenario.unit_1c6))

    # BtlCtx
    uc.mem_write(BTL_CTX_ADDR + 0x00, struct.pack("<I", scenario.btl_flags))
    uc.mem_write(BTL_CTX_ADDR + 0x10, struct.pack("<i", 1))
    uc.mem_write(BTL_CTX_ADDR + 0x1C, struct.pack("<i", 50))
    uc.mem_write(BTL_CTX_ADDR + 0x20, struct.pack("<I", BTL_P20_ADDR))
    uc.mem_write(BTL_CTX_ADDR + 0x28, struct.pack("<I", BTL_P28_ADDR))
    uc.mem_write(BTL_CTX_ADDR + 0x30, struct.pack("<I", scenario.btl_30))
    uc.mem_write(BTL_CTX_ADDR + 0x580, struct.pack("<i", 7))
    uc.mem_write(BTL_CTX_ADDR + 0x584, struct.pack("<I", 0x12345678))
    uc.mem_write(BTL_CTX_ADDR + 0x588, struct.pack("<i", 10))
    uc.mem_write(BTL_CTX_ADDR + 0x58C, struct.pack("<i", 20))
    uc.mem_write(BTL_CTX_ADDR + 0x594, struct.pack("<i", scenario.btl_594))
    uc.mem_write(BTL_CTX_ADDR + 0x598, struct.pack("<I", scenario.btl_598))
    uc.mem_write(BTL_P28_ADDR + 0x14C, struct.pack("<h", 42))

    # Btl slots 0..108 (stride 10)
    for idx in range(110):
        slot = BTL_CTX_ADDR + 0x900 + idx * 10
        uc.mem_write(slot + 0xD0, struct.pack("<H", scenario.slot_d0))
        uc.mem_write(slot + 0xD4, struct.pack("<H", scenario.slot_d4))

    # Objects returned by callees
    uc.mem_write(A3_OBJ_ADDR + 0x23, struct.pack("<B", scenario.a3_23))
    uc.mem_write(A3_OBJ_ADDR + 0x28, struct.pack("<I", scenario.a3_28))
    uc.mem_write(A3_OBJ_ADDR + 0x32, struct.pack("<b", scenario.a3_32))
    uc.mem_write(A3_OBJ_ADDR + 0x33, struct.pack("<b", scenario.a3_33))
    uc.mem_write(A3_OBJ_ADDR + 0x34, struct.pack("<b", scenario.a3_34))
    uc.mem_write(A3_OBJ_ADDR + 0x35, struct.pack("<B", scenario.a3_35))
    uc.mem_write(A3_OBJ_ADDR + 0x44, struct.pack("<B", scenario.a3_44))

    uc.mem_write(OBJ_2840B8_ADDR + 0x2D, struct.pack("<B", scenario.obj_2840b8_2d))
    uc.mem_write(OBJ_23C7E0_ADDR + 0x08, struct.pack("<I", scenario.obj_23c7e0_flags))
    uc.mem_write(OBJ_249B0C_ADDR + 0x08, struct.pack("<h", 1))
    uc.mem_write(OBJ_249B0C_ADDR + 0x1B6, struct.pack("<h", 77))
    uc.mem_write(OBJ_228060_ADDR + 0x12, struct.pack("<H", 4))

    for idx in range(0x85):
        uc.mem_write(VM_TBL_ADDR + 0x5A8 + idx * 8, struct.pack("<ii", -1, 0))
    # One pre-existing tag=3 entry for cur_target
    uc.mem_write(VM_TBL_ADDR + 0x5A8 + 2 * 8, struct.pack("<ii", scenario.arg_s3, 3))

    for u_idx in range(110):
        u_ptr = UNIT_FLAGS_BASE + u_idx * 0x200
        uc.mem_write(u_ptr + 0x00, struct.pack("<I", scenario.u_282b94_flags))
        uc.mem_write(u_ptr + 0x1C6, struct.pack("<H", scenario.unit_1c6))

    uc.mem_write(OUT_S7_ADDR, struct.pack("<i", scenario.init_s7))

    # Place BX LR stubs at every external callee VA
    for va in ARM_CALLEE_NAMES:
        uc.mem_write(va, BX_LR_ARM)

    trace: list[dict[str, Any]] = []
    call_counts: dict[str, int] = {}

    def hook_code(emu: unicorn.Uc, address: int, _size: int, _user: Any) -> None:
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        idx = call_counts.get(name, 0)
        call_counts[name] = idx + 1

        n_reg = CALLEE_ARG_COUNTS[name]
        regs = [
            emu.reg_read(reg)
            for reg in (A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3)[:n_reg]
        ]
        r0 = emu.reg_read(A.UC_ARM_REG_R0)
        r1 = emu.reg_read(A.UC_ARM_REG_R1)
        sp = emu.reg_read(A.UC_ARM_REG_SP)
        n_stack = STACK_ARG_COUNTS.get(name, 0)
        stack_words = [
            struct.unpack("<I", emu.mem_read(sp + i * 4, 4))[0] for i in range(n_stack)
        ]
        s0_bits = (emu.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF) if name in VFP_ARG_CALLEES else None

        trace_regs = list(regs)
        trace_stack = list(stack_words)
        if name == "camp_func_002475e4" and STACK_ADDR <= trace_regs[0] < STACK_ADDR + STACK_SIZE:
            trace_regs[0] = STACK_ADDR
        if name == "ui_func_002283b4" and STACK_ADDR <= trace_stack[3] < STACK_ADDR + STACK_SIZE:
            trace_stack[3] = STACK_ADDR

        trace.append(
            {
                "name": name,
                "args": trace_regs,
                "s0": s0_bits,
                "stack": trace_stack,
            }
        )

        # Deterministic stub behavior
        if name == "battle_func_002ae3f0":
            emu.reg_write(A.UC_ARM_REG_R0, A3_OBJ_ADDR if scenario.a3_obj_nonnull else 0)
        elif name == "ui_func_003bd400":
            emu.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", 1.5))[0])
        elif name == "ui_func_003bd508":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.v104_ret & 0xFFFFFFFF)
        elif name == "ui_func_003bce98":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.v9c_ret & 0xFFFFFFFF)
        elif name == "ui_func_00228b30":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.hit_res_ret & 0xFFFFFFFF)
        elif name == "func_00228b14":
            s0_f = struct.unpack("<f", struct.pack("<I", s0_bits or 0))[0]
            out_f = s0_f * (0.5 if r1 != 0 else 2.0)
            emu.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", out_f))[0])
        elif name == "func_003bcfc8":
            s0_f = struct.unpack("<f", struct.pack("<I", s0_bits or 0))[0]
            out_f = s0_f * 1.25
            emu.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", out_f))[0])
        elif name == "camp_func_002840b8":
            emu.reg_write(A.UC_ARM_REG_R0, OBJ_2840B8_ADDR)
        elif name == "func_0023c7e0":
            emu.reg_write(A.UC_ARM_REG_R0, OBJ_23C7E0_ADDR)
        elif name == "ui_func_00282b94":
            u_idx = min(max(r1, 0), 109)
            emu.reg_write(A.UC_ARM_REG_R0, UNIT_FLAGS_BASE + u_idx * 0x200)
        elif name == "ui_func_0022899c":
            emu.reg_write(A.UC_ARM_REG_R0, 1)
        elif name == "ui_func_002283b4":
            out_ptr = stack_words[3]
            emu.mem_write(out_ptr, b"\x07")
            emu.reg_write(A.UC_ARM_REG_R0, scenario.ret_2283b4 & 0xFFFFFFFF)
        elif name == "ui_func_00228338":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.ui_228338_ret & 0xFFFFFFFF)
        elif name == "ui_func_00282c0c":
            emu.reg_write(A.UC_ARM_REG_R0, 15)
        elif name == "camp_func_002475e4":
            emu.mem_write(r0 + 2, struct.pack("<Hh", scenario.sk_2, scenario.sk_4))
        elif name == "camp_func_003bdcd8":
            ret = scenario.hp_dmg_ret if r0 != 0 else scenario.hp_heal_ret
            emu.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        elif name == "ui_func_003be55c":
            ret = scenario.mp_dmg_ret if r0 != 0 else scenario.mp_heal_ret
            emu.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        elif name == "script_vm_func_00255398":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.vm_255398_ret & 0xFFFFFFFF)
        elif name == "ui_func_002282a0":
            emu.reg_write(A.UC_ARM_REG_R0, 100 + r1 * 10)
        elif name == "battle_func_002934d4":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.btl_2934d4_ret & 0xFFFFFFFF)
        elif name == "ui_func_00228244":
            emu.reg_write(A.UC_ARM_REG_R0, 200)
        elif name == "ui_func_00228140":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.ui_228140_ret & 0xFFFFFFFF)
        elif name == "ui_func_003beaf0":
            emu.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", scenario.drain_hp_f))[0])
        elif name == "ui_func_003bed80":
            emu.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", scenario.drain_mp_f))[0])
        elif name == "ui_func_00229aa8":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.ui_229aa8_ret & 0xFFFFFFFF)
        elif name == "engine_func_00228060":
            emu.reg_write(A.UC_ARM_REG_R0, OBJ_228060_ADDR)
        elif name == "ui_func_003dccfc":
            emu.reg_write(A.UC_ARM_REG_R0, 30)
        elif name == "engine_func_00227fe0":
            emu.reg_write(A.UC_ARM_REG_R0, 40)
        elif name == "engine_func_00227f50":
            emu.reg_write(A.UC_ARM_REG_R0, 50)
        elif name == "ui_func_00227f04":
            emu.reg_write(A.UC_ARM_REG_R0, 60 + r1 * 5)
        elif name == "script_vm_func_0027eb98":
            emu.reg_write(A.UC_ARM_REG_R0, VM_TBL_ADDR)
        elif name == "script_vm_func_003c85dc":
            emu.reg_write(A.UC_ARM_REG_R0, 25)
        elif name == "battle_func_00249b0c":
            emu.reg_write(A.UC_ARM_REG_R0, OBJ_249B0C_ADDR)
        elif name == "script_vm_func_0023de58":
            emu.reg_write(A.UC_ARM_REG_R0, 1)
        elif name == "script_vm_func_00245e2c":
            emu.reg_write(A.UC_ARM_REG_R0, 2)
        elif name == "script_vm_func_0023de18":
            emu.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "ui_func_003bd34c":
            emu.reg_write(A.UC_ARM_REG_R0, 99)
        elif name == "battle_func_0027e658":
            emu.reg_write(A.UC_ARM_REG_R0, scenario.btl_27e658_ret & 0xFFFFFFFF)
        elif name == "func_00227dc4":
            emu.reg_write(A.UC_ARM_REG_R0, 0 if r0 < 5 else 1)

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code, begin=CODE_BASE, end=CODE_BASE + len(image))

    # Enable VFPv2
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)

    # Set registers and stack for aapcs-vfp call
    uc.reg_write(A.UC_ARM_REG_R0, ACTION_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, BTL_CTX_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.mode & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, scenario.a3 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", scenario.s0_f))[0])

    stack_args = [
        scenario.arg_s0 & 0xFFFFFFFF,
        scenario.arg_s1 & 0xFFFFFFFF,
        scenario.arg_s2 & 0xFFFFFFFF,
        scenario.arg_s3 & 0xFFFFFFFF,
        scenario.arg_s4 & 0xFFFFFFFF,
        scenario.arg_s5 & 0xFFFFFFFF,
        scenario.arg_s6 & 0xFFFFFFFF,
        OUT_S7_ADDR,
    ]
    uc.mem_write(SP_INIT, struct.pack("<8I", *stack_args))

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=500000)

    return {
        "r0": struct.unpack("<i", struct.pack("<I", uc.reg_read(A.UC_ARM_REG_R0)))[0],
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "d8_d9": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
        "trace": trace,
        "act_work": bytes(uc.mem_read(ACT_WORK_ADDR, ACT_WORK_SIZE)),
        "arr_1fc0": bytes(uc.mem_read(ARR_1FC0_ADDR, 16 * 0x288)),
        "btl_ctx": bytes(uc.mem_read(BTL_CTX_ADDR, BTL_CTX_SIZE)),
        "vm_tbl": bytes(uc.mem_read(VM_TBL_ADDR, 0x5A8 + 0x85 * 8)),
        "unit_flags": bytes(uc.mem_read(UNIT_FLAGS_BASE, 10 * 0x200)),
        "out_s7": struct.unpack("<i", uc.mem_read(OUT_S7_ADDR, 4))[0],
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["trace"] == b["trace"]
        and a["act_work"] == b["act_work"]
        and a["arr_1fc0"] == b["arr_1fc0"]
        and a["btl_ctx"] == b["btl_ctx"]
        and a["vm_tbl"] == b["vm_tbl"]
        and a["unit_flags"] == b["unit_flags"]
        and a["out_s7"] == b["out_s7"]
    )


def first_diff(a: dict[str, Any], b: dict[str, Any]) -> str:
    if a["r0"] != b["r0"]:
        return f"r0: orig={a['r0']} cand={b['r0']}"
    if a["out_s7"] != b["out_s7"]:
        return f"out_s7: orig={a['out_s7']} cand={b['out_s7']}"
    if a["trace"] != b["trace"]:
        for idx, (ta, tb) in enumerate(zip(a["trace"], b["trace"])):
            if ta != tb:
                return f"trace[{idx}]: orig={ta} cand={tb}"
        return f"trace len: orig={len(a['trace'])} cand={len(b['trace'])}"
    for key in ("act_work", "arr_1fc0", "btl_ctx", "vm_tbl", "unit_flags"):
        if a[key] != b[key]:
            return f"mem mismatch in {key}"
    return "unknown"


def build_scenarios(seed: int, cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="mode0_multi_hit_drain_counter",
            mode=0,
            a3=12,
            s0_f=1.0,
            arg_s0=1,
            arg_s1=2,
            arg_s2=3,
            arg_s3=2,
            arg_s4=2,
            arg_s5=10,
            arg_s6=1,
            btl_flags=0x100,
            btl_30=4,
            btl_594=11,
            btl_598=1,
            act_44a0=0,
            act_44a8=0,
            act_44ac=1,
            act_48b8=1,
            act_4a50=0,
            slot_d0=15,
            slot_d4=120,
            unit_flags=0,
            unit_1c6=0,
            u_282b94_flags=2,
            hit_res_ret=1,
            v104_ret=3,
            v9c_ret=5,
            hp_dmg_ret=40,
            hp_heal_ret=20,
            mp_dmg_ret=0,
            mp_heal_ret=5,
            drain_hp_f=0.5,
            drain_mp_f=0.25,
            ui_228338_ret=10,
            ui_228140_ret=50,
            ui_229aa8_ret=0,
            btl_2934d4_ret=0,
            vm_255398_ret=0,
            a3_obj_nonnull=True,
            a3_23=1,
            a3_28=0,
            a3_32=1,
            a3_33=-1,
            a3_34=0,
            a3_35=2,
            a3_44=1,
            ret_2283b4=0,
            sk_2=3,
            sk_4=0,
            obj_23c7e0_flags=0x6,
            obj_2840b8_2d=50,
            btl_27e658_ret=1,
        ),
        Scenario(
            label="mode1_r5_kill_and_vm",
            mode=1,
            a3=15,
            s0_f=1.25,
            arg_s0=2,
            arg_s1=3,
            arg_s2=4,
            arg_s3=3,
            arg_s4=2,
            arg_s5=5,
            arg_s6=2,
            btl_flags=0,
            btl_30=0,
            btl_594=7,
            btl_598=0,
            act_44a0=0,
            act_44a8=0,
            act_44ac=0,
            act_48b8=0,
            act_4a50=0,
            slot_d0=2,
            slot_d4=80,
            unit_flags=0x10,
            unit_1c6=0,
            u_282b94_flags=0x80000000,
            hit_res_ret=1,
            v104_ret=2,
            v9c_ret=0,
            hp_dmg_ret=30,
            hp_heal_ret=-1,
            mp_dmg_ret=10,
            mp_heal_ret=-1,
            drain_hp_f=0.0,
            drain_mp_f=0.0,
            ui_228338_ret=25,
            ui_228140_ret=60,
            ui_229aa8_ret=0,
            btl_2934d4_ret=0,
            vm_255398_ret=0,
            a3_obj_nonnull=True,
            a3_23=0,
            a3_28=(6 << 12),
            a3_32=0,
            a3_33=0,
            a3_34=0,
            a3_35=0,
            a3_44=0,
            ret_2283b4=2,
            sk_2=6,
            sk_4=1,
            obj_23c7e0_flags=0,
            obj_2840b8_2d=0,
            btl_27e658_ret=1,
        ),
        Scenario(
            label="mode2_v_f0_and_clamp",
            mode=2,
            a3=9,
            s0_f=2.0,
            arg_s0=1,
            arg_s1=1,
            arg_s2=2,
            arg_s3=5,
            arg_s4=1,
            arg_s5=8,
            arg_s6=0,
            btl_flags=0,
            btl_30=0,
            btl_594=3,
            btl_598=0,
            act_44a0=0,
            act_44a8=0,
            act_44ac=0,
            act_48b8=0,
            act_4a50=0,
            slot_d0=4,
            slot_d4=50,
            unit_flags=0,
            unit_1c6=8,
            u_282b94_flags=0,
            hit_res_ret=2,
            v104_ret=0,
            v9c_ret=0,
            hp_dmg_ret=25,
            hp_heal_ret=10,
            mp_dmg_ret=12,
            mp_heal_ret=4,
            drain_hp_f=0.0,
            drain_mp_f=0.0,
            ui_228338_ret=-1,
            ui_228140_ret=0,
            ui_229aa8_ret=0,
            btl_2934d4_ret=0,
            vm_255398_ret=0,
            a3_obj_nonnull=True,
            a3_23=0,
            a3_28=0,
            a3_32=0,
            a3_33=0,
            a3_34=0,
            a3_35=0,
            a3_44=1,
            ret_2283b4=0,
            sk_2=1,
            sk_4=1,
            obj_23c7e0_flags=0,
            obj_2840b8_2d=0,
            btl_27e658_ret=0,
        ),
        Scenario(
            label="mode3_v_100_and_a3_obj",
            mode=3,
            a3=11,
            s0_f=1.0,
            arg_s0=0,
            arg_s1=2,
            arg_s2=6,
            arg_s3=4,
            arg_s4=1,
            arg_s5=3,
            arg_s6=1,
            btl_flags=0,
            btl_30=0,
            btl_594=9,
            btl_598=0,
            act_44a0=0,
            act_44a8=0,
            act_44ac=1,
            act_48b8=0,
            act_4a50=0,
            slot_d0=0,
            slot_d4=30,
            unit_flags=0,
            unit_1c6=0,
            u_282b94_flags=0,
            hit_res_ret=0,
            v104_ret=0,
            v9c_ret=0,
            hp_dmg_ret=10,
            hp_heal_ret=-1,
            mp_dmg_ret=5,
            mp_heal_ret=-1,
            drain_hp_f=0.0,
            drain_mp_f=0.0,
            ui_228338_ret=10,
            ui_228140_ret=0,
            ui_229aa8_ret=0,
            btl_2934d4_ret=1,
            vm_255398_ret=0,
            a3_obj_nonnull=True,
            a3_23=0,
            a3_28=0,
            a3_32=0,
            a3_33=0,
            a3_34=0,
            a3_35=0,
            a3_44=1,
            ret_2283b4=0,
            sk_2=1,
            sk_4=1,
            obj_23c7e0_flags=0,
            obj_2840b8_2d=0,
            btl_27e658_ret=0,
        ),
        Scenario(
            label="mode0_miss_guard_and_vm_tags",
            mode=0,
            a3=7,
            s0_f=1.0,
            arg_s0=1,
            arg_s1=1,
            arg_s2=2,
            arg_s3=2,
            arg_s4=2,
            arg_s5=4,
            arg_s6=0,
            btl_flags=0,
            btl_30=0,
            btl_594=5,
            btl_598=0,
            act_44a0=0,
            act_44a8=0,
            act_44ac=0,
            act_48b8=0,
            act_4a50=0,
            slot_d0=1,
            slot_d4=40,
            unit_flags=0,
            unit_1c6=0,
            u_282b94_flags=0x20,
            hit_res_ret=0,
            v104_ret=0,
            v9c_ret=0,
            hp_dmg_ret=-1,
            hp_heal_ret=-1,
            mp_dmg_ret=-1,
            mp_heal_ret=-1,
            drain_hp_f=0.0,
            drain_mp_f=0.0,
            ui_228338_ret=0,
            ui_228140_ret=0,
            ui_229aa8_ret=0,
            btl_2934d4_ret=0,
            vm_255398_ret=0,
            a3_obj_nonnull=True,
            a3_23=0,
            a3_28=0,
            a3_32=1,
            a3_33=1,
            a3_34=1,
            a3_35=0,
            a3_44=0,
            ret_2283b4=0,
            sk_2=1,
            sk_4=1,
            obj_23c7e0_flags=2,
            obj_2840b8_2d=0,
            btl_27e658_ret=0,
        ),
    ]

    rng = random.Random(seed)
    for i in range(cases):
        mode = rng.choice([0, 1, 2, 3])
        scenarios.append(
            Scenario(
                label=f"fuzz_{i}",
                mode=mode,
                a3=rng.randint(0, 20),
                s0_f=rng.choice([0.5, 1.0, 1.5]),
                arg_s0=rng.randint(0, 4),
                arg_s1=rng.randint(0, 4),
                arg_s2=rng.randint(0, 8),
                arg_s3=rng.randint(0, 8),
                arg_s4=rng.randint(1, 3),
                arg_s5=rng.randint(0, 20),
                arg_s6=rng.randint(0, 3),
                btl_flags=rng.choice([0, 0x100, 0x200]),
                btl_30=rng.choice([0, 4]),
                btl_594=rng.randint(1, 20),
                btl_598=rng.choice([0, 1]),
                act_44a0=rng.choice([0, 0x80000]),
                act_44a8=rng.choice([0, 4, 0x20]),
                act_44ac=rng.choice([0, 1]),
                act_48b8=rng.choice([0, 1]),
                act_4a50=rng.choice([0, 50]),
                slot_d0=rng.randint(0, 15),
                slot_d4=rng.randint(10, 150),
                unit_flags=rng.choice([0, 0x10, 0x40]),
                unit_1c6=rng.choice([0, 8]),
                u_282b94_flags=rng.choice([0, 2, 0x20, 0x100, 0x40000000, 0x80000000]),
                hit_res_ret=rng.choice([0, 1, 2, 3, 4]),
                v104_ret=rng.choice([0, 2, 3]),
                v9c_ret=rng.choice([0, 4]),
                hp_dmg_ret=rng.choice([-1, 0, 25, 100]),
                hp_heal_ret=rng.choice([-1, 0, 15]),
                mp_dmg_ret=rng.choice([-1, 0, 12]),
                mp_heal_ret=rng.choice([-1, 0, 6]),
                drain_hp_f=rng.choice([0.0, 0.5]),
                drain_mp_f=rng.choice([0.0, 0.25]),
                ui_228338_ret=rng.choice([-1, 10]),
                ui_228140_ret=rng.choice([0, 40]),
                ui_229aa8_ret=rng.choice([0, 1]),
                btl_2934d4_ret=rng.choice([0, 1]),
                vm_255398_ret=rng.choice([0, 1]),
                a3_obj_nonnull=rng.choice([True, False]),
                a3_23=rng.choice([0, 4]),
                a3_28=rng.choice([0, 6 << 12, 7 << 12]),
                a3_32=rng.choice([-1, 0, 1]),
                a3_33=rng.choice([-1, 0, 1]),
                a3_34=rng.choice([-1, 0, 1]),
                a3_35=rng.choice([0, 2]),
                a3_44=rng.choice([0, 1]),
                ret_2283b4=rng.choice([0, 1, 2]),
                sk_2=rng.choice([1, 6]),
                sk_4=rng.choice([0, 4, 7]),
                obj_23c7e0_flags=rng.choice([0, 2, 4, 6]),
                obj_2840b8_2d=rng.choice([0, 50]),
                btl_27e658_ret=rng.choice([0, 1]),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output_dir: Path,
    seed: int = 18,
    cases: int = 2,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"missing reference image: {image_path}")
    image = image_path.read_bytes()
    sha = hashlib.sha256(image).hexdigest()
    if sha != REFERENCE_SHA256:
        raise ValueError(f"unexpected code.bin sha256: {sha}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"refusing to overwrite existing report: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    cand_code, cand_rodata, meta = compile_candidate()
    scenarios = build_scenarios(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok
        entry: dict[str, Any] = {
            "case": i,
            "label": scenario.label,
            "abi_ok": abi_ok,
            "parity_ok": parity_ok,
            "callee_count": len(orig["trace"]),
            "passed": passed,
        }
        if not parity_ok:
            entry["diff"] = first_diff(orig, cand)
        direct_results.append(entry)

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_delay_step_13",
            "cur_delay += 0xD;",
            "cur_delay += 0xE;",
            scenarios[1],
        ),
        (
            "wrong_clamp_cap_99999",
            "if (r7_hp >= 100000) {\n                    r7_hp = 99999;\n                }",
            "if (r7_hp >= 100000) {\n                    r7_hp = 99998;\n                }",
            replace(scenarios[0], hp_dmg_ret=120000),
        ),
        (
            "wrong_miss_hit_res_4",
            "hit_res = 4;",
            "hit_res = 3;",
            scenarios[4],
        ),
        (
            "wrong_float_scale_001",
            "s16_f *= static_cast<f32>(mult) * 0.01f;",
            "s16_f *= static_cast<f32>(mult) * 0.02f;",
            scenarios[0],
        ),
        (
            "wrong_result_code_mode0_case1",
            "        case 1:\n            return (val >= 3) ? val : 3;",
            "        case 1:\n            return (val >= 3) ? val : 2;",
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
            "reason": "Single caller at 0x003D4084 (Btl_CameraCalc+0x2b0) already tested separately in tools/h18_003d3dd4_experiment.py; this runner exercises the full aapcs-vfp signature (r0..r3, s0, 8 stack args) and all 56 external callees directly.",
        },
        "limitations": [
            "All 56 external callees are stubbed at their code.bin VAs with deterministic memory/return effects and full register, VFP s0, and stack-word tracing.",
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
