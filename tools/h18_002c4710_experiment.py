#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c4710 (AsdFont_func_002c4710)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002c4710_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c4710-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

CODE_BASE = 0x00100000
TEXT_MAP_SIZE = 0x00400000
FUNC_ADDR = 0x002C4710
TRUE_END = 0x002C4AFC
LEDGER_END = 0x002C4AFC
ORIG_SIZE = TRUE_END - FUNC_ADDR  # 1004 bytes
LEDGER_SIZE = LEDGER_END - FUNC_ADDR  # 1004 bytes

G_ASD_FONT_MANAGER = 0x00464A70

EXTERN_TARGETS: dict[str, int] = {
    "AsdRef_Dec": 0x002C0A6C,
    "AsdMem_Free": 0x002C4360,
    "AsdMemory_func_002c23f8": 0x002C23F8,
    "AsdFont_CreateInfo": 0x00121D58,
    "AsdFont_Parse": 0x00121B80,
    "AsdMem_AllocAlign": 0x002C54F0,
    "AsdTexture_Create": 0x002BD940,
    "AsdTexture_Finalize": 0x002BD730,
}

INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00010000
RODATA_ADDR = INJECT_ADDR + 0x4000
RETURN_ADDR = INJECT_ADDR + 0xF000

STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

HEAP_ADDR = 0x20000000
HEAP_SIZE = 0x00100000
ENTRIES_ADDR = HEAP_ADDR + 0x00001000
RES_NEW_ADDR = HEAP_ADDR + 0x00010000
RES_OLD_ADDR = HEAP_ADDR + 0x00020000
OLD_TEXTURES_ARR_ADDR = HEAP_ADDR + 0x00030000
OLD_TEX_BASE_ADDR = HEAP_ADDR + 0x00031000
OLD_INFO_ADDR = HEAP_ADDR + 0x00040000
OLD_VTABLE_ADDR = HEAP_ADDR + 0x00041000
VTABLE_DTOR_ADDR = HEAP_ADDR + 0x000F0000
BUMP_ALLOC_BASE = HEAP_ADDR + 0x00080000
GLYPH_DATA_ADDR = HEAP_ADDR + 0x00050000

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

