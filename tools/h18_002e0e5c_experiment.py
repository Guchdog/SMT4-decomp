#!/usr/bin/env python3
"""Focused offline Unicorn differential for the 0x002e0e5c adapter."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_002e0e5c_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/batch-h18-001/h18-002e0e5c-candidate/run-002"
FUNC = 0x002E0E5C
WRAPPER = 0x00241E74
END = 0x001F0000
HELPER = 0x002A9414
TABLE = 0x004E31A0
FALLBACK_SLOT = 0x00464C40
INPUT = 0x20001000
ALT = 0x20001100
OUT = 0x20001200
SP = 0x2000F000
CALLEE_REGS = [A.UC_ARM_REG_R4, A.UC_ARM_REG_R5, A.UC_ARM_REG_R6,
               A.UC_ARM_REG_R7, A.UC_ARM_REG_R8, A.UC_ARM_REG_R9,
               A.UC_ARM_REG_R10, A.UC_ARM_REG_R11]
CALLEE_SENTINELS = [0x44440004 + i * 0x01010101 for i in range(8)]


def extract(obj: Path) -> bytes:
    b = obj.read_bytes()
    shoff = struct.unpack_from("<I", b, 0x20)[0]
    ents, count, strings_index = struct.unpack_from("<HHH", b, 0x2E)
    sections = [struct.unpack_from("<10I", b, shoff + i * ents) for i in range(count)]
    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = b[strtab[4]:strtab[4] + strtab[5]]
    for i in range(symtab[5] // 16):
        off = symtab[4] + i * 16
        name, value, size, info, other, section_index = struct.unpack_from("<IIIBBH", b, off)
        end = str_data.find(b"\0", name)
        if str_data[name:end].decode(errors="replace") == "h18_002e0e5c_candidate":
            section = sections[section_index]
            return b[section[4] + value:section[4] + value + size]
    raise RuntimeError("candidate symbol missing")


def table_words(seed: int) -> list[int]:
    return [((seed * 0x9E3779B9 + i * 0x01020409) ^ (i << 19)) & 0xFFFFFFFF
            for i in range(256)]


def words(bits: int, table: list[int]) -> int:
    sign = ((bits >> 31) & 1) << 23
    if bits & 0x7FFFFFFF == 0:
        return sign
    index = (((bits << 1) & 0xFFFFFFFF) >> 24) & 0xFF
    mantissa = (((bits << 9) & 0xFFFFFFFF) >> 16) & 0xFFFFFFFF
    return (table[index] | mantissa | sign) & 0xFFFFFFFF


def pack_expected(inp: list[int], fs: list[int], table: list[int]) -> list[int]:
    x = [words(v, table) for v in fs + inp]
    return [
        (x[0] | (x[1] << 24)) & 0xFFFFFFFF,
        ((x[2] << 16) | (x[1] >> 8)) & 0xFFFFFFFF,
        ((table[127] << 8) | (x[2] >> 16)) & 0xFFFFFFFF,
        (x[5] | (x[6] << 24)) & 0xFFFFFFFF,
        ((x[7] << 16) | (x[6] >> 8)) & 0xFFFFFFFF,
        ((x[8] << 8) | (x[7] >> 16)) & 0xFFFFFFFF,
        (x[3] | (x[4] << 24)) & 0xFFFFFFFF,
        x[4] >> 8,
    ]


def machine(code: bytes, table: list[int], data_in: list[int], alt_data: list[int],
            floats: list[int], start: int, fallback: int | None = None,
            candidate: bool = False, wrong_null_selector: bool = False) -> dict:
    u = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    u.mem_map(0x00100000, 0x00400000)
    u.mem_map(0x20000000, 0x00010000)
    if candidate:
        u.mem_write(0x00110000, code)
    else:
        raw = BIN.read_bytes()
        base = 0x00100000
        u.mem_write(FUNC, raw[FUNC - base:FUNC - base + 0x248])
        u.mem_write(WRAPPER, raw[WRAPPER - base:WRAPPER - base + 20])
    u.mem_write(TABLE, struct.pack("<256I", *table))
    u.mem_write(INPUT, struct.pack("<4I", *data_in))
    u.mem_write(ALT, struct.pack("<4I", *alt_data))
    u.mem_write(OUT, b"\0" * 32)
    if fallback is not None:
        u.mem_write(FALLBACK_SLOT, struct.pack("<I", fallback))
    if hasattr(A, "UC_ARM_REG_FPEXC"):
        u.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    u.reg_write(A.UC_ARM_REG_SP, SP)
    u.reg_write(A.UC_ARM_REG_LR, END)
    for reg, value in zip(CALLEE_REGS, CALLEE_SENTINELS):
        u.reg_write(reg, value)
    for reg, value in zip([A.UC_ARM_REG_S0, A.UC_ARM_REG_S1, A.UC_ARM_REG_S2,
                           A.UC_ARM_REG_S3, A.UC_ARM_REG_S4], floats):
        u.reg_write(reg, value)

    input_before = (bytes(u.mem_read(INPUT, 16)), bytes(u.mem_read(ALT, 16)))
    trace = []
    final = {}

    def hook(uc, address, size, data):
        if address == END:
            final.update({
                "continuation_reached": True,
                "pc_at_continuation": address,
                "sp": uc.reg_read(A.UC_ARM_REG_SP),
                "callee_saved": [uc.reg_read(reg) for reg in CALLEE_REGS],
                "lr_at_continuation": uc.reg_read(A.UC_ARM_REG_LR),
            })
            uc.emu_stop()
        elif address == HELPER:
            ptrs = [uc.reg_read(A.UC_ARM_REG_R0), uc.reg_read(A.UC_ARM_REG_R1),
                    uc.reg_read(A.UC_ARM_REG_R2)]
            trace.append([struct.unpack("<3I", uc.mem_read(ptrs[0], 12)),
                          struct.unpack("<3I", uc.mem_read(ptrs[1], 12)),
                          struct.unpack("<2I", uc.mem_read(ptrs[2], 8))])
            uc.reg_write(A.UC_ARM_REG_PC, uc.reg_read(A.UC_ARM_REG_LR))

    u.hook_add(unicorn.UC_HOOK_CODE, hook)
    if candidate:
        selected = INPUT if (start != 0 or wrong_null_selector) else ALT
        u.reg_write(A.UC_ARM_REG_R0, selected)
        u.reg_write(A.UC_ARM_REG_R1, TABLE)
        u.reg_write(A.UC_ARM_REG_R2, OUT)
        entry = 0x00110000
        max_count = 10000
    else:
        u.reg_write(A.UC_ARM_REG_R0, start)
        entry = WRAPPER
        max_count = 20000
    last = [0]
    u.hook_add(unicorn.UC_HOOK_CODE, lambda uc, address, size, data: last.__setitem__(0, address))
    try:
        # Unicorn treats `until` as exclusive; let it execute the END hook.
        u.emu_start(entry, END + 4, count=max_count)
    except unicorn.UcError as exc:
        raise RuntimeError(f"Unicorn {exc} at {last[0]:#x}") from exc
    if not final.get("continuation_reached"):
        raise RuntimeError(f"continuation {END:#x} not reached; last PC={last[0]:#x}")
    input_after = (bytes(u.mem_read(INPUT, 16)), bytes(u.mem_read(ALT, 16)))
    final["input_immutable"] = input_after == input_before
    final["inputs_before"] = [x.hex() for x in input_before]
    final["inputs_after"] = [x.hex() for x in input_after]
    final["sp_restored"] = final["sp"] == SP
    final["callee_saved_restored"] = final["callee_saved"] == CALLEE_SENTINELS
    return {"trace": trace,
            "output": list(struct.unpack("<8I", u.mem_read(OUT, 32))) if candidate else None,
            "state": final}


def staged_candidate(code: bytes, input_words: list[int], table: list[int]) -> list[int]:
    result = machine(code, table, input_words, input_words, [0x3F800000] * 5,
                     INPUT, candidate=True)
    return result["output"]


def compile_code(source: Path, output: Path) -> tuple[bytes, dict]:
    output.mkdir(parents=True, exist_ok=True)
    obj = output / "candidate.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    (output / "compile.log").write_text(result.stdout + "\n" + result.stderr, encoding="utf-8")
    if result.returncode:
        raise RuntimeError(f"candidate compile failed ({result.returncode}): {result.stderr}")
    code = extract(obj)
    (output / "candidate.bin").write_bytes(code)
    return code, {"object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
                  "code_sha256": hashlib.sha256(code).hexdigest()}


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Focused offline Unicorn differential for the 0x002e0e5c adapter."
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
    output.mkdir(parents=True, exist_ok=True)
    raw = BIN.read_bytes()
    base = 0x00100000
    original_func = raw[FUNC - base:FUNC - base + 0x248]
    wrapper_code = raw[WRAPPER - base:WRAPPER - base + 20]
    code, candidate_hashes = compile_code(SRC, output / "compile-production")
    cases, failures, wrapper_cases = [], [], []
    seeds = [0x13, 0xA7]
    specials = [0, 0x80000000, 1, 0x80000001, 0x007FFFFF, 0x00800000,
                0x3F000000, 0x3F800000, 0x7F000000, 0x7F800000,
                0xFF800000, 0x7FC12345, 0xFF812345]
    vectors = [([0x3F800000, 0x80000000, 0x7FC12345, 0xFF800000],
                [specials[(i + j) % len(specials)] for i in range(5)])
               for j in range(len(specials))]
    vectors += [([0x3F000000, 0xBF800000, 0x7F800000, 0x7F812345],
                 [0x7F000000, 0x7F800000, 0xFF800000, 0x00800000, 1]),
                ([0, 0x80000000, 0x7FFFFFFF, 0xFFFFFFFF],
                 [0, 0x80000000, 0x7FC00001, 0xFFC00002, 0x3F800000])]

    for seed in seeds:
        table = table_words(seed)
        for case_index, (input_words, floats) in enumerate(vectors):
            alt_data = [x ^ 0xA5A55A5A for x in input_words]
            original = machine(original_func, table, input_words, alt_data, floats,
                               INPUT, fallback=ALT)
            candidate = machine(code, table, input_words, alt_data, floats,
                                INPUT, candidate=True)
            observed = [list(group) for group in original["trace"][0]]
            got = [candidate["output"][:3], candidate["output"][3:6], candidate["output"][6:8]]
            expected = pack_expected(input_words, floats, table)
            formula = [expected[:3], expected[3:6], expected[6:8]]
            state_ok = all(original["state"][x] for x in
                           ("sp_restored", "callee_saved_restored", "continuation_reached", "input_immutable"))
            state_ok &= all(candidate["state"][x] for x in
                            ("sp_restored", "callee_saved_restored", "continuation_reached", "input_immutable"))
            passed = len(original["trace"]) == 1 and got == observed == formula and state_ok
            row = {"seed": seed, "case": case_index, "pass": passed,
                   "got": got, "original_helper": observed, "formula_expected": formula,
                   "original_state": original["state"], "candidate_state": candidate["state"]}
            cases.append(row)
            if not passed:
                failures.append({"seed": seed, "case": case_index, "reason": "direct differential/state",
                                "got": got, "original": observed, "expected": formula,
                                "original_state": original["state"], "candidate_state": candidate["state"]})

        for null_case in (False, True):
            start = 0 if null_case else INPUT
            original = machine(original_func, table, input_words, alt_data, floats,
                               start, fallback=ALT)
            candidate = machine(code, table, input_words, alt_data, floats,
                                start, candidate=True)
            observed = [list(group) for group in original["trace"][0]]
            got = [candidate["output"][:3], candidate["output"][3:6], candidate["output"][6:8]]
            state_ok = all(original["state"][x] for x in
                           ("sp_restored", "callee_saved_restored", "continuation_reached", "input_immutable"))
            state_ok &= all(candidate["state"][x] for x in
                            ("sp_restored", "callee_saved_restored", "continuation_reached", "input_immutable"))
            passed = len(original["trace"]) == 1 and got == observed and state_ok
            wrapper_cases.append({"seed": seed, "path": "null-fallback" if null_case else "nonnull-direct",
                                  "pass": passed, "input_words": input_words, "fallback_words": alt_data,
                                  "got": got, "original_helper": observed, "state_ok": state_ok,
                                  "original_state": original["state"],
                                  "candidate_state": candidate["state"]})
            if not passed:
                failures.append({"seed": seed, "wrapper": "null-fallback" if null_case else "nonnull-direct",
                                "reason": "wrapper differential/state", "got": got, "original": observed})

    # A wrong candidate-side selector must fail when fallback and input buffers differ.
    seed = seeds[0]
    table = table_words(seed)
    input_words, floats = vectors[-1]
    alt_data = [x ^ 0xA5A55A5A for x in input_words]
    original_null = machine(original_func, table, input_words, alt_data, floats, 0, fallback=ALT)
    wrong_selector = machine(code, table, input_words, alt_data, floats, 0,
                             candidate=True, wrong_null_selector=True)
    observed = [list(group) for group in original_null["trace"][0]]
    wrong_output = [wrong_selector["output"][:3], wrong_selector["output"][3:6], wrong_selector["output"][6:8]]
    wrong_selector_detected = wrong_output != observed

    # Compile and execute two deliberately incorrect packing variants.
    source_text = SRC.read_text(encoding="utf-8")
    mutations = {
        "wrong_lane_shift": ("groups[0] = v0 | (v1 << 24);", "groups[0] = v0 | (v1 << 16);"),
        "omit_fixed127": ("groups[2] = (fixed127 << 8) | (v2 >> 16);", "groups[2] = v2 >> 16;"),
    }
    mutant_controls = {}
    mutant_dir = output / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    # Pick a vector whose second converted lane is nonzero in both high and low bytes.
    mutant_input, mutant_floats = vectors[6]
    mutant_alt = [x ^ 0xA5A55A5A for x in mutant_input]
    direct_original = machine(original_func, table, mutant_input, mutant_alt,
                              mutant_floats, INPUT, fallback=ALT)
    direct_expected = [list(group) for group in direct_original["trace"][0]]
    for name, (needle, replacement) in mutations.items():
        if source_text.count(needle) != 1:
            raise RuntimeError(f"mutation anchor not unique: {name}")
        mutant_source = mutant_dir / f"{name}.cpp"
        mutant_source.write_text(source_text.replace(needle, replacement), encoding="utf-8")
        mutant_code, hashes = compile_code(mutant_source, mutant_dir / name)
        mutant_result = machine(mutant_code, table, mutant_input, mutant_alt, mutant_floats,
                                INPUT, candidate=True)
        mutant_groups = [mutant_result["output"][:3], mutant_result["output"][3:6],
                         mutant_result["output"][6:8]]
        mutant_controls[name] = {"detected": mutant_groups != direct_expected,
                                 "candidate_hashes": hashes,
                                 "mutant_groups": mutant_groups,
                                 "expected_groups": direct_expected}

    controls = {"wrong_null_fallback_selector_detected": wrong_selector_detected,
                "wrong_lane_shift_executable_mutant_detected": mutant_controls["wrong_lane_shift"]["detected"],
                "omit_table127_executable_mutant_detected": mutant_controls["omit_fixed127"]["detected"]}
    report = {
        "candidate_source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
        "original_code_sha256": hashlib.sha256(raw).hexdigest(),
        "original_function_sha256": hashlib.sha256(original_func).hexdigest(),
        "original_wrapper_sha256": hashlib.sha256(wrapper_code).hexdigest(),
        "candidate_hashes": candidate_hashes,
        "seeds": seeds, "case_count": len(cases), "cases": cases,
        "wrapper_cases": wrapper_cases, "failures": failures,
        "fallback_fixture": {"input": [hex(x) for x in input_words],
                             "alternate": [hex(x) for x in alt_data],
                             "distinct": input_words != alt_data,
                             "selector_control_output": wrong_output,
                             "selector_control_expected": observed},
        "negative_controls": controls, "packing_mutants": mutant_controls,
        "limits": ["The C++ candidate remains a test adapter with explicit table/output parameters.",
                   "Synthetic table values are not recovered production BSS contents.",
                   "Hook captures helper inputs only; helper effects and downstream descriptor are not modeled."]
    }
    report_path = output / "differential.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({"cases": len(cases), "wrapper_cases": len(wrapper_cases),
                      "failures": len(failures), "controls": controls,
                      "report": str(report_path)}))
    return 1 if failures or not all(controls.values()) else 0


if __name__ == "__main__":
    raise SystemExit(main())
