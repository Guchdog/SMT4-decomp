#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00310124 (AsdCamera_func_00310124)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00310124_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00310124-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x00310124
FUNC_END = 0x00310448
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 804 bytes

TYPE_44E858 = 0x0044E858
TYPE_44E820 = 0x0044E820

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

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_RES_GET_CONTEXT = 0x002C31BC
ASD_RES_GET_DEVICE = 0x002C31D8
ASD_RES_CREATE = 0x002C3188
ASD_ANIM_CREATE_TRACK = 0x002A6108
ASD_ANIM_SETUP_TRACK = 0x002A5CA4
ASD_SCENE_MATCH_TRACK = 0x00245478

STUB_BASE = INJECT_ADDR + 0xE000
STUB_CREATED_GET_TYPE = STUB_BASE + 0x00
STUB_RES_ALLOC_OBJECT = STUB_BASE + 0x10
STUB_TRACK_BIND = STUB_BASE + 0x20
STUB_TRACK_EVALUATE = STUB_BASE + 0x30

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
    A.UC_ARM_REG_D13,
    A.UC_ARM_REG_D14,
    A.UC_ARM_REG_D15,
]
VFP_CALLEE_SENTINELS = [0x3FF0000000000008 + i * 0x0010000000000001 for i in range(8)]

ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_RES_GET_CONTEXT: "AsdRes_GetContext",
    ASD_RES_GET_DEVICE: "AsdRes_GetDevice",
    ASD_RES_CREATE: "AsdRes_Create",
    ASD_ANIM_CREATE_TRACK: "AsdAnim_CreateTrack",
    ASD_ANIM_SETUP_TRACK: "AsdAnim_SetupTrack",
    ASD_SCENE_MATCH_TRACK: "AsdScene_MatchTrack",
    STUB_CREATED_GET_TYPE: "Created_GetType",
    STUB_RES_ALLOC_OBJECT: "Context_AllocObject",
    STUB_TRACK_BIND: "Track_Bind",
    STUB_TRACK_EVALUATE: "Track_Evaluate",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


