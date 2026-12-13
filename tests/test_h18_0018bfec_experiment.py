from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_0018bfec_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_0018bfec_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=2)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 43
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "work_null",
        "vm_not_ready",
        "state_invalid_20",
        "state_0_ready",
        "state_1_digits_mode0",
        "state_5_exp_tick",
        "state_5_skip_levelup",
        "state_11_sub0_init",
        "state_11_sub2_subids",
        "state_13_sub3_add_skill",
        "state_14_sub3_replace",
        "state_15_sub0_mutate",
        "state_18_sub0_fallthrough",
        "state_18_sub2_gauge",
        "state_19_finish",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) == 6
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_0018bfec_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_0018bfec_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_0018bfec_experiment.py"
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
