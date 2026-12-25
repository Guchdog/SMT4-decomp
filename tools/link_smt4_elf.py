#!/usr/bin/env python3
"""Reproducible one-command ARMv6K linker wrapper producing `smt4.elf`.

Compiles minimal freestanding `__aeabi_*` and C++ `operator new/delete` runtime
stubs, resolves external `code.bin` symbols via `tools/gen_linker_symdefs.py`,
links all compiled translation units with `ld.lld`, and prints a structured
JSON summary (`link_exit`, `elf_bytes`, `text_bytes`, `data_bytes`,
`bss_bytes`, `sym_count`, `resolved`, `unresolved`).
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

from tools import gen_linker_symdefs

DEFAULT_CLANG = Path("C:/msys64/clang64/bin/clang++.exe")
DEFAULT_LLD = Path("C:/msys64/clang64/bin/ld.lld.exe")
DEFAULT_LLVM_SIZE = Path("C:/msys64/clang64/bin/llvm-size.exe")
DEFAULT_LLVM_NM = Path("C:/msys64/clang64/bin/llvm-nm.exe")

AEABI_STUBS_CPP = """\
#include <stdint.h>

extern "C" {

void __aeabi_memclr4(void *dest, uint32_t n) {
    uint32_t *w = static_cast<uint32_t *>(dest);
    uint32_t count = n >> 2;
    for (uint32_t i = 0; i < count; ++i) {
        w[i] = 0u;
    }
    uint8_t *b = reinterpret_cast<uint8_t *>(w + count);
    uint32_t rem = n & 3u;
    for (uint32_t i = 0; i < rem; ++i) {
        b[i] = 0u;
    }
}

void __aeabi_memclr8(void *dest, uint32_t n) {
    __aeabi_memclr4(dest, n);
}

uint32_t __aeabi_uidiv(uint32_t num, uint32_t den) {
    if (den == 0u) {
        return 0u;
    }
    uint32_t q = 0u;
    uint32_t rem = 0u;
    for (int i = 31; i >= 0; --i) {
        rem = (rem << 1) | ((num >> i) & 1u);
        if (rem >= den) {
            rem -= den;
            q |= (1u << i);
        }
    }
    return q;
}

typedef struct {
    int32_t quot;
    int32_t rem;
} idivmod_ret;

idivmod_ret __aeabi_idivmod(int32_t num, int32_t den) {
    idivmod_ret out = {0, 0};
    if (den == 0) {
        return out;
    }
    bool neg_q = (num < 0) != (den < 0);
    bool neg_r = (num < 0);
    uint32_t un = (num < 0) ? (0u - static_cast<uint32_t>(num)) : static_cast<uint32_t>(num);
    uint32_t ud = (den < 0) ? (0u - static_cast<uint32_t>(den)) : static_cast<uint32_t>(den);
    uint32_t uq = __aeabi_uidiv(un, ud);
    uint32_t ur = un - uq * ud;
    out.quot = neg_q ? static_cast<int32_t>(0u - uq) : static_cast<int32_t>(uq);
    out.rem = neg_r ? static_cast<int32_t>(0u - ur) : static_cast<int32_t>(ur);
    return out;
}

void *__aeabi_vec_ctor_nocookie_nodtor(
    void *array_addr,
    void *(*ctor)(void *),
    uint32_t elem_size,
    uint32_t elem_count
) {
    if (!ctor) {
        return array_addr;
    }
    uint8_t *p = static_cast<uint8_t *>(array_addr);
    for (uint32_t i = 0; i < elem_count; ++i) {
        ctor(p + i * elem_size);
    }
    return array_addr;
}

} // extern "C"
"""

CPP_RUNTIME_STUBS_CPP = """\
#include <stddef.h>
#include <stdint.h>

extern "C" void *AsdMem_Alloc(uint32_t size, uint32_t align);

void *operator new(size_t size) {
    return AsdMem_Alloc(static_cast<uint32_t>(size), 4u);
}

void *operator new[](size_t size) {
    return AsdMem_Alloc(static_cast<uint32_t>(size), 4u);
}

void operator delete(void *ptr) noexcept {
    (void)ptr;
}

void operator delete(void *ptr, size_t size) noexcept {
    (void)ptr;
    (void)size;
}

void operator delete[](void *ptr) noexcept {
    (void)ptr;
}

