"""Offline differential tests for the 0x00249FAC (EftLoadFile_func_00249fac) candidate."""
import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
RUNNER = ROOT / "tools/h18_00249fac_experiment.py"


def test_h18_00249fac_differential_and_negative_controls(tmp_path: Path):
    output_dir = tmp_path / "run-001"
    result = subprocess.run(
        [sys.executable, str(RUNNER), "--output-dir", str(output_dir)],
        cwd=ROOT,
        capture_output=True,
        text=True,
    )
    assert result.returncode == 0, result.stdout + result.stderr
    report = json.loads((output_dir / "differential.json").read_text(encoding="utf-8"))
    assert report["target_address"] == "0x00249fac"
    assert report["original_size_bytes"] == 2144
    assert report["candidate_size_bytes"] > 0
    assert report["case_count"] == 12
    assert not report["failures"]
    assert all(case["pass"] and case["abi_ok"] for case in report["cases"])

    by_name = {case["name"]: case for case in report["cases"]}
    assert by_name["bad_magic_xer"]["orig_ret"] == 0xFF
    assert by_name["bad_magic_xer"]["cand_ret"] == 0xFF
    assert by_name["v1_2_pre_v4_convert_type3_and_colors"]["cand_ret"] == 100
    assert by_name["v1_4_v4_stride_multi_sub_suffixes"]["cand_ret"] == 200
    assert by_name["v1_5_odd_count_bit3_clear"]["cand_ret"] == 301

    assert report["negative_controls"]["mutant_bad_magic_returns_zero_detected"]
    assert report["negative_controls"]["mutant_wrong_color_scale_detected"]
    assert report["negative_controls"]["mutant_skip_suffix_strip_detected"]


def test_h18_00249fac_cli_help_output_alias_and_overwrite(tmp_path: Path):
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
