"""Pytest coverage for the generic per-TU verifier (tools/h18_verify_tu.py)."""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "tools/h18_verify_tu.py"


def test_help() -> None:
    proc = subprocess.run(
        [sys.executable, str(TOOL), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    for flag in ("--src", "--addrs", "--seed", "--cases", "--mutants", "--output", "--overwrite"):
        assert flag in proc.stdout


def test_verify_battle_hud_reset_batch(tmp_path: Path) -> None:
    out_dir = tmp_path / "hud_reset"
    proc = subprocess.run(
        [
            sys.executable,
            str(TOOL),
            "--src",
            "src/ui/battle_hud_reset_batch.cpp",
            "--cases",
            "4",
            "--mutants",
            "5",
            "--output",
            str(out_dir),
            "--overwrite",
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc.stderr + proc.stdout
    report = json.loads((out_dir / "report.json").read_text(encoding="utf-8"))
    assert report["passed"] is True
    assert report["total_entries"] > 0
    assert report["verified_count"] > 0
    assert report["verified_count"] + report["deferred_count"] == report["total_entries"]
    assert len(report["negative_controls"]) == 5
    assert all(c["detected"] for c in report["negative_controls"])
    assert report["reference_sha256"] == "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"


def test_addr_filter_and_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "filtered"
    first = subprocess.run(
        [
            sys.executable,
            str(TOOL),
            "--src",
            "src/engine/leaf_batch20_b.cpp",
            "--addrs",
            "0x002003f8",
            "--cases",
            "3",
            "--mutants",
            "0",
            "--output",
            str(out_dir),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert first.returncode == 0, first.stderr + first.stdout
    report = json.loads((out_dir / "report.json").read_text(encoding="utf-8"))
    assert report["total_entries"] == 1
    second = subprocess.run(
        [
            sys.executable,
            str(TOOL),
            "--src",
            "src/engine/leaf_batch20_b.cpp",
            "--addrs",
            "0x002003f8",
            "--output",
            str(out_dir),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert second.returncode != 0
