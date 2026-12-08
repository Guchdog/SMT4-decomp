"""Focused offline ARMv6K differential tests for AsdSaveCommon_func_002104e8 (0x002104E8..0x002105B0) and trailing helper (0x002105B0..0x002105F4)."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_002104e8_experiment.py"


def test_h18_002104e8_arm_differential(tmp_path: Path):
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
    assert report["orig_size"] == 200
    assert report["orig_helper_size"] == 68
    assert report["ledger_size"] == 268
    assert report["candidate_meta"]["compiled_size"] > 0
    assert report["helper_meta"]["compiled_size"] > 0
    assert report["case_count"] == 3
    assert report["helper_case_count"] == 4

    for case in report["cases"]:
        assert case["pass"] is True
        assert case["abi_ok"] is True
        assert case["r0_ok"] is True
        assert case["trace_ok"] is True
        assert case["buffer_ok"] is True
        assert case["guard_ok"] is True

    for hcase in report["helper_cases"]:
        assert hcase["pass"] is True
        assert hcase["abi_ok"] is True
        assert hcase["r0_ok"] is True
        assert hcase["trace_ok"] is True

    for mutant in (
        "wrong_header_size",
        "skip_free",
        "wrong_total_size",
        "wrong_return",
        "helper_wrong_bound",
        "helper_skip_callback",
    ):
        assert report["negative_controls"][mutant]["detected"] is True


def test_h18_002104e8_cli_help_and_existing_dir(tmp_path: Path):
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
