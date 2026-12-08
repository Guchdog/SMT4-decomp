#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for btlUI_DrawUp span (0x001B71E0..0x001B7E78)."""
from __future__ import annotations

import argparse
import hashlib
import json
import math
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001b71e0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001b71e0-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
SPAN_ADDR = 0x001B71E0
SPAN_END = 0x001B7E78
SPAN_ORIG_SIZE = SPAN_END - SPAN_ADDR  # 3224 bytes

FUNCTIONS = {
    "h18_001b71e0_candidate": {"addr": 0x001B71E0, "orig_size": 1836},
    "h18_001b790c_candidate": {"addr": 0x001B790C, "orig_size": 1388},
}

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000
APPLY_CB_124C = INJECT_ADDR + 0xE000
APPLY_CB_12AC = INJECT_ADDR + 0xE100

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000

BUF_ADDR = DATA_ADDR + 0x00001000       # 0x10000 bytes for UI buffer (0xE000 + 12*0x14C)
RENDER_MGR_ADDR = DATA_ADDR + 0x00012000
RENDER_STACK_124C_OFF = 0x124C
RENDER_STACK_12AC_OFF = 0x12AC
LAYOUT_OBJ_BASE = DATA_ADDR + 0x00014000
LAYOUT_BOUNDS_BASE = DATA_ADDR + 0x00014400

WORK_ADDR = DATA_ADDR + 0x00020000
CAM_ADDR = DATA_ADDR + 0x00024000
UNITS_ADDR = DATA_ADDR + 0x00028000     # 0x6D * 0x14C = 0x8D24 bytes
UNIT_DATA_BASE = DATA_ADDR + 0x00034000
GLOBAL_UI_ADDR = DATA_ADDR + 0x00040000
GLOBAL_REC_ARR = DATA_ADDR + 0x00044000

G_BTL_UI_MANAGER_ADDR = 0x00439C88
G_RENDER_MANAGER_PTR_ADDR = 0x0044EA00
G_CAMERA_MGR_PTR_ADDR = 0x004342C8

# Callees for btlUI_DrawUp
UI_FUNC_002A63F8 = 0x002A63F8
UI_FUNC_002C3BA8 = 0x002C3BA8
UI_FUNC_002C5F7C = 0x002C5F7C
UI_FUNC_00224E7C = 0x00224E7C
UI_FUNC_002BA46C = 0x002BA46C
SCRIPT_VM_FUNC_002B2808 = 0x002B2808
UI_FUNC_002B9708 = 0x002B9708
BATTLE_FUNC_002C5FA4 = 0x002C5FA4
UI_FUNC_002253FC = 0x002253FC
UI_FUNC_00218B54 = 0x00218B54
UI_FUNC_0033CEB8 = 0x0033CEB8
UI_FUNC_002BF710 = 0x002BF710
UI_FUNC_002BF460 = 0x002BF460
UI_FUNC_002BE77C = 0x002BE77C
UI_FUNC_002C1D3C = 0x002C1D3C
UI_FUNC_002B7978 = 0x002B7978
UI_FUNC_002BF6D0 = 0x002BF6D0
UI_FUNC_002BE7FC = 0x002BE7FC
UI_FUNC_002C1B64 = 0x002C1B64
UI_FUNC_002C1ABC = 0x002C1ABC

# Callees for btlUnit_Calc
UI_FUNC_002C0AC8 = 0x002C0AC8
UI_FUNC_0027DD78 = 0x0027DD78
UI_FUNC_002820A4 = 0x002820A4
UI_FUNC_0027DD20 = 0x0027DD20
UI_FUNC_0027DCA0 = 0x0027DCA0
UI_FUNC_00282B94 = 0x00282B94
UI_FUNC_00297004 = 0x00297004
UI_FUNC_0027DC58 = 0x0027DC58
UI_FUNC_00293CA8 = 0x00293CA8
UI_FUNC_002C615C = 0x002C615C
UI_FUNC_00293C98 = 0x00293C98
UI_FUNC_003C1974 = 0x003C1974
UI_FUNC_003C1710 = 0x003C1710
UI_FUNC_0027DC18 = 0x0027DC18
UI_FUNC_002B740C = 0x002B740C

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
VFP_D_REGS = [getattr(A, f"UC_ARM_REG_D{8 + i}") for i in range(8)]
VFP_D_SENTINELS = [0xD8D8000000000008 + (i << 40) + i for i in range(8)]
BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)

ALL_READY = {(0x14, i) for i in range(5)} | {(0x15, i) for i in range(4)}


