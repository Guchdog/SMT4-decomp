#!/usr/bin/env python3
"""Host x86-64 syntax/compile smoke test for SMT4decomp TUs using host_memory.h."""

from __future__ import annotations

import argparse
from collections import Counter
from concurrent.futures import ThreadPoolExecutor
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_check import find_clang  # noqa: E402


def classify_error(stderr: str) -> str:
    low = stderr.lower()
    if "static assertion failed" in low:
        return "static_assert"
    if "unknown register" in low or "vmov" in low:
        return "vmov"
    if "vsqrt" in low:
        return "vsqrt"
    if "svc" in low:
        return "svc"
    if "mrc" in low or "mcr" in low or "vmsr" in low:
        return "mrc_cp15"
    if "file not found" in low:
        return "header"
    if "naked" in low or "target(" in low:
        return "arm_attr"
    if "invalid operand" in low or "error in backend" in low or "inline asm" in low:
        return "inline_asm"
    if "cast from pointer to smaller type" in low or "loses precision" in low:
        return "ptr_truncation_64"
    if "undeclared identifier" in low:
        return "undeclared"
    if "no matching function" in low or "redefinition" in low:
        return "type_or_redef"
    return "other"


def compile_one(clang: str, src: Path, host_hdr: Path, mode: str, out_dir: Path, target: str) -> dict:
    cmd = [
        str(clang),
        "-DSMT4_HOST_BUILD",
        "-std=c++17",
        "-I", str(ROOT / "include"),
        "-include", str(host_hdr),
        "-Wno-everything",
        "-ferror-limit=5",
    ]
    if target:
        cmd.append(f"--target={target}")
    if mode == "syntax":
        cmd.append("-fsyntax-only")
    else:
        obj = out_dir / "objs" / (src.relative_to(ROOT / "src").as_posix().replace("/", "__") + ".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        cmd.extend(["-c", "-o", str(obj)])
    cmd.append(str(src))
    proc = subprocess.run(cmd, capture_output=True, text=True)
    rel = src.relative_to(ROOT).as_posix()
    if proc.returncode == 0:
        return {"src": rel, "status": "pass", "category": "ok", "first_error": ""}
    first_err = ""
    for line in proc.stderr.splitlines():
        if "error:" in line:
            first_err = line.strip()[:200]
            break
    return {
        "src": rel,
        "status": "fail",
        "category": classify_error(proc.stderr),
        "first_error": first_err,
    }


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--mode", choices=("syntax", "obj"), default="syntax")
    ap.add_argument("--target", default="", help="Optional LLVM target triple (e.g. i686-w64-mingw32)")
    ap.add_argument("--limit", type=int, default=0, help="Optional limit on number of TUs")
    ap.add_argument("--pattern", default="", help="Optional substring filter on TU path")
    ap.add_argument("-j", "--jobs", type=int, default=2)
    ap.add_argument("--out-dir", type=Path, default=ROOT / "build" / "agent-work" / "pc-host-smoke")
    args = ap.parse_args()

    clang = find_clang()
    if not clang:
        raise RuntimeError("Could not locate clang via tools/build_check.py")
    host_hdr = ROOT / "include" / "smt4" / "host_memory.h"
    tus = sorted((ROOT / "src").rglob("*.cpp"))
    if args.pattern:
        tus = [p for p in tus if args.pattern in p.as_posix()]
    if args.limit > 0:
        tus = tus[: args.limit]

    args.out_dir.mkdir(parents=True, exist_ok=True)
    results = []
    with ThreadPoolExecutor(max_workers=max(1, min(args.jobs, 2))) as ex:
        for r in ex.map(lambda p: compile_one(clang, p, host_hdr, args.mode, args.out_dir, args.target), tus):
            results.append(r)

    passed = sum(1 for r in results if r["status"] == "pass")
    failed = len(results) - passed
    cats = Counter(r["category"] for r in results if r["status"] == "fail")
    summary = {
        "clang": str(clang),
        "target": args.target or "native",
        "mode": args.mode,
        "total_tus": len(results),
        "passed": passed,
        "failed": failed,
        "categories": dict(cats.most_common()),
        "results": results,
    }
    out_json = args.out_dir / "summary.json"
    out_json.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({k: v for k, v in summary.items() if k != "results"}, indent=2))
    print(f"Wrote {out_json}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
