#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001907e8 (UIFade_CalcTaskCallback)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001907e8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001907e8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001907E8
FUNC_END = 0x00190890
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 168 bytes

GLOBAL_ADDR = 0x0043DD38
RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00010000
WORK_ADDR = DATA_ADDR + 0x0100
WORK_SIZE = 0x10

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
    state: int
    frame: int
    alpha_bits: int
    pad_00: int = 0xA5A5A5A5


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_001907e8_candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        symbols = extract_elf_functions_detailed(obj)
        if symbol not in symbols:
            raise ValueError(f"candidate symbol missing: {symbol}")
        code, _ = symbols[symbol]
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": 0,
        }
        return code, b"", meta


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
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)

    # Enable VFP via CPACR + FPEXC on ARM11MPCore.
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_write(GLOBAL_ADDR + 4, struct.pack("<I", WORK_ADDR))
    work_buf = struct.pack(
        "<IiiI",
        scenario.pad_00 & 0xFFFFFFFF,
        scenario.state,
        scenario.frame,
        scenario.alpha_bits & 0xFFFFFFFF,
    )
    uc.mem_write(WORK_ADDR, work_buf)

    uc.reg_write(A.UC_ARM_REG_R0, 0xDEAD0001)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=1000)

    ret = uc.reg_read(A.UC_ARM_REG_R0)
    work_after = bytes(uc.mem_read(WORK_ADDR, WORK_SIZE))

    return {
        "ret": ret,
        "work_after": work_after.hex(),
        "r4_r11": [uc.reg_read(r) for r in CALLEE_REGS],
        "d8_d11": [uc.reg_read(r) for r in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return a["ret"] == b["ret"] and a["work_after"] == b["work_after"]


def f32_bits(v: float) -> int:
    return struct.unpack("<I", struct.pack("<f", v))[0]


def build_test_scenarios(rng: random.Random, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(label="state_0_idle", state=0, frame=3, alpha_bits=f32_bits(0.25)),
        Scenario(label="state_3_default", state=3, frame=5, alpha_bits=f32_bits(0.75)),
        Scenario(label="state_neg1_default", state=-1, frame=0, alpha_bits=f32_bits(1.0)),
        Scenario(label="fade_out_frame_0", state=1, frame=0, alpha_bits=f32_bits(0.123)),
        Scenario(label="fade_out_frame_6", state=1, frame=6, alpha_bits=f32_bits(0.5)),
        Scenario(label="fade_out_frame_7_completes", state=1, frame=7, alpha_bits=f32_bits(0.5)),
        Scenario(label="fade_out_frame_8_completes", state=1, frame=8, alpha_bits=f32_bits(0.5)),
        Scenario(label="fade_out_frame_neg2", state=1, frame=-2, alpha_bits=f32_bits(0.0)),
        Scenario(label="fade_in_frame_0", state=2, frame=0, alpha_bits=f32_bits(0.999)),
        Scenario(label="fade_in_frame_6", state=2, frame=6, alpha_bits=f32_bits(0.0)),
        Scenario(label="fade_in_frame_7_completes", state=2, frame=7, alpha_bits=f32_bits(0.0)),
        Scenario(label="fade_in_frame_8_completes", state=2, frame=8, alpha_bits=f32_bits(0.0)),
        Scenario(label="fade_in_frame_neg2", state=2, frame=-2, alpha_bits=f32_bits(0.5)),
    ]
    for idx in range(random_cases):
        st = rng.choice([0, 1, 2, 3, -2, 99])
        fr = rng.randint(-20, 20)
        scenarios.append(
            Scenario(
                label=f"random_{idx}_st_{st}_fr_{fr}",
                state=st,
                frame=fr,
                alpha_bits=rng.getrandbits(32),
                pad_00=rng.getrandbits(32),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 6,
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
    by_label = {s.label: s for s in scenarios}
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d11"] == VFP_CALLEE_SENTINELS
            and cand["d8_d11"] == VFP_CALLEE_SENTINELS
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
                "ret": cand["ret"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_alpha_step",
            "constexpr f32 kAlphaStep = 0.0625f;",
            "constexpr f32 kAlphaStep = 0.125f;",
            by_label["fade_out_frame_6"],
        ),
        (
            "wrong_frame_limit",
            "constexpr s32 kFadeFrames = 8;",
            "constexpr s32 kFadeFrames = 7;",
            by_label["fade_out_frame_6"],
        ),
        (
            "use_incremented_frame_fade_out",
            "work->alpha = kAlphaMax - static_cast<f32>(frame) * kAlphaStep;",
            "work->alpha = kAlphaMax - static_cast<f32>(work->frame) * kAlphaStep;",
            by_label["fade_out_frame_0"],
        ),
        (
            "wrong_fade_in_end_alpha",
            "work->alpha = kAlphaMax;\n            work->state = 0;",
            "work->alpha = 1.0f;\n            work->state = 0;",
            by_label["fade_in_frame_7_completes"],
        ),
        (
            "wrong_return_value",
            "return 0;",
            "return 1;",
            by_label["state_0_idle"],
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
            "reason": "Direct leaf differential harness covers idle/default states, fade-out (state=1) and fade-in (state=2) across frame boundaries (0, 6, 7, 8, negative), exact IEEE-754 float bits, untouched padding word, and return value 0.",
        },
        "limitations": [
            "Pure leaf function with no extern callees; global pointer at 0x0043DD3C is populated in the Unicorn map to point at a writable 0x10-byte UIFadeWork.",
            "Null global/work pointers are not tested because the original dereferences 0x0043DD3C unconditionally.",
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
