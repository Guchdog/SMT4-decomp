#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential + caller-composition runner for 0x00124F0C (func_00124f0c)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.build_check import compile_tu_armv6k

SRC = ROOT / "experiments/semantic_equivalence/h18_00124f0c_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/batch-h18-001/h18-00124f0c-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00124F0C
FUNC_SIZE = 156
CALLER_ADDR = 0x002C1830
CALLER_SIZE = 0x1F8  # 0x002C1830..0x002C1A27
HELPER_2C17D4 = 0x002C17D4
TAIL_BRANCH_ADDR = 0x002C19E4

GLOBAL_PTR_ADDR = 0x0043DA2C
CANDIDATE_ADDR = 0x00500000
END_ADDR = 0x001F0000
SP_INIT = 0x2000F000
STRUCT_PAGE = 0x20001000
STRUCT_PTR = 0x20001000
# Guard-page pointer: +0x494..+0x4A8 is 0x20001FDC..0x20001FF0 (mapped),
# while +0x4B8..+0x4BD is 0x20002000..0x20002005 (unmapped).
GUARD_STRUCT_PTR = 0x20001B48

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


def extract_symbol_bytes(obj: Path, symbol_name: str = "func_00124f0c") -> bytes:
    """Extract the compiled machine code (including inline literal pool) for a symbol."""
    b = obj.read_bytes()
    shoff = struct.unpack_from("<I", b, 0x20)[0]
    ents, count, _ = struct.unpack_from("<HHH", b, 0x2E)
    sections = [struct.unpack_from("<10I", b, shoff + i * ents) for i in range(count)]
    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = b[strtab[4] : strtab[4] + strtab[5]]
    for i in range(symtab[5] // 16):
        off = symtab[4] + i * 16
        name, value, size, _info, _other, section_index = struct.unpack_from("<IIIBBH", b, off)
        end = str_data.find(b"\0", name)
        if str_data[name:end].decode(errors="replace") == symbol_name:
            section = sections[section_index]
            return b[section[4] + value : section[4] + value + size]
    raise RuntimeError(f"candidate symbol missing: {symbol_name}")


def compile_candidate(source: Path, output: Path) -> tuple[bytes, dict]:
    output.mkdir(parents=True, exist_ok=True)
    obj = output / "candidate.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    (output / "compile.log").write_text(result.stdout + "\n" + result.stderr, encoding="utf-8")
    if result.returncode != 0:
        raise RuntimeError(f"candidate compile failed ({result.returncode}): {result.stderr}")
    code = extract_symbol_bytes(obj)
    (output / "candidate.bin").write_bytes(code)
    return code, {
        "compiled_size": len(code),
        "slot_size": FUNC_SIZE,
        "fits_slot": len(code) <= FUNC_SIZE,
        "size_delta": len(code) - FUNC_SIZE,
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "code_sha256": hashlib.sha256(code).hexdigest(),
    }


def make_struct_image(
    slots: list[tuple[int, int]],
    base_offset: int = 0,
) -> bytearray:
    """Build a 4KB struct page image with (slot_code, active) for slots 0..5."""
    buf = bytearray(0x1000)
    for i, (slot_code, active) in enumerate(slots):
        code_off = base_offset + i * 4 + 0x494
        if 0 <= code_off < len(buf):
            buf[code_off] = slot_code & 0xFF
        active_off = base_offset + i + 0x4B8
        if 0 <= active_off < len(buf):
            buf[active_off] = active & 0xFF
    return buf


def run_leaf(
    code_bytes: bytes,
    code_arg: int,
    ptr_val: int,
    slots: list[tuple[int, int]],
    *,
    is_candidate: bool,
    guard_active_page: bool = False,
) -> dict:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    # Map code + globals region (0x00100000..0x005FFFFF)
    uc.mem_map(0x00100000, 0x00500000)
    # Map stack page (0x2000E000..0x20010000)
    uc.mem_map(0x2000E000, 0x00002000)

    if ptr_val != 0:
        uc.mem_map(STRUCT_PAGE, 0x00001000)
        base_off = ptr_val - STRUCT_PAGE
        uc.mem_write(STRUCT_PAGE, bytes(make_struct_image(slots, base_offset=base_off)))

    uc.mem_write(GLOBAL_PTR_ADDR, struct.pack("<I", ptr_val))
    entry = CANDIDATE_ADDR if is_candidate else FUNC_ADDR
    uc.mem_write(entry, code_bytes)

    uc.reg_write(A.UC_ARM_REG_R0, code_arg & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    read_addrs: list[int] = []
    non_stack_writes: list[int] = []
    final: dict = {}

    def on_code(u, address, size, user_data):
        if address == END_ADDR:
            final["r0"] = u.reg_read(A.UC_ARM_REG_R0)
            final["sp"] = u.reg_read(A.UC_ARM_REG_SP)
            final["callee_saved"] = [u.reg_read(r) for r in CALLEE_REGS]
            final["returned"] = True
            u.emu_stop()

    def on_mem_read(u, access, address, size, value, user_data):
        read_addrs.append(address)

    def on_mem_write(u, access, address, size, value, user_data):
        if not (SP_INIT - 0x40 <= address < SP_INIT):
            non_stack_writes.append(address)

    uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    uc.hook_add(unicorn.UC_HOOK_MEM_READ, on_mem_read)
    uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_mem_write)

    last_pc = [entry]
    uc.hook_add(unicorn.UC_HOOK_CODE, lambda u, a, s, d: last_pc.__setitem__(0, a))

    try:
        uc.emu_start(entry, END_ADDR + 4, count=10000)
    except unicorn.UcError as exc:
        raise RuntimeError(
            f"Unicorn error ({'candidate' if is_candidate else 'original'}) "
            f"code={code_arg:#x} ptr={ptr_val:#x} guard={guard_active_page}: {exc} at {last_pc[0]:#x}"
        ) from exc

    if not final.get("returned"):
        raise RuntimeError(f"did not return to END_ADDR; last PC={last_pc[0]:#x}")

    return {
        "r0": final["r0"],
        "sp_restored": final["sp"] == SP_INIT,
        "callee_saved_restored": final["callee_saved"] == CALLEE_SENTINELS,
        "non_stack_writes": non_stack_writes,
        "read_addrs": read_addrs,
    }


def run_caller_composition(
    raw_code_bin: bytes,
    candidate_code: bytes,
    entry_id: int,
    mode: int,
    ptr_val: int,
    slots: list[tuple[int, int]],
    *,
    use_candidate: bool,
    helper_return: int = 0,
) -> dict:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00500000)
    uc.mem_map(0x2000E000, 0x00002000)

    if ptr_val != 0:
        uc.mem_map(STRUCT_PAGE, 0x00001000)
        uc.mem_write(STRUCT_PAGE, bytes(make_struct_image(slots)))

    uc.mem_write(GLOBAL_PTR_ADDR, struct.pack("<I", ptr_val))
    # Map pinned caller camp_func_002c1830 and pinned func_00124f0c
    uc.mem_write(
        CALLER_ADDR,
        raw_code_bin[CALLER_ADDR - CODE_BASE : CALLER_ADDR - CODE_BASE + CALLER_SIZE],
    )
    uc.mem_write(
        FUNC_ADDR,
        raw_code_bin[FUNC_ADDR - CODE_BASE : FUNC_ADDR - CODE_BASE + FUNC_SIZE],
    )
    if use_candidate:
        uc.mem_write(CANDIDATE_ADDR, candidate_code)

    # Stub ui_func_002c17d4: mov r0, #helper_return; bx lr
    # (0xE3A00000 | (helper_return & 0xFF)), 0xE12FFF1E
    stub = struct.pack("<2I", 0xE3A00000 | (helper_return & 0xFF), 0xE12FFF1E)
    uc.mem_write(HELPER_2C17D4, stub)

    uc.reg_write(A.UC_ARM_REG_R0, entry_id)
    uc.reg_write(A.UC_ARM_REG_R1, mode)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    trace = {"tail_branch_hit": False, "leaf_entered": False, "redirected": False}
    final: dict = {}

    def on_code(u, address, size, user_data):
        if address == TAIL_BRANCH_ADDR:
            trace["tail_branch_hit"] = True
        elif address == FUNC_ADDR:
            trace["leaf_entered"] = True
            if use_candidate:
                trace["redirected"] = True
                u.reg_write(A.UC_ARM_REG_PC, CANDIDATE_ADDR)
        elif address == END_ADDR:
            final["r0"] = u.reg_read(A.UC_ARM_REG_R0)
            final["sp"] = u.reg_read(A.UC_ARM_REG_SP)
            final["callee_saved"] = [u.reg_read(r) for r in CALLEE_REGS]
            final["returned"] = True
            u.emu_stop()

    uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    last_pc = [CALLER_ADDR]
    uc.hook_add(unicorn.UC_HOOK_CODE, lambda u, a, s, d: last_pc.__setitem__(0, a))

    try:
        uc.emu_start(CALLER_ADDR, END_ADDR + 4, count=10000)
    except unicorn.UcError as exc:
        raise RuntimeError(
            f"Unicorn caller error (id={entry_id}, mode={mode}, use_candidate={use_candidate}): "
            f"{exc} at {last_pc[0]:#x}"
        ) from exc

    if not final.get("returned"):
        raise RuntimeError(f"caller did not return to END_ADDR; last PC={last_pc[0]:#x}")

    return {
        "r0": final["r0"],
        "sp_restored": final["sp"] == SP_INIT,
        "callee_saved_restored": final["callee_saved"] == CALLEE_SENTINELS,
        "tail_branch_hit": trace["tail_branch_hit"],
        "leaf_entered": trace["leaf_entered"],
        "redirected": trace["redirected"],
    }


