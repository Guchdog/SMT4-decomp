#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00160E90/0x00164C08/0x00168980 (PlaneFilterImpl)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00160e90_family_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00160e90-family-candidate/run-001"

CODE_BASE = 0x00100000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
STATE_ADDR = DATA_ADDR + 0x00000100
GUARD_SIZE = 0x40
BUFFER_ADDR = DATA_ADDR + 0x00001000

VARIANTS: list[dict[str, Any]] = [
    {
        "name": "func_00160e90",
        "addr": 0x00160E90,
        "orig_size": 3776,
        "stride": 0x400,
        "symbol": "h18_00160e90_candidate",
    },
    {
        "name": "func_00164c08",
        "addr": 0x00164C08,
        "orig_size": 3776,
        "stride": 0x100,
        "symbol": "h18_00164c08_candidate",
    },
    {
        "name": "func_00168980",
        "addr": 0x00168980,
        "orig_size": 3776,
        "stride": 0x200,
        "symbol": "h18_00168980_candidate",
    },
]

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
VFP_SENTINELS = [0x3FF0000000000000 + i * 0x0010000000000001 for i in range(8)]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


def compile_family(source: Path) -> tuple[dict[str, bytes], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        funcs = extract_elf_functions_detailed(obj)
        codes: dict[str, bytes] = {}
        sizes: dict[str, int] = {}
        for v in VARIANTS:
            sym = v["symbol"]
            if sym not in funcs:
                raise RuntimeError(f"Missing symbol {sym} in compiled object")
            code, relocs = funcs[sym]
            if relocs:
                raise RuntimeError(f"Unexpected relocations in pure leaf {sym}: {relocs}")
            codes[sym] = code
            sizes[sym] = len(code)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sizes": sizes,
        }
        return codes, meta


