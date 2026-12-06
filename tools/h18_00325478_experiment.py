#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00325478 (effPolygonThunder update)."""
from __future__ import annotations

import argparse
import hashlib
import json
import math
import shutil
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang, get_armv6k_flags

SRC = ROOT / "experiments/semantic_equivalence/h18_00325478_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00325478-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00325478
FUNC_SIZE = 5072  # 0x13D0 bytes (0x00325478..0x00326848)
CAND_ADDR = 0x00110000
END_ADDR = 0x001F0000

GLOBAL_SCRATCH_BASE = 0x004EA81C
GLOBAL_VEC_ONE_ADDR = 0x00472520
GLOBAL_VEC_UP_ADDR = 0x00472530
GLOBAL_VEC_TEMP_ADDR = 0x00472550

CALLEE_ADDRS = {
    "func_0019d9d4": 0x0019D9D4,
    "ui_func_002a2f1c": 0x002A2F1C,
    "func_0024603c": 0x0024603C,
    "func_00217538": 0x00217538,
    "engine_func_0024ba44": 0x0024BA44,
    "ui_func_002b740c": 0x002B740C,
    "func_002486ec": 0x002486EC,
    "engine_func_0024b990": 0x0024B990,
    "ui_func_002c6c10": 0x002C6C10,
    "ui_func_00269cb8": 0x00269CB8,
}

INST_BASE = 0x20001000
THUNDER_BASE = 0x20001100
RECORDS_PTR_BASE = 0x200011C0
RECORDS_BASE = 0x20001200
GEOM_BASE = 0x20002000      # 0x60 stride per segment
RENDER_BASE = 0x20003000    # 0x50 stride per segment
VERTICES_BASE = 0x20004000  # 0x1000 stride per segment
SP_INIT = 0x2000F000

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

CALLEE_VFP_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
    A.UC_ARM_REG_D12,
    A.UC_ARM_REG_D13,
    A.UC_ARM_REG_D14,
    A.UC_ARM_REG_D15,
]
CALLEE_VFP_SENTINELS = [0x3FF0000000000000 + i * 0x0001000100010001 for i in range(8)]


def f32(val: float) -> float:
    return struct.unpack("<f", struct.pack("<f", val))[0]


def f32_bits(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def bits_to_f32(bits: int) -> float:
    return struct.unpack("<f", struct.pack("<I", bits & 0xFFFFFFFF))[0]


def verify_reference(bin_path: Path) -> bytes:
    raw = bin_path.read_bytes()
    if len(raw) < (FUNC_ADDR - CODE_BASE) + FUNC_SIZE:
        raise RuntimeError(f"code.bin too small: {len(raw)} bytes")
    return raw


def apply_relocations(code_bytes: bytes, relocs, base_addr: int) -> bytes:
    mutable = bytearray(code_bytes)
    for rel in relocs:
        if rel.symbol_name not in CALLEE_ADDRS:
            raise ValueError(f"Unsupported external symbol in candidate: {rel.symbol_name!r}")
        if rel.relocation_type not in (28, 29):
            raise ValueError(f"Unsupported relocation type {rel.relocation_type} for {rel.symbol_name!r}")
        target = CALLEE_ADDRS[rel.symbol_name]
        orig = struct.unpack_from("<I", mutable, rel.offset)[0]
        pc = base_addr + rel.offset + 8
        disp = ((target - pc) >> 2) & 0x00FFFFFF
        struct.pack_into("<I", mutable, rel.offset, (orig & 0xFF000000) | disp)
    return bytes(mutable)


def compile_candidate(extra_defines: list[str] | None = None) -> bytes:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        if not extra_defines:
            res = compile_tu_armv6k(SRC, obj, repo_root=ROOT)
        else:
            clang = find_clang()
            flags = get_armv6k_flags(ROOT, clang) + [f"-D{d}" for d in extra_defines]
            cmd = [str(clang)] + flags + ["-c", str(SRC), "-o", str(obj)]
            res = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"compile failed:\n{res.stdout}\n{res.stderr}")
        funcs = extract_elf_functions_detailed(obj)
        if "h18_00325478_candidate" not in funcs:
            raise RuntimeError("h18_00325478_candidate symbol missing from compiled object")
        code_bytes, relocs = funcs["h18_00325478_candidate"]
        return apply_relocations(code_bytes, relocs, CAND_ADDR)


