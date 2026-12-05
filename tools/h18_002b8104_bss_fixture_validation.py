#!/usr/bin/env python3
"""Private differential for 0x002b8104 with explicit BSS table fixtures."""
from __future__ import annotations

import argparse
import hashlib
import importlib
import json
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
import tools.batch32_c_part18_experiment as shared
import unicorn
from unicorn.arm_const import *

FUNC = 0x002B8104
HELPER_STUB = 0x00480030
TABLE = 0x004E31A0
COLOR_TABLE = 0x004E35A0
OUT = ROOT / "build/agent-work/batch-h18-001/h18-002b8104-bss-fixture-validation/run-001"


def f32(x: float) -> float:
    return struct.unpack("<f", struct.pack("<f", x))[0]


def from_bits(word: int) -> float:
    return struct.unpack("<f", struct.pack("<I", word & 0xFFFFFFFF))[0]


def to_bits(value: float) -> int:
    return struct.unpack("<I", struct.pack("<f", f32(value)))[0]


def pica(bits: int, table: list[int]) -> int:
    sign = ((bits >> 31) << 23) & 0xFFFFFFFF
    if bits & 0x7FFFFFFF == 0:
        return sign
    exp = (((bits << 1) & 0xFFFFFFFF) >> 24) & 0xFF
    mant = (((bits << 9) & 0xFFFFFFFF) >> 16) & 0xFFFFFFFF
    return (table[exp] | mant | sign) & 0xFFFFFFFF


def pack_color(color: int, table: list[int]) -> tuple[int, int, int]:
    b = list(struct.pack("<I", color & 0xFFFFFFFF))
    c0, c1, c2, c3 = table[b[2]], table[b[3]], table[b[1]], table[b[0]]
    return ((c1 | (c0 << 24)) & 0xFFFFFFFF,
            ((c2 << 16) | (c0 >> 8)) & 0xFFFFFFFF,
            ((c3 << 8) | (c2 >> 16)) & 0xFFFFFFFF)


def expected(args: tuple[float, ...], colors: tuple[int, ...], exp_table: list[int],
             color_table: list[int]) -> list[tuple[tuple[int, ...], tuple[int, ...], tuple[int, ...]]]:
    x, y, w, h, u, v, uw, vh, z = map(f32, args)
    fx = [x, x, f32(x + w), f32(x + w)]
    fy = [y, f32(y + h), y, f32(y + h)]
    fu = [u, u, f32(u + uw), f32(u + uw)]
    fv = [v, f32(v + vh), v, f32(v + vh)]
    px, py, pu, pv, pz = ([pica(to_bits(vv), exp_table) for vv in lane]
                          for lane in (fx, fy, fu, fv, [z] * 4))
    pw = exp_table[127]
    out = []
    for i in range(4):
        pos = ((px[i] | (py[i] << 24)) & 0xFFFFFFFF,
               ((pz[i] << 16) | (py[i] >> 8)) & 0xFFFFFFFF,
               ((pw << 8) | (pz[i] >> 16)) & 0xFFFFFFFF)
        tex = ((pu[i] | (pv[i] << 24)) & 0xFFFFFFFF, pv[i] >> 8)
        out.append((pos, pack_color(colors[i], color_table), tex))
    return out


def table_bytes(words: list[int]) -> bytes:
    assert len(words) == 256
    return struct.pack("<256I", *(x & 0xFFFFFFFF for x in words))


