from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_00286c5c_experiment import (
    DEFAULT_IMAGE,
    FUNC_ADDR,
    LEDGER_SIZE,
    ORIG_SIZE,
    run,
)


def test_h18_00286c5c_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=3)

    assert result["address"] == hex(FUNC_ADDR)
    assert result["orig_size_bytes"] == ORIG_SIZE
    assert result["ledger_size_bytes"] == LEDGER_SIZE
    assert result["candidate_size_bytes"] > 0
    assert result["passed"] is True
    assert result["direct"]["passed"] is True
    assert result["direct"]["cases"] == 17
    labels = {case["label"] for case in result["direct"]["results"]}
    assert {
        "empty_string_no_free",
        "empty_string_free_and_layout_loop",
        "primary_basic_glyphs",
        "zero_code_primary_subst",
        "missing_glyph_and_special_code",
        "terminator_ffff_stops_loop",
        "escape_secondary_and_reset",
        "escape_secondary_null_font2",
        "state_tertiary_and_reset",
        "state_tertiary_null_font3",
        "control_newline_and_copy1",
        "control_copy4_and_copy2",
        "control_table_lookup",
        "zero_count_after_nonempty",
    } <= labels
    assert all(
        case["passed"]
        and case["abi_ok"]
        and case["call_parity"]
        and case["mem_parity"]
        for case in result["direct"]["results"]
    )
    assert len(result["negative_controls"]) == 3
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_00286c5c_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_00286c5c_cli_help() -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_00286c5c_experiment.py"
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
