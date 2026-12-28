#!/usr/bin/env python3
"""One-command end-to-end verification gate for the SMT4 native Windows i686 PC host."""

from __future__ import annotations

import json
import os
import re
import subprocess
import sys
from pathlib import Path

EXE_PATH = Path("build/agent-work/pc-host-link/smt4_host.exe")
REPORT_PATH = Path("build/agent-work/pc-host-link/verify_all_report.json")


def run_step(name: str, cmd: list[str], required: list[str], timeout: int = 120) -> dict:
    proc = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout)
    out = (proc.stdout or "") + "\n" + (proc.stderr or "")
    missing = [tok for tok in required if tok not in out]
    ok = (proc.returncode == 0) and (len(missing) == 0)
    return {
        "name": name,
        "cmd": " ".join(cmd),
        "returncode": proc.returncode,
        "ok": ok,
        "missing": missing,
        "output": out,
    }


def main() -> int:
    repo_root = Path(__file__).resolve().parents[2]
    os.chdir(repo_root)
    REPORT_PATH.parent.mkdir(parents=True, exist_ok=True)

    exe = str(EXE_PATH)
    py = sys.executable

    checks = [
        ("build_and_self_test", [py, "tools/build_pc_host.py"], [
            '"link_exit": 0',
            '"self_test_exit": 0',
            "=== SMT4 Native PC Host Boot OK ===",
        ]),
        ("boot_trace", [exe, "--boot-trace"], [
            "completed 60 main-loop frames cleanly with 0 stubs/frame",
        ]),
        ("boot_title", [exe, "--boot-title"], [
            "[TITLE_STATE] frame=7 tick=6 state=5 sel=1 rdy=1 f10=0",
            "completed 59 live ticks (frames #2..#60) across all 4/4 TITLE tasks!",
        ]),
        ("boot_title_input", [exe, "--boot-title-input"], [
            "[TITLE_ACTION] enter titleConfig (0x002f4ca0)!",
            '[FLW0_COMM] 0x4e msg[2]="Please select a difficulty level."',
            "[TITLE_STATE] frame=30 tick=29 state=5 sel=2 rdy=1 f10=0",
        ]),
        ("boot_title_actions", [exe, "--boot-title-actions"], [
            "[TITLE_STATE] frame=15 tick=14 state=6 sel=0 rdy=1 f10=0",
            "[TITLE_STATE] frame=16 tick=15 state=12 sel=0 rdy=1 f10=0",
            "[TITLE_ACTION] NEW GAME -> Scene_Change(scene=4)!",
        ]),
        ("window_10_frames", [exe, "--window", "--window-frames", "10"], [
            "bg_stex=4/4",
            "portraits=4/4",
            "cmd_draws=3",
            "exiting cleanly (rc=0)",
        ]),
        ("unit_tests_19", [py, "tools/pc_host/run_all_tests.py"], [
            "SUMMARY: 19/19 PASS, 0 FAIL",
        ]),
    ]

    results = []
    passed = 0
    failed = 0
    for name, cmd, required in checks:
        res = run_step(name, cmd, required)
        if name == "window_10_frames" and res["ok"]:
            m = re.search(r"pica_px=(\d+)", res["output"])
            px = int(m.group(1)) if m else 0
            if px <= 100000:
                res["ok"] = False
                res["missing"].append(f"pica_px>100000 (got {px})")
        del res["output"]
        results.append(res)
        status = "PASS" if res["ok"] else "FAIL"
        print(f"[{status}] {name}: rc={res['returncode']}" + (f" missing={res['missing']}" if res["missing"] else ""))
        if res["ok"]:
            passed += 1
        else:
            failed += 1

    report = {
        "passed": passed,
        "failed": failed,
        "total": len(results),
        "all_ok": (failed == 0),
        "checks": results,
    }
    REPORT_PATH.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(f"SUMMARY: {passed}/{len(results)} PASS, {failed} FAIL -> {REPORT_PATH.as_posix()}")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