def f32_to_u32(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def u32_to_f32(bits: int) -> float:
    return struct.unpack("<f", struct.pack("<I", bits & 0xFFFFFFFF))[0]


@dataclass(frozen=True)
class Scenario:
    label: str
    entry_count: int
    has_entry_rel: bool
    has_anim_source: bool
    node_count: int
    has_node_rel: bool
    duration: float
    param_a: float
    param_b: float
    initial_current: float
    match_track_ret: int
    grid_begin: int
    grid_end: int
    grid_rows: int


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
    source: Path = SOURCE, symbol: str = "h18_00310124_candidate"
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

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    # Set up multi-hop type chain: child_type_addr -> TYPE_44E858 -> TYPE_44E820 -> 0
    child_type_addr = DATA_ADDR + 0x1180
    uc.mem_write(child_type_addr, struct.pack("<I", TYPE_44E858))
    uc.mem_write(TYPE_44E858, struct.pack("<I", TYPE_44E820))
    uc.mem_write(TYPE_44E820, struct.pack("<I", 0))

    # Fixed data layout in DATA_ADDR
    scene_addr = DATA_ADDR + 0x0100
    entry_table_addr = DATA_ADDR + 0x0400
    node_table_addr = DATA_ADDR + 0x0800
    context_addr = DATA_ADDR + 0x1000
    context_vtable_addr = DATA_ADDR + 0x1040
    device_addr = DATA_ADDR + 0x1080
    owner_addr = DATA_ADDR + 0x1200
    owner_vtable_addr = DATA_ADDR + 0x1500
    grid_addr = DATA_ADDR + 0x1600
    cells_addr = DATA_ADDR + 0x1700
    anim_source_addr = DATA_ADDR + 0x1800
    clip_addr = DATA_ADDR + 0x1840
    track_vtable_addr = DATA_ADDR + 0x1900

    # Scene (+0x44 entry_count, +0x48 entry_rel, +0x7C node_count, +0x80 node_rel)
    uc.mem_write(scene_addr, b"\x00" * 0x100)
    struct.pack_into("<I", buf := bytearray(0x100), 0x44, scenario.entry_count)
    if scenario.has_entry_rel:
        struct.pack_into("<I", buf, 0x48, entry_table_addr - (scene_addr + 0x48))
    struct.pack_into("<i", buf, 0x7C, scenario.node_count)
    if scenario.has_node_rel:
        struct.pack_into("<I", buf, 0x80, node_table_addr - (scene_addr + 0x80))
    uc.mem_write(scene_addr, bytes(buf))

    # Entry table: 0x1C header + entry_count * 0x10 bytes
    for idx in range(max(scenario.entry_count, 0)):
        entry_off = entry_table_addr + 0x1C + idx * 0x10
        payload_addr = DATA_ADDR + 0x2000 + idx * 0x40
        uc.mem_write(payload_addr, struct.pack("<I", 0xCAFE0000 + idx))
        uc.mem_write(entry_off + 0x0C, struct.pack("<I", payload_addr - (entry_off + 0x0C)))

    # Node table: node_count * 0x10 bytes, each has relptr at +0x28
    for idx in range(max(scenario.node_count, 0)):
        table_entry = node_table_addr + idx * 0x10
        node_payload = DATA_ADDR + 0x2400 + idx * 0x40
        uc.mem_write(node_payload, struct.pack("<I", 0xBEEF0000 + idx))
        uc.mem_write(table_entry + 0x28, struct.pack("<I", node_payload - (table_entry + 0x28)))

    # Context + vtable[2]
    uc.mem_write(context_addr, struct.pack("<I", context_vtable_addr))
    uc.mem_write(context_vtable_addr + 8, struct.pack("<I", STUB_RES_ALLOC_OBJECT))

    # Owner (+0x00 vtable, +0x28 grid, +0x268 source)
    uc.mem_write(owner_addr, b"\x00" * 0x280)
    uc.mem_write(owner_addr, struct.pack("<I", owner_vtable_addr))
    uc.mem_write(owner_vtable_addr + 8, struct.pack("<I", STUB_CREATED_GET_TYPE))
    uc.mem_write(owner_addr + 0x28, struct.pack("<I", grid_addr))
    uc.mem_write(
        owner_addr + 0x268,
        struct.pack("<I", anim_source_addr if scenario.has_anim_source else 0),
    )

    # Grid (+0x0C begin, +0x10 end, +0x1C cells, +0x28 rows)
    uc.mem_write(grid_addr, b"\x00" * 0x40)
    uc.mem_write(grid_addr + 0x0C, struct.pack("<I", scenario.grid_begin))
    uc.mem_write(grid_addr + 0x10, struct.pack("<I", scenario.grid_end))
    uc.mem_write(grid_addr + 0x1C, struct.pack("<I", cells_addr))
    uc.mem_write(grid_addr + 0x28, struct.pack("<i", scenario.grid_rows))
    uc.mem_write(cells_addr, struct.pack("<I", 0xDEAD0000))

    # AnimSource (+0x08 clip) -> Clip (+0x10 duration)
    uc.mem_write(anim_source_addr + 0x08, struct.pack("<I", clip_addr))
    uc.mem_write(clip_addr + 0x10, struct.pack("<I", f32_to_u32(scenario.duration)))

    # Track vtable (+0x0C bind)
    uc.mem_write(track_vtable_addr + 0x0C, struct.pack("<I", STUB_TRACK_BIND))

    alloc_cursor = DATA_ADDR + 0x00010000
    anim_addr = 0
    track_addrs: list[int] = []
    trace: list[dict[str, Any]] = []

    def bump_alloc(size: int, fill_byte: int = 0xAA) -> int:
        nonlocal alloc_cursor
        addr = alloc_cursor
        alloc_cursor += ((max(size, 1) + 0x1F) // 0x20) * 0x20
        uc.mem_write(addr, bytes([fill_byte]) * size)
        return addr

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal anim_addr
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_AllocAlign":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            anim_addr = bump_alloc(r3, fill_byte=0xCD)
            uc_inst.reg_write(A.UC_ARM_REG_R0, anim_addr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": anim_addr})
        elif name == "AsdRes_GetContext":
            uc_inst.reg_write(A.UC_ARM_REG_R0, context_addr)
            trace.append({"name": name, "ret": context_addr})
        elif name == "AsdRes_GetDevice":
            uc_inst.reg_write(A.UC_ARM_REG_R0, device_addr)
            trace.append({"name": name, "ret": device_addr})
        elif name == "AsdRes_Create":
            desc_bytes = bytes(uc_inst.mem_read(r0, 0x28))
            src, f04, f08, f0c, f10, f14, f18, f1c, f20, f24 = struct.unpack_from(
                "<IB3xIIIIIIIB3x", desc_bytes, 0
            )
            uc_inst.reg_write(A.UC_ARM_REG_R0, owner_addr)
            trace.append(
                {
                    "name": name,
                    "args": [r1, r2, r3],
                    "desc": [src, f04, f08, f0c, f10, f14, f18, f1c, f20, f24],
                    "ret": owner_addr,
                }
            )
        elif name == "Created_GetType":
            uc_inst.reg_write(A.UC_ARM_REG_R0, child_type_addr)
            trace.append({"name": name, "obj": r0, "ret": child_type_addr})
        elif name == "Context_AllocObject":
            mem = bump_alloc(r1, fill_byte=0x55)
            uc_inst.reg_write(A.UC_ARM_REG_R0, mem)
            trace.append({"name": name, "args": [r0, r1, r2], "ret": mem})
        elif name == "AsdAnim_CreateTrack":
            uc_inst.mem_write(r0, b"\x00" * 0x74)
            uc_inst.mem_write(r0 + 0x00, struct.pack("<I", track_vtable_addr))
            uc_inst.mem_write(
                r0 + 0x38, struct.pack("<I", f32_to_u32(scenario.initial_current))
            )
            uc_inst.mem_write(r0 + 0x44, struct.pack("<I", f32_to_u32(scenario.param_a)))
            uc_inst.mem_write(r0 + 0x48, struct.pack("<I", f32_to_u32(scenario.param_b)))
            uc_inst.mem_write(r0 + 0x4C, struct.pack("<I", STUB_TRACK_EVALUATE))
            uc_inst.mem_write(r0 + 0x50, struct.pack("<I", 0x20003330))
            track_addrs.append(r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, r0)
            trace.append({"name": name, "args": [r0, r1], "ret": r0})
        elif name == "AsdAnim_SetupTrack":
            s0 = struct.unpack("<i", bytes(uc_inst.mem_read(sp, 4)))[0]
            td = bytes(uc_inst.mem_read(r1, 0x10))
            td_src, td_time, td_f08, td_f0c = struct.unpack_from("<IIIB", td, 0)
            trace.append(
                {
                    "name": name,
                    "args": [r0, r2, r3, s0],
                    "desc": [td_src, td_time, td_f08, td_f0c],
                }
            )
        elif name == "Track_Bind":
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "Track_Evaluate":
            s0_bits = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            s1_bits = uc_inst.reg_read(A.UC_ARM_REG_S1) & 0xFFFFFFFF
            s2_bits = uc_inst.reg_read(A.UC_ARM_REG_S2) & 0xFFFFFFFF
            out_val = u32_to_f32(s0_bits) + 2.0 * u32_to_f32(s1_bits) + 4.0 * u32_to_f32(s2_bits) + 0.5
            out_bits = f32_to_u32(out_val)
            uc_inst.reg_write(A.UC_ARM_REG_S0, out_bits)
            trace.append(
                {
                    "name": name,
                    "arg": r0,
                    "s0_s2": [s0_bits, s1_bits, s2_bits],
                    "ret_bits": out_bits,
                }
            )
        elif name == "AsdScene_MatchTrack":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.match_track_ret & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0, r1], "ret": scenario.match_track_ret})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scene_addr)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d15 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    anim_bytes = bytes(uc.mem_read(anim_addr, 0x18)) if anim_addr else b""
    tracks_bytes = [bytes(uc.mem_read(t, 0x74)) for t in track_addrs]
    cells_word = struct.unpack("<I", bytes(uc.mem_read(cells_addr, 4)))[0]

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d15": d8_d15,
        "sp": sp_end,
        "pc": pc_end,
        "anim_bytes": anim_bytes,
        "tracks_bytes": tracks_bytes,
        "cells_word": cells_word,
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d15"] == b["d8_d15"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["anim_bytes"] == b["anim_bytes"]
        and a["tracks_bytes"] == b["tracks_bytes"]
        and a["cells_word"] == b["cells_word"]
        and a["trace"] == b["trace"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="entry_0_rel_0",
            entry_count=0,
            has_entry_rel=False,
            has_anim_source=True,
            node_count=2,
            has_node_rel=True,
            duration=1.5,
            param_a=0.25,
            param_b=0.5,
            initial_current=10.0,
            match_track_ret=1,
            grid_begin=0x1000,
            grid_end=0x1010,
            grid_rows=1,
        ),
        Scenario(
            label="entry_1_anim_source_null",
            entry_count=1,
            has_entry_rel=True,
            has_anim_source=False,
            node_count=2,
            has_node_rel=True,
            duration=2.0,
            param_a=1.0,
            param_b=2.0,
            initial_current=5.0,
            match_track_ret=1,
            grid_begin=0x1000,
            grid_end=0x1010,
            grid_rows=1,
        ),
        Scenario(
            label="entry_1_node_count_neg",
            entry_count=1,
            has_entry_rel=True,
            has_anim_source=True,
            node_count=-2,
            has_node_rel=True,
            duration=3.25,
            param_a=1.0,
            param_b=2.0,
            initial_current=5.0,
            match_track_ret=1,
            grid_begin=0x1000,
            grid_end=0x1010,
            grid_rows=1,
        ),
        Scenario(
            label="entry_1_nodes_2_match_grid",
            entry_count=1,
            has_entry_rel=True,
            has_anim_source=True,
            node_count=2,
            has_node_rel=True,
            duration=4.5,
            param_a=1.25,
            param_b=-0.75,
            initial_current=7.5,
            match_track_ret=1,
            grid_begin=0x2000,
            grid_end=0x2008,
            grid_rows=2,
        ),
        Scenario(
            label="entry_2_grid_neg_diff_no_write",
            entry_count=2,
            has_entry_rel=True,
            has_anim_source=True,
            node_count=1,
            has_node_rel=False,
            duration=0.75,
            param_a=-2.0,
            param_b=3.5,
            initial_current=-1.0,
            match_track_ret=1,
            grid_begin=0x2010,
            grid_end=0x200C,  # diff = -4 -> asr #2 = -1 <= 0
            grid_rows=3,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                entry_count=rng.randint(1, 2),
                has_entry_rel=True,
                has_anim_source=True,
                node_count=rng.randint(1, 3),
                has_node_rel=rng.choice([True, False]),
                duration=round(rng.uniform(0.5, 10.0), 2),
                param_a=round(rng.uniform(-5.0, 5.0), 2),
                param_b=round(rng.uniform(-5.0, 5.0), 2),
                initial_current=round(rng.uniform(-10.0, 10.0), 2),
                match_track_ret=rng.choice([0, 1]),
                grid_begin=0x3000,
                grid_end=0x3000 + rng.choice([-4, 0, 4, 8]),
                grid_rows=rng.choice([0, 1, 2]),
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
            and orig["d8_d15"] == VFP_CALLEE_SENTINELS
            and cand["d8_d15"] == VFP_CALLEE_SENTINELS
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
                "entry_count": scenario.entry_count,
                "node_count": scenario.node_count,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_alloc_size",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(AsdCameraAnim), 1u)",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(AsdCameraAnim) - 4u, 1u)",
            scenarios[3],
        ),
        (
            "wrong_track_field_58",
            "live->field_58 = 1u;",
            "live->field_58 = 0u;",
            scenarios[3],
        ),
        (
            "wrong_eval_third_arg",
            "live->evaluate(live->evaluate_arg, live->param_a, live->param_b, 0.0f);",
            "live->evaluate(live->evaluate_arg, live->param_a, live->param_b, 1.0f);",
            scenarios[3],
        ),
        (
            "wrong_previous_shift",
            "live->previous = previous;",
            "live->previous = value;",
            scenarios[3],
        ),
        (
            "wrong_grid_unsigned_shift",
            "static_cast<s32>(*reinterpret_cast<u32*>(grid + 0x0Cu))) >> 2;",
            "static_cast<u32>(*reinterpret_cast<u32*>(grid + 0x0Cu))) >> 2;",
            scenarios[4],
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
            "reason": "Two callers (camp_func_00263e48+0xc and engine_func_003d6d74+0x1c) consume the returned 0x18-byte AsdCameraAnim* and write field_14; all struct fields, track bindings, and grid cell writes are verified directly.",
        },
        "limitations": [
            "Extern callees (AsdMem_AllocAlign, AsdRes_GetContext, AsdRes_GetDevice, AsdRes_Create, AsdAnim_CreateTrack, AsdAnim_SetupTrack, AsdScene_MatchTrack) and virtual/indirect callbacks (Created_GetType, Context_AllocObject, Track_Bind, Track_Evaluate) are stubbed with deterministic memory/return effects and argument/VFP tracing.",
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
