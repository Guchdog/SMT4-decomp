#!/usr/bin/env python3
"""One-command reproducible builder for the native Windows i686 `smt4_host.exe`.

Pipeline:
  1. Generate & assemble `host_shims.o` + `host_aliases.o` via `tools/gen_pc_host_shims.py`.
  2. Emit & assemble `host_crt_compat.o` (`___chkstk_ms` helper for mingw32 CRT without libgcc).
  3. Compile `tools/pc_host/host_main.cpp` (`-fno-exceptions -fno-rtti -DSMT4_HOST_BUILD`).
  4. Link all 204 game TU `.o` files + host objects into `smt4_host.exe` with `lld`.
  5. Run `smt4_host.exe --self-test` against `extracted/exefs/code.bin` (unless `--no-run`).
"""
from __future__ import annotations

import argparse
import json
import subprocess
import sys
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import gen_pc_host_shims, link_smt4_elf

DEFAULT_OBJ_DIR = gen_pc_host_shims.DEFAULT_OBJ_DIR
DEFAULT_OUT_DIR = gen_pc_host_shims.DEFAULT_OUT_DIR
DEFAULT_CODE_BIN = ROOT / "extracted" / "exefs" / "code.bin"
DEFAULT_MINGW32_LIB = Path("C:/msys64/mingw32/lib")
DEFAULT_HOST_MAIN = ROOT / "tools" / "pc_host" / "host_main.cpp"
DEFAULT_GUEST_ARENA = ROOT / "tools" / "pc_host" / "guest_arena.s"

HOST_CRT_COMPAT_S = """\
.text
.globl ___chkstk_ms
___chkstk_ms:
    pushl %ecx
    pushl %eax
    cmpl $0x1000, %eax
    leal 12(%esp), %ecx
    jb 2f
1:
    subl $0x1000, %ecx
    orl $0, (%ecx)
    subl $0x1000, %eax
    cmpl $0x1000, %eax
    ja 1b
2:
    subl %eax, %ecx
    orl $0, (%ecx)
    popl %eax
    popl %ecx
    ret
"""


