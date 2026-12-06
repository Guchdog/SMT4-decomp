#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0027B8CC (script_vm_func_0027b8cc)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang, get_armv6k_flags

SRC = ROOT / "experiments/semantic_equivalence/h18_0027b8cc_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0027b8cc-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0027B8CC
FUNC_END = 0x0027C640
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 3444 bytes

BSS_ADDR = 0x00480000
BSS_SIZE = 0x00040000

ADDR_EFFECT_TABLE = 0x00447A28
ADDR_EFFECT_SLOTS = 0x004A1264
SLOT_STRIDE = 0x178

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
ENTRIES_ADDR = DATA_ADDR + 0x00000
LIST_A_ADDR = DATA_ADDR + 0x04000
LIST_B_ADDR = DATA_ADDR + 0x08000
LIST_C_ADDR = DATA_ADDR + 0x0C000
LIST_D_ADDR = DATA_ADDR + 0x10000
LIST_E_ADDR = DATA_ADDR + 0x14000
LIST_F_ADDR = DATA_ADDR + 0x18000
LIST_G_ADDR = DATA_ADDR + 0x1C000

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

CALLEE_VFP_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
    A.UC_ARM_REG_D12,
    A.UC_ARM_REG_D13,
    A.UC_ARM_REG_D14,
    A.UC_ARM_REG_D15,
]
CALLEE_VFP_SENTINELS = [0x3FF0000000000000 + i * 0x0001000100010001 for i in range(8)]

VFP_S_REGS = [
    A.UC_ARM_REG_S0,
    A.UC_ARM_REG_S1,
    A.UC_ARM_REG_S2,
    A.UC_ARM_REG_S3,
    A.UC_ARM_REG_S4,
    A.UC_ARM_REG_S5,
    A.UC_ARM_REG_S6,
]

ADDR_CAMP_00248320 = 0x00248320
ADDR_CAMP_00248358 = 0x00248358
ADDR_CAMP_002483B8 = 0x002483B8
ADDR_CAMP_00248418 = 0x00248418
ADDR_DRAW_POLY = 0x0024F460
ADDR_LIST_C_COUNT = 0x0024F6E4
ADDR_LIST_F_GET = 0x0025B8A8
ADDR_DRAW_BOX_NA = 0x00263EE4
ADDR_LIST_D_PRED = 0x002762D0
ADDR_LIST_C_GET = 0x0027636C
ADDR_LIST_G_GET = 0x002764D4
ADDR_CHECK_DBD8 = 0x0027DBD8
ADDR_LIST_D_GET = 0x00287B10
ADDR_CHECK_299064 = 0x00299064
ADDR_COLOR_COPY = 0x002A7FC4
ADDR_ASD_STRCPY = 0x002BF86C
ADDR_FLAG_CHECK = 0x002C0BA8
ADDR_LIST_E_PRED = 0x002DF798
ADDR_CALL_2DFD94 = 0x002DFD94
ADDR_GET_HANDLE_ARG = 0x002E00F0
ADDR_GET_KIND_ARG = 0x002EABF4
ADDR_GET_FLOATS = 0x002EAE80
ADDR_GET_SPRITE_MODE = 0x002EAFE4
ADDR_LIST_F_PRED = 0x002F35CC
ADDR_LIST_A_GET = 0x00308C98
ADDR_LIST_G_COUNT = 0x0030F6FC
ADDR_LIST_E_GET = 0x00316FC4
ADDR_LIST_B_COUNT = 0x0031B8FC
ADDR_LIST_A_COUNT = 0x00321AA4
ADDR_LIST_D_COUNT = 0x00324720
ADDR_LIST_E_COUNT = 0x00327074

CALLEE_ADDRS = sorted(
    [
        ADDR_CAMP_00248320,
        ADDR_CAMP_00248358,
        ADDR_CAMP_002483B8,
        ADDR_CAMP_00248418,
        ADDR_DRAW_POLY,
        ADDR_LIST_C_COUNT,
        ADDR_LIST_F_GET,
        ADDR_DRAW_BOX_NA,
        ADDR_LIST_D_PRED,
        ADDR_LIST_C_GET,
        ADDR_LIST_G_GET,
        ADDR_CHECK_DBD8,
        ADDR_LIST_D_GET,
        ADDR_CHECK_299064,
        ADDR_COLOR_COPY,
        ADDR_ASD_STRCPY,
        ADDR_FLAG_CHECK,
        ADDR_LIST_E_PRED,
        ADDR_CALL_2DFD94,
        ADDR_GET_HANDLE_ARG,
        ADDR_GET_KIND_ARG,
        ADDR_GET_FLOATS,
        ADDR_GET_SPRITE_MODE,
        ADDR_LIST_F_PRED,
        ADDR_LIST_A_GET,
        ADDR_LIST_G_COUNT,
        ADDR_LIST_E_GET,
        ADDR_LIST_B_COUNT,
        ADDR_LIST_A_COUNT,
        ADDR_LIST_D_COUNT,
        ADDR_LIST_E_COUNT,
    ]
)

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


