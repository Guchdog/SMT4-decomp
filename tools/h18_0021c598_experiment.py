#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0021C598 (Btl_StatusEffectCalc)."""
from __future__ import annotations

import argparse
import json
import math
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.build_check import compile_tu_armv6k, find_clang, get_armv6k_flags

SRC = ROOT / "experiments/semantic_equivalence/h18_0021c598_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0021c598-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0021C598
FUNC_SIZE = 5420  # 0x152C bytes
CAND_ADDR = 0x00110000
END_ADDR = 0x001F0000

TRANSFORM_VEC3_ADDR = 0x002AD6D8
COMPUTE_PLANE_ADDR = 0x0024F5EC

SLOT_COUNT_ADDR = 0x00447A28
SLOT_PTR_TABLE_ADDR = 0x004A0FE4
SLOT_RECORD_ARRAY_ADDR = 0x004A1264
SLOT_RECORD_SIZE = 0x178
SIN_COS_LUT_ADDR = 0x00407FC0
SIN_COS_LUT_SIZE = 256 * 16

WORK_BASE = 0x20001000
POS_BASE = 0x20001200
SHAPE_HOLDER_BASE = 0x20001300
SHAPE_DATA_BASE = 0x20001400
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

S_REGS = [
    A.UC_ARM_REG_S0,
    A.UC_ARM_REG_S1,
    A.UC_ARM_REG_S2,
    A.UC_ARM_REG_S3,
    A.UC_ARM_REG_S4,
    A.UC_ARM_REG_S5,
    A.UC_ARM_REG_S6,
    A.UC_ARM_REG_S7,
    A.UC_ARM_REG_S8,
]


def f32(val: float) -> float:
    return struct.unpack("<f", struct.pack("<f", val))[0]


def extract_symbol_text(obj: Path, symbol_name: str = "h18_0021c598_candidate") -> bytes:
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
    raise RuntimeError(f"candidate symbol {symbol_name!r} missing from {obj}")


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
        return extract_symbol_text(obj)


def stub_transform_vec3(uc: unicorn.Uc) -> None:
    out_ptr = uc.reg_read(A.UC_ARM_REG_R0)
    mat_ptr = uc.reg_read(A.UC_ARM_REG_R1)
    in_ptr = uc.reg_read(A.UC_ARM_REG_R2)
    m = struct.unpack("<12f", uc.mem_read(mat_ptr, 48))
    v = struct.unpack("<3f", uc.mem_read(in_ptr, 12))
    ox = f32(m[0] * v[0] + m[1] * v[1] + m[2] * v[2] + m[3])
    oy = f32(m[4] * v[0] + m[5] * v[1] + m[6] * v[2] + m[7])
    oz = f32(m[8] * v[0] + m[9] * v[1] + m[10] * v[2] + m[11])
    uc.mem_write(out_ptr, struct.pack("<3f", ox, oy, oz))


def stub_compute_plane(uc: unicorn.Uc) -> None:
    out_nx = uc.reg_read(A.UC_ARM_REG_R0)
    out_ny = uc.reg_read(A.UC_ARM_REG_R1)
    out_nz = uc.reg_read(A.UC_ARM_REG_R2)
    out_d = uc.reg_read(A.UC_ARM_REG_R3)
    vals = [struct.unpack("<f", struct.pack("<I", uc.reg_read(r) & 0xFFFFFFFF))[0] for r in S_REGS]
    ax, ay, az, bx, by, bz, cx, cy, cz = vals

    abx, aby, abz = f32(bx - ax), f32(by - ay), f32(bz - az)
    bcx, bcy, bcz = f32(cx - bx), f32(cy - by), f32(cz - bz)

    nx = f32(aby * bcz - abz * bcy)
    ny = f32(abz * bcx - abx * bcz)
    nz = f32(abx * bcy - aby * bcx)
    length = f32(math.sqrt(nx * nx + ny * ny + nz * nz))
    inv_len = f32(1.0 / length) if length != 0.0 else 0.0
    nx = f32(nx * inv_len)
    ny = f32(ny * inv_len)
    nz = f32(nz * inv_len)

    if abs(nx) < 1e-4:
        nx = 0.0
    if abs(ny) < 1e-4:
        ny = 0.0
    if abs(nz) < 1e-4:
        nz = 0.0

    d = f32(-(nx * cx + ny * cy + nz * cz))
    uc.mem_write(out_nx, struct.pack("<f", nx))
    uc.mem_write(out_ny, struct.pack("<f", ny))
    uc.mem_write(out_nz, struct.pack("<f", nz))
    uc.mem_write(out_d, struct.pack("<f", d))


