#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0024246C (EffectEditor_func_0024246c)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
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
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0024246c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0024246c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
IMAGE_MAP_SIZE = 0x00400000  # 0x00100000..0x00500000 (covers code.bin + .bss)
FUNC_ADDR = 0x0024246C
FUNC_END = 0x00242964
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 1272 bytes

EFFECT_EDITOR_ADDR = 0x0044EA80
EFFECT_EDITOR_SIZE = 0x84
EFFECT_EDITOR_CURSOR_ADDR = 0x0044F858
EFFECT_EDITOR_LIST_ADDR = 0x0044F8C8
WIDGET_SIZE = 0x1C
EDITOR_DRAW_DESC_ADDR = 0x004D8CA0
EDITOR_DRAW_DESC_SIZE = 0x80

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
OWNER_ADDR = DATA_ADDR + 0x00001000
SLOT_OWNER_BASE = DATA_ADDR + 0x00002000
MENU_TARGET_ADDR = DATA_ADDR + 0x00003000
PARTS_MGR_ADDR = DATA_ADDR + 0x00004000
SLOTS_ADDR = DATA_ADDR + 0x00005000
DESCS_ADDR = DATA_ADDR + 0x00006000
STRINGS_ADDR = DATA_ADDR + 0x00007000
DESC_DATA_BASE = DATA_ADDR + 0x00008000
DESC_ROW_BASE = DATA_ADDR + 0x00009000
ELEMENTS_BASE = DATA_ADDR + 0x0000A000
WORK_HEAP_ADDR = DATA_ADDR + 0x00010000
PART_ADDR = DATA_ADDR + 0x00020000
RES_DATA_ADDR = DATA_ADDR + 0x00022000
TRACK_ADDR = DATA_ADDR + 0x00024000
TRACK_SIZE = 0xC0
TRACK_ELEMENT_ADDR = DATA_ADDR + 0x00026000
WRAPPED_BASE = DATA_ADDR + 0x00028000

UI_TEXT_FORMAT_THUMB = 0x002BE7FC

