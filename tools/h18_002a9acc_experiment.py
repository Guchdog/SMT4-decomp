#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002a9acc (AsdModel_func_002a9acc)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002a9acc_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002a9acc/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002A9ACC
FUNC_END = 0x002AA224
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 1880 bytes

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

HOLDER_ADDR = DATA_ADDR + 0x0100
RAW_RES_ADDR = DATA_ADDR + 0x0200
DICT_ADDR = DATA_ADDR + 0x0300
TARGET_BASE_ADDR = DATA_ADDR + 0x0500
OUT_WORK_ADDR = DATA_ADDR + 0x0700
SRC_ADDR = DATA_ADDR + 0x0800
SRC_SUB_ADDR = DATA_ADDR + 0x0900
MODELS_ALLOC_ADDR = DATA_ADDR + 0x1000
VEC_BUF_ADDR = DATA_ADDR + 0x1200
GROUP_ADDR = DATA_ADDR + 0x1400
GROUP_BUF_ADDR = DATA_ADDR + 0x1500
FALLBACK_ADDR = DATA_ADDR + 0x1800
FB_N0_ADDR = DATA_ADDR + 0x1900
FB_N1_ADDR = DATA_ADDR + 0x1A00
FB_N2_ADDR = DATA_ADDR + 0x1B00
SH_PTR_ADDR = DATA_ADDR + 0x1C00

NODE_BASE_ADDR = DATA_ADDR + 0x2000
NODE_VTABLE_ADDR = DATA_ADDR + 0x3000
NODE_SUB_ADDR = DATA_ADDR + 0x3100
RES_E0_ADDR = DATA_ADDR + 0x3400
MAT_DICT_ADDR = DATA_ADDR + 0x3500
MAT_STR_ADDR = DATA_ADDR + 0x3700
ITEM_LIST_ADDR = DATA_ADDR + 0x3800
ITEM_OBJ_ADDR = DATA_ADDR + 0x3900
ITEM_SUB_ADDR = DATA_ADDR + 0x3A00

ALLOCATOR_ADDR = DATA_ADDR + 0x4000
ALLOC_VTABLE_ADDR = DATA_ADDR + 0x4100
TYPE_LEAF_ADDR = DATA_ADDR + 0x4200

STUB_GET_TYPE = INJECT_ADDR + 0xE000
STUB_ALLOC_FREE = INJECT_ADDR + 0xE010

GLOBAL_MODEL_MGR = 0x00464AF0
GLOBAL_TYPE_A = 0x0044E858
GLOBAL_TYPE_B = 0x00472288
GLOBAL_GROUP_TABLE = 0x00464B8C
GLOBAL_NAMES = 0x00464BD8

FN_2A691C = 0x002A691C
FN_2A671C = 0x002A671C
FN_2A65A8 = 0x002A65A8
FN_GET_CTX_A = 0x002C31D8
FN_GET_CTX_B = 0x002C31BC
FN_RES_BIND_SHADER = 0x002C2CF0
FN_ASD_MEM_ALLOC = 0x002C54F0
FN_CREATE_FROM_SRC = 0x002B3CB0
FN_CREATE_RAW = 0x002C3188
FN_14E9F4 = 0x0014E9F4
FN_VEC_RESERVE = 0x002AF528
FN_1524D0 = 0x001524D0
FN_STRLEN = 0x002C3290
FN_STRNCMP = 0x002B45F8
FN_DICT_FIND = 0x002C31E8
FN_150158 = 0x00150158
FN_2AF604 = 0x002AF604

