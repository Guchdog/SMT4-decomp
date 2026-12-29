#!/usr/bin/env python3
"""One-command regression runner for all standalone zero-heap PC-host test suites."""

from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

TESTS = [
    ("nw4c_parser", "tools/pc_host/test_nw4c_parser.cpp"),
    ("pica200_vs", "tools/pc_host/test_pica200_vs.cpp"),
    ("pica200_rast", "tools/pc_host/test_pica200_rast.cpp"),
    ("stex_decoder", "tools/pc_host/test_stex_decoder.cpp"),
    ("cgfx_cmdl", "tools/pc_host/test_cgfx_cmdl.cpp"),
    ("bcstm_decoder", "tools/pc_host/test_bcstm_decoder.cpp"),
    ("tmtex_parser", "tools/pc_host/test_tmtex_parser.cpp"),
    ("pica200_cmdlist", "tools/pc_host/test_pica200_cmdlist.cpp"),
    ("pica200_pipeline", "tools/pc_host/test_pica200_pipeline.cpp"),
    ("pica200_3d_scene", "tools/pc_host/test_pica200_3d_scene.cpp"),
    ("mbm_parser", "tools/pc_host/test_mbm_parser.cpp"),
    ("atbc_parser", "tools/pc_host/test_atbc_parser.cpp"),
    ("tbb_parser", "tools/pc_host/test_tbb_parser.cpp"),
    ("flw0_parser", "tools/pc_host/test_flw0_parser.cpp"),
    ("title_config_assets", "tools/pc_host/test_title_config_assets.cpp"),
    ("flw0_vm", "tools/pc_host/test_flw0_vm.cpp"),
    ("title_bam_assets", "tools/pc_host/test_title_bam_assets.cpp"),
    ("cgfx_txob", "tools/pc_host/test_cgfx_txob.cpp"),
    ("txob_all", "tools/pc_host/test_txob_all.cpp"),
    ("title_sobj_scan", "tools/pc_host/test_title_sobj_scan.cpp"),
    ("pica200_tev", "tools/pc_host/test_pica200_tev.cpp"),
    ("pica200_tev_rast", "tools/pc_host/test_pica200_tev_rast.cpp"),
    ("title_1_textured", "tools/pc_host/test_title_1_textured.cpp"),
    ("e001_event", "tools/pc_host/test_e001_event.cpp"),
    ("dsp_stream", "tools/pc_host/test_dsp_stream.cpp"),
    ("post_e001_assets", "tools/pc_host/test_post_e001_assets.cpp"),
]

DEFAULT_CLANGXX = Path(r"C:\msys64\clang64\bin\clang++.exe")
OUT_DIR = Path("build/agent-work/pc-host-tests")


def find_clangxx() -> str:
    env_cxx = os.environ.get("CXX")
    if env_cxx:
        return env_cxx
    if DEFAULT_CLANGXX.exists():
        return str(DEFAULT_CLANGXX)
    return "clang++"


def main() -> int:
    repo_root = Path(__file__).resolve().parents[2]
    os.chdir(repo_root)
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    cxx = find_clangxx()
    passed = 0
    failed = 0

    for name, src in TESTS:
        exe = OUT_DIR / f"test_{name}.exe"
        compile_cmd = [
            cxx,
            "-std=c++17",
            "-O2",
            "-Wall",
            "-Wextra",
            "-Werror",
            "-static",
            src,
            "-o",
            str(exe),
        ]
        comp = subprocess.run(compile_cmd, capture_output=True, text=True)
        if comp.returncode != 0:
            print(f"[FAIL] {name}: compile exit={comp.returncode}")
            if comp.stdout:
                print(comp.stdout.strip())
            if comp.stderr:
                print(comp.stderr.strip())
            failed += 1
            continue

        run = subprocess.run([str(exe)], capture_output=True, text=True)
        if run.returncode != 0:
            print(f"[FAIL] {name}: run exit={run.returncode}")
            if run.stdout:
                print(run.stdout.strip())
            if run.stderr:
                print(run.stderr.strip())
            failed += 1
            continue

        last_line = next(
            (ln.strip() for ln in reversed(run.stdout.splitlines()) if ln.strip()),
            "OK",
        )
        print(f"[PASS] {name}: {last_line}")
        passed += 1

    total = len(TESTS)
    print(f"SUMMARY: {passed}/{total} PASS, {failed} FAIL (0 warnings required via -Werror)")
    return 0 if failed == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