ARM_CALLEE_NAMES = {
    0x002C34A4: "AsdWork_Alloc",
    0x002C4360: "AsdMem_Free",
    0x002C5FF4: "AsdMem_Copy",
    0x002BCF58: "AsdMem_CopyLarge",
    0x002BF86C: "AsdString_Strcpy",
    0x0024DFA4: "AsdUiObject_CreateAndReset",
    0x0024DF5C: "AsdUiObject_Update",
    0x002BFFBC: "UiInput_Trigger2",
    0x0024DF94: "UiInput_Reset",
    0x002A3FF8: "AsdDrawDesc_Init",
    0x0019DA14: "EffParts_LoadElement",
    0x0024C60C: "AsdRes_ResolveOffset",
    0x00192168: "EffParts_CreateById",
    0x0024972C: "EffParts_SetData",
    0x001E192C: "EffParts_SetRow",
    0x0025CC14: "EffParts_SetValue",
    0x002C79C8: "EffParts_WrapElement",
    0x0024FE64: "AsdPart_Wrap",
    0x00250440: "AsdPart_Update3",
    0x00246A74: "AsdParts_Count",
    0x00262BD4: "AsdPart_Close",
    0x00262C1C: "AsdPart_Release",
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

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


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

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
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
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_0024246c_candidate"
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


def read_c_string(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: dict[str, Any],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    # Enable VFPv2/v3
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(CODE_BASE, IMAGE_MAP_SIZE, unicorn.UC_PROT_ALL)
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

    # Initialize menu target (+0x04, +0x08)
    struct.pack_into(
        "<III",
        buf_target := bytearray(12),
        0,
        0,
        scenario["target_field_04"],
        scenario["target_field_08"],
    )
    uc.mem_write(MENU_TARGET_ADDR, bytes(buf_target))

    # Initialize g_EffectEditor (0x0044EA80)
    editor_buf = bytearray(EFFECT_EDITOR_SIZE)
    editor_buf[0x09] = scenario["speed_mode"] & 0xFF
    struct.pack_into("<I", editor_buf, 0x10, scenario["selected_part"])
    struct.pack_into("<I", editor_buf, 0x14, PARTS_MGR_ADDR)
    struct.pack_into("<I", editor_buf, 0x20, scenario["work_part"])
    struct.pack_into("<I", editor_buf, 0x34, MENU_TARGET_ADDR)
    uc.mem_write(EFFECT_EDITOR_ADDR, bytes(editor_buf))

    # Initialize g_EffectEditorCursor (0x0044F858) and g_EffectEditorList (0x0044F8C8)
    cursor_buf = bytearray(WIDGET_SIZE)
    struct.pack_into("<I", cursor_buf, 0x0C, scenario["cursor_mode"])
    uc.mem_write(EFFECT_EDITOR_CURSOR_ADDR, bytes(cursor_buf))

    list_buf = bytearray(WIDGET_SIZE)
    struct.pack_into("<I", list_buf, 0x0C, scenario["list_mode"])
    uc.mem_write(EFFECT_EDITOR_LIST_ADDR, bytes(list_buf))

    # Populate slots, descs, names, data, rows
    slots = scenario["slots"]
    slot_owner_addrs: list[int] = []
    desc_data_addrs: list[tuple[int, int]] = []
    for i, s in enumerate(slots):
        slot_owner_addr = SLOT_OWNER_BASE + i * 0x40
        slot_owner_addrs.append(slot_owner_addr)
        uc.mem_write(slot_owner_addr, b"\x00" * 0x40)

        desc_addr = 0
        if s["has_desc"]:
            desc_addr = DESCS_ADDR + i * 0x20
            str_addr = STRINGS_ADDR + i * 0x20
            uc.mem_write(str_addr, s["name"].encode("ascii") + b"\x00")

            data_addr = 0
            if s["has_data"]:
                data_addr = DESC_DATA_BASE + i * 0x40
                uc.mem_write(data_addr, s["data_bytes"])
                desc_data_addrs.append((data_addr, len(s["data_bytes"])))

            row_addr = 0
            if s["has_row"]:
                row_addr = DESC_ROW_BASE + i * 0x20
                uc.mem_write(row_addr, b"\xAA" * 0x10)

            desc_buf = bytearray(0x20)
            struct.pack_into(
                "<IHHHHII",
                desc_buf,
                0x00,
                str_addr,
                s["id"],
                0,
                s["key"],
                0,
                data_addr,
                len(s["data_bytes"]),
            )
            struct.pack_into("<HHI", desc_buf, 0x18, s["key2"], 0, row_addr)
            uc.mem_write(desc_addr, bytes(desc_buf))

        elem_addr = 0
        if s["has_element"]:
            elem_addr = ELEMENTS_BASE + i * 0x20
            uc.mem_write(elem_addr, b"\x55" * 0x20)

        slot_buf = bytearray(0x1C)
        struct.pack_into(
            "<IIIIII",
            slot_buf,
            0,
            desc_addr,
            slot_owner_addr,
            elem_addr,
            s["field_0c"],
            s["field_10"],
            s["field_14"],
        )
        uc.mem_write(SLOTS_ADDR + i * 0x1C, bytes(slot_buf))

    # Populate RES_DATA_ADDR for AsdRes_ResolveOffset
    res_bytes = bytes((0x30 + (j & 0x3F)) for j in range(0x40))
    uc.mem_write(RES_DATA_ADDR, res_bytes)

    # Stubs
    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(UI_TEXT_FORMAT_THUMB, BX_LR_THUMB)

    work_cursor = WORK_HEAP_ADDR
    wrap_counter = 0
    trigger_queues = {
        0: list(scenario["trigger_0"]),
        1: list(scenario["trigger_1"]),
    }
    trace: list[dict[str, Any]] = []
    thumb_ok = True

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal work_cursor, wrap_counter
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)

        event: dict[str, Any] = {"name": name}
        if name == "AsdWork_Alloc":
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            event["args"] = [r0, r1, r2, r3, s0, s1]
            ptr = work_cursor
            work_cursor += max(0x20, (r3 + 15) & ~15)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdMem_Free":
            event["args"] = [r0]
        elif name == "AsdMem_Copy":
            event["args"] = [r0, r1, r2]
            if r2 > 0:
                uc_inst.mem_write(r0, bytes(uc_inst.mem_read(r1, r2)))
        elif name == "AsdMem_CopyLarge":
            event["args"] = [r0, r1, r2]
            if r2 > 0:
                uc_inst.mem_write(r0, bytes(uc_inst.mem_read(r1, r2)))
        elif name == "AsdString_Strcpy":
            s_val = read_c_string(uc_inst, r1)
            event["args"] = [r0, s_val]
            uc_inst.mem_write(r0, s_val.encode("ascii") + b"\x00")
            uc_inst.reg_write(A.UC_ARM_REG_R0, r0)
        elif name == "AsdUiObject_CreateAndReset":
            event["args"] = [r0]
        elif name == "AsdUiObject_Update":
            event["args"] = [r0]
            if scenario["ui_update_mode"] is not None:
                uc_inst.mem_write(
                    EFFECT_EDITOR_LIST_ADDR + 0x0C,
                    struct.pack("<I", scenario["ui_update_mode"]),
                )
        elif name == "UiInput_Trigger2":
            q = trigger_queues.get(r0, [])
            ret = q.pop(0) if q else 0
            event["args"] = [r0]
            event["ret"] = ret
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name == "UiInput_Reset":
            event["args"] = [r0]
        elif name == "AsdDrawDesc_Init":
            event["args"] = [r0]
            uc_inst.mem_write(r0, b"\x00" * EDITOR_DRAW_DESC_SIZE)
        elif name == "EffParts_LoadElement":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, PART_ADDR)
        elif name == "AsdRes_ResolveOffset":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, RES_DATA_ADDR)
        elif name == "EffParts_CreateById":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, PART_ADDR)
        elif name == "EffParts_SetData":
            event["args"] = [r0, r1, r2, r3]
        elif name == "EffParts_SetRow":
            event["args"] = [r0, r1, r2]
        elif name == "EffParts_SetValue":
            val = struct.unpack("<I", bytes(uc_inst.mem_read(r1, 4)))[0]
            event["args"] = [r0, val, r2, r3]
        elif name == "EffParts_WrapElement":
            event["args"] = [r0, r1]
            track_buf = bytearray(TRACK_SIZE)
            struct.pack_into("<I", track_buf, 0x90, TRACK_ELEMENT_ADDR)
            uc_inst.mem_write(TRACK_ADDR, bytes(track_buf))
            uc_inst.reg_write(A.UC_ARM_REG_R0, TRACK_ADDR)
        elif name == "AsdPart_Wrap":
            event["args"] = [r0]
            ptr = WRAPPED_BASE + wrap_counter * 0x10
            wrap_counter += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdPart_Update3":
            event["args"] = [r0]
        elif name == "AsdParts_Count":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario["parts_count"])
        elif name == "AsdPart_Close":
            event["args"] = [r0, r1]
        elif name == "AsdPart_Release":
            event["args"] = [r0, r1]

        trace.append(event)

    def on_thumb_format(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal thumb_ok
        if address != UI_TEXT_FORMAT_THUMB:
            return
        cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
        if (cpsr & 0x20) == 0:
            thumb_ok = False
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        fmt = read_c_string(uc_inst, r1)
        arg = read_c_string(uc_inst, r2)
        formatted = f"{arg:<14s}" if fmt == "%-14s" else arg
        uc_inst.mem_write(r0, formatted.encode("ascii") + b"\x00")
        trace.append({"name": "UiText_Format", "thumb": (cpsr & 0x20) != 0, "fmt": fmt, "arg": arg, "out": formatted})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_thumb_format,
        begin=UI_TEXT_FORMAT_THUMB,
        end=UI_TEXT_FORMAT_THUMB,
    )

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, OWNER_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, SLOTS_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, len(slots))
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=100000)

    r0_end = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    editor_after = bytes(uc.mem_read(EFFECT_EDITOR_ADDR, EFFECT_EDITOR_SIZE))
    cursor_after = bytes(uc.mem_read(EFFECT_EDITOR_CURSOR_ADDR, WIDGET_SIZE))
    list_after = bytes(uc.mem_read(EFFECT_EDITOR_LIST_ADDR, WIDGET_SIZE))
    draw_desc_after = bytes(uc.mem_read(EDITOR_DRAW_DESC_ADDR, EDITOR_DRAW_DESC_SIZE))
    track_after = bytes(uc.mem_read(TRACK_ADDR, TRACK_SIZE))
    slot_owners_after = [
        bytes(uc.mem_read(addr, 0x40)) for addr in slot_owner_addrs
    ]
    desc_data_after = [
        bytes(uc.mem_read(addr, sz)) for addr, sz in desc_data_addrs
    ]

    return {
        "r0": r0_end,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "thumb_ok": thumb_ok,
        "trace": trace,
        "editor_bytes": editor_after,
        "cursor_bytes": cursor_after,
        "list_bytes": list_after,
        "draw_desc_bytes": draw_desc_after,
        "track_bytes": track_after,
        "slot_owners_bytes": slot_owners_after,
        "desc_data_bytes": desc_data_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["thumb_ok"] == b["thumb_ok"]
        and a["trace"] == b["trace"]
        and a["editor_bytes"] == b["editor_bytes"]
        and a["cursor_bytes"] == b["cursor_bytes"]
        and a["list_bytes"] == b["list_bytes"]
        and a["draw_desc_bytes"] == b["draw_desc_bytes"]
        and a["track_bytes"] == b["track_bytes"]
        and a["slot_owners_bytes"] == b["slot_owners_bytes"]
        and a["desc_data_bytes"] == b["desc_data_bytes"]
    )


