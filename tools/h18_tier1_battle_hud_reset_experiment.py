#!/usr/bin/env python3
"""Offline Unicorn ARMv6K batched differential runner for Tier 1 Batch B:
all 125 non_matching functions in src/ui/battle_hud_reset_batch.cpp (5,428 B).
"""
from __future__ import annotations

import argparse
import csv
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_battle_hud_reset.cpp"
FUNCTIONS_CSV = ROOT / "config/functions.csv"
SRC_FILE_KEY = "src/ui/battle_hud_reset_batch.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-battle-hud-reset/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00020000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0x1F000

WINDOW_PRE = 16
WINDOW_POST = 32
WINDOW_SIZE = WINDOW_PRE + WINDOW_POST  # 48 bytes around each target address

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
class FuncSpec:
    addr: int
    size: int
    name: str
    symbol: str
    kind: str  # "channel_reset" (44B) or "flag_clear" (20B)
    target_addr: int


def load_specs(image: bytes) -> list[FuncSpec]:
    specs: list[FuncSpec] = []
    with open(FUNCTIONS_CSV, newline="", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["src_file"] != SRC_FILE_KEY or r["status"] != "non_matching":
                continue
            addr = int(r["address"], 16)
            size = int(r["size"])
            off = addr - CODE_BASE
            words = struct.unpack_from(f"<{size // 4}I", image, off)
            if size == 44:
                imm = ((words[3] >> 4) & 0xF0) | (words[3] & 0x0F)
                target = (words[9] + imm) & 0xFFFFFFFF
                kind = "channel_reset"
            elif size == 20:
                target = words[4]
                kind = "flag_clear"
            else:
                raise ValueError(f"unexpected function size {size} at 0x{addr:08x}")
            specs.append(
                FuncSpec(
                    addr=addr,
                    size=size,
                    name=r["name"],
                    symbol=f"h18_{addr:08x}_candidate",
                    kind=kind,
                    target_addr=target,
                )
            )
    return specs


def compile_batch(source: Path = SOURCE) -> tuple[dict[str, bytes], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "batch.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        extracted = extract_elf_functions_detailed(obj)
        symbols: dict[str, bytes] = {name: data for name, (data, _relocs) in extracted.items()}
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "compiled_symbol_count": len(symbols),
        }
        return symbols, meta


def make_uc(image: bytes) -> unicorn.Uc:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    return uc


def run_entry(
    uc: unicorn.Uc,
    entry: int,
    target_addr: int,
    init_window: bytes,
) -> dict[str, Any]:
    win_start = target_addr - WINDOW_PRE
    uc.mem_write(win_start, init_window)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.emu_start(entry, RETURN_ADDR, count=1000)

    after = bytes(uc.mem_read(win_start, WINDOW_SIZE))
    return {
        "window_sha256": hashlib.sha256(after).hexdigest(),
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d11": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
    }


def abi_is_clean(state: dict[str, Any]) -> bool:
    return (
        state["r4_r11"] == CALLEE_SENTINELS
        and state["d8_d11"] == VFP_CALLEE_SENTINELS
        and state["sp"] == SP_INIT
        and state["pc"] == RETURN_ADDR
    )


def verify_all(
    image: bytes,
    specs: list[FuncSpec],
    symbols: dict[str, bytes],
    rng: random.Random,
    random_cases: int,
) -> tuple[list[dict[str, Any]], int, int]:
    uc = make_uc(image)
    fixed_windows = [
        ("sentinel_5a", bytes([0x5A] * WINDOW_SIZE)),
        ("sentinel_ff_00", bytes([0xFF if i % 2 == 0 else 0x00 for i in range(WINDOW_SIZE)])),
    ]
    results: list[dict[str, Any]] = []
    total_cand_bytes = 0
    total_orig_bytes = 0

    for idx, spec in enumerate(specs):
        cand_code = symbols.get(spec.symbol)
        if cand_code is None:
            results.append(
                {
                    "address": hex(spec.addr),
                    "name": spec.name,
                    "kind": spec.kind,
                    "orig_size_bytes": spec.size,
                    "candidate_size_bytes": 0,
                    "cases": 0,
                    "abi_ok": False,
                    "parity_ok": False,
                    "passed": False,
                    "error": f"missing symbol {spec.symbol}",
                }
            )
            continue

        total_orig_bytes += spec.size
        total_cand_bytes += len(cand_code)
        slot_addr = INJECT_ADDR + idx * 0x100
        uc.mem_write(slot_addr, cand_code)

        cases = list(fixed_windows)
        for r_idx in range(random_cases):
            cases.append((f"random_{r_idx}", rng.randbytes(WINDOW_SIZE)))

        all_abi = True
        all_parity = True
        for _label, win in cases:
            orig = run_entry(uc, spec.addr, spec.target_addr, win)
            cand = run_entry(uc, slot_addr, spec.target_addr, win)
            if not (abi_is_clean(orig) and abi_is_clean(cand)):
                all_abi = False
            if orig != cand:
                all_parity = False

        results.append(
            {
                "address": hex(spec.addr),
                "name": spec.name,
                "kind": spec.kind,
                "target_addr": hex(spec.target_addr),
                "orig_size_bytes": spec.size,
                "candidate_size_bytes": len(cand_code),
                "candidate_sha256": hashlib.sha256(cand_code).hexdigest(),
                "cases": len(cases),
                "abi_ok": all_abi,
                "parity_ok": all_parity,
                "passed": all_abi and all_parity,
            }
        )

    return results, total_orig_bytes, total_cand_bytes


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    random_cases: int = 2,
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

    specs = load_specs(image)
    symbols, meta = compile_batch(SOURCE)
    rng = random.Random(seed)
    results, total_orig_bytes, total_cand_bytes = verify_all(
        image, specs, symbols, rng, random_cases
    )

    sample_ch = next(s for s in specs if s.kind == "channel_reset")
    sample_fg = next(s for s in specs if s.kind == "flag_clear")
    source_text = SOURCE.read_text(encoding="utf-8")

    mutants = [
        (
            "wrong_id0_value",
            "ch->id0 = 0xFFFFFFFFu;",
            "ch->id0 = 0xFFFFFFFEu;",
            sample_ch,
        ),
        (
            "skip_id1_write",
            "ch->id1 = 0xFFFFFFFFu;",
            "/* omitted */",
            sample_ch,
        ),
        (
            "wrong_state0_nonzero",
            "ch->state0 = 0u;",
            "ch->state0 = 1u;",
            sample_ch,
        ),
        (
            "skip_state1_write",
            "ch->state1 = 0u;",
            "/* omitted */",
            sample_ch,
        ),
        (
            "wrong_clear_flag_nonzero",
            "*reinterpret_cast<u32*>(addr) = 0u;",
            "*reinterpret_cast<u32*>(addr) = 1u;",
            sample_fg,
        ),
        (
            "wrong_target_addr_first_func",
            f"ResetHudChannel(0x{sample_ch.target_addr:08X}u);",
            f"ResetHudChannel(0x{sample_ch.target_addr + 4:08X}u);",
            sample_ch,
        ),
    ]

    uc_mut = make_uc(image)
    init_win = bytes([0x5A] * WINDOW_SIZE)
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for m_idx, (name, before, after, spec) in enumerate(mutants):
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_syms, _ = compile_batch(mutant_src)
            m_code = m_syms[spec.symbol]
            m_slot = INJECT_ADDR + m_idx * 0x100
            uc_mut.mem_write(m_slot, m_code)
            orig = run_entry(uc_mut, spec.addr, spec.target_addr, init_win)
            mut = run_entry(uc_mut, m_slot, spec.target_addr, init_win)
            controls.append({"name": name, "target": hex(spec.addr), "detected": orig != mut})

    passed_count = sum(1 for r in results if r["passed"])
    all_passed = (passed_count == len(specs)) and all(c["detected"] for c in controls)

    report = {
        "schema": 1,
        "batch": "tier1_battle_hud_reset",
        "src_file": SRC_FILE_KEY,
        "seed": seed,
        "random_cases_per_func": random_cases,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "total_functions": len(specs),
        "passed_functions": passed_count,
        "skipped_functions": 0,
        "total_orig_size_bytes": total_orig_bytes,
        "total_candidate_size_bytes": total_cand_bytes,
        "kind_counts": {
            "channel_reset_44b": sum(1 for s in specs if s.kind == "channel_reset"),
            "flag_clear_20b": sum(1 for s in specs if s.kind == "flag_clear"),
        },
        "passed": all_passed,
        "negative_controls": controls,
        "results": results,
        "limitations": [
            "All 125 functions are pure-leaf global RAM reset/clear routines with zero callees and no input parameters.",
            "Differential harness verifies a 48-byte window [target-16, target+32) around each global address to catch adjacent clobbers, partial writes, or wrong target addresses.",
            "Standalone experimental TU; not yet promoted into the canonical full build or runtime-verified in Azahar.",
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
        random_cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "batch": result["batch"],
                "passed": result["passed"],
                "total_functions": result["total_functions"],
                "passed_functions": result["passed_functions"],
                "skipped_functions": result["skipped_functions"],
                "total_orig_size_bytes": result["total_orig_size_bytes"],
                "total_candidate_size_bytes": result["total_candidate_size_bytes"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
