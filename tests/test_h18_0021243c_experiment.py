from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_0021243c_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_0021243c_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=2)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 15
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "null_work_early_return",
        "state_17_gt4_early_return",
        "state_0b_early_return",
        "state_0d_ne8_early_return",
        "val_2e8_7_and_322_nz_early_return",
        "flag42_nz_case6_direct",
        "flag42_nz_case10_all_active",
        "flag42_zero_case4_arrows_b66c2",
        "flag42_zero_case8_b66c5_page1",
        "flag42_zero_case2_offset_and_case14_fade",
        "flag42_zero_case2_1c35b8",
        "flag42_zero_case3_fixed_anim",
        "flag42_zero_case19_b66c6",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"]
        for case in result["direct"]["results"]
    )
    assert any(case["callee_count"] > 0 for case in result["direct"]["results"])
    assert len(result["negative_controls"]) == 5
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_0021243c_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_0021243c_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_0021243c_experiment.py"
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
