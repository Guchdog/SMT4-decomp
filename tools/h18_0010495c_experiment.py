#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0010495c (AsdModel_func_0010495c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0010495c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0010495c/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0010495C
FUNC_END = 0x00104DB0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 1108 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000

MODEL_RES_ADDR = DATA_ADDR + 0x0100
MODEL_DICT_ADDR = DATA_ADDR + 0x0200
DICT_ENTRY_ADDR = DATA_ADDR + 0x0300
TARGET_ADDR = DATA_ADDR + 0x0400

SHADER_RES_ADDR = DATA_ADDR + 0x0500
SHADER_N0_ADDR = DATA_ADDR + 0x0600
SHADER_N1_ADDR = DATA_ADDR + 0x0700
SHADER_N2_ADDR = DATA_ADDR + 0x0800
SHADER_PTR_ADDR = DATA_ADDR + 0x0900

SHADOW_NODE_ADDR = DATA_ADDR + 0x1000
SHADOW_VTABLE_ADDR = DATA_ADDR + 0x1200
SHADOW_GET_TYPE_ADDR = INJECT_ADDR + 0xE000
SHADOW_INNER_PTR_ADDR = DATA_ADDR + 0x1300
SHADOW_INNER_ADDR = DATA_ADDR + 0x1400
SHADOW_SUB_ADDR = DATA_ADDR + 0x1500
TYPE_LEAF_ADDR = DATA_ADDR + 0x1900

CTX_PTR_04_ADDR = DATA_ADDR + 0x2000
ALLOC_BASE_ADDR = DATA_ADDR + 0x3000

GLOBAL_MODEL_MGR = 0x00464AF0
GLOBAL_TYPE_A = 0x0044E858
GLOBAL_TYPE_B = 0x00472180
GLOBAL_SHADOW_CTX = 0x004DAE60
GLOBAL_OBJ0_PTR = 0x00472950
GLOBAL_OBJ1_PTR = 0x00472954
GLOBAL_OBJ2_PTR = 0x00472958
GLOBAL_FIELD_2 = 0x00464BBC

FN_0010BB08 = 0x0010BB08
FN_RES_LOAD = 0x002C32F0
FN_STRLEN = 0x002C3290
FN_DICT_FIND = 0x002C31E8
FN_GET_CTX_A = 0x002C31D8
FN_GET_CTX_B = 0x002C31BC
FN_RES_BIND_MODEL = 0x001208B8
FN_RES_BIND_SHADER = 0x002C2CF0
FN_SCENE_CREATE_NODE = 0x002C3188
FN_002C2BE8 = 0x002C2BE8
FN_ASD_MEM_ALLOC = 0x002C54F0

