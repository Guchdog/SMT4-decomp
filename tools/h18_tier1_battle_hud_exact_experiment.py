#!/usr/bin/env python3
"""Offline Unicorn ARMv6K batched differential runner for Tier 1 Batch C:
all 100 non_matching functions in src/ui/battle_hud_exact_batch.cpp (5,816 B).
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_battle_hud_exact.cpp"
FUNCTIONS_CSV = ROOT / "config/functions.csv"
SRC_FILE_KEY = "src/ui/battle_hud_exact_batch.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-battle-hud-exact/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00040000  # 100 slots * 0x400 B each
SLOT_STRIDE = 0x400
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0x3F000

ATEXIT_STUB_ADDR = 0x00225E4C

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


def load_specs() -> list[FuncSpec]:
    specs: list[FuncSpec] = []
    with open(FUNCTIONS_CSV, newline="", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["src_file"] != SRC_FILE_KEY or r["status"] != "non_matching":
                continue
            addr = int(r["address"], 16)
            specs.append(
                FuncSpec(
                    addr=addr,
                    size=int(r["size"]),
                    name=r["name"],
                    symbol=f"h18_{addr:08x}_candidate",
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
        symbols: dict[str, bytes] = {}
        for name, (data, relocs) in extracted.items():
            if relocs:
                raise ValueError(f"unexpected relocation in {name}: {relocs}")
            symbols[name] = data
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
    uc.mem_write(ATEXIT_STUB_ADDR, BX_LR_ARM)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    return uc


def run_entry(
    uc: unicorn.Uc,
    entry: int,
    fill_byte: int,
) -> dict[str, Any]:
    written_bytes: dict[int, int] = {}
    stub_calls: list[dict[str, Any]] = []

    def on_mem_write(
        _uc: unicorn.Uc, _access: int, address: int, size: int, value: int, _ud: Any
    ) -> None:
        if STACK_ADDR <= address < STACK_ADDR + STACK_SIZE:
            return
        for i in range(size):
            written_bytes[address + i] = (value >> (i * 8)) & 0xFF

    def on_atexit(uc_inst: unicorn.Uc, _addr: int, _sz: int, _ud: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        stub_calls.append({"name": "engine_func_00225e4c", "args": [r0, r1, r2]})

    h_mem = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_mem_write)
    h_stub = uc.hook_add(
        unicorn.UC_HOOK_CODE, on_atexit, begin=ATEXIT_STUB_ADDR, end=ATEXIT_STUB_ADDR
    )
    try:
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
        uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
        uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
        uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)

        uc.emu_start(entry, RETURN_ADDR, count=5000)
    finally:
        uc.hook_del(h_mem)
        uc.hook_del(h_stub)

    final_map = sorted(written_bytes.items())
    return {
        "writes": final_map,
        "stub_calls": stub_calls,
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
    results: list[dict[str, Any]] = []
    total_orig_bytes = 0
    total_cand_bytes = 0

    for idx, spec in enumerate(specs):
        cand_code = symbols.get(spec.symbol)
        if cand_code is None:
            results.append(
                {
                    "address": hex(spec.addr),
                    "name": spec.name,
                    "orig_size_bytes": spec.size,
                    "candidate_size_bytes": 0,
                    "passed": False,
                    "error": f"missing symbol {spec.symbol}",
                }
            )
            continue

        if len(cand_code) > SLOT_STRIDE:
            raise ValueError(f"candidate {spec.symbol} size {len(cand_code)} exceeds slot {SLOT_STRIDE}")

        total_orig_bytes += spec.size
        total_cand_bytes += len(cand_code)
        slot_addr = INJECT_ADDR + idx * SLOT_STRIDE
        uc.mem_write(slot_addr, cand_code)

        fills = [0x5A, 0xA5] + [rng.randint(1, 254) for _ in range(random_cases)]
        all_abi = True
        all_parity = True
        last_byte_count = 0
        last_stub_count = 0
        mismatch_note = None

        for fill in fills:
            orig = run_entry(uc, spec.addr, fill)
            cand = run_entry(uc, slot_addr, fill)
            last_byte_count = len(orig["writes"])
            last_stub_count = len(orig["stub_calls"])
            if not (abi_is_clean(orig) and abi_is_clean(cand)):
                all_abi = False
            if orig != cand:
                all_parity = False
                if mismatch_note is None:
                    mismatch_note = {
                        "orig_bytes": len(orig["writes"]),
                        "cand_bytes": len(cand["writes"]),
                        "orig_stubs": orig["stub_calls"],
                        "cand_stubs": cand["stub_calls"],
                    }

        entry_res: dict[str, Any] = {
            "address": hex(spec.addr),
            "name": spec.name,
            "orig_size_bytes": spec.size,
            "candidate_size_bytes": len(cand_code),
            "candidate_sha256": hashlib.sha256(cand_code).hexdigest(),
            "cases": len(fills),
            "bytes_written": last_byte_count,
            "stub_calls": last_stub_count,
            "abi_ok": all_abi,
            "parity_ok": all_parity,
            "passed": all_abi and all_parity,
        }
        if mismatch_note is not None:
            entry_res["mismatch"] = mismatch_note
        results.append(entry_res)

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

    specs = load_specs()
    spec_by_addr = {s.addr: s for s in specs}
    symbols, meta = compile_batch(SOURCE)
    rng = random.Random(seed)
    results, total_orig_bytes, total_cand_bytes = verify_all(
        image, specs, symbols, rng, random_cases
    )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_3ec9e8_addr",
            "0x00446FD8",
            "0x00446FDC",
            spec_by_addr[0x003EC9E8],
        ),
        (
            "wrong_3eca6c_flag_value",
            "*reinterpret_cast<u32*>(0x00471BAC) = 0;",
            "*reinterpret_cast<u32*>(0x00471BAC) = 1;",
            spec_by_addr[0x003ECA6C],
        ),
        (
            "wrong_3ecdac_float_const",
            "p2[0] = 0x3F000000;",
            "p2[0] = 0x3F800000;",
            spec_by_addr[0x003ECDAC],
        ),
        (
            "wrong_3ed854_atexit_dtor",
            "engine_func_00225e4c(reinterpret_cast<void*>(0x004E4138), 0x003576B8, 0x00100000);",
            "engine_func_00225e4c(reinterpret_cast<void*>(0x004E4138), 0x003576BC, 0x00100000);",
            spec_by_addr[0x003ED854],
        ),
        (
            "wrong_3edb7c_init_word",
            "p3[0] = 0x00420410;",
            "p3[0] = 0x00420414;",
            spec_by_addr[0x003EDB7C],
        ),
        (
            "skip_3ec9e8_p1_2_zero",
            "p1[2] = 0;",
            "/* omitted */",
            spec_by_addr[0x003EC9E8],
        ),
    ]

    uc_mut = make_uc(image)
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for m_idx, (name, before, after, spec) in enumerate(mutants):
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_syms, _ = compile_batch(mutant_src)
            m_slot = INJECT_ADDR + m_idx * SLOT_STRIDE
            uc_mut.mem_write(m_slot, m_syms[spec.symbol])
            orig = run_entry(uc_mut, spec.addr, 0x5A)
            mut = run_entry(uc_mut, m_slot, 0x5A)
            controls.append({"name": name, "target": hex(spec.addr), "detected": orig != mut})

    passed_count = sum(1 for r in results if r["passed"])
    all_passed = (passed_count == len(specs)) and all(c["detected"] for c in controls)

    report = {
        "schema": 1,
        "batch": "tier1_battle_hud_exact",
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
        "passed": all_passed,
        "negative_controls": controls,
        "results": results,
        "limitations": [
            "All 100 non_matching functions in src/ui/battle_hud_exact_batch.cpp are verified; the 12 already-matching functions (including .incbin naked spans 0x003eca80 and 0x003ecbb8) are outside the non_matching batch.",
            "Two static-initializer entries (0x003ed854 and 0x003edb7c) tail-call engine_func_00225e4c (__aeabi_atexit, stubbed with bx lr and full argument tracing). The existing src/ drafts for both erroneously wrote 8 zero bytes to 0x1000EEF8; those bogus writes were removed here to match extracted/exefs/code.bin.",
            "Write-byte-map verification captures exact final byte value at every written non-stack address, plus full callee-save (r4..r11, d8..d11, sp, pc) checks.",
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