ARM_CALLEE_ADDRS = (
    FN_2A691C,
    FN_2A671C,
    FN_2A65A8,
    FN_GET_CTX_A,
    FN_GET_CTX_B,
    FN_RES_BIND_SHADER,
    FN_ASD_MEM_ALLOC,
    FN_CREATE_FROM_SRC,
    FN_CREATE_RAW,
    FN_14E9F4,
    FN_VEC_RESERVE,
    FN_1524D0,
    FN_STRLEN,
    FN_STRNCMP,
    FN_DICT_FIND,
    FN_150158,
    FN_2AF604,
)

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9, A.UC_ARM_REG_D10, A.UC_ARM_REG_D11]
VFP_CALLEE_SENTINELS = [
    0x1122334455667788,
    0x99AABBCCDDEEFF00,
    0x0F1E2D3C4B5A6978,
    0x87654321FEDCBA98,
]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    flags: int
    has_src: bool
    bind_ret: int
    model_count: int
    mgr_byte3: int
    any_14e9f4: bool
    node0_bits: int
    mat_count: int
    match_name_idx: int  # -1 for none, 0..2 for match
    group_has_root: bool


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
    source: Path = SOURCE, symbol: str = "h18_002a9acc_candidate"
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


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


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
    uc.mem_write(STUB_GET_TYPE, BX_LR_ARM)
    uc.mem_write(STUB_ALLOC_FREE, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Globals
    uc.mem_write(GLOBAL_MODEL_MGR, b"\x00" * 0x84)
    uc.mem_write(GLOBAL_MODEL_MGR + 0x03, bytes([scenario.mgr_byte3 & 0xFF]))
    uc.mem_write(GLOBAL_MODEL_MGR + 0x40, struct.pack("<I", 10))
    uc.mem_write(GLOBAL_MODEL_MGR + 0x7C, struct.pack("<I", FALLBACK_ADDR))
    uc.mem_write(GLOBAL_TYPE_A, struct.pack("<I", 0))
    uc.mem_write(GLOBAL_TYPE_B, struct.pack("<I", GLOBAL_TYPE_A))
    uc.mem_write(GLOBAL_GROUP_TABLE, struct.pack("<I", GROUP_ADDR))

    # Holder & RawRes
    uc.mem_write(HOLDER_ADDR, struct.pack("<I", RAW_RES_ADDR))
    uc.mem_write(RAW_RES_ADDR + 0x1C, struct.pack("<I", scenario.model_count))
    uc.mem_write(RAW_RES_ADDR + 0x20, struct.pack("<i", DICT_ADDR - (RAW_RES_ADDR + 0x20)))
    for i in range(scenario.model_count):
        slot = DICT_ADDR + 0x1C + i * 0x10 + 0x0C
        target = TARGET_BASE_ADDR + i * 0x10
        uc.mem_write(slot, struct.pack("<i", target - slot))

    # OutWork
    uc.mem_write(OUT_WORK_ADDR, b"\x00" * 0xA0)
    uc.mem_write(OUT_WORK_ADDR + 0x00, struct.pack("<I", 0x100))
    uc.mem_write(OUT_WORK_ADDR + 0x90, bytes([0]))

    # Src
    if scenario.has_src:
        uc.mem_write(SRC_ADDR + 0x2C, struct.pack("<I", SRC_SUB_ADDR))
        uc.mem_write(SRC_SUB_ADDR + 0x220, struct.pack("<I", 0x33445566))

    # Fallback shader chain
    uc.mem_write(FALLBACK_ADDR + 0x40, struct.pack("<i", FB_N0_ADDR - (FALLBACK_ADDR + 0x40)))
    uc.mem_write(FB_N0_ADDR + 0x28, struct.pack("<i", FB_N1_ADDR - (FB_N0_ADDR + 0x28)))
    uc.mem_write(FB_N1_ADDR + 0x2C, struct.pack("<i", FB_N2_ADDR - (FB_N1_ADDR + 0x2C)))
    uc.mem_write(FB_N2_ADDR, struct.pack("<i", SH_PTR_ADDR - FB_N2_ADDR))

    # Allocator + RTTI
    uc.mem_write(ALLOCATOR_ADDR, struct.pack("<I", ALLOC_VTABLE_ADDR))
    uc.mem_write(ALLOC_VTABLE_ADDR + 0x0C, struct.pack("<I", STUB_ALLOC_FREE))
    uc.mem_write(TYPE_LEAF_ADDR, struct.pack("<I", GLOBAL_TYPE_B))
    uc.mem_write(NODE_VTABLE_ADDR + 0x08, struct.pack("<I", STUB_GET_TYPE))

    # Nodes
    for i in range(max(1, scenario.model_count)):
        n = NODE_BASE_ADDR + i * 0x200
        uc.mem_write(n + 0x00, struct.pack("<I", NODE_VTABLE_ADDR))
        uc.mem_write(n + 0x08, struct.pack("<I", NODE_SUB_ADDR))
        uc.mem_write(n + 0x0C, struct.pack("<I", 0))
        uc.mem_write(n + 0x164, struct.pack("<II", ITEM_LIST_ADDR, ITEM_LIST_ADDR + 4))

    uc.mem_write(NODE_SUB_ADDR + 0x00, struct.pack("<I", scenario.node0_bits))
    uc.mem_write(NODE_SUB_ADDR + 0xE0, struct.pack("<i", RES_E0_ADDR - (NODE_SUB_ADDR + 0xE0)))

    # Material dict
    uc.mem_write(RES_E0_ADDR + 0x18, struct.pack("<i", scenario.mat_count))
    uc.mem_write(RES_E0_ADDR + 0x1C, struct.pack("<i", MAT_DICT_ADDR - (RES_E0_ADDR + 0x1C)))
    for m in range(scenario.mat_count):
        slot = MAT_DICT_ADDR + m * 0x10 + 0x28
        uc.mem_write(slot, struct.pack("<i", MAT_STR_ADDR - slot))
    uc.mem_write(MAT_STR_ADDR, struct.pack("<i", 0))

    # Item for mgr_byte3 != 0
    uc.mem_write(ITEM_LIST_ADDR, struct.pack("<I", ITEM_OBJ_ADDR))
    uc.mem_write(ITEM_OBJ_ADDR + 0x08, struct.pack("<I", ITEM_SUB_ADDR))
    uc.mem_write(ITEM_OBJ_ADDR + 0x20, struct.pack("<I", 0xCAFEBABE))
    uc.mem_write(ITEM_SUB_ADDR + 0x2A4, struct.pack("<I", 0xCAFEBABE))

    # Group
    uc.mem_write(GROUP_ADDR + 0x0C, struct.pack("<I", NODE_BASE_ADDR if scenario.group_has_root else 0))
    uc.mem_write(GROUP_ADDR + 0x10, struct.pack("<I", 0x777))
    uc.mem_write(GROUP_ADDR + 0x14, struct.pack("<IIII", ALLOCATOR_ADDR, GROUP_BUF_ADDR, GROUP_BUF_ADDR, 0x40000008))

    uc.mem_write(MODELS_ALLOC_ADDR, b"\xAA" * 0x40)
    uc.mem_write(VEC_BUF_ADDR, b"\x00" * 0x40)
    uc.mem_write(GROUP_BUF_ADDR, b"\x00" * 0x40)

    for addr in ARM_CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_ARM)

    create_idx = 0
    bind_idx = 0
    trace: list[dict[str, Any]] = []

    def on_get_type(uc_inst: unicorn.Uc, _addr: int, _sz: int, _ud: Any) -> None:
        uc_inst.reg_write(A.UC_ARM_REG_R0, TYPE_LEAF_ADDR)

    def on_free(uc_inst: unicorn.Uc, _addr: int, _sz: int, _ud: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        trace.append({"fn": "Alloc_Free", "alloc": r0, "ptr": r1})

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal create_idx, bind_idx
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)

        if address in (FN_2A691C, FN_2A671C, FN_2A65A8):
            trace.append({"fn": hex(address), "holder": r0, "flag": r1})
        elif address == FN_GET_CTX_A:
            trace.append({"fn": "GetCtxA"})
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x11110001)
        elif address == FN_GET_CTX_B:
            trace.append({"fn": "GetCtxB"})
            uc_inst.reg_write(A.UC_ARM_REG_R0, ALLOCATOR_ADDR)
        elif address == FN_RES_BIND_SHADER:
            trace.append({"fn": "Res_BindShader", "holder": r0, "ctx": r1, "raw": r2})
            ret = scenario.bind_ret if bind_idx == 0 else 0
            bind_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif address == FN_ASD_MEM_ALLOC:
            flag = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
            trace.append({"fn": "AsdMem_Alloc", "a0": r0, "a1": r1, "a2": r2, "size": r3, "flag": flag})
            uc_inst.reg_write(A.UC_ARM_REG_R0, MODELS_ALLOC_ADDR)
        elif address == FN_CREATE_FROM_SRC:
            desc = bytes(uc_inst.mem_read(r0, 0x20))
            trace.append({"fn": "CreateFromSrc", "desc_hex": desc.hex(), "a1": r1, "target": r2, "ctx_a": r3})
            node = NODE_BASE_ADDR + create_idx * 0x200
            create_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, node)
        elif address == FN_CREATE_RAW:
            desc = bytes(uc_inst.mem_read(r0, 0x25))
            trace.append({"fn": "CreateRaw", "desc_hex": desc.hex(), "ctx_b": r1, "ctx_a": r2})
            node = NODE_BASE_ADDR + create_idx * 0x200
            create_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, node)
        elif address == FN_14E9F4:
            trace.append({"fn": "Fn_14E9F4", "model": r0})
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1 if scenario.any_14e9f4 else 0)
        elif address == FN_VEC_RESERVE:
            trace.append({"fn": "Vec_Reserve", "new_cap": r1})
            uc_inst.mem_write(r0 + 0x04, struct.pack("<II", VEC_BUF_ADDR, VEC_BUF_ADDR))
            uc_inst.mem_write(r0 + 0x0C, struct.pack("<I", 0x40000000 | r1))
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1)
        elif address == FN_1524D0:
            trace.append({"fn": "Fn_1524D0", "ptr": r0, "fill": r1})
            hval = r1 & 0xFFFF
            uc_inst.mem_write(r0, struct.pack("<HHH", hval, hval, hval))
        elif address == FN_STRLEN:
            s = read_cstr(uc_inst, r0)
            trace.append({"fn": "StrLen", "str": s})
            uc_inst.reg_write(A.UC_ARM_REG_R0, len(s))
        elif address == FN_STRNCMP:
            s = read_cstr(uc_inst, r1)
            trace.append({"fn": "StrNCmp", "target": s, "len": r2})
            target_names = [read_cstr(uc_inst, struct.unpack("<I", uc_inst.mem_read(GLOBAL_NAMES + k * 4, 4))[0]) for k in range(3)]
            match = (scenario.match_name_idx >= 0 and s == target_names[scenario.match_name_idx])
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0 if match else 1)
        elif address == FN_DICT_FIND:
            s = read_cstr(uc_inst, r1)
            trace.append({"fn": "Dict_Find", "name": s, "len": r2})
            uc_inst.reg_write(A.UC_ARM_REG_R0, MAT_DICT_ADDR + 0x1C + 2 * 0x10)
        elif address == FN_150158:
            trace.append({"fn": "Fn_150158", "a": r0, "b": r1})
        elif address == FN_2AF604:
            trace.append({"fn": "Fn_2AF604", "root": r0, "node": r1})
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)

    uc.hook_add(unicorn.UC_HOOK_CODE, on_get_type, begin=STUB_GET_TYPE, end=STUB_GET_TYPE)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_free, begin=STUB_ALLOC_FREE, end=STUB_ALLOC_FREE)
    for addr in ARM_CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, HOLDER_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, OUT_WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.flags & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, SRC_ADDR if scenario.has_src else 0)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = INJECT_ADDR if cand_code is not None else FUNC_ADDR
    error = None
    try:
        uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)
    except unicorn.UcError as exc:
        error = f"{type(exc).__name__}: {exc}"

    end_pc = uc.reg_read(A.UC_ARM_REG_PC)
    end_sp = uc.reg_read(A.UC_ARM_REG_SP)
    callee_after = [uc.reg_read(r) for r in CALLEE_REGS]
    vfp_after = [uc.reg_read(r) for r in VFP_CALLEE_REGS]
    abi_ok = (
        error is None
        and end_pc == RETURN_ADDR
        and end_sp == SP_INIT
        and callee_after == CALLEE_SENTINELS
        and vfp_after == VFP_CALLEE_SENTINELS
    )

    out_work = bytes(uc.mem_read(OUT_WORK_ADDR, 0x34))
    models_mem = bytes(uc.mem_read(MODELS_ALLOC_ADDR, 0x10))
    mgr_40 = struct.unpack("<I", uc.mem_read(GLOBAL_MODEL_MGR + 0x40, 4))[0]
    item_20 = struct.unpack("<I", uc.mem_read(ITEM_OBJ_ADDR + 0x20, 4))[0]
    item_2a4 = struct.unpack("<I", uc.mem_read(ITEM_SUB_ADDR + 0x2A4, 4))[0]
    group_vec = bytes(uc.mem_read(GROUP_ADDR + 0x14, 0x10))
    group_buf = bytes(uc.mem_read(GROUP_BUF_ADDR, 0x10))
    node_0cs = [
        struct.unpack("<I", uc.mem_read(NODE_BASE_ADDR + i * 0x200 + 0x0C, 4))[0]
        for i in range(max(1, scenario.model_count))
    ]

    return {
        "error": error,
        "abi_ok": abi_ok,
        "end_pc": hex(end_pc),
        "end_sp": hex(end_sp),
        "out_work_hex": out_work.hex(),
        "models_hex": models_mem.hex(),
        "mgr_40": mgr_40,
        "item_20": item_20,
        "item_2a4": item_2a4,
        "group_vec_hex": group_vec.hex(),
        "group_buf_hex": group_buf.hex(),
        "node_0cs": node_0cs,
        "trace": trace,
    }


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario("flags_base_raw_single", 0x38, False, 0, 1, 0, False, 0x40000092, 1, 0, False),
        Scenario("flags_alt_src_fallback_bind", 0x1C0, True, 0x80000002, 2, 1, True, 0x40000092, 2, 1, True),
        Scenario("zero_models_no_loop", 0x0, False, 0, 0, 0, False, 0x40000092, 0, -1, False),
        Scenario("no_material_match_and_bind_noneg", 0x08, False, 0x00000002, 2, 0, True, 0x40000092, 1, -1, False),
        Scenario("match_third_name_with_root", 0x90, True, 0x80000000, 1, 1, False, 0x40000092, 1, 2, True),
    ]
    rng = random.Random(seed)
    for idx in range(random_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                flags=rng.randint(0, 0x1FF),
                has_src=rng.choice([False, True]),
                bind_ret=rng.choice([0, 0x80000002, 0x80000000, 0x00000002]),
                model_count=rng.randint(1, 3),
                mgr_byte3=rng.choice([0, 1]),
                any_14e9f4=rng.choice([False, True]),
                node0_bits=0x40000092,
                mat_count=rng.randint(0, 2),
                match_name_idx=rng.choice([-1, 0, 1, 2]),
                group_has_root=rng.choice([False, True]),
            )
        )
    return scenarios


