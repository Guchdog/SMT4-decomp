import json
import subprocess
import sys
from pathlib import Path

from tools.h18_00296de0_experiment import FUNC, FUNC_SIZE, run

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/h18_00296de0_experiment.py"
IMAGE = ROOT / "extracted/exefs/code.bin"


def test_differential_equivalence_and_mutants(tmp_path: Path) -> None:
    out_dir = tmp_path / "diff_run"
    report = run(IMAGE, out_dir, overwrite=False)

    assert report["symbol"] == "AsdText_func_00296de0"
    assert report["address"] == hex(FUNC)
    assert report["original_size"] == FUNC_SIZE
    assert report["passed"] is True, report.get("first_failure")
    assert report["candidate_size"] > 0
    assert len(report["cases"]) == 9
    assert all(
        case["passed"]
        and case["abi_preserved"]
        and case["gp_preserved"]
        and case["vfp_preserved"]
        and case["sp_preserved"]
        and case["thumb_interwork_ok"]
        and case["orig_calls"] == case["cand_calls"] == 6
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
