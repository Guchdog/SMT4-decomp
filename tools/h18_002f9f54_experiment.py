#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002F9F54 (func_002f9f54)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002f9f54_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002f9f54-candidate/run-001"
SYMBOL_NAME = "h18_002f9f54_candidate"

CODE_BASE = 0x00100000
CODE_MAP_SIZE = 0x00400000  # Covers 0x00100000..0x00500000 (.text + .bss)
FUNC_ADDR = 0x002F9F54
FUNC_END = 0x002FAD88
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 3,636 bytes

UI_FUNC_0030F418 = 0x0030F418
PINNED_UI_RENDER_STATE = 0x004EA81C
PINNED_TRAIL_SCRATCH_A = 0x00472530
PINNED_TRAIL_SCRATCH_B = 0x00472550

RODATA_ADDR = 0x00F00000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
SPLINE_STATE_ADDR = DATA_ADDR + 0x0000
INPUT_DESC_ADDR = DATA_ADDR + 0x0100
OUTPUT_DESC_ADDR = DATA_ADDR + 0x0200
INPUT_SOURCE_ADDR = DATA_ADDR + 0x0300
OUTPUT_SOURCE_ADDR = DATA_ADDR + 0x0400
COUNTERS_ADDR = DATA_ADDR + 0x0500
POINT_ADDR = DATA_ADDR + 0x0600
INPUT_BUF_ADDR = DATA_ADDR + 0x1000
INPUT_BUF_SIZE = 0x4000
OUTPUT_BUF_ADDR = DATA_ADDR + 0x5000
OUTPUT_BUF_SIZE = 0x4000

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
VFP_CALLEE_SENTINELS = [
    0x4044000800000000 + i * 0x0001000100010001 for i in range(8)
]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


def f32_to_u32(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def u32_to_f32(bits: int) -> float:
    return struct.unpack("<f", struct.pack("<I", bits & 0xFFFFFFFF))[0]


def encode_arm_bl(from_addr: int, to_addr: int) -> int:
    diff = to_addr - (from_addr + 8)
    if diff < -(1 << 25) or diff >= (1 << 25) or (diff & 3):
        raise ValueError(f"ARM bl out of range: 0x{from_addr:x} -> 0x{to_addr:x}")
    return 0xEB000000 | ((diff >> 2) & 0x00FFFFFF)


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
    mutable_rodata = bytearray(b"".join(rodata_chunks))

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

    for rel_sec in sections:
        if rel_sec[1] != 9:  # SHT_REL
            continue
        target_sec_name = sh_name(sections[rel_sec[7]][0])
        if target_sec_name != ".text":
            continue
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                if s_name == "ui_func_0030f418":
                    insn = encode_arm_bl(target_addr + r_off, UI_FUNC_0030F418)
                    struct.pack_into("<I", mutable, r_off, insn)
                else:
                    raise ValueError(f"unexpected call relocation: {s_name!r} at 0x{r_off:x}")
            elif r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
                if sec_name == ".text" or s_name == ".text":
                    sym_base = target_addr + s_val
                elif s_shndx in rodata_map:
                    sym_base = rodata_addr + rodata_map[s_shndx] + s_val
                else:
                    raise ValueError(
                        f"unresolved abs32 relocation at 0x{r_off:x}: sym={s_name!r}"
                    )
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            elif r_type == 40:  # R_ARM_V4BX
                continue
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), bytes(mutable_rodata)


def compile_candidate(src_path: Path) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj_path = Path(tmp) / f"{src_path.stem}.o"
        proc = compile_tu_armv6k(src_path, obj_path, ROOT)
        if proc.returncode != 0:
            raise RuntimeError(f"compile failed for {src_path}:\n{proc.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(
            obj_path, SYMBOL_NAME, INJECT_ADDR, RODATA_ADDR
        )
        return code, rodata, {
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }


def compute_stub_rotation_matrix(angle: float, ax: float, ay: float, az: float) -> list[float]:
    norm = math.sqrt(ax * ax + ay * ay + az * az)
    if norm > 0.0:
        ux, uy, uz = ax / norm, ay / norm, az / norm
    else:
        ux, uy, uz = 0.0, 1.0, 0.0
    c = math.cos(angle)
    s = math.sin(angle)
    t = 1.0 - c
    # 3x4 matrix (row-major 3 rows of 4 floats)
    return [
        t * ux * ux + c,
        t * ux * uy - s * uz,
        t * ux * uz + s * uy,
        0.0,
        t * ux * uy + s * uz,
        t * uy * uy + c,
        t * uy * uz - s * ux,
        0.0,
        t * ux * uz - s * uy,
        t * uy * uz + s * ux,
        t * uz * uz + c,
        1.0,
    ]


def build_scenarios(seed: int, extra_cases: int) -> list[dict[str, Any]]:
    rng = random.Random(seed)
    scenarios: list[dict[str, Any]] = [
        {
            "name": "initial_sample_0_to_1",
            "input_count": 12,
            "output_count": 8,
            "row": 0,
            "counter_init": 0,
            "point": [1.5, -2.25, 3.75],
            "time": 0.5,
            "spline_vec": [0.0, 1.0, 0.0, 1.0],
            "scratch_a": [1.0, 0.0, 0.0, 1.0],
            "scratch_b": [0.25, 0.5, 0.75, 1.0],
        },
        {
            "name": "two_samples_row0",
            "input_count": 12,
            "output_count": 8,
            "row": 0,
            "counter_init": 1,
            "point": [4.0, 1.0, -2.0],
            "time": 1.25,
            "spline_vec": [0.5, 0.5, 0.70710677, 1.0],
            "scratch_a": [0.0, 0.0, 1.0, 1.0],
            "scratch_b": [0.1, 0.2, 0.3, 0.8],
        },
        {
            "name": "multi_sample_loop_row2",
            "input_count": 18,
            "output_count": 8,
            "row": 2,
            "counter_init": 3,
            "point": [-3.0, 2.5, 1.25],
            "time": 0.75,
            "spline_vec": [0.6, 0.8, 0.0, 1.0],
            "scratch_a": [0.8, 0.6, 0.0, 1.0],
            "scratch_b": [0.0, 0.0, 0.0, 0.5],
        },
        {
            "name": "saturated_counter_at_limit",
            "input_count": 15,
            "output_count": 8,
            "row": 1,
            "counter_init": 4,  # sample_limit = (15/3)-1 = 4 -> stays at 4 (<= limit)
            "point": [2.0, 2.0, 2.0],
            "time": 2.0,
            "spline_vec": [1.0, 0.0, 0.0, 1.0],
            "scratch_a": [0.0, 1.0, 0.0, 1.0],
            "scratch_b": [0.5, 0.5, 0.5, 1.0],
        },
        {
            "name": "overshoot_counter_above_limit",
            "input_count": 15,
            "output_count": 8,
            "row": 1,
            "counter_init": 5,  # > sample_limit (4) -> not incremented, remaining = 0
            "point": [-1.0, 0.5, 3.0],
            "time": 1.0,
            "spline_vec": [0.0, 0.0, 1.0, 1.0],
            "scratch_a": [1.0, 0.0, 0.0, 1.0],
            "scratch_b": [0.2, 0.4, 0.6, 1.0],
        },
        {
            "name": "zero_delta_tangent_normalize_guard",
            "input_count": 12,
            "output_count": 8,
            "row": 0,
            "counter_init": 2,
            "point": [1.0, 2.0, 3.0],
            "time": 1.5,
            "spline_vec": [0.0, 1.0, 0.0, 1.0],
            "scratch_a": [1.0, 0.0, 0.0, 1.0],
            "scratch_b": [0.0, 0.0, 0.0, 1.0],
            "zero_tangents": True,
        },
    ]

    for i in range(extra_cases):
        vertices = rng.randint(4, 10)
        input_count = vertices * 3
        sample_limit = vertices - 1
        scenarios.append(
            {
                "name": f"rand_{i:02d}_v{vertices}",
                "input_count": input_count,
                "output_count": rng.choice([8, 10, 12]),
                "row": rng.randint(0, 3),
                "counter_init": rng.randint(0, sample_limit + 1),
                "point": [rng.uniform(-10.0, 10.0) for _ in range(3)],
                "time": rng.uniform(0.1, 3.0),
                "spline_vec": [rng.uniform(-1.0, 1.0) for _ in range(3)] + [1.0],
                "scratch_a": [rng.uniform(-1.0, 1.0) for _ in range(3)] + [1.0],
                "scratch_b": [rng.uniform(-2.0, 2.0) for _ in range(4)],
            }
        )
    return scenarios