def run_case(code_bytes: bytes, raw_bin: bytes, case: dict, *, candidate: bool) -> dict:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(CODE_BASE, 0x00400000)
    uc.mem_map(0x20000000, 0x00010000)

    # Copy LUT from pinned code.bin
    lut_off = SIN_COS_LUT_ADDR - CODE_BASE
    uc.mem_write(SIN_COS_LUT_ADDR, raw_bin[lut_off : lut_off + SIN_COS_LUT_SIZE])

    if candidate:
        uc.mem_write(CAND_ADDR, code_bytes)
        entry = CAND_ADDR
    else:
        func_off = FUNC_ADDR - CODE_BASE
        uc.mem_write(FUNC_ADDR, raw_bin[func_off : func_off + FUNC_SIZE])
        entry = FUNC_ADDR

    slot_idx = int(case["slot_idx"])
    uc.mem_write(SLOT_COUNT_ADDR, struct.pack("<I", slot_idx))
    uc.mem_write(SLOT_PTR_TABLE_ADDR, b"\x00" * 0x280)
    slot_addr = SLOT_RECORD_ARRAY_ADDR + slot_idx * SLOT_RECORD_SIZE
    uc.mem_write(slot_addr, b"\xA5" * SLOT_RECORD_SIZE)

    # Populate WorkPlus5C, PosData, ShapeHolder, ShapeData
    uc.mem_write(WORK_BASE, b"\x00" * 0x30)
    uc.mem_write(WORK_BASE + 0x0C, struct.pack("<I", POS_BASE))
    uc.mem_write(WORK_BASE + 0x14, struct.pack("<I", SHAPE_HOLDER_BASE))

    px, py, pz = case["pos"]
    rot_deg = case["rot_deg"]
    uc.mem_write(POS_BASE, struct.pack("<5f", px, py, pz, 0.0, rot_deg))

    uc.mem_write(SHAPE_HOLDER_BASE, b"\x00" * 0x20)
    uc.mem_write(SHAPE_HOLDER_BASE + 0x1C, struct.pack("<I", SHAPE_DATA_BASE))

    uc.mem_write(
        SHAPE_DATA_BASE,
        struct.pack("<I3f", case["shape_type"], case["height"], case["width"], case["depth"]),
    )

    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, WORK_BASE)
    uc.reg_write(A.UC_ARM_REG_R1, 0x11111111)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    counts = {"transform_calls": 0, "plane_calls": 0}
    last_pc = [0]
    state = {"continuation_reached": False}

    def hook(emu, address, size, user_data):
        last_pc[0] = address
        if address == END_ADDR:
            state["continuation_reached"] = True
            state["ret_r0"] = struct.unpack("<i", struct.pack("<I", emu.reg_read(A.UC_ARM_REG_R0)))[0]
            state["sp_restored"] = emu.reg_read(A.UC_ARM_REG_SP) == SP_INIT
            state["callee_saved_restored"] = (
                [emu.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS
            )
            state["vfp_callee_saved_restored"] = (
                [emu.reg_read(r) for r in CALLEE_VFP_REGS] == CALLEE_VFP_SENTINELS
            )
            emu.emu_stop()
        elif address == TRANSFORM_VEC3_ADDR:
            counts["transform_calls"] += 1
            stub_transform_vec3(emu)
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))
        elif address == COMPUTE_PLANE_ADDR:
            counts["plane_calls"] += 1
            stub_compute_plane(emu)
            emu.reg_write(A.UC_ARM_REG_PC, emu.reg_read(A.UC_ARM_REG_LR))

    uc.hook_add(unicorn.UC_HOOK_CODE, hook)
    try:
        uc.emu_start(entry, END_ADDR + 4, count=50000)
    except unicorn.UcError as exc:
        raise RuntimeError(f"Unicorn error {exc} at {last_pc[0]:#x}") from exc

    if not state["continuation_reached"]:
        raise RuntimeError(f"Continuation not reached; last PC={last_pc[0]:#x}")

    slot_count_after = struct.unpack("<I", uc.mem_read(SLOT_COUNT_ADDR, 4))[0]
    slot_ptr_written = struct.unpack("<I", uc.mem_read(SLOT_PTR_TABLE_ADDR + slot_idx * 4, 4))[0]
    slot_bytes = bytes(uc.mem_read(slot_addr, SLOT_RECORD_SIZE))

    return {
        **state,
        **counts,
        "slot_count_after": slot_count_after,
        "slot_ptr_written": slot_ptr_written,
        "slot_bytes": slot_bytes,
    }


