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
from concurrent.futures import ThreadPoolExecutor
import json
import subprocess
import sys
from pathlib import Path
from typing import Any

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools import build_check, gen_linker_symdefs

DEFAULT_CLANG = Path("C:/msys64/clang64/bin/clang++.exe")
DEFAULT_LLD = Path("C:/msys64/clang64/bin/ld.lld.exe")
DEFAULT_LLVM_SIZE = Path("C:/msys64/clang64/bin/llvm-size.exe")
DEFAULT_LLVM_NM = Path("C:/msys64/clang64/bin/llvm-nm.exe")
STOCK_TEXT_BYTES = 0x2FE624
STOCK_TEXT_ALIGNED_BYTES = 0x2FF000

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

void *__aeabi_memcpy(void *dest, const void *src, uint32_t n) {
    uint8_t *d = static_cast<uint8_t *>(dest);
    const uint8_t *s = static_cast<const uint8_t *>(src);
    for (uint32_t i = 0; i < n; ++i) {
        d[i] = s[i];
    }
    return dest;
}

typedef struct {
    uint32_t quot;
    uint32_t rem;
} uidivmod_ret;

uidivmod_ret __aeabi_uidivmod(uint32_t num, uint32_t den) {
    uidivmod_ret out = {0u, 0u};
    if (den == 0u) {
        return out;
    }
    uint32_t q = __aeabi_uidiv(num, den);
    out.quot = q;
    out.rem = num - q * den;
    return out;
}

int32_t __aeabi_idiv(int32_t num, int32_t den) {
    return __aeabi_idivmod(num, den).quot;
}

uint64_t __aeabi_llsr(uint64_t val, int32_t shift) {
    if (shift <= 0) {
        return val;
    }
    if (shift >= 64) {
        return 0ULL;
    }
    uint32_t lo = static_cast<uint32_t>(val);
    uint32_t hi = static_cast<uint32_t>(val >> 32);
    if (shift >= 32) {
        return static_cast<uint64_t>(hi >> (shift - 32));
    }
    uint32_t new_lo = (lo >> shift) | (hi << (32 - shift));
    uint32_t new_hi = hi >> shift;
    return static_cast<uint64_t>(new_lo) | (static_cast<uint64_t>(new_hi) << 32);
}

static void __aeabi_uldivmod_impl(uint64_t num, uint64_t den, uint64_t *out_q, uint64_t *out_r) asm("__aeabi_uldivmod_impl");
__attribute__((used)) static void __aeabi_uldivmod_impl(uint64_t num, uint64_t den, uint64_t *out_q, uint64_t *out_r) {
    if (den == 0ULL) {
        *out_q = 0ULL;
        *out_r = 0ULL;
        return;
    }
    uint32_t num_lo = static_cast<uint32_t>(num);
    uint32_t num_hi = static_cast<uint32_t>(num >> 32);
    uint64_t q = 0ULL;
    uint64_t r = 0ULL;
    for (int i = 63; i >= 0; --i) {
        uint32_t bit = (i >= 32) ? ((num_hi >> (i - 32)) & 1u) : ((num_lo >> i) & 1u);
        r = (r << 1) | bit;
        if (r >= den) {
            r -= den;
            q |= (1ULL << i);
        }
    }
    *out_q = q;
    *out_r = r;
}

// ARM EABI returns quotient in (r0, r1) and remainder in (r2, r3).
__attribute__((naked)) void __aeabi_uldivmod(uint64_t /*num*/, uint64_t /*den*/) {
    asm volatile(
        "push {lr}\\n"
        "sub sp, sp, #24\\n"
        "add ip, sp, #8\\n"
        "str ip, [sp, #0]\\n"
        "add ip, sp, #16\\n"
        "str ip, [sp, #4]\\n"
        "bl __aeabi_uldivmod_impl\\n"
        "add ip, sp, #8\\n"
        "ldm ip, {r0, r1, r2, r3}\\n"
        "add sp, sp, #24\\n"
        "pop {pc}\\n"
    );
}

uint64_t __aeabi_llsl(uint64_t val, int32_t shift) {
    if (shift <= 0) {
        return val;
    }
    if (shift >= 64) {
        return 0ULL;
    }
    return val << shift;
}

int64_t __aeabi_lasr(int64_t val, int32_t shift) {
    if (shift <= 0) {
        return val;
    }
    if (shift >= 64) {
        return val < 0 ? -1LL : 0LL;
    }
    return val >> shift;
}

uint32_t __aeabi_uread4(const void *ptr) {
    const uint8_t *b = static_cast<const uint8_t *>(ptr);
    return static_cast<uint32_t>(b[0])
         | (static_cast<uint32_t>(b[1]) << 8)
         | (static_cast<uint32_t>(b[2]) << 16)
         | (static_cast<uint32_t>(b[3]) << 24);
}

uint64_t __aeabi_uread8(const void *ptr) {
    const uint8_t *b = static_cast<const uint8_t *>(ptr);
    uint64_t lo = __aeabi_uread4(b);
    uint64_t hi = __aeabi_uread4(b + 4);
    return lo | (hi << 32);
}

