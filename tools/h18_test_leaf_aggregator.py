#!/usr/bin/env python3
"""Reusable aggregator that audits existing tools/test_leaf_<addr>.py harnesses for a src_file."""
from __future__ import annotations

import argparse
from concurrent.futures import ThreadPoolExecutor, as_completed
import csv
import hashlib
import json
from pathlib import Path
import re
import subprocess
import sys
import time
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_FUNCTIONS_CSV = ROOT / "config/functions.csv"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
PINNED_CODE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

_ABI_RE = re.compile(r"\b(CALLEE|SP_INIT|UC_ARM_REG_R4|UC_ARM_REG_D8|abi_ok|abi_check)\b", re.IGNORECASE)
_MUTANT_RE = re.compile(r"\b(mutant|negative_control|negative control)\b", re.IGNORECASE)


def sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def discover_targets(functions_csv: Path, src_file: str) -> list[dict[str, Any]]:
    norm = src_file.replace("\\", "/")
    rows: list[dict[str, Any]] = []
    with functions_csv.open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh):
            if r["src_file"].replace("\\", "/") == norm and r["status"] == "non_matching":
                addr_int = int(r["address"], 16)
                hex8 = f"{addr_int:08x}"
                rows.append({
                    "address": f"0x{hex8}",
                    "hex8": hex8,
                    "size": int(r["size"]),
                    "name": r["name"],
                })
    rows.sort(key=lambda item: item["address"])
    return rows


def inspect_script(script_path: Path) -> tuple[bool, bool]:
    text = script_path.read_text(encoding="utf-8", errors="ignore")
    has_abi = bool(_ABI_RE.search(text))
    has_mutants = bool(_MUTANT_RE.search(text))
    return has_abi, has_mutants


def run_one(target: dict[str, Any], timeout: int) -> dict[str, Any]:
    script = ROOT / "tools" / f"test_leaf_{target['hex8']}.py"
    base = {
        "address": target["address"],
        "name": target["name"],
        "size": target["size"],
        "script": str(script.relative_to(ROOT)).replace("\\", "/") if script.exists() else None,
    }
    if not script.exists():
        return {
            **base,
            "status": "NO_SCRIPT",
            "exit_code": None,
            "duration_s": 0.0,
            "has_abi_check": False,
            "has_mutants": False,
            "summary_tail": "",
        }
    has_abi, has_mutants = inspect_script(script)
    t0 = time.monotonic()
    try:
        proc = subprocess.run(
            [sys.executable, str(script)],
            cwd=str(ROOT),
            capture_output=True,
            text=True,
            timeout=timeout,
            check=False,
        )
        duration = round(time.monotonic() - t0, 3)
        combined = (proc.stdout or "") + ("\n" + proc.stderr if proc.stderr else "")
        tail = " | ".join(line.strip() for line in combined.strip().splitlines()[-3:])[:240]
        return {
            **base,
            "status": "PASS" if proc.returncode == 0 else "FAIL",
            "exit_code": proc.returncode,
            "duration_s": duration,
            "has_abi_check": has_abi,
            "has_mutants": has_mutants,
            "summary_tail": tail,
        }
    except subprocess.TimeoutExpired as exc:
        duration = round(time.monotonic() - t0, 3)
        out = exc.stdout if isinstance(exc.stdout, str) else ""
        return {
            **base,
            "status": "TIMEOUT",
            "exit_code": None,
            "duration_s": duration,
            "has_abi_check": has_abi,
            "has_mutants": has_mutants,
            "summary_tail": out.strip()[-200:],
        }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Aggregate existing tools/test_leaf_<addr>.py harnesses")
    parser.add_argument("--src-file", required=True, help="Relative src_file path from config/functions.csv")
    parser.add_argument("--jobs", type=int, default=2, help="Max concurrent subprocesses (default: 2)")
    parser.add_argument("--timeout", type=int, default=120, help="Per-script timeout seconds (default: 120)")
    parser.add_argument("--limit", type=int, default=0, help="Optional cap on number of targets (0 = all)")
    parser.add_argument("--output", type=Path, required=True, help="Output JSON report path")
    parser.add_argument("--overwrite", action="store_true", help="Overwrite existing output JSON")
    parser.add_argument("--functions-csv", type=Path, default=DEFAULT_FUNCTIONS_CSV)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    args = parser.parse_args(argv)

    if args.jobs < 1:
        raise ValueError("--jobs must be >= 1")
    if args.output.exists() and not args.overwrite:
        raise FileExistsError(f"Output file exists (use --overwrite): {args.output}")

    code_sha = sha256_file(args.image)
    if code_sha != PINNED_CODE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {code_sha} != {PINNED_CODE_SHA256}")

    targets = discover_targets(args.functions_csv, args.src_file)
    if args.limit > 0:
        targets = targets[: args.limit]

    results: list[dict[str, Any]] = []
    with ThreadPoolExecutor(max_workers=args.jobs) as pool:
        futs = [pool.submit(run_one, t, args.timeout) for t in targets]
        for fut in as_completed(futs):
            results.append(fut.result())
    results.sort(key=lambda r: r["address"])

    counts = {"PASS": 0, "FAIL": 0, "TIMEOUT": 0, "NO_SCRIPT": 0}
    for r in results:
        counts[r["status"]] = counts.get(r["status"], 0) + 1

    report = {
        "src_file": args.src_file.replace("\\", "/"),
        "reference_sha256": code_sha,
        "jobs": args.jobs,
        "timeout_s": args.timeout,
        "limit": args.limit,
        "total_targets": len(targets),
        "counts": counts,
        "passed_bytes": sum(r["size"] for r in results if r["status"] == "PASS"),
        "total_bytes": sum(r["size"] for r in results),
        "abi_check_scripts": sum(1 for r in results if r["has_abi_check"]),
        "mutant_scripts": sum(1 for r in results if r["has_mutants"]),
        "results": results,
    }
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    print(json.dumps({
        "src_file": report["src_file"],
        "total": report["total_targets"],
        "counts": counts,
        "passed_bytes": report["passed_bytes"],
        "total_bytes": report["total_bytes"],
        "abi_check_scripts": report["abi_check_scripts"],
        "mutant_scripts": report["mutant_scripts"],
        "output": str(args.output),
    }, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