def decode_slot(slot_bytes: bytes, shape_type: int) -> dict:
    def unpack_vec3(offset: int) -> list[float]:
        return list(struct.unpack_from("<3f", slot_bytes, offset))

    if shape_type == 1:
        tag = struct.unpack_from("<H", slot_bytes, 0x174)[0]
        res = {
            "v": [unpack_vec3(i * 12) for i in range(4)],
            "pos": unpack_vec3(0x60),
            "forward": unpack_vec3(0x6C),
            "rot_deg": struct.unpack_from("<f", slot_bytes, 0x78)[0],
            "normal0": unpack_vec3(0x7C),
            "plane_d0": struct.unpack_from("<f", slot_bytes, 0xC4)[0],
            "centroid0": unpack_vec3(0xDC),
            "quad_tag": tag,
        }
        if tag in (0, 2):
            res["wall_normals"] = [unpack_vec3(0x88 + i * 12) for i in range(4)]
            res["wall_d"] = list(struct.unpack_from("<4f", slot_bytes, 0xC8))
            res["edge_midpoints"] = [unpack_vec3(0xE8 + i * 12) for i in range(4)]
        return res
    if shape_type == 2:
        return {
            "v": [unpack_vec3(i * 12) for i in range(8)],
            "pos": unpack_vec3(0x60),
            "forward": unpack_vec3(0x6C),
            "rot_deg": struct.unpack_from("<f", slot_bytes, 0x78)[0],
            "normals": [unpack_vec3(0x7C + i * 12) for i in range(6)],
            "plane_d": list(struct.unpack_from("<6f", slot_bytes, 0xC4)),
            "centroids": [unpack_vec3(0xDC + i * 12) for i in range(6)],
        }
    return {"raw_hex": slot_bytes.hex()}


def compare_decoded(orig: dict, cand: dict, tol: float = 1e-5) -> tuple[bool, float, str | None]:
    max_err = 0.0

    def check(a, b, path: str) -> str | None:
        nonlocal max_err
        if isinstance(a, float) and isinstance(b, float):
            if math.isnan(a) or math.isnan(b):
                return f"{path}: NaN ({a} vs {b})"
            err = abs(a - b)
            if err > max_err:
                max_err = err
            if err > tol:
                return f"{path}: {a} != {b} (err={err})"
            return None
        if isinstance(a, list) and isinstance(b, list):
            if len(a) != len(b):
                return f"{path}: len {len(a)} != {len(b)}"
            for i, (xa, xb) in enumerate(zip(a, b)):
                msg = check(xa, xb, f"{path}[{i}]")
                if msg:
                    return msg
            return None
        if a != b:
            return f"{path}: {a!r} != {b!r}"
        return None

    for key in orig:
        if key not in cand:
            return False, max_err, f"missing key {key}"
        msg = check(orig[key], cand[key], key)
        if msg:
            return False, max_err, msg
    return True, max_err, None


def build_cases() -> list[dict]:
    return [
        {"name": "quad_z_dominant_zero_deg", "slot_idx": 0, "shape_type": 1, "height": 4.0, "width": 6.0, "depth": 0.0, "pos": [10.0, 2.0, -5.0], "rot_deg": 0.0},
        {"name": "quad_z_dominant_40deg", "slot_idx": 1, "shape_type": 1, "height": 3.5, "width": 8.0, "depth": 0.0, "pos": [-3.0, 0.0, 12.0], "rot_deg": 40.0},
        {"name": "quad_x_dominant_90deg", "slot_idx": 2, "shape_type": 1, "height": 5.0, "width": 7.0, "depth": 0.0, "pos": [1.5, -2.5, 4.0], "rot_deg": 90.0},
        {"name": "quad_x_dominant_neg90deg", "slot_idx": 3, "shape_type": 1, "height": 2.0, "width": 4.0, "depth": 0.0, "pos": [0.0, 1.0, 0.0], "rot_deg": -90.0},
        {"name": "quad_wrap_angle_450deg", "slot_idx": 4, "shape_type": 1, "height": 3.0, "width": 5.0, "depth": 0.0, "pos": [7.0, 8.0, 9.0], "rot_deg": 450.0},
        {"name": "box_zero_deg", "slot_idx": 0, "shape_type": 2, "height": 4.0, "width": 6.0, "depth": 8.0, "pos": [0.0, 0.0, 0.0], "rot_deg": 0.0},
        {"name": "box_37_5deg", "slot_idx": 5, "shape_type": 2, "height": 3.0, "width": 5.0, "depth": 7.0, "pos": [12.0, -4.0, 25.0], "rot_deg": 37.5},
        {"name": "box_neg_120deg", "slot_idx": 6, "shape_type": 2, "height": 2.5, "width": 4.5, "depth": 6.5, "pos": [-10.0, 3.0, -8.0], "rot_deg": -120.0},
        {"name": "default_shape_0", "slot_idx": 0, "shape_type": 0, "height": 4.0, "width": 6.0, "depth": 8.0, "pos": [1.0, 2.0, 3.0], "rot_deg": 15.0},
        {"name": "default_shape_3", "slot_idx": 7, "shape_type": 3, "height": 4.0, "width": 6.0, "depth": 8.0, "pos": [1.0, 2.0, 3.0], "rot_deg": 15.0},
    ]


