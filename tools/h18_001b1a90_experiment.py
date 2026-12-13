#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001B1A90 (Ui_DebugStatsRender)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001b1a90_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001b1a90/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001B1A90
FUNC_END = 0x001B3B30
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 8352 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000
CALLBACK_ADDR = INJECT_ADDR + 0xE000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000

WORK_ADDR = DATA_ADDR + 0x00000
DISPLAY_CTX_ADDR = DATA_ADDR + 0x00400
CB_ARG_ADDR = DATA_ADDR + 0x00800
ITEMS_ADDR = DATA_ADDR + 0x01000
STRINGS_ADDR = DATA_ADDR + 0x04000
VALUES_ADDR = DATA_ADDR + 0x08000
ALLOC_BASE = DATA_ADDR + 0x10000
ALLOC_STRIDE = 0x80
ALLOC_MAX = 32

G_DEBUG_TEXT_STATE = 0x004724C8
G_EFF_LIST_HEAD = 0x004EA7D4
G_EFF_LIST_TAIL = 0x004EA7E8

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
VFP_CALLEE_SENTINELS = [
    0x1122334455667788,
    0x2233445566778899,
    0x33445566778899AA,
]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)

UI_FUNC_00282944 = 0x00282944
UI_FUNC_002829F0 = 0x002829F0
UI_FUNC_002BE7FC = 0x002BE7FC  # Thumb
ENGINE_FUNC_002C34A4 = 0x002C34A4
UI_FUNC_002C615C = 0x002C615C
UI_FUNC_002C6C10 = 0x002C6C10

STUB_ADDRS = [
    UI_FUNC_00282944,
    UI_FUNC_002829F0,
    UI_FUNC_002BE7FC,
    ENGINE_FUNC_002C34A4,
    UI_FUNC_002C615C,
    UI_FUNC_002C6C10,
]


@dataclass(frozen=True)
class ItemSpec:
    label: str | None
    item_type: int
    data_bytes: bytes
    param: int = 0
    item_val: int = 0
    scale: float = 1.0


@dataclass(frozen=True)
class Scenario:
    label: str
    title: str | None
    x: int
    y: int
    selected_idx: int
    display_flags: int
    count: int
    has_callback: bool
    has_cb_arg: bool
    cb_arg_val: int
    display_ctx_nonnull: bool
    items: tuple[ItemSpec, ...]
    initial_head_nonnull: bool = False


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    if data[:4] != b"\x7fELF":
        raise ValueError(f"not an ELF file: {obj_path}")

    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize = struct.unpack_from("<H", data, 46)[0]
    e_shnum = struct.unpack_from("<H", data, 48)[0]
    e_shstrndx = struct.unpack_from("<H", data, 50)[0]
    sections: list[tuple[int, ...]] = []
    for i in range(e_shnum):
        sections.append(
            struct.unpack_from("<10I", data, e_shoff + i * e_shentsize)
        )

    shstr_off = sections[e_shstrndx][4]

    def sh_name(name_off: int) -> str:
        end = data.index(b"\x00", shstr_off + name_off)
        return data[shstr_off + name_off : end].decode("ascii", errors="replace")

    symtab_sec = next(s for s in sections if s[1] == 2)
    strtab_sec = sections[symtab_sec[6]]

    def sym_info(idx: int) -> tuple[str, int, int]:
        ent = symtab_sec[4] + idx * symtab_sec[9]
        st_name, st_value, _, _, _, st_shndx = struct.unpack_from("<IIIBBH", data, ent)
        if st_name == 0:
            name = ""
        else:
            end = data.index(b"\x00", strtab_sec[4] + st_name)
            name = data[strtab_sec[4] + st_name : end].decode("ascii", errors="replace")
        return name, st_value, st_shndx

    rodata_map: dict[int, int] = {}
    rodata = bytearray()
    for idx, s in enumerate(sections):
        name = sh_name(s[0])
        if name.startswith(".rodata"):
            align = max(1, s[8])
            while len(rodata) % align != 0:
                rodata.append(0)
            rodata_map[idx] = len(rodata)
            rodata.extend(data[s[4] : s[4] + s[5]])

    funcs = extract_elf_functions_detailed(obj_path)
    if symbol not in funcs:
        raise ValueError(f"symbol {symbol!r} not found in {obj_path}")
    raw_code, _ = funcs[symbol]
    mutable = bytearray(raw_code)

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        count = rel_sec[5] // rel_sec[9]
        for i in range(count):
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
    source: Path = SOURCE, symbol: str = "h18_001b1a90_candidate"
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


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> str:
    if addr == 0:
        return "<NULL>"
    raw = bytes(uc.mem_read(addr, max_len))
    end = raw.find(b"\x00")
    if end != -1:
        raw = raw[:end]
    return raw.decode("ascii", errors="replace")


