"""Pytest coverage for tools/h18_sync_denaked_ledger.py."""
from __future__ import annotations

import csv
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "tools/h18_sync_denaked_ledger.py"


def _write_sample(tmp_path: Path) -> tuple[Path, Path]:
    csv_path = tmp_path / "functions.csv"
    with csv_path.open("w", encoding="utf-8", newline="") as fh:
        w = csv.DictWriter(
            fh, fieldnames=["address", "size", "status", "category", "name", "src_file"]
        )
        w.writeheader()
        w.writerow({"address": "0x00100000", "size": "16", "status": "matching", "category": "e", "name": "fn_diff", "src_file": "src/a.cpp"})
        w.writerow({"address": "0x00100010", "size": "16", "status": "matching", "category": "e", "name": "fn_exact", "src_file": "src/a.cpp"})
        w.writerow({"address": "0x00100020", "size": "16", "status": "matching", "category": "e", "name": "fn_deferred", "src_file": "src/a.cpp"})
        w.writerow({"address": "0x00100030", "size": "16", "status": "non_matching", "category": "e", "name": "fn_already_nm", "src_file": "src/a.cpp"})

    report_path = tmp_path / "report.json"
    report_path.write_text(
        json.dumps(
            {
                "passed": True,
                "per_function": [
                    {"address": "0x100000", "name": "fn_diff", "status": "verified", "exact_bytes_match": False},
                    {"address": "0x100010", "name": "fn_exact", "status": "verified", "exact_bytes_match": True},
                    {"address": "0x100020", "name": "fn_deferred", "status": "deferred", "exact_bytes_match": False},
                    {"address": "0x100030", "name": "fn_already_nm", "status": "verified", "exact_bytes_match": False},
                ],
            }
        ),
        encoding="utf-8",
    )
    return csv_path, report_path


def test_dry_run_makes_no_edits(tmp_path: Path) -> None:
    csv_path, report_path = _write_sample(tmp_path)
    before = csv_path.read_text(encoding="utf-8")
    proc = subprocess.run(
        [sys.executable, str(TOOL), "--reports", str(report_path), "--csv", str(csv_path)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc.stderr
    summary = json.loads(proc.stdout)
    assert summary["applied"] is False
    assert summary["changed_count"] == 1
    assert summary["preserved_matching"] == 1
    assert summary["already_non_matching"] == 1
    assert summary["changes"][0]["address"] == "0x00100000"
    assert csv_path.read_text(encoding="utf-8") == before


def test_apply_updates_only_non_exact_verified_rows(tmp_path: Path) -> None:
    csv_path, report_path = _write_sample(tmp_path)
    proc = subprocess.run(
        [sys.executable, str(TOOL), "--reports", str(report_path), "--csv", str(csv_path), "--apply"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc.stderr
    summary = json.loads(proc.stdout)
    assert summary["applied"] is True
    assert summary["changed_count"] == 1

    rows = {r["address"]: r["status"] for r in csv.DictReader(csv_path.open(encoding="utf-8"))}
    assert rows["0x00100000"] == "non_matching"
    assert rows["0x00100010"] == "matching"
    assert rows["0x00100020"] == "matching"
    assert rows["0x00100030"] == "non_matching"
