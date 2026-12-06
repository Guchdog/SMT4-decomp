"""Offline differential tests for the 0x0027B8CC (script_vm_func_0027b8cc) candidate."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_0027b8cc_experiment.py"


def test_h18_0027b8cc_differential_and_negative_controls(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["target_address"] == "0x0027b8cc"
    assert report["original_size_bytes"] == 3444
    assert report["candidate_size_bytes"] > 0
    assert report["case_count"] == 9
    assert report["passed"] is True
    assert not report["failures"]
    assert all(case["pass"] and case["abi_ok"] for case in report["cases"])

    by_name = {case["name"]: case for case in report["cases"]}
    assert by_name["empty_entries"]["draw_count"] == 0
    assert by_name["poly_na_type1_case9_and_vfp"]["draw_count"] == 10
    assert by_name["list_b_kskip_and_kcolor"]["draw_count"] == 2

    neg = report["negative_controls"]
    assert neg["mutant_omit_na_case9"]["detected"] is True
    assert neg["mutant_na_s0_out_b"]["detected"] is True
    assert neg["mutant_kskip_falls_through"]["detected"] is True
    assert neg["mutant_wrong_s6_zero"]["detected"] is True


def test_h18_0027b8cc_cli_help_output_alias_and_overwrite(tmp_path: Path):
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
