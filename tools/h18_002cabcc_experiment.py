#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002cabcc (StaffRollMain_func_002cabcc)."""
from __future__ import annotations

import argparse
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002cabcc_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002cabcc/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002CABCC
FUNC_END = 0x002CAEEC
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 800 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000
WORK_ALLOC_ADDR = DATA_ADDR + 0x1000
ROOT_TASK_PTR = 0x33445566

GLOBAL_WORK_PTR = 0x00432CC8

ASD_MEM_ALLOC = 0x002C4B84
RES_INIT_GROUP = 0x002C5B04
RES_LOAD_ENTRY = 0x002C5AB8
RES_GET_DIMENSIONS = 0x0024C3F8
TASK_CREATE_ROOT = 0x002C5978
TASK_CREATE_CHILD = 0x002C4C00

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

ARM_CALLEE_ADDRS = (
    ASD_MEM_ALLOC,
    RES_INIT_GROUP,
    RES_LOAD_ENTRY,
    RES_GET_DIMENSIONS,
    TASK_CREATE_ROOT,
    TASK_CREATE_CHILD,
)

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    is_alt_mode: int
    dims: tuple[tuple[int, int], ...]  # 12 (w, h) pairs


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize = struct.unpack_from("<H", data, 46)[0]
    e_shnum = struct.unpack_from("<H", data, 48)[0]
    e_shstrndx = struct.unpack_from("<H", data, 50)[0]
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    rodata_chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for sec_idx, s in enumerate(sections):
        name = sh_name(s[0])
        if name.startswith(".rodata"):
            align = max(1, s[8])
            pad = (-cursor) & (align - 1)
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[sec_idx] = cursor
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    rodata = bytearray(b"".join(rodata_chunks))

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, _st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        return str_data[st_name:end].decode("ascii", errors="replace"), st_value, st_shndx

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
            if sec_name == ".text" or s_name == ".text":
                sym_base = target_addr + s_val
            elif s_shndx in rodata_map:
                sym_base = rodata_addr + rodata_map[s_shndx] + s_val
            else:
                raise ValueError(
                    f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec])

    return bytes(mutable), bytes(rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_002cabcc_candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(obj, symbol, INJECT_ADDR, RODATA_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)
    uc.mem_write(GLOBAL_WORK_PTR, struct.pack("<I", 0xDEADBEEF))

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(WORK_ALLOC_ADDR, b"\xAA" * 0x800)

    for addr in ARM_CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_ARM)

    dim_idx = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal dim_idx
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)

        if address == ASD_MEM_ALLOC:
            s0 = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
            trace.append({"fn": "AsdMem_Alloc", "a0": r0, "a1": r1, "a2": r2, "size": r3, "flag": s0})
            uc_inst.reg_write(A.UC_ARM_REG_R0, WORK_ALLOC_ADDR)
        elif address == RES_INIT_GROUP:
            trace.append({"fn": "Res_InitGroup", "group": r0, "a1": r1})
        elif address == RES_LOAD_ENTRY:
            trace.append({"fn": "Res_LoadEntry", "group": r0, "index": r1})
        elif address == RES_GET_DIMENSIONS:
            w, h = scenario.dims[dim_idx]
            dim_idx += 1
            uc_inst.mem_write(r2, struct.pack("<i", w))
            uc_inst.mem_write(r3, struct.pack("<i", h))
            trace.append({"fn": "Res_GetDimensions", "group": r0, "key": r1, "w": w, "h": h})
        elif address == TASK_CREATE_ROOT:
            s0, s1, s2 = struct.unpack("<III", uc_inst.mem_read(sp, 12))
            trace.append({
                "fn": "Task_CreateRoot",
                "name": read_cstr(uc_inst, r0),
                "prio": r1,
                "a2": r2,
                "a3": r3,
                "fn_a": s0,
                "fn_b": s1,
                "arg": s2,
            })
            uc_inst.reg_write(A.UC_ARM_REG_R0, ROOT_TASK_PTR)
        elif address == TASK_CREATE_CHILD:
            s0, s1, s2, s3 = struct.unpack("<IIII", uc_inst.mem_read(sp, 16))
            trace.append({
                "fn": "Task_CreateChild",
                "name": read_cstr(uc_inst, r0),
                "prio": r1,
                "a2": r2,
                "a3": r3,
                "fn_ptr": s0,
                "a5": s1,
                "a6": s2,
                "parent": s3,
            })

    for addr in ARM_CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.is_alt_mode & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = INJECT_ADDR if cand_code is not None else FUNC_ADDR
    error = None
    try:
        uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)
    except unicorn.UcError as exc:
        error = f"{type(exc).__name__}: {exc}"

    end_pc = uc.reg_read(A.UC_ARM_REG_PC)
    end_sp = uc.reg_read(A.UC_ARM_REG_SP)
    callee_after = [uc.reg_read(r) for r in CALLEE_REGS]
    vfp_after = [uc.reg_read(r) for r in VFP_CALLEE_REGS]
    abi_ok = (
        error is None
        and end_pc == RETURN_ADDR
        and end_sp == SP_INIT
        and callee_after == CALLEE_SENTINELS
        and vfp_after == VFP_CALLEE_SENTINELS
    )

    global_val = struct.unpack("<I", uc.mem_read(GLOBAL_WORK_PTR, 4))[0]
    work_head = bytes(uc.mem_read(WORK_ALLOC_ADDR, 0x154))
    work_tail = bytes(uc.mem_read(WORK_ALLOC_ADDR + 0x758, 0x0C))

    return {
        "error": error,
        "abi_ok": abi_ok,
        "end_pc": hex(end_pc),
        "end_sp": hex(end_sp),
        "global_work": global_val,
        "work_head_hex": work_head.hex(),
        "work_tail_hex": work_tail.hex(),
        "trace": trace,
    }


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="mode_zero_standard_dims",
            is_alt_mode=0,
            dims=tuple((100 + i * 16, 32 + i * 4) for i in range(12)),
        ),
        Scenario(
            label="mode_one_standard_dims",
            is_alt_mode=1,
            dims=tuple((100 + i * 16, 32 + i * 4) for i in range(12)),
        ),
        Scenario(
            label="mode_nonzero_large_alt",
            is_alt_mode=0x12345678,
            dims=tuple((400 - i * 20, 64) for i in range(12)),
        ),
        Scenario(
            label="zero_dims",
            is_alt_mode=0,
            dims=tuple((0, 0) for _ in range(12)),
        ),
        Scenario(
            label="negative_dims_signed_cvt",
            is_alt_mode=0,
            dims=tuple((-50 - i * 7, -12 - i * 3) for i in range(12)),
        ),
        Scenario(
            label="odd_widths_half_rounding",
            is_alt_mode=1,
            dims=tuple((1 + i * 3, 255 + i) for i in range(12)),
        ),
    ]
    rng = random.Random(seed)
    for idx in range(random_cases):
        dims = tuple((rng.randint(-512, 1024), rng.randint(-256, 512)) for _ in range(12))
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                is_alt_mode=rng.choice([0, 1, rng.getrandbits(32)]),
                dims=dims,
            )
        )
    return scenarios