def make_slot(
    name: str,
    *,
    has_desc: bool = True,
    has_element: bool = False,
    has_data: bool = True,
    has_row: bool = False,
    part_id: int = 0x12,
    key: int = 0x34,
    key2: int = 0x56,
    data_len: int = 16,
    field_0c: int = 0x11111111,
    field_10: int = 0x22222222,
    field_14: int = 0x33333333,
) -> dict[str, Any]:
    return {
        "name": name,
        "has_desc": has_desc,
        "has_element": has_element,
        "has_data": has_data,
        "has_row": has_row,
        "id": part_id,
        "key": key,
        "key2": key2,
        "data_bytes": bytes((i * 7 + 1) & 0xFF for i in range(data_len)),
        "field_0c": field_0c,
        "field_10": field_10,
        "field_14": field_14,
    }


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[dict[str, Any]]:
    scenarios: list[dict[str, Any]] = [
        {
            "label": "empty_count_zero",
            "speed_mode": 0,
            "selected_part": 0,
            "work_part": DATA_ADDR + 0x30000,
            "cursor_mode": 2,
            "list_mode": 0,
            "target_field_04": 10,
            "target_field_08": 20,
            "ui_update_mode": None,
            "trigger_0": [1],
            "trigger_1": [0, 0],
            "parts_count": 3,
            "slots": [],
        },
        {
            "label": "b_pressed_element_gt_15",
            "speed_mode": 0,
            "selected_part": 0,
            "work_part": DATA_ADDR + 0x30000,
            "cursor_mode": 0,
            "list_mode": 1,
            "target_field_04": 12,
            "target_field_08": 24,
            "ui_update_mode": None,
            "trigger_0": [0, 1],
            "trigger_1": [0, 0],
            "parts_count": 0x18,
            "slots": [
                make_slot("skip_null", has_desc=False),
                make_slot("fire_a", has_element=True, data_len=16),
                make_slot("ice_b", has_element=True, data_len=24, field_0c=0xAABBCCDD),
            ],
        },
        {
            "label": "b_pressed_create_with_row_clamped",
            "speed_mode": 1,
            "selected_part": 0,
            "work_part": 0,
            "cursor_mode": 0,
            "list_mode": 9,  # >= menu_count(2), clamped to 1
            "target_field_04": 4,
            "target_field_08": 8,
            "ui_update_mode": None,
            "trigger_0": [1],
            "trigger_1": [0, 0],
            "parts_count": 6,
            "slots": [
                make_slot("slot0", has_element=False, has_data=True, has_row=True),
                make_slot("slot1", has_element=False, has_data=True, has_row=True, part_id=0x77, key=0x88, key2=0x99),
            ],
        },
        {
            "label": "b_pressed_create_no_data_no_row",
            "speed_mode": 0,
            "selected_part": 0,
            "work_part": 0,
            "cursor_mode": 0,
            "list_mode": 0,
            "target_field_04": 1,
            "target_field_08": 2,
            "ui_update_mode": None,
            "trigger_0": [1],
            "trigger_1": [0, 0],
            "parts_count": 1,
            "slots": [
                make_slot("minimal", has_element=False, has_data=False, has_row=False),
            ],
        },
        {
            "label": "idle_preview_selection_changed",
            "speed_mode": 0,
            "selected_part": DATA_ADDR + 0x31000,
            "work_part": DATA_ADDR + 0x30000,
            "cursor_mode": 0,
            "list_mode": 0,
            "target_field_04": 5,
            "target_field_08": 6,
            "ui_update_mode": 1,
            "trigger_0": [0, 0],
            "trigger_1": [0, 0],
            "parts_count": 4,
            "slots": [
                make_slot("prev0", has_element=True),
                make_slot("prev1", has_element=True, field_0c=0x1234, field_10=0x5678, field_14=0x9ABC),
            ],
        },
        {
            "label": "idle_preview_selection_unchanged",
            "speed_mode": 0,
            "selected_part": DATA_ADDR + 0x31000,
            "work_part": DATA_ADDR + 0x30000,
            "cursor_mode": 0,
            "list_mode": 0,
            "target_field_04": 5,
            "target_field_08": 6,
            "ui_update_mode": 0,
            "trigger_0": [0, 0],
            "trigger_1": [0, 0],
            "parts_count": 4,
            "slots": [
                make_slot("same0", has_element=True),
            ],
        },
        {
            "label": "idle_inactive_closes_work_part",
            "speed_mode": 0,
            "selected_part": 0,
            "work_part": DATA_ADDR + 0x30000,
            "cursor_mode": 0,
            "list_mode": 0,
            "target_field_04": 3,
            "target_field_08": 4,
            "ui_update_mode": None,
            "trigger_0": [0, 0],
            "trigger_1": [1],
            "parts_count": 2,
            "slots": [
                make_slot("idle_off", has_element=True),
            ],
        },
    ]

    for idx in range(extra_cases):
        n_slots = rng.randint(1, 5)
        slots = []
        for j in range(n_slots):
            has_elem = rng.choice([True, False])
            slots.append(
                make_slot(
                    f"rand_{idx}_{j}",
                    has_desc=(j == 0 or rng.random() > 0.2),
                    has_element=has_elem,
                    has_data=(True if has_elem else rng.choice([True, False])),
                    has_row=rng.choice([True, False]),
                    part_id=rng.randint(1, 200),
                    key=rng.randint(1, 200),
                    key2=rng.randint(1, 200),
                    data_len=rng.choice([4, 8, 16]),
                    field_0c=rng.getrandbits(32),
                    field_10=rng.getrandbits(32),
                    field_14=rng.getrandbits(32),
                )
            )
        scenarios.append(
            {
                "label": f"random_{idx}",
                "speed_mode": rng.choice([0, 1]),
                "selected_part": rng.choice([0, DATA_ADDR + 0x31000]),
                "work_part": rng.choice([0, DATA_ADDR + 0x30000]),
                "cursor_mode": rng.randint(0, 5),
                "list_mode": rng.randint(0, 5),
                "target_field_04": rng.randint(0, 100),
                "target_field_08": rng.randint(0, 100),
                "ui_update_mode": None,
                "trigger_0": [rng.choice([0, 1]), rng.choice([0, 1])],
                "trigger_1": [rng.choice([0, 1]), rng.choice([0, 1])],
                "parts_count": rng.randint(1, 30),
                "slots": slots,
            }
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 3,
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
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
            and orig["thumb_ok"]
            and cand["thumb_ok"]
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario["label"],
                "slot_count": len(scenario["slots"]),
                "orig_r0": hex(orig["r0"]),
                "cand_r0": hex(cand["r0"]),
                "r0_parity": orig["r0"] == cand["r0"],
                "thumb_ok": cand["thumb_ok"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        ("wrong_b_return_code", "result = 0x00800000u;", "result = 0x00800001u;"),
        (
            "wrong_cursor_addr",
            "constexpr u32 kEffectEditorCursorAddr = 0x0044F858u;",
            "constexpr u32 kEffectEditorCursorAddr = 0x0044F85Cu;",
        ),
        (
            "wrong_draw_desc_addr",
            "constexpr u32 kEditorDrawDescAddr = 0x004D8CA0u;",
            "constexpr u32 kEditorDrawDescAddr = 0x004D8CA4u;",
        ),
        (
            "wrong_idle_return_code",
            "result = UiInput_Trigger2(1u) == 0u ? 0x00200001u : 0u;",
            "result = UiInput_Trigger2(1u) == 0u ? 0x00200000u : 0u;",
        ),
    ]

    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        ctrl_b_scenario = scenarios[1]  # b_pressed_element_gt_15
        ctrl_idle_scenario = scenarios[4]  # idle_preview_selection_changed
        orig_b = execute_case(image, None, b"", ctrl_b_scenario)
        orig_idle = execute_case(image, None, b"", ctrl_idle_scenario)

        for name, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            if name == "wrong_idle_return_code":
                m_res = execute_case(image, m_code, m_rodata, ctrl_idle_scenario)
                detected = not states_equal(orig_idle, m_res)
            else:
                m_res = execute_case(image, m_code, m_rodata, ctrl_b_scenario)
                detected = not states_equal(orig_b, m_res)
            controls.append({"name": name, "detected": detected})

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
            "reason": "12 tail-call b callers at 0x00327a40..0x00329378 forward r0/r1/r2 directly and consume r0 return value; r0 and full state parity verified directly.",
        },
        "limitations": [
            "All 23 extern callees (including Thumb UiText_Format at 0x002BE7FC) are stubbed at their code.bin VAs with deterministic behavior.",
            "Pinned globals (0x0044EA80, 0x0044F858, 0x0044F8C8, 0x004D8CA0) are mapped in Unicorn memory at their image VAs.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=3)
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
