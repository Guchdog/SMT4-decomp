#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0019D62C..0x0019D650 (func_0019d62c)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.build_check import compile_tu_armv6k

SRC = ROOT / "experiments/semantic_equivalence/h18_0019d62c_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/batch-h18/h18-0019d62c-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0019D62C
FUNC_SIZE = 36
PTR_REF_ADDR = 0x00225074

CANDIDATE_ADDR = 0x00500000
END_ADDR = 0x001F0000
SP_INIT = 0x2000F000
LHS_ADDR = 0x20001000
RHS_ADDR = 0x20002000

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


def extract_symbol_bytes(obj: Path, symbol_name: str = "func_0019d62c") -> bytes:
    """Extract the compiled machine code for a symbol from an ELF32 object."""
    b = obj.read_bytes()
    shoff = struct.unpack_from("<I", b, 0x20)[0]
    ents, count, _ = struct.unpack_from("<HHH", b, 0x2E)
    sections = [struct.unpack_from("<10I", b, shoff + i * ents) for i in range(count)]
    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = b[strtab[4] : strtab[4] + strtab[5]]
    for i in range(symtab[5] // 16):
        off = symtab[4] + i * 16
        name, value, size, _info, _other, section_index = struct.unpack_from("<IIIBBH", b, off)
        end = str_data.find(b"\0", name)
        if str_data[name:end].decode(errors="replace") == symbol_name:
            section = sections[section_index]
            return b[section[4] + value : section[4] + value + size]
    raise RuntimeError(f"candidate symbol missing: {symbol_name}")


def compile_candidate(source: Path, output: Path) -> tuple[bytes, dict]:
    output.mkdir(parents=True, exist_ok=True)
    obj = output / "candidate.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    (output / "compile.log").write_text(result.stdout + "\n" + result.stderr, encoding="utf-8")
    if result.returncode != 0:
        raise RuntimeError(f"candidate compile failed ({result.returncode}): {result.stderr}")
    code = extract_symbol_bytes(obj)
    (output / "candidate.bin").write_bytes(code)
    return code, {
        "compiled_size": len(code),
        "slot_size": FUNC_SIZE,
        "fits_slot": len(code) <= FUNC_SIZE,
        "size_delta": len(code) - FUNC_SIZE,
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "code_sha256": hashlib.sha256(code).hexdigest(),
    }


def to_s32(val: int) -> int:
    val &= 0xFFFFFFFF
    return val - 0x100000000 if val & 0x80000000 else val


def to_s8(val: int) -> int:
    val &= 0xFF
    return val - 0x100 if val & 0x80 else val


def run_case(
    code_bytes: bytes,
    lhs_bytes: bytes,
    rhs_bytes: bytes,
    *,
    is_candidate: bool,
) -> dict:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00500000)
    uc.mem_map(0x20000000, 0x00010000)

    entry = CANDIDATE_ADDR if is_candidate else FUNC_ADDR
    uc.mem_write(entry, code_bytes)
    uc.mem_write(LHS_ADDR, lhs_bytes)
    uc.mem_write(RHS_ADDR, rhs_bytes)

    uc.reg_write(A.UC_ARM_REG_R0, LHS_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, RHS_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    uc.reg_write(A.UC_ARM_REG_R12, 0x12121212)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    for reg, sentinel in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, sentinel)

    last_pc = [entry]
    uc.hook_add(unicorn.UC_HOOK_CODE, lambda u, a, s, d: last_pc.__setitem__(0, a))

    try:
        uc.emu_start(entry, END_ADDR, count=1000)
    except unicorn.UcError as exc:
        raise RuntimeError(
            f"Unicorn error (is_candidate={is_candidate}, lhs={lhs_bytes.hex()}, rhs={rhs_bytes.hex()}): "
            f"{exc} at {last_pc[0]:#x}"
        ) from exc

    if uc.reg_read(A.UC_ARM_REG_PC) != END_ADDR:
        raise RuntimeError(f"did not return to END_ADDR; last PC={last_pc[0]:#x}")

    r0_raw = uc.reg_read(A.UC_ARM_REG_R0)
    lhs_after = bytes(uc.mem_read(LHS_ADDR, len(lhs_bytes)))
    rhs_after = bytes(uc.mem_read(RHS_ADDR, len(rhs_bytes)))

    return {
        "r0_raw": r0_raw,
        "r0_s32": to_s32(r0_raw),
        "sp_restored": uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT,
        "callee_saved_restored": [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS,
        "inputs_unmodified": (lhs_after == lhs_bytes) and (rhs_after == rhs_bytes),
    }


def reference_model(lhs: bytes, rhs: bytes) -> int:
    diff1 = to_s8(rhs[1]) - to_s8(lhs[1])
    if diff1 != 0:
        return diff1
    return to_s8(rhs[2]) - to_s8(lhs[2])


def build_test_cases() -> list[tuple[str, bytes, bytes]]:
    cases: list[tuple[str, bytes, bytes]] = []

    # Primary key [1] ordering (<, ==, >) with distinct [2] and sentinel [0], [3]
    vals = [-128, -127, -1, 0, 1, 126, 127]
    for a1 in vals:
        for b1 in vals:
            lhs = bytes([0xAA, a1 & 0xFF, 0x11, 0x55])
            rhs = bytes([0x33, b1 & 0xFF, 0xEE, 0x77])
            rel = "lt" if a1 < b1 else ("gt" if a1 > b1 else "eq")
            cases.append((f"k1_{rel}_{a1}_{b1}", lhs, rhs))

    # Tie-breaker key [2] ordering (<, ==, >) when [1] is equal
    for k1 in (-128, -1, 0, 1, 127):
        for a2 in vals:
            for b2 in vals:
                lhs = bytes([0x01, k1 & 0xFF, a2 & 0xFF, 0xFE])
                rhs = bytes([0xFF, k1 & 0xFF, b2 & 0xFF, 0x02])
                rel = "lt" if a2 < b2 else ("gt" if a2 > b2 else "eq")
                cases.append((f"k2_{rel}_k1_{k1}_{a2}_{b2}", lhs, rhs))

    # Signed vs unsigned boundary pairs (0x80 == -128 vs 0x7F == 127, 0xFF == -1 vs 0x00 == 0)
    boundary_pairs = [
        ("boundary_min_max_k1", bytes([0, 0x80, 0, 0]), bytes([0, 0x7F, 0, 0])),
        ("boundary_max_min_k1", bytes([0, 0x7F, 0, 0]), bytes([0, 0x80, 0, 0])),
        ("boundary_neg1_0_k1", bytes([0, 0xFF, 0, 0]), bytes([0, 0x00, 0, 0])),
        ("boundary_min_max_k2", bytes([0, 0x00, 0x80, 0]), bytes([0, 0x00, 0x7F, 0])),
        ("boundary_max_min_k2", bytes([0, 0x00, 0x7F, 0]), bytes([0, 0x00, 0x80, 0])),
        ("ignore_bytes_0_and_3", bytes([0x00, 0x10, 0x20, 0x00]), bytes([0xFF, 0x10, 0x20, 0xFF])),
    ]
    cases.extend(boundary_pairs)
    return cases


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for 0x0019D62C..0x0019D650 (func_0019d62c)."
    )
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential artifacts and report (fails if it already exists unless --overwrite is passed).",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow writing into an existing output directory.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    output = args.output_dir
    if output.exists() and not args.overwrite:
        raise SystemExit(f"error: output directory already exists: {output}")

    raw_bin = BIN.read_bytes()
    func_off = FUNC_ADDR - CODE_BASE
    original_func = raw_bin[func_off : func_off + FUNC_SIZE]
    ptr_ref = struct.unpack_from("<I", raw_bin, PTR_REF_ADDR - CODE_BASE)[0]

    candidate_code, candidate_meta = compile_candidate(SRC, output)
    failures: list[dict] = []

    if ptr_ref != FUNC_ADDR:
        failures.append({
            "kind": "pinned_ptr_mismatch",
            "expected": hex(FUNC_ADDR),
            "actual": hex(ptr_ref),
        })
    if not candidate_meta["fits_slot"]:
        failures.append({
            "kind": "size_budget_exceeded",
            "compiled_size": candidate_meta["compiled_size"],
            "slot_size": FUNC_SIZE,
        })

    cases_report: list[dict] = []
    for name, lhs, rhs in build_test_cases():
        expected = reference_model(lhs, rhs)
        orig_res = run_case(original_func, lhs, rhs, is_candidate=False)
        cand_res = run_case(candidate_code, lhs, rhs, is_candidate=True)
        abi_ok = (
            orig_res["sp_restored"]
            and orig_res["callee_saved_restored"]
            and orig_res["inputs_unmodified"]
            and cand_res["sp_restored"]
            and cand_res["callee_saved_restored"]
            and cand_res["inputs_unmodified"]
        )
        ok = (
            orig_res["r0_s32"] == expected
            and cand_res["r0_s32"] == expected
            and orig_res["r0_raw"] == cand_res["r0_raw"]
            and abi_ok
        )
        row = {
            "name": name,
            "lhs_hex": lhs.hex(),
            "rhs_hex": rhs.hex(),
            "expected_s32": expected,
            "original_s32": orig_res["r0_s32"],
            "candidate_s32": cand_res["r0_s32"],
            "abi_ok": abi_ok,
            "pass": ok,
        }
        cases_report.append(row)
        if not ok:
            failures.append({"kind": "differential_mismatch", **row})

    # Compiled mutant negative controls
    source_text = SRC.read_text(encoding="utf-8")
    mutant_specs = {
        "swapped_operands_k1": {
            "needle": "static_cast<s32>(rhs[1]) - static_cast<s32>(lhs[1])",
            "replacement": "static_cast<s32>(lhs[1]) - static_cast<s32>(rhs[1])",
            "lhs": bytes([0, 1, 0, 0]),
            "rhs": bytes([0, 5, 0, 0]),
        },
        "unsigned_u8_cast": {
            "needle": "static_cast<const s8*>",
            "replacement": "static_cast<const u8*>",
            "lhs": bytes([0, 0xFF, 0, 0]),
            "rhs": bytes([0, 0x01, 0, 0]),
        },
        "missing_tiebreaker": {
            "needle": "return static_cast<s32>(rhs[2]) - static_cast<s32>(lhs[2]);",
            "replacement": "return 0;",
            "lhs": bytes([0, 10, 1, 0]),
            "rhs": bytes([0, 10, 5, 0]),
        },
        "wrong_byte_offsets": {
            "needle": "rhs[1]) - static_cast<s32>(lhs[1]",
            "replacement": "rhs[0]) - static_cast<s32>(lhs[0]",
            "lhs": bytes([1, 5, 0, 0]),
            "rhs": bytes([9, 5, 0, 0]),
        },
    }

    negative_controls: dict[str, dict] = {}
    mutant_dir = output / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    for m_name, spec in mutant_specs.items():
        if spec["needle"] not in source_text:
            raise RuntimeError(f"mutation anchor missing: {m_name}")
        m_src = mutant_dir / f"{m_name}.cpp"
        m_src.write_text(source_text.replace(spec["needle"], spec["replacement"]), encoding="utf-8")
        m_code, m_meta = compile_candidate(m_src, mutant_dir / m_name)
        orig_res = run_case(original_func, spec["lhs"], spec["rhs"], is_candidate=False)
        mut_res = run_case(m_code, spec["lhs"], spec["rhs"], is_candidate=True)
        detected = mut_res["r0_s32"] != orig_res["r0_s32"]
        negative_controls[m_name] = {
            "detected": detected,
            "original_s32": orig_res["r0_s32"],
            "mutant_s32": mut_res["r0_s32"],
            "compiled_size": m_meta["compiled_size"],
        }
        if not detected:
            failures.append({"kind": "negative_control_undetected", "mutant": m_name, **negative_controls[m_name]})

    report = {
        "candidate_source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
        "original_code_sha256": hashlib.sha256(raw_bin).hexdigest(),
        "original_function_sha256": hashlib.sha256(original_func).hexdigest(),
        "pinned_ptr_00225074": hex(ptr_ref),
        "candidate_meta": candidate_meta,
        "case_count": len(cases_report),
        "negative_controls": negative_controls,
        "failures": failures,
        "cases": cases_report,
    }
    report_path = output / "differential.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(
        json.dumps(
            {
                "compiled_size": candidate_meta["compiled_size"],
                "slot_size": candidate_meta["slot_size"],
                "fits_slot": candidate_meta["fits_slot"],
                "case_count": len(cases_report),
                "negative_controls_detected": {k: v["detected"] for k, v in negative_controls.items()},
                "failures": len(failures),
                "report": str(report_path),
            }
        )
    )
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
