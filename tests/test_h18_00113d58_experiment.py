from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_00113d58_experiment import DEFAULT_IMAGE, FUNC_ADDR, ORIG_SIZE, run


def test_h18_00113d58_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=4)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 14
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "clean_exit_immediate",
        "idle_sleep_then_exit",
        "state0_read_mode_default_and_cb",
        "state0_read_mode_0x10_prealloc_buf",
        "state0_read_modes_1_and_0x11",
        "state0_open_error_path",
        "state0_read_error_path",
        "state3_promote_and_cancel_cb",
        "state4_5_unlink_and_pending_queue",
        "state1_and_state2_noop_advance",
    } <= labels
    assert all(
        case["passed"] and case["abi_ok"] and case["parity_ok"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_00113d58_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_00113d58_cli_help() -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_00113d58_experiment.py"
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
