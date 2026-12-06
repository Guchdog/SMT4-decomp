import json
import subprocess
import sys
from pathlib import Path

from tools.h18_002e4b10_experiment import FUNC, FUNC_SIZE, RODATA_TABLE_ADDR, run

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/h18_002e4b10_experiment.py"
IMAGE = ROOT / "extracted/exefs/code.bin"


def test_differential_equivalence_and_mutants(tmp_path: Path) -> None:
    out_dir = tmp_path / "diff_run"
    report = run(IMAGE, out_dir, overwrite=False)

    assert report["address"] == hex(FUNC)
    assert report["original_size"] == FUNC_SIZE
    assert report["rodata_table"] == hex(RODATA_TABLE_ADDR)
    assert report["passed"] is True, report.get("first_failure")
    assert report["candidate_size"] > 0
    assert len(report["cases"]) == 12
    assert all(
        case["passed"]
        and case["abi_preserved"]
        and case["gp_preserved"]
        and case["vfp_preserved"]
        for case in report["cases"]
    )
    assert len(report["negative_controls"]) >= 2
    assert all(ctrl["detected"] for ctrl in report["negative_controls"])
    assert (out_dir / "report.json").is_file()


def test_cli_output_dir_and_overwrite(tmp_path: Path) -> None:
    help_proc = subprocess.run(
        [sys.executable, str(SCRIPT), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert help_proc.returncode == 0
    assert "--output-dir" in help_proc.stdout
    assert "--overwrite" in help_proc.stdout

    out_dir = tmp_path / "cli_out"
    first_proc = subprocess.run(
        [sys.executable, str(SCRIPT), "--output-dir", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert first_proc.returncode == 0, first_proc.stderr
    payload = json.loads(first_proc.stdout)
    assert payload["passed"] is True

    no_overwrite_proc = subprocess.run(
        [sys.executable, str(SCRIPT), "--output", str(out_dir)],
        capture_output=True,
        text=True,
        check=False,
    )
    assert no_overwrite_proc.returncode != 0

    overwrite_proc = subprocess.run(
        [sys.executable, str(SCRIPT), "--output", str(out_dir), "--overwrite"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert overwrite_proc.returncode == 0, overwrite_proc.stderr