def build_test_cases() -> list[dict]:
    return [
        {
            "name": "early_exit_elapsed_gt_max",
            "elapsed": 120,
            "max_duration": 100,
            "segments": 1,
            "points": 4,
            "field_40": 10,
            "field_44": 1.5,
            "field_7c": 0.4,
            "field_80": 0.25,
            "field_84": 2.0,
            "vec": [1.0, 2.0, 3.0, 1.0],
            "records": [{"timer": 5, "state": 0x80000000, "geom_count": 20}],
        },
        {
            "name": "early_exit_max_zero_runs",
            "elapsed": 120,
            "max_duration": 0,
            "segments": 1,
            "points": 4,
            "field_40": 10,
            "field_44": 1.25,
            "field_7c": 0.3,
            "field_80": 0.2,
            "field_84": 1.5,
            "vec": [0.5, -1.0, 2.0, 1.0],
            "records": [{"timer": -1, "state": 0x10000000, "geom_count": 20}],
        },
        {
            "name": "segments_zero_skips_loop",
            "elapsed": 10,
            "max_duration": 50,
            "segments": 0,
            "points": 4,
            "field_40": 8,
            "field_44": 1.0,
            "field_7c": 0.5,
            "field_80": 0.5,
            "field_84": 1.0,
            "vec": [1.0, 0.0, 0.0, 1.0],
            "records": [],
        },
        {
            "name": "timer_minus_one_resets_state",
            "elapsed": 10,
            "max_duration": 50,
            "segments": 1,
            "points": 4,
            "field_40": 12,
            "field_44": 1.0,
            "field_7c": 0.5,
            "field_80": 0.5,
            "field_84": 1.0,
            "vec": [0.0, 1.0, 1.0, 1.0],
            "records": [{"timer": -1, "state": 0x12345678, "geom_count": 20}],
        },
        {
            "name": "state_low_rerandomizes_timer_field40_pos",
            "elapsed": 10,
            "max_duration": 50,
            "segments": 1,
            "points": 4,
            "field_40": 7,
            "field_44": 1.0,
            "field_7c": 0.5,
            "field_80": 0.5,
            "field_84": 1.0,
            "vec": [0.0, 0.0, 1.0, 1.0],
            "records": [{"timer": 9, "state": 0x40FFFFFF, "geom_count": 20}],
        },
        {
            "name": "state_low_field40_zero",
            "elapsed": 10,
            "max_duration": 50,
            "segments": 1,
            "points": 4,
            "field_40": 0,
            "field_44": 1.0,
            "field_7c": 0.5,
            "field_80": 0.5,
            "field_84": 1.0,
            "vec": [0.0, 0.0, 1.0, 1.0],
            "records": [{"timer": 9, "state": 0x20000001, "geom_count": 20}],
        },
        {
            "name": "active_ribbon_single_segment",
            "elapsed": 10,
            "max_duration": 100,
            "segments": 1,
            "points": 5,
            "field_40": 6,
            "field_44": 1.75,
            "field_7c": 0.35,
            "field_80": 0.15,
            "field_84": 3.0,
            "vec": [0.4, -0.7, 1.2, 1.0],
            "records": [{"timer": 3, "state": 0x81000005, "geom_count": 30}],
        },
        {
            "name": "active_ribbon_multi_segment_mixed",
            "elapsed": 25,
            "max_duration": 25,
            "segments": 3,
            "points": 4,
            "field_40": 5,
            "field_44": 2.25,
            "field_7c": 0.6,
            "field_80": 0.4,
            "field_84": 2.5,
            "vec": [-1.2, 0.8, 0.3, 1.0],
            "records": [
                {"timer": -1, "state": 0x00000000, "geom_count": 20},
                {"timer": 4, "state": 0x40000000, "geom_count": 20},
                {"timer": 7, "state": 0xC0000010, "geom_count": 20},
            ],
        },
    ]