def f32_bits(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def bits_f32(bits: int) -> float:
    return struct.unpack("<f", struct.pack("<I", bits & 0xFFFFFFFF))[0]


def extract_rodata_and_relocs(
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

    sym_offset = None
    for idx in range(symtab[5] // 16):
        name, st_value, _ = sym_info(idx)
        if name == symbol:
            sym_offset = st_value
            break
    if sym_offset is None:
        raise ValueError(f"candidate symbol missing in symtab: {symbol}")

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)
    sym_end = sym_offset + len(code_bytes)

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            if not (sym_offset <= r_off < sym_end):
                continue
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
            if sec_name == ".text" or s_name == ".text":
                sym_base = target_addr - sym_offset + s_val
            elif s_shndx in rodata_map:
                sym_base = rodata_addr + rodata_map[s_shndx] + s_val
            elif s_name in ("__aeabi_idivmod", "__aeabi_uidivmod"):
                sym_base = UI_FUNC_002C615C
            else:
                raise ValueError(
                    f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            local_off = r_off - sym_offset
            if r_type in (2, 38):
                orig = struct.unpack_from("<I", mutable, local_off)[0]
                struct.pack_into("<I", mutable, local_off, (sym_base + orig) & 0xFFFFFFFF)
            elif r_type in (28, 29) and s_name in ("__aeabi_idivmod", "__aeabi_uidivmod"):
                pc = target_addr + local_off + 8
                disp = (UI_FUNC_002C615C - pc) >> 2
                insn = struct.unpack_from("<I", mutable, local_off)[0]
                struct.pack_into("<I", mutable, local_off, (insn & 0xFF000000) | (disp & 0x00FFFFFF))
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x} sym={s_name!r}")

    return bytes(mutable), rodata


def compile_candidates(source: Path = SOURCE) -> tuple[dict[str, tuple[bytes, bytes]], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        compiled: dict[str, tuple[bytes, bytes]] = {}
        sizes: dict[str, int] = {}
        for idx, sym in enumerate(FUNCTIONS):
            target_addr = INJECT_ADDR + idx * 0x1000
            code, rodata = extract_rodata_and_relocs(obj, sym, target_addr, RODATA_ADDR)
            compiled[sym] = (code, rodata)
            sizes[sym] = len(code)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "compiled_sizes": sizes,
        }
        return compiled, meta


def make_uc(image: bytes, rodata: bytes = b"") -> unicorn.Uc:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Enable VFPv2 coprocessor (CP10/CP11) + FPEXC.EN
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_D_REGS, VFP_D_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    return uc


def collect_abi(uc: unicorn.Uc) -> dict[str, Any]:
    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0),
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "d8_d15": [uc.reg_read(reg) for reg in VFP_D_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def abi_ok(state: dict[str, Any]) -> bool:
    return (
        state["r4_r11"] == CALLEE_SENTINELS
        and state["d8_d15"] == VFP_D_SENTINELS
        and state["sp"] == SP_INIT
        and state["pc"] == RETURN_ADDR
    )


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> bytes:
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(b"\x00")
    return raw[:nul] if nul >= 0 else raw


def exec_draw_up(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    *,
    buf_ptr: int,
    ready_set: set[tuple[int, int]],
    flag_00: int,
    cursor_idx: int,
    tex_idx: int,
    bustup_depth: float,
    win_depth: float,
    tex_table: list[int],
    entries: list[dict[str, Any]],
    flag_7e4b: int,
    val_7e38: int,
    val_7ee0: float,
) -> dict[str, Any]:
    uc = make_uc(image, cand_rodata)
    entry = FUNCTIONS["h18_001b71e0_candidate"]["addr"]
    if cand_code is not None:
        entry = INJECT_ADDR
        uc.mem_write(entry, cand_code)

    # Populate BtlUIManagerView at 0x00439C88
    uc.mem_write(
        G_BTL_UI_MANAGER_ADDR,
        struct.pack(
            "<B3xIIff12xI",
            flag_00 & 0xFF,
            cursor_idx & 0xFFFFFFFF,
            tex_idx & 0xFFFFFFFF,
            bustup_depth,
            win_depth,
            buf_ptr & 0xFFFFFFFF,
        ),
    )
    for i, tv in enumerate(tex_table[:16]):
        uc.mem_write(G_BTL_UI_MANAGER_ADDR + 0x38 + i * 2, struct.pack("<H", tv & 0xFFFF))

    # Populate RenderManagerView
    uc.mem_write(G_RENDER_MANAGER_PTR_ADDR, struct.pack("<I", RENDER_MGR_ADDR))
    for off, cb in ((RENDER_STACK_124C_OFF, APPLY_CB_124C), (RENDER_STACK_12AC_OFF, APPLY_CB_12AC)):
        st = RENDER_MGR_ADDR + off
        uc.mem_write(st + 0x00, struct.pack("<II", 0, 0))
        uc.mem_write(st + 0x08, struct.pack("<4I", 0x10, 0x20, 0x30, 0x40))
        uc.mem_write(st + 0x18, struct.pack("<B3xI", 1, cb))

    # Populate UI buffer if non-null
    if buf_ptr != 0:
        uc.mem_write(buf_ptr + 0x7E20, struct.pack("<I", DATA_ADDR + 0x00015000))
        uc.mem_write(buf_ptr + 0x7E38, struct.pack("<I", val_7e38 & 0xFFFFFFFF))
        uc.mem_write(buf_ptr + 0x7E4B, struct.pack("<B", flag_7e4b & 0xFF))
        uc.mem_write(buf_ptr + 0x7EE0, struct.pack("<f", val_7ee0))
        for idx, ent in enumerate(entries[:12]):
            base = buf_ptr + 0xE000 + idx * 0x14C
            uc.mem_write(base + 0x1BD, struct.pack("<B", ent["f1bd"] & 0xFF))
            uc.mem_write(base + 0x1C4, struct.pack("<H", ent["f1c4"] & 0xFFFF))
            uc.mem_write(base + 0x1C8, struct.pack("<f", ent["f1c8"]))
            uc.mem_write(base + 0x1D0, struct.pack("<ff", ent["x"], ent["y"]))

    # Pre-populate layout objects for ui_func_002bf6d0
    layout_map = {
        (0x0E, 0x43): (0, 10, 20, 30, 41),
        (0x0E, 0x45): (1, -12, 34, 17, 25),
        (0x0E, 0x3D): (2, 100, 50, 80, 16),
    }
    for key, (slot, ox, oy, bw, bh) in layout_map.items():
        obj_addr = LAYOUT_OBJ_BASE + slot * 0x20
        bnd_addr = LAYOUT_BOUNDS_BASE + slot * 0x10
        uc.mem_write(bnd_addr, struct.pack("<hh", bw, bh))
        uc.mem_write(obj_addr + 0x08, struct.pack("<hhI", ox, oy, bnd_addr))

    stubs = [
        UI_FUNC_002A63F8,
        UI_FUNC_002C3BA8,
        UI_FUNC_002C5F7C,
        UI_FUNC_00224E7C,
        UI_FUNC_002BA46C,
        SCRIPT_VM_FUNC_002B2808,
        UI_FUNC_002B9708,
        BATTLE_FUNC_002C5FA4,
        UI_FUNC_002253FC,
        UI_FUNC_00218B54,
        UI_FUNC_0033CEB8,
        UI_FUNC_002BF710,
        UI_FUNC_002BF460,
        UI_FUNC_002BE77C,
        UI_FUNC_002C1D3C,
        UI_FUNC_002B7978,
        UI_FUNC_002BF6D0,
        UI_FUNC_002BE7FC,
        UI_FUNC_002C1B64,
        UI_FUNC_002C1ABC,
        APPLY_CB_124C,
        APPLY_CB_12AC,
    ]
    for addr in stubs:
        uc.mem_write(addr, BX_LR_THUMB if addr == UI_FUNC_002BE7FC else BX_LR_ARM)

    trace: list[tuple[Any, ...]] = []

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
        if addr == UI_FUNC_002A63F8:
            g = u.reg_read(A.UC_ARM_REG_R0)
            idx = u.reg_read(A.UC_ARM_REG_R1)
            ret = 1 if (g, idx) in ready_set else 0
            trace.append(("002a63f8", g, idx, ret))
            u.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == UI_FUNC_002C3BA8:
            trace.append(("002c3ba8", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_002C5F7C:
            a, b = u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)
            ret = 0x55AA
            trace.append(("002c5f7c", a, b, ret))
            u.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == UI_FUNC_00224E7C:
            trace.append(("00224e7c", u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)))
        elif addr == UI_FUNC_002BA46C:
            mgr = u.reg_read(A.UC_ARM_REG_R0)
            s0_b = u.reg_read(A.UC_ARM_REG_S0)
            out_f = bits_f32(s0_b) * 255.0
            out_b = f32_bits(out_f)
            trace.append(("002ba46c", mgr, round(bits_f32(s0_b), 5)))
            u.reg_write(A.UC_ARM_REG_S0, out_b)
        elif addr == SCRIPT_VM_FUNC_002B2808:
            r0 = u.reg_read(A.UC_ARM_REG_R0)
            r1 = struct.unpack("<i", struct.pack("<I", u.reg_read(A.UC_ARM_REG_R1)))[0]
            r2 = struct.unpack("<i", struct.pack("<I", u.reg_read(A.UC_ARM_REG_R2)))[0]
            trace.append(("002b2808", r0, r1, r2))
        elif addr == UI_FUNC_002B9708:
            r0 = u.reg_read(A.UC_ARM_REG_R0)
            s0_f = bits_f32(u.reg_read(A.UC_ARM_REG_S0))
            trace.append(("002b9708", r0, round(s0_f, 4)))
        elif addr == BATTLE_FUNC_002C5FA4:
            a, b, c = u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1), u.reg_read(A.UC_ARM_REG_R2)
            ret = (a << 8) | b
            trace.append(("002c5fa4", a, b, c, ret))
            u.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == UI_FUNC_002253FC:
            trace.append(("002253fc", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_00218B54:
            trace.append(("00218b54", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_0033CEB8:
            trace.append(("0033ceb8", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_002BF710:
            trace.append(("002bf710", round(bits_f32(u.reg_read(A.UC_ARM_REG_S0)), 5)))
        elif addr == UI_FUNC_002BF460:
            sp_cur = u.reg_read(A.UC_ARM_REG_SP)
            a4, a5 = struct.unpack("<ii", u.mem_read(sp_cur, 8))
            trace.append((
                "002bf460",
                u.reg_read(A.UC_ARM_REG_R0),
                u.reg_read(A.UC_ARM_REG_R1),
                u.reg_read(A.UC_ARM_REG_R2),
                u.reg_read(A.UC_ARM_REG_R3),
                a4,
                a5,
            ))
        elif addr == UI_FUNC_002BE77C:
            r0 = u.reg_read(A.UC_ARM_REG_R0)
            r1 = u.reg_read(A.UC_ARM_REG_R1)
            txt = read_cstr(u, u.reg_read(A.UC_ARM_REG_R2))
            svals = tuple(
                round(bits_f32(u.reg_read(getattr(A, f"UC_ARM_REG_S{k}"))), 4)
                for k in range(5)
            )
            trace.append(("002be77c", r0, r1, txt, svals))
        elif addr == UI_FUNC_002C1D3C:
            trace.append(("002c1d3c", u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)))
        elif addr == UI_FUNC_002B7978:
            c0 = struct.unpack("<4f", u.mem_read(u.reg_read(A.UC_ARM_REG_R0), 16))
            svals = tuple(
                round(bits_f32(u.reg_read(getattr(A, f"UC_ARM_REG_S{k}"))), 4)
                for k in range(5)
            )
            trace.append(("002b7978", tuple(round(x, 4) for x in c0), svals))
        elif addr == UI_FUNC_002BF6D0:
            a0, a1 = u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)
            slot = layout_map[(a0, a1)][0]
            obj_addr = LAYOUT_OBJ_BASE + slot * 0x20
            trace.append(("002bf6d0", a0, a1))
            u.reg_write(A.UC_ARM_REG_R0, obj_addr)
        elif addr == UI_FUNC_002BE7FC:
            dst = u.reg_read(A.UC_ARM_REG_R0)
            fmt = read_cstr(u, u.reg_read(A.UC_ARM_REG_R1)).decode("ascii", errors="replace")
            if "%d" in fmt:
                val = struct.unpack("<i", struct.pack("<I", u.reg_read(A.UC_ARM_REG_R2)))[0]
                out_s = fmt.replace("%d", str(val))
            elif "%f" in fmt:
                lo, hi = u.reg_read(A.UC_ARM_REG_R2), u.reg_read(A.UC_ARM_REG_R3)
                dval = struct.unpack("<d", struct.pack("<II", lo, hi))[0]
                out_s = fmt.replace("%f", f"{dval:.3f}")
            else:
                out_s = fmt
            b = out_s.encode("ascii") + b"\x00"
            u.mem_write(dst, b)
            trace.append(("002be7fc", fmt, out_s))
            u.reg_write(A.UC_ARM_REG_R0, len(out_s))
        elif addr == UI_FUNC_002C1B64:
            trace.append(("002c1b64", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_002C1ABC:
            trace.append(("002c1abc", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == APPLY_CB_124C:
            trace.append(("apply_124c", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == APPLY_CB_12AC:
            trace.append(("apply_12ac", u.reg_read(A.UC_ARM_REG_R0)))

    for addr in stubs:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_code, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_R0, 0x20000100)
    uc.emu_start(entry, RETURN_ADDR, count=60000)

    out = collect_abi(uc)
    out["trace"] = trace
    out["stack_124c"] = bytes(uc.mem_read(RENDER_MGR_ADDR + RENDER_STACK_124C_OFF, 0x20))
    out["stack_12ac"] = bytes(uc.mem_read(RENDER_MGR_ADDR + RENDER_STACK_12AC_OFF, 0x20))
    if buf_ptr != 0:
        out["entry_168s"] = [
            struct.unpack("<I", uc.mem_read(buf_ptr + 0xE000 + i * 0x14C + 0x168, 4))[0]
            for i in range(12)
        ]
    else:
        out["entry_168s"] = []
    return out


def exec_unit_calc(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    *,
    cam_ptr: int,
    cam_floats: list[float],
    units: list[dict[str, Any]],
    unit_data_entries: dict[int, dict[str, Any]],
) -> dict[str, Any]:
    uc = make_uc(image, cand_rodata)
    entry = FUNCTIONS["h18_001b790c_candidate"]["addr"]
    if cand_code is not None:
        entry = INJECT_ADDR + 0x1000
        uc.mem_write(entry, cand_code)

    uc.mem_write(G_CAMERA_MGR_PTR_ADDR, struct.pack("<I", cam_ptr & 0xFFFFFFFF))
    if cam_ptr != 0:
        uc.mem_write(CAM_ADDR, struct.pack("<8f", *cam_floats[:8]))

    uc.mem_write(WORK_ADDR + 0x1E98, struct.pack("<I", UNITS_ADDR))
    uc.mem_write(GLOBAL_UI_ADDR + 0x1FC0, struct.pack("<I", GLOBAL_REC_ARR))

    for idx, u in enumerate(units[:0x6D]):
        base = UNITS_ADDR + idx * 0x114
        uc.mem_write(base + 0x48, struct.pack("<II", u["state"], u["cur4c"]))
        uc.mem_write(base + 0x50, struct.pack("<I", u["flags"]))
        uc.mem_write(base + 0x5A, struct.pack("<H", u["f5a"] & 0xFFFF))
        uc.mem_write(base + 0x60, struct.pack("<hh", u["idx60"], u["unit_id"]))
        uc.mem_write(base + 0x64, struct.pack("<I", u["color64"]))
        uc.mem_write(base + 0x70, struct.pack("<IIII", u["dur70"], u["cur74"], u["dur78"], u["cur7c"]))
        uc.mem_write(base + 0x84, struct.pack("<II", u["c_from"], u["c_to"]))
        uc.mem_write(base + 0x98, struct.pack("<III", u["t98"], u["lim9c"], u["limA0"]))
        uc.mem_write(base + 0xA4, struct.pack("<f", u["fA4"]))
        uc.mem_write(base + 0xB8, struct.pack("<f", u["fB8"]))
        uc.mem_write(base + 0xDC, struct.pack("<f", u["fDC"]))

    for uid, ud in unit_data_entries.items():
        ud_addr = UNIT_DATA_BASE + uid * 0x100
        uc.mem_write(ud_addr + 0x00, struct.pack("<B", ud["b00"] & 0xFF))
        for k in range(4):
            uc.mem_write(ud_addr + 0x0C + k * 4, struct.pack("<I", 0x20070000 + uid * 0x10 + k * 4))
        uc.mem_write(ud_addr + 0xFA, struct.pack("<H", ud["fa"] & 0xFFFF))

    stubs = [
        UI_FUNC_002C0AC8,
        UI_FUNC_0027DD78,
        UI_FUNC_002820A4,
        UI_FUNC_0027DD20,
        UI_FUNC_0027DCA0,
        UI_FUNC_00282B94,
        UI_FUNC_00297004,
        UI_FUNC_0027DC58,
        UI_FUNC_00293CA8,
        UI_FUNC_002C615C,
        UI_FUNC_00293C98,
        UI_FUNC_003C1974,
        UI_FUNC_003C1710,
        UI_FUNC_0027DC18,
        UI_FUNC_002B740C,
    ]
    for addr in stubs:
        uc.mem_write(addr, BX_LR_THUMB if addr == UI_FUNC_002BE7FC else BX_LR_ARM)

    trace: list[tuple[Any, ...]] = []

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
        if addr == UI_FUNC_002C0AC8:
            trace.append(("002c0ac8", u.reg_read(A.UC_ARM_REG_R0)))
            u.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
        elif addr == UI_FUNC_0027DD78:
            trace.append(("0027dd78", u.reg_read(A.UC_ARM_REG_R0)))
            u.reg_write(A.UC_ARM_REG_R0, CAM_ADDR)
        elif addr == UI_FUNC_002820A4:
            y = bits_f32(u.reg_read(A.UC_ARM_REG_S0))
            x = bits_f32(u.reg_read(A.UC_ARM_REG_S1))
            res = math.atan2(y, x)
            trace.append(("002820a4", round(y, 5), round(x, 5)))
            u.reg_write(A.UC_ARM_REG_S0, f32_bits(res))
        elif addr == UI_FUNC_0027DD20:
            w, un = u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)
            idx = (un - UNITS_ADDR) // 0x114
            ret = -1 if (idx % 3 == 2) else (idx % 2)
            trace.append(("0027dd20", w, un, ret))
            u.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        elif addr == UI_FUNC_0027DCA0:
            w = u.reg_read(A.UC_ARM_REG_R0)
            uid = struct.unpack("<i", struct.pack("<I", u.reg_read(A.UC_ARM_REG_R1)))[0]
            ret = (UNIT_DATA_BASE + uid * 0x100) if uid in unit_data_entries else 0
            trace.append(("0027dca0", w, uid, ret))
            u.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == UI_FUNC_00282B94:
            uid = struct.unpack("<i", struct.pack("<I", u.reg_read(A.UC_ARM_REG_R1)))[0]
            trace.append(("00282b94", u.reg_read(A.UC_ARM_REG_R0), uid))
        elif addr == UI_FUNC_00297004:
            a, b = u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)
            trace.append(("00297004", a, b))
            u.reg_write(A.UC_ARM_REG_R0, 4)
        elif addr == UI_FUNC_0027DC58:
            trace.append(("0027dc58", u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)))
        elif addr == UI_FUNC_00293CA8:
            trace.append(("00293ca8", u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)))
            u.reg_write(A.UC_ARM_REG_S0, f32_bits(3.0))
        elif addr == UI_FUNC_002C615C:
            a = struct.unpack("<i", struct.pack("<I", u.reg_read(A.UC_ARM_REG_R0)))[0]
            b = struct.unpack("<i", struct.pack("<I", u.reg_read(A.UC_ARM_REG_R1)))[0]
            q = int(a / b) if b != 0 else 0
            rem = a - q * b if b != 0 else 0
            trace.append(("002c615c", a, b, rem))
            u.reg_write(A.UC_ARM_REG_R0, q & 0xFFFFFFFF)
            u.reg_write(A.UC_ARM_REG_R1, rem & 0xFFFFFFFF)
        elif addr == UI_FUNC_00293C98:
            trace.append(("00293c98",))
            u.reg_write(A.UC_ARM_REG_R0, GLOBAL_UI_ADDR)
        elif addr == UI_FUNC_003C1974:
            trace.append(("003c1974", u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)))
        elif addr == UI_FUNC_003C1710:
            trace.append(("003c1710", u.reg_read(A.UC_ARM_REG_R0), u.reg_read(A.UC_ARM_REG_R1)))
        elif addr == UI_FUNC_0027DC18:
            trace.append(("0027dc18",))
            u.reg_write(A.UC_ARM_REG_S0, f32_bits(0.5))
        elif addr == UI_FUNC_002B740C:
            x = bits_f32(u.reg_read(A.UC_ARM_REG_S0))
            c = math.cos(x)
            trace.append(("002b740c", round(x, 4)))
            u.reg_write(A.UC_ARM_REG_S0, f32_bits(c))

    for addr in stubs:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_code, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_R0, 0x20000100)
    uc.emu_start(entry, RETURN_ADDR, count=300000)

    out = collect_abi(uc)
    out["trace"] = trace
    out["units_bytes"] = bytes(uc.mem_read(UNITS_ADDR, len(units) * 0x114))
    out["global_rec_bytes"] = bytes(uc.mem_read(GLOBAL_REC_ARR, 0x2000))
    return out


def make_default_entries(active_indices: set[int], sub_indices: set[int]) -> list[dict[str, Any]]:
    entries = []
    for i in range(12):
        entries.append(
            {
                "f1c4": 1 if i in active_indices else 0,
                "f1bd": 1 if i in sub_indices else 0,
                "f1c8": 1.25 + i * 0.5,
                "x": 10.0 + i * 3.0,
                "y": 20.0 + i * 2.0,
            }
        )
    return entries


def build_draw_up_scenarios(rng: random.Random, extra_cases: int) -> list[dict[str, Any]]:
    scenarios: list[dict[str, Any]] = [
        {
            "label": "null_buffer",
            "buf_ptr": 0,
            "ready_set": set(ALL_READY),
            "flag_00": 0,
            "cursor_idx": 0,
            "tex_idx": 0,
            "bustup_depth": 0.5,
            "win_depth": 0.75,
            "tex_table": [10, 20, 30, 40],
            "entries": make_default_entries(set(), set()),
            "flag_7e4b": 0,
            "val_7e38": 0,
            "val_7ee0": 0.5,
        },
        {
            "label": "not_ready_8_of_9",
            "buf_ptr": BUF_ADDR,
            "ready_set": set(ALL_READY) - {(0x15, 2)},
            "flag_00": 1,
            "cursor_idx": 2,
            "tex_idx": 1,
            "bustup_depth": 0.5,
            "win_depth": 0.75,
            "tex_table": [10, 20, 30, 40],
            "entries": make_default_entries({0, 1}, {0}),
            "flag_7e4b": 1,
            "val_7e38": 0x0E,
            "val_7ee0": 0.5,
        },
        {
            "label": "ready_minimal",
            "buf_ptr": BUF_ADDR,
            "ready_set": set(ALL_READY),
            "flag_00": 0,
            "cursor_idx": 0,
            "tex_idx": 0,
            "bustup_depth": 0.25,
            "win_depth": 0.5,
            "tex_table": [1, 2, 3, 4],
            "entries": make_default_entries(set(), set()),
            "flag_7e4b": 0,
            "val_7e38": 0x0D,
            "val_7ee0": 0.5,
        },
        {
            "label": "ready_full_overlay",
            "buf_ptr": BUF_ADDR,
            "ready_set": set(ALL_READY),
            "flag_00": 1,
            "cursor_idx": 3,
            "tex_idx": 2,
            "bustup_depth": 0.6,
            "win_depth": 0.9,
            "tex_table": [11, 22, 33, 44],
            "entries": make_default_entries({0, 3, 7, 11}, {3, 11}),
            "flag_7e4b": 1,
            "val_7e38": 0x0E,
            "val_7ee0": 0.4,
        },
    ]
    for idx in range(extra_cases):
        active = {i for i in range(12) if rng.random() < 0.35}
        sub = {i for i in active if rng.random() < 0.5}
        scenarios.append(
            {
                "label": f"rand_draw_up_{idx}",
                "buf_ptr": BUF_ADDR,
                "ready_set": set(ALL_READY),
                "flag_00": rng.randint(0, 1),
                "cursor_idx": rng.randint(0, 5),
                "tex_idx": rng.randint(0, 3),
                "bustup_depth": round(rng.uniform(0.1, 1.0), 3),
                "win_depth": round(rng.uniform(0.1, 1.0), 3),
                "tex_table": [rng.randint(1, 50) for _ in range(4)],
                "entries": make_default_entries(active, sub),
                "flag_7e4b": rng.randint(0, 1),
                "val_7e38": 0x0E if rng.random() < 0.5 else 0x05,
                "val_7ee0": round(rng.uniform(0.1, 1.0), 3),
            }
        )
    return scenarios


def make_unit(
    *,
    state: int = 0,
    cur4c: int = 0,
    flags: int = 0,
    f5a: int = 1,
    idx60: int = -1,
    unit_id: int = 0,
    color64: int = 0xFFFFFFFF,
    dur70: int = 10,
    cur74: int = 0,
    dur78: int = 10,
    cur7c: int = 0,
    c_from: int = 0x10203040,
    c_to: int = 0x8010F020,
    t98: int = 0,
    lim9c: int = 5,
    limA0: int = 10,
    fA4: float = 0.5,
    fB8: float = 2.0,
    fDC: float = 1.0,
) -> dict[str, Any]:
    return {
        "state": state,
        "cur4c": cur4c,
        "flags": flags,
        "f5a": f5a,
        "idx60": idx60,
        "unit_id": unit_id,
        "color64": color64,
        "dur70": dur70,
        "cur74": cur74,
        "dur78": dur78,
        "cur7c": cur7c,
        "c_from": c_from,
        "c_to": c_to,
        "t98": t98,
        "lim9c": lim9c,
        "limA0": limA0,
        "fA4": fA4,
        "fB8": fB8,
        "fDC": fDC,
    }


def build_unit_calc_scenarios(rng: random.Random, extra_cases: int) -> list[dict[str, Any]]:
    ud = {
        0: {"b00": 0x01, "fa": 0x0010},
        1: {"b00": 0x02, "fa": 0x0180},
        2: {"b00": 0x00, "fa": 0x0200},
        3: {"b00": 0x03, "fa": 0x0014},
    }
    scenarios: list[dict[str, Any]] = [
        {
            "label": "no_camera_inactive",
            "cam_ptr": 0,
            "cam_floats": [0.0] * 8,
            "units": [make_unit(flags=0) for _ in range(8)],
            "unit_data_entries": ud,
        },
        {
            "label": "camera_zero_delta_fade_expire",
            "cam_ptr": CAM_ADDR,
            "cam_floats": [0.0, 2.0, 0.0, 5.0, 2.0, 0.0, 5.0, 0.0],
            "units": [
                make_unit(state=0, flags=0x1 | 0x2 | 0x1000 | 0x2000, cur4c=12, dur70=5, cur74=6, dur78=5, cur7c=6, unit_id=0, limA0=10),
                make_unit(state=2, flags=0x1, cur4c=0xFFFF, unit_id=1),
                make_unit(state=4, flags=0x1 | 0x1000, cur4c=1, dur70=0, cur74=0, unit_id=2, limA0=20),
            ],
            "unit_data_entries": ud,
        },
        {
            "label": "camera_active_all_states_and_fades",
            "cam_ptr": CAM_ADDR,
            "cam_floats": [0.0, 1.0, 0.0, 2.0, 4.0, 0.0, 6.0, 0.0],
            "units": [
                make_unit(state=0, flags=0x1 | 0x2 | 0x1000 | 0x2000, cur4c=3, t98=4, lim9c=5, dur70=10, cur74=3, dur78=8, cur7c=2, unit_id=0, limA0=20, fDC=2.0),
                make_unit(state=1, flags=0x1 | 0x2 | 0x80, cur4c=5, idx60=1, unit_id=1, limA0=4),
                make_unit(state=1, flags=0x1 | 0x2 | 0x80, cur4c=5, idx60=2, unit_id=2, limA0=4),
                make_unit(state=1, flags=0x1 | 0x2 | 0x80, cur4c=5, idx60=3, unit_id=3, limA0=4),
                make_unit(state=4, flags=0x1 | 0x1000 | 0x2000, cur4c=2, dur70=4, cur74=1, dur78=4, cur7c=3, c_from=0xFF208010, c_to=0x10F020C0, unit_id=0, limA0=15, fDC=0.01),
            ],
            "unit_data_entries": ud,
        },
    ]
    for idx in range(extra_cases):
        sc_units = []
        for _ in range(6):
            st = rng.choice([0, 1, 2, 3, 4])
            fl = 1 | (2 if rng.random() < 0.7 else 0) | (0x80 if rng.random() < 0.5 else 0)
            if rng.random() < 0.6:
                fl |= 0x1000
            if rng.random() < 0.6:
                fl |= 0x2000
            sc_units.append(
                make_unit(
                    state=st,
                    cur4c=rng.randint(0, 10),
                    flags=fl,
                    idx60=rng.choice([-1, 0, 1, 2]),
                    unit_id=rng.randint(0, 3),
                    dur70=rng.randint(1, 8),
                    cur74=rng.randint(0, 9),
                    dur78=rng.randint(1, 8),
                    cur7c=rng.randint(0, 9),
                    c_from=rng.randint(0, 0xFFFFFFFF),
                    c_to=rng.randint(0, 0xFFFFFFFF),
                    t98=rng.randint(0, 6),
                    lim9c=5,
                    limA0=rng.randint(1, 15),
                    fDC=round(rng.uniform(0.02, 2.0), 3),
                )
            )
        scenarios.append(
            {
                "label": f"rand_unit_calc_{idx}",
                "cam_ptr": CAM_ADDR,
                "cam_floats": [0.0, rng.uniform(-3, 3), 0.0, rng.uniform(-3, 3), rng.uniform(-3, 3), 0.0, rng.uniform(-3, 3), 0.0],
                "units": sc_units,
                "unit_data_entries": ud,
            }
        )
    return scenarios


def compare_draw_up(orig: dict[str, Any], cand: dict[str, Any]) -> list[str]:
    diffs: list[str] = []
    if orig["r0"] != cand["r0"]:
        diffs.append(f"r0: orig={orig['r0']:#x} cand={cand['r0']:#x}")
    if not abi_ok(cand):
        diffs.append("cand ABI violation")
    if orig["stack_124c"] != cand["stack_124c"]:
        diffs.append("stack_124c mismatch")
    if orig["stack_12ac"] != cand["stack_12ac"]:
        diffs.append("stack_12ac mismatch")
    if orig["entry_168s"] != cand["entry_168s"]:
        diffs.append("entry +0x168 mismatch")
    if orig["trace"] != cand["trace"]:
        diffs.append(f"trace mismatch (len orig={len(orig['trace'])} cand={len(cand['trace'])})")
    return diffs


def compare_unit_calc(orig: dict[str, Any], cand: dict[str, Any]) -> list[str]:
    diffs: list[str] = []
    if orig["r0"] != cand["r0"]:
        diffs.append(f"r0: orig={orig['r0']:#x} cand={cand['r0']:#x}")
    if not abi_ok(cand):
        diffs.append("cand ABI violation")
    if orig["units_bytes"] != cand["units_bytes"]:
        diffs.append("units_bytes mismatch")
    if orig["global_rec_bytes"] != cand["global_rec_bytes"]:
        diffs.append("global_rec_bytes mismatch")
    if orig["trace"] != cand["trace"]:
        diffs.append(f"trace mismatch (len orig={len(orig['trace'])} cand={len(cand['trace'])})")
    return diffs


def run_negative_controls(
    image: bytes, draw_up_sc: list[dict[str, Any]], unit_calc_sc: list[dict[str, Any]]
) -> list[dict[str, Any]]:
    orig_src = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "mutant_draw_up_wrong_return_and_threshold",
            "h18_001b71e0_candidate",
            orig_src.replace("if (ready < 9) {", "if (ready < 8) {").replace(
                "ui_func_002c1abc(get_render_manager());\n    return 0;",
                "ui_func_002c1abc(get_render_manager());\n    return 1;",
            ),
        ),
        (
            "mutant_unit_calc_skip_alpha_fade",
            "h18_001b790c_candidate",
            orig_src.replace("if ((flags & 0x2000u) != 0u) {", "if (false && (flags & 0x2000u) != 0u) {"),
        ),
    ]

    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        for name, sym, mutated_src in mutants:
            mpath = Path(tmp) / f"{name}.cpp"
            mpath.write_text(mutated_src, encoding="utf-8")
            compiled, _ = compile_candidates(mpath)
            code, rodata = compiled[sym]

            detected = False
            reason = ""
            if sym == "h18_001b71e0_candidate":
                for sc in draw_up_sc:
                    kw = {k: v for k, v in sc.items() if k != "label"}
                    orig = exec_draw_up(image, None, b"", **kw)
                    cand = exec_draw_up(image, code, rodata, **kw)
                    diffs = compare_draw_up(orig, cand)
                    if diffs:
                        detected = True
                        reason = f"{sc['label']}: {diffs[0]}"
                        break
            else:
                for sc in unit_calc_sc:
                    kw = {k: v for k, v in sc.items() if k != "label"}
                    orig = exec_unit_calc(image, None, b"", **kw)
                    cand = exec_unit_calc(image, code, rodata, **kw)
                    diffs = compare_unit_calc(orig, cand)
                    if diffs:
                        detected = True
                        reason = f"{sc['label']}: {diffs[0]}"
                        break

            controls.append({"name": name, "target": sym, "detected": detected, "reason": reason})
    return controls


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 17,
    cases: int = 3,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"missing code.bin: {image_path}")
    image = image_path.read_bytes()
    img_sha = hashlib.sha256(image).hexdigest()
    if img_sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin sha256 mismatch: {img_sha}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"refusing to overwrite existing report: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    compiled, meta = compile_candidates(SOURCE)
    rng = random.Random(seed)
    draw_up_sc = build_draw_up_scenarios(rng, cases)
    unit_calc_sc = build_unit_calc_scenarios(rng, cases)

    direct_results: list[dict[str, Any]] = []
    for sc in draw_up_sc:
        kw = {k: v for k, v in sc.items() if k != "label"}
        c_code, c_rodata = compiled["h18_001b71e0_candidate"]
        orig = exec_draw_up(image, None, b"", **kw)
        cand = exec_draw_up(image, c_code, c_rodata, **kw)
        diffs = compare_draw_up(orig, cand)
        direct_results.append(
            {
                "function": "h18_001b71e0_candidate",
                "label": sc["label"],
                "abi_ok": abi_ok(orig) and abi_ok(cand),
                "parity_ok": not diffs,
                "passed": abi_ok(orig) and abi_ok(cand) and not diffs,
                "diffs": diffs,
            }
        )

    for sc in unit_calc_sc:
        kw = {k: v for k, v in sc.items() if k != "label"}
        c_code, c_rodata = compiled["h18_001b790c_candidate"]
        orig = exec_unit_calc(image, None, b"", **kw)
        cand = exec_unit_calc(image, c_code, c_rodata, **kw)
        diffs = compare_unit_calc(orig, cand)
        direct_results.append(
            {
                "function": "h18_001b790c_candidate",
                "label": sc["label"],
                "abi_ok": abi_ok(orig) and abi_ok(cand),
                "parity_ok": not diffs,
                "passed": abi_ok(orig) and abi_ok(cand) and not diffs,
                "diffs": diffs,
            }
        )

    neg_controls = run_negative_controls(image, draw_up_sc, unit_calc_sc)
    direct_passed = all(r["passed"] for r in direct_results)
    neg_passed = len(neg_controls) >= 2 and all(c["detected"] for c in neg_controls)

    report = {
        "span_address": hex(SPAN_ADDR),
        "span_orig_size_bytes": SPAN_ORIG_SIZE,
        "code_bin_sha256": img_sha,
        "source_sha256": meta["source_sha256"],
        "object_sha256": meta["object_sha256"],
        "compiled_sizes": meta["compiled_sizes"],
        "direct": {
            "cases": len(direct_results),
            "passed": direct_passed,
            "results": direct_results,
        },
        "negative_controls": neg_controls,
        "passed": direct_passed and neg_passed,
    }
    report_path.write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output-dir", "--output", dest="output_dir", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--overwrite", action="store_true")
    parser.add_argument("--seed", type=int, default=17)
    parser.add_argument("--cases", type=int, default=3)
    args = parser.parse_args()

    res = run(args.image, args.output_dir, seed=args.seed, cases=args.cases, overwrite=args.overwrite)
    print(
        json.dumps(
            {
                "passed": res["passed"],
                "compiled_sizes": res["compiled_sizes"],
                "cases": res["direct"]["cases"],
                "negative_controls": res["negative_controls"],
            },
            indent=2,
        )
    )
    return 0 if res["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
