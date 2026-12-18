#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0026DF40 (NpcRoom_func_0026df40)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0026df40_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0026df40/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0026DF40
FUNC_END = 0x0026E594
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 1620 bytes

G_NPC_ROOM_WORK_ADDR = 0x0044D198
NPC_ROOM_WORK_SIZE = 0x108
NPC_ROOM_ROW_SIZE = 0x6C
NPC_ROOM_ENTRY_SIZE = 0xD4
SCR_SCRIPT_PROCESS_SIZE = 0x10C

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

WORK_ALLOC_ADDR = DATA_ADDR + 0x00001000
PREALLOC_WORK_ADDR = DATA_ADDR + 0x00002000
CALC_TASK_ADDR = DATA_ADDR + 0x00003000
DRAW_TASK_BASE = DATA_ADDR + 0x00003100
PROC_A_ADDR = DATA_ADDR + 0x00004000
PROC_B_ADDR = DATA_ADDR + 0x00004200
SPRITE_BASE_ADDR = DATA_ADDR + 0x00005000
MSG_MBM_HANDLE = DATA_ADDR + 0x00006000
SCRIPT_BF_HANDLE = DATA_ADDR + 0x00007000

TABLE_35_0_HDR = DATA_ADDR + 0x00010000
TABLE_35_0_DATA = DATA_ADDR + 0x00010100
TABLE_35_1_HDR = DATA_ADDR + 0x00011000
TABLE_35_1_DATA = DATA_ADDR + 0x00011100
TABLE_1A_0_HDR = DATA_ADDR + 0x00014000
TABLE_1A_0_DATA = DATA_ADDR + 0x00014100

ARM_CALLEE_NAMES = {
    0x002C4B84: "AsdMem_Alloc",
    0x002C4B30: "AsdMem_Zero",
    0x002C4450: "AsdMem_FillBytes",
    0x002C5978: "AsdTask_CreateCalc",
    0x002C4C00: "AsdTask_CreateDraw",
    0x002976AC: "Tbb_EnsureSlotLoaded",
    0x002C0EC4: "Tbb_GetGlobalSubTable",
    0x002C0E9C: "Tbb_GetPayloadData",
    0x002C0E4C: "Tbb_GetRowCount",
    0x002C0BA8: "Flag_CheckEventBit",
    0x002C5E2C: "ScriptRes_Load",
    0x002972F8: "scrScriptProcess_func_002972f8",
    0x002523D0: "Npc2d_func_002523d0",
    0x002860B4: "Npc2d_func_002860b4",
    0x002C4460: "AsdProc_Attach",
    0x002FDFA4: "Npc2d_SetPose",
    0x002C5AB8: "AsdRow_LoadNow",
    0x00289B4C: "CommonBg_func_00289b4c",
    0x00289AE8: "ScriptVm_func_00289ae8",
    0x0028D974: "ButtonHelp_Init",
    0x00291000: "ScriptVm_func_00291000",
}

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


@dataclass(frozen=True)
class RoomRowSpec:
    room_id: int
    payload_index: int


@dataclass(frozen=True)
class NpcEntrySpec:
    room_id: int
    sprite_id: int
    variant: int
    offset_x: int
    offset_y: int
    group_type: int
    pose: int
    flag_a: int = 0
    flag_b: int = 0
    flag_c: int = 0
    flag_d: int = 0
    payload_index: int = 1


@dataclass(frozen=True)
class Scenario:
    label: str
    arg_room_id: int
    preallocated_work: bool
    room_rows: tuple[RoomRowSpec, ...]
    npc_entries: tuple[NpcEntrySpec, ...]
    payload_rows: tuple[int, ...]
    active_flags: frozenset[int]


def pack_room_row(spec: RoomRowSpec) -> bytes:
    buf = bytearray(NPC_ROOM_ROW_SIZE)
    struct.pack_into("<H", buf, 0x00, spec.room_id & 0xFFFF)
    struct.pack_into("<H", buf, 0x22, spec.payload_index & 0xFFFF)
    return bytes(buf)


