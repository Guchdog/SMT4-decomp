#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003C9EBC (UniteCtrl_func_003c9ebc)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003c9ebc_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003c9ebc-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003C9EBC
FUNC_END = 0x003CA154
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 664 bytes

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
ROSTER_OFFSET = 0x00001000
ROSTER_SIZE = 0x180
TBB_TABLE_ADDR = DATA_ADDR + 0x00010000
TBB_PAYLOAD_ADDR = DATA_ADDR + 0x00011000
TALK_ROWS_ADDR = DATA_ADDR + 0x00012000
TALK_ROW_SIZE = 0x94
HEAP_ADDR = DATA_ADDR + 0x00020000

TBB_GET_GLOBAL_SUB_TABLE = 0x002C0EC4
TBB_GET_PAYLOAD_DATA = 0x002C0E9C
TBB_GET_ROW_COUNT = 0x002C0E4C
BATTLE_GET_TALK_ENTRY = 0x002B9364
ASD_MEM_ALLOC = 0x002C4B84
QSORT_THUMB = 0x002B7F0A
COMPARATOR_ADDR = 0x00219600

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

ARM_CALLEE_NAMES = {
    TBB_GET_GLOBAL_SUB_TABLE: "Tbb_GetGlobalSubTable",
    TBB_GET_PAYLOAD_DATA: "Tbb_GetPayloadData",
    TBB_GET_ROW_COUNT: "Tbb_GetRowCount",
    BATTLE_GET_TALK_ENTRY: "Battle_GetTalkEntry",
    ASD_MEM_ALLOC: "AsdMem_Alloc",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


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

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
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
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_003c9ebc_candidate"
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


def make_talk_rows_bytes(rows: list[tuple[int, int, int, int]]) -> bytes:
    """Build 0x94-byte UniteBibleRow structs from (id, race, field_03, flags)."""
    buf = bytearray(len(rows) * TALK_ROW_SIZE)
    for idx, (demon_id, race, field_03, flags) in enumerate(rows):
        off = idx * TALK_ROW_SIZE
        struct.pack_into("<HBBHH", buf, off, demon_id & 0xFFFF, race & 0xFF, field_03 & 0xFF, 0, flags & 0xFFFF)
    return bytes(buf)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    roster_init: bytes,
    roster_addr: int,
    rows: list[tuple[int, int, int, int]],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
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

    uc.mem_write(roster_addr, roster_init)
    if rows:
        uc.mem_write(TALK_ROWS_ADDR, make_talk_rows_bytes(rows))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(QSORT_THUMB, BX_LR_THUMB)

    heap_cursor = HEAP_ADDR
    allocs: list[tuple[int, int]] = []
    trace: list[dict[str, Any]] = []
    row_count = len(rows)

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal heap_cursor
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]

        event: dict[str, Any] = {"name": name}
        if name == "Tbb_GetGlobalSubTable":
            event["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_TABLE_ADDR)
        elif name == "Tbb_GetPayloadData":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_PAYLOAD_ADDR)
        elif name == "Tbb_GetRowCount":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, row_count)
        elif name == "Battle_GetTalkEntry":
            idx = r0 & 0xFFFF
            event["args"] = [idx]
            uc_inst.reg_write(A.UC_ARM_REG_R0, TALK_ROWS_ADDR + idx * TALK_ROW_SIZE)
        elif name == "AsdMem_Alloc":
            event["args"] = [r0, r1, r2, r3, s0]
            ptr = heap_cursor
            alloc_bytes = max(4, (r3 * s0 + 15) & ~15)
            heap_cursor += alloc_bytes
            allocs.append((ptr, r3 * s0))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)

        trace.append(event)

    def on_qsort_thumb(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        if address != QSORT_THUMB:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        trace.append({"name": "qsort_thumb", "args": [r0, r1, r2, r3]})
        if r1 > 1 and r2 == 4 and r3 == COMPARATOR_ADDR:
            raw = bytes(uc_inst.mem_read(r0, r1 * 4))
            entries = [struct.unpack_from("<HH", raw, i * 4) for i in range(r1)]
            entries.sort(key=lambda pair: (pair[1], pair[0]))
            sorted_bytes = b"".join(struct.pack("<HH", d_id, val) for d_id, val in entries)
            uc_inst.mem_write(r0, sorted_bytes)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_qsort_thumb, begin=QSORT_THUMB, end=QSORT_THUMB)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, roster_addr)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r0_end = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF
    roster_after = bytes(uc.mem_read(roster_addr, ROSTER_SIZE))
    heap_after = [
        {"addr": hex(ptr), "size": sz, "bytes_hex": bytes(uc.mem_read(ptr, sz)).hex()}
        for ptr, sz in allocs
    ]

    return {
        "r0": r0_end,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "roster_sha256": hashlib.sha256(roster_after).hexdigest(),
        "counts_nonzero": {
            i: roster_after[i] for i in range(0x38) if roster_after[i] != 0
        },
        "tail_fields": {
            "field_118": roster_after[0x118],
            "field_11a": struct.unpack_from("<H", roster_after, 0x11A)[0],
            "field_11c": roster_after[0x11C],
            "field_11e": struct.unpack_from("<H", roster_after, 0x11E)[0],
            "field_134": struct.unpack_from("<H", roster_after, 0x134)[0],
            "field_138": struct.unpack_from("<H", roster_after, 0x138)[0],
            "field_13a": struct.unpack_from("<H", roster_after, 0x13A)[0],
            "field_143": roster_after[0x143],
            "field_17c": roster_after[0x17C],
        },
        "heap_allocs": heap_after,
        "roster_bytes": roster_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["roster_bytes"] == b["roster_bytes"]
        and a["heap_allocs"] == b["heap_allocs"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[tuple[str, list[tuple[int, int, int, int]]]]:
    scenarios: list[tuple[str, list[tuple[int, int, int, int]]]] = [
        ("zero_rows", []),
        (
            "zero_eligible_buckets",
            [
                (10, 0x05, 12, 0x0000),  # flags & 1 == 0
                (11, 0x38, 20, 0x0001),  # race == 0x38 (out of range)
                (12, 0xFF, 30, 0x0003),  # race == 0xFF (out of range)
            ],
        ),
        (
            "single_race_bucket_sorted",
            [
                (300, 0x07, 50, 0x0001),
                (100, 0x07, 20, 0x0003),
                (200, 0x07, 20, 0x0001),  # tie on field_03, break on id
                (999, 0x07, 10, 0x0002),  # ineligible
            ],
        ),
        (
            "multi_race_buckets",
            [
                (41, 0x00, 80, 0x0001),
                (12, 0x00, 15, 0x0001),
                (88, 0x1F, 40, 0x0005),
                (77, 0x37, 99, 0x0001),  # max valid race 0x37
                (55, 0x37, 10, 0x0001),
                (66, 0x37, 10, 0x0001),
                (33, 0x38, 10, 0x0001),  # excluded
            ],
        ),
    ]
    for idx in range(extra_cases):
        n_rows = rng.randint(1, 24)
        rows = [
            (
                rng.randint(1, 1500),
                rng.randint(0, 0x3C),
                rng.randint(0, 255),
                rng.randint(0, 0xFFFF),
            )
            for _ in range(n_rows)
        ]
        scenarios.append((f"random_{idx}", rows))
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 4,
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

    for i, (label, rows) in enumerate(scenarios):
        roster_init = rng.randbytes(ROSTER_SIZE)
        roster_addr = DATA_ADDR + ROSTER_OFFSET + (i % 4) * 0x10

        orig = execute_case(image, None, b"", roster_init, roster_addr, rows)
        cand = execute_case(image, cand_code, cand_rodata, roster_init, roster_addr, rows)

        abi_ok = (
            orig["r0"] == roster_addr
            and cand["r0"] == roster_addr
            and orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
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
                "label": label,
                "row_count": len(rows),
                "roster_addr": hex(roster_addr),
                "r0_parity": orig["r0"] == cand["r0"] == roster_addr,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "counts_nonzero": cand["counts_nonzero"],
                "tail_fields": cand["tail_fields"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        ("wrong_return_null", "return roster;", "return nullptr;"),
        (
            "wrong_field_02_source",
            "entries[index].field_02 = row->field_03;",
            "entries[index].field_02 = row->race;",
        ),
        (
            "wrong_tail_field_138",
            "roster->field_138 = 0xFFFFu;",
            "roster->field_138 = 0x0000u;",
        ),
        (
            "wrong_comparator_addr",
            "constexpr u32 kComparatorAddr = 0x00219600u;",
            "constexpr u32 kComparatorAddr = 0x00219604u;",
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        _, ctrl_rows = scenarios[3]  # multi_race_buckets
        ctrl_init = rng.randbytes(ROSTER_SIZE)
        ctrl_addr = DATA_ADDR + ROSTER_OFFSET
        orig_ref = execute_case(image, None, b"", ctrl_init, ctrl_addr, ctrl_rows)
        for name, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_init, ctrl_addr, ctrl_rows)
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
            "reason": "Callers at 0x001F3024 and 0x0028BB9C consume r0 (UniteCtrlRoster*); r0 return parity is verified directly.",
        },
        "limitations": [
            "Extern callees (Tbb_GetGlobalSubTable, Tbb_GetPayloadData, Tbb_GetRowCount, Battle_GetTalkEntry, AsdMem_Alloc) and Thumb qsort (0x002B7F0A) are stubbed at their code.bin VAs with deterministic behavior.",
            "Comparator 0x00219600 is modeled inside the Thumb qsort stub as ascending (field_02, demon_id).",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=4)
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
