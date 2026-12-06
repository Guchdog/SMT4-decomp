import json
import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_002d966c_experiment import FUNC, ORIG_SIZE, run

ROOT = Path(__file__).resolve().parents[1]
IMAGE = ROOT / "extracted/exefs/code.bin"
SCRIPT = ROOT / "tools/h18_002d966c_experiment.py"


def test_h18_002d966c_differential_and_mutants(tmp_path: Path):
    out_dir = tmp_path / "run_out"
    report = run(IMAGE, out_dir, overwrite=False)

    assert report["address"] == hex(FUNC)
    assert report["orig_size"] == ORIG_SIZE
    assert report["passed"] is True, report["first_failure"]
    assert len(report["cases"]) == 7
    assert all(case["passed"] and case["abi_ok"] for case in report["cases"])
    assert len(report["negative_controls"]) >= 2
    assert all(neg["detected"] for neg in report["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_h18_002d966c_cli_help_and_overwrite_guard(tmp_path: Path):
    help_res = subprocess.run(
        [sys.executable, str(SCRIPT), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert help_res.returncode == 0
    assert "--output-dir" in help_res.stdout
    assert "--overwrite" in help_res.stdout

    out_dir = tmp_path / "existing_out"
    out_dir.mkdir()

    fail_res = subprocess.run(
        [sys.executable, str(SCRIPT), "--output", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert fail_res.returncode != 0
    assert "already exists" in fail_res.stderr

    ok_res = subprocess.run(
        [sys.executable, str(SCRIPT), "--output-dir", str(out_dir), "--overwrite"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert ok_res.returncode == 0, ok_res.stderr
    summary = json.loads(ok_res.stdout.strip())
    assert summary["passed"] is True

    with pytest.raises(FileExistsError):
        run(IMAGE, out_dir, overwrite=False)
