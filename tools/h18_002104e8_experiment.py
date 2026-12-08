#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for AsdSaveCommon_func_002104e8 (0x002104E8..0x002105B0) and trailing helper (0x002105B0..0x002105F4)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
import tempfile
from pathlib import Path
from typing import Any

import capstone
import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SRC = ROOT / "experiments/semantic_equivalence/h18_002104e8_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/batch-h18/h18-002104e8-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002104E8
FUNC_TRUE_END = 0x002105B0
FUNC_TRUE_SIZE = FUNC_TRUE_END - FUNC_ADDR  # 200 bytes
HELPER_ADDR = 0x002105B0
HELPER_END = 0x002105F4
HELPER_SIZE = HELPER_END - HELPER_ADDR  # 68 bytes
LEDGER_SIZE = HELPER_END - FUNC_ADDR  # 268 bytes
CODE_BIN_OFFSET = FUNC_ADDR - CODE_BASE
HELPER_BIN_OFFSET = HELPER_ADDR - CODE_BASE

ASD_MEM_ALLOC_ALIGN_ADDR = 0x002C54F0
ASD_MEM_COPY_FROM_ADDR = 0x002BD610
ASD_SAVE_WRITE_ADDR = 0x002F5584
ASD_MEM_FREE_ADDR = 0x002C4360

HELPER_GLOBAL_BASE_ADDR = 0x004E2F68
HELPER_CALLBACK_ADDR = 0x002BDC08

CALLEE_ADDRS = {
    ASD_MEM_ALLOC_ALIGN_ADDR,
    ASD_MEM_COPY_FROM_ADDR,
    ASD_SAVE_WRITE_ADDR,
    ASD_MEM_FREE_ADDR,
    HELPER_CALLBACK_ADDR,
}

CANDIDATE_ADDR = 0x01000000
HELPER_CAND_ADDR = 0x01001000
RODATA_ADDR = 0x01010000
RETURN_ADDR = 0x01020000

DATA_BASE = 0x02000000
DATA_SIZE = 0x00020000
HEADER_ADDR = 0x02001000
PAYLOAD_ADDR = 0x02002000
ALLOC_BUF_ADDR = 0x02008000
HELPER_TABLE_ADDR = 0x02010000
GUARD_SIZE = 0x10

STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = 0x08008000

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

CANDIDATE_MUTANTS = {
    "wrong_header_size": "MUTANT_WRONG_HEADER_SIZE",
    "skip_free": "MUTANT_SKIP_FREE",
    "wrong_total_size": "MUTANT_WRONG_TOTAL_SIZE",
    "wrong_return": "MUTANT_WRONG_RETURN",
}

HELPER_MUTANTS = {
    "helper_wrong_bound": "MUTANT_HELPER_WRONG_BOUND",
    "helper_skip_callback": "MUTANT_HELPER_SKIP_CALLBACK",
}


