#!/usr/bin/env python3
"""Truthful ledger sync helper for verified de-nakeded functions.

Reads one or more `h18_verify_tu.py` `report.json` files and updates
`config/functions.csv` ONLY for functions verified in those reports:
  - If `exact_bytes_match` is `False` and CSV currently says `matching`,
    change status to `non_matching`.
  - If `exact_bytes_match` is `True`, preserve `matching`.
  - Deferred/unverified functions are never modified.

Defaults to `--dry-run`; pass `--apply` to write the CSV atomically.
"""
from __future__ import annotations

import argparse
import csv
import glob
import io
import json
import os
import tempfile
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_CSV = ROOT / "config/functions.csv"


def _norm_addr(addr: str | int) -> str:
    val = int(addr, 16) if isinstance(addr, str) else int(addr)
    return f"0x{val:08x}"


def expand_report_paths(patterns: list[str]) -> list[Path]:
    paths: list[Path] = []
    seen: set[Path] = set()
    for pat in patterns:
        matches = sorted(glob.glob(pat, recursive=True))
        if not matches and Path(pat).is_file():
            matches = [pat]
        for m in matches:
            p = Path(m).resolve()
            if p.is_file() and p not in seen:
                seen.add(p)
                paths.append(p)
    return paths


def collect_verified_outcomes(report_paths: list[Path]) -> dict[str, dict[str, Any]]:
    """Map normalized `0xXXXXXXXX` address -> `{exact_bytes_match, name, report}`."""
    outcomes: dict[str, dict[str, Any]] = {}
    for rp in report_paths:
        data = json.loads(rp.read_text(encoding="utf-8"))
        # Support both `h18_verify_tu.py` (`per_function`) and `sweep_summary.json` (`report_path`).
        if "per_function" not in data and data.get("report_path"):
            nested = Path(data["report_path"])
            if not nested.is_absolute():
                nested = (ROOT / nested).resolve()
            if nested.is_file():
                data = json.loads(nested.read_text(encoding="utf-8"))
        for rec in data.get("per_function", []):
            is_verified = rec.get("status") in ("verified", "PASS") or rec.get("passed") is True
            if not is_verified:
                continue
            key = _norm_addr(rec["address"])
            exact = bool(rec.get("exact_bytes_match", False))
            if key in outcomes:
                # If any report records a byte mismatch, stay truthful and mark non-exact.
                outcomes[key]["exact_bytes_match"] = outcomes[key]["exact_bytes_match"] and exact
            else:
                outcomes[key] = {
                    "exact_bytes_match": exact,
                    "name": rec.get("name", ""),
                    "report": str(rp),
                }
    return outcomes


def sync_ledger(
    csv_path: Path,
    report_paths: list[Path],
    *,
    apply: bool = False,
) -> dict[str, Any]:
    outcomes = collect_verified_outcomes(report_paths)
    raw = csv_path.read_text(encoding="utf-8")
    newline = "\r\n" if "\r\n" in raw else "\n"
    reader = csv.DictReader(io.StringIO(raw))
    fieldnames = list(reader.fieldnames or [])
    rows = list(reader)

    changed: list[dict[str, str]] = []
    preserved_matching = 0
    already_non_matching = 0
    unmatched_addrs = set(outcomes.keys())

    for row in rows:
        key = _norm_addr(row["address"])
        if key not in outcomes:
            continue
        unmatched_addrs.discard(key)
        info = outcomes[key]
        cur_status = row["status"]
        if info["exact_bytes_match"]:
            if cur_status == "matching":
                preserved_matching += 1
        else:
            if cur_status == "matching":
                row["status"] = "non_matching"
                changed.append(
                    {
                        "address": row["address"],
                        "name": row["name"],
                        "old_status": cur_status,
                        "new_status": "non_matching",
                    }
                )
            elif cur_status == "non_matching":
                already_non_matching += 1

    if apply and changed:
        buf = io.StringIO()
        writer = csv.DictWriter(buf, fieldnames=fieldnames, lineterminator=newline)
        writer.writeheader()
        writer.writerows(rows)
        fd, tmp_name = tempfile.mkstemp(prefix=".functions_sync_", suffix=".csv", dir=csv_path.parent)
        try:
            with os.fdopen(fd, "w", encoding="utf-8", newline="") as fh:
                fh.write(buf.getvalue())
            os.replace(tmp_name, csv_path)
        except Exception:
            if os.path.exists(tmp_name):
                os.unlink(tmp_name)
            raise

    return {
        "csv": str(csv_path),
        "applied": bool(apply and changed),
        "reports_read": len(report_paths),
        "verified_funcs_seen": len(outcomes),
        "changed_count": len(changed),
        "preserved_matching": preserved_matching,
        "already_non_matching": already_non_matching,
        "unmatched_in_csv": sorted(unmatched_addrs),
        "changes": changed,
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--reports",
        nargs="+",
        required=True,
        help="Report JSON paths or globs produced by tools/h18_verify_tu.py",
    )
    parser.add_argument("--csv", type=Path, default=DEFAULT_CSV)
    parser.add_argument("--apply", action="store_true", help="Atomically update the CSV (default: dry-run)")
    args = parser.parse_args()

    report_paths = expand_report_paths(args.reports)
    csv_path = args.csv if args.csv.is_absolute() else (ROOT / args.csv)
    summary = sync_ledger(csv_path, report_paths, apply=args.apply)
    print(json.dumps(summary, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