def s8(v: int) -> int:
    v &= 0xFF
    return v - 0x100 if (v & 0x80) else v


def bits_to_f32(raw: int) -> float:
    return struct.unpack("<f", struct.pack("<I", raw & 0xFFFFFFFF))[0]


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
    rodata = b"".join(rodata_chunks)

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_name_by_idx(sym_idx: int) -> tuple[str, int, int]:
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

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_name_by_idx(r_sym)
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
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")
    return bytes(mutable), rodata


def compile_candidate(extra_defines: list[str] | None = None) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        if not extra_defines:
            res = compile_tu_armv6k(SRC, obj, repo_root=ROOT)
        else:
            clang = find_clang()
            flags = get_armv6k_flags(ROOT, clang) + [f"-D{d}" for d in extra_defines]
            cmd = [str(clang)] + flags + ["-c", str(SRC), "-o", str(obj)]
            res = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"compile failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(
            obj, "h18_0027b8cc_candidate", INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(0)
    if nul >= 0:
        raw = raw[:nul]
    return raw.decode("ascii", errors="replace")


def pack_entry(e: dict[str, Any]) -> bytes:
    return struct.pack(
        "<IIbbBBBBBBBBBBhhhhhbb",
        e.get("id", 0) & 0xFFFFFFFF,
        e.get("field_04", 0) & 0xFFFFFFFF,
        e.get("filter_a", 0),
        e.get("filter_b", 0),
        e.get("kind", 0) & 0xFF,
        e.get("field_0b", 0) & 0xFF,
        e.get("field_0c", 0) & 0xFF,
        e.get("field_0d", 0) & 0xFF,
        e.get("field_0e", 0) & 0xFF,
        e.get("field_0f", 0) & 0xFF,
        e.get("field_10", 0) & 0xFF,
        e.get("field_11", 0) & 0xFF,
        e.get("field_12", 0) & 0xFF,
        e.get("field_13", 0) & 0xFF,
        e.get("field_14", 0),
        e.get("field_16", 0),
        e.get("field_18", 0),
        e.get("field_1a", 0),
        e.get("field_1c", 0),
        e.get("field_1e", 0),
        e.get("field_1f", 0),
    )


def pack_row_a(r: dict[str, Any]) -> bytes:
    buf = bytearray(0x28)
    struct.pack_into(
        "<iHhhh",
        buf,
        0,
        r.get("id", 0),
        r.get("field_04", 0) & 0xFFFF,
        r.get("field_06", 0),
        r.get("field_08", 0),
        r.get("field_0a", 0),
    )
    text = r.get("text", "").encode("ascii")[:0x1B] + b"\x00"
    buf[0x0C : 0x0C + len(text)] = text
    return bytes(buf)


def pack_row_b(r: dict[str, Any]) -> bytes:
    buf = bytearray(0x28)
    struct.pack_into(
        "<ihhHhb",
        buf,
        0,
        r.get("id", 0),
        r.get("field_04", 0),
        r.get("field_06", 0),
        r.get("field_08", 0) & 0xFFFF,
        r.get("field_0a", 0),
        r.get("field_0c", 0),
    )
    text = r.get("text", "").encode("ascii")[:0x0F] + b"\x00"
    buf[0x0C : 0x0C + len(text)] = text
    buf[0x1C] = r.get("field_1c", 0) & 0xFF
    buf[0x1D] = r.get("field_1d", 0) & 0xFF
    buf[0x1E] = r.get("field_1e", 0) & 0xFF
    buf[0x1F] = r.get("field_1f", 0) & 0xFF
    return bytes(buf)


def pack_row_c(r: dict[str, Any]) -> bytes:
    buf = bytearray(0x28)
    struct.pack_into(
        "<iHh",
        buf,
        0x20,
        r.get("id", 0),
        r.get("field_24", 0) & 0xFFFF,
        r.get("field_26", 0),
    )
    return bytes(buf)


