from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_002c4710_experiment import (
    DEFAULT_IMAGE,
    FUNC_ADDR,
    LEDGER_SIZE,
    ORIG_SIZE,
    run,
)


def test_h18_002c4710_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=3)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["ledger_size_bytes"] == LEDGER_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 23
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "entries_null",
        "index_equal_count",
        "index_gt_count",
        "parse_zero_fresh",
        "info_alloc_null_parse_zero",
        "reload_with_cleanup",
        "multi_chunk_3_glyphs",
        "format_0",
        "format_6",
        "format_8",
        "format_9",
        "format_11",
        "format_12",
    } <= labels
    assert all(
        case["passed"]
        and case["abi_ok"]
        and case["r0_parity"]
        and case["call_parity"]
        and case["mem_parity"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) == 3
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_002c4710_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_002c4710_cli_help() -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_002c4710_experiment.py"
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
