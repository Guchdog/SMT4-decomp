from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_0021ee14_experiment import DEFAULT_IMAGE, ORIG_SIZE, SPAN_ADDR, run


def test_h18_0021ee14_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=2)

    assert result["address"] == hex(SPAN_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert set(result["entry_points"]) == {
        "map_if_draw_down",
        "name_draw_down_a",
        "name_draw_down_b",
        "shop_draw_down_a",
        "shop_draw_down_b",
        "tmnl_draw_down_a",
        "tmnl_draw_down_b",
        "title_draw_down",
    }
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 24
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "map_if_state0_draw0",
        "map_if_draw1_state1_slide_in",
        "map_if_state1_transition_to_2",
        "map_if_state2_hold",
        "map_if_state3_slide_out",
        "map_if_state3_reset_to_0",
        "map_if_vm_minus1_abort",
        "map_if_2f46e4_zero_abort",
        "name_a_set_flag",
        "name_b_ready_1",
        "name_b_ready_0",
        "shop_a_set_flag",
        "shop_b_state2_nonnull",
        "shop_b_state1_null",
        "shop_b_state3_skip",
        "tmnl_a_set_flag",
        "tmnl_b_state0_skip",
        "tmnl_b_state1_draw_label",
        "tmnl_b_state98_target_only",
        "tmnl_b_state99_skip",
        "title_active_0",
        "title_active_1",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"] and case["contract_ok"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) == 12
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_0021ee14_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_0021ee14_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_0021ee14_experiment.py"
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
