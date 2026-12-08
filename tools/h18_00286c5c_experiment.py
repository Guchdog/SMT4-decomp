#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00286c5c (AsdText_func_00286c5c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00286c5c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00286c5c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

CODE_BASE = 0x00100000
TEXT_MAP_SIZE = 0x00400000
FUNC_ADDR = 0x00286C5C
TRUE_END = 0x00287298
LEDGER_END = 0x00287298
ORIG_SIZE = TRUE_END - FUNC_ADDR  # 1596 bytes
LEDGER_SIZE = LEDGER_END - FUNC_ADDR  # 1596 bytes

G_ASD_TEXT_CODES = 0x00464D48
G_ASD_TEXT_CODE_TABLE = 0x004DAEE8
G_ASD_TEXT_DECODE_BUFFER = 0x004DAF08
G_ASD_TEXT_CODE_BUFFER = 0x004DCF08
G_ASD_TEXT_CODE_CHARS = 0x004DEF18
G_ASD_TEXT_CODE_COUNTS = 0x004DEF28

GLOBAL_ADDRS: dict[str, int] = {
    "g_AsdTextCodes": G_ASD_TEXT_CODES,
    "_ZN4smt46engine14g_AsdTextCodesE": G_ASD_TEXT_CODES,
    "g_AsdTextCodeTable": G_ASD_TEXT_CODE_TABLE,
    "g_AsdTextDecodeBuffer": G_ASD_TEXT_DECODE_BUFFER,
    "g_AsdTextCodeBuffer": G_ASD_TEXT_CODE_BUFFER,
    "g_AsdTextCodeChars": G_ASD_TEXT_CODE_CHARS,
    "g_AsdTextCodeCounts": G_ASD_TEXT_CODE_COUNTS,
}