def execute_case(
    image_bytes: bytes,
    candidate_code: bytes | None,
    candidate_rodata: bytes,
    sc: dict[str, Any],
    seed: int,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(CODE_BASE, CODE_MAP_SIZE)
    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    uc.mem_write(CODE_BASE, image_bytes)
    uc.mem_write(UI_FUNC_0030F418, BX_LR_ARM)
    if candidate_code is not None:
        uc.mem_write(INJECT_ADDR, candidate_code)
        if candidate_rodata:
            uc.mem_write(RODATA_ADDR, candidate_rodata)

    # Seed input/output buffers deterministically
    rng = random.Random(seed ^ hash(sc["name"]))
    input_count = sc["input_count"]
    output_count = sc["output_count"]
    row = sc["row"]

    input_words = [
        0.0 if sc.get("zero_tangents") else rng.uniform(-5.0, 5.0)
        for _ in range(INPUT_BUF_SIZE // 4)
    ]
    uc.mem_write(INPUT_BUF_ADDR, struct.pack(f"<{len(input_words)}f", *input_words))
    uc.mem_write(OUTPUT_BUF_ADDR, b"\xAA" * OUTPUT_BUF_SIZE)

    # Setup SplineSource, SplineDescriptor, SplineState, counters, point
    uc.mem_write(INPUT_SOURCE_ADDR + 0x30, struct.pack("<I", INPUT_BUF_ADDR))
    uc.mem_write(OUTPUT_SOURCE_ADDR + 0x30, struct.pack("<I", OUTPUT_BUF_ADDR))

    input_desc = bytearray(0x60)
    struct.pack_into("<I", input_desc, 0x00, INPUT_SOURCE_ADDR)
    struct.pack_into("<H", input_desc, 0x0A, input_count)
    struct.pack_into("<I", input_desc, 0x58, 0x10)
    uc.mem_write(INPUT_DESC_ADDR, bytes(input_desc))

    output_desc = bytearray(0x60)
    struct.pack_into("<I", output_desc, 0x00, OUTPUT_SOURCE_ADDR)
    struct.pack_into("<H", output_desc, 0x0A, output_count)
    struct.pack_into("<I", output_desc, 0x58, 0x20)
    uc.mem_write(OUTPUT_DESC_ADDR, bytes(output_desc))

    counters = [0xFFFF] * (0x100 // 2)
    counters[row] = sc["counter_init"]
    uc.mem_write(COUNTERS_ADDR, struct.pack(f"<{len(counters)}H", *counters))

    spline_state = struct.pack(
        "<ffffIII",
        *sc["spline_vec"],
        INPUT_DESC_ADDR,
        OUTPUT_DESC_ADDR,
        COUNTERS_ADDR,
    )
    uc.mem_write(SPLINE_STATE_ADDR, spline_state)
    uc.mem_write(POINT_ADDR, struct.pack("<3f", *sc["point"]))

    # Seed pinned .bss globals
    uc.mem_write(PINNED_UI_RENDER_STATE, b"\x00" * 0x190)
    uc.mem_write(PINNED_TRAIL_SCRATCH_A, struct.pack("<4f", *sc["scratch_a"]))
    uc.mem_write(PINNED_TRAIL_SCRATCH_B, struct.pack("<4f", *sc["scratch_b"]))

    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    uc.reg_write(A.UC_ARM_REG_R0, SPLINE_STATE_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, row)
    uc.reg_write(A.UC_ARM_REG_R2, POINT_ADDR)
    uc.reg_write(A.UC_ARM_REG_S0, f32_to_u32(sc["time"]))
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    call_angles: list[float] = []
    finished = False
    fault: str | None = None

    def on_code(u: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal finished
        if address == RETURN_ADDR:
            finished = True
            u.emu_stop()
            return
        if address == UI_FUNC_0030F418:
            angle = u32_to_f32(u.reg_read(A.UC_ARM_REG_S0))
            call_angles.append(angle)
            ax, ay, az = struct.unpack("<3f", u.mem_read(PINNED_UI_RENDER_STATE + 0x100, 12))
            mat = compute_stub_rotation_matrix(angle, ax, ay, az)
            u.mem_write(PINNED_UI_RENDER_STATE + 0x140, struct.pack("<12f", *mat))

    uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    entry = FUNC_ADDR if candidate_code is None else INJECT_ADDR
    try:
        uc.emu_start(entry, 0, timeout=5_000_000, count=200_000)
    except unicorn.UcError as exc:
        fault = f"{type(exc).__name__}: {exc}"

    abi_ok = (
        finished
        and fault is None
        and uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and uc.reg_read(A.UC_ARM_REG_PC) == RETURN_ADDR
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_REGS, CALLEE_SENTINELS))
        and all(uc.reg_read(r) == v for r, v in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS))
    )

    input_row_bytes = 12 * input_count
    output_row_bytes = 12 * output_count
    input_row_off = input_row_bytes * row
    output_row_off = output_row_bytes * row

    return {
        "finished": finished,
        "fault": fault,
        "abi_ok": abi_ok,
        "input_flags": struct.unpack("<I", uc.mem_read(INPUT_DESC_ADDR + 0x58, 4))[0],
        "output_flags": struct.unpack("<I", uc.mem_read(OUTPUT_DESC_ADDR + 0x58, 4))[0],
        "counter_after": struct.unpack("<H", uc.mem_read(COUNTERS_ADDR + row * 2, 2))[0],
        "input_row_f32": list(
            struct.unpack(f"<{input_row_bytes // 4}f", uc.mem_read(INPUT_BUF_ADDR + input_row_off, input_row_bytes))
        ),
        "output_row_f32": list(
            struct.unpack("<24f", uc.mem_read(OUTPUT_BUF_ADDR + output_row_off, 96))
        ),
        "scratch_b": list(struct.unpack("<4f", uc.mem_read(PINNED_TRAIL_SCRATCH_B, 16))),
        "render_vector": list(struct.unpack("<4f", uc.mem_read(PINNED_UI_RENDER_STATE + 0x100, 16))),
        "render_color": list(struct.unpack("<4f", uc.mem_read(PINNED_UI_RENDER_STATE + 0x110, 16))),
        "render_scratch": list(struct.unpack("<4f", uc.mem_read(PINNED_UI_RENDER_STATE + 0x120, 16))),
        "render_saved": list(struct.unpack("<4f", uc.mem_read(PINNED_UI_RENDER_STATE + 0x180, 16))),
        "call_angles": call_angles,
    }


def float_lists_close(a: list[float], b: list[float], tol: float = 1e-5) -> tuple[bool, float]:
    if len(a) != len(b):
        return False, float("inf")
    max_diff = 0.0
    for x, y in zip(a, b):
        if math.isnan(x) or math.isnan(y):
            if not (math.isnan(x) and math.isnan(y)):
                return False, float("inf")
            continue
        diff = abs(x - y)
        if diff > max_diff:
            max_diff = diff
        if diff > tol:
            return False, max_diff
    return True, max_diff


def states_equal(orig: dict[str, Any], cand: dict[str, Any], tol: float = 1e-5) -> tuple[bool, float]:
    if not (orig["finished"] and cand["finished"] and orig["abi_ok"] and cand["abi_ok"]):
        return False, float("inf")
    for k in ("input_flags", "output_flags", "counter_after"):
        if orig[k] != cand[k]:
            return False, float("inf")
    max_diff = 0.0
    for k in (
        "input_row_f32",
        "output_row_f32",
        "scratch_b",
        "render_vector",
        "render_color",
        "render_scratch",
        "render_saved",
        "call_angles",
    ):
        ok, d = float_lists_close(orig[k], cand[k], tol=tol)
        if d > max_diff:
            max_diff = d
        if not ok:
            return False, max_diff
    return True, max_diff


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 6,
    overwrite: bool = False,
) -> dict[str, Any]:
    output_dir.mkdir(parents=True, exist_ok=True)
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"report already exists: {report_path}")

    image_bytes = image_path.read_bytes()
    ref_sha256 = hashlib.sha256(image_bytes[FUNC_ADDR - CODE_BASE : FUNC_END - CODE_BASE]).hexdigest()
    cand_code, cand_rodata, meta = compile_candidate(SOURCE)

    scenarios = build_scenarios(seed, cases)
    direct_results: list[dict[str, Any]] = []
    for sc in scenarios:
        orig_res = execute_case(image_bytes, None, b"", sc, seed)
        cand_res = execute_case(image_bytes, cand_code, cand_rodata, sc, seed)
        parity_ok, max_diff = states_equal(orig_res, cand_res)
        direct_results.append(
            {
                "name": sc["name"],
                "input_count": sc["input_count"],
                "row": sc["row"],
                "counter_init": sc["counter_init"],
                "counter_after": cand_res["counter_after"],
                "ui_calls": len(cand_res["call_angles"]),
                "abi_ok": orig_res["abi_ok"] and cand_res["abi_ok"],
                "parity_ok": parity_ok,
                "max_float_diff": max_diff,
                "passed": orig_res["abi_ok"] and cand_res["abi_ok"] and parity_ok,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_pinned_render_state_addr",
            "constexpr u32 kUiPartRenderStateAddr = 0x004EA81Cu;",
            "constexpr u32 kUiPartRenderStateAddr = 0x004EA820u;",
            scenarios[1],
        ),
        (
            "wrong_cross_section_color_scale",
            "constexpr f32 kColorScale = 0.8500000238418579f;       // 0x3F59999A",
            "constexpr f32 kColorScale = 0.5f;                      // mutant",
            scenarios[1],
        ),
        (
            "wrong_half_pi_angle_scale",
            "constexpr f32 kHalfPi = 1.5707963705062866f;           // 0x3FC90FDB",
            "constexpr f32 kHalfPi = 3.1415927410125732f;           // mutant",
            scenarios[2],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_sc in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            orig_ref = execute_case(image_bytes, None, b"", ctrl_sc, seed)
            m_res = execute_case(image_bytes, m_code, m_rodata, ctrl_sc, seed)
            eq, diff = states_equal(orig_ref, m_res)
            controls.append({"name": name, "detected": not eq, "max_float_diff": diff})

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "seed": seed,
        "reference_sha256": ref_sha256,
        **meta,
        "passed": all_passed,
        "direct": {
            "passed": all(x["passed"] for x in direct_results),
            "cases": len(direct_results),
            "results": direct_results,
        },
        "negative_controls": controls,
        "limitations": [
            "Extern callee ui_func_0030f418 (0x0030F418) is stubbed at its code.bin VA with a deterministic 3x4 rotation matrix builder.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=6)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(
        args.image,
        args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(json.dumps(result, indent=2))
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
