from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

import pytest

from tools.h18_0028ba60_experiment import (
    CODE_PATH,
    FUNCTIONS_CSV_PATH,
    GAME_INFO_PATH,
    ORIG_ADDR,
    ORIG_SIZE,
    ROOT,
    main,
    run_experiment,
)
from tools.semantic_experiment_support import load_pinned_reference


def test_pinned_reference_party_panel_draw_and_calc() -> None:
    pinned = load_pinned_reference(CODE_PATH, GAME_INFO_PATH, FUNCTIONS_CSV_PATH)
    matches = [row for row in pinned.ledger if row["name"] == "PartyPanel_DrawAndCalc"]
    assert len(matches) == 1
    entry = matches[0]
    assert int(entry["address"], 16) == ORIG_ADDR
    assert int(entry["size"]) == ORIG_SIZE


def test_differential_runner_and_mutants(tmp_path: Path) -> None:
    report = run_experiment(tmp_path)
    assert report["passed"] is True
    assert report["symbol"] == "PartyPanel_DrawAndCalc"
    assert int(report["address"], 16) == ORIG_ADDR
    assert report["orig_size"] == ORIG_SIZE
    assert report["vector_count"] == 4
    for vec_res in report["vectors"]:
        assert vec_res["passed"] is True
        assert vec_res["orig"]["abi_ok"] is True
        assert vec_res["cand"]["abi_ok"] is True
        assert vec_res["orig"]["work_sha256"] == vec_res["cand"]["work_sha256"]
        assert vec_res["orig"]["trace_len"] == vec_res["cand"]["trace_len"]
        assert vec_res["orig"]["trace_len"] >= 73
    assert report["negative_controls"]["mutant_flag_invert_detected"] is True
    assert report["negative_controls"]["mutant_slot_count_detected"] is True


def test_cli_output_overwrite_and_help(tmp_path: Path) -> None:
    help_res = subprocess.run(
        [sys.executable, str(ROOT / "tools/h18_0028ba60_experiment.py"), "--help"],
        capture_output=True,
        text=True,
    )
    assert help_res.returncode == 0
    assert "--output-dir" in help_res.stdout
    assert "--overwrite" in help_res.stdout

    out_dir = tmp_path / "build_out"
    report_path = tmp_path / "custom_report.json"
    rc = main(["--output-dir", str(out_dir), "--output", str(report_path)])
    assert rc == 0
    assert report_path.exists()
    data = json.loads(report_path.read_text(encoding="utf-8"))
    assert data["passed"] is True

    with pytest.raises(FileExistsError):
        main(["--output-dir", str(out_dir), "--output", str(report_path)])

    rc_overwrite = main(
        ["--output-dir", str(out_dir), "--output", str(report_path), "--overwrite"]
    )
    assert rc_overwrite == 0