def compare_runs(orig: dict[str, Any], cand: dict[str, Any]) -> tuple[bool, list[str]]:
    diffs: list[str] = []
    for key in ("global_work", "work_head_hex", "work_tail_hex", "trace"):
        if orig[key] != cand[key]:
            diffs.append(key)
    return len(diffs) == 0, diffs


def run_negative_controls(image: bytes, base_source: str) -> list[dict[str, Any]]:
    default_dims = tuple((100 + i * 16, 32 + i * 4) for i in range(12))
    mutants: list[tuple[str, str, str, Scenario]] = [
        (
            "invert_mode_flag",
            "work->flag_zero = (is_alt_mode == 0u) ? 1u : 0u;",
            "work->flag_zero = (is_alt_mode == 0u) ? 0u : 1u;",
            Scenario("neg_flag", 0, default_dims),
        ),
        (
            "wrong_pos_a_center_x",
            "work->pos_a[i].x = 200.0f - w * 0.5f;",
            "work->pos_a[i].x = 160.0f - w * 0.5f;",
            Scenario("neg_pos_a_x", 0, default_dims),
        ),
        (
            "wrong_pos_b_start_y",
            "work->pos_b[i].y = 240.0f + row_index * h;",
            "work->pos_b[i].y = 200.0f + row_index * h;",
            Scenario("neg_pos_b_y", 0, default_dims),
        ),
        (
            "drop_neg_on_last_h",
            "work->neg_last_h = -work->size[11].y;",
            "work->neg_last_h = work->size[11].y;",
            Scenario("neg_last_h", 0, default_dims),
        ),
        (
            "wrong_child_priority",
            'Task_CreateChild("STAFFROLL UR", 0xD8u, 0u, 0u, 0x002E07ACu, 0u, 0u, root_task);',
            'Task_CreateChild("STAFFROLL UR", 0xD9u, 0u, 0u, 0x002E07ACu, 0u, 0u, root_task);',
            Scenario("neg_child_prio", 0, default_dims),
        ),
        (
            "wrong_field_760",
            "work->field_760 = 0xA5u;",
            "work->field_760 = 0xA4u;",
            Scenario("neg_field_760", 0, default_dims),
        ),
    ]

    results: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        for name, target, replacement, scenario in mutants:
            if base_source.count(target) != 1:
                raise RuntimeError(f"mutant anchor not unique for {name}: {target!r}")
            mut_path = Path(tmp) / f"{name}.cpp"
            mut_path.write_text(base_source.replace(target, replacement), encoding="utf-8")
            mut_code, mut_rodata, _ = compile_candidate(mut_path)
            orig = execute_case(image, None, b"", scenario)
            mut = execute_case(image, mut_code, mut_rodata, scenario)
            parity_ok, diffs = compare_runs(orig, mut)
            detected = (not parity_ok) or (not mut["abi_ok"])
            results.append({"name": name, "detected": detected, "diffs": diffs})
    return results