def format_2be7fc(uc: unicorn.Uc, fmt: str, r2: int, r3: int, sp: int) -> str:
    if fmt in ("%s", "%-s"):
        return read_cstr(uc, r2)
    if fmt == "%-12s":
        return f"{read_cstr(uc, r2):<12s}"
    if fmt == "%-12s>>":
        return f"{read_cstr(uc, r2):<12s}>>"
    if fmt == "%7s:":
        return f"{read_cstr(uc, r2):>7s}:"
    if fmt == "        %-d":
        val = struct.unpack("<i", struct.pack("<I", r2))[0]
        return f"        {val:d}"
    if fmt == "%-7s:%-d":
        s0 = read_cstr(uc, r2)
        val = struct.unpack("<i", struct.pack("<I", r3))[0]
        return f"{s0:<7s}:{val:d}"
    if fmt == "%-7s:%-d %%":
        s0 = read_cstr(uc, r2)
        val = struct.unpack("<i", struct.pack("<I", r3))[0]
        return f"{s0:<7s}:{val:d} %"
    if fmt == "%-7s:%-X":
        s0 = read_cstr(uc, r2)
        return f"{s0:<7s}:{r3:X}"
    if fmt == "%-7s:%-s":
        s0 = read_cstr(uc, r2)
        s1 = read_cstr(uc, r3)
        return f"{s0:<7s}:{s1}"
    if fmt in ("%-7s:%-4.1f", "%-7s:%-3.2f", "%-7s:%-1.3f"):
        s0 = read_cstr(uc, r2)
        dval = struct.unpack("<d", bytes(uc.mem_read(sp, 8)))[0]
        if fmt == "%-7s:%-4.1f":
            return f"{s0:<7s}:{dval:4.1f}"
        if fmt == "%-7s:%-3.2f":
            return f"{s0:<7s}:{dval:3.2f}"
        return f"{s0:<7s}:{dval:1.3f}"
    if "%X" in fmt:
        s0 = read_cstr(uc, r2)
        return fmt.replace("%-7s", f"{s0:<7s}").replace("%X", f"{r3:X}")
    if "%-7s" in fmt:
        s0 = read_cstr(uc, r2)
        return fmt.replace("%-7s", f"{s0:<7s}")
    return fmt


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)

    code_map_end = max(MIN_CODE_MAP_END, (CODE_BASE + len(image) + 0xFFF) & ~0xFFF)
    uc.mem_map(CODE_BASE, code_map_end - CODE_BASE)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    uc.mem_write(CALLBACK_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, BX_LR_THUMB if addr == UI_FUNC_002BE7FC else BX_LR_ARM)

    # Initialize globals
    uc.mem_write(G_DEBUG_TEXT_STATE, b"\x00" * 0x20)
    uc.mem_write(G_EFF_LIST_HEAD, b"\x00" * 0x10)
    uc.mem_write(G_EFF_LIST_TAIL, b"\x00" * 0x10)
    if scenario.initial_head_nonnull:
        prev_tail = ALLOC_BASE + (ALLOC_MAX - 1) * ALLOC_STRIDE
        uc.mem_write(G_EFF_LIST_HEAD + 0x0C, struct.pack("<I", prev_tail))
        uc.mem_write(G_EFF_LIST_TAIL + 0x0C, struct.pack("<I", prev_tail))

    # Populate strings, values, and items
    str_cursor = STRINGS_ADDR
    val_cursor = VALUES_ADDR

    def write_str(s: str | None) -> int:
        nonlocal str_cursor
        if s is None:
            return 0
        addr = str_cursor
        enc = s.encode("ascii") + b"\x00"
        uc.mem_write(addr, enc)
        str_cursor += (len(enc) + 3) & ~3
        return addr

    title_ptr = write_str(scenario.title)
    cb_ptr = CALLBACK_ADDR if scenario.has_callback else 0
    cb_arg_ptr = CB_ARG_ADDR if scenario.has_cb_arg else 0
    if scenario.has_cb_arg:
        uc.mem_write(CB_ARG_ADDR, struct.pack("<I", scenario.cb_arg_val & 0xFFFFFFFF))

    uc.mem_write(
        WORK_ADDR,
        struct.pack(
            "<IiiiIIiIIII",
            title_ptr,
            scenario.x,
            scenario.y,
            scenario.selected_idx,
            scenario.display_flags & 0xFFFFFFFF,
            ITEMS_ADDR,
            scenario.count,
            0,
            0,
            cb_ptr,
            0,
        ),
    )
    uc.mem_write(WORK_ADDR + 0x2C, struct.pack("<I", cb_arg_ptr))

    for idx, item in enumerate(scenario.items):
        lbl_ptr = write_str(item.label)
        data_ptr = val_cursor
        uc.mem_write(data_ptr, item.data_bytes)
        val_cursor += max(16, (len(item.data_bytes) + 3) & ~3)
        uc.mem_write(
            ITEMS_ADDR + idx * 0x18,
            struct.pack(
                "<IB3xIIif",
                lbl_ptr,
                item.item_type & 0xFF,
                data_ptr,
                item.param & 0xFFFFFFFF,
                item.item_val,
                item.scale,
            ),
        )

    trace: list[tuple[Any, ...]] = []
    alloc_idx = 0

    def on_stub(uc_inst: unicorn.Uc, addr: int, size: int, user_data: Any) -> None:
        nonlocal alloc_idx
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
        dbg_x, dbg_y, dbg_col = struct.unpack("<3i", bytes(uc_inst.mem_read(G_DEBUG_TEXT_STATE + 0x0C, 12)))

        if addr == UI_FUNC_002829F0:
            s0, s1, s2, s3 = struct.unpack("<4i", struct.pack("<4I", r0, r1, r2, r3))
            trace.append(("002829f0", s0, s1, s2, s3, dbg_x, dbg_y, dbg_col))
        elif addr == UI_FUNC_00282944:
            s0, s1, s2, s3 = struct.unpack("<4i", struct.pack("<4I", r0, r1, r2, r3))
            a4, a5 = struct.unpack("<2I", bytes(uc_inst.mem_read(sp, 8)))
            trace.append(("00282944", s0, s1, s2, s3, a4, a5, dbg_x, dbg_y, dbg_col))
        elif addr == UI_FUNC_002BE7FC:
            fmt = read_cstr(uc_inst, r1)
            out_s = format_2be7fc(uc_inst, fmt, r2, r3, sp)
            uc_inst.mem_write(r0, out_s.encode("ascii") + b"\x00")
            trace.append(("002be7fc", fmt, out_s, dbg_col))
            uc_inst.reg_write(A.UC_ARM_REG_R0, len(out_s))
        elif addr == ENGINE_FUNC_002C34A4:
            a4, a5 = struct.unpack("<2I", bytes(uc_inst.mem_read(sp, 8)))
            ptr = ALLOC_BASE + alloc_idx * ALLOC_STRIDE
            alloc_idx += 1
            uc_inst.mem_write(ptr, b"\x00" * ALLOC_STRIDE)
            trace.append(("002c34a4", r0, r1, r2, r3, a4, a5, ptr))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif addr == UI_FUNC_002C615C:
            s0, s1 = struct.unpack("<2i", struct.pack("<2I", r0, r1))
            q = int(s0 / s1) if s1 != 0 else 0
            trace.append(("002c615c", s0, s1, q))
            uc_inst.reg_write(A.UC_ARM_REG_R0, q & 0xFFFFFFFF)
        elif addr == UI_FUNC_002C6C10:
            q = (r0 // r1) if r1 != 0 else 0
            trace.append(("002c6c10", r0, r1, q))
            uc_inst.reg_write(A.UC_ARM_REG_R0, q & 0xFFFFFFFF)
        elif addr == CALLBACK_ADDR:
            trace.append(("callback", r0))

    for addr in STUB_ADDRS + [CALLBACK_ADDR]:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_stub, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, DISPLAY_CTX_ADDR if scenario.display_ctx_nonnull else 0)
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
        "debug_text_state": bytes(uc.mem_read(G_DEBUG_TEXT_STATE, 0x20)),
        "eff_list_head": bytes(uc.mem_read(G_EFF_LIST_HEAD, 0x10)),
        "eff_list_tail": bytes(uc.mem_read(G_EFF_LIST_TAIL, 0x10)),
        "alloc_region": bytes(uc.mem_read(ALLOC_BASE, ALLOC_MAX * ALLOC_STRIDE)),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d10"] == b["d8_d10"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["debug_text_state"] == b["debug_text_state"]
        and a["eff_list_head"] == b["eff_list_head"]
        and a["eff_list_tail"] == b["eff_list_tail"]
        and a["alloc_region"] == b["alloc_region"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="bit0_guard_early_return",
            title="SKIPPED",
            x=10,
            y=20,
            selected_idx=0,
            display_flags=0x01,
            count=2,
            has_callback=True,
            has_cb_arg=True,
            cb_arg_val=0x12345678,
            display_ctx_nonnull=True,
            items=(
                ItemSpec("A", 0x05, struct.pack("<i", 42)),
                ItemSpec("B", 0x0E, struct.pack("<B", 1)),
            ),
        ),
        Scenario(
            label="callback_and_flag80_guards",
            title="CB_TEST",
            x=12,
            y=24,
            selected_idx=0,
            display_flags=0x80,
            count=1,
            has_callback=True,
            has_cb_arg=True,
            cb_arg_val=0xCAFEBABE,
            display_ctx_nonnull=True,
            items=(ItemSpec("ITEM", 0x05, struct.pack("<i", 7)),),
        ),
        Scenario(
            label="numeric_bitflags_and_separator_00_to_19",
            title="DEBUG_1",
            x=16,
            y=32,
            selected_idx=2,
            display_flags=0x00,
            count=25,
            has_callback=True,
            has_cb_arg=False,
            cb_arg_val=0,
            display_ctx_nonnull=True,
            initial_head_nonnull=True,
            items=(
                ItemSpec("SPACER", 0x00, b"\x00" * 4),
                ItemSpec("S8", 0x01, struct.pack("<b", -25), scale=5.0),
                ItemSpec("U8", 0x02, struct.pack("<B", 200), scale=10.0),
                ItemSpec("S16", 0x03, struct.pack("<h", -1200), scale=3.0),
                ItemSpec("U16", 0x04, struct.pack("<H", 50000), scale=0.0),
                ItemSpec("S32", 0x05, struct.pack("<i", -999), scale=2.0),
                ItemSpec("U32D", 0x06, struct.pack("<I", 0x80000004), scale=2.0),
                ItemSpec("U32X", 0x07, struct.pack("<I", 0xABCDEF00), scale=16.0),
                ItemSpec("F32", 0x08, struct.pack("<f", 12.5), scale=0.0),
                ItemSpec("BIT9", 0x09, struct.pack("<II", 0x00, 0x00000010), param=0x10000010),
                ItemSpec("FLGA", 0x0A, struct.pack("<I", 0x04), param=0x04),
                ItemSpec("FLGB", 0x0B, struct.pack("<I", 0x04), param=0x04),
                ItemSpec("FLGC", 0x0C, struct.pack("<H", 0x00), param=0x02),
                ItemSpec("FLGD", 0x0D, struct.pack("<B", 0x08), param=0x08),
                ItemSpec("B_E", 0x0E, struct.pack("<B", 1)),
                ItemSpec("B_F", 0x0F, struct.pack("<B", 1)),
                ItemSpec("B_10", 0x10, struct.pack("<H", 0)),
                ItemSpec("B_11", 0x11, struct.pack("<I", 1)),
                ItemSpec("RGBA", 0x12, struct.pack("<I", 0x11223344)),
                ItemSpec("COLG", 0x14, struct.pack("<I", 0x11223344)),
                ItemSpec("COLB", 0x15, struct.pack("<I", 0x11223344)),
                ItemSpec("COLA", 0x16, struct.pack("<I", 0x11223344)),
                ItemSpec("BLEND", 0x17, struct.pack("<I", 3)),
                ItemSpec("LINE", 0x18, b"\x00" * 4),
                ItemSpec("HDR", 0x19, b"\x00" * 4, item_val=-2),
            ),
        ),
        Scenario(
            label="menu_and_enum_cases_1a_to_30",
            title=None,
            x=8,
            y=12,
            selected_idx=1,
            display_flags=0x04,
            count=24,
            has_callback=False,
            has_cb_arg=False,
            cb_arg_val=0,
            display_ctx_nonnull=False,
            items=(
                ItemSpec("MENU1", 0x1A, b"\x00" * 4, param=0x00000001, item_val=0),
                ItemSpec("MENU2", 0x1B, b"\x00" * 4, param=0x00FFFFFE, item_val=0),
                ItemSpec("MENU3", 0x1C, b"\x00" * 4, param=0xFFFFFFFF, item_val=0),
                ItemSpec("MENU4", 0x1D, b"\x00" * 4, param=0x00FFFFFF, item_val=0),
                ItemSpec("MODE20", 0x20, struct.pack("<B", 2)),
                ItemSpec("CNV21", 0x21, struct.pack("<B", 1)),
                ItemSpec("CTR22", 0x22, struct.pack("<B", 0)),
                ItemSpec("F32_23", 0x23, struct.pack("<f", 3.25)),
                ItemSpec("CYL24", 0x24, struct.pack("<B", 1)),
                ItemSpec("TGT25", 0x25, struct.pack("<B", 7)),
                ItemSpec("TGT26", 0x26, struct.pack("<I", 5)),
                ItemSpec("TGT27", 0x27, struct.pack("<B", 6)),
                ItemSpec("POS28", 0x28, struct.pack("<B", 4)),
                ItemSpec("DIR29", 0x29, struct.pack("<B", 10)),
                ItemSpec("HI2A", 0x2A, struct.pack("<I", 5 << 16)),
                ItemSpec("F32_2B", 0x2B, struct.pack("<f", 1.375)),
                ItemSpec("PCT2C", 0x2C, struct.pack("<h", 150), scale=2.0),
                ItemSpec("WRP2D", 0x2D, struct.pack("<I", 1)),
                ItemSpec("SID2E", 0x2E, struct.pack("<H", 2)),
                ItemSpec("BST2F_A", 0x2F, struct.pack("<B", 8)),
                ItemSpec("BST2F_B", 0x2F, struct.pack("<B", 99)),
                ItemSpec("ACT30_A", 0x30, struct.pack("<H", 0x1B)),
                ItemSpec("ACT30_B", 0x30, struct.pack("<H", 0x20)),
                ItemSpec(None, 0x19, b"\x00" * 4),
            ),
        ),
        Scenario(
            label="tail_enum_cases_31_to_3e_and_oob",
            title="TAIL",
            x=20,
            y=40,
            selected_idx=0,
            display_flags=0x10,
            count=15,
            has_callback=False,
            has_cb_arg=False,
            cb_arg_val=0,
            display_ctx_nonnull=True,
            items=(
                ItemSpec("ERR31", 0x31, b"\x00" * 4),
                ItemSpec("ERR32", 0x32, b"\x00" * 4),
                ItemSpec("ANI33", 0x33, struct.pack("<H", 1)),
                ItemSpec("ERR34", 0x34, b"\x00" * 4),
                ItemSpec("TRN35", 0x35, struct.pack("<I", 2)),
                ItemSpec("FAC36", 0x36, struct.pack("<B", 1)),
                ItemSpec("DIM37", 0x37, struct.pack("<B", 0)),
                ItemSpec("ON38", 0x38, struct.pack("<B", 2)),
                ItemSpec("DSH39", 0x39, b"\x00" * 4),
                ItemSpec("RNG3A", 0x3A, struct.pack("<I", 3)),
                ItemSpec("SND3B", 0x3B, struct.pack("<B", 2)),
                ItemSpec("SE3C", 0x3C, struct.pack("<B", 1)),
                ItemSpec("OP3D", 0x3D, struct.pack("<I", 1)),
                ItemSpec("LIT3E", 0x3E, struct.pack("<I", 3)),
                ItemSpec("OOB3F", 0x3F, b"\x00" * 4, item_val=-1),
            ),
        ),
    ]

    for k in range(extra_cases):
        rand_items: list[ItemSpec] = []
        n_items = rng.randint(3, 10)
        for j in range(n_items):
            t = rng.choice([0x01, 0x05, 0x08, 0x0A, 0x0B, 0x13, 0x17, 0x18, 0x20, 0x25, 0x2C, 0x2F, 0x30, 0x3C, 0x3E])
            if t in (0x08,):
                d = struct.pack("<f", rng.uniform(-50.0, 50.0))
            elif t == 0x2C:
                d = struct.pack("<h", rng.randint(-200, 200))
            elif t == 0x30:
                d = struct.pack("<H", rng.randint(0, 0x1D))
            else:
                d = struct.pack("<I", rng.randint(0, 0xFFFFFFFF))
            rand_items.append(
                ItemSpec(
                    label=f"R{k}_{j}",
                    item_type=t,
                    data_bytes=d,
                    param=rng.choice([0, 1, 0x10, 0x00FFFFFE, 0xFFFFFFFF]),
                    item_val=rng.choice([0, -1, -2]),
                    scale=rng.choice([0.0, 1.0, 2.0, 4.0]),
                )
            )
        scenarios.append(
            Scenario(
                label=f"random_{k}",
                title="RAND" if rng.random() < 0.5 else None,
                x=rng.randint(0, 100),
                y=rng.randint(0, 100),
                selected_idx=rng.randint(0, n_items - 1),
                display_flags=rng.choice([0x00, 0x04, 0x10]),
                count=n_items,
                has_callback=rng.random() < 0.5,
                has_cb_arg=rng.random() < 0.5,
                cb_arg_val=rng.randint(0, 0xFFFFFFFF),
                display_ctx_nonnull=rng.random() < 0.5,
                items=tuple(rand_items),
            )
        )
    return scenarios


