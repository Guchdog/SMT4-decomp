from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_002fdfb8_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_002fdfb8_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=4)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 8

    by_label = {case["label"]: case for case in result["direct"]["results"]}
    assert {
        "load_mode_nonzero",
        "load_mode_zero_row_has_true",
        "load_mode_zero_row_has_false",
        "boundary_max_s16",
    } <= set(by_label)

    # Verify VFP float bit-exactness (0.33f = 0x3ea8f5c3, not 1.0f/3.0f) and s16 sign-extension (-42)
    neg_case = by_label["load_mode_zero_row_has_true"]
    assert neg_case["fields"]["field_18_hex"] == "0x3ea8f5c3"
    assert neg_case["fields"]["field_20_hex"] == "0x3f800000"
    assert neg_case["fields"]["field_24_hex"] == "0x3f800000"
    assert neg_case["fields"]["field_28_hex"] == "0x00000000"
    assert neg_case["fields"]["field_40"] == 0xFFFFFFD6

    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"] and case["r0_parity"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_002fdfb8_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_002fdfb8_cli_help() -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_002fdfb8_experiment.py"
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
