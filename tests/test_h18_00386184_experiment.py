from __future__ import annotations

import json
from pathlib import Path
import pytest

from tools.h18_00386184_experiment import (
    CODE_PATH,
    GAME_INFO_PATH,
    LEDGER_PATH,
    ORIG_ADDR,
    ORIG_SIZE,
    main,
    run,
    verify_reference,
)
from tools.semantic_experiment_support import load_pinned_reference


def test_pinned_reference_and_drift_rejection() -> None:
    pinned = load_pinned_reference(CODE_PATH, GAME_INFO_PATH, LEDGER_PATH)
    ref = verify_reference(pinned.image, pinned.game_info["code_sha256"], pinned.ledger)
    assert int(ref["address"], 16) == ORIG_ADDR
    assert ref["size"] == ORIG_SIZE

    bad_ledger = [dict(row) for row in pinned.ledger]
    for row in bad_ledger:
        if int(row["address"], 16) == ORIG_ADDR:
            row["size"] = "0"
    with pytest.raises(ValueError):
        verify_reference(pinned.image, pinned.game_info["code_sha256"], bad_ledger)


def test_differential_runner_and_negative_controls(tmp_path: Path) -> None:
    report = run(CODE_PATH, tmp_path / "out", seed=20261206)
    assert report["passed"] is True
    assert report["candidate_size"] > 0

    by_name = {c["name"]: c for c in report["cases"]}
    assert set(by_name) == {"zero_items", "single_row", "multi_tbb"}
    for case in report["cases"]:
        assert case["matched"] is True
        assert case["orig"]["stopped"] is True
        assert case["cand"]["stopped"] is True
        assert case["orig"]["abi_preserved"] is True
        assert case["cand"]["abi_preserved"] is True
        assert case["orig"]["mgr_sha256"] == case["cand"]["mgr_sha256"]
        assert case["orig"]["arrays"] == case["cand"]["arrays"]
        assert case["orig"]["qsort_trace"] == case["cand"]["qsort_trace"]
        assert case["orig"]["callee_trace"] == case["cand"]["callee_trace"]

    assert len(by_name["zero_items"]["cand"]["arrays"]) == 0
    assert len(by_name["single_row"]["cand"]["arrays"]) == 2
    assert len(by_name["multi_tbb"]["cand"]["arrays"]) == 32
    assert len(by_name["multi_tbb"]["cand"]["qsort_trace"]) == 7

    assert report["negative_controls"]["detects_skip_sort"] is True
    assert report["negative_controls"]["detects_skip_case_2c"] is True


def test_cli_output_overwrite_and_help(tmp_path: Path) -> None:
    out_dir = tmp_path / "artifacts"
    out_file = tmp_path / "report.json"

    rc = main(["--output-dir", str(out_dir), "--output", str(out_file)])
    assert rc == 0
    assert out_file.is_file()
    loaded = json.loads(out_file.read_text(encoding="utf-8"))
    assert loaded["passed"] is True

    with pytest.raises(FileExistsError):
        main(["--output-dir", str(out_dir), "--output", str(out_file)])

    rc2 = main(["--output-dir", str(out_dir), "--output", str(out_file), "--overwrite"])
    assert rc2 == 0

    with pytest.raises(SystemExit) as exc:
        main(["--help"])
    assert exc.value.code == 0