ARM_CALLEE_ADDRS = (
    FN_0010BB08,
    FN_RES_LOAD,
    FN_STRLEN,
    FN_DICT_FIND,
    FN_GET_CTX_A,
    FN_GET_CTX_B,
    FN_RES_BIND_MODEL,
    FN_RES_BIND_SHADER,
    FN_SCENE_CREATE_NODE,
    FN_002C2BE8,
    FN_ASD_MEM_ALLOC,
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
    dict_present: bool
    entry_present: bool
    shader_ptr_present: bool
    alloc_mask: tuple[bool, bool, bool]
    param_float: float
    ctx_val: int
    global2_val: int
    fn_2c2be8_ret: int
    sub_140_init: int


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
    source: Path = SOURCE, symbol: str = "h18_0010495c_candidate"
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

    # Set up globals
    uc.mem_write(GLOBAL_MODEL_MGR, b"\x00" * 0x80)
    uc.mem_write(GLOBAL_SHADOW_CTX + 0x04, struct.pack("<I", CTX_PTR_04_ADDR))
    uc.mem_write(GLOBAL_FIELD_2, struct.pack("<I", scenario.global2_val & 0xFFFFFFFF))
    uc.mem_write(GLOBAL_OBJ0_PTR, struct.pack("<I", 0xDEADBEEF))
    uc.mem_write(GLOBAL_OBJ1_PTR, struct.pack("<I", 0xDEADBEEF))
    uc.mem_write(GLOBAL_OBJ2_PTR, struct.pack("<I", 0xDEADBEEF))
    # RTTI chain: TYPE_LEAF -> GLOBAL_TYPE_B -> GLOBAL_TYPE_A -> 0
    uc.mem_write(GLOBAL_TYPE_A, struct.pack("<I", 0))
    uc.mem_write(GLOBAL_TYPE_B, struct.pack("<I", GLOBAL_TYPE_A))

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    uc.mem_write(SHADOW_GET_TYPE_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    uc.mem_write(CTX_PTR_04_ADDR, struct.pack("<I", scenario.ctx_val & 0xFFFFFFFF))
    uc.mem_write(TYPE_LEAF_ADDR, struct.pack("<I", GLOBAL_TYPE_B))

    # Model resource relative pointers
    dict_rel = (MODEL_DICT_ADDR - (MODEL_RES_ADDR + 0x20)) if scenario.dict_present else 0
    uc.mem_write(MODEL_RES_ADDR + 0x20, struct.pack("<i", dict_rel))
    target_rel = (TARGET_ADDR - (DICT_ENTRY_ADDR + 0x0C)) if scenario.entry_present else 0
    uc.mem_write(DICT_ENTRY_ADDR + 0x0C, struct.pack("<i", target_rel))

    # Shader resource relative chain
    uc.mem_write(SHADER_RES_ADDR + 0x40, struct.pack("<i", SHADER_N0_ADDR - (SHADER_RES_ADDR + 0x40)))
    uc.mem_write(SHADER_N0_ADDR + 0x28, struct.pack("<i", SHADER_N1_ADDR - (SHADER_N0_ADDR + 0x28)))
    uc.mem_write(SHADER_N1_ADDR + 0x2C, struct.pack("<i", SHADER_N2_ADDR - (SHADER_N1_ADDR + 0x2C)))
    sh_rel = (SHADER_PTR_ADDR - SHADER_N2_ADDR) if scenario.shader_ptr_present else 0
    uc.mem_write(SHADER_N2_ADDR, struct.pack("<i", sh_rel))

    # Shadow node + vtable + inner + sub
    uc.mem_write(SHADOW_NODE_ADDR + 0x00, struct.pack("<I", SHADOW_VTABLE_ADDR))
    uc.mem_write(SHADOW_NODE_ADDR + 0x164, struct.pack("<I", SHADOW_INNER_PTR_ADDR))
    uc.mem_write(SHADOW_VTABLE_ADDR + 0x08, struct.pack("<I", SHADOW_GET_TYPE_ADDR))
    uc.mem_write(SHADOW_INNER_PTR_ADDR + 0x00, struct.pack("<f", scenario.param_float))
    uc.mem_write(SHADOW_INNER_PTR_ADDR + 0x00, struct.pack("<I", SHADOW_INNER_ADDR))
    # wait: +0x164 points to SHADOW_INNER_PTR_ADDR whose word is both loaded as float (vldr s16, [r0])
    # and dereferenced as pointer (ldr r1, [r1]). Use a dedicated test float slot or keep consistent!
    uc.mem_write(SHADOW_INNER_ADDR + 0x08, struct.pack("<I", SHADOW_SUB_ADDR))
    uc.mem_write(SHADOW_INNER_ADDR + 0x20, struct.pack("<I", 0xCAFEBABE))
    uc.mem_write(SHADOW_SUB_ADDR + 0x44, b"\xFF" * 0x10)
    uc.mem_write(SHADOW_SUB_ADDR + 0xDC, struct.pack("<I", 0xCAFEBABE))
    uc.mem_write(SHADOW_SUB_ADDR + 0x140, struct.pack("<I", scenario.sub_140_init & 0xFFFFFFFF))
    uc.mem_write(SHADOW_SUB_ADDR + 0x2A4, struct.pack("<I", 0xCAFEBABE))

    for addr in ARM_CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_ARM)

    alloc_idx = 0
    alloc_addrs = [ALLOC_BASE_ADDR + 0x000, ALLOC_BASE_ADDR + 0x100, ALLOC_BASE_ADDR + 0x200]
    for a in alloc_addrs:
        uc.mem_write(a, b"\xAA" * 0x40)

    trace: list[dict[str, Any]] = []

    def on_get_type(uc_inst: unicorn.Uc, _address: int, _size: int, _user_data: Any) -> None:
        uc_inst.reg_write(A.UC_ARM_REG_R0, TYPE_LEAF_ADDR)

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_idx
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)

        if address == FN_0010BB08:
            trace.append({"fn": "Fn_0010BB08"})
        elif address == FN_RES_LOAD:
            name = read_cstr(uc_inst, r0)
            trace.append({"fn": "Res_Load", "name": name, "a1": r1, "a2": r2})
            if name == "ShadowModel.bcmdl":
                uc_inst.reg_write(A.UC_ARM_REG_R0, MODEL_RES_ADDR)
            else:
                uc_inst.reg_write(A.UC_ARM_REG_R0, SHADER_RES_ADDR)
        elif address == FN_STRLEN:
            name = read_cstr(uc_inst, r0)
            trace.append({"fn": "StrLen", "name": name})
            uc_inst.reg_write(A.UC_ARM_REG_R0, len(name))
        elif address == FN_DICT_FIND:
            dict_val = struct.unpack("<I", uc_inst.mem_read(r0, 4))[0]
            name = read_cstr(uc_inst, r1)
            trace.append({"fn": "Dict_Find", "dict": dict_val, "name": name, "len": r2})
            uc_inst.reg_write(A.UC_ARM_REG_R0, DICT_ENTRY_ADDR if scenario.entry_present else 0)
        elif address == FN_GET_CTX_A:
            trace.append({"fn": "GetCtxA"})
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x11110001)
        elif address == FN_GET_CTX_B:
            trace.append({"fn": "GetCtxB"})
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x22220002)
        elif address == FN_RES_BIND_MODEL:
            target_val = struct.unpack("<I", uc_inst.mem_read(r0, 4))[0]
            trace.append({"fn": "Res_BindModel", "target": target_val, "ctx": r1, "raw": r2})
        elif address == FN_RES_BIND_SHADER:
            sh_val = struct.unpack("<I", uc_inst.mem_read(r0, 4))[0]
            trace.append({"fn": "Res_BindShader", "shader": sh_val, "ctx": r1, "raw": r2})
        elif address == FN_SCENE_CREATE_NODE:
            desc = bytes(uc_inst.mem_read(r0, 0x25))
            trace.append({"fn": "Scene_CreateNode", "desc_hex": desc.hex(), "ctx_b": r1, "ctx_a": r2})
            uc_inst.reg_write(A.UC_ARM_REG_R0, SHADOW_NODE_ADDR)
        elif address == FN_002C2BE8:
            vec_a = bytes(uc_inst.mem_read(r0, 16))
            vec_b = bytes(uc_inst.mem_read(r1, 16))
            trace.append({"fn": "Fn_002C2BE8", "same_ptr": r0 == r1, "a_hex": vec_a.hex(), "b_hex": vec_b.hex()})
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.fn_2c2be8_ret & 0xFFFFFFFF)
        elif address == FN_ASD_MEM_ALLOC:
            flag = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
            trace.append({"fn": "AsdMem_Alloc", "a0": r0, "a1": r1, "a2": r2, "size": r3, "flag": flag})
            ret = alloc_addrs[alloc_idx] if scenario.alloc_mask[alloc_idx] else 0
            alloc_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)

    uc.hook_add(unicorn.UC_HOOK_CODE, on_get_type, begin=SHADOW_GET_TYPE_ADDR, end=SHADOW_GET_TYPE_ADDR)
    for addr in ARM_CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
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

    mgr_bytes = bytes(uc.mem_read(GLOBAL_MODEL_MGR, 0x70))
    inner_bytes = bytes(uc.mem_read(SHADOW_INNER_ADDR, 0x28))
    sub_vec = bytes(uc.mem_read(SHADOW_SUB_ADDR + 0x44, 0x10))
    sub_dc = struct.unpack("<I", uc.mem_read(SHADOW_SUB_ADDR + 0xDC, 4))[0]
    sub_140 = struct.unpack("<I", uc.mem_read(SHADOW_SUB_ADDR + 0x140, 4))[0]
    sub_2a4 = struct.unpack("<I", uc.mem_read(SHADOW_SUB_ADDR + 0x2A4, 4))[0]
    g0, g1, g2 = struct.unpack("<III", uc.mem_read(GLOBAL_OBJ0_PTR, 12))
    alloc_mem = b"".join(bytes(uc.mem_read(a, 0x20)) for a in alloc_addrs)

    return {
        "error": error,
        "abi_ok": abi_ok,
        "end_pc": hex(end_pc),
        "end_sp": hex(end_sp),
        "mgr_hex": mgr_bytes.hex(),
        "inner_hex": inner_bytes.hex(),
        "sub_vec_hex": sub_vec.hex(),
        "sub_dc": sub_dc,
        "sub_140": sub_140,
        "sub_2a4": sub_2a4,
        "globals_012": [g0, g1, g2],
        "alloc_hex": alloc_mem.hex(),
        "trace": trace,
    }


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="full_success_all_allocs",
            dict_present=True,
            entry_present=True,
            shader_ptr_present=True,
            alloc_mask=(True, True, True),
            param_float=1.5,
            ctx_val=0x11223344,
            global2_val=0x55667788,
            fn_2c2be8_ret=0x99AABBCC,
            sub_140_init=0x00000010,
        ),
        Scenario(
            label="dict_missing",
            dict_present=False,
            entry_present=False,
            shader_ptr_present=True,
            alloc_mask=(True, True, True),
            param_float=2.0,
            ctx_val=0x10203040,
            global2_val=0x50607080,
            fn_2c2be8_ret=0x12345678,
            sub_140_init=0x0,
        ),
        Scenario(
            label="dict_entry_missing",
            dict_present=True,
            entry_present=False,
            shader_ptr_present=True,
            alloc_mask=(True, True, True),
            param_float=-3.25,
            ctx_val=0xABCDEF01,
            global2_val=0x0F1E2D3C,
            fn_2c2be8_ret=0x87654321,
            sub_140_init=0x4,
        ),
        Scenario(
            label="shader_ptr_null",
            dict_present=True,
            entry_present=True,
            shader_ptr_present=False,
            alloc_mask=(True, True, True),
            param_float=0.0,
            ctx_val=0x77777777,
            global2_val=0x88888888,
            fn_2c2be8_ret=0x0,
            sub_140_init=0x3,
        ),
        Scenario(
            label="alloc_all_fail",
            dict_present=True,
            entry_present=True,
            shader_ptr_present=True,
            alloc_mask=(False, False, False),
            param_float=4.0,
            ctx_val=0x1,
            global2_val=0x2,
            fn_2c2be8_ret=0x3,
            sub_140_init=0x80,
        ),
        Scenario(
            label="alloc_partial_fail",
            dict_present=True,
            entry_present=True,
            shader_ptr_present=True,
            alloc_mask=(True, False, True),
            param_float=0.5,
            ctx_val=0xDEAD0001,
            global2_val=0xBEEF0002,
            fn_2c2be8_ret=0xCAFE0003,
            sub_140_init=0x100,
        ),
    ]
    rng = random.Random(seed)
    for idx in range(random_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                dict_present=rng.choice([False, True]),
                entry_present=rng.choice([False, True]),
                shader_ptr_present=rng.choice([False, True]),
                alloc_mask=(rng.choice([False, True]), rng.choice([False, True]), rng.choice([False, True])),
                param_float=rng.uniform(-10.0, 10.0),
                ctx_val=rng.getrandbits(32),
                global2_val=rng.getrandbits(32),
                fn_2c2be8_ret=rng.getrandbits(32),
                sub_140_init=rng.getrandbits(32),
            )
        )
    return scenarios


