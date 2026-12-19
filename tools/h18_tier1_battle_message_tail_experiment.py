#!/usr/bin/env python3
"""Tier 1 Batch A Unicorn ARMv6K differential runner for 130 BattleMessageWindow tail initializers."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_battle_message_tail.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-battle-message-tail/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
CODE_MAP_END = 0x00500000
EXTRA_RAM_BASE = 0x00B00000
EXTRA_RAM_SIZE = 0x00100000
IO_RAM_BASE = 0x10000000
IO_RAM_SIZE = 0x00100000

INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00020000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0x1F000

EXTERN_ADDRS = {
    "engine_func_00225e4c": 0x00225E4C,
    "ui_func_002c5f58": 0x002C5F58,
    "func_003772d4": 0x003772D4,
    "ui_func_0037e2b4": 0x0037E2B4,
    "func_003613f4": 0x003613F4,
}
EXTERN_ARITY = {
    "engine_func_00225e4c": 3,
    "ui_func_002c5f58": 4,
    "func_003772d4": 1,
    "ui_func_0037e2b4": 1,
    "func_003613f4": 1,
}
THUMB_EXTERNS = {"ui_func_002c5f58"}
ADDR_TO_EXTERN = {v: k for k, v in EXTERN_ADDRS.items()}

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
BX_LR_THUMB = struct.pack("<H", 0x4770)
DECOMP_RE = re.compile(r"//\s*DECOMP_FUNC\((0x[0-9a-fA-F]+),\s*(\d+)\)\s*\n\s*\w+\s+(\w+)\s*\(")


def parse_entries(source_text: str) -> list[tuple[int, int, str]]:
    return [(int(a, 16), int(sz), name) for a, sz, name in DECOMP_RE.findall(source_text)]


def load_elf_text_batch(obj_path: Path, text_base: int) -> tuple[bytes, dict[str, tuple[int, int]]]:
    """Extract .text, patch ARM branch relocations to EXTERN_ADDRS, return (blob, sym_map)."""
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
    text_buf = bytearray(data[text_sec[4] : text_sec[4] + text_sec[5]])

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    sdata = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = sdata.find(b"\x00", st_name)
        return sdata[st_name:end].decode("ascii", errors="replace"), st_value, st_size, st_shndx

    sym_map: dict[str, tuple[int, int]] = {}
    for idx in range(symtab[5] // 16):
        name, val, sz, shndx = sym_info(idx)
        if shndx == text_idx and name and not name.startswith("$") and sz > 0:
            sym_map[name] = (text_base + val, sz)

    for s in sections:
        if s[1] == 9 and s[7] == text_idx:
            for pos in range(s[4], s[4] + s[5], 8):
                r_off, r_info = struct.unpack_from("<II", data, pos)
                r_type = r_info & 0xFF
                s_name, _, _, _ = sym_info(r_info >> 8)
                if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                    if s_name not in EXTERN_ADDRS:
                        raise ValueError(f"unresolved extern call: {s_name}")
                    target = EXTERN_ADDRS[s_name]
                    pc = text_base + r_off
                    delta = target - (pc + 8)
                    if delta % 4 != 0 or not (-0x02000000 <= delta <= 0x01FFFFFC):
                        raise ValueError(f"branch out of range to {s_name}: delta={hex(delta)}")
                    insn = struct.unpack_from("<I", text_buf, r_off)[0]
                    imm24 = (delta >> 2) & 0x00FFFFFF
                    if s_name in THUMB_EXTERNS and r_type == 28:
                        # Emit unconditional BLX imm (ARM -> Thumb)
                        struct.pack_into("<I", text_buf, r_off, 0xFA000000 | imm24)
                    else:
                        struct.pack_into("<I", text_buf, r_off, (insn & 0xFF000000) | imm24)
                else:
                    raise ValueError(f"unsupported reloc type {r_type} at 0x{r_off:x} ({s_name})")

    return bytes(text_buf), sym_map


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


class BatchVM:
    def __init__(self, image: bytes, text_buf: bytes) -> None:
        uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
        uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

        uc.mem_map(CODE_BASE, CODE_MAP_END - CODE_BASE)
        uc.mem_write(CODE_BASE, image)
        uc.mem_map(EXTRA_RAM_BASE, EXTRA_RAM_SIZE)
        uc.mem_map(IO_RAM_BASE, IO_RAM_SIZE)

        uc.mem_map(INJECT_ADDR, INJECT_SIZE)
        uc.mem_write(INJECT_ADDR, text_buf)
        uc.mem_write(RETURN_ADDR, BX_LR_ARM)
        for name, addr in EXTERN_ADDRS.items():
            uc.mem_write(addr, BX_LR_THUMB if name in THUMB_EXTERNS else BX_LR_ARM)

        uc.mem_map(STACK_ADDR, STACK_SIZE)

        self.uc = uc
        self.writes: list[tuple[int, int, int]] = []
        self.calls: list[tuple[str, int, int, int, int]] = []
        self.active = False

        def on_write(_u: unicorn.Uc, _access: int, addr: int, size: int, value: int, _ud: Any) -> None:
            if not self.active:
                return
            if STACK_ADDR <= addr < STACK_ADDR + STACK_SIZE:
                return
            mask = (1 << (size * 8)) - 1
            self.writes.append((addr, size, value & mask))

        def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
            if not self.active:
                return
            name = ADDR_TO_EXTERN.get(addr)
            if name is None:
                return
            arg_regs = (A.UC_ARM_REG_R0, A.UC_ARM_REG_R1, A.UC_ARM_REG_R2, A.UC_ARM_REG_R3)
            arity = EXTERN_ARITY[name]
            self.calls.append((name, *(u.reg_read(arg_regs[i]) for i in range(arity))))

        self._h_write = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_write)
        self._h_code = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)

    def run_func(self, entry: int, fill_byte: int) -> dict[str, Any]:
        uc = self.uc
        self.writes = []
        self.calls = []
        # Seed sentinel bytes across common global data area only via lazy check?
        # Here we track exact write records (addr, size, val) plus ABI preservation.
        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        uc.reg_write(A.UC_ARM_REG_R0, fill_byte)
        uc.reg_write(A.UC_ARM_REG_R1, fill_byte ^ 0x55)
        uc.reg_write(A.UC_ARM_REG_R2, 0)
        uc.reg_write(A.UC_ARM_REG_R3, 0)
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
        # Canonicalize byte writes map so overlapping/reordered independent stores match cleanly
        byte_map: dict[int, int] = {}
        for addr, size, val in self.writes:
            for b in range(size):
                byte_map[addr + b] = (val >> (8 * b)) & 0xFF
        return {
            "abi_ok": abi_ok,
            "byte_map": sorted(byte_map.items()),
            "calls": list(self.calls),
        }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return a["byte_map"] == b["byte_map"] and a["calls"] == b["calls"]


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
    text_buf, sym_map, meta = compile_batch(SOURCE)

    vm = BatchVM(image, text_buf)
    rng = random.Random(seed)
    fill_patterns = [0x00, 0xFF, rng.randint(1, 0xFE)]

    results: list[dict[str, Any]] = []
    skipped: list[dict[str, str]] = []
    orig_total_bytes = 0
    cand_total_bytes = 0

    for addr, orig_sz, name in entries:
        if name not in sym_map:
            skipped.append({"address": hex(addr), "name": name, "reason": "symbol_missing"})
            continue
        cand_entry, cand_sz = sym_map[name]
        orig_total_bytes += orig_sz
        cand_total_bytes += cand_sz
        func_ok = True
        abi_ok = True
        first_diff: dict[str, Any] | None = None
        for fb in fill_patterns:
            orig_res = vm.run_func(addr, fb)
            cand_res = vm.run_func(cand_entry, fb)
            if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                abi_ok = False
                func_ok = False
            if not states_equal(orig_res, cand_res):
                func_ok = False
                if first_diff is None:
                    first_diff = {
                        "fill": fb,
                        "orig_bytes": len(orig_res["byte_map"]),
                        "cand_bytes": len(cand_res["byte_map"]),
                        "orig_calls": orig_res["calls"],
                        "cand_calls": cand_res["calls"],
                    }
        rec: dict[str, Any] = {
            "address": hex(addr),
            "name": name,
            "orig_size": orig_sz,
            "cand_size": cand_sz,
            "passed": func_ok,
            "abi_ok": abi_ok,
        }
        if first_diff is not None:
            rec["diff"] = first_diff
        results.append(rec)

    mutants = [
        (
            "wrong_ffff_value",
            "func_003f3960",
            "    u32* p1 = reinterpret_cast<u32*>(0X44D0D8);\n    p1[0] = 0xFFFFFFFF;",
            "    u32* p1 = reinterpret_cast<u32*>(0X44D0D8);\n    p1[0] = 0xFFFFFFFE;",
        ),
        (
            "wrong_zero_value",
            "func_003f3960",
            "    u32* p2 = reinterpret_cast<u32*>(0X44D0E0);\n    p2[0] = 0;\n    p2[1] = 0;",
            "    u32* p2 = reinterpret_cast<u32*>(0X44D0E0);\n    p2[0] = 0;\n    p2[1] = 1;",
        ),
        (
            "wrong_global_addr",
            "func_003f3a10",
            "*reinterpret_cast<u32*>(0X471B6C) = 0;",
            "*reinterpret_cast<u32*>(0X471B70) = 0;",
        ),
        (
            "skip_atexit_call",
            "func_003f3a38",
            "engine_func_00225e4c(reinterpret_cast<void*>(0X4E6F14), 0X360148, 0X100000);",
            "/* omitted */",
        ),
        (
            "wrong_ptr_store_val",
            "func_003f3a70",
            "*reinterpret_cast<u32*>(0X473538) = 0X472338;",
            "*reinterpret_cast<u32*>(0X473538) = 0X47233C;",
        ),
        (
            "wrong_byte_fill_7f",
            "func_003f3ab4",
            "*reinterpret_cast<u8*>(0X4765E1) = 0X7F;",
            "*reinterpret_cast<u8*>(0X4765E1) = 0X7E;",
        ),
    ]
    entry_by_name = {name: addr for addr, _sz, name in entries}
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for mname, target_fn, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {mname}")
            msrc = tmp_dir / f"{mname}.cpp"
            msrc.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_text, m_syms, _ = compile_batch(msrc)
            m_vm = BatchVM(image, m_text)
            orig_ref = m_vm.run_func(entry_by_name[target_fn], 0x55)
            m_res = m_vm.run_func(m_syms[target_fn][0], 0x55)
            controls.append({"name": mname, "target": target_fn, "detected": not states_equal(orig_ref, m_res)})

    passed_count = sum(1 for r in results if r["passed"])
    all_passed = (
        len(skipped) == 0
        and passed_count == len(entries)
        and all(c["detected"] for c in controls)
    )
    report = {
        "schema": 1,
        "batch": "h18_tier1_battle_message_tail",
        "src_file": "src/ui/battle_message_tail_exact.cpp",
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "total_entries": len(entries),
        "covered": len(results),
        "passed_count": passed_count,
        "skipped": skipped,
        "orig_total_bytes": orig_total_bytes,
        "cand_total_bytes": cand_total_bytes,
        "cases_per_func": len(fill_patterns),
        "total_differential_cases": len(results) * len(fill_patterns),
        "passed": all_passed,
        "negative_controls": controls,
        "results": results,
        "limitations": [
            "All 5 extern callees (engine_func_00225e4c, ui_func_002c5f58, func_003772d4, ui_func_0037e2b4, func_003613f4) are stubbed with bx lr and exact argument tracing.",
            "Static initializers take no arguments and return void; verified via exact memory-write byte maps, callee traces, and callee-saved r4..r11/d8..d11/sp checks across 3 fill patterns per function.",
            "Standalone batch TU is not yet integrated/promoted in config/functions.csv.",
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