def run(
    image_path: Path,
    out_dir: Path,
    seed: int = 18,
    cases: int = 2,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = out_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"{report_path} already exists; pass --overwrite to replace")
    out_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    if hashlib.sha256(image).hexdigest() != REFERENCE_SHA256:
        raise ValueError(f"unexpected image SHA-256 for {image_path}")

    cand_code, cand_rodata, meta = compile_candidate(SOURCE)
    rng = random.Random(seed)
    scenarios = build_test_scenarios(rng, cases)

    direct_results: list[dict[str, Any]] = []
    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d10"] == VFP_CALLEE_SENTINELS
            and cand["d8_d10"] == VFP_CALLEE_SENTINELS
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
            "inverted_bit0_guard",
            "if ((read_at<u32>(work, 0x10) & 1u) != 0u) {",
            "if ((read_at<u32>(work, 0x10) & 1u) == 0u) {",
            scenarios[0],
        ),
        (
            "wrong_flag80_guard",
            "if ((read_at<u32>(work, 0x10) & 0x80u) != 0u) {",
            "if ((read_at<u32>(work, 0x10) & 0x40u) != 0u) {",
            scenarios[1],
        ),
        (
            "wrong_box_height_stride",
            "ui_func_002829f0(x, y, 0x96, 4 + count_for_box * 10);",
            "ui_func_002829f0(x, y, 0x96, 4 + count_for_box * 8);",
            scenarios[2],
        ),
        (
            "wrong_separator_y_step",
            "advance_y(5);",
            "advance_y(10);",
            scenarios[2],
        ),
        (
            "wrong_case_0b_polarity",
            'buf, "%-7s:%-s", label, ((read_at<u32>(data_ptr, 0) & param) != 0u) ? "OFF" : "ON");',
            'buf, "%-7s:%-s", label, ((read_at<u32>(data_ptr, 0) & param) != 0u) ? "ON" : "OFF");',
            scenarios[2],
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
            "reason": "0 direct/pointer callers in code.bin (unreferenced debug inspector); all 6 callees plus indirect callback blx are traced with full register, VFP, formatted-string, and global/heap state parity.",
        },
        "limitations": [
            "All 6 external callees (including Thumb 0x002BE7FC) and the indirect callback blx are stubbed at their pinned VAs with deterministic behavior and full argument/output tracing.",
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
