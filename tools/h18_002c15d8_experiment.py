#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c15d8 (engine_func_002c15d8)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002c15d8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c15d8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002C15D8
FUNC_END = 0x002C1740
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 360 bytes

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
TABLE_ADDR = DATA_ADDR + 0x0000
ENTRY0_ADDR = DATA_ADDR + 0x0200
ENTRY1_ADDR = DATA_ADDR + 0x0600
OUT_ADDR = DATA_ADDR + 0x0A00
QUERY_ADDR = DATA_ADDR + 0x0B00

ARM_CALLEE_NAMES = {
    0x002C3290: "strlen_002c3290",
    0x002B45F8: "strncmp_002b45f8",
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


@dataclass(frozen=True)
class Scenario:
    label: str
    kind: int
    expected_bank: int
    query: str
    items: tuple[tuple[str, int], ...]  # (name, packed_range)


def pack_range(start: int, end: int) -> int:
    return (start & 0xFF) | ((end & 0xFF) << 16)


def read_cstr(uc: unicorn.Uc, addr: int, limit: int = 128) -> bytes:
    raw = bytes(uc.mem_read(addr, limit))
    nul = raw.find(b"\x00")
    return raw if nul == -1 else raw[:nul]


def build_entry_blob(items: tuple[tuple[str, int], ...]) -> bytes:
    items_off = 0x40
    strings_off = 0x100
    buf = bytearray(0x300)
    struct.pack_into("<III", buf, 0x30, items_off, len(items), strings_off)
    str_cursor = 0
    for i, (name, rng) in enumerate(items):
        encoded = name.encode("ascii") + b"\x00"
        buf[strings_off + str_cursor : strings_off + str_cursor + len(encoded)] = encoded
        struct.pack_into("<II", buf, items_off + i * 8, str_cursor, rng & 0xFFFFFFFF)
        str_cursor += len(encoded)
    return bytes(buf)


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
    source: Path = SOURCE, symbol: str = "h18_002c15d8_candidate"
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

    # default_idx = 0 (ENTRY0_ADDR), alt_idx = 1 (ENTRY1_ADDR)
    table_buf = struct.pack("<IIIII", 0, 1, 0, ENTRY0_ADDR, ENTRY1_ADDR)
    uc.mem_write(TABLE_ADDR, table_buf)

    if scenario.kind == 1:
        uc.mem_write(ENTRY0_ADDR, build_entry_blob(()))
        uc.mem_write(ENTRY1_ADDR, build_entry_blob(scenario.items))
    else:
        uc.mem_write(ENTRY0_ADDR, build_entry_blob(scenario.items))
        uc.mem_write(ENTRY1_ADDR, build_entry_blob(()))

    out_init = struct.pack("<BBBBI", scenario.kind & 0xFF, scenario.expected_bank & 0xFF, 0xAA, 0xBB, 0xDEADBEEF)
    uc.mem_write(OUT_ADDR, out_init)
    uc.mem_write(QUERY_ADDR, scenario.query.encode("ascii") + b"\x00")

    trace: list[dict[str, Any]] = []

    def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        name = ARM_CALLEE_NAMES.get(addr)
        if name is None:
            return
        if name == "strlen_002c3290":
            s = read_cstr(u, u.reg_read(A.UC_ARM_REG_R0))
            trace.append({"fn": name, "len": len(s)})
            u.reg_write(A.UC_ARM_REG_R0, len(s))
        elif name == "strncmp_002b45f8":
            n = u.reg_read(A.UC_ARM_REG_R2)
            a = read_cstr(u, u.reg_read(A.UC_ARM_REG_R0))[:n]
            b = read_cstr(u, u.reg_read(A.UC_ARM_REG_R1))[:n]
            res = 0 if a == b else (-1 if a < b else 1)
            trace.append({"fn": name, "n": n, "res": res})
            u.reg_write(A.UC_ARM_REG_R0, res & 0xFFFFFFFF)

    hook = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_R0, TABLE_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, OUT_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, QUERY_ADDR)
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

    out_bytes = bytes(uc.mem_read(OUT_ADDR, 8))
    return {
        "ret": uc.reg_read(A.UC_ARM_REG_R0),
        "abi_ok": abi_ok,
        "out_hex": out_bytes.hex(),
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return a["ret"] == b["ret"] and a["out_hex"] == b["out_hex"] and a["trace"] == b["trace"]


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario("empty_table_miss", kind=0, expected_bank=1, query="hero", items=()),
        Scenario(
            "prefix_without_dot_skipped",
            kind=0,
            expected_bank=1,
            query="tex",
            items=(("texture", pack_range(0x02, 0x05)), ("tex.bin", pack_range(0x03, 0x06))),
        ),
        Scenario(
            "bank1_exact_match",
            kind=0,
            expected_bank=1,
            query="ui",
            items=(("ui", pack_range(0x0F, 0x10)),),
        ),
        Scenario(
            "bank2_alt_index_match",
            kind=1,
            expected_bank=2,
            query="bgm",
            items=(("bgm", pack_range(0x10, 0x1F)),),
        ),
        Scenario(
            "bank3_match",
            kind=0,
            expected_bank=3,
            query="vo",
            items=(("vo.bcwav", pack_range(0x70, 0x77)),),
        ),
        Scenario(
            "bank4_match",
            kind=1,
            expected_bank=4,
            query="fx",
            items=(("fx", pack_range(0x78, 0x80)),),
        ),
        Scenario(
            "start_0x88_reject",
            kind=0,
            expected_bank=4,
            query="high",
            items=(("high", pack_range(0x88, 0x90)),),
        ),
        Scenario(
            "bank_mismatch_returns_zero",
            kind=0,
            expected_bank=2,
            query="fx",
            items=(("fx", pack_range(0x78, 0x80)),),
        ),
    ]
    rng = random.Random(seed)
    for i in range(random_cases):
        kind = rng.randint(0, 2)
        bank = rng.randint(1, 4)
        start = rng.choice([0x00, 0x0F, 0x10, 0x40, 0x6F, 0x70, 0x77, 0x78, 0x87, 0x88, 0xF0])
        end = (start + rng.randint(1, 8)) & 0xFF
        scenarios.append(
            Scenario(
                label=f"rand_{i:02d}",
                kind=kind,
                expected_bank=bank,
                query="item",
                items=(("item_long", pack_range(0, 1)), ("item.dat", pack_range(start, end))),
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
            "wrong_alt_idx_cond",
            "(out->kind == 1u) ? table->alt_idx : table->default_idx;",
            "(out->kind == 0u) ? table->alt_idx : table->default_idx;",
            by_label["bank2_alt_index_match"],
        ),
        (
            "drop_dot_terminator",
            "if (term != '\\0' && term != '.') {",
            "if (term != '\\0') {",
            by_label["prefix_without_dot_skipped"],
        ),
        (
            "wrong_upper_bound_89",
            "if (start >= 0x88u) {",
            "if (start >= 0x89u) {",
            by_label["start_0x88_reject"],
        ),
        (
            "wrong_bank3_subtract",
            "static_cast<u8>(start - 0x70u);",
            "static_cast<u8>(start - 0x60u);",
            by_label["bank3_match"],
        ),
        (
            "wrong_bank4_expected",
            "return (out->expected_bank == 4u) ? 1u : 0u;",
            "return (out->expected_bank == 3u) ? 1u : 0u;",
            by_label["bank4_match"],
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
            "reason": "Direct differential harness covers empty table, prefix/dot matching, alt_idx selection, all 4 bank ranges plus 0x88 reject, bank mismatch, and callee-saved ABI.",
        },
        "limitations": [
            "Both direct callees (0x002C3290 strlen, 0x002B45F8 strncmp) are stubbed with deterministic ASCII implementations and argument tracing.",
            "Null pointers are unguarded matching the original binary.",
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