def extract_symbol_and_rodata(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes, int]:
    """Extract symbol machine code and .rodata, applying ARM ELF relocations."""
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize = struct.unpack_from("<H", data, 46)[0]
    e_shnum = struct.unpack_from("<H", data, 48)[0]
    e_shstrndx = struct.unpack_from("<H", data, 50)[0]
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    rodata_chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for sec_idx, s in enumerate(sections):
        name = sh_name(s[0])
        if name.startswith(".rodata"):
            align = max(1, s[8])
            pad = (-cursor) & (align - 1)
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[sec_idx] = cursor
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    rodata = b"".join(rodata_chunks)

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, _st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        return str_data[st_name:end].decode("ascii", errors="replace"), st_value, st_shndx

    sym_offset = None
    for idx in range(symtab[5] // 16):
        s_name, s_val, _s_shndx = sym_info(idx)
        if s_name == symbol:
            sym_offset = s_val
            break
    if sym_offset is None:
        raise ValueError(f"candidate symbol missing: {symbol}")

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing in detailed map: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    rel_count = 0
    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            if not (sym_offset <= r_off < sym_offset + len(mutable)):
                continue
            local_off = r_off - sym_offset
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
            if sec_name == ".text" or s_name == ".text":
                sym_base = target_addr + s_val
            elif s_shndx in rodata_map:
                sym_base = rodata_addr + rodata_map[s_shndx] + s_val
            else:
                raise ValueError(
                    f"unresolved relocation at 0x{local_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                orig = struct.unpack_from("<I", mutable, local_off)[0]
                struct.pack_into("<I", mutable, local_off, (sym_base + orig) & 0xFFFFFFFF)
                rel_count += 1
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{local_off:x}")

    return bytes(mutable), rodata, rel_count


def validate_candidate_code(code: bytes, base_addr: int) -> None:
    cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    instructions = list(cs.disasm(code, base_addr))
    if not instructions:
        raise ValueError("candidate has no executable ARM instructions")
    has_exit = any(
        (ins.mnemonic == "pop" and "pc" in ins.op_str)
        or (ins.mnemonic == "bx")
        or (ins.mnemonic == "b" and ins.op_str.startswith("0x"))
        for ins in instructions
    )
    if not has_exit:
        raise ValueError("candidate lacks a return or tail-branch instruction")


def compile_candidates(
    source: Path,
    output_dir: Path,
    *,
    name: str = "candidate",
    extra_defines: list[str] | None = None,
) -> tuple[dict[str, tuple[bytes, bytes, dict[str, Any]]]]:
    compile_src = source
    if extra_defines:
        compile_src = output_dir / f"{name}.cpp"
        prefix = "".join(f"#define {d} 1\n" for d in extra_defines)
        compile_src.write_text(prefix + source.read_text(encoding="utf-8"), encoding="utf-8")
    obj = output_dir / f"{name}.o"
    result = compile_tu_armv6k(compile_src, obj, ROOT)
    (output_dir / f"{name}.compile.log").write_text(
        result.stdout + "\n" + result.stderr, encoding="utf-8"
    )
    if result.returncode != 0:
        raise RuntimeError(f"candidate compile failed ({result.returncode}): {result.stderr}")

    out: dict[str, tuple[bytes, bytes, dict[str, Any]]] = {}
    for sym, target_addr, slot_size in (
        ("h18_002104e8_candidate", CANDIDATE_ADDR, FUNC_TRUE_SIZE),
        ("h18_002105b0_helper", HELPER_CAND_ADDR, HELPER_SIZE),
    ):
        code, rodata, rel_count = extract_symbol_and_rodata(obj, sym, target_addr, RODATA_ADDR)
        validate_candidate_code(code, target_addr)
        if name == "candidate" and sym == "h18_002104e8_candidate":
            (output_dir / "candidate.bin").write_bytes(code)
            (output_dir / "candidate.rodata.bin").write_bytes(rodata)
        elif name == "candidate" and sym == "h18_002105b0_helper":
            (output_dir / "helper.bin").write_bytes(code)
        out[sym] = (
            code,
            rodata,
            {
                "symbol": sym,
                "compiled_size": len(code),
                "rodata_size": len(rodata),
                "slot_size": slot_size,
                "fits_slot": len(code) <= slot_size,
                "size_delta": len(code) - slot_size,
                "relocation_count": rel_count,
                "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
                "code_sha256": hashlib.sha256(code).hexdigest(),
            },
        )
    return out


def run_save_case(
    orig_code: bytes,
    cand_code: bytes,
    cand_rodata: bytes,
    *,
    is_candidate: bool,
    device: int,
    file_id: int,
    header_bytes: bytes,
    payload_bytes: bytes,
    write_return: int,
) -> dict[str, Any]:
    assert len(header_bytes) == 0x80
    payload_size = len(payload_bytes)
    total_size = payload_size + 0x80

    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00400000)
    uc.mem_map(0x01000000, 0x00100000)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(STACK_BASE, STACK_SIZE)

    entry = CANDIDATE_ADDR if is_candidate else FUNC_ADDR
    if is_candidate:
        uc.mem_write(CANDIDATE_ADDR, cand_code)
        if cand_rodata:
            uc.mem_write(RODATA_ADDR, cand_rodata)
    else:
        uc.mem_write(FUNC_ADDR, orig_code)

    uc.mem_write(HEADER_ADDR, header_bytes)
    if payload_bytes:
        uc.mem_write(PAYLOAD_ADDR, payload_bytes)

    uc.reg_write(A.UC_ARM_REG_R0, device)
    uc.reg_write(A.UC_ARM_REG_R1, file_id)
    uc.reg_write(A.UC_ARM_REG_R2, HEADER_ADDR)
    uc.reg_write(A.UC_ARM_REG_R3, PAYLOAD_ADDR)
    uc.reg_write(A.UC_ARM_REG_R12, 0x12121212)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.mem_write(SP_INIT, struct.pack("<I", payload_size))
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, sentinel in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, sentinel)

    trace: list[dict[str, Any]] = []
    written_buffers: list[bytes] = []
    alloc_size = 0
    last_pc = [entry]

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_size
        last_pc[0] = addr
        if addr not in CALLEE_ADDRS:
            return
        sp = u.reg_read(A.UC_ARM_REG_SP)
        lr = u.reg_read(A.UC_ARM_REG_LR)
        r0 = u.reg_read(A.UC_ARM_REG_R0)
        r1 = u.reg_read(A.UC_ARM_REG_R1)
        r2 = u.reg_read(A.UC_ARM_REG_R2)
        r3 = u.reg_read(A.UC_ARM_REG_R3)

        if addr == ASD_MEM_ALLOC_ALIGN_ADDR:
            count = struct.unpack_from("<I", u.mem_read(sp, 4), 0)[0]
            alloc_size = r3
            trace.append(
                {
                    "fn": "AsdMem_AllocAlign",
                    "align": r0,
                    "heap": r1,
                    "flags": r2,
                    "size": r3,
                    "count": count,
                }
            )
            u.mem_write(ALLOC_BUF_ADDR - GUARD_SIZE, b"\xCC" * GUARD_SIZE)
            u.mem_write(ALLOC_BUF_ADDR, b"\xAA" * max(1, r3))
            u.mem_write(ALLOC_BUF_ADDR + max(1, r3), b"\xCC" * GUARD_SIZE)
            u.reg_write(A.UC_ARM_REG_R0, ALLOC_BUF_ADDR)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_MEM_COPY_FROM_ADDR:
            trace.append(
                {
                    "fn": "AsdMem_CopyFrom",
                    "src_is_header": r0 == HEADER_ADDR,
                    "src_is_payload": r0 == PAYLOAD_ADDR,
                    "dst_offset": r1 - ALLOC_BUF_ADDR,
                    "size": r2,
                }
            )
            if r2 > 0:
                copied = bytes(u.mem_read(r0, r2))
                u.mem_write(r1, copied)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_SAVE_WRITE_ADDR:
            buf_snapshot = bytes(u.mem_read(r2, r3)) if r3 > 0 else b""
            written_buffers.append(buf_snapshot)
            trace.append(
                {
                    "fn": "AsdSave_Write",
                    "device": r0,
                    "file": r1,
                    "buf_is_alloc": r2 == ALLOC_BUF_ADDR,
                    "total_size": r3,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, write_return)
            u.reg_write(A.UC_ARM_REG_PC, lr)
        elif addr == ASD_MEM_FREE_ADDR:
            trace.append(
                {
                    "fn": "AsdMem_Free",
                    "ptr_is_alloc": r0 == ALLOC_BUF_ADDR,
                }
            )
            u.reg_write(A.UC_ARM_REG_PC, lr)

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    try:
        uc.emu_start(entry, RETURN_ADDR, count=2000)
    except unicorn.UcError as exc:
        raise RuntimeError(
            f"Unicorn error (is_candidate={is_candidate}): {exc} at {last_pc[0]:#x}"
        ) from exc

    if uc.reg_read(A.UC_ARM_REG_PC) != RETURN_ADDR:
        raise RuntimeError(f"did not return to RETURN_ADDR; last PC={last_pc[0]:#x}")

    guard_before = bytes(uc.mem_read(ALLOC_BUF_ADDR - GUARD_SIZE, GUARD_SIZE)) if alloc_size else b""
    guard_after = bytes(uc.mem_read(ALLOC_BUF_ADDR + max(1, alloc_size), GUARD_SIZE)) if alloc_size else b""

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0),
        "written_buffer_hex": written_buffers[0].hex() if len(written_buffers) == 1 else "",
        "expected_buffer_hex": (header_bytes + payload_bytes).hex(),
        "guard_ok": (
            alloc_size == total_size
            and guard_before == b"\xCC" * GUARD_SIZE
            and guard_after == b"\xCC" * GUARD_SIZE
        ),
        "trace": trace,
        "sp_restored": uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT,
        "callee_saved_restored": [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS,
    }


