"""Focused offline ARMv6K differential tests for 0x0019D62C..0x0019D650 (func_0019d62c)."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_0019d62c_experiment.py"


def test_h18_0019d62c_arm_differential(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["pinned_ptr_00225074"] == "0x19d62c"
    assert report["candidate_meta"]["slot_size"] == 36
    assert 0 < report["candidate_meta"]["compiled_size"] <= 36
    assert report["candidate_meta"]["fits_slot"] is True
    assert report["case_count"] == 300
    assert not report["failures"]
    assert all(case["pass"] and case["abi_ok"] for case in report["cases"])
    for name in (
        "swapped_operands_k1",
        "unsigned_u8_cast",
        "missing_tiebreaker",
        "wrong_byte_offsets",
    ):
        assert report["negative_controls"][name]["detected"]


def test_h18_0019d62c_cli_help_and_existing_dir(tmp_path: Path):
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