def pack_npc_entry(spec: NpcEntrySpec) -> bytes:
    buf = bytearray(NPC_ROOM_ENTRY_SIZE)
    struct.pack_into("<HHHhhH", buf, 0x00,
                     spec.room_id & 0xFFFF,
                     spec.sprite_id & 0xFFFF,
                     spec.variant & 0xFFFF,
                     spec.offset_x,
                     spec.offset_y,
                     spec.group_type & 0xFFFF)
    buf[0x0D] = spec.pose & 0xFF
    struct.pack_into("<HHHH", buf, 0x0E,
                     spec.flag_a & 0xFFFF,
                     spec.flag_b & 0xFFFF,
                     spec.flag_c & 0xFFFF,
                     spec.flag_d & 0xFFFF)
    struct.pack_into("<H", buf, 0x22, spec.payload_index & 0xFFFF)
    return bytes(buf)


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
    source: Path = SOURCE, symbol: str = "h18_0026df40_candidate"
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


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc_inst.mem_read(addr, max_len))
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

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    work_addr = PREALLOC_WORK_ADDR if scenario.preallocated_work else WORK_ALLOC_ADDR
    if scenario.preallocated_work:
        uc.mem_write(G_NPC_ROOM_WORK_ADDR, struct.pack("<I", PREALLOC_WORK_ADDR))
        uc.mem_write(PREALLOC_WORK_ADDR, b"\x5A" * NPC_ROOM_WORK_SIZE)
    else:
        uc.mem_write(G_NPC_ROOM_WORK_ADDR, struct.pack("<I", 0))

    room_blob = b"".join(pack_room_row(r) for r in scenario.room_rows)
    if room_blob:
        uc.mem_write(TABLE_35_0_DATA, room_blob)
    entry_blob = b"".join(pack_npc_entry(e) for e in scenario.npc_entries)
    if entry_blob:
        uc.mem_write(TABLE_35_1_DATA, entry_blob)
    payload_blob = b"".join(struct.pack("<H", v & 0xFFFF) for v in scenario.payload_rows)
    if payload_blob:
        uc.mem_write(TABLE_1A_0_DATA, payload_blob)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    allocated_size = 0
    draw_count = 0
    proc_count = 0
    sprite_count = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size, draw_count, proc_count, sprite_count
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            allocated_size = r3
            if r3 > 0:
                uc_inst.mem_write(WORK_ALLOC_ADDR, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, WORK_ALLOC_ADDR)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": WORK_ALLOC_ADDR})
        elif name == "AsdMem_Zero":
            uc_inst.mem_write(r0, b"\x00" * r1)
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdMem_FillBytes":
            uc_inst.mem_write(r0, bytes([r2 & 0xFF]) * r1)
            trace.append({"name": name, "args": [r0, r1, r2 & 0xFF]})
        elif name == "AsdTask_CreateCalc":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            task_name = read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, CALC_TASK_ADDR)
            trace.append(
                {
                    "name": name,
                    "task_name": task_name,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": CALC_TASK_ADDR,
                }
            )
        elif name == "AsdTask_CreateDraw":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            task_name = read_cstr(uc_inst, r0)
            ret = DRAW_TASK_BASE + draw_count * 0x100
            draw_count += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append(
                {
                    "name": name,
                    "task_name": task_name,
                    "args": [r1, r2, r3, s0, s1, s2, s3],
                    "ret": ret,
                }
            )
        elif name == "Tbb_EnsureSlotLoaded":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1)
            trace.append({"name": name, "args": [r0]})
        elif name == "Tbb_GetGlobalSubTable":
            if (r0, r1) == (0x35, 0):
                tbl = TABLE_35_0_HDR
            elif (r0, r1) == (0x35, 1):
                tbl = TABLE_35_1_HDR
            elif (r0, r1) == (0x1A, 0):
                tbl = TABLE_1A_0_HDR
            else:
                raise ValueError(f"unexpected Tbb_GetGlobalSubTable({r0:#x}, {r1})")
            uc_inst.reg_write(A.UC_ARM_REG_R0, tbl)
            trace.append({"name": name, "args": [r0, r1], "ret": tbl})
        elif name == "Tbb_GetPayloadData":
            if r0 == TABLE_35_0_HDR:
                ptr = TABLE_35_0_DATA
            elif r0 == TABLE_35_1_HDR:
                ptr = TABLE_35_1_DATA
            elif r0 == TABLE_1A_0_HDR:
                ptr = TABLE_1A_0_DATA
            else:
                raise ValueError(f"unexpected Tbb_GetPayloadData({r0:#x})")
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0], "ret": ptr})
        elif name == "Tbb_GetRowCount":
            if r0 == TABLE_35_0_HDR:
                cnt = len(scenario.room_rows)
            elif r0 == TABLE_35_1_HDR:
                cnt = len(scenario.npc_entries)
            elif r0 == TABLE_1A_0_HDR:
                cnt = len(scenario.payload_rows)
            else:
                raise ValueError(f"unexpected Tbb_GetRowCount({r0:#x})")
            uc_inst.reg_write(A.UC_ARM_REG_R0, cnt)
            trace.append({"name": name, "args": [r0], "ret": cnt})
        elif name == "Flag_CheckEventBit":
            bit = 1 if r0 in scenario.active_flags else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, bit)
            trace.append({"name": name, "args": [r0], "ret": bit})
        elif name == "ScriptRes_Load":
            res_name = read_cstr(uc_inst, r0)
            ret = MSG_MBM_HANDLE if res_name == "npc_room/npcMsg.mbm" else SCRIPT_BF_HANDLE
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "res_name": res_name, "ret": ret})
        elif name == "scrScriptProcess_func_002972f8":
            proc_addr = PROC_A_ADDR if proc_count == 0 else PROC_B_ADDR
            proc_count += 1
            uc_inst.mem_write(proc_addr, b"\x00" * SCR_SCRIPT_PROCESS_SIZE)
            uc_inst.reg_write(A.UC_ARM_REG_R0, proc_addr)
            trace.append({"name": name, "args": [r0, r1], "ret": proc_addr})
        elif name in ("Npc2d_func_002523d0", "Npc2d_func_002860b4"):
            sprite_addr = SPRITE_BASE_ADDR + sprite_count * 0x100
            sprite_count += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, sprite_addr)
            trace.append({"name": name, "args": [r0, r1, r2], "ret": sprite_addr})
        elif name == "AsdProc_Attach":
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "Npc2d_SetPose":
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdRow_LoadNow":
            trace.append({"name": name, "args": [r0, r1]})
        elif name in (
            "CommonBg_func_00289b4c",
            "ScriptVm_func_00289ae8",
            "ButtonHelp_Init",
        ):
            trace.append({"name": name})
        elif name == "ScriptVm_func_00291000":
            trace.append({"name": name, "args": [r0]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.arg_room_id & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    global_ptr_bytes = bytes(uc.mem_read(G_NPC_ROOM_WORK_ADDR, 4))
    work_bytes = bytes(uc.mem_read(work_addr, NPC_ROOM_WORK_SIZE))
    proc_a_bytes = bytes(uc.mem_read(PROC_A_ADDR, SCR_SCRIPT_PROCESS_SIZE))
    proc_b_bytes = bytes(uc.mem_read(PROC_B_ADDR, SCR_SCRIPT_PROCESS_SIZE))

    return {
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "trace": trace,
        "global_ptr_bytes": global_ptr_bytes,
        "work_bytes": work_bytes,
        "proc_a_bytes": proc_a_bytes,
        "proc_b_bytes": proc_b_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_size"] == b["allocated_size"]
        and a["trace"] == b["trace"]
        and a["global_ptr_bytes"] == b["global_ptr_bytes"]
        and a["work_bytes"] == b["work_bytes"]
        and a["proc_a_bytes"] == b["proc_a_bytes"]
        and a["proc_b_bytes"] == b["proc_b_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="room_basic_grouped",
            arg_room_id=0x0012,
            preallocated_work=False,
            room_rows=(
                RoomRowSpec(room_id=0x0011, payload_index=1),
                RoomRowSpec(room_id=0x0012, payload_index=2),
                RoomRowSpec(room_id=0x0013, payload_index=3),
            ),
            npc_entries=(
                NpcEntrySpec(room_id=0x0011, sprite_id=1, variant=0, offset_x=0, offset_y=0, group_type=0, pose=1),
                NpcEntrySpec(room_id=0x0012, sprite_id=10, variant=0, offset_x=10, offset_y=20, group_type=5, pose=1, flag_a=0x101),
                NpcEntrySpec(room_id=0x0012, sprite_id=11, variant=1, offset_x=-5, offset_y=12, group_type=0, pose=2, flag_a=0x102),  # rejected: flag_a clear
                NpcEntrySpec(room_id=0x0012, sprite_id=12, variant=1, offset_x=-3, offset_y=15, group_type=5, pose=3, flag_b=0x103, flag_c=0x104),  # rejected: flag_c set
                NpcEntrySpec(room_id=0x0012, sprite_id=13, variant=1, offset_x=-4, offset_y=30, group_type=5, pose=4, flag_b=0x103, flag_d=0x105),
                NpcEntrySpec(room_id=0x0012, sprite_id=14, variant=0, offset_x=5, offset_y=-2, group_type=0, pose=0),
                NpcEntrySpec(room_id=0x0012, sprite_id=15, variant=1, offset_x=7, offset_y=8, group_type=5, pose=2),
            ),
            payload_rows=(0x0101, 0x0202, 0x0303),
            active_flags=frozenset({0x101, 0x103, 0x104}),
        ),
        Scenario(
            label="preallocated_work_max_8",
            arg_room_id=0x0025,
            preallocated_work=True,
            room_rows=(
                RoomRowSpec(room_id=0x0025, payload_index=3),
            ),
            npc_entries=tuple(
                NpcEntrySpec(
                    room_id=0x0025,
                    sprite_id=20 + i,
                    variant=i % 2,
                    offset_x=i * 2 - 4,
                    offset_y=10 + i,
                    group_type=(1 if i in (0, 2, 5, 7) else (2 if i in (1, 4) else 0)),
                    pose=i % 5,
                )
                for i in range(10)
            ),
            payload_rows=(0x00AA, 0x00BB, 0x00CC),
            active_flags=frozenset(),
        ),
        Scenario(
            label="empty_entries_room",
            arg_room_id=0x0099,
            preallocated_work=False,
            room_rows=(
                RoomRowSpec(room_id=0x0099, payload_index=1),
            ),
            npc_entries=(
                NpcEntrySpec(room_id=0x0098, sprite_id=30, variant=0, offset_x=0, offset_y=0, group_type=0, pose=1),
                NpcEntrySpec(room_id=0x0099, sprite_id=31, variant=0, offset_x=0, offset_y=0, group_type=0, pose=1, flag_d=0x200),
            ),
            payload_rows=(0x0444,),
            active_flags=frozenset({0x200}),
        ),
    ]

    for idx in range(extra_cases):
        room_id = rng.randint(1, 0x03FF)
        payload_count = rng.randint(2, 5)
        payload_idx = rng.randint(1, payload_count)
        flags_pool = [rng.randint(1, 0x3FF) for _ in range(6)]
        active = frozenset(f for f in flags_pool if rng.choice([True, False]))
        entries = []
        for _ in range(rng.randint(2, 12)):
            entries.append(
                NpcEntrySpec(
                    room_id=room_id if rng.random() < 0.75 else room_id + 1,
                    sprite_id=rng.randint(1, 200),
                    variant=rng.choice([0, 1, 2]),
                    offset_x=rng.randint(-40, 40),
                    offset_y=rng.randint(-40, 40),
                    group_type=rng.choice([0, 0, 1, 2, 3]),
                    pose=rng.randint(0, 7),
                    flag_a=rng.choice([0, flags_pool[0]]),
                    flag_b=rng.choice([0, flags_pool[1]]),
                    flag_c=rng.choice([0, flags_pool[2]]),
                    flag_d=rng.choice([0, flags_pool[3]]),
                )
            )
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                arg_room_id=room_id,
                preallocated_work=rng.choice([False, True]),
                room_rows=(RoomRowSpec(room_id=room_id, payload_index=payload_idx),),
                npc_entries=tuple(entries),
                payload_rows=tuple(rng.randint(1, 0xFFFF) for _ in range(payload_count)),
                active_flags=active,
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
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        expected_alloc = 0 if scenario.preallocated_work else NPC_ROOM_WORK_SIZE
        expected_work_ptr = PREALLOC_WORK_ADDR if scenario.preallocated_work else WORK_ALLOC_ADDR
        actual_work_ptr = struct.unpack("<I", cand["global_ptr_bytes"])[0]
        actual_room_id, actual_payload_row = struct.unpack_from("<HH", cand["work_bytes"], 0x100)
        proc_a_state = struct.unpack_from("<I", cand["proc_a_bytes"], 0x108)[0]
        proc_b_state = struct.unpack_from("<I", cand["proc_b_bytes"], 0x108)[0]
        matching_room = next(r for r in scenario.room_rows if r.room_id == (scenario.arg_room_id & 0xFFFF))
        expected_payload_row = scenario.payload_rows[matching_room.payload_index - 1]
        layout_ok = (
            orig["allocated_size"] == expected_alloc
            and cand["allocated_size"] == expected_alloc
            and actual_work_ptr == expected_work_ptr
            and actual_room_id == (scenario.arg_room_id & 0xFFFF)
            and actual_payload_row == expected_payload_row
            and proc_a_state == 2
            and proc_b_state == 2
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "room_id": scenario.arg_room_id & 0xFFFF,
                "preallocated_work": scenario.preallocated_work,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_alloc_size",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(NpcRoomWork), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(NpcRoomWork) - 4u, 1u)",
            scenarios[0],
        ),
        (
            "wrong_flag_c_polarity",
            "if (entry->flag_c != 0u && Flag_CheckEventBit(entry->flag_c)) {",
            "if (entry->flag_c != 0u && !Flag_CheckEventBit(entry->flag_c)) {",
            scenarios[0],
        ),
        (
            "wrong_variant_branch",
            "if (entry->variant != 0u) {",
            "if (entry->variant == 0u) {",
            scenarios[0],
        ),
        (
            "wrong_pose_offset",
            "Npc2d_SetPose(sprite, entry->pose + 3);",
            "Npc2d_SetPose(sprite, entry->pose + 2);",
            scenarios[0],
        ),
        (
            "wrong_payload_one_based",
            "payload + static_cast<std::uintptr_t>(index) * 2u - 2u);",
            "payload + static_cast<std::uintptr_t>(index) * 2u);",
            scenarios[0],
        ),
        (
            "wrong_script_state",
            "static_cast<ScrScriptProcess*>(work->script_process_b)->state = 2u;",
            "static_cast<ScrScriptProcess*>(work->script_process_b)->state = 1u;",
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
            "reason": "Three callers (0x001C3DB8, 0x001C3DCC in script_vm_func_001c3da4; 0x001ED648 in script_vm_func_001ed5c0); direct differential runner exercises preallocated vs fresh NpcRoomWork, TBB room/entry filtering, event-bit polarity, group_type clustering, sprite construction, 1-based payload_row lookup, and script process state.",
        },
        "limitations": [
            "All 21 extern callees are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/string tracing.",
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
