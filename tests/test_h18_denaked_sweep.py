from __future__ import annotations

import json
from pathlib import Path
import sys

from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_autolift_trivial import DEFAULT_FUNCTIONS_CSV, DEFAULT_IMAGE, load_function_names, scan_file
from tools.h18_denaked_sweep import sweep_file

_SYNTH_TWO_FUNCS = (
    "// DECOMP_FUNC(0x00103dd4, 16)\n"
    'extern "C" __attribute__((naked)) void fn_a() { asm volatile("bx lr\\n"); }\n\n'
    "// DECOMP_FUNC(0x0024df10, 4)\n"
    'extern "C" __attribute__((naked)) void fn_b() { asm volatile("b 0x00100000\\n"); }\n'
)


def test_dry_run_never_modifies_file(tmp_path: Path) -> None:
    src = tmp_path / "sample.cpp"
    src.write_text(_SYNTH_TWO_FUNCS, encoding="utf-8")
    before = src.read_bytes()

    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    image = DEFAULT_IMAGE.read_bytes()
    func_names = load_function_names(DEFAULT_FUNCTIONS_CSV)

    out_dir = tmp_path / "out"
    summary = sweep_file(
        src,
        out_dir,
        md=md,
        image=image,
        image_path=DEFAULT_IMAGE,
        func_names=func_names,
        apply=False,
        overwrite=True,
    )
    assert src.read_bytes() == before
    assert summary["mode"] == "dry_run"
    assert summary["lifted_attempted"] == 2
    assert summary["verified_pass"] == 0
    assert (out_dir / "sample" / "sweep_summary.json").is_file()


def test_apply_auto_reverts_failing_functions(tmp_path: Path) -> None:
    src = tmp_path / "sample_revert.cpp"
    src.write_text(_SYNTH_TWO_FUNCS, encoding="utf-8")
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    image = DEFAULT_IMAGE.read_bytes()
    func_names = load_function_names(DEFAULT_FUNCTIONS_CSV)
    total_naked, matched = scan_file(src, md, image, func_names)
    assert total_naked == 2
    assert len(matched) == 2

    keep_addr = matched[0]["addr"]
    drop_addr = matched[1]["addr"]
    calls: list[list[int]] = []

    def fake_verifier(path: Path, addrs: list[int], out_dir: Path, **kwargs):
        calls.append(list(addrs))
        per_fn = [
            {
                "address": f"0x{a:08x}",
                "status": "verified" if a == keep_addr else "deferred",
                "exact_bytes_match": False,
            }
            for a in addrs
        ]
        report = {
            "passed": True,
            "per_function": per_fn,
            "negative_controls": [{"name": "m1", "detected": True}],
        }
        (out_dir / "report.json").write_text(json.dumps(report), encoding="utf-8")
        return 0, report, ""

    out_dir = tmp_path / "out_revert"
    summary = sweep_file(
        src,
        out_dir,
        md=md,
        image=image,
        image_path=DEFAULT_IMAGE,
        func_names=func_names,
        apply=True,
        overwrite=True,
        verifier_fn=fake_verifier,
    )
    assert len(calls) == 2
    assert calls[1] == [keep_addr]
    assert summary["lifted_attempted"] == 2
    assert summary["verified_pass"] == 1
    assert summary["reverted_to_naked"] == 1
    assert summary["reverted_addrs"] == [f"0x{drop_addr:08x}"]
    assert summary["verified_addrs"] == [f"0x{keep_addr:08x}"]
    assert summary["mutants_detected"] == 1

    final_text = src.read_text(encoding="utf-8")
    assert 'asm volatile("b 0x00100000\\n");' in final_text
    assert 'asm volatile("bx lr\\n");' not in final_text


def test_apply_compile_error_restores_original_bytes(tmp_path: Path) -> None:
    src = tmp_path / "sample_rollback.cpp"
    src.write_text(
        "// DECOMP_FUNC(0x0024df10, 4)\n"
        'extern "C" __attribute__((naked)) void fn_b() { asm volatile("b 0x00100000\\n"); }\n',
        encoding="utf-8",
    )
    orig_bytes = src.read_bytes()

    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    image = DEFAULT_IMAGE.read_bytes()
    func_names = load_function_names(DEFAULT_FUNCTIONS_CSV)

    def failing_verifier(path: Path, addrs: list[int], out_dir: Path, **kwargs):
        return 1, None, "clang compile error"

    summary = sweep_file(
        src,
        tmp_path / "out_rollback",
        md=md,
        image=image,
        image_path=DEFAULT_IMAGE,
        func_names=func_names,
        apply=True,
        overwrite=True,
        verifier_fn=failing_verifier,
    )
    assert src.read_bytes() == orig_bytes
    assert summary["verified_pass"] == 0
    assert summary["reverted_to_naked"] == 1
    assert summary["verifier_passed"] is False


