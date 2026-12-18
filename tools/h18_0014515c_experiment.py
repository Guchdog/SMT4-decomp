#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0014515c (AsdModel_func_0014515c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0014515c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0014515c/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0014515C
FUNC_END = 0x0014540C
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 688 bytes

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
MODEL_SIZE = 0xA8

ASD_MEM_COMPARE_THUMB = 0x002C1A48
ASD_MEM_COPY_FROM = 0x002BD610
ASD_MEM_ALLOC = 0x002C4B84
EFF_PARTS_CREATE = 0x002A51DC

CALLEE_NAMES = {
    ASD_MEM_COMPARE_THUMB: "AsdMem_Compare",
    ASD_MEM_COPY_FROM: "AsdMem_CopyFrom",
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    EFF_PARTS_CREATE: "EffParts_Create",
}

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

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass(frozen=True)
class ChunkSpec:
    begin: int
    end: int
    flags: int
    payload_size: int = 0x10
    magic: bytes = b"EPLSIGN\x00"


@dataclass(frozen=True)
class Scenario:
    label: str
    atbc_magic: bytes
    chunk_count_header: int
    chunks: tuple[ChunkSpec, ...]
    table_offset: int = 0x20
    init_keys_sentinel: int = 0xDEAD0000
    alloc_fill: int = 0xCC


