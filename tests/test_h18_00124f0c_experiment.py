"""Focused offline ARMv6K differential and caller-composition tests for 0x00124F0C (func_00124f0c)."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_00124f0c_experiment.py"


def test_h18_00124f0c_arm_differential_and_caller(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["candidate_meta"]["slot_size"] == 156
    assert report["candidate_meta"]["compiled_size"] > 0
    assert report["leaf_case_count"] == 260
    assert report["caller_case_count"] == 60
    assert not report["failures"]
    assert all(case["pass"] and case["abi_ok"] for case in report["leaf_cases"])
    assert all(case["pass"] for case in report["caller_cases"])
    assert report["short_circuit_check"]["pass"]
    assert report["short_circuit_check"]["original_active_slot_reads"] == [0, 1]
    assert report["short_circuit_check"]["candidate_active_slot_reads"] == [0, 1]
    for name in ("missing_alias_8_to_4", "missing_alias_9_to_3", "wrong_active_offset"):
        assert report["negative_controls"][name]["detected"]


def test_h18_00124f0c_cli_help_and_existing_dir(tmp_path: Path):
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
        [sys.executable, str(RUNNER), "--output-dir", str(existing)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert dup_res.returncode != 0
    assert "already exists" in dup_res.stderr

    overwrite_res = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(existing), "--overwrite"],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert overwrite_res.returncode == 0, overwrite_res.stdout + overwrite_res.stderr
