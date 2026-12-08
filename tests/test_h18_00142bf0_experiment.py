import json
import subprocess
import sys
from pathlib import Path

from tools.h18_00142bf0_experiment import ROOT, SPAN_SIZE, run, verify_reference


def test_verify_reference_matches_pinned_code():
    image = verify_reference(ROOT / "extracted/exefs/code.bin")
    assert len(image) == 3_633_152


def test_cli_help_exits_zero():
    proc = subprocess.run(
        [sys.executable, str(ROOT / "tools/h18_00142bf0_experiment.py"), "--help"],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    assert "--output-dir" in proc.stdout
    assert "--output" in proc.stdout
    assert "--overwrite" in proc.stdout


def test_differential_runner_and_negative_controls(tmp_path: Path):
    out_dir = tmp_path / "run_out"
    report = run(ROOT / "extracted/exefs/code.bin", out_dir, overwrite=False)
    assert report["passed"] is True
    assert report["span_size"] == SPAN_SIZE
    assert report["candidate_size"] > 0
    assert len(report["cases"]) == 15
    assert {case["screen"] for case in report["cases"]} == {0, 1, 2, 3}
    assert all(case["passed"] for case in report["cases"])
    assert all(case["abi_ok"] for case in report["cases"])
    assert {item["name"] for item in report["negative_controls"]} == {
        "null_submit_data",
        "extra_before_mode_check",
        "wrong_screen_return",
    }
    assert all(item["detected"] for item in report["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_cli_output_alias_and_overwrite(tmp_path: Path):
    existing = tmp_path / "existing_out"
    existing.mkdir()

    fail_proc = subprocess.run(
        [
            sys.executable,
            str(ROOT / "tools/h18_00142bf0_experiment.py"),
            "--output",
            str(existing),
        ],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert fail_proc.returncode != 0

    ok_proc = subprocess.run(
        [
            sys.executable,
            str(ROOT / "tools/h18_00142bf0_experiment.py"),
            "--output",
            str(existing),
            "--overwrite",
        ],
        cwd=ROOT,
        capture_output=True,
        text=True,
        check=False,
    )
    assert ok_proc.returncode == 0, ok_proc.stderr
    report = json.loads((existing / "report.json").read_text(encoding="utf-8"))
    assert report["passed"] is True