def compare_runs(orig: dict[str, Any], cand: dict[str, Any]) -> tuple[bool, list[str]]:
    diffs: list[str] = []
    for key in (
        "out_work_hex",
        "models_hex",
        "mgr_40",
        "item_20",
        "item_2a4",
        "group_vec_hex",
        "group_buf_hex",
        "node_0cs",
        "trace",
    ):
        if orig[key] != cand[key]:
            diffs.append(key)
    return len(diffs) == 0, diffs


def run_negative_controls(image: bytes, base_source: str) -> list[dict[str, Any]]:
    base_scen = Scenario("neg_base", 0x1C0, True, 0x80000002, 2, 1, True, 0x40000092, 2, 1, True)
    mutants: list[tuple[str, str, str, Scenario]] = [
        (
            "wrong_flag_alt_constant",
            "constexpr u32 kFlagAlt = 0x02030000u;",
            "constexpr u32 kFlagAlt = 0x02040000u;",
            base_scen,
        ),
        (
            "drop_bind_fallback_bit2",
            "if ((bind_ret & 0x80000000u) != 0u && (bind_ret & 0x02u) != 0u) {",
            "if ((bind_ret & 0x80000000u) != 0u) {",
            Scenario("neg_bind", 0, False, 0x80000000, 1, 0, False, 0x40000092, 0, -1, False),
        ),
        (
            "wrong_out_work_flag_or",
            "out_work->flags |= 2u;",
            "out_work->flags |= 4u;",
            base_scen,
        ),
        (
            "skip_mgr_counter_inc",
            "        *counter += 1u;\n",
            "",
            base_scen,
        ),
        (
            "skip_item_2a4_clear",
            "            *reinterpret_cast<u32*>(item_sub + 0x2A4) = 0u;\n",
            "",
            base_scen,
        ),
        (
            "wrong_group_id_write",
            "*reinterpret_cast<u32*>(node + 0x0C) = group->group_id;",
            "*reinterpret_cast<u32*>(node + 0x0C) = 0u;",
            base_scen,
        ),
    ]

    results: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        for name, target, replacement, scenario in mutants:
            if base_source.count(target) != 1:
                raise RuntimeError(f"mutant anchor not unique for {name}: {target!r}")
            mut_path = Path(tmp) / f"{name}.cpp"
            mut_path.write_text(base_source.replace(target, replacement), encoding="utf-8")
            mut_code, mut_rodata, _ = compile_candidate(mut_path)
            orig = execute_case(image, None, b"", scenario)
            mut = execute_case(image, mut_code, mut_rodata, scenario)
            parity_ok, diffs = compare_runs(orig, mut)
            detected = (not parity_ok) or (not mut["abi_ok"])
            results.append({"name": name, "detected": detected, "diffs": diffs})
    return results


