"""Pytest suite for H18 btlTalk_Dtor (0x0020F35C) + btlUI_DrawNumber_impl (0x0020F3FC) experiment."""

from __future__ import annotations

import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_0020f35c_experiment import (
    DRAW_ORIG_SIZE,
    DTOR_ORIG_SIZE,
    SPAN_ORIG_SIZE,
    main,
    run_experiment,
)


def test_h18_0020f35c_differential_and_controls(tmp_path: Path) -> None:
    report = run_experiment(tmp_path / "build")
    assert report["passed"] is True
    assert report["span_orig_size"] == SPAN_ORIG_SIZE
    assert report["functions"]["btlTalk_Dtor"]["orig_size"] == DTOR_ORIG_SIZE
    assert report["functions"]["btlTalk_Dtor"]["compiled_size"] > 0
    assert report["functions"]["btlUI_DrawNumber_impl"]["orig_size"] == DRAW_ORIG_SIZE
    assert report["functions"]["btlUI_DrawNumber_impl"]["compiled_size"] > 0

    assert len(report["cases"]) == 8
    for case in report["cases"]:
        assert case["passed"] is True, case
        assert case["ret_match"] is True
        assert case["memory_match"] is True
        assert case["calls_match"] is True
        assert case["abi_preserved"] is True

    assert len(report["negative_controls"]) == 4
    assert all(ctrl["detected"] is True for ctrl in report["negative_controls"])


def test_h18_0020f35c_cli_output_and_overwrite(tmp_path: Path) -> None:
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


def test_h18_0020f35c_cli_help() -> None:
    res = subprocess.run(
        [sys.executable, str(ROOT / "tools/h18_0020f35c_experiment.py"), "--help"],
        capture_output=True,
        text=True,
    )
    assert res.returncode == 0
    assert "--output-dir" in res.stdout
    assert "--output" in res.stdout
    assert "--overwrite" in res.stdout
