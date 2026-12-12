"""Offline differential tests for the 0x00263408 (AsdListBox_func_00263408) candidate."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_00263408_experiment.py"


def test_h18_00263408_differential_and_negative_controls(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["target_address"] == "0x00263408"
    assert report["original_size_bytes"] == 300
    assert report["candidate_size_bytes"] > 0
    assert report["case_count"] == 4
    assert not report["failures"]
    assert all(case["pass"] and case["abi_ok"] for case in report["cases"])
    assert all(
        case["orig_ret"] == case["cand_ret"]
        and case["orig_widget_sha256"] == case["cand_widget_sha256"]
        for case in report["cases"]
    )
    assert report["cases"][2]["orig_ret"] == "0x00000000"
    assert report["cases"][0]["callee_addrs"] == [
        "0x002c4b84",
        "0x002c5978",
        "0x002bf41c",
        "0x002c4460",
        "0x00296f18",
        "0x00296ef8",
    ]
    assert report["cases"][1]["callee_addrs"] == [
        "0x002c4b84",
        "0x002c5978",
        "0x002bf41c",
        "0x00296f18",
        "0x00296ef8",
    ]
    assert report["cases"][2]["callee_addrs"] == ["0x002c4b84"]

    assert report["negative_controls"]["mutant_skip_null_check_detected"]
    assert report["negative_controls"]["mutant_skip_attach_detected"]
    assert report["negative_controls"]["mutant_wrong_field_38_detected"]


def test_h18_00263408_cli_help_output_alias_and_overwrite(tmp_path: Path):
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
