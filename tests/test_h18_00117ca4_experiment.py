import json
import subprocess
import sys
from pathlib import Path

from tools.h18_00117ca4_experiment import BODY_SIZE, ROOT, SPAN_SIZE, run, verify_reference


def test_verify_reference_matches_pinned_code():
    image = verify_reference(ROOT / "extracted/exefs/code.bin")
    assert len(image) == 3_633_152


def test_cli_help_exits_zero():
    proc = subprocess.run(
        [sys.executable, str(ROOT / "tools/h18_00117ca4_experiment.py"), "--help"],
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
    assert report["body_size"] == BODY_SIZE
    assert report["candidate_size"] > 0
    assert report["init_size"] > 0
    assert report["cleanup_size"] > 0
    assert len(report["cases"]) == 5
    assert all(case["passed"] for case in report["cases"])
    assert {h["name"] for h in report["helpers"]} == {
        "titleDbgBg_init_00118070",
        "titleDbgBg_cleanup_00118198",
    }
    assert all(h["passed"] for h in report["helpers"])
    assert {item["name"] for item in report["negative_controls"]} == {
        "push_instead_of_overwrite_12ac",
        "wrong_width_scale_480",
        "missing_post_draw_reset",
    }
    assert all(item["detected"] for item in report["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_cli_output_alias_and_overwrite(tmp_path: Path):
    existing = tmp_path / "existing_out"
    existing.mkdir()

    fail_proc = subprocess.run(
        [
            sys.executable,
            str(ROOT / "tools/h18_00117ca4_experiment.py"),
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
            str(ROOT / "tools/h18_00117ca4_experiment.py"),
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