def run_case(code_bytes: bytes, raw_bin: bytes, case: dict, *, candidate: bool) -> dict:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(CODE_BASE, 0x00420000)
    uc.mem_map(0x20000000, 0x00010000)

    # Global constants in .data/.rodata used by the original binary
    uc.mem_write(GLOBAL_VEC_ONE_ADDR, struct.pack("<4f", 1.0, 1.0, 1.0, 1.0))
    uc.mem_write(GLOBAL_VEC_UP_ADDR, struct.pack("<4f", 0.0, 1.0, 0.0, 1.0))
    uc.mem_write(GLOBAL_VEC_TEMP_ADDR, struct.pack("<4f", 0.0, 0.0, 0.0, 1.0))
    uc.mem_write(GLOBAL_SCRATCH_BASE, b"\x00" * 0x200)

    if candidate:
        uc.mem_write(CAND_ADDR, code_bytes)
        entry = CAND_ADDR
    else:
        func_off = FUNC_ADDR - CODE_BASE
        uc.mem_write(FUNC_ADDR, raw_bin[func_off : func_off + FUNC_SIZE])
        entry = FUNC_ADDR

    # Populate EffPolygonThunderInstance (+0x10 vec, +0x28 elapsed, +0x2C type_index, +0x30 records**, +0x34 thunder)
    uc.mem_write(INST_BASE, b"\x00" * 0x40)
    uc.mem_write(INST_BASE + 0x10, struct.pack("<4f", *case["vec"]))
    uc.mem_write(INST_BASE + 0x28, struct.pack("<iIII", case["elapsed"], 4, RECORDS_PTR_BASE, THUNDER_BASE))
    uc.mem_write(RECORDS_PTR_BASE, struct.pack("<I", RECORDS_BASE))

    # Populate EffPolygonThunderData (0x88 bytes)
    uc.mem_write(THUNDER_BASE, b"\x00" * 0x88)
    uc.mem_write(
        THUNDER_BASE + 0x34,
        struct.pack("<iiIif", case["max_duration"], case["segments"], case["points"], case["field_40"], case["field_44"]),
    )
    uc.mem_write(THUNDER_BASE + 0x7C, struct.pack("<3f", case["field_7c"], case["field_80"], case["field_84"]))

    # Populate EffThunderRecord array and per-segment EffGeometry / EffGeometryRender / vertex buffers
    for idx, rec in enumerate(case["records"]):
        rec_addr = RECORDS_BASE + idx * 0x0C
        geom_addr = GEOM_BASE + idx * 0x60
        render_addr = RENDER_BASE + idx * 0x50
        vtx_addr = VERTICES_BASE + idx * 0x1000

        uc.mem_write(rec_addr, struct.pack("<IiI", geom_addr, rec["timer"], rec["state"]))
        uc.mem_write(geom_addr, b"\x00" * 0x60)
        uc.mem_write(geom_addr + 0x02, struct.pack("<H", rec["geom_count"]))
        uc.mem_write(geom_addr + 0x08, struct.pack("<I", render_addr))
        uc.mem_write(render_addr, b"\x00" * 0x50)
        uc.mem_write(render_addr + 0x30, struct.pack("<I", vtx_addr))
        uc.mem_write(vtx_addr, b"\x00" * 0x1000)

    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, INST_BASE)
    uc.reg_write(A.UC_ARM_REG_R1, 0x11111111)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    rand_seq = [0.15, 0.72, 0.38, 0.91, 0.24, 0.63, 0.47, 0.85]
    rand_idx = [0]
    call_log: list[str] = []
    last_pc = [0]
    state = {"continuation_reached": False}

    def hook(emu, address, size, user_data):
        last_pc[0] = address
        if address == END_ADDR:
            state["continuation_reached"] = True
            state["sp_restored"] = emu.reg_read(A.UC_ARM_REG_SP) == SP_INIT
            state["callee_saved_restored"] = [emu.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS
            state["vfp_callee_saved_restored"] = [emu.reg_read(r) for r in CALLEE_VFP_REGS] == CALLEE_VFP_SENTINELS
            emu.emu_stop()
        elif address == CALLEE_ADDRS["func_0019d9d4"]:
            call_log.append("func_0019d9d4")
            out_ptr = emu.reg_read(A.UC_ARM_REG_R0)
            emu.mem_write(out_ptr, struct.pack("<4f", 0.25, 0.9, -0.35, 0.0))
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["ui_func_002a2f1c"]:
            call_log.append("ui_func_002a2f1c")
            vec_ptr = emu.reg_read(A.UC_ARM_REG_R0)
            x, y, z, w = struct.unpack("<4f", emu.mem_read(vec_ptr, 16))
            emu.mem_write(vec_ptr, struct.pack("<4f", f32(x * 0.5 + 0.1), f32(y * 0.5 - 0.2), f32(z * 0.5 + 0.3), w))
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["func_0024603c"]:
            call_log.append("func_0024603c")
            vec_ptr = GLOBAL_SCRATCH_BASE + 0x100
            x, y, z, w = struct.unpack("<4f", emu.mem_read(vec_ptr, 16))
            emu.mem_write(vec_ptr, struct.pack("<4f", f32(x * 0.8 - z * 0.6), y, f32(x * 0.6 + z * 0.8), w))
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["func_00217538"]:
            call_log.append("func_00217538")
            vec_ptr = GLOBAL_SCRATCH_BASE + 0x100
            x, y, z, w = struct.unpack("<4f", emu.mem_read(vec_ptr, 16))
            length = f32(math.sqrt(x * x + y * y + z * z))
            if length > 0.0:
                emu.mem_write(vec_ptr, struct.pack("<4f", f32(x / length), f32(y / length), f32(z / length), w))
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["engine_func_0024ba44"]:
            call_log.append("engine_func_0024ba44")
            val = rand_seq[rand_idx[0] % len(rand_seq)]
            rand_idx[0] += 1
            emu.reg_write(A.UC_ARM_REG_S0, f32_bits(val))
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["ui_func_002b740c"]:
            call_log.append("ui_func_002b740c")
            angle = bits_to_f32(emu.reg_read(A.UC_ARM_REG_S0))
            val = f32(math.sin(angle * (2.0 * math.pi / 256.0)))
            emu.reg_write(A.UC_ARM_REG_S0, f32_bits(val))
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["func_002486ec"]:
            call_log.append("func_002486ec")
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["engine_func_0024b990"]:
            call_log.append("engine_func_0024b990")
            emu.reg_write(A.UC_ARM_REG_R0, 0x12345)
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["ui_func_002c6c10"]:
            call_log.append("ui_func_002c6c10")
            val = struct.unpack("<i", struct.pack("<I", emu.reg_read(A.UC_ARM_REG_R0)))[0]
            limit = struct.unpack("<i", struct.pack("<I", emu.reg_read(A.UC_ARM_REG_R1)))[0]
            res = val % limit if limit != 0 else 0
            emu.reg_write(A.UC_ARM_REG_R0, res & 0xFFFFFFFF)
            emu.reg_write(A.UC_ARM_REG_R1, res & 0xFFFFFFFF)
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == CALLEE_ADDRS["ui_func_00269cb8"]:
            call_log.append("ui_func_00269cb8")
            emu.reg_write(A.UC_ARM_REG_R0, 2)
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))

    uc.hook_add(unicorn.UC_HOOK_CODE, hook)
    try:
        uc.emu_start(entry, END_ADDR + 4, count=200000)
    except unicorn.UcError as exc:
        raise RuntimeError(f"Unicorn error {exc} at {last_pc[0]:#x}") from exc

    if not state["continuation_reached"]:
        raise RuntimeError(f"Continuation not reached; last PC={last_pc[0]:#x}")

    records_out = []
    for idx, rec in enumerate(case["records"]):
        rec_addr = RECORDS_BASE + idx * 0x0C
        vtx_addr = VERTICES_BASE + idx * 0x1000
        geom_ptr, timer_out, state_out = struct.unpack("<IiI", uc.mem_read(rec_addr, 12))
        step_count = rec["geom_count"] // 10
        vtx_floats = list(struct.unpack(f"<{step_count * 30}f", uc.mem_read(vtx_addr, step_count * 120)))
        records_out.append(
            {
                "geom_ptr": geom_ptr,
                "timer": timer_out,
                "state": state_out,
                "vertices": vtx_floats,
            }
        )

    return {
        **state,
        "call_log": call_log,
        "records": records_out,
    }