def build_atbc_bytes(scenario: Scenario) -> bytes:
    buf = bytearray(scenario.table_offset)
    buf[0:4] = scenario.atbc_magic[:4].ljust(4, b"\x00")
    struct.pack_into("<i", buf, 0x08, scenario.chunk_count_header)
    struct.pack_into("<I", buf, 0x10, scenario.table_offset)
    for chunk in scenario.chunks:
        entry_size = 0x14 + chunk.payload_size
        next_delta = 0x10 + entry_size
        rec = bytearray(next_delta)
        rec[0:8] = chunk.magic[:8].ljust(8, b"\x00")
        struct.pack_into("<I", rec, 0x08, next_delta)
        struct.pack_into("<H", rec, 0x10 + 0x00, chunk.begin & 0xFFFF)
        struct.pack_into("<H", rec, 0x10 + 0x02, chunk.end & 0xFFFF)
        struct.pack_into("<I", rec, 0x10 + 0x0C, chunk.flags & 0xFFFFFFFF)
        for p in range(chunk.payload_size):
            rec[0x10 + 0x14 + p] = (p + 1) & 0xFF
        buf.extend(rec)
    return bytes(buf)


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
    source: Path = SOURCE, symbol: str = "h18_0014515c_candidate"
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
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)

    model_buf = bytearray([0xA5] * MODEL_SIZE)
    struct.pack_into("<I", model_buf, 0x94, 0x11111111)
    struct.pack_into("<I", model_buf, 0x98, 0x22222222)
    struct.pack_into("<I", model_buf, 0x9C, scenario.init_keys_sentinel)
    uc.mem_write(MODEL_ADDR, bytes(model_buf))

    atbc_bytes = build_atbc_bytes(scenario)
    uc.mem_write(ATBC_ADDR, atbc_bytes)

    uc.mem_write(ASD_MEM_COMPARE_THUMB, BX_LR_THUMB)
    uc.mem_write(ASD_MEM_COPY_FROM, BX_LR_ARM)
    uc.mem_write(ASD_MEM_ALLOC, BX_LR_ARM)
    uc.mem_write(EFF_PARTS_CREATE, BX_LR_ARM)

    trace: list[dict[str, Any]] = []
    alloc_cursor = [ALLOC_BASE_ADDR]
    part_seq = [0]
    thumb_ok = [True]

    def hook_code(u: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = u.reg_read(A.UC_ARM_REG_R0)
        r1 = u.reg_read(A.UC_ARM_REG_R1)
        r2 = u.reg_read(A.UC_ARM_REG_R2)
        if address == ASD_MEM_COMPARE_THUMB:
            cpsr = u.reg_read(A.UC_ARM_REG_CPSR)
            if (cpsr & 0x20) == 0:
                thumb_ok[0] = False
            a_bytes = bytes(u.mem_read(r0, r2))
            b_bytes = bytes(u.mem_read(r1, r2))
            ret = 0 if a_bytes == b_bytes else (-1 if a_bytes < b_bytes else 1)
            trace.append(
                {
                    "callee": name,
                    "a": r0,
                    "b_hex": b_bytes.hex(),
                    "size": r2,
                    "ret": ret,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        elif address == ASD_MEM_COPY_FROM:
            # (src=r0, dst=r1, size=r2)
            copied = bytes(u.mem_read(r0, r2))
            u.mem_write(r1, copied)
            trace.append({"callee": name, "src": r0, "size": r2})
        elif address == ASD_MEM_ALLOC:
            r3 = u.reg_read(A.UC_ARM_REG_R3)
            sp = u.reg_read(A.UC_ARM_REG_SP)
            flag = struct.unpack("<I", u.mem_read(sp, 4))[0]
            ptr = alloc_cursor[0]
            # Fill with non-zero pattern so 16-bit vs 32-bit key stores are distinguishable!
            u.mem_write(ptr, bytes([scenario.alloc_fill] * r3))
            alloc_cursor[0] += ((r3 + 0xF) // 0x10) * 0x10
            trace.append(
                {
                    "callee": name,
                    "args": [r0, r1, r2, r3, flag],
                    "ret": ptr,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, ptr)
        elif address == EFF_PARTS_CREATE:
            part_seq[0] += 1
            ret = 0x60000000 | part_seq[0]
            trace.append({"callee": name, "payload": r0, "ret": ret})
            u.reg_write(A.UC_ARM_REG_R0, ret)

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    uc.reg_write(A.UC_ARM_REG_R0, MODEL_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, ATBC_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    model_after = bytes(uc.mem_read(MODEL_ADDR, MODEL_SIZE))
    alloc_size = alloc_cursor[0] - ALLOC_BASE_ADDR
    alloc_bytes = bytes(uc.mem_read(ALLOC_BASE_ADDR, alloc_size)) if alloc_size > 0 else b""

    return {
        "model_after": model_after.hex(),
        "alloc_bytes": alloc_bytes.hex(),
        "trace": trace,
        "thumb_ok": thumb_ok[0],
        "r4_r11": [uc.reg_read(r) for r in CALLEE_REGS],
        "d8_d11": [uc.reg_read(r) for r in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["model_after"] == b["model_after"]
        and a["alloc_bytes"] == b["alloc_bytes"]
        and a["trace"] == b["trace"]
    )


def build_test_scenarios(rng: random.Random, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(label="bad_magic_atbc", atbc_magic=b"NOPE", chunk_count_header=2, chunks=()),
        Scenario(label="zero_chunks", atbc_magic=b"ATBC", chunk_count_header=0, chunks=()),
        Scenario(label="negative_chunks", atbc_magic=b"ATBC", chunk_count_header=-3, chunks=()),
        Scenario(
            label="chunks_all_disabled",
            atbc_magic=b"ATBC",
            chunk_count_header=2,
            chunks=(
                ChunkSpec(begin=1, end=3, flags=0x00000000),
                ChunkSpec(begin=4, end=6, flags=0x00000002),
            ),
        ),
        Scenario(
            label="single_chunk_single_key",
            atbc_magic=b"ATBC",
            chunk_count_header=1,
            chunks=(ChunkSpec(begin=7, end=7, flags=0x00000001),),
        ),
        Scenario(
            label="multi_chunk_mixed_flags_and_ranges",
            atbc_magic=b"ATBC",
            chunk_count_header=3,
            chunks=(
                ChunkSpec(begin=1, end=2, flags=0x00000005, payload_size=0x14),
                ChunkSpec(begin=10, end=12, flags=0x00000002, payload_size=0x08),
                ChunkSpec(begin=3, end=5, flags=0x80000003, payload_size=0x1C),
            ),
        ),
        Scenario(
            label="single_key_u16_high",
            atbc_magic=b"ATBC",
            chunk_count_header=1,
            chunks=(ChunkSpec(begin=0xFFFE, end=0xFFFF, flags=0x00000001),),
        ),
    ]
    for idx in range(random_cases):
        n = rng.randint(1, 4)
        chunks: list[ChunkSpec] = []
        for _ in range(n):
            b = rng.randint(0, 20)
            e = b + rng.randint(0, 3)
            flags = rng.getrandbits(32)
            psz = rng.choice([0x08, 0x10, 0x18])
            chunks.append(ChunkSpec(begin=b, end=e, flags=flags, payload_size=psz))
        scenarios.append(
            Scenario(
                label=f"random_{idx}_n_{n}",
                atbc_magic=b"ATBC",
                chunk_count_header=n,
                chunks=tuple(chunks),
                alloc_fill=rng.randint(1, 255),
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
    by_label = {s.label: s for s in scenarios}
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["thumb_ok"]
            and cand["thumb_ok"]
            and orig["r4_r11"] == CALLEE_SENTINELS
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
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "thumb_ok": cand["thumb_ok"],
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "u16_key_store_leaves_upper_bits",
            "slot->key = static_cast<u32>(key);",
            "*reinterpret_cast<u16*>(&slot->key) = static_cast<u16>(key);",
            by_label["single_key_u16_high"],
        ),
        (
            "wrong_alloc_stride",
            "static_cast<u32>(key_count) * sizeof(AtbcKeySlot), 1u));",
            "static_cast<u32>(key_count) * 8u, 1u));",
            by_label["multi_chunk_mixed_flags_and_ranges"],
        ),
        (
            "wrong_flag_mask",
            "if ((entry->flags & 1u) == 0u) {\n            continue;\n        }\n        const s32 span",
            "if ((entry->flags & 2u) == 0u) {\n            continue;\n        }\n        const s32 span",
            by_label["multi_chunk_mixed_flags_and_ranges"],
        ),
        (
            "exclusive_end_range",
            "for (s32 key = static_cast<s32>(entry->begin); key <= end; ++key)",
            "for (s32 key = static_cast<s32>(entry->begin); key < end; ++key)",
            by_label["multi_chunk_mixed_flags_and_ranges"],
        ),
        (
            "wrong_payload_offset",
            "void* payload = const_cast<u8*>(entry->payload);",
            "void* payload = const_cast<u8*>(entry->payload) - 4;",
            by_label["multi_chunk_mixed_flags_and_ranges"],
        ),
        (
            "wrong_span_missing_plus_one",
            "key_count += span + 1;",
            "key_count += span;",
            by_label["multi_chunk_mixed_flags_and_ranges"],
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
            "reason": "Direct differential harness covers invalid ATBC magic, zero/negative chunk counts, all-disabled flags, multi-chunk mixed flags and ranges, u16 high keys (verifying 32-bit key store), ARM->Thumb interworking to 0x002C1A48, and all 4 callee traces.",
        },
        "limitations": [
            "All 4 extern callees (AsdMem_Compare at 0x002C1A48 [Thumb], AsdMem_CopyFrom at 0x002BD610 [(src, dst, size)], AsdMem_Alloc at 0x002C4B84, and EffParts_Create at 0x002A51DC) are stubbed at their code.bin VAs with deterministic behavior and full argument tracing.",
            "Malformed EPLSIGN headers (missing magic or chunk_count mismatch) are not tested because the original leaves r7 unmodified/uninitialized and dereferences it unconditionally.",
            "Null model/atbc pointers are not tested because the original passes atbc directly to memcmp without a null check.",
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
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