void operator delete[](void *ptr, size_t size) noexcept {
    (void)ptr;
    (void)size;
}

// Hardware-faithful freestanding VFPv2 `sqrtf` for pre-v5 `__builtin_sqrtf` callers.
extern "C" float sqrtf(float x) {
    float r;
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
    return r;
}
"""


def parse_llvm_size(text: str) -> dict[str, int]:
    """Parse BSD-format `llvm-size` output into `{text_bytes, data_bytes, bss_bytes}`."""
    lines = [ln.strip() for ln in text.splitlines() if ln.strip()]
    if len(lines) < 2:
        return {"text_bytes": 0, "data_bytes": 0, "bss_bytes": 0}
    parts = lines[1].split()
    if len(parts) < 3:
        return {"text_bytes": 0, "data_bytes": 0, "bss_bytes": 0}
    return {
        "text_bytes": int(parts[0]),
        "data_bytes": int(parts[1]),
        "bss_bytes": int(parts[2]),
    }


def compile_stub(clang_path: Path, resource_dir: str, src_path: Path, out_obj: Path) -> None:
    cmd = [
        str(clang_path),
        "--target=armv6k-none-eabihf",
        "-mcpu=mpcore",
        "-mfpu=vfpv2",
        "-mfloat-abi=hard",
        "-marm",
        "-std=c++20",
        "-O2",
        "-ffreestanding",
        "-fno-exceptions",
        "-fno-rtti",
        "-nostdinc",
        "-isystem",
        str(Path(resource_dir) / "include"),
        "-isystem",
        str(ROOT / "include" / "freestanding"),
        "-I",
        str(ROOT / "include"),
        "-c",
        str(src_path),
        "-o",
        str(out_obj),
    ]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    if proc.returncode != 0:
        raise RuntimeError(f"failed to compile {src_path.name}:\n{proc.stderr or proc.stdout}")


def link_smt4_elf(
    out_dir: Path,
    *,
    obj_dir: Path | None = None,
    compile_first: bool = False,
    jobs: int = 4,
    clang_path: Path = DEFAULT_CLANG,
    lld_path: Path = DEFAULT_LLD,
    llvm_size_path: Path = DEFAULT_LLVM_SIZE,
    llvm_nm_path: Path = DEFAULT_LLVM_NM,
    functions_csv: Path = gen_linker_symdefs.DEFAULT_FUNCTIONS_CSV,
) -> dict[str, Any]:
    out_dir.mkdir(parents=True, exist_ok=True)
    tu_obj_dir = obj_dir or out_dir
    if compile_first:
        proc = subprocess.run(
            [sys.executable, str(ROOT / "tools" / "build_check.py"), "-j", str(jobs), "--out-dir", str(tu_obj_dir)],
            capture_output=True,
            text=True,
        )
        if proc.returncode != 0:
            raise RuntimeError(f"build_check.py failed (rc={proc.returncode}):\n{proc.stderr or proc.stdout}")

    res_proc = subprocess.run([str(clang_path), "-print-resource-dir"], capture_output=True, text=True, check=True)
    resource_dir = res_proc.stdout.strip()

    link_work = out_dir / "_link_work"
    link_work.mkdir(parents=True, exist_ok=True)
    aeabi_cpp = link_work / "aeabi_stubs.cpp"
    aeabi_obj = link_work / "aeabi_stubs.o"
    cpp_rt_cpp = link_work / "cpp_runtime_stubs.cpp"
    cpp_rt_obj = link_work / "cpp_runtime_stubs.o"
    aeabi_cpp.write_text(AEABI_STUBS_CPP, encoding="utf-8")
    cpp_rt_cpp.write_text(CPP_RUNTIME_STUBS_CPP, encoding="utf-8")
    compile_stub(clang_path, resource_dir, aeabi_cpp, aeabi_obj)
    compile_stub(clang_path, resource_dir, cpp_rt_cpp, cpp_rt_obj)

    tu_objs = sorted(
        p for p in tu_obj_dir.rglob("*.o") if p.resolve() not in {aeabi_obj.resolve(), cpp_rt_obj.resolve()}
        and "_link_work" not in p.parts
        and p.name not in {"aeabi_stubs.o", "cpp_runtime_stubs.o"}
    )
    if not tu_objs:
        raise RuntimeError(f"No compiled .o files found under {tu_obj_dir}")

    all_objs = [*tu_objs, aeabi_obj, cpp_rt_obj]
    symdefs_ld = out_dir / "smt4_symdefs.ld"
    symdefs_report_path = out_dir / "symdefs_report.json"

    csv_map = gen_linker_symdefs.load_csv_map(functions_csv)
    comment_hints = gen_linker_symdefs.scan_comment_hints([ROOT / "src", ROOT / "include"])
    probe_elf = link_work / "probe.elf"
    undef = gen_linker_symdefs.collect_undefined_symbols(lld_path, all_objs, probe_elf)
    if probe_elf.exists():
        probe_elf.unlink()

    resolved: dict[str, int] = {}
    counts = {"csv": 0, "hex_suffix": 0, "comment_hint": 0, "verified_override": 0}
    unresolved: list[str] = []
    for sym in undef:
        addr, source = gen_linker_symdefs.resolve_symbol(sym, csv_map, comment_hints)
        if addr is not None and source is not None:
            resolved[sym] = addr
            counts[source] += 1
        else:
            unresolved.append(sym)

    gen_linker_symdefs.emit_symdefs_ld(resolved, symdefs_ld, include_sections=True)
    symdefs_report = {
        "object_count": len(all_objs),
        "total_undefined": len(undef),
        "resolved_count": len(resolved),
        "resolved_by_source": counts,
        "unresolved_count": len(unresolved),
        "unresolved_symbols": unresolved,
        "out_ld": str(symdefs_ld),
    }
    symdefs_report_path.write_text(json.dumps(symdefs_report, indent=2) + "\n", encoding="utf-8")

    out_elf = out_dir / "smt4.elf"
    link_cmd = [
        str(lld_path),
        "-flavor",
        "gnu",
        "-m",
        "armelf_linux_eabi",
        "-T",
        str(symdefs_ld),
        "-o",
        str(out_elf),
        "--no-demangle",
        "--error-limit=0",
        *[str(p) for p in all_objs],
    ]
    link_proc = subprocess.run(link_cmd, capture_output=True, text=True)

    summary: dict[str, Any] = {
        "link_exit": link_proc.returncode,
        "obj_count": len(all_objs),
        "tu_obj_count": len(tu_objs),
        "elf_path": str(out_elf),
        "elf_bytes": out_elf.stat().st_size if out_elf.exists() else 0,
        "text_bytes": 0,
        "data_bytes": 0,
        "bss_bytes": 0,
        "sym_count": 0,
        "resolved": len(resolved),
        "resolved_by_source": counts,
        "unresolved": len(unresolved),
        "unresolved_symbols": unresolved,
        "warnings": (link_proc.stderr or "").count("warning:"),
    }
    if link_proc.returncode == 0 and out_elf.exists():
        size_proc = subprocess.run([str(llvm_size_path), str(out_elf)], capture_output=True, text=True)
        if size_proc.returncode == 0:
            summary.update(parse_llvm_size(size_proc.stdout))
        nm_proc = subprocess.run([str(llvm_nm_path), str(out_elf)], capture_output=True, text=True)
        if nm_proc.returncode == 0:
            summary["sym_count"] = sum(1 for ln in nm_proc.stdout.splitlines() if ln.strip())
    elif link_proc.stderr:
        summary["stderr_tail"] = link_proc.stderr[-1000:]

    (out_dir / "link_summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    return summary


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--out-dir", type=Path, required=True, help="Output directory for smt4.elf and reports")
    ap.add_argument("--obj-dir", type=Path, default=None, help="Existing directory of compiled .o files (defaults to --out-dir)")
    ap.add_argument("--compile", action="store_true", help="Run tools/build_check.py before linking")
    ap.add_argument("-j", "--jobs", type=int, default=4, help="Compiler jobs when --compile is set")
    ap.add_argument("--functions-csv", type=Path, default=gen_linker_symdefs.DEFAULT_FUNCTIONS_CSV)
    args = ap.parse_args(argv)

    summary = link_smt4_elf(
        args.out_dir,
        obj_dir=args.obj_dir,
        compile_first=args.compile,
        jobs=args.jobs,
        functions_csv=args.functions_csv,
    )
    print(json.dumps({k: v for k, v in summary.items() if k != "unresolved_symbols"}, indent=2))
    return 0 if summary["link_exit"] == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