def compare_outputs(orig: dict, cand: dict, tol: float = 1e-4) -> tuple[bool, float, str | None]:
    max_err = 0.0
    if orig["call_log"] != cand["call_log"]:
        return False, max_err, f"call_log mismatch: {orig['call_log']} != {cand['call_log']}"
    if len(orig["records"]) != len(cand["records"]):
        return False, max_err, "record count mismatch"

    for idx, (ro, rc) in enumerate(zip(orig["records"], cand["records"])):
        if ro["timer"] != rc["timer"]:
            return False, max_err, f"record[{idx}].timer: {ro['timer']} != {rc['timer']}"
        if ro["state"] != rc["state"]:
            return False, max_err, f"record[{idx}].state: {ro['state']:#x} != {rc['state']:#x}"
        for vi, (vo, vc) in enumerate(zip(ro["vertices"], rc["vertices"])):
            if math.isnan(vo) or math.isnan(vc):
                return False, max_err, f"record[{idx}].vertices[{vi}]: NaN"
            err = abs(vo - vc)
            if err > max_err:
                max_err = err
            if err > tol:
                return False, max_err, f"record[{idx}].vertices[{vi}]: {vo} != {vc} (err={err})"
    return True, max_err, None


def run(bin_path: Path, output_dir: Path, *, overwrite: bool = False) -> dict:
    if output_dir.exists():
        if not overwrite:
            raise FileExistsError(f"Output directory already exists: {output_dir} (use --overwrite)")
        shutil.rmtree(output_dir)
    output_dir.mkdir(parents=True, exist_ok=True)

    raw_bin = verify_reference(bin_path)
    cand_bytes = compile_candidate()
    cases = build_test_cases()

    case_results = []
    for case in cases:
        orig = run_case(b"", raw_bin, case, candidate=False)
        cand = run_case(cand_bytes, raw_bin, case, candidate=True)
        abi_ok = (
            orig["continuation_reached"]
            and cand["continuation_reached"]
            and orig["sp_restored"]
            and cand["sp_restored"]
            and orig["callee_saved_restored"]
            and cand["callee_saved_restored"]
            and orig["vfp_callee_saved_restored"]
            and cand["vfp_callee_saved_restored"]
        )
        match_ok, max_err, reason = compare_outputs(orig, cand)
        case_results.append(
            {
                "name": case["name"],
                "passed": bool(abi_ok and match_ok),
                "abi_ok": abi_ok,
                "max_float_err": max_err,
                "reason": reason,
                "call_count": len(cand["call_log"]),
            }
        )

    mutants = [
        ("skip_early_exit", ["MUTANT_SKIP_EARLY_EXIT"], cases[0]),
        ("wrong_state_dec", ["MUTANT_WRONG_STATE_DEC"], cases[6]),
        ("flip_dot_branch", ["MUTANT_FLIP_DOT_BRANCH"], cases[6]),
    ]
    negative_controls = []
    for name, defs, case in mutants:
        m_bytes = compile_candidate(defs)
        orig = run_case(b"", raw_bin, case, candidate=False)
        mcand = run_case(m_bytes, raw_bin, case, candidate=True)
        match_ok, max_err, reason = compare_outputs(orig, mcand)
        negative_controls.append(
            {
                "name": name,
                "detected": not match_ok,
                "reason": reason,
                "max_float_err": max_err,
            }
        )

    passed = all(c["passed"] for c in case_results) and all(n["detected"] for n in negative_controls)
    report = {
        "target_addr": f"{FUNC_ADDR:#010x}",
        "span_size": FUNC_SIZE,
        "candidate_size": len(cand_bytes),
        "code_bin_sha256": hashlib.sha256(raw_bin).hexdigest(),
        "passed": passed,
        "cases": case_results,
        "negative_controls": negative_controls,
    }
    (output_dir / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description="Offline Unicorn ARMv6K differential runner for 0x00325478")
    parser.add_argument("--bin", type=Path, default=BIN, help="Path to extracted code.bin")
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Output directory for report.json",
    )
    parser.add_argument("--overwrite", action="store_true", help="Overwrite existing output directory")
    args = parser.parse_args()

    try:
        report = run(args.bin, args.output_dir, overwrite=args.overwrite)
    except Exception as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1

    print(
        f"h18_00325478_experiment: passed={report['passed']} "
        f"cand_size={report['candidate_size']}B "
        f"cases={sum(c['passed'] for c in report['cases'])}/{len(report['cases'])} "
        f"mutants={sum(n['detected'] for n in report['negative_controls'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
