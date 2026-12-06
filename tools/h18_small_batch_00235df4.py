#!/usr/bin/env python3
"""Audit 3 small 4-byte backlog functions for standalone returning-leaf status."""
from __future__ import annotations

import argparse
import hashlib
import json
from pathlib import Path
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

import capstone
import unicorn
from tools.semantic_experiment_support import load_pinned_reference

IMAGE_BASE = 0x00100000
CODE_MAP_ADDR = 0x00100000
CODE_MAP_SIZE = 0x00400000

TARGETS = [
    {
        "address": 0x00235DF4,
        "name": "func_00235df4",
        "src_file": "src/engine/leaf_batch36_a.cpp",
        "expected_bytes": "0000a0e1",
        "expected_next_pc": 0x00235DF8,
        "next_ledger_name": "func_00235df8",
    },
    {
        "address": 0x0023DE14,
        "name": "battle_func_0023de14",
        "src_file": "src/engine/leaf_batch36_a.cpp",
        "expected_bytes": "0000a0e1",
        "expected_next_pc": 0x0023DE18,
        "next_ledger_name": "script_vm_func_0023de18",
    },
    {
        "address": 0x0024DF10,
        "name": "func_0024df10",
        "src_file": "src/engine/leaf_batch36_a.cpp",
        "expected_bytes": "12d901ea",
        "expected_next_pc": 0x002C4360,
        "next_ledger_name": "engine_func_002c4360",
    },
]


def scan_xrefs(code: bytes, targets: set[int]) -> tuple[dict[int, list[dict[str, object]]], dict[int, list[str]]]:
    callers: dict[int, list[dict[str, object]]] = {t: [] for t in targets}
    ptrs: dict[int, list[str]] = {t: [] for t in targets}
    for off in range(0, len(code), 4):
        word = struct.unpack_from("<I", code, off)[0]
        pc = IMAGE_BASE + off
        if word in targets:
            ptrs[word].append(f"0x{pc:08x}")
        cond = (word >> 28) & 0xF
        op = (word >> 24) & 0xF
        if cond != 0xF and op in (0xA, 0xB):
            imm24 = word & 0xFFFFFF
            if imm24 & 0x800000:
                imm24 -= 0x1000000
            dest = (pc + 8 + (imm24 << 2)) & 0xFFFFFFFF
            if dest in targets:
                callers[dest].append({
                    "address": f"0x{pc:08x}",
                    "mnemonic": "bl" if op == 0xB else "b",
                })
    return callers, ptrs


def step_one_arm_insn_unicorn(code: bytes, addr: int) -> int:
    mu = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    mu.mem_map(CODE_MAP_ADDR, CODE_MAP_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_EXEC)
    mu.mem_write(CODE_MAP_ADDR, code[:CODE_MAP_SIZE])
    sentinel_lr = 0x00FFFFF0
    mu.reg_write(unicorn.arm_const.UC_ARM_REG_LR, sentinel_lr)
    mu.emu_start(addr, 0, count=1)
    return int(mu.reg_read(unicorn.arm_const.UC_ARM_REG_PC))


def audit_batch(code_path: Path, output_dir: Path) -> dict[str, object]:
    pinned = load_pinned_reference(
        code_path,
        ROOT / "config/game_info.json",
        ROOT / "config/functions.csv",
    )
    code = pinned.image
    code_sha256 = hashlib.sha256(code).hexdigest()
    ledger_by_addr = {int(row["address"], 16) if isinstance(row["address"], str) else int(row["address"]): row for row in pinned.ledger}
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)

    target_addrs = {t["address"] for t in TARGETS}
    callers, ptrs = scan_xrefs(code, target_addrs)

    results = []
    for entry in TARGETS:
        addr = entry["address"]
        row = ledger_by_addr[addr]
        ledger_size = int(row["size"])
        if ledger_size != 4:
            raise ValueError(f"Expected 4-byte ledger row at 0x{addr:08x}, got {ledger_size}")

        off = addr - IMAGE_BASE
        raw_bytes = code[off : off + 4]
        if raw_bytes.hex() != entry["expected_bytes"]:
            raise ValueError(
                f"Pinned bytes mismatch at 0x{addr:08x}: {raw_bytes.hex()} != {entry['expected_bytes']}"
            )

        insns = list(md.disasm(code[off : off + 16], addr))
        first_insn = f"{insns[0].mnemonic} {insns[0].op_str}".strip()
        next_insns = [
            f"0x{ins.address:08x}: {ins.mnemonic} {ins.op_str}".strip()
            for ins in insns[1:4]
        ]

        unicorn_next_pc = step_one_arm_insn_unicorn(code, addr)
        if unicorn_next_pc != entry["expected_next_pc"]:
            raise AssertionError(
                f"Unicorn 1-step PC mismatch at 0x{addr:08x}: 0x{unicorn_next_pc:08x} != 0x{entry['expected_next_pc']:08x}"
            )

        reason = (
            "falls through into adjacent function"
            if unicorn_next_pc == addr + 4
            else f"unconditional tail-branch to 0x{unicorn_next_pc:08x}"
        )

        results.append({
            "address": f"0x{addr:08x}",
            "name": entry["name"],
            "ledger_size": ledger_size,
            "ledger_status": row["status"],
            "src_file": entry["src_file"],
            "bytes_hex": raw_bytes.hex(),
            "disassembly": first_insn,
            "adjacent_disassembly": next_insns,
            "unicorn_next_pc": f"0x{unicorn_next_pc:08x}",
            "returns_to_lr": False,
            "standalone_returning_leaf": False,
            "classification": "blocked_not_standalone",
            "reason": reason,
            "continuation_target": entry["next_ledger_name"],
            "direct_callers": callers[addr],
            "pointer_refs": ptrs[addr],
        })

    report = {
        "batch": "h18_small_batch_00235df4",
        "code_sha256": code_sha256,
        "standalone_leaf_count": 0,
        "blocked_count": len(results),
        "cpp_candidates_generated": 0,
        "functions": results,
    }

    output_dir.mkdir(parents=True, exist_ok=True)
    report_path = output_dir / "h18_small_batch_00235df4_report.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Audit 0x00235df4, 0x0023de14, and 0x0024df10 for standalone returning-leaf status."
    )
    parser.add_argument(
        "--code-bin",
        type=Path,
        default=ROOT / "extracted/exefs/code.bin",
        help="Path to extracted/exefs/code.bin",
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_small_batch_00235df4",
        help="Directory to write h18_small_batch_00235df4_report.json",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    report = audit_batch(args.code_bin, args.output_dir)
    print(json.dumps(report, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