EXTERN_TARGETS: dict[str, int] = {
    "AsdFont_GetEntry": 0x002AED40,
    "AsdMem_Free": 0x002C4360,
    "AsdText_Utf8ToCodes": 0x001EB498,
    "AsdText_SerializeCodes": 0x002D602C,
    "AsdMem_Alloc": 0x002C4B84,
    "AsdText_IsControlCode": 0x002AE6B0,
    "AsdFont_GetGlyph": 0x00248130,
    "AsdText_UpdateLayout": 0x002B3398,
    "AsdText_ClearGlobalState": 0x00210878,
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
TEXT_OBJ_ADDR = HEAP_ADDR + 0x00001000
STR_ADDR = HEAP_ADDR + 0x00002000
OLD_GLYPHS_ADDR = HEAP_ADDR + 0x00003000
FONT_ENTRY_BASE = HEAP_ADDR + 0x00004000
FONT_INFO_BASE = HEAP_ADDR + 0x00005000
VTABLE_BASE = HEAP_ADDR + 0x00006000
BUMP_ALLOC_BASE = HEAP_ADDR + 0x00010000
STUB_ADDR = HEAP_ADDR + 0x000F0000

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


def _rev16(val: int) -> int:
    return ((val & 0xFF) << 8) | ((val >> 8) & 0xFF)


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin SHA-256, size, and prologue at 0x00286c5c."""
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
    if image[off : off + 4] != bytes.fromhex("ff4f2de9"):
        raise ValueError(
            f"Unexpected prologue at 0x{FUNC_ADDR:08x}: {image[off : off + 4].hex()}"
        )
    return image


def _extract_rodata(obj_path: Path) -> bytes:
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
    cursor = 0
    for sec in sections:
        if sh_name(sec[0]).startswith(".rodata"):
            align = max(1, sec[8])
            pad = (-cursor) & (align - 1)
            if pad:
                chunks.append(b"\x00" * pad)
                cursor += pad
            chunks.append(data[sec[4] : sec[4] + sec[5]])
            cursor += sec[5]
    return b"".join(chunks)


def compile_candidate(
    source: Path,
    out_dir: Path | None = None,
    name: str = "candidate",
    symbol: str = "h18_00286c5c_candidate",
) -> tuple[bytes, bytes, dict[str, Any]]:
    """Compile h18_00286c5c_candidate for ARMv6K and resolve relocations."""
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
        rodata = _extract_rodata(obj_path)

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
                gaddr = GLOBAL_ADDRS.get(reloc.symbol_name)
                if gaddr is not None:
                    struct.pack_into("<I", staged, reloc.offset, gaddr + addend)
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


def _run_case(
    image: bytes,
    entry: int,
    case: dict[str, Any],
    inject_code: bytes | None = None,
    rodata: bytes = b"",
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(CODE_BASE, TEXT_MAP_SIZE)
    uc.mem_write(CODE_BASE, image)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(HEAP_ADDR, HEAP_SIZE)

    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    for addr in EXTERN_TARGETS.values():
        uc.mem_write(addr, BX_LR_ARM)
    if inject_code is not None:
        uc.mem_write(INJECT_ADDR, inject_code)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)

    # Seed AsdText struct (0xB4 bytes) with recognizable initial pattern.
    init_text = bytearray(b"\xaa" * 0xB4)
    struct.pack_into("<I", init_text, 0x00, case["initial_glyphs"])
    struct.pack_into("<I", init_text, 0x04, case["initial_glyph_count"])
    struct.pack_into("<I", init_text, 0x34, case["initial_flags"])
    struct.pack_into("<i", init_text, 0x50, case["font2_id"])
    struct.pack_into("<i", init_text, 0x9C, case["font3_id"])
    uc.mem_write(TEXT_OBJ_ADDR, bytes(init_text))

    # Input string
    str_bytes = case["utf8"].encode("utf-8") + b"\x00"
    uc.mem_write(STR_ADDR, str_bytes)

    # Font entries, infos, and vtables for slots 0..7
    vtable_stubs: dict[int, tuple[str, int]] = {}
    for slot in range(8):
        entry_addr = FONT_ENTRY_BASE + slot * 0x100
        info_addr = FONT_INFO_BASE + slot * 0x100
        vtable_addr = VTABLE_BASE + slot * 0x100
        store_stub = STUB_ADDR + (slot * 2) * 0x10
        has_stub = STUB_ADDR + (slot * 2 + 1) * 0x10
        uc.mem_write(store_stub, BX_LR_ARM)
        uc.mem_write(has_stub, BX_LR_ARM)
        vtable_stubs[store_stub] = ("store", slot)
        vtable_stubs[has_stub] = ("has_glyph", slot)

        uc.mem_write(vtable_addr + 0x40, struct.pack("<I", store_stub))
        uc.mem_write(vtable_addr + 0x44, struct.pack("<I", has_stub))
        uc.mem_write(info_addr + 0x00, struct.pack("<I", vtable_addr))
        uc.mem_write(entry_addr + 0x08, struct.pack("<I", info_addr))

    # Global text code table & expansion tables
    uc.mem_write(G_ASD_TEXT_CODES + 0x02, struct.pack("<H", case["default_code"]))
    uc.mem_write(G_ASD_TEXT_CODES + 0x20, struct.pack("<I", case["special_code"]))
    for idx in range(8):
        tbl_ptr, ch, cnt = case["control_table"][idx]
        uc.mem_write(G_ASD_TEXT_CODE_TABLE + idx * 4, struct.pack("<I", tbl_ptr))
        uc.mem_write(G_ASD_TEXT_CODE_CHARS + idx * 2, struct.pack("<H", ch))
        uc.mem_write(G_ASD_TEXT_CODE_COUNTS + idx * 4, struct.pack("<i", cnt))

    # Stack arguments: [sp+0] = d (height), [sp+4] = s (utf8)
    uc.mem_write(SP_INIT + 0x00, struct.pack("<i", case["d"]))
    uc.mem_write(SP_INIT + 0x04, struct.pack("<I", STR_ADDR))

    bump_ptr = BUMP_ALLOC_BASE
    alloc_records: list[tuple[int, int]] = []
    calls: list[tuple[Any, ...]] = []
    layout_calls = 0

    def alloc_bump(size: int) -> int:
        nonlocal bump_ptr
        addr = bump_ptr
        aligned = max(0x20, (size + 0x1F) & ~0x1F)
        uc.mem_write(addr, b"\x00" * aligned)
        alloc_records.append((addr, size))
        bump_ptr += aligned
        return addr

    def on_code(emu: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
        nonlocal layout_calls
        r0 = emu.reg_read(A.UC_ARM_REG_R0)
        r1 = emu.reg_read(A.UC_ARM_REG_R1)
        r2 = emu.reg_read(A.UC_ARM_REG_R2)
        r3 = emu.reg_read(A.UC_ARM_REG_R3)

        if addr == EXTERN_TARGETS["AsdFont_GetEntry"]:
            calls.append(("AsdFont_GetEntry", r0))
            emu.reg_write(A.UC_ARM_REG_R0, FONT_ENTRY_BASE + (r0 & 0x7) * 0x100)
        elif addr == EXTERN_TARGETS["AsdMem_Free"]:
            calls.append(("AsdMem_Free", r0))
        elif addr == EXTERN_TARGETS["AsdText_Utf8ToCodes"]:
            calls.append(("AsdText_Utf8ToCodes", r0, r1, r2))
            words = case["decode_words"]
            if words:
                emu.mem_write(r1, struct.pack(f"<{len(words)}H", *words))
            emu.reg_write(A.UC_ARM_REG_R0, len(words))
        elif addr == EXTERN_TARGETS["AsdText_SerializeCodes"]:
            calls.append(("AsdText_SerializeCodes", r0, r1, r2))
            words = case["code_words"]
            if words:
                emu.mem_write(r1, struct.pack(f"<{len(words)}H", *words))
            emu.reg_write(A.UC_ARM_REG_R0, len(words))
        elif addr == EXTERN_TARGETS["AsdMem_Alloc"]:
            sp = emu.reg_read(A.UC_ARM_REG_SP)
            flag = struct.unpack("<I", emu.mem_read(sp, 4))[0]
            calls.append(("AsdMem_Alloc", r0, r1, r2, r3, flag))
            emu.reg_write(A.UC_ARM_REG_R0, alloc_bump(r3))
        elif addr == EXTERN_TARGETS["AsdText_IsControlCode"]:
            calls.append(("AsdText_IsControlCode", r0))
            is_ctrl = 1 if 0xF800 <= (r0 & 0xFFFF) <= 0xF8FF else 0
            emu.reg_write(A.UC_ARM_REG_R0, is_ctrl)
        elif addr == EXTERN_TARGETS["AsdFont_GetGlyph"]:
            calls.append(("AsdFont_GetGlyph", r0, r1))
            emu.reg_write(
                A.UC_ARM_REG_R0, 0x30000000 | ((r0 & 0xFFF) << 16) | (r1 & 0xFFFF)
            )
        elif addr == EXTERN_TARGETS["AsdText_UpdateLayout"]:
            calls.append(("AsdText_UpdateLayout", r0))
            layout_calls += 1
            emu.reg_write(
                A.UC_ARM_REG_R0, 1 if layout_calls >= case["layout_polls"] else 0
            )
        elif addr == EXTERN_TARGETS["AsdText_ClearGlobalState"]:
            calls.append(("AsdText_ClearGlobalState",))
        elif addr in vtable_stubs:
            kind, slot = vtable_stubs[addr]
            if kind == "has_glyph":
                calls.append(("has_glyph", slot, r0, r1))
                emu.reg_write(
                    A.UC_ARM_REG_R0, 0 if (r1 & 0xFFFF) in case["missing_codes"] else 1
                )
            else:
                calls.append(("store", slot, r0, r1, r2))
                pattern = struct.pack(
                    "<6I",
                    slot,
                    r2,
                    r2 ^ 0x11223344,
                    r2 + 0x100,
                    (slot << 16) | (r2 & 0xFFFF),
                    0xA5A55A5A,
                )
                emu.mem_write(r1, pattern)

    for addr in (*EXTERN_TARGETS.values(), *vtable_stubs.keys()):
        uc.hook_add(unicorn.UC_HOOK_CODE, on_code, begin=addr, end=addr + 4)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_R0, TEXT_OBJ_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, case["a"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, case["b"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, case["c"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.emu_start(entry, RETURN_ADDR, timeout=2_000_000, count=200_000)

    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    pc_after = uc.reg_read(A.UC_ARM_REG_PC)
    callee_after = [uc.reg_read(reg) for reg in CALLEE_REGS]
    abi_ok = (
        sp_after == SP_INIT
        and pc_after == RETURN_ADDR
        and callee_after == CALLEE_SENTINELS
    )

    text_mem = bytes(uc.mem_read(TEXT_OBJ_ADDR, 0xB4))
    alloc_mem = [bytes(uc.mem_read(a, sz)) for a, sz in alloc_records if sz > 0]
    decode_mem = bytes(uc.mem_read(G_ASD_TEXT_DECODE_BUFFER, 0x40))
    code_mem = bytes(uc.mem_read(G_ASD_TEXT_CODE_BUFFER, 0x40))

    return {
        "abi_ok": abi_ok,
        "calls": calls,
        "text_mem": text_mem,
        "alloc_mem": alloc_mem,
        "decode_mem": decode_mem,
        "code_mem": code_mem,
    }


def _default_control_table() -> list[tuple[int, int, int]]:
    return [
        (0x00401000, 0xF815, 2),
        (0x00401010, 0xF820, 0),
        (0, 0xF821, 3),
        (0x00401020, 0xF822, 1),
        (0, 0, 0),
        (0, 0, 0),
        (0, 0, 0),
        (0, 0, 0),
    ]


def _make_case(
    label: str,
    *,
    a: int = 0,
    b: int = 0,
    c: int = 16,
    d: int = 24,
    utf8: str = "AB",
    code_words: list[int] | None = None,
    decode_words: list[int] | None = None,
    font2_id: int = 1,
    font3_id: int = 2,
    initial_glyphs: int = 0,
    initial_glyph_count: int = 99,
    initial_flags: int = 0x1F,
    default_code: int = 0x8148,
    special_code: int = 0x8265,
    missing_codes: set[int] | None = None,
    layout_polls: int = 1,
    control_table: list[tuple[int, int, int]] | None = None,
) -> dict[str, Any]:
    cw = code_words if code_words is not None else [_rev16(0x8260), _rev16(0x8261)]
    dw = decode_words if decode_words is not None else [0x0041, 0x0042]
    return {
        "label": label,
        "a": a,
        "b": b,
        "c": c,
        "d": d,
        "utf8": utf8,
        "code_words": cw,
        "decode_words": dw,
        "font2_id": font2_id,
        "font3_id": font3_id,
        "initial_glyphs": initial_glyphs,
        "initial_glyph_count": initial_glyph_count,
        "initial_flags": initial_flags,
        "default_code": default_code,
        "special_code": special_code,
        "missing_codes": missing_codes or set(),
        "layout_polls": layout_polls,
        "control_table": control_table or _default_control_table(),
    }


def _build_cases(seed: int, extra_cases: int) -> list[dict[str, Any]]:
    cases = [
        _make_case(
            "empty_string_no_free",
            utf8="",
            code_words=[],
            decode_words=[],
            font2_id=-1,
            font3_id=-1,
        ),
        _make_case(
            "empty_string_free_and_layout_loop",
            b=-1,
            utf8="",
            code_words=[],
            decode_words=[],
            initial_glyphs=OLD_GLYPHS_ADDR,
            layout_polls=3,
        ),
        _make_case(
            "primary_basic_glyphs",
            c=-12,
            d=32,
            code_words=[_rev16(0x8260), _rev16(0x8261), _rev16(0x8262)],
        ),
        _make_case(
            "zero_code_primary_subst",
            code_words=[0x0000, _rev16(0x8261)],
        ),
        _make_case(
            "missing_glyph_and_special_code",
            code_words=[_rev16(0x8270), _rev16(0x8265)],
            missing_codes={0x8270},
            default_code=0x8148,
            special_code=0x8265,
        ),
        _make_case(
            "terminator_ffff_stops_loop",
            code_words=[_rev16(0x8260), _rev16(0xFFFF), _rev16(0x8261)],
        ),
        _make_case(
            "escape_secondary_and_reset",
            font2_id=1,
            code_words=[
                _rev16(0xF812),
                _rev16(0x8260),
                _rev16(0x0000),
                _rev16(0x8261),
            ],
        ),
        _make_case(
            "escape_secondary_null_font2",
            font2_id=-1,
            code_words=[_rev16(0xF812), _rev16(0x8260), _rev16(0x0000), _rev16(0x8261)],
        ),
        _make_case(
            "state_tertiary_and_reset",
            font3_id=2,
            code_words=[
                _rev16(0xF816),
                _rev16(0x8260),
                _rev16(0xF817),
                _rev16(0x8261),
                _rev16(0xF818),
                _rev16(0x8262),
            ],
        ),
        _make_case(
            "state_tertiary_null_font3",
            font3_id=-1,
            code_words=[_rev16(0xF817), _rev16(0x8260), _rev16(0xF818), _rev16(0x8261)],
        ),
        _make_case(
            "control_newline_and_copy1",
            code_words=[
                _rev16(0xF802),
                _rev16(0xF804),
                0x1111,
                _rev16(0xF819),
                0x2222,
                _rev16(0xF81A),
                0x3333,
                _rev16(0xF802),
            ],
        ),
        _make_case(
            "control_copy4_and_copy2",
            code_words=[
                _rev16(0xF813),
                0x0001,
                0x0002,
                0x0003,
                0x0004,
                _rev16(0xF814),
                0x0005,
                0x0006,
                _rev16(0x8260),
            ],
        ),
        _make_case(
            "control_table_lookup",
            code_words=[
                _rev16(0xF815),
                0xAAAA,
                0xBBBB,
                _rev16(0xF820),
                _rev16(0xF821),
                _rev16(0xF822),
                0xCCCC,
            ],
        ),
        _make_case(
            "zero_count_after_nonempty",
            utf8="X",
            code_words=[],
            decode_words=[0x0058],
        ),
    ]

    rng = random.Random(seed)
    pool = [0x8260, 0x8261, 0x8265, 0x8270, 0xF802, 0xF812, 0x0000, 0xF817, 0xF818]
    for idx in range(extra_cases):
        words = [_rev16(rng.choice(pool)) for _ in range(rng.randint(2, 6))]
        cases.append(
            _make_case(
                f"random_{idx}",
                a=rng.randint(0, 3),
                b=rng.choice([-1, 0, 1]),
                c=rng.randint(8, 32),
                d=rng.randint(8, 32),
                code_words=words,
                font2_id=rng.choice([-1, 1]),
                font3_id=rng.choice([-1, 2]),
                missing_codes={0x8270},
                layout_polls=2,
            )
        )
    return cases


def _run_negative_controls(
    image: bytes, cases: list[dict[str, Any]], out_dir: Path
) -> list[dict[str, Any]]:
    orig_src = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "mutant_skip_special_code",
            "                if (g_AsdTextCodes.special_code != 0u &&\n"
            "                    g_AsdTextCodes.special_code == code) {\n"
            "                    code = 0x8140u;\n"
            "                }",
            "                if (false && g_AsdTextCodes.special_code == code) {\n"
            "                    code = 0x8140u;\n"
            "                }",
        ),
        (
            "mutant_wrong_newline_count",
            "                ++t->line_count;\n                continue;",
            "                t->line_count += 2;\n                continue;",
        ),
        (
            "mutant_skip_layout_wait",
            "    if (b == -1) {\n"
            "        while (AsdText_UpdateLayout(t) == 0) {\n"
            "        }\n"
            "    }",
            "    if (false && b == -1) {\n"
            "        while (AsdText_UpdateLayout(t) == 0) {\n"
            "        }\n"
            "    }",
        ),
    ]

    results: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, target, replacement in mutants:
            if target not in orig_src:
                raise ValueError(f"Mutant target not found for {name}")
            mut_src = tmp_dir / f"{name}.cpp"
            mut_src.write_text(
                orig_src.replace(target, replacement, 1), encoding="utf-8"
            )
            mut_code, mut_rodata, _ = compile_candidate(
                mut_src, out_dir / "mutants", name=name
            )
            detected = False
            mismatch_case = None
            for case in cases:
                orig = _run_case(image, FUNC_ADDR, case)
                mut = _run_case(
                    image, INJECT_ADDR, case, inject_code=mut_code, rodata=mut_rodata
                )
                if (
                    orig["calls"] != mut["calls"]
                    or orig["text_mem"] != mut["text_mem"]
                    or orig["alloc_mem"] != mut["alloc_mem"]
                    or not mut["abi_ok"]
                ):
                    detected = True
                    mismatch_case = case["label"]
                    break
            results.append(
                {
                    "name": name,
                    "detected": detected,
                    "mismatch_case": mismatch_case,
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
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(
            f"{report_path} already exists; pass --overwrite to replace it"
        )
    output_dir.mkdir(parents=True, exist_ok=True)

    image = verify_reference(image_path)
    cand_code, cand_rodata, meta = compile_candidate(SOURCE, output_dir)
    all_cases = _build_cases(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for case in all_cases:
        orig = _run_case(image, FUNC_ADDR, case)
        cand = _run_case(
            image, INJECT_ADDR, case, inject_code=cand_code, rodata=cand_rodata
        )
        call_parity = orig["calls"] == cand["calls"]
        mem_parity = (
            orig["text_mem"] == cand["text_mem"]
            and orig["alloc_mem"] == cand["alloc_mem"]
            and orig["decode_mem"] == cand["decode_mem"]
            and orig["code_mem"] == cand["code_mem"]
        )
        abi_ok = orig["abi_ok"] and cand["abi_ok"]
        passed = call_parity and mem_parity and abi_ok
        direct_results.append(
            {
                "label": case["label"],
                "call_count": len(orig["calls"]),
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
