#!/usr/bin/env python3
"""Offline Unicorn ARMv6K batched differential runner for Tier 1 Batch G:
src/engine/leaf_batch30_b.cpp (100 non_matching functions, 11,052 B).

Reuses tools/h18_batch_support.py for single-TU ELF compilation, R_ARM_*
relocation resolution against exact code.bin stub VAs, and pinned image loading.
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
import random
import re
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

from tools.h18_batch_support import (
    BX_LR_ARM,
    CALLEE_REGS,
    CALLEE_SENTINELS,
    CODE_BASE,
    DATA_ADDR,
    DATA_SIZE,
    DEFAULT_IMAGE,
    INJECT_ADDR,
    INJECT_SIZE,
    MIN_CODE_MAP_END,
    PINNED_CODE_SHA256,
    RODATA_ADDR,
    RODATA_SIZE,
    RETURN_ADDR,
    SHARED_CALLEE_STUBS,
    SP_INIT,
    STACK_ADDR,
    STACK_SIZE,
    VFP_CALLEE_REGS,
    VFP_CALLEE_SENTINELS,
    CompiledBatch,
    compile_batch_tu,
    load_pinned_image,
)

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_leaf_batch30_b.cpp"
FUNCTIONS_CSV = ROOT / "config/functions.csv"
SRC_FILE_KEY = "src/engine/leaf_batch30_b.cpp"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-leaf-batch30-b/run-001"

NAMED_STUBS: dict[str, int] = {
    "Tbb_GetRowCount": 0x002C0E4C,
    "Tbb_GetPayloadData": 0x002C0E9C,
    "Tbb_GetGlobalSubTable": 0x002C0EC4,
}

STUB_RET_PTR = DATA_ADDR + 0x4000
ARG_PTR = DATA_ADDR + 0x8000
OUT_PTR = DATA_ADDR + 0xC000


@dataclass(frozen=True)
class FuncSpec:
    addr: int
    size: int
    name: str


def load_specs() -> list[FuncSpec]:
    specs: list[FuncSpec] = []
    with open(FUNCTIONS_CSV, newline="", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["src_file"] != SRC_FILE_KEY or r["status"] != "non_matching":
                continue
            specs.append(FuncSpec(int(r["address"], 16), int(r["size"]), r["name"]))
    return specs


def discover_stubs(source_text: str) -> dict[str, int]:
    stub_map: dict[str, int] = dict(NAMED_STUBS)
    for m in re.finditer(r'extern "C"\s+[^;]*\b([A-Za-z_][A-Za-z0-9_]*)\s*\([^)]*\)\s*;', source_text):
        sym = m.group(1)
        if sym in stub_map:
            continue
        hm = re.search(r"([0-9a-fA-F]{8})$", sym)
        if hm:
            stub_map[sym] = int(hm.group(1), 16)
    return stub_map


def _detect_thumb_stubs(stub_addrs: set[int]) -> set[int]:
    # Known Thumb entry points if any appear; check functions.csv/code.bin conservatively.
    return set()


def _seed_data_pattern(size: int, seed: int) -> bytes:
    buf = bytearray(size)
    # Fill with repeatable pointer-safe values (0x20004000) so dereferenced pointers
    # stay mapped inside DATA_ADDR..DATA_ADDR+DATA_SIZE on initial passes.
    for off in range(0, size, 4):
        struct.pack_into("<I", buf, off, (STUB_RET_PTR + ((off + seed * 16) & 0x7FC)))
    return bytes(buf)


def execute_func(
    image: bytes,
    batch: CompiledBatch,
    entry: int,
    stub_addrs: tuple[int, ...],
    r0: int,
    r1: int,
    r2: int,
    r3: int,
    stub_ret: int,
    data_seed: bytes,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(batch.text_addr, batch.text_bytes)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if batch.rodata_bytes:
        uc.mem_write(batch.rodata_addr, batch.rodata_bytes)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_write(DATA_ADDR, data_seed)

    # Seed global pointer range 0x00430000..0x004F0000? Keep original code.bin bytes intact
    # so functions using static tables see exact ground truth.

    for addr in stub_addrs:
        if CODE_BASE <= addr < CODE_BASE + code_size:
            uc.mem_write(addr, BX_LR_ARM)

    written: dict[int, int] = {}
    trace: list[tuple[int, int, int, int, int]] = []

    def on_mem_write(
        _uc: unicorn.Uc, _access: int, address: int, size: int, value: int, _ud: Any
    ) -> None:
        if STACK_ADDR <= address < STACK_ADDR + STACK_SIZE:
            return
        for i in range(size):
            written[address + i] = (value >> (i * 8)) & 0xFF

    stub_set = set(stub_addrs)

    def on_stub(uc_inst: unicorn.Uc, address: int, _size: int, _ud: Any) -> None:
        if address not in stub_set:
            return
        a0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        a1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        a2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        a3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        trace.append((address, a0, a1, a2, a3))
        uc_inst.reg_write(A.UC_ARM_REG_R0, stub_ret & 0xFFFFFFFF)

    h_mem = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_mem_write)
    for addr in stub_addrs:
        if CODE_BASE <= addr < CODE_BASE + code_size:
            uc.hook_add(unicorn.UC_HOOK_CODE, on_stub, begin=addr, end=addr)

    try:
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
        uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
        uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
        uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
        uc.reg_write(A.UC_ARM_REG_R0, r0 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R1, r1 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R2, r2 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R3, r3 & 0xFFFFFFFF)
        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)

        uc.emu_start(entry, RETURN_ADDR, count=100000)
    finally:
        uc.hook_del(h_mem)

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF,
        "writes": sorted(written.items()),
        "trace": trace,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d11": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
    }


def abi_is_clean(state: dict[str, Any]) -> bool:
    return (
        state["r4_r11"] == list(CALLEE_SENTINELS)
        and state["d8_d11"] == list(VFP_CALLEE_SENTINELS)
        and state["sp"] == SP_INIT
        and state["pc"] == RETURN_ADDR
    )


def verify_func(
    image: bytes,
    batch: CompiledBatch,
    spec: FuncSpec,
    stub_addrs: tuple[int, ...],
    rng: random.Random,
    extra_cases: int,
) -> dict[str, Any]:
    if spec.name not in batch.functions:
        return {
            "address": hex(spec.addr),
            "name": spec.name,
            "orig_size_bytes": spec.size,
            "candidate_size_bytes": 0,
            "status": "deferred",
            "reason": "symbol_missing",
        }

    cand_entry = batch.entry_addr(spec.name)
    cand_size = batch.func_size(spec.name)
    cases = [
        (ARG_PTR, OUT_PTR, 0, 0, STUB_RET_PTR, _seed_data_pattern(DATA_SIZE, 1)),
        (ARG_PTR, OUT_PTR, 1, 2, STUB_RET_PTR, _seed_data_pattern(DATA_SIZE, 2)),
    ]
    for i in range(extra_cases):
        cases.append(
            (
                ARG_PTR + rng.randint(0, 8) * 0x100,
                OUT_PTR + rng.randint(0, 8) * 0x100,
                rng.randint(0, 4),
                rng.randint(0, 4),
                STUB_RET_PTR if rng.random() < 0.7 else 0,
                _seed_data_pattern(DATA_SIZE, 10 + i),
            )
        )

    for c_idx, (r0, r1, r2, r3, sret, dseed) in enumerate(cases):
        try:
            orig = execute_func(image, batch, spec.addr, stub_addrs, r0, r1, r2, r3, sret, dseed)
        except unicorn.UcError as exc:
            return {
                "address": hex(spec.addr),
                "name": spec.name,
                "orig_size_bytes": spec.size,
                "candidate_size_bytes": cand_size,
                "status": "deferred",
                "reason": f"orig_emu_error:{exc}",
                "case_index": c_idx,
            }
        try:
            cand = execute_func(image, batch, cand_entry, stub_addrs, r0, r1, r2, r3, sret, dseed)
        except unicorn.UcError as exc:
            return {
                "address": hex(spec.addr),
                "name": spec.name,
                "orig_size_bytes": spec.size,
                "candidate_size_bytes": cand_size,
                "status": "deferred",
                "reason": f"cand_emu_error:{exc}",
                "case_index": c_idx,
            }

        if not (abi_is_clean(orig) and abi_is_clean(cand)):
            return {
                "address": hex(spec.addr),
                "name": spec.name,
                "orig_size_bytes": spec.size,
                "candidate_size_bytes": cand_size,
                "status": "deferred",
                "reason": "abi_mismatch",
                "case_index": c_idx,
            }

        if orig["writes"] != cand["writes"] or orig["trace"] != cand["trace"]:
            return {
                "address": hex(spec.addr),
                "name": spec.name,
                "orig_size_bytes": spec.size,
                "candidate_size_bytes": cand_size,
                "status": "deferred",
                "reason": "semantic_diff_under_generic_stubs",
                "case_index": c_idx,
                "orig_writes": len(orig["writes"]),
                "cand_writes": len(cand["writes"]),
                "orig_calls": len(orig["trace"]),
                "cand_calls": len(cand["trace"]),
            }

    return {
        "address": hex(spec.addr),
        "name": spec.name,
        "orig_size_bytes": spec.size,
        "candidate_size_bytes": cand_size,
        "candidate_sha256": batch.func_sha256(spec.name),
        "cases": len(cases),
        "abi_ok": True,
        "parity_ok": True,
        "status": "passed",
    }


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    extra_cases: int = 1,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"Output already exists (use --overwrite): {report_path}")
    output.mkdir(parents=True, exist_ok=True)

    image = load_pinned_image(image_path)
    if hashlib.sha256(image).hexdigest() != PINNED_CODE_SHA256:
        raise ValueError("pinned image SHA-256 mismatch")

    source_text = SOURCE.read_text(encoding="utf-8")
    specs = load_specs()
    stub_map = discover_stubs(source_text)
    stub_addrs = tuple(sorted(set(stub_map.values()) | set(SHARED_CALLEE_STUBS.keys())))
    batch = compile_batch_tu(SOURCE, stub_symbols=stub_map)

    rng = random.Random(seed)
    results = [verify_func(image, batch, s, stub_addrs, rng, extra_cases) for s in specs]
    passed = [r for r in results if r["status"] == "passed"]
    deferred = [r for r in results if r["status"] != "passed"]
    passed_names = {r["name"] for r in passed}
    spec_by_name = {s.name: s for s in specs}

    # Build 5 executable negative controls strictly against verified passing functions.
    candidate_mutants = [
        ("wrong_ui227c48_count", "for (s32 i = 0; i < 109; ++i)", "for (s32 i = 0; i < 108; ++i)", "ui_func_00227c48"),
        ("wrong_ui227c48_stride", "u8* slot = dst + 0x900 + i * 10;", "u8* slot = dst + 0x900 + i * 12;", "ui_func_00227c48"),
        ("wrong_ui227c48_base_off", "u8* slot = dst + 0x900 + i * 10;", "u8* slot = dst + 0x904 + i * 10;", "ui_func_00227c48"),
        ("wrong_camp23ec74_arg0", "void* res1 = camp_func_002c0ec4(2, 2);", "void* res1 = camp_func_002c0ec4(3, 2);", "camp_func_0023ec74"),
        ("invert_ui228338_guard", "if (battle_func_002934d4(ui_ctx) != 0)", "if (battle_func_002934d4(ui_ctx) == 0)", "ui_func_00228338"),
    ]

    dseed = _seed_data_pattern(DATA_SIZE, 1)
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, fn_name in candidate_mutants:
            if fn_name not in passed_names or before not in source_text:
                continue
            spec = spec_by_name[fn_name]
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_batch = compile_batch_tu(mutant_src, stub_symbols=stub_map)
            orig = execute_func(image, batch, spec.addr, stub_addrs, ARG_PTR, OUT_PTR, 0, 0, STUB_RET_PTR, dseed)
            mut = execute_func(image, m_batch, m_batch.entry_addr(spec.name), stub_addrs, ARG_PTR, OUT_PTR, 0, 0, STUB_RET_PTR, dseed)
            detected = (orig["writes"] != mut["writes"] or orig["trace"] != mut["trace"])
            controls.append({"name": name, "target": hex(spec.addr), "detected": detected})

    deferred_reasons: dict[str, int] = {}
    for r in deferred:
        key = r["reason"].split(":", 1)[0]
        deferred_reasons[key] = deferred_reasons.get(key, 0) + 1

    all_ok = len(passed) > 0 and len(controls) > 0 and all(c["detected"] for c in controls)
    report = {
        "schema": 1,
        "batch": "tier1_leaf_batch30_b",
        "src_file": SRC_FILE_KEY,
        "seed": seed,
        "extra_cases_per_func": extra_cases,
        "reference_sha256": PINNED_CODE_SHA256,
        "source_sha256": batch.source_sha256,
        "object_sha256": batch.object_sha256,
        "compiled_symbol_count": len(batch.functions),
        "stub_count": len(stub_addrs),
        "total_functions": len(specs),
        "passed_functions": len(passed),
        "deferred_functions": len(deferred),
        "deferred_reasons": deferred_reasons,
        "total_orig_size_bytes_passed": sum(r["orig_size_bytes"] for r in passed),
        "total_candidate_size_bytes_passed": sum(r["candidate_size_bytes"] for r in passed),
        "total_orig_size_bytes_all": sum(s.size for s in specs),
        "passed": all_ok,
        "negative_controls": controls,
        "results": results,
        "limitations": [
            "All external callees are stubbed with bx lr returning a generic pointer STUB_RET_PTR (or 0 in randomized cases) with full argument tracing; functions requiring richer stub return models or mapped nested globals are explicitly deferred.",
            "Only functions with status=='passed' count as verified; deferred entries record exact reason.",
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
    parser.add_argument("--cases", type=int, default=1)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(
        args.image,
        args.output,
        seed=args.seed,
        extra_cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "batch": result["batch"],
                "passed": result["passed"],
                "total_functions": result["total_functions"],
                "passed_functions": result["passed_functions"],
                "deferred_functions": result["deferred_functions"],
                "deferred_reasons": result["deferred_reasons"],
                "total_orig_size_bytes_passed": result["total_orig_size_bytes_passed"],
                "total_candidate_size_bytes_passed": result["total_candidate_size_bytes_passed"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
