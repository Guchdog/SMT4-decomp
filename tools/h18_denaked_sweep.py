#!/usr/bin/env python3
"""Safe atomic in-place de-nakeding sweep orchestrator for H18.

Combines Pillar 3 (`tools/h18_autolift_trivial.py`) with Pillar 2
(`tools/h18_verify_tu.py`) in a snapshot-and-auto-revert loop so that any
modified `src/*.cpp` file keeps ONLY lifted functions that pass differential
Unicorn verification, callee-save ABI checks, and executable negative controls.

Safe by default:
- Defaults to dry-run (`--apply` is required to write to target files).
- On compile failure or any deferred/failing lifted function, restores the
  exact original `__attribute__((naked))` block(s) from the in-memory snapshot
  and re-verifies the surviving verified subset.
"""
from __future__ import annotations

import argparse
import json
import re
import subprocess
import sys
from pathlib import Path
from typing import Any

from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_autolift_trivial import (
    DEFAULT_FUNCTIONS_CSV,
    DEFAULT_IMAGE,
    PINNED_CODE_SHA256,
    _sha256_file,
    load_function_names,
    scan_file,
)


def _slug_for_src(src_path: Path) -> str:
    try:
        rel = src_path.resolve().relative_to(ROOT.resolve())
        stem = rel.with_suffix("").as_posix()
    except ValueError:
        stem = src_path.stem
    return re.sub(r"[^A-Za-z0-9._-]+", "_", stem).strip("_")


def render_lifted_subset(orig_text: str, matched: list[dict[str, Any]], keep_addrs: set[int]) -> tuple[str, int]:
    """Return `(new_text, decls_added)` applying only matched blocks in `keep_addrs`."""
    subset = [m for m in matched if m["addr"] in keep_addrs]
    if not subset:
        return orig_text, 0
    new_text = orig_text
    all_decls: list[str] = []
    for m in sorted(subset, key=lambda x: x["start"], reverse=True):
        new_text = new_text[: m["start"]] + m["c_code"] + new_text[m["end"] :]
        for d in m["extern_decls"]:
            if d not in new_text and d not in all_decls:
                all_decls.append(d)
    if all_decls:
        decl_block = "\n".join(sorted(set(all_decls))) + "\n\n"
        inc_matches = list(re.finditer(r"^#include[^\n]*\n", new_text, re.MULTILINE))
        ins_pos = inc_matches[-1].end() if inc_matches else 0
        new_text = new_text[:ins_pos] + "\n" + decl_block + new_text[ins_pos:]
    return new_text, len(set(all_decls))


def _run_verifier(
    src_path: Path,
    addrs: list[int],
    out_dir: Path,
    *,
    image_path: Path,
    seed: int,
    cases: int,
    mutants: int,
    overwrite: bool,
) -> tuple[int, dict[str, Any] | None, str]:
    cmd = [
        sys.executable,
        str(ROOT / "tools/h18_verify_tu.py"),
        "--src",
        str(src_path),
        "--addrs",
        ",".join(f"0x{a:08x}" for a in sorted(addrs)),
        "--image",
        str(image_path),
        "--output",
        str(out_dir),
        "--seed",
        str(seed),
        "--cases",
        str(cases),
        "--mutants",
        str(mutants),
    ]
    if overwrite:
        cmd.append("--overwrite")
    proc = subprocess.run(cmd, capture_output=True, text=True)
    report_path = out_dir / "report.json"
    report: dict[str, Any] | None = None
    if report_path.is_file():
        report = json.loads(report_path.read_text(encoding="utf-8"))
    tail = (proc.stdout + "\n" + proc.stderr).strip()[-600:]
    return proc.returncode, report, tail


