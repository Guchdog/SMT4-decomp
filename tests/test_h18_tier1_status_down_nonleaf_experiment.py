"""Tests for Tier 1 Batch O (31 non-leaf StatusDown_* functions from status_down.cpp)."""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

import pytest

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_tier1_status_down_nonleaf_experiment.py"


def test_cli_help() -> None:
    proc = subprocess.run([sys.executable, str(RUNNER), "--help"], capture_output=True, text=True, check=False)
    assert proc.returncode == 0
    assert "--output" in proc.stdout
    assert "--overwrite" in proc.stdout


def test_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "existing"
    out_dir.mkdir()
    proc = subprocess.run(
        [sys.executable, str(RUNNER), "--output", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode != 0
    assert "overwrite" in (proc.stderr + proc.stdout).lower()


def test_batch_o_report_and_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    proc = subprocess.run(
        [sys.executable, str(RUNNER), "--output", str(out_dir), "--overwrite", "--seed", "42"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc.stderr + proc.stdout
    report = json.loads((out_dir / "report.json").read_text(encoding="utf-8"))
    assert report["total_targets"] == 31
    assert report["passed_count"] == 28
    assert report["deferred_count"] == 3
    assert report["passed_orig_bytes"] == 9088
    assert report["negative_controls_caught"] == 5
    assert len(report["negative_controls"]) == 5
    assert all(c["caught"] for c in report["negative_controls"])
    assert report["passed_count"] + report["deferred_count"] == report["total_targets"]