def execute(code: bytes, entry: int, args: tuple[float, ...], colors: tuple[int, ...],
            exp_table: list[int], color_table: list[int], candidate: bool) -> list:
    uc = shared.create_emulator()
    uc.mem_write(entry, code)
    uc.mem_write(TABLE, table_bytes(exp_table))
    uc.mem_write(COLOR_TABLE, table_bytes(color_table))
    snapshots = []

    def hook(engine, address, size, user_data):
        if address in (0x002A9414, HELPER_STUB):
            p_pos = engine.reg_read(UC_ARM_REG_R0)
            p_col = engine.reg_read(UC_ARM_REG_R1)
            p_tex = engine.reg_read(UC_ARM_REG_R2)
            snapshots.append((struct.unpack("<3I", engine.mem_read(p_pos, 12)),
                              struct.unpack("<3I", engine.mem_read(p_col, 12)),
                              struct.unpack("<2I", engine.mem_read(p_tex, 8))))
            engine.reg_write(UC_ARM_REG_PC, engine.reg_read(UC_ARM_REG_LR))

    uc.hook_add(unicorn.UC_HOOK_CODE, hook)
    shared.setup_call(uc, entry, r0=colors[0], r1=colors[1], r2=colors[2], r3=colors[3], vfp_args=list(args))
    shared.run_until_ret(uc)
    return snapshots


