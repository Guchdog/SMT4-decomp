from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_001b55f0_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_001b55f0_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=4)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 22
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "state_0_flag1",
        "state_4_tbb_match",
        "state_10_unit_loop",
        "state_18_reset",
        "state_22_exit_neg1",
        "state_25_oob",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) == 5
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_001b55f0_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_001b55f0_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_001b55f0_experiment.py"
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