def execute_case(
    image: bytes,
    orig_addr: int,
    cand_code: bytes | None,
    stride: int,
    cols: int,
    rows: int,
    threshold_a: int,
    threshold_b: int,
    plane_init: bytes,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    guard = b"\xA5" * GUARD_SIZE
    data_ptr = BUFFER_ADDR + GUARD_SIZE
    uc.mem_write(BUFFER_ADDR, guard + plane_init + guard)

    state_bytes = struct.pack(
        "<IIIIII",
        0xCAFEBABE,
        data_ptr,
        cols,
        rows,
        threshold_a,
        threshold_b,
    )
    uc.mem_write(STATE_ADDR, state_bytes)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, STATE_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_SENTINELS):
        uc.reg_write(reg, val)

    entry = orig_addr if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=200000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d15 = [uc.reg_read(reg) for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    buf_len = len(plane_init)
    full_region = bytes(uc.mem_read(BUFFER_ADDR, GUARD_SIZE + buf_len + GUARD_SIZE))
    state_after = bytes(uc.mem_read(STATE_ADDR, 0x18))

    return {
        "r4_r11": r4_r11,
        "d8_d15": d8_d15,
        "sp": sp_end,
        "pc": pc_end,
        "state_after": state_after,
        "guard_ok": (full_region[:GUARD_SIZE] == guard and full_region[GUARD_SIZE + buf_len:] == guard),
        "plane_sha256": hashlib.sha256(full_region[GUARD_SIZE : GUARD_SIZE + buf_len]).hexdigest(),
        "plane_bytes": full_region[GUARD_SIZE : GUARD_SIZE + buf_len],
    }


def make_gradient_plane(buf_len: int) -> bytes:
    return bytes(((i * 5 + (i >> 5) * 3) & 0xFF) for i in range(buf_len))


def make_edge_plane(buf_len: int) -> bytes:
    return bytes((0xFF if ((i // 3) % 2 == 0) else 0x10) for i in range(buf_len))


def build_scenarios(stride: int, rng: random.Random, rand_cases: int) -> list[dict[str, Any]]:
    scenarios: list[dict[str, Any]] = []

    def add_case(label: str, cols: int, rows: int, ta: int, tb: int, data: bytes) -> None:
        scenarios.append(
            {
                "label": label,
                "cols": cols,
                "rows": rows,
                "threshold_a": ta,
                "threshold_b": tb,
                "plane_init": data,
            }
        )

    add_case("cols32_rows4_gradient", 32, 4, 16, 32, make_gradient_plane(4 * stride))
    add_case("cols32_rows8_edges", 32, 8, 4, 8, make_edge_plane(8 * stride))
    add_case("cols64_rows4_multi_group", 64, 4, 20, 40, make_gradient_plane(4 * stride))
    add_case("cols96_rows8_multi_strip", 96, 8, 12, 24, make_edge_plane(8 * stride))
    add_case("cols32_rows4_thresholds_zero", 32, 4, 0, 0, make_gradient_plane(4 * stride))
    add_case("cols64_rows4_thresholds_max", 64, 4, 255, 255, make_edge_plane(4 * stride))

    valid_cols = [c for c in (32, 64, 96, 128) if c <= stride]
    for idx in range(rand_cases):
        cols = rng.choice(valid_cols)
        rows = rng.choice((4, 8))
        ta = rng.randint(0, 255)
        tb = rng.randint(0, 255)
        data = rng.randbytes(rows * stride)
        add_case(f"random_{idx}", cols, rows, ta, tb, data)

    return scenarios


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 3,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"Missing image: {image_path}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"Report already exists: {report_path} (use --overwrite)")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    codes, meta = compile_family(SOURCE)
    rng = random.Random(seed)

    variant_reports: list[dict[str, Any]] = []
    all_variants_passed = True

    for v in VARIANTS:
        sym = v["symbol"]
        stride = v["stride"]
        orig_addr = v["addr"]
        cand_code = codes[sym]
        scenarios = build_scenarios(stride, rng, cases)

        case_results: list[dict[str, Any]] = []
        for idx, sc in enumerate(scenarios):
            orig = execute_case(
                image,
                orig_addr,
                None,
                stride,
                sc["cols"],
                sc["rows"],
                sc["threshold_a"],
                sc["threshold_b"],
                sc["plane_init"],
            )
            cand = execute_case(
                image,
                orig_addr,
                cand_code,
                stride,
                sc["cols"],
                sc["rows"],
                sc["threshold_a"],
                sc["threshold_b"],
                sc["plane_init"],
            )

            abi_ok = (
                cand["r4_r11"] == CALLEE_SENTINELS
                and orig["d8_d15"] == VFP_SENTINELS
                and cand["d8_d15"] == VFP_SENTINELS
                and orig["sp"] == SP_INIT
                and cand["sp"] == SP_INIT
                and orig["pc"] == RETURN_ADDR
                and cand["pc"] == RETURN_ADDR
                and orig["guard_ok"]
                and cand["guard_ok"]
                and orig["state_after"] == cand["state_after"]
            )
            parity_ok = orig["plane_bytes"] == cand["plane_bytes"]
            passed = abi_ok and parity_ok

            case_results.append(
                {
                    "case": idx,
                    "label": sc["label"],
                    "cols": sc["cols"],
                    "rows": sc["rows"],
                    "threshold_a": sc["threshold_a"],
                    "threshold_b": sc["threshold_b"],
                    "abi_ok": abi_ok,
                    "parity_ok": parity_ok,
                    "guard_ok": orig["guard_ok"] and cand["guard_ok"],
                    "plane_sha256": cand["plane_sha256"],
                    "passed": passed,
                }
            )

        v_passed = all(c["passed"] for c in case_results)
        if not v_passed:
            all_variants_passed = False

        variant_reports.append(
            {
                "name": v["name"],
                "symbol": sym,
                "address": hex(orig_addr),
                "stride": hex(stride),
                "orig_size_bytes": v["orig_size"],
                "candidate_size_bytes": len(cand_code),
                "passed": v_passed,
                "cases": len(case_results),
                "results": case_results,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_stride_00160e90",
            "PlaneFilterImpl<0x400u>(state);",
            "PlaneFilterImpl<0x200u>(state);",
            VARIANTS[0],
            {"cols": 32, "rows": 4, "ta": 64, "tb": 128},
        ),
        (
            "wrong_cols32_fast_path",
            "if (cols == 0x20u)",
            "if (cols == 0x40u)",
            VARIANTS[1],
            {"cols": 32, "rows": 4, "ta": 64, "tb": 128},
        ),
        (
            "wrong_threshold_replicate",
            "const u32 spread = value | (value << 8);",
            "const u32 spread = value;",
            VARIANTS[2],
            {"cols": 64, "rows": 4, "ta": 64, "tb": 128},
        ),
    ]

    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, target_v, cfg in mutants:
            if before not in source_text:
                raise ValueError(f"Mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_codes, _ = compile_family(mutant_src)
            stride = target_v["stride"]
            plane_init = make_gradient_plane(cfg["rows"] * stride)
            orig_ref = execute_case(
                image,
                target_v["addr"],
                None,
                stride,
                cfg["cols"],
                cfg["rows"],
                cfg["ta"],
                cfg["tb"],
                plane_init,
            )
            m_res = execute_case(
                image,
                target_v["addr"],
                m_codes[target_v["symbol"]],
                stride,
                cfg["cols"],
                cfg["rows"],
                cfg["ta"],
                cfg["tb"],
                plane_init,
            )
            controls.append(
                {
                    "name": name,
                    "target": target_v["name"],
                    "detected": orig_ref["plane_bytes"] != m_res["plane_bytes"],
                }
            )

    all_passed = all_variants_passed and all(c["detected"] for c in controls)
    report = {
        "schema": 1,
        "family": "h18_00160e90_family",
        "seed": seed,
        "image_sha256": hashlib.sha256(image).hexdigest(),
        **meta,
        "passed": all_passed,
        "variants": variant_reports,
        "negative_controls": controls,
        "limitations": [
            "Assumes cols is a positive multiple of 32 (>= 32) and rows is a positive multiple of 4, matching the original ARM loop termination.",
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
                "candidate_sizes": result["candidate_sizes"],
                "negative_controls": result["negative_controls"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
