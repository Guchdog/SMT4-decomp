from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_002c684c_experiment import (
    DEFAULT_IMAGE,
    FUNC_ADDR,
    LEDGER_SIZE,
    ORIG_SIZE,
    run,
)


def test_h18_002c684c_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=4)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["ledger_size_bytes"] == LEDGER_SIZE
    assert result["trailing_veneer_bytes"] == 8
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 11
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "size_zero",
        "size_small_1",
        "size_small_13",
        "size_aligned_100",
        "size_aligned_1000",
        "size_large_16m",
        "size_max_u32_oom",
    } <= labels
    assert all(
        case["passed"]
        and case["abi_ok"]
        and case["r0_parity"]
        and case["arg_parity"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_002c684c_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_002c684c_cli_help() -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_002c684c_experiment.py"
    proc = subprocess.run(
        [sys.executable, str(script), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    assert "--output-dir" in proc.stdout
    assert "--output" in proc.stdout
    assert "--overwrite" in proc.stdout