def pack_row_d(r: dict[str, Any]) -> bytes:
    buf = bytearray(0x28)
    struct.pack_into("<ih", buf, 0x20, r.get("id", 0), r.get("field_24", 0))
    return bytes(buf)


def pack_row_e(r: dict[str, Any]) -> bytes:
    return struct.pack(
        "<iHhh",
        r.get("id", 0),
        r.get("field_04", 0) & 0xFFFF,
        r.get("field_06", 0),
        r.get("field_08", 0),
    )


def pack_row_f(r: dict[str, Any]) -> bytes:
    return struct.pack(
        "<ihh",
        r.get("id", 0),
        r.get("field_04", 0),
        r.get("field_06", 0),
    )


def execute_case(
    image: bytes, cand_code: bytes | None, cand_rodata: bytes, case: dict[str, Any]
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(BSS_ADDR, BSS_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)

    # Enable VFP coprocessor CP10/CP11
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_BYTES)

    entries = case.get("entries", [])
    list_a = case.get("list_a", [])
    list_b = case.get("list_b", [])
    list_c = case.get("list_c", [])
    list_d = case.get("list_d", [])
    list_e = case.get("list_e", [])
    list_f = case.get("list_f", [])
    list_g = case.get("list_g", [])

    for idx, e in enumerate(entries):
        uc.mem_write(ENTRIES_ADDR + idx * 0x20, pack_entry(e))
    for idx, r in enumerate(list_a):
        uc.mem_write(LIST_A_ADDR + idx * 0x28, pack_row_a(r))
    for idx, r in enumerate(list_b):
        uc.mem_write(LIST_B_ADDR + idx * 0x28, pack_row_b(r))
    for idx, r in enumerate(list_c):
        uc.mem_write(LIST_C_ADDR + idx * 0x28, pack_row_b(r))
    for idx, r in enumerate(list_d):
        uc.mem_write(LIST_D_ADDR + idx * 0x10, pack_row_e(r))
    for idx, r in enumerate(list_e):
        uc.mem_write(LIST_E_ADDR + idx * 0x10, pack_row_f(r))
    for idx, r in enumerate(list_f):
        uc.mem_write(LIST_F_ADDR + idx * 0x28, pack_row_d(r))
    for idx, r in enumerate(list_g):
        uc.mem_write(LIST_G_ADDR + idx * 0x28, pack_row_c(r))

    slot_ids = case.get("slot_ids", [])
    uc.mem_write(ADDR_EFFECT_TABLE, struct.pack("<Ii5B", 0, len(slot_ids), 0, 0, 0, 0, 0))
    for idx, sid in enumerate(slot_ids):
        slot_addr = ADDR_EFFECT_SLOTS + idx * SLOT_STRIDE
        uc.mem_write(slot_addr, b"\x00" * SLOT_STRIDE)
        uc.mem_write(slot_addr + 0x12C, struct.pack("<i", sid))
        uc.mem_write(slot_addr + 0x15C, struct.pack("<hhh", -1, -1, -1))
        uc.mem_write(slot_addr + 0x162, struct.pack("<hB", -1, 0xAA))
        uc.mem_write(slot_addr + 0x166, struct.pack("<hh", -1, -1))

    event_bits = set(case.get("event_bits", []))
    pred_299064 = set(case.get("pred_299064", []))
    dbd8_ret = case.get("dbd8_ret", 0)
    list_d_q = case.get("list_d_q", {})
    list_e_pred = case.get("list_e_pred", {})
    list_f_pred = case.get("list_f_pred", {})
    sprite_modes = case.get("sprite_modes", {})
    default_sprite_mode = case.get("default_sprite_mode", 0)

    draws: list[dict[str, Any]] = []
    calls_2dfd94: list[int] = []
    calls_2a7fc4: list[tuple[int, list[int]]] = []

    def on_code(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        if address == ADDR_CAMP_00248418:
            _uc.reg_write(A.UC_ARM_REG_R0, case.get("entry_count", len(entries)))
        elif address == ADDR_CAMP_002483B8:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, ENTRIES_ADDR + idx * 0x20)
        elif address == ADDR_LIST_A_COUNT:
            _uc.reg_write(A.UC_ARM_REG_R0, len(list_a))
        elif address == ADDR_LIST_A_GET:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, LIST_A_ADDR + idx * 0x28)
        elif address == ADDR_CHECK_299064:
            val = _uc.reg_read(A.UC_ARM_REG_R0)
            _uc.reg_write(A.UC_ARM_REG_R0, 1 if val in pred_299064 else 0)
        elif address == ADDR_LIST_B_COUNT:
            _uc.reg_write(A.UC_ARM_REG_R0, len(list_b))
        elif address == ADDR_CAMP_00248358:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, LIST_B_ADDR + idx * 0x28)
        elif address == ADDR_CHECK_DBD8:
            _uc.reg_write(A.UC_ARM_REG_R0, dbd8_ret & 0xFFFFFFFF)
        elif address == ADDR_LIST_C_COUNT:
            _uc.reg_write(A.UC_ARM_REG_R0, len(list_c))
        elif address == ADDR_LIST_C_GET:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, LIST_C_ADDR + idx * 0x28)
        elif address == ADDR_LIST_D_COUNT:
            _uc.reg_write(A.UC_ARM_REG_R0, len(list_d))
        elif address == ADDR_LIST_D_GET:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, LIST_D_ADDR + idx * 0x10)
        elif address == ADDR_LIST_D_PRED:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, list_d_q.get(idx, 0) & 0xFFFFFFFF)
        elif address == ADDR_LIST_E_COUNT:
            _uc.reg_write(A.UC_ARM_REG_R0, len(list_e))
        elif address == ADDR_LIST_E_GET:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, LIST_E_ADDR + idx * 0x10)
        elif address == ADDR_LIST_E_PRED:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, list_e_pred.get(idx, 0) & 0xFFFFFFFF)
        elif address == ADDR_CAMP_00248320:
            _uc.reg_write(A.UC_ARM_REG_R0, len(list_f))
        elif address == ADDR_LIST_F_GET:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, LIST_F_ADDR + idx * 0x28)
        elif address == ADDR_LIST_F_PRED:
            val = _uc.reg_read(A.UC_ARM_REG_R0)
            _uc.reg_write(A.UC_ARM_REG_R0, list_f_pred.get(val, 1) & 0xFFFFFFFF)
        elif address == ADDR_LIST_G_COUNT:
            _uc.reg_write(A.UC_ARM_REG_R0, len(list_g))
        elif address == ADDR_LIST_G_GET:
            idx = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, LIST_G_ADDR + idx * 0x28)
        elif address == ADDR_GET_SPRITE_MODE:
            t = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, sprite_modes.get(t, default_sprite_mode))
        elif address == ADDR_GET_HANDLE_ARG:
            t = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, (t * 10 + 1) & 0xFFFFFFFF)
        elif address == ADDR_GET_KIND_ARG:
            k = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            _uc.reg_write(A.UC_ARM_REG_R0, (k + 100) & 0xFFFFFFFF)
        elif address == ADDR_GET_FLOATS:
            val = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            p_a = _uc.reg_read(A.UC_ARM_REG_R1)
            p_b = _uc.reg_read(A.UC_ARM_REG_R2)
            p_c = _uc.reg_read(A.UC_ARM_REG_R3)
            fa = float(val) + 1.5
            fb = float(val) * 2.0 + 3.0
            fc = float(val) - 4.25
            _uc.mem_write(p_a, struct.pack("<f", fa))
            _uc.mem_write(p_b, struct.pack("<f", fb))
            _uc.mem_write(p_c, struct.pack("<f", fc))
            _uc.reg_write(A.UC_ARM_REG_R0, 0)
        elif address == ADDR_FLAG_CHECK:
            bit = _uc.reg_read(A.UC_ARM_REG_R0)
            _uc.reg_write(A.UC_ARM_REG_R0, 1 if bit in event_bits else 0)
        elif address == ADDR_ASD_STRCPY:
            dst = _uc.reg_read(A.UC_ARM_REG_R0)
            src = _uc.reg_read(A.UC_ARM_REG_R1)
            s = read_cstr(_uc, src).encode("ascii") + b"\x00"
            _uc.mem_write(dst, s)
        elif address == ADDR_COLOR_COPY:
            dst = _uc.reg_read(A.UC_ARM_REG_R0)
            src = _uc.reg_read(A.UC_ARM_REG_R1)
            raw5 = bytes(_uc.mem_read(src, 5))
            _uc.mem_write(dst, raw5)
            calls_2a7fc4.append((dst, list(raw5)))
        elif address == ADDR_CALL_2DFD94:
            calls_2dfd94.append(_uc.reg_read(A.UC_ARM_REG_R0))
        elif address in (ADDR_DRAW_POLY, ADDR_DRAW_BOX_NA):
            r0 = _uc.reg_read(A.UC_ARM_REG_R0)
            r1 = _uc.reg_read(A.UC_ARM_REG_R1)
            r2 = _uc.reg_read(A.UC_ARM_REG_R2)
            r3 = _uc.reg_read(A.UC_ARM_REG_R3)
            sp = _uc.reg_read(A.UC_ARM_REG_SP)
            stack_words = list(struct.unpack("<15I", _uc.mem_read(sp, 60)))
            n_floats = 6 if address == ADDR_DRAW_POLY else 7
            floats = [
                round(bits_to_f32(_uc.reg_read(VFP_S_REGS[i])), 5)
                for i in range(n_floats)
            ]
            draws.append(
                {
                    "fn": "POLY_FN" if address == ADDR_DRAW_POLY else "BOX_NA_FN",
                    "id_word": r0,
                    "handle": r1,
                    "kind_str": read_cstr(_uc, r2),
                    "type_arg": s32(r3),
                    "stack_words": stack_words,
                    "floats": floats,
                }
            )

    uc.hook_add(unicorn.UC_HOOK_CODE, on_code, begin=CODE_BASE, end=CODE_BASE + len(image))

    uc.reg_write(A.UC_ARM_REG_R0, case["filter_a"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, case["filter_b"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)

    callee_regs_after = [uc.reg_read(reg) for reg in CALLEE_REGS]
    callee_vfp_after = [uc.reg_read(reg) for reg in CALLEE_VFP_REGS]
    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    abi_ok = (
        callee_regs_after == CALLEE_SENTINELS
        and callee_vfp_after == CALLEE_VFP_SENTINELS
        and sp_after == SP_INIT
    )

    color_buf = list(bytes(uc.mem_read(ADDR_EFFECT_TABLE + 8, 5)))
    slots_out: list[dict[str, Any]] = []
    for idx in range(len(slot_ids)):
        slot_addr = ADDR_EFFECT_SLOTS + idx * SLOT_STRIDE
        f134 = struct.unpack_from("<i", uc.mem_read(slot_addr + 0x134, 4))[0]
        text138 = read_cstr(uc, slot_addr + 0x138, 0x24)
        f15c, f15e, f160, f162, f164 = struct.unpack_from(
            "<hhhhB", uc.mem_read(slot_addr + 0x15C, 9)
        )
        f166, f168 = struct.unpack_from("<hh", uc.mem_read(slot_addr + 0x166, 4))
        text16e = list(bytes(uc.mem_read(slot_addr + 0x16E, 5)))
        slots_out.append(
            {
                "id": slot_ids[idx],
                "field_134": f134,
                "text_138": text138,
                "field_15c": f15c,
                "field_15e": f15e,
                "field_160": f160,
                "field_162": f162,
                "field_164": f164,
                "field_166": f166,
                "field_168": f168,
                "text_16e": text16e,
            }
        )

    return {
        "abi_ok": abi_ok,
        "draws": draws,
        "calls_2dfd94": calls_2dfd94,
        "calls_2a7fc4": calls_2a7fc4,
        "color_buf": color_buf,
        "slots": slots_out,
    }


def build_cases() -> list[dict[str, Any]]:
    cases: list[dict[str, Any]] = []

    # 1. Empty entry list
    cases.append(
        {
            "name": "empty_entries",
            "filter_a": 10,
            "filter_b": 2,
            "entries": [],
        }
    )

    # 2. Filter matching, >= 100 ignoring filter_b, and -1 sentinel
    cases.append(
        {
            "name": "filter_matching_and_sentinel",
            "filter_a": 105,
            "filter_b": 99,
            "entries": [
                {"id": 10, "filter_a": 10, "filter_b": 99, "kind": 5},
                {"id": 11, "filter_a": 105, "filter_b": 1, "kind": 6, "field_16": 12, "field_18": 34, "field_1a": 56, "field_1c": 78, "field_1e": 2},
                {"id": 12, "filter_a": -1, "filter_b": 99, "kind": 7},
                {"id": 13, "filter_a": 105, "filter_b": 99, "kind": 8},
            ],
            "default_sprite_mode": 0,
        }
    )

    # 3. Direct id == 4, id == 0, id <= 0xFF, BOX draw with s6 = c1c
    cases.append(
        {
            "name": "direct_ids_and_box_s6",
            "filter_a": 5,
            "filter_b": 3,
            "entries": [
                {"id": 4, "field_04": 0x1111, "filter_a": 5, "filter_b": 3, "kind": 7, "field_0b": 1, "field_10": 2, "field_11": -3, "field_14": -4, "field_16": 10, "field_18": 20, "field_1a": 30, "field_1c": 42, "field_1e": 1, "field_1f": -2},
                {"id": 0, "field_04": 0x2222, "filter_a": 5, "filter_b": 3, "kind": 8, "field_16": -5, "field_18": 15, "field_1a": 25, "field_1c": -99, "field_1e": 3},
                {"id": 0x55, "field_04": 0x3333, "filter_a": 5, "filter_b": 4, "kind": 9},  # skipped by filter_b
                {"id": 0x56, "field_04": 0x4444, "filter_a": 5, "filter_b": 3, "kind": 9, "field_16": 7, "field_18": 8, "field_1a": 9, "field_1c": 11, "field_1e": 0},
            ],
            "default_sprite_mode": 0,
        }
    )

    # 4. POLY + NA type_arg == 1 (all field_1e cases including case 9 -> 0x0F, s0=c16, s6=c1c)
    cases.append(
        {
            "name": "poly_na_type1_case9_and_vfp",
            "filter_a": 1,
            "filter_b": 1,
            "entries": [
                {"id": 10, "filter_a": 1, "filter_b": 1, "kind": 1, "field_16": 100, "field_18": 350, "field_1a": 50, "field_1c": 77, "field_1e": 0},
                {"id": 11, "filter_a": 1, "filter_b": 1, "kind": 1, "field_16": 110, "field_18": 360, "field_1a": 60, "field_1c": 88, "field_1e": 3},
                {"id": 12, "filter_a": 1, "filter_b": 1, "kind": 1, "field_16": 120, "field_18": 370, "field_1a": 70, "field_1c": 99, "field_1e": 4},
                {"id": 13, "filter_a": 1, "filter_b": 1, "kind": 1, "field_16": 130, "field_18": 380, "field_1a": 80, "field_1c": 123, "field_1e": 9},
                {"id": 14, "filter_a": 1, "filter_b": 1, "kind": 1, "field_16": 140, "field_18": 390, "field_1a": 90, "field_1c": -45, "field_1e": 7},
            ],
            "default_sprite_mode": 1,
        }
    )

    # 5. POLY + NA type_arg == 2, 0, 0x0A, 0x2A, and type_arg == 5 (no NA)
    cases.append(
        {
            "name": "poly_na_type2_and_other_types",
            "filter_a": 2,
            "filter_b": 2,
            "entries": [
                {"id": 20, "filter_a": 2, "filter_b": 2, "kind": 2, "field_16": 10, "field_18": 250, "field_1a": 30, "field_1c": 12, "field_1e": 0},
                {"id": 21, "filter_a": 2, "filter_b": 2, "kind": 2, "field_16": 11, "field_18": 251, "field_1a": 31, "field_1c": 13, "field_1e": 3},
                {"id": 22, "filter_a": 2, "filter_b": 2, "kind": 2, "field_16": 12, "field_18": 252, "field_1a": 32, "field_1c": 14, "field_1e": 4},
                {"id": 23, "filter_a": 2, "filter_b": 2, "kind": 2, "field_16": 13, "field_18": 253, "field_1a": 33, "field_1c": 15, "field_1e": 9},
                {"id": 24, "filter_a": 2, "filter_b": 2, "kind": 0, "field_16": 14, "field_18": 254, "field_1a": 34, "field_1c": 16, "field_1e": 2},
                {"id": 25, "filter_a": 2, "filter_b": 2, "kind": 0x0A, "field_16": 15, "field_18": 255, "field_1a": 35, "field_1c": 17, "field_1e": 2},
                {"id": 26, "filter_a": 2, "filter_b": 2, "kind": 0x2A, "field_16": 16, "field_18": 256, "field_1a": 36, "field_1c": 18, "field_1e": 2},
                {"id": 27, "filter_a": 2, "filter_b": 2, "kind": 5, "field_16": 17, "field_18": 257, "field_1a": 37, "field_1c": 19, "field_1e": 2},
            ],
            "default_sprite_mode": 1,
        }
    )

    # 6. List A match + List G match + slot update
    cases.append(
        {
            "name": "list_a_and_list_g_slot_update",
            "filter_a": 3,
            "filter_b": 0,
            "entries": [
                {"id": 0x1001, "filter_a": 3, "filter_b": 0, "kind": 4, "field_1c": 5},
            ],
            "list_a": [
                {"id": 0x1001, "field_04": 100, "field_06": 10, "field_08": 11, "field_0a": 77, "text": "LISTA_OK"},
            ],
            "list_g": [
                {"id": 0x9999, "field_24": 200, "field_26": 0},
                {"id": 0x1001, "field_24": 201, "field_26": 0},
            ],
            "pred_299064": [100],
            "event_bits": [10],
            "slot_ids": [0x1001],
            "default_sprite_mode": 0,
        }
    )

    # 7. List B kSkip (0/1 skips entire effect) and kColor (3..5 sets color & slot)
    cases.append(
        {
            "name": "list_b_kskip_and_kcolor",
            "filter_a": 4,
            "filter_b": 1,
            "entries": [
                {"id": 0x2001, "filter_a": 4, "filter_b": 1, "kind": 3, "field_1c": 10},
                {"id": 0x2002, "filter_a": 4, "filter_b": 1, "kind": 3, "field_1c": 20},
                {"id": 0x2003, "filter_a": 4, "filter_b": 1, "kind": 0x0B, "field_1c": 30},
            ],
            "list_b": [
                {"id": 0x2001, "field_04": 0, "field_06": 0, "field_08": 0, "field_0a": 5, "field_1c": 0},  # kSkip -> skip whole effect
                {"id": 0x2002, "field_04": 0, "field_06": 0, "field_08": 55, "field_0a": 10, "field_1c": 3, "field_1d": 11, "field_1e": 22, "field_1f": 33},  # kColor + field_08!=0
                {"id": 0x2003, "field_04": 0, "field_06": 0, "field_08": 0, "field_0a": 10, "field_0c": 0x41, "text": "LISTB_STR", "field_1c": 4, "field_1d": 44, "field_1e": 55, "field_1f": 66},  # kColor + field_08==0
            ],
            "list_c": [
                {"id": 0x2001, "field_04": 0, "field_06": 0},  # would match if kSkip wrongly fell through!
            ],
            "slot_ids": [0x2001, 0x2002, 0x2003],
            "dbd8_ret": 0,
            "default_sprite_mode": 0,
        }
    )

    # 8. List B field_0a == -1 on failed bit check -> direct_flag = 1, skips List F
    cases.append(
        {
            "name": "list_b_field0a_minus1_direct_flag",
            "filter_a": 6,
            "filter_b": 0,
            "entries": [
                {"id": 0x3001, "filter_a": 6, "filter_b": 0, "kind": 4, "field_1c": 9},
                {"id": 0x3002, "filter_a": 6, "filter_b": 0, "kind": 4, "field_1c": 9},
            ],
            "list_b": [
                {"id": 0x3001, "field_04": 50, "field_06": 0, "field_0a": -1},  # bit 50 clear -> direct_flag=1, skip List F
                {"id": 0x3002, "field_04": 0, "field_06": 0, "field_08": 0, "field_0a": 0, "field_0c": 0x30, "text": "CLR"},  # clears list_b_index
            ],
            "list_f": [
                {"id": 0x3001, "field_24": 1},  # would match if direct_flag wasn't set!
            ],
            "slot_ids": [0x3001, 0x3002],
            "default_sprite_mode": 0,
        }
    )

    # 9. List C, D, E, F, kind_sel == 5, and kind == 0x12 fallback
    cases.append(
        {
            "name": "lists_c_d_e_f_and_kind_0x12",
            "filter_a": 7,
            "filter_b": 0,
            "entries": [
                {"id": 0x4001, "filter_a": 7, "filter_b": 0, "kind": 5},
                {"id": 0x4002, "filter_a": 7, "filter_b": 0, "kind": 5},
                {"id": 0x4003, "filter_a": 7, "filter_b": 0, "kind": 5},
                {"id": 0x4004, "filter_a": 7, "filter_b": 0, "kind": 5},
                {"id": 0x4005, "filter_a": 7, "filter_b": 0, "kind": 5},
                {"id": 0x4006, "filter_a": 7, "filter_b": 0, "kind": 0x12},
            ],
            "list_c": [{"id": 0x4001, "field_04": 0, "field_06": 0}],
            "list_d": [
                {"id": 0x4002, "field_04": 0, "field_06": 0, "field_08": 0},
                {"id": 0x4003, "field_04": 0, "field_06": 0, "field_08": 0},
            ],
            "list_d_q": {0: 0, 1: 3},  # idx 1 -> kind_sel = 5, calls 0x002DFD94
            "list_e": [{"id": 0x4004, "field_04": 0, "field_06": 0}],
            "list_e_pred": {0: 0},
            "list_f": [{"id": 0x4005, "field_24": 7}],
            "list_f_pred": {7: 1},
            "slot_ids": [0x4001, 0x4002, 0x4003, 0x4004, 0x4005, 0x4006],
            "default_sprite_mode": 0,
        }
    )

    return cases


def compare_runs(orig: dict[str, Any], cand: dict[str, Any]) -> list[str]:
    diffs: list[str] = []
    if not orig["abi_ok"]:
        diffs.append("original abi_ok=False")
    if not cand["abi_ok"]:
        diffs.append("candidate abi_ok=False")
    for key in ("draws", "calls_2dfd94", "calls_2a7fc4", "color_buf", "slots"):
        if orig[key] != cand[key]:
            diffs.append(f"{key} mismatch: orig={orig[key]!r} cand={cand[key]!r}")
    return diffs


def run_suite(
    image: bytes, cand_code: bytes, cand_rodata: bytes, cases: list[dict[str, Any]]
) -> tuple[list[dict[str, Any]], list[dict[str, Any]]]:
    results: list[dict[str, Any]] = []
    failures: list[dict[str, Any]] = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        diffs = compare_runs(orig, cand)
        entry = {
            "name": case["name"],
            "pass": len(diffs) == 0,
            "abi_ok": cand["abi_ok"],
            "draw_count": len(cand["draws"]),
            "diffs": diffs,
        }
        results.append(entry)
        if diffs:
            failures.append(entry)
    return results, failures


def run_negative_control(
    image: bytes, define: str, target_case_name: str, cases: list[dict[str, Any]]
) -> dict[str, Any]:
    m_code, m_rodata, _ = compile_candidate([define])
    target_case = next(c for c in cases if c["name"] == target_case_name)
    orig = execute_case(image, None, b"", target_case)
    cand = execute_case(image, m_code, m_rodata, target_case)
    diffs = compare_runs(orig, cand)
    return {
        "define": define,
        "target_case": target_case_name,
        "detected": len(diffs) > 0,
        "diffs": diffs,
    }


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for 0x0027B8CC (script_vm_func_0027b8cc)."
    )
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential.json",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow overwriting an existing output directory",
    )
    args = parser.parse_args()

    out_dir: Path = args.output_dir
    if out_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {out_dir}", file=sys.stderr)
        return 1
    out_dir.mkdir(parents=True, exist_ok=True)

    image = BIN.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    cases = build_cases()
    results, failures = run_suite(image, cand_code, cand_rodata, cases)

    neg_controls = {
        "mutant_omit_na_case9": run_negative_control(
            image, "MUTANT_OMIT_NA_CASE9", "poly_na_type1_case9_and_vfp", cases
        ),
        "mutant_na_s0_out_b": run_negative_control(
            image, "MUTANT_NA_S0_OUT_B", "poly_na_type1_case9_and_vfp", cases
        ),
        "mutant_kskip_falls_through": run_negative_control(
            image, "MUTANT_KSKIP_FALLS_THROUGH", "list_b_kskip_and_kcolor", cases
        ),
        "mutant_wrong_s6_zero": run_negative_control(
            image, "MUTANT_WRONG_S6_ZERO", "direct_ids_and_box_s6", cases
        ),
    }

    report = {
        "target_address": "0x0027b8cc",
        "symbol": "script_vm_func_0027b8cc",
        "candidate_symbol": "h18_0027b8cc_candidate",
        "original_size_bytes": ORIG_SIZE,
        "candidate_size_bytes": meta["candidate_size_bytes"],
        "rodata_size_bytes": meta["rodata_size_bytes"],
        "source_sha256": meta["source_sha256"],
        "object_sha256": meta["object_sha256"],
        "candidate_sha256": meta["candidate_sha256"],
        "case_count": len(results),
        "passed": len(failures) == 0 and all(v["detected"] for v in neg_controls.values()),
        "failures": failures,
        "cases": results,
        "negative_controls": neg_controls,
    }

    (out_dir / "differential.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
    print(
        json.dumps(
            {
                "passed": report["passed"],
                "case_count": report["case_count"],
                "failures": len(failures),
                "candidate_size_bytes": report["candidate_size_bytes"],
                "negative_controls_detected": {
                    k: v["detected"] for k, v in neg_controls.items()
                },
            },
            indent=2,
        )
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
