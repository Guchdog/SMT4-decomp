#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c1b64 (ui_func_002c1b64)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002c1b64_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c1b64/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002C1B64
FUNC_END = 0x002C1CA0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 316 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00010000
GPU_ADDR = DATA_ADDR + 0x1000
GPU_SIZE = 0x1200

HANDLE_OFF = 0x052C
MAT0_OFF = 0x0530
DIRTY_OFF = 0x05B0

ARM_CALLEE_NAMES = {
    0x002BC014: "mat_set_identity_002bc014",
    0x002BBDAC: "mat_combine_002bbdac",
    0x002BBD58: "mat_upload_002bbd58",
}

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
ONE_BITS = 0x3F800000
ZERO_BITS = 0x00000000
NEG_ZERO_BITS = 0x80000000
NAN_BITS = 0x7FC00001
HALF_BITS = 0x3F000000


def identity_bits() -> list[int]:
    m = [ZERO_BITS] * 16
    for idx in (0, 5, 10, 15):
        m[idx] = ONE_BITS
    return m


@dataclass(frozen=True)
class Scenario:
    label: str
    dirty: int
    mat_bits: tuple[int, ...]
    handle: int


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
            if r_type in (2, 38):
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
    source: Path = SOURCE, symbol: str = "h18_002c1b64_candidate"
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


def execute_case(
    image: bytes, cand_code: bytes | None, rodata: bytes, scenario: Scenario
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    map_end = max(MIN_CODE_MAP_END, CODE_BASE + ((len(image) + 0xFFF) & ~0xFFF))
    uc.mem_map(CODE_BASE, map_end - CODE_BASE)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        entry = INJECT_ADDR
    else:
        entry = FUNC_ADDR

    gpu_buf = bytearray(GPU_SIZE)
    struct.pack_into("<I", gpu_buf, HANDLE_OFF, scenario.handle & 0xFFFFFFFF)
    struct.pack_into("<16I", gpu_buf, MAT0_OFF, *scenario.mat_bits)
    gpu_buf[DIRTY_OFF] = scenario.dirty & 0xFF
    uc.mem_write(GPU_ADDR, bytes(gpu_buf))

    trace: list[dict[str, Any]] = []

    def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        name = ARM_CALLEE_NAMES.get(addr)
        if name is None:
            return
        if name == "mat_set_identity_002bc014":
            trace.append({"fn": name, "a0": u.reg_read(A.UC_ARM_REG_R0)})
        elif name == "mat_combine_002bbdac":
            trace.append(
                {
                    "fn": name,
                    "a0": u.reg_read(A.UC_ARM_REG_R0),
                    "a1": u.reg_read(A.UC_ARM_REG_R1),
                    "a2": u.reg_read(A.UC_ARM_REG_R2),
                    "a3": u.reg_read(A.UC_ARM_REG_R3),
                }
            )
        elif name == "mat_upload_002bbd58":
            trace.append(
                {
                    "fn": name,
                    "a0": u.reg_read(A.UC_ARM_REG_R0),
                    "a1": u.reg_read(A.UC_ARM_REG_R1),
                }
            )

    hook = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_R0, GPU_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    try:
        uc.emu_start(entry, RETURN_ADDR, count=10000)
    finally:
        uc.hook_del(hook)

    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS
        and [uc.reg_read(r) for r in VFP_CALLEE_REGS] == VFP_CALLEE_SENTINELS
    )

    out_gpu = bytes(uc.mem_read(GPU_ADDR, GPU_SIZE))
    return {
        "abi_ok": abi_ok,
        "gpu_sha256": hashlib.sha256(out_gpu).hexdigest(),
        "dirty_after": out_gpu[DIRTY_OFF],
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["gpu_sha256"] == b["gpu_sha256"]
        and a["dirty_after"] == b["dirty_after"]
        and a["trace"] == b["trace"]
    )


