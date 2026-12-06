"""Offline differential tests for the 0x001d2744 (btlUnit_Init) candidate."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_001d2744_experiment.py"


def test_h18_001d2744_differential_and_negative_controls(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr

    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["target_address"] == "0x001d2744"
    assert report["target_name"] == "btlUnit_Init"
    assert report["original_size_bytes"] == 644
    assert report["candidate_size_bytes"] > 0
    assert report["case_count"] == 5
    assert report["passed"] is True
    assert not report["failures"]
    assert all(
        case["pass"] and case["abi_ok"] and case["calls_match"] and case["mem_match"]
        for case in report["cases"]
    )

    assert report["negative_controls"]["mutant_skip_drawup_task_detected"] is True
    assert report["negative_controls"]["mutant_wrong_unit_type_tag_detected"] is True
    assert report["negative_controls"]["mutant_swap_list_node_vtables_detected"] is True


def test_h18_001d2744_cli_help_output_alias_and_overwrite(tmp_path: Path):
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