CALLEE_REGS = [
    A.UC_ARM_REG_R4,
    A.UC_ARM_REG_R5,
    A.UC_ARM_REG_R6,
    A.UC_ARM_REG_R7,
    A.UC_ARM_REG_R8,
    A.UC_ARM_REG_R9,
    A.UC_ARM_REG_R10,
    A.UC_ARM_REG_R11,
]
CALLEE_SENTINELS = [0x44440004 + i * 0x01010101 for i in range(8)]


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin SHA-256, size, and prologue at 0x002c4710."""
    image = Path(code_path).read_bytes()
    if len(image) != EXPECTED_CODE_SIZE:
        raise ValueError(
            f"code.bin size mismatch: expected {EXPECTED_CODE_SIZE}, got {len(image)}"
        )
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(
            f"code.bin SHA-256 mismatch: expected {REFERENCE_SHA256}, got {actual_sha}"
        )
    off = FUNC_ADDR - CODE_BASE
    if image[off : off + 4] != bytes.fromhex("f84f2de9"):
        raise ValueError(
            f"Unexpected prologue at 0x{FUNC_ADDR:08x}: {image[off : off + 4].hex()}"
        )
    return image


def _extract_rodata(obj_path: Path) -> tuple[bytes, dict[int, int]]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for idx, sec in enumerate(sections):
        if sh_name(sec[0]).startswith(".rodata"):
            align = max(1, sec[8])
            pad = (-cursor) & (align - 1)
            if pad:
                chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[idx] = cursor
            chunks.append(data[sec[4] : sec[4] + sec[5]])
            cursor += sec[5]
    return b"".join(chunks), rodata_map


def compile_candidate(
    source: Path,
    out_dir: Path | None = None,
    name: str = "candidate",
    symbol: str = "h18_002c4710_candidate",
) -> tuple[bytes, bytes, dict[str, Any]]:
    """Compile h18_002c4710_candidate for ARMv6K and resolve relocations."""
    with tempfile.TemporaryDirectory() as tmp:
        obj_dir = out_dir if out_dir is not None else Path(tmp)
        obj_dir.mkdir(parents=True, exist_ok=True)
        obj_path = obj_dir / f"{name}.o"
        res = compile_tu_armv6k(source, obj_path, ROOT)
        if res.returncode != 0:
            raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

        extracted = extract_elf_functions_detailed(obj_path)
        item = extracted.get(symbol)
        if item is None:
            raise ValueError(f"{symbol} symbol missing from compiled object")
        raw_code, relocs = item
        rodata, _ = _extract_rodata(obj_path)

        staged = bytearray(raw_code)
        for reloc in relocs:
            if reloc.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                target = EXTERN_TARGETS.get(reloc.symbol_name)
                if target is None:
                    raise ValueError(f"Unexpected external call relocation: {reloc}")
                insn = struct.unpack_from("<I", staged, reloc.offset)[0]
                pc = INJECT_ADDR + reloc.offset + 8
                imm24 = ((target - pc) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", staged, reloc.offset, (insn & 0xFF000000) | imm24)
            elif reloc.relocation_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                addend = struct.unpack_from("<I", staged, reloc.offset)[0]
                if reloc.symbol_name in (
                    "g_AsdFontManager",
                    "_ZN4smt46engine16g_AsdFontManagerE",
                ):
                    struct.pack_into("<I", staged, reloc.offset, G_ASD_FONT_MANAGER + addend)
                elif reloc.symbol_name == "" and addend < len(rodata):
                    struct.pack_into("<I", staged, reloc.offset, RODATA_ADDR + addend)
                else:
                    raise ValueError(f"Unsupported R_ARM_ABS32 relocation: {reloc}")
            else:
                raise ValueError(f"Unsupported relocation type: {reloc}")

        code = bytes(staged)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj_path.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
            "relocation_count": len(relocs),
        }
        return code, rodata, meta


def _build_font_resource(
    fmt: int,
    glyph_count: int,
    width: int,
    height: int,
    glyph_stride: int,
    *,
    num_prefix_chunks: int = 0,
    num_suffix_chunks: int = 0,
) -> bytes:
    """Construct a synthetic font resource buffer with an embedded FINF chunk."""
    first_chunk_off = 0x20
    chunk_stride = 0x20
    total_chunks = num_prefix_chunks + 1 + num_suffix_chunks
    header_off = first_chunk_off + total_chunks * chunk_stride

    buf = bytearray(header_off + 0x18)
    struct.pack_into("<H", buf, 0x06, first_chunk_off)
    struct.pack_into("<H", buf, 0x10, total_chunks)

    cursor = first_chunk_off
    for _ in range(num_prefix_chunks):
        struct.pack_into("<II", buf, cursor, 0x504C4743, chunk_stride)  # "CGLP"
        cursor += chunk_stride

    # FINF chunk: cursor+0 = "FINF", cursor+4 = next, cursor+16 (found+8) = header ptr
    struct.pack_into("<II", buf, cursor, 0x464E4946, chunk_stride)
    struct.pack_into("<I", buf, cursor + 0x10, RES_NEW_ADDR + header_off)
    cursor += chunk_stride

    for _ in range(num_suffix_chunks):
        struct.pack_into("<II", buf, cursor, 0x48445743, chunk_stride)  # "CWDH"
        cursor += chunk_stride

    # AsdFontHeader at header_off
    struct.pack_into("<I", buf, header_off + 0x04, glyph_stride)
    struct.pack_into("<HH", buf, header_off + 0x08, glyph_count, fmt)
    struct.pack_into("<HHI", buf, header_off + 0x10, width, height, GLYPH_DATA_ADDR)
    return bytes(buf)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    rodata: bytes,
    case: dict[str, Any],
) -> dict[str, Any]:
    """Execute either original code.bin (cand_code=None) or compiled candidate."""
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.mem_map(CODE_BASE, TEXT_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(STACK_ADDR, b"\xCC" * STACK_SIZE)
    uc.mem_map(HEAP_ADDR, HEAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(HEAP_ADDR, b"\x00" * HEAP_SIZE)

    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        if rodata:
            uc.mem_write(RODATA_ADDR, rodata)
        entry = INJECT_ADDR
    else:
        entry = FUNC_ADDR

    # Initialize g_AsdFontManager
    mgr_entries = case["mgr_entries"]
    mgr_count = case["mgr_count"]
    struct.pack_into("<II", mgr_buf := bytearray(8), 0, mgr_entries, mgr_count)
    uc.mem_write(G_ASD_FONT_MANAGER, bytes(mgr_buf))

    if mgr_entries != 0 and mgr_count > 0:
        entries_bytes = bytearray(mgr_count * 0x2C)
        if case.get("prepopulate"):
            idx = case["index"]
            eoff = idx * 0x2C
            old_tex_count = case.get("old_tex_count", 2)
            struct.pack_into(
                "<IIIII",
                entries_bytes,
                eoff,
                RES_OLD_ADDR,
                RES_OLD_ADDR + 0x20,
                OLD_INFO_ADDR,
                OLD_TEXTURES_ARR_ADDR,
                old_tex_count,
            )
            # Setup old info + vtable[1]
            uc.mem_write(OLD_INFO_ADDR, struct.pack("<I", OLD_VTABLE_ADDR))
            uc.mem_write(OLD_VTABLE_ADDR + 4, struct.pack("<I", VTABLE_DTOR_ADDR))
            # Setup old textures array + texture structs with non-null data
            arr = bytearray(old_tex_count * 4)
            for ti in range(old_tex_count):
                taddr = OLD_TEX_BASE_ADDR + ti * 0x30
                struct.pack_into("<I", arr, ti * 4, taddr)
                uc.mem_write(taddr + 0x24, struct.pack("<I", 0xDEADBEEF))
            uc.mem_write(OLD_TEXTURES_ARR_ADDR, bytes(arr))
        uc.mem_write(mgr_entries, bytes(entries_bytes))

    res_bytes = case.get("resource_bytes", b"")
    if res_bytes:
        uc.mem_write(RES_NEW_ADDR, res_bytes)

    # Stub all externs + virtual dtor
    for addr in (*EXTERN_TARGETS.values(), VTABLE_DTOR_ADDR):
        uc.mem_write(addr, BX_LR_ARM)

    calls: list[tuple[Any, ...]] = []
    bump = [BUMP_ALLOC_BASE]

    def alloc_bump(size: int) -> int:
        aligned = (max(size, 4) + 15) & ~15
        ptr = bump[0]
        bump[0] += aligned
        return ptr

    def on_code(emu: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        r0 = emu.reg_read(A.UC_ARM_REG_R0)
        r1 = emu.reg_read(A.UC_ARM_REG_R1)
        r2 = emu.reg_read(A.UC_ARM_REG_R2)
        r3 = emu.reg_read(A.UC_ARM_REG_R3)
        if addr == EXTERN_TARGETS["AsdRef_Dec"]:
            calls.append(("AsdRef_Dec", r0))
        elif addr == EXTERN_TARGETS["AsdMem_Free"]:
            calls.append(("AsdMem_Free", r0))
        elif addr == EXTERN_TARGETS["AsdMemory_func_002c23f8"]:
            calls.append(("AsdMemory_func_002c23f8", r0))
            ret = alloc_bump(r0) if case.get("info_alloc_ok", True) else 0
            emu.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == EXTERN_TARGETS["AsdFont_CreateInfo"]:
            calls.append(("AsdFont_CreateInfo", r0))
            emu.reg_write(A.UC_ARM_REG_R0, r0)
        elif addr == EXTERN_TARGETS["AsdFont_Parse"]:
            calls.append(("AsdFont_Parse", r0, r1))
            emu.reg_write(A.UC_ARM_REG_R0, case.get("parse_ret", 1))
        elif addr == EXTERN_TARGETS["AsdMem_AllocAlign"]:
            sp = emu.reg_read(A.UC_ARM_REG_SP)
            flag = struct.unpack("<I", emu.mem_read(sp, 4))[0]
            calls.append(("AsdMem_AllocAlign", r0, r1, r2, r3, flag))
            emu.reg_write(A.UC_ARM_REG_R0, alloc_bump(r3))
        elif addr == EXTERN_TARGETS["AsdTexture_Create"]:
            calls.append(("AsdTexture_Create", r0))
            emu.reg_write(A.UC_ARM_REG_R0, alloc_bump(0x30))
        elif addr == EXTERN_TARGETS["AsdTexture_Finalize"]:
            calls.append(("AsdTexture_Finalize", r0))
        elif addr == VTABLE_DTOR_ADDR:
            calls.append(("vtable[1]", r0))

    for addr in (*EXTERN_TARGETS.values(), VTABLE_DTOR_ADDR):
        uc.hook_add(unicorn.UC_HOOK_CODE, on_code, begin=addr, end=addr + 4)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_R0, case["index"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, case["data_ptr"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.emu_start(entry, RETURN_ADDR, timeout=2_000_000, count=200_000)

    r0 = uc.reg_read(A.UC_ARM_REG_R0)
    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    pc_after = uc.reg_read(A.UC_ARM_REG_PC)
    callee_after = [uc.reg_read(reg) for reg in CALLEE_REGS]
    abi_ok = (
        callee_after == CALLEE_SENTINELS
        and sp_after == SP_INIT
        and pc_after == RETURN_ADDR
    )

    mgr_mem = bytes(uc.mem_read(G_ASD_FONT_MANAGER, 8))
    entries_mem = (
        bytes(uc.mem_read(mgr_entries, mgr_count * 0x2C))
        if (mgr_entries != 0 and mgr_count > 0)
        else b""
    )
    alloc_len = bump[0] - BUMP_ALLOC_BASE
    alloc_mem = bytes(uc.mem_read(BUMP_ALLOC_BASE, alloc_len)) if alloc_len > 0 else b""
    old_tex_mem = b""
    if case.get("prepopulate"):
        old_tex_mem = bytes(uc.mem_read(OLD_TEX_BASE_ADDR, case.get("old_tex_count", 2) * 0x30))

    return {
        "r0": r0,
        "calls": calls,
        "abi_ok": abi_ok,
        "sp_after": sp_after,
        "pc_after": pc_after,
        "mgr_mem": mgr_mem,
        "entries_mem": entries_mem,
        "alloc_mem": alloc_mem,
        "old_tex_mem": old_tex_mem,
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["r0"] == cand["r0"]
        and orig["calls"] == cand["calls"]
        and orig["abi_ok"]
        and cand["abi_ok"]
        and orig["mgr_mem"] == cand["mgr_mem"]
        and orig["entries_mem"] == cand["entries_mem"]
        and orig["alloc_mem"] == cand["alloc_mem"]
        and orig["old_tex_mem"] == cand["old_tex_mem"]
    )


def build_cases(seed: int, random_cases: int) -> list[dict[str, Any]]:
    cases: list[dict[str, Any]] = [
        {
            "label": "entries_null",
            "mgr_entries": 0,
            "mgr_count": 4,
            "index": 0,
            "data_ptr": RES_NEW_ADDR,
        },
        {
            "label": "index_equal_count",
            "mgr_entries": ENTRIES_ADDR,
            "mgr_count": 4,
            "index": 4,
            "data_ptr": RES_NEW_ADDR,
        },
        {
            "label": "index_gt_count",
            "mgr_entries": ENTRIES_ADDR,
            "mgr_count": 4,
            "index": 9,
            "data_ptr": RES_NEW_ADDR,
        },
        {
            "label": "parse_zero_fresh",
            "mgr_entries": ENTRIES_ADDR,
            "mgr_count": 4,
            "index": 1,
            "data_ptr": RES_NEW_ADDR,
            "parse_ret": 0,
        },
        {
            "label": "info_alloc_null_parse_zero",
            "mgr_entries": ENTRIES_ADDR,
            "mgr_count": 4,
            "index": 2,
            "data_ptr": RES_NEW_ADDR,
            "info_alloc_ok": False,
            "parse_ret": 0,
        },
        {
            "label": "reload_with_cleanup",
            "mgr_entries": ENTRIES_ADDR,
            "mgr_count": 4,
            "index": 1,
            "data_ptr": RES_NEW_ADDR,
            "prepopulate": True,
            "old_tex_count": 2,
            "resource_bytes": _build_font_resource(0, 2, 16, 16, 0x40),
        },
        {
            "label": "multi_chunk_3_glyphs",
            "mgr_entries": ENTRIES_ADDR,
            "mgr_count": 4,
            "index": 3,
            "data_ptr": RES_NEW_ADDR,
            "resource_bytes": _build_font_resource(
                8, 3, 24, 24, 0x80, num_prefix_chunks=1, num_suffix_chunks=1
            ),
        },
    ]

    for fmt in range(13):
        cases.append(
            {
                "label": f"format_{fmt}",
                "mgr_entries": ENTRIES_ADDR,
                "mgr_count": 4,
                "index": fmt % 4,
                "data_ptr": RES_NEW_ADDR,
                "resource_bytes": _build_font_resource(fmt, 1, 12, 14, 0x20),
            }
        )

    rng = random.Random(seed)
    for idx in range(random_cases):
        fmt = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 20])
        gcnt = rng.randrange(0, 5)
        stride = rng.choice([0x10, 0x40, 0x100])
        cases.append(
            {
                "label": f"rand_{idx}",
                "mgr_entries": ENTRIES_ADDR,
                "mgr_count": 4,
                "index": rng.randrange(0, 4),
                "data_ptr": RES_NEW_ADDR,
                "resource_bytes": _build_font_resource(
                    fmt, gcnt, 8 + idx * 2, 10 + idx * 2, stride, num_prefix_chunks=1
                ),
            }
        )

    return cases


def _run_negative_controls(
    image: bytes, cases: list[dict[str, Any]], out_dir: Path
) -> list[dict[str, Any]]:
    base_src = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "mutant_bad_bounds_lt",
            "g_AsdFontManager.count <= index",
            "g_AsdFontManager.count < index",
        ),
        (
            "mutant_bad_encoding_always_1",
            "entry->encoding = (entry->field_18 == 0x6756) ? 2 : 1;",
            "entry->encoding = 1;",
        ),
        (
            "mutant_bad_format9_field1c",
            "entry->field_1c = 0x6760;",
            "entry->field_1c = 0x1401;",
        ),
    ]
    results: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for mname, old, new in mutants:
            if old not in base_src:
                raise RuntimeError(f"Mutation anchor not found for {mname}: {old!r}")
            msrc = tmp_dir / f"{mname}.cpp"
            msrc.write_text(base_src.replace(old, new, 1), encoding="utf-8")
            mcode, mrodata, _ = compile_candidate(msrc, out_dir=out_dir, name=mname)
            mismatches: list[str] = []
            for case in cases:
                orig = execute_case(image, None, b"", case)
                try:
                    mcand = execute_case(image, mcode, mrodata, case)
                except unicorn.UcError as exc:
                    mismatches.append(f"{case['label']} (fault: {exc})")
                    break
                if not states_equal(orig, mcand):
                    mismatches.append(case["label"])
                    break
            results.append(
                {
                    "name": mname,
                    "detected": len(mismatches) > 0,
                    "first_mismatch": mismatches[0] if mismatches else None,
                }
            )
    return results


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 3,
    overwrite: bool = False,
) -> dict[str, Any]:
    output_dir.mkdir(parents=True, exist_ok=True)
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(
            f"Report already exists at {report_path}; pass --overwrite to replace."
        )

    image = verify_reference(image_path)
    cand_code, rodata, meta = compile_candidate(SOURCE, out_dir=output_dir)

    all_cases = build_cases(seed, cases)
    direct_results: list[dict[str, Any]] = []
    for case in all_cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, rodata, case)
        r0_parity = orig["r0"] == cand["r0"]
        call_parity = orig["calls"] == cand["calls"]
        mem_parity = (
            orig["mgr_mem"] == cand["mgr_mem"]
            and orig["entries_mem"] == cand["entries_mem"]
            and orig["alloc_mem"] == cand["alloc_mem"]
            and orig["old_tex_mem"] == cand["old_tex_mem"]
        )
        abi_ok = orig["abi_ok"] and cand["abi_ok"]
        passed = r0_parity and call_parity and mem_parity and abi_ok
        direct_results.append(
            {
                "label": case["label"],
                "orig_r0": hex(orig["r0"]),
                "cand_r0": hex(cand["r0"]),
                "call_count": len(orig["calls"]),
                "r0_parity": r0_parity,
                "call_parity": call_parity,
                "mem_parity": mem_parity,
                "abi_ok": abi_ok,
                "passed": passed,
            }
        )

    neg_controls = _run_negative_controls(image, all_cases, output_dir)
    all_passed = all(r["passed"] for r in direct_results) and all(
        c["detected"] for c in neg_controls
    )

    report = {
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "ledger_size_bytes": LEDGER_SIZE,
        **meta,
        "direct": {
            "cases": len(direct_results),
            "passed": all(r["passed"] for r in direct_results),
            "results": direct_results,
        },
        "negative_controls": neg_controls,
        "passed": all_passed,
    }
    report_path.write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument(
        "--output-dir", "--output", dest="output_dir", type=Path, default=DEFAULT_OUTPUT
    )
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=3)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(
        args.image,
        args.output_dir,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "passed": report["passed"],
                "candidate_size_bytes": report["candidate_size_bytes"],
                "direct_cases": report["direct"]["cases"],
                "negative_controls": len(report["negative_controls"]),
            },
            indent=2,
        )
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
