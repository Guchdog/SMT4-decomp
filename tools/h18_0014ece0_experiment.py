#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0014ece0 (AsdModel_ReloadEffectParts)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0014ece0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0014ece0/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0014ECE0
FUNC_END = 0x0014EF80
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 672 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
MODEL_ADDR = DATA_ADDR + 0x0100
ATBC_ADDR = DATA_ADDR + 0x1000
ALLOC_BASE_ADDR = DATA_ADDR + 0x10000

MEMCMP_THUMB = 0x002C1A48
COPY_BYTES_SRC_DST = 0x002BD610
ASD_MEM_ALLOC = 0x002C4B84
EFF_PARTS_CREATE = 0x002A51DC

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9, A.UC_ARM_REG_D10, A.UC_ARM_REG_D11]
VFP_CALLEE_SENTINELS = [
    0x1122334455667788,
    0x99AABBCCDDEEFF00,
    0x0F1E2D3C4B5A6978,
    0x87654321FEDCBA98,
]

ARM_CALLEE_NAMES = {
    COPY_BYTES_SRC_DST: "CopyBytes_SrcDst",
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    EFF_PARTS_CREATE: "EffParts_Create",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass(frozen=True)
class EplChunk:
    begin: int
    end: int
    flags: int
    filter: int
    payload_tag: int


@dataclass(frozen=True)
class Scenario:
    label: str
    atbc_chunk_count: int
    filter_value: int
    chunks: tuple[EplChunk, ...]
    initial_effect_part_count: int = 0x13572468
    initial_effect_parts: int = 0xDEADBEEF


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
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
    rodata = bytearray(b"".join(rodata_chunks))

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

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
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
                    f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec])

    return bytes(mutable), bytes(rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_0014ece0_candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(obj, symbol, INJECT_ADDR, RODATA_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def build_atbc_blob(chunks: tuple[EplChunk, ...]) -> bytes:
    header_size = 0x20
    chunk_stride = 0x40
    blob = bytearray(header_size + len(chunks) * chunk_stride)
    blob[0:4] = b"ATBC"
    struct.pack_into("<I", blob, 0x08, len(chunks))
    struct.pack_into("<I", blob, 0x10, header_size)

    for idx, ch in enumerate(chunks):
        base = header_size + idx * chunk_stride
        blob[base : base + 8] = b"EPLSIGN\x00"
        struct.pack_into("<i", blob, base + 0x08, chunk_stride)
        entry_off = base + 0x10
        struct.pack_into("<HH", blob, entry_off + 0x00, ch.begin & 0xFFFF, ch.end & 0xFFFF)
        struct.pack_into("<I", blob, entry_off + 0x0C, ch.flags & 0xFFFFFFFF)
        struct.pack_into("<i", blob, entry_off + 0x10, ch.filter)
        struct.pack_into("<I", blob, entry_off + 0x14, ch.payload_tag & 0xFFFFFFFF)
    return bytes(blob)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Populate model
    uc.mem_write(MODEL_ADDR, b"\x00" * 0xB0)
    uc.mem_write(MODEL_ADDR + 0x94, struct.pack("<i", scenario.atbc_chunk_count))
    uc.mem_write(MODEL_ADDR + 0xA0, struct.pack("<i", scenario.initial_effect_part_count))
    uc.mem_write(MODEL_ADDR + 0xA4, struct.pack("<I", scenario.initial_effect_parts))

    # Populate ATBC blob
    atbc_blob = build_atbc_blob(scenario.chunks)
    uc.mem_write(ATBC_ADDR, atbc_blob)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(MEMCMP_THUMB, BX_LR_THUMB)

    alloc_cursor = ALLOC_BASE_ADDR
    alloc_size = 0
    create_counter = 0
    trace: list[dict[str, Any]] = []

    def on_memcmp(uc_inst: unicorn.Uc, _address: int, _size: int, _user_data: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        lhs = bytes(uc_inst.mem_read(r0, r2))
        rhs = bytes(uc_inst.mem_read(r1, r2))
        res = 0 if lhs == rhs else (-1 if lhs < rhs else 1)
        uc_inst.reg_write(A.UC_ARM_REG_R0, res & 0xFFFFFFFF)
        trace.append({"name": "memcmp", "lhs_ptr": r0, "rhs": rhs.decode("ascii", "replace"), "len": r2, "ret": res})

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_cursor, alloc_size, create_counter
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "CopyBytes_SrcDst":
            raw = bytes(uc_inst.mem_read(r0, r2))
            uc_inst.mem_write(r1, raw)
            trace.append({"name": name, "src": r0, "len": r2, "bytes_hex": raw.hex()})
        elif name == "AsdMem_Alloc":
            (s0,) = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))
            ptr = alloc_cursor
            alloc_size = r3
            alloc_cursor += max(0x100, (r3 + 0xFF) & ~0xFF)
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "EffParts_Create":
            (tag,) = struct.unpack("<I", bytes(uc_inst.mem_read(r0, 4)))
            create_counter += 1
            part_ptr = 0x30000000 + create_counter * 0x100
            uc_inst.reg_write(A.UC_ARM_REG_R0, part_ptr)
            trace.append({"name": name, "payload": r0, "tag": tag, "ret": part_ptr})

    uc.hook_add(unicorn.UC_HOOK_CODE, on_memcmp, begin=MEMCMP_THUMB, end=MEMCMP_THUMB)
    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, MODEL_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, ATBC_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.filter_value & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    count = struct.unpack("<i", bytes(uc.mem_read(MODEL_ADDR + 0xA0, 4)))[0]
    parts_ptr = struct.unpack("<I", bytes(uc.mem_read(MODEL_ADDR + 0xA4, 4)))[0]
    parts_bytes = b""
    if count > 0 and parts_ptr != 0 and alloc_size > 0:
        parts_bytes = bytes(uc.mem_read(parts_ptr, alloc_size))

    return {
        "effect_part_count": count,
        "effect_parts": parts_ptr,
        "parts_bytes": parts_bytes,
        "trace": trace,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d11": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["effect_part_count"] == b["effect_part_count"]
        and a["effect_parts"] == b["effect_parts"]
        and a["parts_bytes"] == b["parts_bytes"]
        and a["trace"] == b["trace"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d11"] == b["d8_d11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario("chunk_count_zero", 0, 0, ()),
        Scenario("chunk_count_neg1", -1, 0, ()),
        Scenario(
            "no_matching_filter",
            2,
            99,
            (
                EplChunk(0, 2, 0x00, 1, 0x1010),
                EplChunk(3, 5, 0x02, 2, 0x2020),
            ),
        ),
        Scenario(
            "flag_bit0_skipped",
            2,
            7,
            (
                EplChunk(1, 3, 0x01, 7, 0xAAAA),
                EplChunk(4, 5, 0x00010002, 7, 0xBBBB),
            ),
        ),
        Scenario(
            "multi_chunk_range_and_mixed",
            4,
            3,
            (
                EplChunk(0, 0, 0x10, 3, 0x11111111),
                EplChunk(2, 5, 0x01, 3, 0x22222222),
                EplChunk(1, 4, 0x04, 2, 0x33333333),
                EplChunk(10, 12, 0xFE, 3, 0x44444444),
            ),
        ),
        Scenario(
            "high_u16_keys_zero_extended",
            1,
            -1,
            (EplChunk(0xFFFE, 0xFFFF, 0x80000000, -1, 0x55AA55AA),),
        ),
        Scenario(
            "begin_gt_end_cancels_count",
            2,
            5,
            (
                EplChunk(5, 3, 0x00, 5, 0x1234),
                EplChunk(0, 0, 0x00, 5, 0x5678),
            ),
        ),
    ]

    for i in range(extra_cases):
        chunk_count = rng.randint(1, 5)
        filter_val = rng.randint(-2, 3)
        chunks = []
        for _ in range(chunk_count):
            begin = rng.randint(0, 20)
            end = begin + rng.randint(0, 3)
            flags = rng.choice([0, 1, 2, 3, 0x10, 0x100, 0x80000000])
            flt = rng.choice([filter_val, rng.randint(-2, 3)])
            tag = rng.getrandbits(32)
            chunks.append(EplChunk(begin, end, flags, flt, tag))
        scenarios.append(
            Scenario(
                label=f"random_{i}",
                atbc_chunk_count=chunk_count,
                filter_value=filter_val,
                chunks=tuple(chunks),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 3,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"Output already exists (use --overwrite): {report_path}")
    output.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(f"pinned image hash mismatch: {actual_sha} != {REFERENCE_SHA256}")

    cand_code, cand_rodata, meta = compile_candidate()
    rng = random.Random(seed)
    scenarios = build_test_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d11"] == VFP_CALLEE_SENTINELS
            and cand["d8_d11"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "effect_part_count": cand["effect_part_count"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_slot_stride",
            "static_cast<u32>(key_count) * sizeof(EffectPartSlot), 1u)",
            "static_cast<u32>(key_count) * 0x08u, 1u)",
            scenarios[4],
        ),
        (
            "u16_key_store_leaves_upper_bits",
            "slot->key = static_cast<u32>(key);",
            "*reinterpret_cast<u16*>(&slot->key) = static_cast<u16>(key);",
            scenarios[4],
        ),
        (
            "wrong_flag_mask",
            "if ((entry->flags & 1u) != 0u) {",
            "if ((entry->flags & 2u) != 0u) {",
            scenarios[3],
        ),
        (
            "missing_plus_one_in_count",
            "key_count = (end - begin) + key_count + 1;",
            "key_count = (end - begin) + key_count;",
            scenarios[4],
        ),
        (
            "wrong_alloc_flag_arg",
            "static_cast<u32>(key_count) * sizeof(EffectPartSlot), 1u));",
            "static_cast<u32>(key_count) * sizeof(EffectPartSlot), 0u));",
            scenarios[4],
        ),
        (
            "skip_filter_check",
            "if (entry->filter != filter) {",
            "if (false && entry->filter != filter) {",
            scenarios[2],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
            controls.append({"name": name, "detected": not states_equal(orig_ref, m_res)})

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": all_passed,
        "direct": {
            "passed": all(x["passed"] for x in direct_results),
            "cases": len(direct_results),
            "results": direct_results,
        },
        "negative_controls": controls,
        "caller": {
            "status": "not_run",
            "reason": "Direct differential harness covers chunk_count <= 0, no-match early return, flag bit-0 filtering, filter matching, inclusive u16 key ranges, 32-bit key zero-extension, begin > end cancellation, and all 4 callee traces.",
        },
        "limitations": [
            "All four extern callees (memcmp at 0x002C1A48 Thumb, CopyBytes_SrcDst at 0x002BD610 ARM, AsdMem_Alloc at 0x002C4B84 ARM, and EffParts_Create at 0x002A51DC ARM) are stubbed at their code.bin VAs with deterministic outputs and full argument tracing.",
            "Malformed ATBC/EPL headers (bad 'ATBC'/'EPLSIGN' magic or table_count <= i) are not tested because the original code skips initialization of r7 and dereferences it unconditionally in pass 1.",
            "The original binary uses a 32-bit store (str r4, [r5, #4]) for EffectPartSlot::key, zero-extending the u16 key; the #if 0 draft in src/engine/asd_model.cpp used a u16 store.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument(
        "--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT
    )
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=3)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(
        args.image,
        args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "address": result["address"],
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "direct_cases": result["direct"]["cases"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