def run_helper_case(
    orig_helper_code: bytes,
    cand_helper_code: bytes,
    *,
    is_candidate: bool,
    index: int,
    table_ptr: int,
    entries: list[int],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00400000)
    uc.mem_map(0x01000000, 0x00100000)
    uc.mem_map(DATA_BASE, DATA_SIZE)
    uc.mem_map(STACK_BASE, STACK_SIZE)

    entry = HELPER_CAND_ADDR if is_candidate else HELPER_ADDR
    if is_candidate:
        uc.mem_write(HELPER_CAND_ADDR, cand_helper_code)
    else:
        uc.mem_write(HELPER_ADDR, orig_helper_code)

    uc.mem_write(HELPER_GLOBAL_BASE_ADDR + 0x204, struct.pack("<I", table_ptr))
    if table_ptr != 0:
        for i, val in enumerate(entries):
            uc.mem_write(table_ptr + 0x20 + i * 4, struct.pack("<I", val))

    uc.reg_write(A.UC_ARM_REG_R0, index)
    uc.reg_write(A.UC_ARM_REG_R1, 0x11111111)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    uc.reg_write(A.UC_ARM_REG_R12, 0x12121212)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, sentinel in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, sentinel)

    trace: list[dict[str, Any]] = []
    last_pc = [entry]

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user_data: Any) -> None:
        last_pc[0] = addr
        if addr == HELPER_CALLBACK_ADDR:
            trace.append({"fn": "helper_callback", "entry": u.reg_read(A.UC_ARM_REG_R0)})
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)
    try:
        uc.emu_start(entry, RETURN_ADDR, count=1000)
    except unicorn.UcError as exc:
        raise RuntimeError(
            f"Unicorn helper error (is_candidate={is_candidate}): {exc} at {last_pc[0]:#x}"
        ) from exc

    if uc.reg_read(A.UC_ARM_REG_PC) != RETURN_ADDR:
        raise RuntimeError(f"helper did not return to RETURN_ADDR; last PC={last_pc[0]:#x}")

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0),
        "trace": trace,
        "sp_restored": uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT,
        "callee_saved_restored": [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS,
    }


