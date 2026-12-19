#!/usr/bin/env python3
"""Offline Unicorn ARMv6K batched differential runner for Tier 1 Batch E:
all 180 non_matching texture-conversion leaf functions across
src/engine/tex_conv_leaves_170.cpp (stride 0x400),
src/engine/tex_conv_leaves_177.cpp (stride 0x100), and
src/engine/tex_conv_leaves_17d.cpp (stride 0x200).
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_tex_conv_leaves.cpp"
FUNCTIONS_CSV = ROOT / "config/functions.csv"
SRC_FILES = (
    "src/engine/tex_conv_leaves_170.cpp",
    "src/engine/tex_conv_leaves_177.cpp",
    "src/engine/tex_conv_leaves_17d.cpp",
)
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-tex-conv-leaves/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00040000  # 180 slots * 0x400 B each
SLOT_STRIDE = 0x400
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0x3F000

SRC_ADDR = 0x20000000
SRC_SIZE = 0x00020000  # 128 KB read-only source buffer (with 16 KB pre-padding)
SRC_PTR = SRC_ADDR + 0x4000
DST_ADDR = 0x21000000
DST_SIZE = 0x00020000  # 128 KB destination buffer (with 16 KB pre-padding)
DST_PTR = DST_ADDR + 0x4000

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
    src_file: str
    symbol: str


def load_specs() -> list[FuncSpec]:
    specs: list[FuncSpec] = []
    with open(FUNCTIONS_CSV, newline="", encoding="utf-8") as f:
        for r in csv.DictReader(f):
            if r["src_file"] not in SRC_FILES or r["status"] != "non_matching":
                continue
            addr = int(r["address"], 16)
            specs.append(
                FuncSpec(
                    addr=addr,
                    size=int(r["size"]),
                    name=r["name"],
                    src_file=r["src_file"],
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
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_READ | unicorn.UC_PROT_EXEC)
    uc.mem_write(CODE_BASE, image)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(SRC_ADDR, SRC_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DST_ADDR, DST_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    return uc


def run_entry(
    uc: unicorn.Uc,
    entry: int,
    count: int,
    dst_init: bytes,
) -> dict[str, Any]:
    written: dict[int, int] = {}

    def on_mem_write(
        _uc: unicorn.Uc, _access: int, address: int, size: int, value: int, _ud: Any
    ) -> None:
        if STACK_ADDR <= address < STACK_ADDR + STACK_SIZE:
            return
        for i in range(size):
            written[address + i] = (value >> (i * 8)) & 0xFF

    uc.mem_write(DST_ADDR, dst_init)
    h_mem = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_mem_write)
    try:
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
        uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
        uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
        uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
        uc.reg_write(A.UC_ARM_REG_R0, SRC_PTR)
        uc.reg_write(A.UC_ARM_REG_R1, DST_PTR)
        uc.reg_write(A.UC_ARM_REG_R2, count & 0xFFFFFFFF)
        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)

        uc.emu_start(entry, RETURN_ADDR, count=200000)
    finally:
        uc.hook_del(h_mem)

    ordered = sorted(written.items())
    return {
        "write_count": len(ordered),
        "writes_sha256": hashlib.sha256(repr(ordered).encode("ascii")).hexdigest(),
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
    src_buf = rng.randbytes(SRC_SIZE)
    uc.mem_write(SRC_ADDR, src_buf)
    dst_init = bytes([0xCC] * DST_SIZE)

    counts_base = [2, 4]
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
                    "src_file": spec.src_file,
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

        counts = list(counts_base) + [rng.choice([6, 8, 10]) for _ in range(random_cases)]
        all_abi = True
        all_parity = True
        writes_on_last = 0

        for cnt in counts:
            orig = run_entry(uc, spec.addr, cnt, dst_init)
            cand = run_entry(uc, slot_addr, cnt, dst_init)
            writes_on_last = orig["write_count"]
            if not abi_is_clean(cand):
                all_abi = False
            if (
                orig["write_count"] != cand["write_count"]
                or orig["writes_sha256"] != cand["writes_sha256"]
                or orig["sp"] != SP_INIT
                or cand["sp"] != SP_INIT
                or orig["pc"] != RETURN_ADDR
                or cand["pc"] != RETURN_ADDR
            ):
                all_parity = False

        results.append(
            {
                "address": hex(spec.addr),
                "name": spec.name,
                "src_file": spec.src_file,
                "orig_size_bytes": spec.size,
                "candidate_size_bytes": len(cand_code),
                "candidate_sha256": hashlib.sha256(cand_code).hexdigest(),
                "cases": len(counts),
                "writes_on_last": writes_on_last,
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
    random_cases: int = 1,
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

    s_170 = spec_by_addr[0x00170E3C]
    s_177 = spec_by_addr[0x0017743C]
    s_17d = spec_by_addr[0x0017DA3C]
    s_zero = spec_by_addr[0x00170E20]
    source_text = SOURCE.read_text(encoding="utf-8")

    mutants = [
        (
            "wrong_170_stride_200",
            "TexConv_00170e3c<0x400>(src, dst, count);",
            "TexConv_00170e3c<0x200>(src, dst, count);",
            s_170,
            2,
        ),
        (
            "wrong_177_stride_200",
            "TexConv_00170e3c<0x100>(src, dst, count);",
            "TexConv_00170e3c<0x200>(src, dst, count);",
            s_177,
            2,
        ),
        (
            "wrong_17d_stride_400",
            "TexConv_00170e3c<0x200>(src, dst, count);",
            "TexConv_00170e3c<0x400>(src, dst, count);",
            s_17d,
            2,
        ),
        (
            "wrong_stride_e20_200",
            "TexConv_00170e20<0x400>(src, dst, count);",
            "TexConv_00170e20<0x200>(src, dst, count);",
            s_zero,
            2,
        ),
        (
            "swap_template_170_ecc",
            "TexConv_00170ecc<0x400>(src, dst, count);",
            "TexConv_00170e20<0x400>(src, dst, count);",
            spec_by_addr[0x00170ECC],
            2,
        ),
        (
            "wrong_count_plus_two_170",
            "TexConv_00170f24<0x400>(src, dst, count);",
            "TexConv_00170f24<0x400>(src, dst, count + 2);",
            spec_by_addr[0x00170F24],
            2,
        ),
    ]

    uc_mut = make_uc(image)
    uc_mut.mem_write(SRC_ADDR, random.Random(seed + 1).randbytes(SRC_SIZE))
    dst_init = bytes([0xCC] * DST_SIZE)
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for m_idx, (name, before, after, spec, cnt) in enumerate(mutants):
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_syms, _ = compile_batch(mutant_src)
            m_slot = INJECT_ADDR + m_idx * SLOT_STRIDE
            uc_mut.mem_write(m_slot, m_syms[spec.symbol])
            orig = run_entry(uc_mut, spec.addr, cnt, dst_init)
            mut = run_entry(uc_mut, m_slot, cnt, dst_init)
            detected = (
                orig["write_count"] != mut["write_count"]
                or orig["writes_sha256"] != mut["writes_sha256"]
            )
            controls.append({"name": name, "target": hex(spec.addr), "detected": detected})

    passed_count = sum(1 for r in results if r["passed"])
    all_passed = (passed_count == len(specs)) and all(c["detected"] for c in controls)

    by_file = {}
    for sf in SRC_FILES:
        subset = [r for r in results if r["src_file"] == sf]
        by_file[sf] = {
            "total": len(subset),
            "passed": sum(1 for r in subset if r["passed"]),
        }

    report = {
        "schema": 1,
        "batch": "tier1_tex_conv_leaves",
        "src_files": list(SRC_FILES),
        "by_file": by_file,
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
            "All 180 functions are pure-leaf texture-conversion routines (0 callees, 0 relocations) reusing src/engine/tex_conv_templates.h across strides 0x400, 0x100, and 0x200.",
            "Original ARM loops use do-while (subs r2, r2, #1 or #2; bne) requiring positive even count >= 2 for step-2 routines, and use an internal calling convention that clobbers r4..r11 directly; the compiled C++ candidates preserve full AAPCS callee-saved r4..r11/d8..d11/sp.",
            "Differential harness tests count values {2, 4} plus randomized even counts in {6, 8, 10} over 128 KB source/destination buffers; null src/dst pointers and count==0/odd counts for step-2 routines are untested.",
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