def build_pc_host(
    *,
    obj_dir: Path = DEFAULT_OBJ_DIR,
    out_dir: Path = DEFAULT_OUT_DIR,
    code_bin: Path = DEFAULT_CODE_BIN,
    mingw32_lib: Path = DEFAULT_MINGW32_LIB,
    clang_path: Path = link_smt4_elf.DEFAULT_CLANG,
    llvm_nm: Path = link_smt4_elf.DEFAULT_LLVM_NM,
    target: str = gen_pc_host_shims.DEFAULT_TARGET,
    run_self_test: bool = True,
) -> dict[str, Any]:
    out_dir.mkdir(parents=True, exist_ok=True)

    # Step 1: regenerate host shims & aliases (with CRT_DEFERRED_SYMS excluded).
    shim_report = gen_pc_host_shims.generate_and_verify(
        obj_dir,
        out_dir,
        clang_path=clang_path,
        llvm_nm=llvm_nm,
        target=target,
        stub_unresolved_addrs=True,
    )
    if shim_report["raw_unresolved_count"] != 0:
        raise RuntimeError(f"shim closure left {shim_report['raw_unresolved_count']} unresolved symbols")

    # Step 2: emit & assemble ___chkstk_ms CRT compatibility helper.
    crt_compat_s = out_dir / "host_crt_compat.s"
    crt_compat_o = out_dir / "host_crt_compat.o"
    crt_compat_s.write_text(HOST_CRT_COMPAT_S, encoding="utf-8")
    proc_crt = subprocess.run(
        [str(clang_path), f"--target={target}", "-c", str(crt_compat_s), "-o", str(crt_compat_o)],
        capture_output=True,
        text=True,
    )
    if proc_crt.returncode != 0:
        raise RuntimeError(f"failed to assemble host_crt_compat.s:\n{proc_crt.stderr or proc_crt.stdout}")

    # Step 2b: emit & assemble guest_arena.s (claims literal 3DS VA 0x00101000..0x00801000
    # inside the PE image BEFORE ntdll maps NLS/locale tables over 0x00400000).
    guest_arena_o = out_dir / "guest_arena.o"
    proc_ga = subprocess.run(
        [str(clang_path), f"--target={target}", "-c", str(DEFAULT_GUEST_ARENA), "-o", str(guest_arena_o)],
        capture_output=True,
        text=True,
    )
    if proc_ga.returncode != 0:
        raise RuntimeError(f"failed to assemble guest_arena.s:\n{proc_ga.stderr or proc_ga.stdout}")

    # Step 3: compile tools/pc_host/host_main.cpp.
    host_main_o = out_dir / "host_main.o"
    proc_main = subprocess.run(
        [
            str(clang_path),
            f"--target={target}",
            "-std=c++17",
            "-O2",
            "-fno-exceptions",
            "-fno-rtti",
            "-DSMT4_HOST_BUILD",
            "-I",
            str(ROOT / "include"),
            "-c",
            str(DEFAULT_HOST_MAIN),
            "-o",
            str(host_main_o),
        ],
        capture_output=True,
        text=True,
    )
    if proc_main.returncode != 0:
        raise RuntimeError(f"failed to compile host_main.cpp:\n{proc_main.stderr or proc_main.stdout}")

    # Step 4: link all 204 game TUs + host objects into smt4_host.exe.
    tu_objs = sorted(obj_dir.glob("*.o"))
    if not tu_objs:
        raise RuntimeError(f"No TU .o files found under {obj_dir}")
    # Place host objects BEFORE game TU objects so explicit host overrides
    # (e.g. nn::os::LightLock::Lock) take precedence with --allow-multiple-definition.
    all_objs = [
        host_main_o,
        out_dir / "host_shims.o",
        crt_compat_o,
        *tu_objs,
        out_dir / "host_aliases.o",
    ]
    rsp = out_dir / "host_link.rsp"
    rsp.write_text("\n".join(o.as_posix() for o in all_objs) + "\n", encoding="utf-8")

    exe = out_dir / "smt4_host.exe"
    crt2 = mingw32_lib / "crt2.o"
    link_cmd = [
        str(clang_path),
        f"--target={target}",
        "-fuse-ld=lld",
        "-nostdlib",
        guest_arena_o.as_posix(),
        crt2.as_posix(),
        "-L",
        mingw32_lib.as_posix(),
        "-o",
        exe.as_posix(),
        f"@{rsp.as_posix()}",
        "-Wl,--allow-multiple-definition",
        "-Wl,--image-base=0x00100000",
        "-Wl,--disable-dynamicbase",
        "-lmingw32",
        "-lmoldname",
        "-lmingwex",
        "-lmsvcrt",
        "-lkernel32",
        "-luser32",
        "-lgdi32",
        "-lshell32",
        "-ladvapi32",
    ]
    proc_link = subprocess.run(link_cmd, capture_output=True, text=True)
    if proc_link.returncode != 0:
        raise RuntimeError(f"link failed (rc={proc_link.returncode}):\n{proc_link.stderr or proc_link.stdout}")

    report: dict[str, Any] = {
        "target": target,
        "tu_obj_count": len(tu_objs),
        "total_obj_count": len(all_objs),
        "exe_path": str(exe),
        "exe_bytes": exe.stat().st_size if exe.exists() else 0,
        "link_exit": proc_link.returncode,
        "shim_closure": {
            "defined_raw_count": shim_report["defined_raw_count"],
            "defined_normalized_count": shim_report["defined_normalized_count"],
            "alias_count": shim_report["alias_count"],
            "crt_deferred": shim_report["resolution_counts"].get("crt_deferred", 0),
            "stubbed_symbol_count": shim_report["stubbed_symbol_count"],
            "raw_unresolved_count": shim_report["raw_unresolved_count"],
            "normalized_unresolved_count": shim_report["normalized_unresolved_count"],
        },
        "self_test_ran": False,
        "self_test_exit": None,
        "self_test_stdout": "",
    }

    # Step 5: run self-test smoke verification.
    if run_self_test:
        proc_run = subprocess.run(
            [str(exe), "--self-test", "--code-bin", str(code_bin)],
            capture_output=True,
            text=True,
            timeout=30,
        )
        report["self_test_ran"] = True
        report["self_test_exit"] = proc_run.returncode
        report["self_test_stdout"] = proc_run.stdout
        if proc_run.stderr:
            report["self_test_stderr"] = proc_run.stderr

    (out_dir / "build_report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--obj-dir", type=Path, default=DEFAULT_OBJ_DIR)
    ap.add_argument("--out-dir", type=Path, default=DEFAULT_OUT_DIR)
    ap.add_argument("--code-bin", type=Path, default=DEFAULT_CODE_BIN)
    ap.add_argument("--mingw32-lib", type=Path, default=DEFAULT_MINGW32_LIB)
    ap.add_argument("--no-run", action="store_true", help="Skip running smt4_host.exe --self-test")
    args = ap.parse_args(argv)

    report = build_pc_host(
        obj_dir=args.obj_dir,
        out_dir=args.out_dir,
        code_bin=args.code_bin,
        mingw32_lib=args.mingw32_lib,
        run_self_test=not args.no_run,
    )
    print(json.dumps({k: v for k, v in report.items() if k != "self_test_stdout"}, indent=2))
    if report["self_test_ran"]:
        print(report["self_test_stdout"].rstrip())
    if report["link_exit"] != 0:
        return 1
    if report["self_test_ran"] and report["self_test_exit"] != 0:
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
