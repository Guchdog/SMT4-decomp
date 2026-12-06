from __future__ import annotations

import json
from pathlib import Path
import subprocess
import sys

import capstone
import pytest

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.h18_0028ab8c_experiment import (
    SRC_PATH,
    main as experiment_main,
    run_experiment,
)


def test_candidate_compiles_arm32_with_tail_call(tmp_path: Path) -> None:
    obj_path = tmp_path / "candidate.o"
    res = compile_tu_armv6k(SRC_PATH, obj_path, ROOT)
    assert res.returncode == 0, res.stderr

    funcs = extract_elf_functions_detailed(obj_path)
    assert "h18_0028ab8c_candidate" in funcs
    code, relocs = funcs["h18_0028ab8c_candidate"]
    assert len(code) > 0
    assert len(code) % 4 == 0
    assert len(relocs) > 0

    dis = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    insns = list(dis.disasm(code, 0))
    assert insns
    assert any(insn.mnemonic == "b" for insn in insns[-4:])


def test_differential_cases_and_negative_controls(tmp_path: Path) -> None:
    report = run_experiment(tmp_path)
    assert report["passed"] is True
    assert report["target"] == "Camp_Calc"
    assert report["orig_addr"] == "0x0028AB8C"
    assert report["orig_size"] == 3796
    assert len(report["cases"]) == 22

    modes_covered = {case["mode"] for case in report["cases"]}
    assert set(range(17)).issubset(modes_covered)
    assert 17 in modes_covered
    assert 99 in modes_covered

    for case in report["cases"]:
        assert case["work_match"] is True
        assert case["calls_match"] is True
        assert case["tail_match"] is True
        assert case["abi_preserved"] is True
        assert case["passed"] is True

    assert len(report["negative_controls"]) == 3
    for ctrl in report["negative_controls"]:
        assert ctrl["detected"] is True


def test_cli_output_and_overwrite_semantics(tmp_path: Path) -> None:
    out_dir = tmp_path / "artifacts"
    report_path = tmp_path / "custom_report.json"

    rc_first = experiment_main(["--output-dir", str(out_dir), "--output", str(report_path)])
    assert rc_first == 0
    assert report_path.is_file()
    data = json.loads(report_path.read_text(encoding="utf-8"))
    assert data["passed"] is True

    rc_no_overwrite = experiment_main(["--output-dir", str(out_dir), "--output", str(report_path)])
    assert rc_no_overwrite == 2

    rc_overwrite = experiment_main(
        ["--output-dir", str(out_dir), "--output", str(report_path), "--overwrite"]
    )
    assert rc_overwrite == 0


def test_cli_help() -> None:
    res = subprocess.run(
        [sys.executable, str(ROOT / "tools/h18_0028ab8c_experiment.py"), "--help"],
        capture_output=True,
        text=True,
    )
    assert res.returncode == 0
    assert "--output" in res.stdout
    assert "--output-dir" in res.stdout
    assert "--overwrite" in res.stdout