def run(
    image_path: Path,
    output_dir: Path,
    seed: int = 19,
    cases: int = 4,
    overwrite: bool = False,
) -> dict[str, Any]:
    if output_dir.exists() and any(output_dir.iterdir()) and not overwrite:
        raise FileExistsError(f"output directory not empty: {output_dir}")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    image_sha = hashlib.sha256(image).hexdigest()
    if image_sha != REFERENCE_SHA256:
        raise RuntimeError(f"code.bin SHA-256 mismatch: {image_sha} != {REFERENCE_SHA256}")

    cand_code, cand_rodata, meta = compile_candidate()
    scenarios = build_scenarios(seed=seed, random_cases=cases)

    case_results: list[dict[str, Any]] = []
    all_passed = True
    for scenario in scenarios:
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)
        parity_ok, diffs = compare_runs(orig, cand)
        abi_ok = bool(orig["abi_ok"] and cand["abi_ok"])
        passed = bool(parity_ok and abi_ok)
        all_passed = all_passed and passed
        case_results.append(
            {
                "label": scenario.label,
                "orig_abi_ok": orig["abi_ok"],
                "cand_abi_ok": cand["abi_ok"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "diffs": diffs,
                "passed": passed,
                "orig_error": orig["error"],
                "cand_error": cand["error"],
            }
        )

    neg_results = run_negative_controls(image, SOURCE.read_text(encoding="utf-8"))
    neg_passed = all(r["detected"] for r in neg_results)

    report = {
        "address": hex(FUNC_ADDR),
        "end_address": hex(FUNC_END),
        "orig_size_bytes": ORIG_SIZE,
        "image_sha256": image_sha,
        **meta,
        "direct": {
            "cases": len(case_results),
            "passed": all_passed,
            "results": case_results,
        },
        "negative_controls": neg_results,
        "passed": bool(all_passed and neg_passed),
    }

    (output_dir / "report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=19)
    parser.add_argument("--cases", type=int, default=4)
    parser.add_argument("--overwrite", action="store_true")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    report = run(
        image_path=args.image,
        output_dir=args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "address": report["address"],
                "candidate_size_bytes": report["candidate_size_bytes"],
                "rodata_size_bytes": report["rodata_size_bytes"],
                "cases": report["direct"]["cases"],
                "mutants_detected": sum(1 for r in report["negative_controls"] if r["detected"]),
                "mutants_total": len(report["negative_controls"]),
                "passed": report["passed"],
            },
            indent=2,
        )
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
