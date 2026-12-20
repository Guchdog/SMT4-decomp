"""Pytest coverage for Tier 1 Batch P (src/engine/asd_texture.cpp) differential runner."""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_tier1_asd_texture_experiment.py"


def test_runner_help() -> None:
    proc = subprocess.run(
        [sys.executable, str(RUNNER), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    assert "--output" in proc.stdout
    assert "--seed" in proc.stdout


def test_batch_report_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "asd_texture"
    proc = subprocess.run(
        [sys.executable, str(RUNNER), "--output", str(out_dir), "--overwrite"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc.stderr + proc.stdout
    report = json.loads((out_dir / "report.json").read_text(encoding="utf-8"))
    assert report["passed"] is True
    assert report["total_entries"] == 10
    assert report["passed_count"] >= 5
    assert report["passed_count"] + report["skipped_count"] == 10
    assert report["total_differential_cases"] == 40
    assert len(report["negative_controls"]) == 5
    assert all(c["detected"] for c in report["negative_controls"])
    assert all(r["abi_ok"] for r in report["results"])


def test_batch_rejects_existing_output_without_overwrite(tmp_path: Path) -> None:
    out_dir = tmp_path / "asd_texture_once"
    first = subprocess.run(
        [sys.executable, str(RUNNER), "--output", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert first.returncode == 0, first.stderr + first.stdout
    second = subprocess.run(
        [sys.executable, str(RUNNER), "--output", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert second.returncode != 0
