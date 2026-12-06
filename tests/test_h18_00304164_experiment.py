"""Pytest suite for H18 engine_func_00304164 (0x00304164) differential experiment."""

from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_00304164_experiment import ORIG_SIZE, main, run_experiment


def test_h18_00304164_differential_and_controls(tmp_path: Path) -> None:
    report = run_experiment(tmp_path / "build")
    assert report["passed"] is True
    assert report["orig_size"] == ORIG_SIZE
    assert report["compiled_size"] > 0
    assert report["compiled_size"] <= ORIG_SIZE
    assert report["rodata_pinned_ok"] is True

    assert len(report["cases"]) == 9
    for case in report["cases"]:
        assert case["passed"] is True, case
        assert case["orig_abi_ok"] is True
        assert case["cand_abi_ok"] is True

    assert len(report["negative_controls"]) >= 2
    assert all(ctrl["detected"] is True for ctrl in report["negative_controls"])


def test_h18_00304164_cli_output_and_overwrite(tmp_path: Path) -> None:
    out_dir = tmp_path / "artifacts"
    report_file = tmp_path / "custom_report.json"

    rc = main(["--output-dir", str(out_dir), "--output", str(report_file)])
    assert rc == 0
    assert report_file.is_file()
    data = json.loads(report_file.read_text(encoding="utf-8"))
    assert data["passed"] is True

    rc_no_overwrite = main(["--output-dir", str(out_dir), "--output", str(report_file)])
    assert rc_no_overwrite != 0

    rc_overwrite = main(["--output-dir", str(out_dir), "--output", str(report_file), "--overwrite"])
    assert rc_overwrite == 0


def test_h18_00304164_cli_help() -> None:
    res = subprocess.run(
        [sys.executable, str(ROOT / "tools/h18_00304164_experiment.py"), "--help"],
        capture_output=True,
        text=True,
    )
    assert res.returncode == 0
    assert "--output-dir" in res.stdout
    assert "--output" in res.stdout
    assert "--overwrite" in res.stdout