def sweep_file(
    src_path: Path,
    output_root: Path,
    *,
    md: Cs,
    image: bytes,
    image_path: Path,
    func_names: dict[int, str],
    seed: int = 18,
    cases: int = 4,
    mutants: int = 5,
    apply: bool = False,
    overwrite: bool = False,
    verifier_fn=_run_verifier,
) -> dict[str, Any]:
    """Run one safe atomic de-nakeding sweep pass on `src_path`."""
    if not src_path.is_file():
        raise FileNotFoundError(f"missing source file: {src_path}")

    slug = _slug_for_src(src_path)
    out_dir = output_root / slug
    summary_path = out_dir / "sweep_summary.json"
    if summary_path.exists() and not overwrite:
        raise FileExistsError(f"output already exists: {summary_path}")
    out_dir.mkdir(parents=True, exist_ok=True)

    orig_bytes = src_path.read_bytes()
    orig_text = orig_bytes.decode("utf-8")
    total_naked, matched = scan_file(src_path, md, image, func_names)
    lifted_addrs = [m["addr"] for m in matched]

    rel_src = str(src_path).replace("\\", "/")
    try:
        rel_src = src_path.resolve().relative_to(ROOT.resolve()).as_posix()
    except ValueError:
        pass

    if not apply or not matched:
        summary = {
            "src_file": rel_src,
            "mode": "dry_run" if not apply else "apply_noop",
            "total_naked": total_naked,
            "lifted_attempted": len(lifted_addrs),
            "verified_pass": 0,
            "reverted_to_naked": 0,
            "exact_byte_matches": 0,
            "non_matching_converted": 0,
            "mutants_detected": 0,
            "mutants_total": 0,
            "verified_addrs": [],
            "reverted_addrs": [],
            "report_path": None,
            "verifier_passed": None,
        }
        summary_path.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
        return summary

    # Step 1: Write all lifted candidates and verify.
    full_text, _ = render_lifted_subset(orig_text, matched, set(lifted_addrs))
    src_path.write_text(full_text, encoding="utf-8")

    rc, report, tail = verifier_fn(
        src_path,
        lifted_addrs,
        out_dir,
        image_path=image_path,
        seed=seed,
        cases=cases,
        mutants=mutants,
        overwrite=True,
    )

    if report is None:
        # Compile failure or runner crash: restore original bytes atomically.
        src_path.write_bytes(orig_bytes)
        summary = {
            "src_file": rel_src,
            "mode": "apply",
            "total_naked": total_naked,
            "lifted_attempted": len(lifted_addrs),
            "verified_pass": 0,
            "reverted_to_naked": len(lifted_addrs),
            "exact_byte_matches": 0,
            "non_matching_converted": 0,
            "mutants_detected": 0,
            "mutants_total": 0,
            "verified_addrs": [],
            "reverted_addrs": [f"0x{a:08x}" for a in sorted(lifted_addrs)],
            "report_path": None,
            "verifier_passed": False,
            "error_tail": tail,
        }
        summary_path.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
        return summary

    per_fn = report.get("per_function", [])
    verified_set = {
        int(r["address"], 16) for r in per_fn if r.get("status") == "verified"
    }
    reverted_list = sorted(a for a in lifted_addrs if a not in verified_set)

    # Step 2: If any function did not verify, rebuild from snapshot with ONLY
    # the verified subset and re-run verification so the saved file is clean.
    if reverted_list:
        if not verified_set:
            src_path.write_bytes(orig_bytes)
            final_report = report
            final_rc = rc
        else:
            subset_text, _ = render_lifted_subset(orig_text, matched, verified_set)
            src_path.write_text(subset_text, encoding="utf-8")
            final_rc, final_report, tail = verifier_fn(
                src_path,
                sorted(verified_set),
                out_dir,
                image_path=image_path,
                seed=seed,
                cases=cases,
                mutants=mutants,
                overwrite=True,
            )
            if final_report is None or not final_report.get("passed", False):
                # Unexpected failure after reverting bad subset: rollback fully.
                src_path.write_bytes(orig_bytes)
                verified_set = set()
                reverted_list = sorted(lifted_addrs)
            else:
                # Re-sync in case any function changed status on the subset run.
                verified_set = {
                    int(r["address"], 16)
                    for r in final_report.get("per_function", [])
                    if r.get("status") == "verified"
                }
                reverted_list = sorted(a for a in lifted_addrs if a not in verified_set)
    else:
        final_report = report
        final_rc = rc

    controls = (final_report or {}).get("negative_controls", []) if verified_set else []
    mutants_detected = sum(1 for c in controls if c.get("detected"))
    mutants_total = len(controls)
    exact_matches = (
        sum(
            1
            for r in (final_report or {}).get("per_function", [])
            if r.get("status") == "verified" and r.get("exact_bytes_match")
        )
        if verified_set
        else 0
    )
    verified_pass = len(verified_set)
    report_file = out_dir / "report.json"

    summary = {
        "src_file": rel_src,
        "mode": "apply",
        "total_naked": total_naked,
        "lifted_attempted": len(lifted_addrs),
        "verified_pass": verified_pass,
        "reverted_to_naked": len(reverted_list),
        "exact_byte_matches": exact_matches,
        "non_matching_converted": verified_pass - exact_matches,
        "mutants_detected": mutants_detected,
        "mutants_total": mutants_total,
        "verified_addrs": [f"0x{a:08x}" for a in sorted(verified_set)],
        "reverted_addrs": [f"0x{a:08x}" for a in reverted_list],
        "report_path": str(report_file).replace("\\", "/") if report_file.is_file() else None,
        "verifier_passed": bool(final_rc == 0 and (final_report or {}).get("passed", False))
        if verified_set
        else False,
    }
    summary_path.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    return summary


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    target = parser.add_mutually_exclusive_group(required=True)
    target.add_argument("--src", type=Path, help="Single src/*.cpp file")
    target.add_argument("--src-list", type=str, help="Comma-separated list of src/*.cpp files")
    parser.add_argument("--output", type=Path, required=True, help="Output directory for sweep summaries/reports")
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--functions-csv", type=Path, default=DEFAULT_FUNCTIONS_CSV)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=4)
    parser.add_argument("--mutants", type=int, default=5)
    parser.add_argument("--apply", action="store_true", help="Apply in-place changes with auto-revert safety")
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args(argv)

    sha = _sha256_file(args.image)
    if sha != PINNED_CODE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {sha} != {PINNED_CODE_SHA256}")
    image = args.image.read_bytes()
    func_names = load_function_names(args.functions_csv)
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)

    raw_paths = [args.src] if args.src else [Path(p.strip()) for p in args.src_list.split(",") if p.strip()]
    src_paths = [p if p.is_absolute() else (ROOT / p) for p in raw_paths]

    results = []
    for sp in src_paths:
        res = sweep_file(
            sp,
            args.output,
            md=md,
            image=image,
            image_path=args.image,
            func_names=func_names,
            seed=args.seed,
            cases=args.cases,
            mutants=args.mutants,
            apply=args.apply,
            overwrite=args.overwrite,
        )
        results.append(res)
    print(json.dumps(results if len(results) > 1 else results[0], indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
