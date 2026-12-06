"""Focused offline ARMv6K differential tests for 0x002D7410..0x002D7804 (CampCecView_func_002d7410)."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_002d7410_experiment.py"


def test_h18_002d7410_arm_differential(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["passed"] is True
    assert not report["failures"]
    assert report["orig_size"] == 1012
    assert report["candidate_meta"]["compiled_size"] > 0
    assert report["case_count"] == 4
    by_name = {case["name"]: case for case in report["cases"]}
    assert set(by_name) == {
        "cold_zero_rows_sprite_1",
        "cold_mixed_rows_sprite_1",
        "warm_mixed_rows_sprite_0",
        "warm_all_rows_sprite_1",
    }
    for case in report["cases"]:
        assert case["pass"] is True
        assert case["abi_ok"] is True
        assert case["trace_ok"] is True
        assert case["memory_ok"] is True
        assert case["guard_ok"] is True

    assert by_name["cold_zero_rows_sprite_1"]["visible_count"] == 0
    assert by_name["cold_mixed_rows_sprite_1"]["visible_count"] == 4
    assert by_name["warm_mixed_rows_sprite_0"]["visible_count"] == 3
    assert by_name["warm_all_rows_sprite_1"]["visible_count"] == 12

    for mutant in (
        "wrong_alloc_size",
        "wrong_grid_b_default",
        "skip_visible_count",
        "wrong_se_id",
    ):
        assert report["negative_controls"][mutant]["detected"] is True


def test_h18_002d7410_cli_help_and_existing_dir(tmp_path: Path):
    help_target = tmp_path / "should-not-exist"
    help_res = subprocess.run(
        [sys.executable, str(RUNNER), "--help", "--output", str(help_target)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert help_res.returncode == 0, help_res.stdout + help_res.stderr
    assert "--output-dir" in help_res.stdout
    assert "--overwrite" in help_res.stdout
    assert not help_target.exists()

    existing = tmp_path / "existing"
    existing.mkdir()
    dup_res = subprocess.run(
        [sys.executable, str(RUNNER), "--output", str(existing)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert dup_res.returncode != 0
    assert "already exists" in dup_res.stderr

    overwrite_res = subprocess.run(
        [sys.executable, str(RUNNER), "--output", str(existing), "--overwrite"],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert overwrite_res.returncode == 0, overwrite_res.stdout + overwrite_res.stderr
