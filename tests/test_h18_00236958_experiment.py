from __future__ import annotations

import json
from pathlib import Path
import subprocess
import sys

import capstone

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.h18_00236958_experiment import (
    ORIG_ADDR,
    ORIG_SIZE,
    SRC_PATH,
    main as experiment_main,
    run_experiment,
)


def test_candidate_compiles_arm32(tmp_path: Path) -> None:
    obj_path = tmp_path / "candidate.o"
    res = compile_tu_armv6k(SRC_PATH, obj_path, ROOT)
    assert res.returncode == 0, res.stderr

    funcs = extract_elf_functions_detailed(obj_path)
    assert "h18_00236958_candidate" in funcs
    code, relocs = funcs["h18_00236958_candidate"]
    assert len(code) > 0
    assert len(code) % 4 == 0
    assert len(relocs) > 0

    dis = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    insns = list(dis.disasm(code, 0))
    assert insns
    assert any(insn.mnemonic == "pop" and "pc" in insn.op_str for insn in insns)


def test_differential_cases_and_negative_controls(tmp_path: Path) -> None:
    report = run_experiment(tmp_path)
    assert report["passed"] is True
    assert report["target"] == "engine_func_00236958"
    assert report["orig_addr"] == f"0x{ORIG_ADDR:08X}"
    assert report["orig_size"] == ORIG_SIZE
    assert len(report["cases"]) == 10

    case_names = {case["name"] for case in report["cases"]}
    assert {
        "zero_counts_resize_0",
        "zero_counts_resize_1",
        "all_12_ids_plus_default_resize_1",
        "second_pass_free_old_resize_0",
        "inline_tag_preexisting_vectors_resize_1",
        "alloc_fail_commands_0x80000000",
        "alloc_fail_list_d_0x80000000",
    }.issubset(case_names)

    for case in report["cases"]:
        assert case["orig_abi_preserved"] is True
        assert case["cand_abi_preserved"] is True
        assert case["ret_match"] is True
        assert case["calls_match"] is True
        assert case["cmd_ptrs_match"] is True
        assert case["ctx_match"] is True
        assert case["bss_match"] is True
        assert case["passed"] is True

    assert len(report["negative_controls"]) >= 2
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
        [sys.executable, str(ROOT / "tools/h18_00236958_experiment.py"), "--help"],
        capture_output=True,
        text=True,
    )
    assert res.returncode == 0
    assert "--output" in res.stdout
    assert "--output-dir" in res.stdout
    assert "--overwrite" in res.stdout