def compare_save_runs(orig_res: dict[str, Any], cand_res: dict[str, Any]) -> dict[str, Any]:
    abi_ok = bool(
        orig_res["sp_restored"]
        and orig_res["callee_saved_restored"]
        and cand_res["sp_restored"]
        and cand_res["callee_saved_restored"]
    )
    r0_ok = orig_res["r0"] == cand_res["r0"]
    trace_ok = orig_res["trace"] == cand_res["trace"]
    buffer_ok = (
        orig_res["written_buffer_hex"] == cand_res["written_buffer_hex"]
        and cand_res["written_buffer_hex"] == cand_res["expected_buffer_hex"]
    )
    guard_ok = bool(orig_res["guard_ok"] and cand_res["guard_ok"])
    passed = abi_ok and r0_ok and trace_ok and buffer_ok and guard_ok
    return {
        "pass": passed,
        "abi_ok": abi_ok,
        "r0_ok": r0_ok,
        "trace_ok": trace_ok,
        "buffer_ok": buffer_ok,
        "guard_ok": guard_ok,
    }


def compare_helper_runs(orig_res: dict[str, Any], cand_res: dict[str, Any]) -> dict[str, Any]:
    abi_ok = bool(
        orig_res["sp_restored"]
        and orig_res["callee_saved_restored"]
        and cand_res["sp_restored"]
        and cand_res["callee_saved_restored"]
    )
    r0_ok = orig_res["r0"] == cand_res["r0"]
    trace_ok = orig_res["trace"] == cand_res["trace"]
    passed = abi_ok and r0_ok and trace_ok
    return {
        "pass": passed,
        "abi_ok": abi_ok,
        "r0_ok": r0_ok,
        "trace_ok": trace_ok,
    }