void __aeabi_uwrite4(uint32_t val, void *ptr) {
    uint8_t *b = static_cast<uint8_t *>(ptr);
    b[0] = static_cast<uint8_t>(val & 0xFFu);
    b[1] = static_cast<uint8_t>((val >> 8) & 0xFFu);
    b[2] = static_cast<uint8_t>((val >> 16) & 0xFFu);
    b[3] = static_cast<uint8_t>((val >> 24) & 0xFFu);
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


def compile_stub(
    clang_path: Path,
    resource_dir: str,
    src_path: Path,
    out_obj: Path,
    *,
    opt_flag: str = "-O2",
) -> None:
    cmd = [
        str(clang_path),
        "--target=armv6k-none-eabihf",
        "-mcpu=mpcore",
        "-mfpu=vfpv2",
        "-mfloat-abi=hard",
        "-marm",
        "-std=c++20",
        opt_flag,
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


def _compile_all_tus(clang_path: Path, tu_obj_dir: Path, opt_flag: str, jobs: int) -> None:
    flags = [opt_flag if f == "-O2" else f for f in build_check.get_armv6k_flags(ROOT, clang_path)]
    src_files = sorted((ROOT / "src").rglob("*.cpp"))

    def _one(src: Path) -> tuple[str, int, str]:
        obj = tu_obj_dir / src.relative_to(ROOT / "src").with_suffix(".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        proc = subprocess.run([str(clang_path), *flags, "-c", str(src), "-o", str(obj)], capture_output=True, text=True)
        return str(src), proc.returncode, proc.stderr or proc.stdout

    errors: list[tuple[str, int, str]] = []
    with ThreadPoolExecutor(max_workers=max(1, jobs)) as ex:
        for src_s, rc, msg in ex.map(_one, src_files):
            if rc != 0:
                errors.append((src_s, rc, msg))
    if errors:
        raise RuntimeError(f"{len(errors)} TU compile error(s); first={errors[0][0]}:\n{errors[0][2]}")


def compute_size_report(summary: dict[str, Any]) -> dict[str, Any]:
    text_b = int(summary.get("text_bytes", 0))
    return {
        "opt_flag": summary.get("opt_flag", "-O2"),
        "text_bytes": text_b,
        "text_hex": f"0x{text_b:x}",
        "data_bytes": int(summary.get("data_bytes", 0)),
        "bss_bytes": int(summary.get("bss_bytes", 0)),
        "elf_bytes": int(summary.get("elf_bytes", 0)),
        "stock_text_bytes": STOCK_TEXT_BYTES,
        "stock_text_aligned_bytes": STOCK_TEXT_ALIGNED_BYTES,
        "delta_vs_stock_text": text_b - STOCK_TEXT_BYTES,
        "delta_vs_stock_aligned": text_b - STOCK_TEXT_ALIGNED_BYTES,
        "fits_stock_text_aligned": text_b <= STOCK_TEXT_ALIGNED_BYTES,
    }


def link_smt4_elf(
    out_dir: Path,
    *,
    obj_dir: Path | None = None,
    compile_first: bool = False,
    opt_flag: str = "-O2",
    size_report: bool = False,
    linker_script: Path | None = None,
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
        if opt_flag == "-O2":
            proc = subprocess.run(
                [sys.executable, str(ROOT / "tools" / "build_check.py"), "-j", str(jobs), "--out-dir", str(tu_obj_dir)],
                capture_output=True,
                text=True,
            )
            if proc.returncode != 0:
                raise RuntimeError(f"build_check.py failed (rc={proc.returncode}):\n{proc.stderr or proc.stdout}")
        else:
            _compile_all_tus(clang_path, tu_obj_dir, opt_flag, jobs)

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
    compile_stub(clang_path, resource_dir, aeabi_cpp, aeabi_obj, opt_flag=opt_flag)
    compile_stub(clang_path, resource_dir, cpp_rt_cpp, cpp_rt_obj, opt_flag=opt_flag)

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

    gen_linker_symdefs.emit_symdefs_ld(
        resolved,
        symdefs_ld,
        include_sections=(linker_script is None),
    )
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
    script_args: list[str] = []
    if linker_script is not None:
        script_args.extend(["-T", str(linker_script)])
    script_args.extend(["-T", str(symdefs_ld)])
    link_cmd = [
        str(lld_path),
        "-flavor",
        "gnu",
        "-m",
        "armelf_linux_eabi",
        *script_args,
        "-o",
        str(out_elf),
        "--no-demangle",
        "--error-limit=0",
        *[str(p) for p in all_objs],
    ]
    link_proc = subprocess.run(link_cmd, capture_output=True, text=True)

    summary: dict[str, Any] = {
        "link_exit": link_proc.returncode,
        "opt_flag": opt_flag,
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

    if size_report:
        summary["size_report"] = compute_size_report(summary)

    (out_dir / "link_summary.json").write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
    return summary


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--out-dir", type=Path, required=True, help="Output directory for smt4.elf and reports")
    ap.add_argument("--obj-dir", type=Path, default=None, help="Existing directory of compiled .o files (defaults to --out-dir)")
    ap.add_argument("--compile", action="store_true", help="Compile all TUs before linking")
    ap.add_argument("--opt-flag", choices=["-O2", "-Os", "-Oz"], default="-O2", help="Optimization flag for stubs and --compile builds")
    ap.add_argument("--size-report", action="store_true", help="Include size deltas vs stock code.bin .text (0x2FE624 / 0x2FF000)")
    ap.add_argument("--linker-script", type=Path, default=None, help="Optional custom ARM linker script (disables auto SECTIONS in symdefs)")
    ap.add_argument("-j", "--jobs", type=int, default=4, help="Compiler jobs when --compile is set")
    ap.add_argument("--functions-csv", type=Path, default=gen_linker_symdefs.DEFAULT_FUNCTIONS_CSV)
    args = ap.parse_args(argv)

    summary = link_smt4_elf(
        args.out_dir,
        obj_dir=args.obj_dir,
        compile_first=args.compile,
        opt_flag=args.opt_flag,
        size_report=args.size_report,
        linker_script=args.linker_script,
        jobs=args.jobs,
        functions_csv=args.functions_csv,
    )
    print(json.dumps({k: v for k, v in summary.items() if k != "unresolved_symbols"}, indent=2))
    return 0 if summary["link_exit"] == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