def run(
    image_path: Path,
    output_dir: Path,
    seed: int = 19,
    cases: int = 4,
    overwrite: bool = False,
) -> dict[str, Any]:
    if output_dir.exists() and any(output_dir.iterdir()) and not overwrite:
        raise FileExistsError(f"output directory not empty: {output_dir}")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    image_sha = hashlib.sha256(image).hexdigest()
    if image_sha != REFERENCE_SHA256:
        raise RuntimeError(f"code.bin SHA-256 mismatch: {image_sha} != {REFERENCE_SHA256}")

    cand_code, cand_rodata, meta = compile_candidate()
    scenarios = build_scenarios(seed=seed, random_cases=cases)

    case_results: list[dict[str, Any]] = []
    all_passed = True
    for scenario in scenarios:
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)
        parity_ok, diffs = compare_runs(orig, cand)
        abi_ok = bool(orig["abi_ok"] and cand["abi_ok"])
        passed = bool(parity_ok and abi_ok)
        all_passed = all_passed and passed
        case_results.append(
            {
                "label": scenario.label,
                "is_alt_mode": scenario.is_alt_mode,
                "orig_abi_ok": orig["abi_ok"],
                "cand_abi_ok": cand["abi_ok"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "diffs": diffs,
                "passed": passed,
                "orig_error": orig["error"],
                "cand_error": cand["error"],
            }
        )

    neg_results = run_negative_controls(image, SOURCE.read_text(encoding="utf-8"))
    neg_passed = all(r["detected"] for r in neg_results)

    report = {
        "address": hex(FUNC_ADDR),
        "end_address": hex(FUNC_END),
        "orig_size_bytes": ORIG_SIZE,
        "image_sha256": image_sha,
        **meta,
        "direct": {
            "cases": len(case_results),
            "passed": all_passed,
            "results": case_results,
        },
        "negative_controls": neg_results,
        "passed": bool(all_passed and neg_passed),
    }

    (output_dir / "report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=19)
    parser.add_argument("--cases", type=int, default=4)
    parser.add_argument("--overwrite", action="store_true")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    report = run(
        image_path=args.image,
        output_dir=args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "address": report["address"],
                "candidate_size_bytes": report["candidate_size_bytes"],
                "rodata_size_bytes": report["rodata_size_bytes"],
                "cases": report["direct"]["cases"],
                "mutants_detected": sum(1 for r in report["negative_controls"] if r["detected"]),
                "mutants_total": len(report["negative_controls"]),
                "passed": report["passed"],
            },
            indent=2,
        )
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
