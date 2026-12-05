"""Focused acceptance checks for the bounded 0x002e0e5c adapter harness."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_002e0e5c_experiment.py"


def test_h18_002e0e5c_arm_differential(tmp_path: Path):
    output_dir = tmp_path / "run-002"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["case_count"] == 30
    assert len(report["wrapper_cases"]) == 4
    assert not report["failures"]
    assert all(case["pass"] for case in report["cases"] + report["wrapper_cases"])
    for case in report["cases"] + report["wrapper_cases"]:
        for side in ("original_state", "candidate_state"):
            state = case.get(side)
            if state is not None:
                assert state["sp_restored"]
                assert state["callee_saved_restored"]
                assert state["continuation_reached"]
                assert state["input_immutable"]
    assert report["fallback_fixture"]["distinct"]
    assert report["negative_controls"]["wrong_null_fallback_selector_detected"]
    assert report["negative_controls"]["wrong_lane_shift_executable_mutant_detected"]
    assert report["negative_controls"]["omit_table127_executable_mutant_detected"]


def test_h18_002e0e5c_experiment_help_and_existing_dir(tmp_path: Path):
    help_target = tmp_path / "should-not-exist"
    help_res = subprocess.run(
        [sys.executable, str(RUNNER), "--help", "--output-dir", str(help_target)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert help_res.returncode == 0, help_res.stdout + help_res.stderr
    assert "--output-dir" in help_res.stdout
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
