from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_003ab770_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_003ab770_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=6)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 6
    assert all(case["passed"] and case["abi_ok"] and case["parity_ok"] for case in result["direct"]["results"])
    assert all(case["callee_count"] == 17 for case in result["direct"]["results"])
    assert len(result["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_003ab770_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=2)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=2, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=2, overwrite=True)
    assert res["passed"] is True


def test_h18_003ab770_cli_help() -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_003ab770_experiment.py"
    proc = subprocess.run(
        [sys.executable, str(script), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    assert "--output-dir" in proc.stdout
    assert "--overwrite" in proc.stdout
