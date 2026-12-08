from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_00160e90_family_experiment import DEFAULT_IMAGE, VARIANTS, run


def test_h18_00160e90_family_differential_and_negative_controls(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, cases=2)

    assert result["passed"] is True
    assert len(result["variants"]) == 3
    assert [v["name"] for v in result["variants"]] == [v["name"] for v in VARIANTS]

    for variant in result["variants"]:
        assert variant["passed"] is True
        assert variant["orig_size_bytes"] == 3776
        assert variant["candidate_size_bytes"] > 0
        assert variant["cases"] == 8
        labels = {case["label"] for case in variant["results"]}
        assert {
            "cols32_rows4_gradient",
            "cols32_rows8_edges",
            "cols64_rows4_multi_group",
            "cols96_rows8_multi_strip",
            "cols32_rows4_thresholds_zero",
            "cols64_rows4_thresholds_max",
        } <= labels
        assert all(
            case["passed"] and case["abi_ok"] and case["parity_ok"] and case["guard_ok"]
            for case in variant["results"]
        )

    assert len(result["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_00160e90_family_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_00160e90_family_cli_help() -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_00160e90_family_experiment.py"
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