def test_apply_compile_error_reverts_only_offending_function(tmp_path: Path) -> None:
    src = tmp_path / "sample_partial_compile.cpp"
    src.write_text(_SYNTH_TWO_FUNCS, encoding="utf-8")

    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    image = DEFAULT_IMAGE.read_bytes()
    func_names = load_function_names(DEFAULT_FUNCTIONS_CSV)
    _, matched = scan_file(src, md, image, func_names)
    assert len(matched) == 2

    bad_addr = matched[0]["addr"]
    good_addr = matched[1]["addr"]
    calls: list[list[int]] = []

    def flaky_verifier(path: Path, addrs: list[int], out_dir: Path, **kwargs):
        calls.append(list(addrs))
        if bad_addr in addrs:
            # Find the line of the first lifted function body in the current emitted file.
            lines = path.read_text(encoding="utf-8").splitlines()
            err_line = next(
                i + 1 for i, ln in enumerate(lines) if "func_00103dd4" in ln or "fn_a" in ln
            )
            return 1, None, f"{path}:{err_line}:5: error: use of undeclared identifier 'bad'"
        report = {
            "passed": True,
            "per_function": [
                {"address": f"0x{good_addr:08x}", "status": "verified", "exact_bytes_match": False}
            ],
            "negative_controls": [{"name": "m1", "detected": True}],
        }
        (out_dir / "report.json").write_text(json.dumps(report), encoding="utf-8")
        return 0, report, ""

    summary = sweep_file(
        src,
        tmp_path / "out_partial_compile",
        md=md,
        image=image,
        image_path=DEFAULT_IMAGE,
        func_names=func_names,
        apply=True,
        overwrite=True,
        verifier_fn=flaky_verifier,
    )
    assert len(calls) == 2
    assert calls[1] == [good_addr]
    assert summary["compile_retries"] == 1
    assert summary["verified_pass"] == 1
    assert summary["reverted_to_naked"] == 1
    assert summary["verified_addrs"] == [f"0x{good_addr:08x}"]
    assert summary["reverted_addrs"] == [f"0x{bad_addr:08x}"]
    assert summary["verifier_passed"] is True
    final_text = src.read_text(encoding="utf-8")
    assert 'asm volatile("bx lr\\n");' in final_text
    assert 'asm volatile("b 0x00100000\\n");' not in final_text


def test_apply_handles_crlf_and_strips_stale_decls(tmp_path: Path) -> None:
    src = tmp_path / "sample_crlf.cpp"
    raw = (
        'extern "C" void fn_b();\r\n'
        "\r\n"
        "// DECOMP_FUNC(0x0024df10, 4)\r\n"
        'extern "C" __attribute__((naked)) void fn_b() {\r\n'
        '    asm volatile("b 0x00100000\\n");\r\n'
        "}\r\n"
    )
    src.write_bytes(raw.encode("utf-8"))

    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    image = DEFAULT_IMAGE.read_bytes()
    func_names = load_function_names(DEFAULT_FUNCTIONS_CSV)

    def ok_verifier(path: Path, addrs: list[int], out_dir: Path, **kwargs):
        report = {
            "passed": True,
            "per_function": [
                {"address": f"0x{a:08x}", "status": "verified", "exact_bytes_match": False}
                for a in addrs
            ],
            "negative_controls": [{"name": "m1", "detected": True}],
        }
        (out_dir / "report.json").write_text(json.dumps(report), encoding="utf-8")
        return 0, report, ""

    summary = sweep_file(
        src,
        tmp_path / "out_crlf",
        md=md,
        image=image,
        image_path=DEFAULT_IMAGE,
        func_names=func_names,
        apply=True,
        overwrite=True,
        verifier_fn=ok_verifier,
    )
    assert summary["verified_pass"] == 1
    out_txt = src.read_text(encoding="utf-8")
    assert 'extern "C" void fn_b();' not in out_txt
    assert 'asm volatile("b 0x00100000\\n");' not in out_txt
    assert "// DECOMP_FUNC(0x0024df10, 4)" in out_txt