def compile_candidate(source: Path, out_dir: Path) -> bytes:
    shared.BUILD_DIR = out_dir
    shared.SOURCE = source
    shared.COMPILED_FUNCTIONS = None
    shared.COMPILED_ST_VALUES = {}
    shared.RODATA_BYTES = b""
    body, relocs = shared.compile_function("ui_func_002b8104", out=out_dir, source=source)
    return shared.stage_body(body, relocs, FUNC, {"func_002a9414": HELPER_STUB}, "ui_func_002b8104")


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, default=OUT)
    ns = parser.parse_args()
    out = ns.output.resolve()
    out.mkdir(parents=True, exist_ok=True)
    source = ROOT / "src/engine/leaf_batch32_c.cpp"
    original = shared.load_original_bytes(FUNC, 1056)
    candidate = compile_candidate(source, out / "compile-production")

    # Every entry is distinct and nonzero, so a wrong table index is observable.
    exp_fixture = [((0xA5100001 ^ (i * 0x01020409) ^ (i << 17)) & 0xFFFFFFFF) or 0x80000001 for i in range(256)]
    color_fixture = [((0x5B230107 ^ (i * 0x03050B0D) ^ (i << 19)) & 0xFFFFFFFF) or 0x40000001 for i in range(256)]
    zero = [0] * 256
    colors = (0xFF7F0100, 0x0180FE7F, 0x7F00FF01, 0x00017F80)
    vectors = [
        {"name": "ordinary", "args": (10.0, 20.0, 100.0, 50.0, 0.0, 0.0, 1.0, 1.0, 0.5)},
        {"name": "exponent0_subnormal", "args": (from_bits(1), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "exponent1", "args": (from_bits(0x00800000), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "exponent126", "args": (0.5, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "exponent127", "args": (1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "exponent254", "args": (from_bits(0x7F000000), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "exponent255_inf", "args": (from_bits(0x7F800000), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "exponent255_nan", "args": (from_bits(0x7FC12345), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "negative_zero", "args": (from_bits(0x80000000), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "negative_finite", "args": (from_bits(0xBF000000), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "negative_subnormal", "args": (from_bits(0x80000001), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "negative_infinity", "args": (from_bits(0xFF800000), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
        {"name": "negative_nan", "args": (from_bits(0xFFC12345), 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.5)},
    ]
    cases = []
    first_failure = None
    for fixture_name, etab, ctab in (("zero", zero, zero), ("distinct_nonzero", exp_fixture, color_fixture)):
        for vector in vectors:
            want = expected(vector["args"], colors, etab, ctab)
            orig = execute(original, FUNC, vector["args"], colors, etab, ctab, False)
            got = execute(candidate, FUNC, vector["args"], colors, etab, ctab, True)
            passed = orig == got == want
            row = {"fixture": fixture_name, "case": vector["name"], "pass": passed,
                   "input_bits": [f"0x{to_bits(v):08x}" for v in vector["args"]],
                   "original": orig, "candidate": got, "expected": want}
            cases.append(row)
            if not passed and first_failure is None:
                first_failure = row

    # Control: changing a table word used by these vectors must change output.
    changed_exp = exp_fixture.copy()
    changed_exp[127] ^= 0x00400000
    before = execute(original, FUNC, vectors[4]["args"], colors, exp_fixture, color_fixture, False)
    after = execute(original, FUNC, vectors[4]["args"], colors, changed_exp, color_fixture, False)
    table_control = before != after

    # Compile a deliberately wrong packing variant and require the same oracle to reject it.
    mutant_src = out / "leaf_batch32_c_mutant.cpp"
    original_src = source.read_text(encoding="utf-8")
    needle = "out_col[0] = c1 | (c0 << 24);"
    replacement = "out_col[0] = c1 | (c0 << 16);"
    assert original_src.count(needle) == 1
    mutant_src.write_text(original_src.replace(needle, replacement), encoding="utf-8")
    mutant = compile_candidate(mutant_src, out / "compile-mutant")
    mutant_case = vectors[0]
    mutant_expected = expected(mutant_case["args"], colors, exp_fixture, color_fixture)
    mutant_actual = execute(mutant, FUNC, mutant_case["args"], colors, exp_fixture, color_fixture, True)
    packing_control = mutant_actual != mutant_expected

    # Compile a sign-loss mutant and run negative zero and negative finite inputs.
    sign_mutant_src = out / "leaf_batch32_c_sign_mutant.cpp"
    zero_sign_needle = "return (u >> 31) << 23;"
    nonzero_sign_needle = "return exp_tbl[exp] | mant | (sign << 23);"
    assert original_src.count(zero_sign_needle) == 1
    assert original_src.count(nonzero_sign_needle) == 1
    sign_source = original_src.replace(zero_sign_needle, "return 0;", 1)
    sign_source = sign_source.replace(nonzero_sign_needle, "return exp_tbl[exp] | mant;", 1)
    sign_mutant_src.write_text(sign_source, encoding="utf-8")
    sign_mutant = compile_candidate(sign_mutant_src, out / "compile-sign-mutant")
    signed_cases = []
    for name in ("negative_zero", "negative_finite"):
        signed_case = next(vector for vector in vectors if vector["name"] == name)
        signed_expected = expected(signed_case["args"], colors, exp_fixture, color_fixture)
        signed_actual = execute(sign_mutant, FUNC, signed_case["args"], colors,
                                exp_fixture, color_fixture, True)
        signed_cases.append({"case": name, "rejected": signed_actual != signed_expected,
                             "actual": signed_actual, "expected": signed_expected})
    sign_mutant_rejected = all(case["rejected"] for case in signed_cases)

    report = {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "original_code_sha256": hashlib.sha256(shared.ORIG_DATA).hexdigest(),
        "production_candidate_sha256": hashlib.sha256(candidate).hexdigest(),
        "fixture": {"table_words_each": 256, "exp_table_distinct_nonzero": len(set(exp_fixture)) == 256,
                    "color_table_distinct_nonzero": len(set(color_fixture)) == 256,
                    "indices": [0, 1, 126, 127, 254, 255], "zero_baseline": True},
        "case_count": len(cases), "cases": cases,
        "first_failure": first_failure,
        "negative_controls": {"table_entry_mutation_detected": table_control,
                              "packing_mutant_rejected": packing_control,
                              "signed_value_mutant_rejected": sign_mutant_rejected,
                              "signed_value_mutant_cases": signed_cases,
                              "packing_mutant_actual": mutant_actual,
                              "packing_mutant_expected": mutant_expected},
    }
    report_path = out / "differential.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({"report": str(report_path), "case_count": len(cases),
                      "failures": sum(not c["pass"] for c in cases),
                      "first_failure": first_failure["case"] if first_failure else None,
                      "table_control": table_control, "packing_control": packing_control}))
    return 1 if first_failure or not table_control or not packing_control or not sign_mutant_rejected else 0


if __name__ == "__main__":
    raise SystemExit(main())
