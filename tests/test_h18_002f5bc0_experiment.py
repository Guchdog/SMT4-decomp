"""Focused offline ARMv6K differential tests for 0x002F5BC0..0x002F5DC0 (CampCecSetting_func_002f5bc0)."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_002f5bc0_experiment.py"


def test_h18_002f5bc0_arm_differential(tmp_path: Path):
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
    assert report["orig_size"] == 512
    assert report["candidate_meta"]["compiled_size"] > 0
    assert report["case_count"] == 4
    for case in report["cases"]:
        assert case["pass"] is True
        assert case["abi_ok"] is True
        assert case["trace_ok"] is True
        assert case["memory_ok"] is True
        assert case["guard_ok"] is True
    for mutant in ("wrong_alloc_size", "wrong_table_value", "wrong_se_id", "skip_second_draw"):
        assert report["negative_controls"][mutant]["detected"] is True


def test_h18_002f5bc0_cli_help_and_existing_dir(tmp_path: Path):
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
