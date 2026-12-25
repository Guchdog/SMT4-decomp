#!/usr/bin/env python3
"""Generate a deterministic GNU ld / lld PROVIDE() symbol-definition script.

Resolves undefined symbols reported by linking compiled ARMv6K .o objects
against:
  1. `config/functions.csv` (`name -> address`)
  2. Embedded `00XXXXXX` hex address suffixes (e.g. `func_00329410`,
     `g_EffectProcessWork_00433260`)
  3. Inline `// 0x00XXXXXX` address comments on declarations in `src/` &
     `include/`

Uses `PROVIDE("<sym>" = 0xXXXXXXXX);` so symbols already defined in the
compiled objects are never overridden. Never invents addresses: unresolved
symbols are reported honestly in the summary JSON.
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_FUNCTIONS_CSV = ROOT / "config" / "functions.csv"
DEFAULT_LLD = Path("C:/msys64/clang64/bin/ld.lld.exe")

_HEX_ADDR_RE = re.compile(r"(?:^|[^0-9a-fA-F])(00[0-9a-fA-F]{6})(?:[^0-9a-fA-F]|$)")
_SUB_HEX_RE = re.compile(r"\bsub_([0-9a-fA-F]{6})\b")
_COMMENT_DECL_RE = re.compile(
    r"\b([A-Za-z_][A-Za-z0-9_]*)\s*(?:\([^;]{0,600}\)|\[[^;\]]*\])?\s*;[ \t]*//[ \t]*(0x00[0-9a-fA-F]{6})"
)
_MIN_ADDR = 0x00100000
_MAX_ADDR = 0x00800000

# Verified symbol bindings whose declarations either lack an inline single-block
# comment address or use C++ mangled names; each entry cites its exact src/ line.
VERIFIED_OVERRIDES: dict[str, tuple[int, str]] = {
    "AsdFile_NotifyClose": (0x00114044, "src/engine/asd_file.cpp:486"),
    "AsdKernel_WaitProcessWideKey": (0x002C42FC, "src/engine/asd_file.cpp:42"),
    "AsdMem_FillBytes": (0x002C4450, "src/engine/asd_scene.cpp:753"),
    "AsdSave_Read": (0x002F5348, "src/engine/asd_file.cpp:79"),
    "AsdSound_GetDataSize": (0x00121F20, "src/engine/asd_sound.cpp:55"),
    "UiCmd_Emit": (0x0036CC2C, "src/ui/ui_blocks.cpp:2971"),
    "_ZN2nn2os13GetSystemTickEv": (0x0011C99C, "src/engine/leaf_batch34_c.cpp:1730"),
    "_ZN4smt42ui18Status_SetMode1EB9Eh": (0x0026B810, "src/engine/leaf_batch41_c.cpp:3895"),
    "_ZN4smt46battle14btlUI_DrawDownEPv": (0x001E4AE4, "src/battle/btl_ui.cpp:796"),
    "_ZN4smt46battle16btlUI_DrawNumberEPv": (0x0020F35C, "src/battle/btl_ui.cpp:930"),
}


def load_csv_map(csv_path: Path) -> dict[str, int]:
    mapping: dict[str, int] = {}
    with csv_path.open("r", encoding="utf-8", newline="") as f:
        for row in csv.DictReader(f):
            name = (row.get("name") or "").strip()
            addr_s = (row.get("address") or "").strip()
            if not name or not addr_s:
                continue
            try:
                addr = int(addr_s, 0)
            except ValueError:
                continue
            if _MIN_ADDR <= addr < _MAX_ADDR:
                mapping[name] = addr
    return mapping


def scan_comment_hints(roots: list[Path]) -> dict[str, int]:
    hints: dict[str, int] = {}
    for root in roots:
        if not root.exists():
            continue
        for fp in sorted(root.rglob("*")):
            if fp.suffix not in (".h", ".hpp", ".c", ".cpp"):
                continue
            text = fp.read_text(encoding="utf-8", errors="replace")
            for m in _COMMENT_DECL_RE.finditer(text):
                sym, addr_s = m.group(1), m.group(2)
                addr = int(addr_s, 16)
                if _MIN_ADDR <= addr < _MAX_ADDR:
                    hints.setdefault(sym, addr)
    return hints


def resolve_symbol(
    sym: str,
    csv_map: dict[str, int],
    comment_hints: dict[str, int],
) -> tuple[int | None, str | None]:
    if sym in csv_map:
        return csv_map[sym], "csv"
    m = _HEX_ADDR_RE.search(sym)
    if m and "::" not in sym and "(" not in sym:
        addr = int(m.group(1), 16)
        if _MIN_ADDR <= addr < _MAX_ADDR:
            return addr, "hex_suffix"
    ms = _SUB_HEX_RE.search(sym)
    if ms and "::" not in sym and "(" not in sym:
        addr = int(ms.group(1), 16)
        if _MIN_ADDR <= addr < _MAX_ADDR:
            return addr, "hex_suffix"
    # Match mangled C++ names containing `func_00xxxxxx` (e.g. `_Z13func_0023a774Ph`).
    mf = re.search(r"func_(00[0-9a-fA-F]{6})(?![0-9a-fA-F])", sym)
    if mf:
        addr = int(mf.group(1), 16)
        if _MIN_ADDR <= addr < _MAX_ADDR:
            return addr, "hex_suffix"
    if sym in comment_hints:
        return comment_hints[sym], "comment_hint"
    if sym in VERIFIED_OVERRIDES:
        return VERIFIED_OVERRIDES[sym][0], "verified_override"
    return None, None


def collect_undefined_symbols(lld_path: Path, obj_files: list[Path], out_elf: Path) -> list[str]:
    cmd = [
        str(lld_path),
        "-flavor",
        "gnu",
        "-m",
        "armelf_linux_eabi",
        "-o",
        str(out_elf),
        "--entry=0x00100000",
        "--no-demangle",
        "--error-limit=0",
        *[str(p) for p in obj_files],
    ]
    proc = subprocess.run(cmd, capture_output=True, text=True)
    seen: set[str] = set()
    undef: list[str] = []
    for line in (proc.stderr or "").splitlines():
        if "undefined symbol:" not in line:
            continue
        sym = line.split("undefined symbol:", 1)[1].strip()
        if sym and sym not in seen:
            seen.add(sym)
            undef.append(sym)
    return sorted(undef)


def emit_symdefs_ld(
    resolved: dict[str, int],
    out_ld: Path,
    *,
    include_sections: bool = False,
) -> None:
    lines = [
        "/* Auto-generated by tools/gen_linker_symdefs.py — do not edit by hand. */",
    ]
    if include_sections:
        lines.extend(
            [
                "ENTRY(0x00100000)",
                "SECTIONS",
                "{",
                "    . = 0x00100000;",
                "    .text : { *(.text .text.*) }",
                "    .rodata : { *(.rodata .rodata.*) }",
                "    .data : { *(.data .data.*) }",
                "    .bss : { *(.bss .bss.* COMMON) }",
                "    /DISCARD/ : { *(.comment) *(.ARM.attributes) *(.eh_frame*) }",
                "}",
                "",
            ]
        )
    for sym in sorted(resolved):
        addr = resolved[sym]
        if re.fullmatch(r"[A-Za-z_][A-Za-z0-9_]*", sym):
            lines.append(f"PROVIDE({sym} = 0x{addr:08x});")
        else:
            lines.append(f'PROVIDE("{sym}" = 0x{addr:08x});')
    out_ld.parent.mkdir(parents=True, exist_ok=True)
    out_ld.write_text("\n".join(lines) + "\n", encoding="utf-8")


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--obj-dir", type=Path, required=True, help="Directory containing compiled .o files")
    ap.add_argument("--extra-obj", type=Path, action="append", default=[], help="Extra .o files (e.g. aeabi_stubs.o)")
    ap.add_argument("--functions-csv", type=Path, default=DEFAULT_FUNCTIONS_CSV)
    ap.add_argument("--lld", type=Path, default=DEFAULT_LLD)
    ap.add_argument("--out-ld", type=Path, required=True)
    ap.add_argument("--out-report", type=Path, required=True)
    ap.add_argument("--include-sections", action="store_true", help="Emit minimal ARMv6K SECTIONS layout")
    args = ap.parse_args(argv)

    objs = sorted(args.obj_dir.rglob("*.o")) + list(args.extra_obj)
    if not objs:
        print(f"No .o files found under {args.obj_dir}", file=sys.stderr)
        return 1

    csv_map = load_csv_map(args.functions_csv)
    comment_hints = scan_comment_hints([ROOT / "src", ROOT / "include"])
    probe_elf = args.out_ld.with_suffix(".probe.elf")
    undef = collect_undefined_symbols(args.lld, objs, probe_elf)
    if probe_elf.exists():
        probe_elf.unlink()

    resolved: dict[str, int] = {}
    counts = {"csv": 0, "hex_suffix": 0, "comment_hint": 0, "verified_override": 0}
    unresolved: list[str] = []
    for sym in undef:
        addr, source = resolve_symbol(sym, csv_map, comment_hints)
        if addr is not None and source is not None:
            resolved[sym] = addr
            counts[source] += 1
        else:
            unresolved.append(sym)

    emit_symdefs_ld(resolved, args.out_ld, include_sections=args.include_sections)
    report = {
        "object_count": len(objs),
        "total_undefined": len(undef),
        "resolved_count": len(resolved),
        "resolved_by_source": counts,
        "unresolved_count": len(unresolved),
        "unresolved_symbols": unresolved,
        "out_ld": str(args.out_ld),
    }
    args.out_report.parent.mkdir(parents=True, exist_ok=True)
    args.out_report.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(json.dumps({k: v for k, v in report.items() if k != "unresolved_symbols"}, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
