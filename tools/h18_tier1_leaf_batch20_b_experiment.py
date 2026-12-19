#!/usr/bin/env python3
"""Tier 1 Batch D Unicorn ARMv6K differential runner for 63 pure-leaf functions from leaf_batch20_b.cpp."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import re
import struct
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_leaf_batch20_b.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-leaf-batch20-b/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
CODE_MAP_END = 0x00500000
WORK_BASE = 0x20000000
WORK_SIZE = 0x00100000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00020000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0x1F000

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
DECOMP_RE = re.compile(
    r"//\s*DECOMP_FUNC\((0x[0-9a-fA-F]+),\s*(\d+)\)\s*\n\s*(?:[\w\*]+\s+)+(\w+)\s*\("
)


def parse_entries(source_text: str) -> list[tuple[int, int, str]]:
    return [(int(a, 16), int(sz), name) for a, sz, name in DECOMP_RE.findall(source_text)]


def parse_global_addrs(source_text: str) -> list[int]:
    addrs = {int(m, 16) for m in re.findall(r"0[xX][0-9a-fA-F]{6,8}", source_text)}
    return sorted(a for a in addrs if 0x00430000 <= a < 0x00500000 and (a & 3) == 0)


def load_elf_text_batch(obj_path: Path, text_base: int) -> tuple[bytes, dict[str, tuple[int, int]]]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<10I", data, e_shoff + i * e_shentsize) for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    text_idx = next(i for i, s in enumerate(sections) if sh_name(s[0]) == ".text")
    text_sec = sections[text_idx]
    text_buf = data[text_sec[4] : text_sec[4] + text_sec[5]]

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    sdata = data[strtab[4] : strtab[4] + strtab[5]]

    sym_map: dict[str, tuple[int, int]] = {}
    for idx in range(symtab[5] // 16):
        off = symtab[4] + idx * 16
        st_name, st_value, st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        name = sdata[st_name : sdata.find(b"\x00", st_name)].decode("ascii", errors="replace")
        if st_shndx == text_idx and name and not name.startswith("$") and st_size > 0:
            sym_map[name] = (text_base + st_value, st_size)

    for s in sections:
        if s[1] == 9 and s[7] == text_idx and s[5] > 0:
            raise ValueError(f"unexpected .text relocations ({s[5] // 8} entries)")

    return text_buf, sym_map


def compile_batch(source: Path = SOURCE) -> tuple[bytes, dict[str, tuple[int, int]], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "batch.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K batch compile failed:\n{res.stdout}\n{res.stderr}")
        text_buf, sym_map = load_elf_text_batch(obj, INJECT_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "text_sha256": hashlib.sha256(text_buf).hexdigest(),
            "candidate_total_bytes": len(text_buf),
            "compiled_symbols": len(sym_map),
        }
        return text_buf, sym_map, meta


class LeafBatchVM:
    def __init__(self, image: bytes, text_buf: bytes, global_addrs: list[int]) -> None:
        uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
        uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

        uc.mem_map(CODE_BASE, CODE_MAP_END - CODE_BASE)
        uc.mem_write(CODE_BASE, image)
        uc.mem_map(WORK_BASE, WORK_SIZE)
        uc.mem_map(INJECT_ADDR, INJECT_SIZE)
        uc.mem_write(INJECT_ADDR, text_buf)
        uc.mem_write(RETURN_ADDR, BX_LR_ARM)
        uc.mem_map(STACK_ADDR, STACK_SIZE)

        self.uc = uc
        self.global_addrs = global_addrs
        self.writes: list[tuple[int, int, int]] = []
        self.active = False

        def on_write(_u: unicorn.Uc, _access: int, addr: int, size: int, value: int, _ud: Any) -> None:
            if not self.active:
                return
            if STACK_ADDR <= addr < STACK_ADDR + STACK_SIZE:
                return
            mask = (1 << (size * 8)) - 1
            self.writes.append((addr, size, value & mask))

        self._h_write = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_write)

    def seed_state(self, fill_byte: int, null_globals: bool = False) -> None:
        uc = self.uc
        pattern = bytes(((k * 37 + fill_byte) & 0xFF) for k in range(0x1000))
        uc.mem_write(WORK_BASE, pattern * 0x40)
        # Seed double-pointer arg slot at WORK_BASE + 0x50000 -> WORK_BASE + 0x70000
        # with bounded idx at +0x84 and flags at +0x7C (for func_00229c68).
        uc.mem_write(WORK_BASE + 0x50000, struct.pack("<I", WORK_BASE + 0x70000))
        uc.mem_write(WORK_BASE + 0x70000, pattern)
        uc.mem_write(WORK_BASE + 0x70000 + 0x84, struct.pack("<I", fill_byte % 3))
        uc.mem_write(WORK_BASE + 0x70000 + 0x7C, struct.pack("<I", fill_byte & 1))
        for i, ga in enumerate(self.global_addrs):
            ptr_val = 0 if null_globals else (WORK_BASE + 0x1000 + (i % 64) * 0x1000)
            uc.mem_write(ga, struct.pack("<I", ptr_val))
            # Also seed ga + 4 for offset-pointer globals (e.g., [pc, #imm] + 4)
            if (ga + 4) < CODE_MAP_END and (ga + 4) not in self.global_addrs:
                uc.mem_write(ga + 4, struct.pack("<I", 0 if null_globals else (ptr_val + 0x800)))

    def run_func(
        self,
        entry: int,
        r0: int,
        r1: int,
        r2: int,
        r3: int,
        fill_byte: int,
        s0_bits: int = 0x3F800000,
        null_globals: bool = False,
    ) -> dict[str, Any]:
        uc = self.uc
        self.seed_state(fill_byte, null_globals=null_globals)
        self.writes = []

        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        uc.reg_write(A.UC_ARM_REG_R0, r0 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R1, r1 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R2, r2 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R3, r3 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_S0, s0_bits & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
        uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

        self.active = True
        try:
            uc.emu_start(entry, RETURN_ADDR, count=10000)
        finally:
            self.active = False

        abi_ok = (
            uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
            and [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS
            and [uc.reg_read(r) for r in VFP_CALLEE_REGS] == VFP_CALLEE_SENTINELS
        )
        byte_map: dict[int, int] = {}
        for addr, size, val in self.writes:
            for b in range(size):
                byte_map[addr + b] = (val >> (8 * b)) & 0xFF
        return {
            "ret": uc.reg_read(A.UC_ARM_REG_R0),
            "s0": uc.reg_read(A.UC_ARM_REG_S0),
            "abi_ok": abi_ok,
            "byte_map": sorted(byte_map.items()),
        }


def func_ret_kind(source_text: str, name: str) -> str:
    m = re.search(rf"\b([\w\*]+)\s+{re.escape(name)}\s*\(", source_text)
    if not m or m.group(1) == "void":
        return "void"
    if m.group(1) == "float":
        return "float"
    return "int"


def func_param_is_ptr(source_text: str, name: str, idx: int) -> bool:
    m = re.search(rf"\b{re.escape(name)}\s*\(([^)]*)\)", source_text)
    if not m:
        return False
    params = [p.strip() for p in m.group(1).split(",") if p.strip()]
    if idx >= len(params):
        return False
    return "*" in params[idx]


def states_equal(a: dict[str, Any], b: dict[str, Any], ret_kind: str) -> bool:
    if a["byte_map"] != b["byte_map"]:
        return False
    if ret_kind == "float":
        return a["s0"] == b["s0"]
    if ret_kind == "int":
        return a["ret"] == b["ret"]
    return True


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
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

    source_text = SOURCE.read_text(encoding="utf-8")
    entries = parse_entries(source_text)
    global_addrs = parse_global_addrs(source_text)
    text_buf, sym_map, meta = compile_batch(SOURCE)

    vm = LeafBatchVM(image, text_buf, global_addrs)
    rng = random.Random(seed)
    base_cases = [
        (0, 0, 0, 0, 0x00, 0x3F800000),
        (1, 0x1234, 0x55, 0x7F, 0xA5, 0x40200000),
        (2, 0x8001, 0xFF, 0x10, 0xFF, 0xC0400000),
        (0x0E, 0x7FFF, 0x03, 0x04, rng.randint(1, 0xFE), 0x3E800000),
    ]

    results: list[dict[str, Any]] = []
    skipped: list[dict[str, str]] = []
    orig_total_bytes = 0
    cand_total_bytes = 0
    total_cases = 0

    for addr, orig_sz, name in entries:
        if name not in sym_map:
            skipped.append({"address": hex(addr), "name": name, "reason": "symbol_missing"})
            continue
        cand_entry, cand_sz = sym_map[name]
        ret_kind = func_ret_kind(source_text, name)
        r0_is_ptr = func_param_is_ptr(source_text, name, 0)
        r1_is_ptr = func_param_is_ptr(source_text, name, 1)
        orig_total_bytes += orig_sz
        cand_total_bytes += cand_sz
        func_ok = True
        abi_ok = True
        first_diff: dict[str, Any] | None = None
        for r0, r1, r2, r3, fb, s0_bits in base_cases:
            total_cases += 1
            a0 = (WORK_BASE + 0x50000) if r0_is_ptr else r0
            a1 = (WORK_BASE + 0x60000) if r1_is_ptr else r1
            try:
                orig_res = vm.run_func(addr, a0, a1, r2, r3, fb, s0_bits=s0_bits)
                cand_res = vm.run_func(cand_entry, a0, a1, r2, r3, fb, s0_bits=s0_bits)
            except unicorn.UcError as exc:
                func_ok = False
                if first_diff is None:
                    first_diff = {"args": (a0, a1, r2, r3, fb), "error": str(exc)}
                continue
            if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                abi_ok = False
                func_ok = False
            if not states_equal(orig_res, cand_res, ret_kind):
                func_ok = False
                if first_diff is None:
                    first_diff = {
                        "args": (a0, a1, r2, r3, fb),
                        "ret_kind": ret_kind,
                        "orig_ret": hex(orig_res["ret"]),
                        "cand_ret": hex(cand_res["ret"]),
                        "orig_s0": hex(orig_res["s0"]),
                        "cand_s0": hex(cand_res["s0"]),
                        "orig_writes": len(orig_res["byte_map"]),
                        "cand_writes": len(cand_res["byte_map"]),
                    }
        rec: dict[str, Any] = {
            "address": hex(addr),
            "name": name,
            "orig_size": orig_sz,
            "cand_size": cand_sz,
            "ret_kind": ret_kind,
            "passed": func_ok,
            "abi_ok": abi_ok,
        }
        if first_diff is not None:
            rec["diff"] = first_diff
        results.append(rec)

    mutants = [
        ("flip_camp_bool", "camp_func_002003f8", "!= 0 ? 1 : 0;", "!= 0 ? 0 : 1;"),
        ("wrong_store_3", "func_00200860", "*reinterpret_cast<int32_t*>(p + 0x14) = 3;", "*reinterpret_cast<int32_t*>(p + 0x14) = 4;"),
        ("wrong_bound_0e", "func_00200b1c", "(a0 >= 0x0e)", "(a0 >= 0x0f)"),
        ("wrong_byte_off_25", "camp_func_002013d4", "[0x25]", "[0x26]"),
        ("wrong_script_off_10", "script_vm_func_00201458", "(p + 0x10)", "(p + 0x14)"),
        ("wrong_fallback_30", "script_vm_func_0020fdc8", "0x30", "0x31"),
    ]
    entry_by_name = {name: addr for addr, _sz, name in entries}
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for mname, target_fn, before, after in mutants:
            idx = source_text.find(f"{target_fn}(")
            if idx == -1:
                raise ValueError(f"mutant target not found: {target_fn}")
            end_idx = source_text.find("\n}", idx)
            body = source_text[idx:end_idx]
            if before not in body:
                controls.append({"name": mname, "target": target_fn, "detected": False, "reason": "anchor_missing"})
                continue
            mutated_text = source_text[:idx] + body.replace(before, after, 1) + source_text[end_idx:]
            msrc = tmp_dir / f"{mname}.cpp"
            msrc.write_text(mutated_text, encoding="utf-8")
            m_text, m_syms, _ = compile_batch(msrc)
            m_vm = LeafBatchVM(image, m_text, global_addrs)
            ret_kind = func_ret_kind(source_text, target_fn)
            detected = False
            for r0, r1, r2, r3, fb, s0_bits in base_cases:
                orig_ref = m_vm.run_func(entry_by_name[target_fn], r0, r1, r2, r3, fb, s0_bits=s0_bits)
                m_res = m_vm.run_func(m_syms[target_fn][0], r0, r1, r2, r3, fb, s0_bits=s0_bits)
                if not states_equal(orig_ref, m_res, ret_kind):
                    detected = True
                    break
            controls.append({"name": mname, "target": target_fn, "detected": detected})

    passed_count = sum(1 for r in results if r["passed"])
    all_passed = (
        len(skipped) == 0
        and passed_count == len(entries)
        and all(c["detected"] for c in controls)
    )
    report = {
        "schema": 1,
        "batch": "h18_tier1_leaf_batch20_b",
        "src_file": "src/engine/leaf_batch20_b.cpp",
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "total_entries": len(entries),
        "covered": len(results),
        "passed_count": passed_count,
        "skipped": skipped,
        "orig_total_bytes": orig_total_bytes,
        "cand_total_bytes": cand_total_bytes,
        "cases_per_func": len(base_cases),
        "total_differential_cases": total_cases,
        "passed": all_passed,
        "negative_controls": controls,
        "results": results,
        "limitations": [
            "All 63 functions are pure leaves (0 BL/BLX, 0 relocations, 0 .rodata); global pointer slots in 0x00430000..0x004FFFFF are seeded with valid synthetic buffers inside 0x20000000..0x20040000.",
            "Void functions compare exact memory-write byte maps and callee-saved ABI; non-void functions additionally compare exact r0 return values.",
            "Standalone batch TU is not yet promoted in config/functions.csv.",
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
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(args.image, args.output, seed=args.seed, overwrite=args.overwrite)
    print(
        json.dumps(
            {
                "batch": result["batch"],
                "passed": result["passed"],
                "total_entries": result["total_entries"],
                "passed_count": result["passed_count"],
                "skipped_count": len(result["skipped"]),
                "total_differential_cases": result["total_differential_cases"],
                "orig_total_bytes": result["orig_total_bytes"],
                "cand_total_bytes": result["cand_total_bytes"],
                "controls_detected": sum(1 for c in result["negative_controls"] if c["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