def reference_model(code_arg: int, ptr_val: int, slots: list[tuple[int, int]]) -> int:
    if ptr_val == 0:
        return 0
    for slot_code, active in slots:
        slot_u8 = slot_code & 0xFF
        match = (
            (slot_u8 == code_arg)
            or (slot_u8 == 8 and code_arg == 4)
            or (slot_u8 == 9 and code_arg == 3)
        )
        if match and (active & 0xFF) != 0:
            return 1
    return 0


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential + caller-composition runner for 0x00124F0C (func_00124f0c)."
    )
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential artifacts and report (fails if it already exists unless --overwrite is passed).",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow writing into an existing output directory.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    output = args.output_dir
    if output.exists() and not args.overwrite:
        raise SystemExit(f"error: output directory already exists: {output}")
    output.mkdir(parents=True, exist_ok=True)

    raw_bin = BIN.read_bytes()
    original_func = raw_bin[FUNC_ADDR - CODE_BASE : FUNC_ADDR - CODE_BASE + FUNC_SIZE]
    candidate_code, candidate_meta = compile_candidate(SRC, output / "compile-production")

    code_classes = [0, 1, 2, 3, 4, 5, 6, 8, 9, 0xFF, 0x100, 0x104, 0x80000004, 0xFFFFFFFF]
    leaf_cases: list[dict] = []
    failures: list[dict] = []

    def record_leaf(name: str, code_arg: int, ptr_val: int, slots: list[tuple[int, int]], guard: bool = False) -> None:
        orig = run_leaf(original_func, code_arg, ptr_val, slots, is_candidate=False, guard_active_page=guard)
        cand = run_leaf(candidate_code, code_arg, ptr_val, slots, is_candidate=True, guard_active_page=guard)
        expected = reference_model(code_arg, ptr_val, slots)
        abi_ok = (
            orig["sp_restored"]
            and orig["callee_saved_restored"]
            and not orig["non_stack_writes"]
            and cand["sp_restored"]
            and cand["callee_saved_restored"]
            and not cand["non_stack_writes"]
        )
        passed = (orig["r0"] == cand["r0"] == expected) and abi_ok
        row = {
            "name": name,
            "code": hex(code_arg),
            "ptr": hex(ptr_val),
            "expected": expected,
            "original_r0": orig["r0"],
            "candidate_r0": cand["r0"],
            "abi_ok": abi_ok,
            "pass": passed,
        }
        leaf_cases.append(row)
        if not passed:
            failures.append({"kind": "leaf", **row})

    # 1. Null *(0x0043DA2C) across all code classes
    dummy_slots = [(1, 1)] * 6
    for c in code_classes:
        record_leaf(f"null_ptr_code_{c:#x}", c, 0, dummy_slots)

    # 2. All 6 slot positions with active=0 and active=1 across code classes
    for slot_idx in range(6):
        for target in code_classes:
            for active in (0, 1):
                slots = [(0xFE, 1) for _ in range(6)]
                slots[slot_idx] = (target & 0xFF, active)
                # Also test code=0xFE? No, use 0xAA as filler so target 0xFF doesn't collide.
                slots = [(0xAA, 1) for _ in range(6)]
                slots[slot_idx] = (target & 0xFF, active)
                record_leaf(f"slot_{slot_idx}_val_{target & 0xFF:#x}_act_{active}_code_{target:#x}", target, STRUCT_PTR, slots)

    # 3. Alias cases (8->4 and 9->3) across all 6 slots and negative alias checks
    for slot_idx in range(6):
        for slot_code, hit_code, miss_code in ((8, 4, 3), (9, 3, 4)):
            for active in (0, 1):
                slots = [(0xAA, 1) for _ in range(6)]
                slots[slot_idx] = (slot_code, active)
                record_leaf(f"alias_slot{slot_idx}_{slot_code}_code_{hit_code}_act{active}", hit_code, STRUCT_PTR, slots)
                record_leaf(f"alias_slot{slot_idx}_{slot_code}_code_{slot_code}_act{active}", slot_code, STRUCT_PTR, slots)
                record_leaf(f"alias_slot{slot_idx}_{slot_code}_miss_{miss_code}_act{active}", miss_code, STRUCT_PTR, slots)

    # 4. Inactive-then-active shadowing
    for first_idx in range(5):
        slots = [(0xAA, 1) for _ in range(6)]
        slots[first_idx] = (4, 0)
        slots[5] = (8, 1)
        record_leaf(f"shadow_inactive_{first_idx}_then_5_alias", 4, STRUCT_PTR, slots)

    # 5. Short-circuit read checks:
    #    (a) Guard-page unmapped +0x4B8..+0x4BD when no slot matches -> must not fault!
    #    (b) Inactive slot 0 before active slot 1 -> active[0] read, active[1] read, active[2..5] not read.
    guard_slots = [(0xAA, 1) for _ in range(6)]
    record_leaf("short_circuit_guard_unmapped_active_page", 4, GUARD_STRUCT_PTR, guard_slots, guard=True)

    sc_slots = [(4, 0), (4, 1), (0xAA, 1), (0xAA, 1), (0xAA, 1), (0xAA, 1)]
    sc_orig = run_leaf(original_func, 4, STRUCT_PTR, sc_slots, is_candidate=False)
    sc_cand = run_leaf(candidate_code, 4, STRUCT_PTR, sc_slots, is_candidate=True)
    cand_active_reads = sorted(
        {a - (STRUCT_PTR + 0x4B8) for a in sc_cand["read_addrs"] if STRUCT_PTR + 0x4B8 <= a < STRUCT_PTR + 0x4BE}
    )
    orig_active_reads = sorted(
        {a - (STRUCT_PTR + 0x4B8) for a in sc_orig["read_addrs"] if STRUCT_PTR + 0x4B8 <= a < STRUCT_PTR + 0x4BE}
    )
    short_circuit_ok = (cand_active_reads == [0, 1]) and (orig_active_reads == [0, 1])
    if not short_circuit_ok:
        failures.append({"kind": "short_circuit", "orig": orig_active_reads, "cand": cand_active_reads})

    # 6. Caller composition from camp_func_002c1830 (mode 2)
    caller_cases: list[dict] = []
    # Fallback IDs {0, 1, 7, 8, 9, 10} -> codes {1, 2, 6, 5, 3, 4}
    caller_scenarios = [
        ("null_ptr", 0, [(1, 1)] * 6, 0),
        ("all_active", STRUCT_PTR, [(1, 1), (2, 1), (6, 1), (5, 1), (3, 1), (4, 1)], 0),
        ("alias_8_9_active", STRUCT_PTR, [(8, 1), (9, 1), (0xAA, 1), (0xAA, 1), (0xAA, 1), (0xAA, 1)], 0),
        ("inactive_codes", STRUCT_PTR, [(1, 0), (2, 0), (6, 0), (5, 0), (3, 0), (4, 0)], 0),
        ("helper_nonzero_early_return", STRUCT_PTR, [(1, 1)] * 6, 1),
    ]
    for scen_name, ptr_val, slots, helper_ret in caller_scenarios:
        for entry_id in range(12):
            orig_c = run_caller_composition(
                raw_bin, candidate_code, entry_id, 2, ptr_val, slots, use_candidate=False, helper_return=helper_ret
            )
            cand_c = run_caller_composition(
                raw_bin, candidate_code, entry_id, 2, ptr_val, slots, use_candidate=True, helper_return=helper_ret
            )
            expect_tail = (helper_ret == 0) and (entry_id in {0, 1, 7, 8, 9, 10})
            ok = (
                orig_c["r0"] == cand_c["r0"]
                and orig_c["sp_restored"]
                and cand_c["sp_restored"]
                and orig_c["callee_saved_restored"]
                and cand_c["callee_saved_restored"]
                and orig_c["tail_branch_hit"] == expect_tail
                and cand_c["tail_branch_hit"] == expect_tail
                and cand_c["redirected"] == expect_tail
            )
            row = {
                "scenario": scen_name,
                "id": entry_id,
                "mode": 2,
                "expect_tail_branch": expect_tail,
                "original_r0": orig_c["r0"],
                "candidate_r0": cand_c["r0"],
                "pass": ok,
            }
            caller_cases.append(row)
            if not ok:
                failures.append({"kind": "caller_composition", **row})

    # 7. Negative controls (compiled mutants)
    source_text = SRC.read_text(encoding="utf-8")
    mutant_specs = {
        "missing_alias_8_to_4": {
            "needle": "(slot_code == 8u && code == 4u) ||",
            "replacement": "false ||",
            "test_code": 4,
            "test_slots": [(8, 1)] + [(0xAA, 1)] * 5,
        },
        "missing_alias_9_to_3": {
            "needle": "(slot_code == 9u && code == 3u);",
            "replacement": "false;",
            "test_code": 3,
            "test_slots": [(9, 1)] + [(0xAA, 1)] * 5,
        },
        "wrong_active_offset": {
            "needle": "ptr[i + 0x4B8u]",
            "replacement": "ptr[i + 0x4B9u]",
            "test_code": 1,
            "test_slots": [(1, 1), (0xAA, 0)] + [(0xAA, 1)] * 4,
        },
    }
    negative_controls: dict[str, dict] = {}
    mutant_dir = output / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    for m_name, spec in mutant_specs.items():
        if source_text.count(spec["needle"]) != 1:
            raise RuntimeError(f"mutation anchor not unique: {m_name}")
        m_src = mutant_dir / f"{m_name}.cpp"
        m_src.write_text(source_text.replace(spec["needle"], spec["replacement"]), encoding="utf-8")
        m_code, m_meta = compile_candidate(m_src, mutant_dir / m_name)
        orig_res = run_leaf(original_func, spec["test_code"], STRUCT_PTR, spec["test_slots"], is_candidate=False)
        mut_res = run_leaf(m_code, spec["test_code"], STRUCT_PTR, spec["test_slots"], is_candidate=True)
        detected = mut_res["r0"] != orig_res["r0"]
        negative_controls[m_name] = {
            "detected": detected,
            "original_r0": orig_res["r0"],
            "mutant_r0": mut_res["r0"],
            "compiled_size": m_meta["compiled_size"],
        }
        if not detected:
            failures.append({"kind": "negative_control", "mutant": m_name, **negative_controls[m_name]})

    report = {
        "candidate_source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
        "original_code_sha256": hashlib.sha256(raw_bin).hexdigest(),
        "original_function_sha256": hashlib.sha256(original_func).hexdigest(),
        "candidate_meta": candidate_meta,
        "leaf_case_count": len(leaf_cases),
        "caller_case_count": len(caller_cases),
        "short_circuit_check": {
            "pass": short_circuit_ok,
            "original_active_slot_reads": orig_active_reads,
            "candidate_active_slot_reads": cand_active_reads,
        },
        "negative_controls": negative_controls,
        "failures": failures,
        "leaf_cases": leaf_cases,
        "caller_cases": caller_cases,
    }
    report_path = output / "differential.json"
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    print(
        json.dumps(
            {
                "compiled_size": candidate_meta["compiled_size"],
                "slot_size": candidate_meta["slot_size"],
                "fits_slot": candidate_meta["fits_slot"],
                "leaf_cases": len(leaf_cases),
                "caller_cases": len(caller_cases),
                "short_circuit_ok": short_circuit_ok,
                "negative_controls_detected": {k: v["detected"] for k, v in negative_controls.items()},
                "failures": len(failures),
                "report": str(report_path),
            }
        )
    )
    return 1 if failures else 0


if __name__ == "__main__":
    raise SystemExit(main())