def run_suite(output_dir: Path) -> dict[str, Any]:
    bin_bytes = BIN.read_bytes()
    orig_code = bin_bytes[CODE_BIN_OFFSET : CODE_BIN_OFFSET + FUNC_TRUE_SIZE]
    orig_helper_code = bin_bytes[HELPER_BIN_OFFSET : HELPER_BIN_OFFSET + HELPER_SIZE]
    if len(orig_code) != FUNC_TRUE_SIZE or len(orig_helper_code) != HELPER_SIZE:
        raise RuntimeError("unexpected original slice size")

    compiled = compile_candidates(SRC, output_dir, name="candidate")
    cand_code, cand_rodata, cand_meta = compiled["h18_002104e8_candidate"]
    helper_code, _helper_rodata, helper_meta = compiled["h18_002105b0_helper"]

    header_a = bytes((i * 7 + 3) & 0xFF for i in range(0x80))
    header_b = bytes((0xFF - i) & 0xFF for i in range(0x80))
    save_cases_spec = [
        {
            "name": "save_zero_payload_ok",
            "device": 0,
            "file_id": 1,
            "header": header_a,
            "payload": b"",
            "write_return": 0,
        },
        {
            "name": "save_small_payload_ok",
            "device": 1,
            "file_id": 2,
            "header": header_a,
            "payload": bytes((i * 13 + 5) & 0xFF for i in range(0x37)),
            "write_return": 0,
        },
        {
            "name": "save_large_payload_nonzero_return",
            "device": 2,
            "file_id": 0x15,
            "header": header_b,
            "payload": bytes((i * 29 + 11) & 0xFF for i in range(0x400)),
            "write_return": 0x80001234,
        },
    ]

    cases: list[dict[str, Any]] = []
    failures: list[str] = []
    orig_ref_save: dict[str, Any] | None = None

    for spec in save_cases_spec:
        orig_res = run_save_case(
            orig_code,
            cand_code,
            cand_rodata,
            is_candidate=False,
            device=spec["device"],
            file_id=spec["file_id"],
            header_bytes=spec["header"],
            payload_bytes=spec["payload"],
            write_return=spec["write_return"],
        )
        cand_res = run_save_case(
            orig_code,
            cand_code,
            cand_rodata,
            is_candidate=True,
            device=spec["device"],
            file_id=spec["file_id"],
            header_bytes=spec["header"],
            payload_bytes=spec["payload"],
            write_return=spec["write_return"],
        )
        if spec["name"] == "save_small_payload_ok":
            orig_ref_save = orig_res
            ref_save_spec = spec
        cmp_res = compare_save_runs(orig_res, cand_res)
        if not cmp_res["pass"]:
            failures.append(spec["name"])
        cases.append({"name": spec["name"], **cmp_res, "r0": cand_res["r0"]})

    helper_entries = [0x11110000 + i for i in range(8)]
    helper_entries[7] = 0
    helper_cases_spec = [
        {"name": "helper_valid_nonzero", "index": 3, "table_ptr": HELPER_TABLE_ADDR, "entries": helper_entries},
        {"name": "helper_valid_zero_entry", "index": 7, "table_ptr": HELPER_TABLE_ADDR, "entries": helper_entries},
        {"name": "helper_oob_index_8", "index": 8, "table_ptr": HELPER_TABLE_ADDR, "entries": helper_entries},
        {"name": "helper_null_table", "index": 0, "table_ptr": 0, "entries": helper_entries},
    ]

    helper_cases: list[dict[str, Any]] = []
    orig_ref_helper_oob: dict[str, Any] | None = None
    orig_ref_helper_valid: dict[str, Any] | None = None
    for spec in helper_cases_spec:
        orig_res = run_helper_case(
            orig_helper_code,
            helper_code,
            is_candidate=False,
            index=spec["index"],
            table_ptr=spec["table_ptr"],
            entries=spec["entries"],
        )
        cand_res = run_helper_case(
            orig_helper_code,
            helper_code,
            is_candidate=True,
            index=spec["index"],
            table_ptr=spec["table_ptr"],
            entries=spec["entries"],
        )
        if spec["name"] == "helper_oob_index_8":
            orig_ref_helper_oob = orig_res
        elif spec["name"] == "helper_valid_nonzero":
            orig_ref_helper_valid = orig_res
        cmp_res = compare_helper_runs(orig_res, cand_res)
        if not cmp_res["pass"]:
            failures.append(spec["name"])
        helper_cases.append({"name": spec["name"], **cmp_res, "r0": cand_res["r0"]})

    assert orig_ref_save is not None
    assert orig_ref_helper_oob is not None
    assert orig_ref_helper_valid is not None

    negative_controls: dict[str, Any] = {}
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for m_name, m_define in CANDIDATE_MUTANTS.items():
            m_compiled = compile_candidates(SRC, tmp_dir, name=m_name, extra_defines=[m_define])
            m_code, m_rodata, m_meta = m_compiled["h18_002104e8_candidate"]
            write_ret = 0x80001234 if m_name == "wrong_return" else ref_save_spec["write_return"]
            orig_cmp_base = (
                run_save_case(
                    orig_code,
                    cand_code,
                    cand_rodata,
                    is_candidate=False,
                    device=ref_save_spec["device"],
                    file_id=ref_save_spec["file_id"],
                    header_bytes=ref_save_spec["header"],
                    payload_bytes=ref_save_spec["payload"],
                    write_return=write_ret,
                )
                if m_name == "wrong_return"
                else orig_ref_save
            )
            m_res = run_save_case(
                orig_code,
                m_code,
                m_rodata,
                is_candidate=True,
                device=ref_save_spec["device"],
                file_id=ref_save_spec["file_id"],
                header_bytes=ref_save_spec["header"],
                payload_bytes=ref_save_spec["payload"],
                write_return=write_ret,
            )
            m_cmp = compare_save_runs(orig_cmp_base, m_res)
            negative_controls[m_name] = {
                "target": "h18_002104e8_candidate",
                "define": m_define,
                "compiled_size": m_meta["compiled_size"],
                "detected": not m_cmp["pass"],
                "r0_ok": m_cmp["r0_ok"],
                "trace_ok": m_cmp["trace_ok"],
                "buffer_ok": m_cmp["buffer_ok"],
            }
            if m_cmp["pass"]:
                failures.append(f"mutant_undetected:{m_name}")

        for m_name, m_define in HELPER_MUTANTS.items():
            m_compiled = compile_candidates(SRC, tmp_dir, name=m_name, extra_defines=[m_define])
            m_code, _m_rodata, m_meta = m_compiled["h18_002105b0_helper"]
            if m_name == "helper_wrong_bound":
                m_res = run_helper_case(
                    orig_helper_code,
                    m_code,
                    is_candidate=True,
                    index=8,
                    table_ptr=HELPER_TABLE_ADDR,
                    entries=helper_entries + [0x99999999],
                )
                m_cmp = compare_helper_runs(orig_ref_helper_oob, m_res)
            else:
                m_res = run_helper_case(
                    orig_helper_code,
                    m_code,
                    is_candidate=True,
                    index=3,
                    table_ptr=HELPER_TABLE_ADDR,
                    entries=helper_entries,
                )
                m_cmp = compare_helper_runs(orig_ref_helper_valid, m_res)
            negative_controls[m_name] = {
                "target": "h18_002105b0_helper",
                "define": m_define,
                "compiled_size": m_meta["compiled_size"],
                "detected": not m_cmp["pass"],
                "r0_ok": m_cmp["r0_ok"],
                "trace_ok": m_cmp["trace_ok"],
            }
            if m_cmp["pass"]:
                failures.append(f"mutant_undetected:{m_name}")

    report = {
        "function": "AsdSaveCommon_func_002104e8",
        "address_range": f"0x{FUNC_ADDR:08X}..0x{FUNC_TRUE_END:08X}",
        "helper_address_range": f"0x{HELPER_ADDR:08X}..0x{HELPER_END:08X}",
        "orig_size": FUNC_TRUE_SIZE,
        "orig_helper_size": HELPER_SIZE,
        "ledger_size": LEDGER_SIZE,
        "orig_sha256": hashlib.sha256(orig_code).hexdigest(),
        "orig_helper_sha256": hashlib.sha256(orig_helper_code).hexdigest(),
        "candidate_meta": cand_meta,
        "helper_meta": helper_meta,
        "case_count": len(cases),
        "cases": cases,
        "helper_case_count": len(helper_cases),
        "helper_cases": helper_cases,
        "negative_controls": negative_controls,
        "failures": failures,
        "passed": len(failures) == 0,
    }
    (output_dir / "differential.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for AsdSaveCommon_func_002104e8 (0x002104E8..0x002105B0) and trailing helper (0x002105B0..0x002105F4)."
    )
    parser.add_argument(
        "--output",
        "--output-dir",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write compiled artifacts and differential.json.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow writing into an existing output directory.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    output_dir: Path = args.output_dir
    if output_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {output_dir}", file=sys.stderr)
        return 1
    output_dir.mkdir(parents=True, exist_ok=True)
    report = run_suite(output_dir)
    meta = report["candidate_meta"]
    hmeta = report["helper_meta"]
    print(
        f"h18_002104e8: passed={report['passed']} cases={report['case_count']}+{report['helper_case_count']} "
        f"cand_size={meta['compiled_size']} B (slot {meta['slot_size']} B) "
        f"helper_size={hmeta['compiled_size']} B (slot {hmeta['slot_size']} B) "
        f"mutants_detected={sum(1 for m in report['negative_controls'].values() if m['detected'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
