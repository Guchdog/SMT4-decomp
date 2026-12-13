from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_0025d3fc_experiment import BIN, FUNC_ADDR, ORIG_SIZE, run_differential


def test_h18_0025d3fc_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    report = run_differential(out_dir, image_path=BIN)

    assert report["target_address"] == f"0x{FUNC_ADDR:08x}"
    assert report["original_size_bytes"] == ORIG_SIZE
    assert report["candidate_size_bytes"] > 0
    assert report["case_count"] == 10
    assert report["failures"] == []
    assert all(
        c["pass"] and c["abi_ok"] and c["work_readonly_ok"]
        for c in report["cases"]
    )
    assert len(report["negative_controls"]) == 5
    assert all(report["negative_controls"].values())
    assert (out_dir / "differential.json").is_file()


def test_h18_0025d3fc_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    script = Path(__file__).resolve().parents[1] / "tools/h18_0025d3fc_experiment.py"

    first = subprocess.run(
        [sys.executable, str(script), "--output-dir", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert first.returncode == 0
    assert (out_dir / "differential.json").is_file()

    second = subprocess.run(
        [sys.executable, str(script), "--output-dir", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert second.returncode != 0

    third = subprocess.run(
        [sys.executable, str(script), "--output-dir", str(out_dir), "--overwrite"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert third.returncode == 0


def test_h18_0025d3fc_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_0025d3fc_experiment.py"
    out_dir = tmp_path / "help_should_not_exist"
    proc = subprocess.run(
        [sys.executable, str(script), "--output", str(out_dir), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    assert "--output-dir" in proc.stdout
    assert "--output" in proc.stdout
    assert "--overwrite" in proc.stdout
    assert not out_dir.exists()
