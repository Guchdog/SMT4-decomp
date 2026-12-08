from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_0010a588_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_0010a588_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=4)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["rodata_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 8
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "count_zero",
        "count_one",
        "count_six_caller",
        "count_multi",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_0010a588_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_0010a588_cli_help_and_output_dir(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_0010a588_experiment.py"
    help_proc = subprocess.run(
        [sys.executable, str(script), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert help_proc.returncode == 0
    assert "--output-dir" in help_proc.stdout
    assert "--output" in help_proc.stdout
    assert "--overwrite" in help_proc.stdout

    cli_out = tmp_path / "cli_out"
    run_proc = subprocess.run(
        [sys.executable, str(script), "--output-dir", str(cli_out), "--cases", "1"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert run_proc.returncode == 0
    assert (cli_out / "report.json").is_file()
