#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0032b0b4 (ui_func_0032b0b4)."""
from __future__ import annotations

import argparse
import hashlib
import json
import math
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0032b0b4_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0032b0b4/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0032B0B4
FUNC_END = 0x0032B3E8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 820 bytes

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
EFFECT_ADDR = DATA_ADDR + 0x0000
GPU_ADDR = DATA_ADDR + 0x1000
CAM_ADDR = DATA_ADDR + 0x3000
SET_MODE_ADDR = INJECT_ADDR + 0xE000

G_EFFECT_PTR = 0x0043DD90
G_GPU_PTR = 0x0044EA00
MODE_STK_OFF = 0x124C

ARM_CALLEE_NAMES = {
    0x002C5F7C: "ui_func_002c5f7c",
    0x002A0DE8: "camp_func_002a0de8",
    0x002C5218: "ui_func_002c5218",
    0x002885D4: "ui_func_002885d4",
    0x00288424: "engine_func_00288424",
    0x0033E394: "ui_func_0033e394",
    0x002C1B64: "ui_func_002c1b64",
    0x002C1ABC: "ui_func_002c1abc",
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
    flag20: int
    kind: int
    state: int
    timer: int
    cam_eye_x: float = 10.0
    cam_eye_z: float = 20.0
    cam_target_x: float = 13.0
    cam_target_z: float = 24.0
    cam_fov_deg: float = 60.0
    mode_ret: int = 2
    prev_mode: int = 1
    dirty: int = 0
    draw_arg0: int = 0x33334444
    draw_arg2: int = 0x11112222
    acos_ret: float = 0.75
    tan_ret: float = 0.5


def f32_bits(value: float) -> int:
    return struct.unpack("<I", struct.pack("<f", value))[0]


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
    source: Path = SOURCE, symbol: str = "h18_0032b0b4_candidate"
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
    image: bytes, cand_code: bytes | None, rodata: bytes, scenario: Scenario
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    map_end = max(MIN_CODE_MAP_END, CODE_BASE + ((len(image) + 0xFFF) & ~0xFFF))
    uc.mem_map(CODE_BASE, map_end - CODE_BASE)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    uc.mem_write(SET_MODE_ADDR, BX_LR_ARM)
    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        entry = INJECT_ADDR
    else:
        entry = FUNC_ADDR

    uc.mem_write(G_EFFECT_PTR, struct.pack("<I", EFFECT_ADDR))
    uc.mem_write(G_GPU_PTR, struct.pack("<I", GPU_ADDR))

    effect_buf = bytearray(0x90)
    struct.pack_into("<I", effect_buf, 0x04, scenario.state & 0xFFFFFFFF)
    struct.pack_into("<i", effect_buf, 0x08, scenario.timer)
    struct.pack_into("<H", effect_buf, 0x1E, scenario.kind & 0xFFFF)
    effect_buf[0x20] = scenario.flag20 & 0xFF
    struct.pack_into("<I", effect_buf, 0x7C, scenario.draw_arg2 & 0xFFFFFFFF)
    struct.pack_into("<I", effect_buf, 0x80, scenario.draw_arg0 & 0xFFFFFFFF)
    uc.mem_write(EFFECT_ADDR, bytes(effect_buf))

    gpu_buf = bytearray(0x1300)
    struct.pack_into("<I", gpu_buf, MODE_STK_OFF + 0x00, 0)
    struct.pack_into("<I", gpu_buf, MODE_STK_OFF + 0x08, scenario.prev_mode & 0xFFFFFFFF)
    gpu_buf[MODE_STK_OFF + 0x18] = scenario.dirty & 0xFF
    struct.pack_into("<I", gpu_buf, MODE_STK_OFF + 0x1C, SET_MODE_ADDR)
    uc.mem_write(GPU_ADDR, bytes(gpu_buf))

    cam_buf = bytearray(0x40)
    struct.pack_into("<f", cam_buf, 0x04, scenario.cam_eye_x)
    struct.pack_into("<f", cam_buf, 0x0C, scenario.cam_eye_z)
    struct.pack_into("<f", cam_buf, 0x10, scenario.cam_target_x)
    struct.pack_into("<f", cam_buf, 0x18, scenario.cam_target_z)
    struct.pack_into("<f", cam_buf, 0x28, scenario.cam_fov_deg)
    uc.mem_write(CAM_ADDR, bytes(cam_buf))

    trace: list[dict[str, Any]] = []

    def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        if addr == SET_MODE_ADDR:
            trace.append({"fn": "set_mode", "mode": u.reg_read(A.UC_ARM_REG_R0)})
            return
        name = ARM_CALLEE_NAMES.get(addr)
        if name is None:
            return
        if name == "ui_func_002c5f7c":
            trace.append(
                {"fn": name, "a0": u.reg_read(A.UC_ARM_REG_R0), "a1": u.reg_read(A.UC_ARM_REG_R1)}
            )
            u.reg_write(A.UC_ARM_REG_R0, scenario.mode_ret & 0xFFFFFFFF)
        elif name == "camp_func_002a0de8":
            trace.append({"fn": name})
        elif name == "ui_func_002c5218":
            trace.append({"fn": name})
            u.reg_write(A.UC_ARM_REG_R0, CAM_ADDR)
        elif name == "ui_func_002885d4":
            trace.append({"fn": name, "s0_bits": u.reg_read(A.UC_ARM_REG_S0)})
            u.reg_write(A.UC_ARM_REG_S0, f32_bits(scenario.acos_ret))
        elif name == "engine_func_00288424":
            trace.append({"fn": name, "s0_bits": u.reg_read(A.UC_ARM_REG_S0)})
            u.reg_write(A.UC_ARM_REG_S0, f32_bits(scenario.tan_ret))
        elif name == "ui_func_0033e394":
            sp = u.reg_read(A.UC_ARM_REG_SP)
            pos_ptr = u.reg_read(A.UC_ARM_REG_R3)
            pos_bits = list(struct.unpack("<3I", bytes(u.mem_read(pos_ptr, 12))))
            stack_args = list(struct.unpack("<2I", bytes(u.mem_read(sp, 8))))
            trace.append(
                {
                    "fn": name,
                    "a0": u.reg_read(A.UC_ARM_REG_R0),
                    "a1": u.reg_read(A.UC_ARM_REG_R1),
                    "a2": u.reg_read(A.UC_ARM_REG_R2),
                    "pos_bits": pos_bits,
                    "scale_bits": u.reg_read(A.UC_ARM_REG_S0),
                    "angle_bits": u.reg_read(A.UC_ARM_REG_S1),
                    "color": stack_args[0],
                    "zero": stack_args[1],
                }
            )
        elif name in ("ui_func_002c1b64", "ui_func_002c1abc"):
            trace.append({"fn": name, "a0": u.reg_read(A.UC_ARM_REG_R0)})

    hook = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    try:
        uc.emu_start(entry, RETURN_ADDR, count=10000)
    finally:
        uc.hook_del(hook)

    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS
        and [uc.reg_read(r) for r in VFP_CALLEE_REGS] == VFP_CALLEE_SENTINELS
    )

    return {
        "ret": uc.reg_read(A.UC_ARM_REG_R0),
        "abi_ok": abi_ok,
        "stk_hex": bytes(uc.mem_read(GPU_ADDR + MODE_STK_OFF, 0x20)).hex(),
        "effect_hex": bytes(uc.mem_read(EFFECT_ADDR, 0x90)).hex(),
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["ret"] == b["ret"]
        and a["stk_hex"] == b["stk_hex"]
        and a["effect_hex"] == b["effect_hex"]
        and a["trace"] == b["trace"]
    )


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario("s3_flag0_kind2_at_thresh", flag20=0, kind=2, state=3, timer=0x28E),
        Scenario("s3_flag0_kind2_above", flag20=0, kind=2, state=3, timer=0x28F),
        Scenario("s3_flag0_kind3_at_thresh", flag20=0, kind=3, state=3, timer=0x311),
        Scenario("s3_flag0_kind3_above", flag20=0, kind=3, state=3, timer=0x312),
        Scenario("s3_flag0_kind4_above", flag20=0, kind=4, state=3, timer=0x312),
        Scenario("s3_flag0_kind1_at_zero", flag20=0, kind=1, state=3, timer=0),
        Scenario("s3_flag0_kind1_above_zero", flag20=0, kind=1, state=3, timer=1),
        Scenario("s3_flag1_kind2_at_thresh", flag20=1, kind=2, state=3, timer=0x320),
        Scenario("s3_flag1_kind2_above", flag20=1, kind=2, state=3, timer=0x321),
        Scenario("s3_flag1_kind3_at_thresh", flag20=1, kind=3, state=3, timer=0x375),
        Scenario("s3_flag1_kind3_above", flag20=1, kind=3, state=3, timer=0x376),
        Scenario("s3_flag1_kind4_above", flag20=1, kind=4, state=3, timer=0x376),
        Scenario("s3_flag1_kind5_above_zero", flag20=1, kind=5, state=3, timer=1),
        Scenario(
            "s4_dot_pos1_same_mode_clean",
            flag20=0,
            kind=1,
            state=4,
            timer=0,
            cam_eye_x=0.0,
            cam_eye_z=10.0,
            cam_target_x=0.0,
            cam_target_z=0.0,
            mode_ret=1,
            prev_mode=1,
            dirty=0,
        ),
        Scenario(
            "s5_dot_neg1_same_mode_dirty",
            flag20=0,
            kind=1,
            state=5,
            timer=0,
            cam_eye_x=0.0,
            cam_eye_z=0.0,
            cam_target_x=0.0,
            cam_target_z=10.0,
            mode_ret=1,
            prev_mode=1,
            dirty=1,
        ),
        Scenario(
            "s6_fade_neg_x_timer0",
            flag20=0,
            kind=4,
            state=6,
            timer=0,
            cam_eye_x=10.0,
            cam_eye_z=20.0,
            cam_target_x=13.0,
            cam_target_z=24.0,
        ),
        Scenario(
            "s6_fade_pos_x_timer10",
            flag20=0,
            kind=4,
            state=6,
            timer=10,
            cam_eye_x=10.0,
            cam_eye_z=20.0,
            cam_target_x=7.0,
            cam_target_z=24.0,
        ),
        Scenario("s6_fade_last_frame_19", flag20=1, kind=3, state=6, timer=19),
        Scenario("s6_fade_expired_20", flag20=1, kind=3, state=6, timer=20),
        Scenario("s0_skip", flag20=0, kind=2, state=0, timer=999),
        Scenario("s7_skip", flag20=1, kind=4, state=7, timer=999),
    ]
    rng = random.Random(seed)
    for i in range(random_cases):
        state = rng.choice([2, 3, 4, 5, 6, 7])
        flag20 = rng.randint(0, 1)
        kind = rng.choice([0, 1, 2, 3, 4, 5])
        if state == 3:
            timer = rng.choice([0, 1, 0x28E, 0x28F, 0x311, 0x312, 0x320, 0x321, 0x375, 0x376])
        elif state == 6:
            timer = rng.randint(0, 22)
        else:
            timer = rng.randint(-5, 100)
        ex = round(rng.uniform(-50.0, 50.0), 2)
        ez = round(rng.uniform(-50.0, 50.0), 2)
        dx = rng.choice([-12.0, -3.5, 0.0, 3.5, 12.0])
        dz = rng.choice([-16.0, -4.5, 4.5, 16.0])
        if dx == 0.0 and dz == 0.0:
            dz = 5.0
        scenarios.append(
            Scenario(
                label=f"rand_{i:02d}",
                flag20=flag20,
                kind=kind,
                state=state,
                timer=timer,
                cam_eye_x=ex,
                cam_eye_z=ez,
                cam_target_x=ex + dx,
                cam_target_z=ez + dz,
                cam_fov_deg=round(rng.uniform(30.0, 90.0), 2),
                mode_ret=rng.randint(0, 3),
                prev_mode=rng.randint(0, 3),
                dirty=rng.randint(0, 1),
                draw_arg0=rng.getrandbits(32),
                draw_arg2=rng.getrandbits(32),
                acos_ret=round(rng.uniform(0.05, math.pi - 0.05), 4),
                tan_ret=round(rng.uniform(0.2, 2.0), 4),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 6,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"missing image: {image_path}")
    image = image_path.read_bytes()
    sha = hashlib.sha256(image).hexdigest()
    if sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {sha} != {REFERENCE_SHA256}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"output already exists: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    cand_code, rodata, meta = compile_candidate(SOURCE)
    scenarios = build_scenarios(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for s in scenarios:
        orig_res = execute_case(image, None, b"", s)
        cand_res = execute_case(image, cand_code, rodata, s)
        parity_ok = states_equal(orig_res, cand_res)
        abi_ok = orig_res["abi_ok"] and cand_res["abi_ok"]
        entry: dict[str, Any] = {
            "label": s.label,
            "passed": parity_ok and abi_ok,
            "abi_ok": abi_ok,
            "parity_ok": parity_ok,
            "calls": len(orig_res["trace"]),
        }
        if not entry["passed"]:
            entry["orig"] = orig_res
            entry["cand"] = cand_res
        direct_results.append(entry)

    source_text = SOURCE.read_text(encoding="utf-8")
    by_label = {s.label: s for s in scenarios}
    mutants = [
        (
            "wrong_thresh_28e",
            "kThreshFlag0Kind2 = 0x28Eu;",
            "kThreshFlag0Kind2 = 0x28Fu;",
            by_label["s3_flag0_kind2_above"],
        ),
        (
            "wrong_thresh_320",
            "kThreshFlag1Kind2 = 0x320u;",
            "kThreshFlag1Kind2 = 0x321u;",
            by_label["s3_flag1_kind2_above"],
        ),
        (
            "wrong_thresh_375",
            "kThreshFlag1Kind34 = 0x375u;",
            "kThreshFlag1Kind34 = 0x376u;",
            by_label["s3_flag1_kind3_above"],
        ),
        (
            "wrong_angle_128",
            "angle = 128.0f;",
            "angle = 64.0f;",
            by_label["s5_dot_neg1_same_mode_dirty"],
        ),
        (
            "wrong_fade_step",
            "kBitsFadeStep = 0x3D4CCCCDu;",
            "kBitsFadeStep = 0x3DCCCCCDu;",
            by_label["s6_fade_pos_x_timer10"],
        ),
        (
            "wrong_state6_limit",
            "kState6FadeLimit = 0x14;",
            "kState6FadeLimit = 0x15;",
            by_label["s6_fade_expired_20"],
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
            "reason": "Registered as the 'TMD DDRAW' task callback pointer in UniteEffect_Init (0x002E315C); no direct BL callers exist in code.bin.",
        },
        "limitations": [
            "All 8 direct callees and the indirect render-mode setter at gpu+0x124C+0x1C are stubbed with deterministic return values and full argument/VFP-bit tracing.",
            "Existing non_matching draft in src/engine/leaf_batch45_a.cpp (772 B) is unintegrated with h18_* runners; this standalone candidate isolates the VFPv2 vsqrt.f32 instruction in hardware_sqrtf because default compile_tu_armv6k flags lower __builtin_sqrtf to an external sqrtf() libcall.",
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
    print(
        json.dumps(
            {
                "address": result["address"],
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "direct_cases": result["direct"]["cases"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
