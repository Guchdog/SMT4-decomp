"""Offline differential tests for the 0x002c4c2c (message_func_002c4c2c) candidate."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_002c4c2c_experiment.py"


def test_h18_002c4c2c_differential_and_negative_controls(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["target_address"] == "0x002c4c2c"
    assert report["original_size_bytes"] == 508
    assert report["candidate_size_bytes"] > 0
    assert report["case_count"] == 3
    assert not report["failures"]
    assert all(case["pass"] and case["abi_ok"] for case in report["cases"])
    assert all(
        case["orig_ret"] == case["cand_ret"]
        and case["orig_msg_sha256"] == case["cand_msg_sha256"]
        and case["callee_names"] == ["MESS_C", "MESS_U LEFT", "MESS_U RIGHT"]
        for case in report["cases"]
    )

    assert report["negative_controls"]["mutant_skip_zero_detected"]
    assert report["negative_controls"]["mutant_wrong_field_a38_detected"]
    assert report["negative_controls"]["mutant_wrong_right_prio_detected"]


def test_h18_002c4c2c_cli_help_output_alias_and_overwrite(tmp_path: Path):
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
    assert (existing / "differential.json").is_file()
