from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_001e4afc_experiment import DEFAULT_IMAGE, FUNCTIONS, SPAN_ADDR, SPAN_ORIG_SIZE, run


def test_h18_001e4afc_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=4)

    assert result["span_address"] == hex(SPAN_ADDR)
    assert result["span_orig_size_bytes"] == SPAN_ORIG_SIZE
    assert set(result["compiled_sizes"]) == set(FUNCTIONS)
    assert all(size > 0 for size in result["compiled_sizes"].values())
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 15

    funcs = {item["function"] for item in result["direct"]["results"]}
    assert funcs == {"fn_001e4ae4", "btlUI_CalcDtor", "btlUI_DrawDown_impl"}
    assert all(
        item["passed"] and item["abi_ok"] and item["parity_ok"]
        for item in result["direct"]["results"]
    )

    assert len(result["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_001e4afc_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_001e4afc_cli_help_and_output_flags(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_001e4afc_experiment.py"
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

    cli_out = tmp_path / "cli_out"
    run_proc = subprocess.run(
        [sys.executable, str(script), "--output-dir", str(cli_out), "--cases", "1"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert run_proc.returncode == 0
    assert (cli_out / "report.json").is_file()
