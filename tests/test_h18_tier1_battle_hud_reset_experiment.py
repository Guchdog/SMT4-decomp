from __future__ import annotations

import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_tier1_battle_hud_reset_experiment import DEFAULT_IMAGE, run


def test_h18_tier1_battle_hud_reset_batch(tmp_path: Path) -> None:
    out_dir = tmp_path / "run"
    result = run(DEFAULT_IMAGE, out_dir, seed=29, random_cases=2)

    assert result["passed"] is True
    assert result["total_functions"] == 125
    assert result["passed_functions"] == 125
    assert result["skipped_functions"] == 0
    assert result["kind_counts"] == {"channel_reset_44b": 122, "flag_clear_20b": 3}
    assert all(
        r["passed"] and r["abi_ok"] and r["parity_ok"] and r["cases"] == 4
        for r in result["results"]
    )
    assert len(result["negative_controls"]) == 6
    assert all(c["detected"] for c in result["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_tier1_battle_hud_reset_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "guard"
    run(DEFAULT_IMAGE, out_dir, seed=3, random_cases=1)
    with pytest.raises(FileExistsError):
        run(DEFAULT_IMAGE, out_dir, seed=3, random_cases=1, overwrite=False)
    res = run(DEFAULT_IMAGE, out_dir, seed=3, random_cases=1, overwrite=True)
    assert res["passed"] is True


def test_h18_tier1_battle_hud_reset_cli_help(tmp_path: Path) -> None:
    script = Path(__file__).resolve().parents[1] / "tools/h18_tier1_battle_hud_reset_experiment.py"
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