def with_elem(idx: int, bits: int) -> tuple[int, ...]:
    m = identity_bits()
    m[idx] = bits
    return tuple(m)


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    ident = tuple(identity_bits())
    neg_zero_off = identity_bits()
    neg_zero_off[1] = NEG_ZERO_BITS
    neg_zero_off[14] = NEG_ZERO_BITS
    scenarios = [
        Scenario("clean_identity_skip", dirty=0, mat_bits=ident, handle=0x22220001),
        Scenario("dirty_identity_flush", dirty=1, mat_bits=ident, handle=0x22220002),
        Scenario("clean_neg_zero_offdiag_skip", dirty=0, mat_bits=tuple(neg_zero_off), handle=0x22220003),
        Scenario("clean_diag0_diff", dirty=0, mat_bits=with_elem(0, HALF_BITS), handle=0x22220004),
        Scenario("clean_diag5_diff", dirty=0, mat_bits=with_elem(5, HALF_BITS), handle=0x22220005),
        Scenario("clean_diag10_diff", dirty=0, mat_bits=with_elem(10, HALF_BITS), handle=0x22220006),
        Scenario("clean_diag15_diff", dirty=0, mat_bits=with_elem(15, HALF_BITS), handle=0x22220007),
        Scenario("clean_offdiag1_diff", dirty=0, mat_bits=with_elem(1, HALF_BITS), handle=0x22220008),
        Scenario("clean_offdiag11_nan", dirty=0, mat_bits=with_elem(11, NAN_BITS), handle=0x22220009),
        Scenario("clean_offdiag14_diff", dirty=0, mat_bits=with_elem(14, HALF_BITS), handle=0x2222000A),
    ]
    rng = random.Random(seed)
    for i in range(random_cases):
        m = identity_bits()
        if rng.random() < 0.7:
            idx = rng.randrange(16)
            m[idx] = struct.unpack("<I", struct.pack("<f", round(rng.uniform(-3.0, 3.0), 2)))[0]
        scenarios.append(
            Scenario(
                label=f"rand_{i:02d}",
                dirty=rng.randint(0, 1),
                mat_bits=tuple(m),
                handle=rng.getrandbits(32),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 5,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"missing image: {image_path}")
    image = image_path.read_bytes()
    sha = hashlib.sha256(image).hexdigest()
    if sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {sha} != {REFERENCE_SHA256}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"output already exists: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    cand_code, rodata, meta = compile_candidate(SOURCE)
    scenarios = build_scenarios(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for s in scenarios:
        orig_res = execute_case(image, None, b"", s)
        cand_res = execute_case(image, cand_code, rodata, s)
        parity_ok = states_equal(orig_res, cand_res)
        abi_ok = orig_res["abi_ok"] and cand_res["abi_ok"]
        entry: dict[str, Any] = {
            "label": s.label,
            "passed": parity_ok and abi_ok,
            "abi_ok": abi_ok,
            "parity_ok": parity_ok,
            "calls": len(orig_res["trace"]),
        }
        if not entry["passed"]:
            entry["orig"] = orig_res
            entry["cand"] = cand_res
        direct_results.append(entry)

    source_text = SOURCE.read_text(encoding="utf-8")
    by_label = {s.label: s for s in scenarios}
    mutants = [
        (
            "ignore_dirty_flag",
            "state->dirty_05b0 != 0u || !is_identity_matrix(state->mat_0530)",
            "!is_identity_matrix(state->mat_0530)",
            by_label["dirty_identity_flush"],
        ),
        (
            "ignore_diag15",
            "&& float_to_bits(m[15]) == kBitsPosOne;",
            ";",
            by_label["clean_diag15_diff"],
        ),
        (
            "ignore_offdiag14",
            "&& m[14] == 0.0f ",
            " ",
            by_label["clean_offdiag14_diff"],
        ),
        (
            "skip_clear_dirty",
            "state->dirty_05b0 = 0u;",
            "/* omitted */",
            by_label["dirty_identity_flush"],
        ),
        (
            "swap_combine_args",
            "gpu, state->mat_114c, state->mat_110c, state->mat_0530",
            "gpu, state->mat_110c, state->mat_114c, state->mat_0530",
            by_label["dirty_identity_flush"],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
            controls.append({"name": name, "detected": not states_equal(orig_ref, m_res)})

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": all_passed,
        "direct": {
            "passed": all(x["passed"] for x in direct_results),
            "cases": len(direct_results),
            "results": direct_results,
        },
        "negative_controls": controls,
        "caller": {
            "status": "not_run",
            "reason": "Direct callee of 0x0032b0b4 (ui_func_0032b0b4); verified across dirty/clean, diagonal/off-diagonal, -0.0f, NaN, and randomized 4x4 matrix inputs.",
        },
        "limitations": [
            "All 3 direct callees (0x002BC014, 0x002BBDAC, 0x002BBD58) are stubbed with full pointer/handle argument tracing.",
            "Null gpu pointer is unguarded matching the original binary.",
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
    parser.add_argument("--cases", type=int, default=5)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(
        args.image,
        args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "address": result["address"],
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "direct_cases": result["direct"]["cases"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