def run_suite(cand_bytes: bytes, raw_bin: bytes, cases: list[dict]) -> tuple[list[dict], list[str]]:
    results = []
    failures = []
    for case in cases:
        orig_res = run_case(b"", raw_bin, case, candidate=False)
        cand_res = run_case(cand_bytes, raw_bin, case, candidate=True)

        orig_dec = decode_slot(orig_res["slot_bytes"], case["shape_type"])
        cand_dec = decode_slot(cand_res["slot_bytes"], case["shape_type"])
        geom_ok, max_err, diff_msg = compare_decoded(orig_dec, cand_dec)

        abi_ok = all(
            res["sp_restored"] and res["callee_saved_restored"] and res["vfp_callee_saved_restored"] and res["continuation_reached"]
            for res in (orig_res, cand_res)
        )
        meta_ok = (
            orig_res["ret_r0"] == cand_res["ret_r0"] == case["slot_idx"]
            and orig_res["slot_count_after"] == cand_res["slot_count_after"] == case["slot_idx"] + 1
            and orig_res["slot_ptr_written"] == cand_res["slot_ptr_written"] == WORK_BASE
            and orig_res["transform_calls"] == cand_res["transform_calls"]
            and orig_res["plane_calls"] == cand_res["plane_calls"]
        )
        passed = geom_ok and abi_ok and meta_ok
        if not passed:
            failures.append(f"{case['name']}: geom_ok={geom_ok} ({diff_msg}), abi_ok={abi_ok}, meta_ok={meta_ok}")
        results.append({
            "name": case["name"],
            "shape_type": case["shape_type"],
            "slot_idx": case["slot_idx"],
            "pass": passed,
            "max_float_err": max_err,
            "diff": diff_msg,
            "abi_ok": abi_ok,
            "meta_ok": meta_ok,
            "transform_calls": cand_res["transform_calls"],
            "plane_calls": cand_res["plane_calls"],
        })
    return results, failures


def main() -> int:
    parser = argparse.ArgumentParser(description="Offline Unicorn differential for 0x0021C598.")
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential.json",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow overwriting an existing output directory.",
    )
    args = parser.parse_args()

    if args.output_dir.exists() and not args.overwrite:
        print(f"error: output directory {args.output_dir} already exists (pass --overwrite)", file=sys.stderr)
        return 1

    raw_bin = BIN.read_bytes()
    cand_bytes = compile_candidate()
    cases = build_cases()
    results, failures = run_suite(cand_bytes, raw_bin, cases)

    mutant_no_negate = compile_candidate(["H18_MUTANT_NO_NEGATE_BOX"])
    _, mut1_failures = run_suite(mutant_no_negate, raw_bin, cases)

    mutant_swap_tag = compile_candidate(["H18_MUTANT_SWAP_DOMINANT_TAG"])
    _, mut2_failures = run_suite(mutant_swap_tag, raw_bin, cases)

    report = {
        "target_address": f"{FUNC_ADDR:#010x}",
        "original_size_bytes": FUNC_SIZE,
        "candidate_size_bytes": len(cand_bytes),
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": {
            "mutant_no_negate_box_detected": len(mut1_failures) > 0,
            "mutant_no_negate_box_failure_count": len(mut1_failures),
            "mutant_swap_dominant_tag_detected": len(mut2_failures) > 0,
            "mutant_swap_dominant_tag_failure_count": len(mut2_failures),
        },
    }

    args.output_dir.mkdir(parents=True, exist_ok=True)
    (args.output_dir / "differential.json").write_text(json.dumps(report, indent=2), encoding="utf-8")

    print(
        f"0x0021C598 differential: {len(results) - len(failures)}/{len(results)} passed, "
        f"candidate={len(cand_bytes)}B, mutants_detected="
        f"{report['negative_controls']['mutant_no_negate_box_detected'] and report['negative_controls']['mutant_swap_dominant_tag_detected']}"
    )
    if failures:
        for f in failures:
            print("FAIL:", f, file=sys.stderr)
        return 1
    if not (
        report["negative_controls"]["mutant_no_negate_box_detected"]
        and report["negative_controls"]["mutant_swap_dominant_tag_detected"]
    ):
        print("FAIL: negative control mutant was not detected", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
