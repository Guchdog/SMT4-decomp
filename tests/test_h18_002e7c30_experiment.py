from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_002e7c30_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_002e7c30_differential_and_negative_controls(tmp_path: Path) -> None:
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
        "type_0_noop",
        "type_1_dims",
        "type_2_p2a_null_dest",
        "type_2_p2a_replace_dest",
        "type_3_noop",
        "type_4_dims",
        "type_5_count_zero_early_return",
        "type_5_alloc_fresh",
        "type_5_free_and_realloc",
        "type_6_count_zero_early_return",
        "type_6_alloc_fresh",
        "type_6_free_and_realloc",
        "type_7_tlp_null_dest",
        "type_7_tlp_replace_dest",
        "type_8_noop",
        "type_9_dims",
        "type_10_default",
        "type_ffff_default",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) == 6
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_002e7c30_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_002e7c30_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_002e7c30_experiment.py"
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
