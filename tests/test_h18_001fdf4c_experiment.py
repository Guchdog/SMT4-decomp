from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_001fdf4c_experiment import DEFAULT_IMAGE, ORIG_SIZE, SPAN_ADDR, run


def test_h18_001fdf4c_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=2)

    assert result["address"] == hex(SPAN_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert set(result["entry_points"]) == {
        "mikado_draw_up",
        "name_draw_up",
        "qc_draw_up_0",
        "qc_draw_up_1",
        "qc_draw_up_2",
        "shop_draw_up",
        "tmnl_draw_up",
    }
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 34
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "mikado_state0_alloc_ok",
        "mikado_state0_alloc_fail",
        "mikado_state1_stay",
        "mikado_state1_advance",
        "mikado_state2_free_ui",
        "mikado_state2_null_ui",
        "mikado_state2_cleared_in_cb",
        "mikado_state3_returns_neg1",
        "name_flag_0",
        "name_flag_1",
        "qc0_nonnull_obj",
        "qc0_null_obj",
        "qc1_mode3_nonnull",
        "qc1_mode2_skip",
        "qc2_nonnull_obj",
        "shop_state2_nonnull",
        "shop_state3_skip",
        "tmnl_state0_inactive",
        "tmnl_state99_inactive",
        "tmnl_state1_all_slots_dirty0_diff",
        "tmnl_state98_sparse_dirty1_same",
        "tmnl_state5_same_dirty0",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"] and case["contract_ok"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) == 10
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_001fdf4c_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_001fdf4c_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_001fdf4c_experiment.py"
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