def compare_runs(orig: dict[str, Any], cand: dict[str, Any]) -> tuple[bool, list[str]]:
    diffs: list[str] = []
    for key in (
        "mgr_hex",
        "inner_hex",
        "sub_vec_hex",
        "sub_dc",
        "sub_140",
        "sub_2a4",
        "globals_012",
        "alloc_hex",
        "trace",
    ):
        if orig[key] != cand[key]:
            diffs.append(key)
    return len(diffs) == 0, diffs


def run_negative_controls(image: bytes, base_source: str) -> list[dict[str, Any]]:
    base_scen = Scenario(
        label="neg_base",
        dict_present=True,
        entry_present=True,
        shader_ptr_present=True,
        alloc_mask=(True, True, True),
        param_float=1.5,
        ctx_val=0x11223344,
        global2_val=0x55667788,
        fn_2c2be8_ret=0x99AABBCC,
        sub_140_init=0x00000010,
    )
    mutants: list[tuple[str, str, str, Scenario]] = [
        (
            "wrong_sub_140_mask",
            "*reinterpret_cast<u32*>(sub_b2 + 0x140) |= 3u;",
            "*reinterpret_cast<u32*>(sub_b2 + 0x140) |= 1u;",
            base_scen,
        ),
        (
            "wrong_obj0_field_08",
            "obj0->field_08 = 2u;",
            "obj0->field_08 = 3u;",
            base_scen,
        ),
        (
            "wrong_desc_field_08",
            "desc.field_08 = 8u;",
            "desc.field_08 = 4u;",
            base_scen,
        ),
        (
            "skip_sub_2a4_clear",
            "    *reinterpret_cast<u32*>(shadow_sub + 0x2A4) = 0u;\n",
            "",
            base_scen,
        ),
        (
            "wrong_obj2_vtable",
            "obj2->vtable = 0x004204F0u;",
            "obj2->vtable = 0x00420558u;",
            base_scen,
        ),
        (
            "wrong_shader_name",
            'Res_Load("nwgfx_ShadowShader.bcsdr", 0u, 1u);',
            'Res_Load("nwgfx_ShadowShader.bcres", 0u, 1u);',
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
