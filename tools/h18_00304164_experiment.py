#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for engine_func_00304164 (0x00304164).

Compares compiled C++ (`h18_00304164_candidate`) against the pinned original
bytes in `extracted/exefs/code.bin` (`0x00304164..0x00304fc8`, 3684 B) across:
- early return branches (limit > active_count, span <= 0, entry_count <= 0)
- spawn branch (`life == -1`) with `field_88 == 0` and `field_88 != 0`
- fade-out / respawn branch (`(color & 0xFF000000) <= 0x40000000`)
- live trail/ribbon cross-section and multi-segment history extrusion
- mixed multi-entry buffer
- float/VFP parity, ABI preservation (`r4..r11`, `d8..d15`, `sp`), pinned `.rodata`
  table `0x004727fc`, and >= 2 compiled mutant negative controls.
"""

from __future__ import annotations

import argparse
import json
import math
import struct
import sys
from dataclasses import dataclass
from pathlib import Path

from unicorn import (
    UC_ARCH_ARM,
    UC_HOOK_CODE,
    UC_MODE_ARM,
    UC_PROT_ALL,
    UC_PROT_READ,
    UC_PROT_WRITE,
    Uc,
)
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_D8,
    UC_ARM_REG_D9,
    UC_ARM_REG_D10,
    UC_ARM_REG_D11,
    UC_ARM_REG_D12,
    UC_ARM_REG_D13,
    UC_ARM_REG_D14,
    UC_ARM_REG_D15,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R4,
    UC_ARM_REG_R5,
    UC_ARM_REG_R6,
    UC_ARM_REG_R7,
    UC_ARM_REG_R8,
    UC_ARM_REG_R9,
    UC_ARM_REG_R10,
    UC_ARM_REG_R11,
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
)

ROOT = Path(__file__).resolve().parent.parent
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

CODE_BIN_PATH = ROOT / "extracted" / "exefs" / "code.bin"
CANDIDATE_SRC = ROOT / "experiments" / "semantic_equivalence" / "h18_00304164_candidate.cpp"

CODE_BASE = 0x00100000
CODE_MAP_SIZE = 0x00500000
ORIG_ADDR = 0x00304164
ORIG_SIZE = 3684
CANDIDATE_ADDR = 0x00380000
RODATA_TABLE_ADDR = 0x004727FC
SENTINEL_LR = 0x003FFFFC

STACK_BASE = 0x0FFFF000
STACK_SIZE = 0x00010000
STACK_TOP = STACK_BASE + STACK_SIZE - 0x200

HEAP_BASE = 0x10100000
HEAP_SIZE = 0x00100000

G_TRAIL_SCRATCH_B = 0x00472550
G_UI_RENDER_STATE = 0x004EA81C
RS_VECTOR_OFF = 0x100
RS_COLOR_OFF = 0x110
RS_SCRATCH_OFF = 0x120
RS_MATRIX_OFF = 0x140

CALLEE_ADDRS = {
    "func_0019d9d4": 0x0019D9D4,
    "func_002460b4": 0x002460B4,
    "ui_func_00248650": 0x00248650,
    "ui_func_002485f0": 0x002485F0,
    "func_00248444": 0x00248444,
    "func_0024603c": 0x0024603C,
    "func_002486ec": 0x002486EC,
    "engine_func_0024b990": 0x0024B990,
    "engine_func_0024ba44": 0x0024BA44,
    "ui_func_00269cb8": 0x00269CB8,
    "ui_func_002b73a4": 0x002B73A4,
    "ui_func_002b740c": 0x002B740C,
    "ui_func_002c6c10": 0x002C6C10,
    "func_00361074": 0x00361074,
}

EXTRA_STUB_ADDRS = {
    "sqrtf": 0x003F0000,
}

GLOBAL_ADDRS = {
    "_ZN4smt42ui19g_UiPartRenderStateE": G_UI_RENDER_STATE,
    "_ZN4smt46engine15g_TrailScratchBE": G_TRAIL_SCRATCH_B,
}

SENTINEL_GPRS = {
    UC_ARM_REG_R4: 0x44444444,
    UC_ARM_REG_R5: 0x55555555,
    UC_ARM_REG_R6: 0x66666666,
    UC_ARM_REG_R7: 0x77777777,
    UC_ARM_REG_R8: 0x88888888,
    UC_ARM_REG_R9: 0x99999999,
    UC_ARM_REG_R10: 0xAAAAAAAA,
    UC_ARM_REG_R11: 0xBBBBBBBB,
}

SENTINEL_VFP = {
    UC_ARM_REG_D8: 0x1111111122222222,
    UC_ARM_REG_D9: 0x2222222233333333,
    UC_ARM_REG_D10: 0x3333333344444444,
    UC_ARM_REG_D11: 0x4444444455555555,
    UC_ARM_REG_D12: 0x5555555566666666,
    UC_ARM_REG_D13: 0x6666666677777777,
    UC_ARM_REG_D14: 0x7777777788888888,
    UC_ARM_REG_D15: 0x8888888899999999,
}


def f32_to_u32(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def u32_to_f32(val: int) -> float:
    return struct.unpack("<f", struct.pack("<I", val & 0xFFFFFFFF))[0]


@dataclass
class CompiledCandidate:
    body: bytes
    relocs: list
    size: int
    rodata: bytes = b""


def compile_candidate(src_path: Path, out_dir: Path, obj_name: str = "h18_00304164_candidate.o") -> CompiledCandidate:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj_path = out_dir / obj_name
    res = compile_tu_armv6k(src_path, obj_path, ROOT)
    if res.returncode != 0:
        raise RuntimeError(f"ARMv6K compile failed for {src_path}:\n{res.stderr}")
    funcs = extract_elf_functions_detailed(obj_path)
    if "h18_00304164_candidate" not in funcs:
        raise KeyError(f"h18_00304164_candidate not found in {obj_path}: {list(funcs.keys())}")
    body, relocs = funcs["h18_00304164_candidate"]
    return CompiledCandidate(body=body, relocs=relocs, size=len(body))


def relocate_candidate(compiled: CompiledCandidate, load_addr: int) -> bytes:
    buf = bytearray(compiled.body)
    sym_map = {**CALLEE_ADDRS, **EXTRA_STUB_ADDRS, **GLOBAL_ADDRS}
    for rel in compiled.relocs:
        if rel.symbol_name not in sym_map:
            raise KeyError(f"Unmapped relocation symbol: {rel.symbol_name} (type={rel.relocation_type})")
        target = sym_map[rel.symbol_name]
        if rel.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
            orig = struct.unpack_from("<I", buf, rel.offset)[0]
            pc = load_addr + rel.offset + 8
            imm24 = ((target - pc) >> 2) & 0x00FFFFFF
            struct.pack_into("<I", buf, rel.offset, (orig & 0xFF000000) | imm24)
        elif rel.relocation_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
            orig = struct.unpack_from("<I", buf, rel.offset)[0]
            struct.pack_into("<I", buf, rel.offset, (target + orig) & 0xFFFFFFFF)
        else:
            raise ValueError(f"Unsupported relocation type {rel.relocation_type} for {rel.symbol_name}")
    return bytes(buf)


class StubEnv:
    def __init__(self, uc: Uc, rng_seed: int = 0x13572468, frame_delta: int = 1):
        self.uc = uc
        self.rng = rng_seed
        self.frame_delta = frame_delta
        self.angle_a = 0.0
        self.angle_b = 0.0
        self.calls: list[str] = []

    def _next_rng(self) -> int:
        self.rng = (self.rng * 1664525 + 1013904223) & 0xFFFFFFFF
        return self.rng

    def _read_s0(self) -> float:
        return u32_to_f32(self.uc.reg_read(UC_ARM_REG_S0))

    def _write_s0(self, val: float) -> None:
        self.uc.reg_write(UC_ARM_REG_S0, f32_to_u32(val))

    def _write_mat(self, m: list[float]) -> None:
        self.uc.mem_write(G_UI_RENDER_STATE + RS_MATRIX_OFF, struct.pack("<16f", *m))

    def _read_mat(self) -> list[float]:
        return list(struct.unpack("<16f", self.uc.mem_read(G_UI_RENDER_STATE + RS_MATRIX_OFF, 64)))

    def handle(self, uc: Uc, address: int, size: int, name: str) -> None:
        self.calls.append(name)
        if name == "func_0019d9d4":
            out_ptr = uc.reg_read(UC_ARM_REG_R0)
            uc.mem_write(out_ptr, struct.pack("<4f", 1.25, -0.75, 2.5, 0.0))
        elif name == "func_002460b4":
            x = max(-1.0, min(1.0, self._read_s0()))
            self._write_s0(math.acos(x))
        elif name == "ui_func_00248650":
            self.angle_a = self._read_s0()
        elif name == "ui_func_002485f0":
            self.angle_b = self._read_s0()
        elif name == "func_00248444":
            ca, sa = math.cos(self.angle_a), math.sin(self.angle_a)
            cb, sb = math.cos(self.angle_b), math.sin(self.angle_b)
            m = [
                ca * cb, sa, -ca * sb, 0.0,
                -sa * cb, ca, sa * sb, 0.0,
                sb, 0.0, cb, 0.0,
                0.0, 0.0, 0.0, 1.0,
            ]
            self._write_mat(m)
        elif name == "func_0024603c":
            m = self._read_mat()
            vx, vy, vz, vw = struct.unpack("<4f", uc.mem_read(G_UI_RENDER_STATE + RS_VECTOR_OFF, 16))
            rx = vx * m[0] + vy * m[4] + vz * m[8] + vw * m[12]
            ry = vx * m[1] + vy * m[5] + vz * m[9] + vw * m[13]
            rz = vx * m[2] + vy * m[6] + vz * m[10] + vw * m[14]
            uc.mem_write(G_UI_RENDER_STATE + RS_VECTOR_OFF, struct.pack("<3f", rx, ry, rz))
        elif name == "func_002486ec":
            axis_ptr = uc.reg_read(UC_ARM_REG_R0)
            angle = self._read_s0()
            ax, ay, az = struct.unpack("<3f", uc.mem_read(axis_ptr, 12))
            c, s = math.cos(angle), math.sin(angle)
            t = 1.0 - c
            m = [
                t * ax * ax + c, t * ax * ay + s * az, t * ax * az - s * ay, 0.0,
                t * ax * ay - s * az, t * ay * ay + c, t * ay * az + s * ax, 0.0,
                t * ax * az + s * ay, t * ay * az - s * ax, t * az * az + c, 0.0,
                0.0, 0.0, 0.0, 1.0,
            ]
            self._write_mat(m)
        elif name == "engine_func_0024b990":
            uc.reg_write(UC_ARM_REG_R0, self._next_rng())
        elif name == "engine_func_0024ba44":
            r = self._next_rng()
            self._write_s0((r & 0xFFFF) / 65536.0)
        elif name == "ui_func_00269cb8":
            uc.reg_write(UC_ARM_REG_R0, self.frame_delta)
        elif name == "ui_func_002b73a4":
            self._write_s0(math.sin(self._read_s0()))
        elif name == "ui_func_002b740c":
            self._write_s0(math.cos(self._read_s0()))
        elif name == "ui_func_002c6c10":
            val = uc.reg_read(UC_ARM_REG_R0)
            lim = uc.reg_read(UC_ARM_REG_R1)
            rem = (val % lim) if lim > 0 else 0
            uc.reg_write(UC_ARM_REG_R0, rem & 0xFFFFFFFF)
            uc.reg_write(UC_ARM_REG_R1, rem & 0xFFFFFFFF)
        elif name == "func_00361074":
            self._write_s0(math.sin(self._read_s0()))
        elif name == "sqrtf":
            x = max(0.0, self._read_s0())
            self._write_s0(math.sqrt(x))
        else:
            raise ValueError(f"Unhandled stub {name}")

        uc.reg_write(UC_ARM_REG_PC, uc.reg_read(UC_ARM_REG_LR))


@dataclass
class EntrySpec:
    life: int
    color: int
    vector: tuple[float, float, float]
    angle_a: float
    angle_b: float
    offset_a: float
    offset_b: float
    offset_c: float
    segments: int


@dataclass
class TrailCase:
    name: str
    limit: int
    active_count: int
    frame_span: int
    field_40: int
    angle_count: int
    radius: float
    field_7c: float
    field_80: float
    segment_length: float
    field_88: int
    fade_speed: float
    field_a0: float
    field_a4: float
    time_step: float
    buf_time: float
    buf_step: float
    entries: list[EntrySpec]
    rng_seed: int = 0x13572468
    frame_delta: int = 1


def build_cases() -> list[TrailCase]:
    return [
        TrailCase(
            name="early_limit_skip",
            limit=5, active_count=3, frame_span=10, field_40=4, angle_count=2,
            radius=1.5, field_7c=0.4, field_80=0.6, segment_length=10.0,
            field_88=0, fade_speed=0.5, field_a0=1.0, field_a4=0.5, time_step=0.25,
            buf_time=2.0, buf_step=0.125,
            entries=[EntrySpec(0, 0xFFFFFFFF, (1.0, 0.0, 0.0), 0.2, 0.3, 0.5, 0.1, 0.0, 1)],
        ),
        TrailCase(
            name="early_zero_span",
            limit=1, active_count=4, frame_span=10, field_40=4, angle_count=2,
            radius=1.5, field_7c=0.4, field_80=0.6, segment_length=0.0,
            field_88=0, fade_speed=0.5, field_a0=1.0, field_a4=0.5, time_step=0.25,
            buf_time=2.0, buf_step=0.125,
            entries=[EntrySpec(0, 0xFFFFFFFF, (1.0, 0.0, 0.0), 0.2, 0.3, 0.5, 0.1, 0.0, 1)],
        ),
        TrailCase(
            name="early_zero_entries",
            limit=1, active_count=4, frame_span=10, field_40=4, angle_count=2,
            radius=1.5, field_7c=0.4, field_80=0.6, segment_length=10.0,
            field_88=0, fade_speed=0.5, field_a0=1.0, field_a4=0.5, time_step=0.25,
            buf_time=2.0, buf_step=0.125,
            entries=[],
        ),
        TrailCase(
            name="spawn_field88_zero",
            limit=1, active_count=4, frame_span=10, field_40=4, angle_count=2,
            radius=1.5, field_7c=0.4, field_80=0.6, segment_length=10.0,
            field_88=0, fade_speed=0.5, field_a0=2.0, field_a4=0.4, time_step=0.25,
            buf_time=1.5, buf_step=0.25,
            entries=[EntrySpec(-1, 0x00000000, (0.0, 0.0, 0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 1)],
            rng_seed=0xCAFEBABE,
        ),
        TrailCase(
            name="spawn_field88_nonzero",
            limit=1, active_count=4, frame_span=10, field_40=4, angle_count=2,
            radius=1.5, field_7c=0.4, field_80=0.6, segment_length=10.0,
            field_88=1, fade_speed=0.75, field_a0=2.0, field_a4=0.4, time_step=0.25,
            buf_time=1.5, buf_step=0.25,
            entries=[EntrySpec(-1, 0x00000000, (0.0, 0.0, 0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 1)],
            rng_seed=0xDEADBEEF,
        ),
        TrailCase(
            name="fade_to_respawn",
            limit=1, active_count=4, frame_span=10, field_40=5, angle_count=2,
            radius=1.5, field_7c=0.4, field_80=0.6, segment_length=10.0,
            field_88=0, fade_speed=0.5, field_a0=1.0, field_a4=0.5, time_step=0.25,
            buf_time=1.5, buf_step=0.25,
            entries=[EntrySpec(3, 0x40123456, (0.5, 0.5, 0.5), 0.1, 0.2, 0.3, 0.4, 0.5, 1)],
            rng_seed=0x01020304,
        ),
        TrailCase(
            name="live_single_segment",
            limit=2, active_count=0, frame_span=8, field_40=4, angle_count=2,
            radius=1.25, field_7c=0.3, field_80=0.5, segment_length=12.0,
            field_88=1, fade_speed=0.5, field_a0=1.0, field_a4=0.5, time_step=0.1,
            buf_time=3.0, buf_step=0.5,
            entries=[EntrySpec(2, 0xFFFFFFFF, (0.2, -0.4, 0.8), 0.35, -0.6, 0.8, 0.15, 0.25, 1)],
            rng_seed=0x55AA55AA,
        ),
        TrailCase(
            name="live_multi_segment_wrap",
            limit=1, active_count=4, frame_span=4, field_40=4, angle_count=3,
            radius=1.75, field_7c=0.25, field_80=0.45, segment_length=8.0,
            field_88=1, fade_speed=0.6, field_a0=1.5, field_a4=0.5, time_step=0.125,
            buf_time=2.5, buf_step=0.25,
            entries=[EntrySpec(4, 0xC0FFFFFF, (0.1, 0.2, -0.3), 0.4, 0.9, 0.6, 0.2, 0.35, 5)],
            rng_seed=0x778899AA,
        ),
        TrailCase(
            name="multi_entry_mixed",
            limit=2, active_count=5, frame_span=6, field_40=3, angle_count=2,
            radius=1.0, field_7c=0.2, field_80=0.35, segment_length=9.0,
            field_88=1, fade_speed=0.4, field_a0=1.2, field_a4=0.3, time_step=0.2,
            buf_time=1.75, buf_step=0.125,
            entries=[
                EntrySpec(-1, 0x00000000, (0.0, 0.0, 0.0), 0.0, 0.0, 0.0, 0.0, 0.0, 1),
                EntrySpec(1, 0xFFFFFFFF, (-0.3, 0.1, 0.4), 0.25, -0.5, 0.7, 0.1, 0.15, 4),
                EntrySpec(2, 0x40ABCDEF, (0.1, 0.1, 0.1), 0.0, 0.0, 0.0, 0.0, 0.0, 1),
            ],
            rng_seed=0x42424242,
        ),
    ]


def run_case(
    code_bin: bytes,
    entry_addr: int,
    case: TrailCase,
    patch_bytes: bytes | None = None,
) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(CODE_BASE, CODE_MAP_SIZE, UC_PROT_ALL)
    uc.mem_write(CODE_BASE, code_bin)
    if patch_bytes is not None:
        uc.mem_write(entry_addr, patch_bytes)

    uc.mem_map(STACK_BASE, STACK_SIZE, UC_PROT_READ | UC_PROT_WRITE)
    uc.mem_map(HEAP_BASE, HEAP_SIZE, UC_PROT_READ | UC_PROT_WRITE)

    # Enable VFP CP10/CP11
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    # Initialize globals
    uc.mem_write(G_TRAIL_SCRATCH_B, struct.pack("<4f", 0.0, 0.0, 0.0, 1.0))
    uc.mem_write(G_UI_RENDER_STATE, b"\x00" * 0x200)

    # Lay out TrailOwner, TrailConfig, TrailBuffer, TrailEntry[], TrailFrame[], TrailTrack[], points[]
    owner_addr = HEAP_BASE + 0x0000
    config_addr = HEAP_BASE + 0x0100
    buffer_addr = HEAP_BASE + 0x0300
    entries_addr = HEAP_BASE + 0x0400
    frames_addr = HEAP_BASE + 0x1000
    tracks_addr = HEAP_BASE + 0x2000
    points_base = HEAP_BASE + 0x4000

    # TrailOwner
    uc.mem_write(owner_addr + 0x28, struct.pack("<i", case.limit))
    uc.mem_write(owner_addr + 0x30, struct.pack("<I", buffer_addr))
    uc.mem_write(owner_addr + 0x34, struct.pack("<I", config_addr))

    # TrailConfig
    uc.mem_write(config_addr + 0x34, struct.pack("<i", case.active_count))
    uc.mem_write(config_addr + 0x38, struct.pack("<i", len(case.entries)))
    uc.mem_write(config_addr + 0x3C, struct.pack("<i", case.frame_span))
    uc.mem_write(config_addr + 0x40, struct.pack("<i", case.field_40))
    uc.mem_write(config_addr + 0x4C, struct.pack("<i", case.angle_count))
    uc.mem_write(config_addr + 0x50, struct.pack("<f", case.radius))
    uc.mem_write(config_addr + 0x7C, struct.pack("<f", case.field_7c))
    uc.mem_write(config_addr + 0x80, struct.pack("<f", case.field_80))
    uc.mem_write(config_addr + 0x84, struct.pack("<f", case.segment_length))
    uc.mem_write(config_addr + 0x88, struct.pack("<B", case.field_88))
    uc.mem_write(config_addr + 0x9C, struct.pack("<f", case.fade_speed))
    uc.mem_write(config_addr + 0xA0, struct.pack("<f", case.field_a0))
    uc.mem_write(config_addr + 0xA4, struct.pack("<f", case.field_a4))
    uc.mem_write(config_addr + 0xA8, struct.pack("<f", case.time_step))

    # TrailBuffer
    uc.mem_write(buffer_addr + 0x00, struct.pack("<Iff", entries_addr, case.buf_time, case.buf_step))

    points_addrs: list[tuple[int, int]] = []
    cur_points = points_base
    for idx, ent in enumerate(case.entries):
        e_addr = entries_addr + idx * 0x30
        f_addr = frames_addr + idx * 0x10
        t_addr = tracks_addr + idx * 0x40
        p_addr = cur_points
        num_floats = ent.segments * 5 * 3
        cur_points += max(0x40, num_floats * 4 + 0x20)
        points_addrs.append((p_addr, num_floats))

        uc.mem_write(f_addr + 0x02, struct.pack("<H", ent.segments * 5))
        uc.mem_write(f_addr + 0x08, struct.pack("<I", t_addr))
        uc.mem_write(t_addr + 0x30, struct.pack("<I", p_addr))

        uc.mem_write(e_addr + 0x00, struct.pack("<I", f_addr))
        uc.mem_write(e_addr + 0x04, struct.pack("<3f", *ent.vector))
        uc.mem_write(e_addr + 0x14, struct.pack("<i", ent.life))
        uc.mem_write(e_addr + 0x18, struct.pack("<I", ent.color))
        uc.mem_write(e_addr + 0x1C, struct.pack("<5f", ent.angle_a, ent.angle_b, ent.offset_a, ent.offset_b, ent.offset_c))

    env = StubEnv(uc, rng_seed=case.rng_seed, frame_delta=case.frame_delta)
    for name, addr in {**CALLEE_ADDRS, **EXTRA_STUB_ADDRS}.items():
        uc.mem_write(addr, b"\x1E\xFF\x2F\xE1")
        uc.hook_add(UC_HOOK_CODE, env.handle, user_data=name, begin=addr, end=addr)

    uc.mem_write(SENTINEL_LR, b"\x00\x00\xA0\xE1")
    uc.reg_write(UC_ARM_REG_R0, owner_addr)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL_LR)
    for reg, val in SENTINEL_GPRS.items():
        uc.reg_write(reg, val)
    for reg, val in SENTINEL_VFP.items():
        uc.reg_write(reg, val)

    uc.emu_start(entry_addr, SENTINEL_LR, timeout=5_000_000, count=200_000)

    abi_ok = (
        uc.reg_read(UC_ARM_REG_SP) == STACK_TOP
        and all(uc.reg_read(r) == v for r, v in SENTINEL_GPRS.items())
        and all(uc.reg_read(r) == v for r, v in SENTINEL_VFP.items())
    )

    buf_time_out = struct.unpack("<f", uc.mem_read(buffer_addr + 0x04, 4))[0]
    scratch_b_out = list(struct.unpack("<4f", uc.mem_read(G_TRAIL_SCRATCH_B, 16)))
    entries_out = []
    for idx in range(len(case.entries)):
        e_addr = entries_addr + idx * 0x30
        vec = list(struct.unpack("<3f", uc.mem_read(e_addr + 0x04, 12)))
        life, color = struct.unpack("<iI", uc.mem_read(e_addr + 0x14, 8))
        ang_off = list(struct.unpack("<5f", uc.mem_read(e_addr + 0x1C, 20)))
        p_addr, num_floats = points_addrs[idx]
        pts = list(struct.unpack(f"<{num_floats}f", uc.mem_read(p_addr, num_floats * 4)))
        entries_out.append({
            "vector": vec,
            "life": life,
            "color": color,
            "angle_a": ang_off[0],
            "angle_b": ang_off[1],
            "offset_a": ang_off[2],
            "offset_b": ang_off[3],
            "offset_c": ang_off[4],
            "points": pts,
        })

    return {
        "abi_ok": abi_ok,
        "buf_time": buf_time_out,
        "scratch_b": scratch_b_out,
        "entries": entries_out,
        "calls": env.calls,
    }


def floats_close(a: float, b: float, tol: float = 1e-5) -> tuple[bool, float]:
    if math.isnan(a) or math.isnan(b):
        return False, float("inf")
    diff = abs(a - b)
    scale = max(1.0, abs(a), abs(b))
    return diff <= tol * scale, diff


def compare_results(orig: dict, cand: dict) -> tuple[bool, str, float]:
    if not orig["abi_ok"]:
        return False, "original failed ABI preservation", float("inf")
    if not cand["abi_ok"]:
        return False, "candidate failed ABI preservation (r4..r11, d8..d15, or sp)", float("inf")

    max_diff = 0.0
    ok, d = floats_close(orig["buf_time"], cand["buf_time"])
    max_diff = max(max_diff, d)
    if not ok:
        return False, f"buf_time mismatch: orig={orig['buf_time']} cand={cand['buf_time']}", max_diff

    for i, ca in enumerate(cand["scratch_b"]):
        if math.isnan(ca) or math.isinf(ca):
            return False, f"g_TrailScratchB[{i}] is non-finite: {ca}", max_diff

    if len(orig["entries"]) != len(cand["entries"]):
        return False, "entry count mismatch", float("inf")

    for idx, (oe, ce) in enumerate(zip(orig["entries"], cand["entries"])):
        if oe["life"] != ce["life"]:
            return False, f"entry[{idx}].life mismatch: orig={oe['life']} cand={ce['life']}", max_diff
        if oe["color"] != ce["color"]:
            return False, f"entry[{idx}].color mismatch: orig={oe['color']:#x} cand={ce['color']:#x}", max_diff
        for field in ("angle_a", "angle_b", "offset_a", "offset_b", "offset_c"):
            ok, d = floats_close(oe[field], ce[field])
            max_diff = max(max_diff, d)
            if not ok:
                return False, f"entry[{idx}].{field} mismatch: orig={oe[field]} cand={ce[field]}", max_diff
        for vi, (ov, cv) in enumerate(zip(oe["vector"], ce["vector"])):
            ok, d = floats_close(ov, cv)
            max_diff = max(max_diff, d)
            if not ok:
                return False, f"entry[{idx}].vector[{vi}] mismatch: orig={ov} cand={cv}", max_diff
        for pi, (op, cp) in enumerate(zip(oe["points"], ce["points"])):
            ok, d = floats_close(op, cp)
            max_diff = max(max_diff, d)
            if not ok:
                return False, f"entry[{idx}].points[{pi}] mismatch: orig={op} cand={cp}", max_diff

    return True, "ok", max_diff


def run_experiment(out_dir: Path) -> dict:
    code_bin = CODE_BIN_PATH.read_bytes()
    rodata_entry = struct.unpack_from("<I", code_bin, RODATA_TABLE_ADDR - CODE_BASE)[0]
    rodata_pinned_ok = (rodata_entry == ORIG_ADDR)

    compiled = compile_candidate(CANDIDATE_SRC, out_dir)
    staged = relocate_candidate(compiled, CANDIDATE_ADDR)

    cases = build_cases()
    case_results = []
    orig_cache: dict[str, dict] = {}
    all_cases_passed = rodata_pinned_ok

    for case in cases:
        orig_res = run_case(code_bin, ORIG_ADDR, case)
        cand_res = run_case(code_bin, CANDIDATE_ADDR, case, patch_bytes=staged)
        orig_cache[case.name] = orig_res
        matched, reason, max_diff = compare_results(orig_res, cand_res)
        if not matched:
            all_cases_passed = False
        case_results.append({
            "name": case.name,
            "passed": matched,
            "reason": reason,
            "max_float_diff": max_diff,
            "orig_abi_ok": orig_res["abi_ok"],
            "cand_abi_ok": cand_res["abi_ok"],
            "callee_count": len(cand_res["calls"]),
        })

    mutants_spec = [
        (
            "mutant_color_fade_step",
            "entry->color -= 0x40000000u;",
            "entry->color -= 0x20000000u;",
            "live_single_segment",
        ),
        (
            "mutant_spawn_angle_scale",
            "0.78539816f;",
            "1.57079633f;",
            "spawn_field88_nonzero",
        ),
        (
            "mutant_skip_history_loop",
            "if (segments > 1) {",
            "if (segments > 99) {",
            "live_multi_segment_wrap",
        ),
    ]

    src_text = CANDIDATE_SRC.read_text(encoding="utf-8")
    case_by_name = {c.name: c for c in cases}
    negative_controls = []

    for m_name, old_s, new_s, target_case in mutants_spec:
        if old_s not in src_text:
            raise ValueError(f"Mutant anchor not found: {old_s}")
        m_src = out_dir / f"{m_name}.cpp"
        m_src.write_text(src_text.replace(old_s, new_s, 1), encoding="utf-8")
        m_comp = compile_candidate(m_src, out_dir, obj_name=f"{m_name}.o")
        m_staged = relocate_candidate(m_comp, CANDIDATE_ADDR)
        m_res = run_case(code_bin, CANDIDATE_ADDR, case_by_name[target_case], patch_bytes=m_staged)
        matched, reason, _ = compare_results(orig_cache[target_case], m_res)
        negative_controls.append({
            "name": m_name,
            "target_case": target_case,
            "compiled_size": m_comp.size,
            "detected": not matched,
            "reason": reason,
        })

    overall_passed = all_cases_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "engine_func_00304164",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "rodata_table_addr": f"0x{RODATA_TABLE_ADDR:08X}",
        "rodata_table_entry": f"0x{rodata_entry:08X}",
        "rodata_pinned_ok": rodata_pinned_ok,
        "compiled_size": compiled.size,
        "cases": case_results,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for engine_func_00304164 (0x00304164)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build" / "h18_experiments" / "00304164",
        help="Directory for compiled artifacts and default report.json.",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help="Optional explicit path for the JSON report.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite an existing --output JSON report if present.",
    )
    args = parser.parse_args(argv)

    out_dir: Path = args.output_dir
    report_path: Path = args.output if args.output is not None else out_dir / "report.json"

    if report_path.exists() and not args.overwrite and args.output is not None:
        print(f"Error: output file already exists (use --overwrite): {report_path}", file=sys.stderr)
        return 2

    report = run_experiment(out_dir)
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    print(
        f"H18 engine_func_00304164: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
