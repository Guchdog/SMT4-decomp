#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003816e4 (qcUtility_func_003816e4)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003816e4_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003816e4-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x003816E4
FUNC_END = 0x00381AD8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 1012 bytes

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
STATE_ADDR = DATA_ADDR + 0x00001000
STATE_SIZE = 0x0200
CONTEXT_ADDR = DATA_ADDR + 0x00002000
ROWS_ADDR = DATA_ADDR + 0x00010000
ALLOC_ADDR = DATA_ADDR + 0x00020000

QCTABLE_GET_ROW_COUNT = 0x003EA530
ASDMEM_ALLOC_ALIGN = 0x002C54F0
QCTABLE_GET_ROWS = 0x00235758
FLAG_CHECK_EVENT_BIT = 0x002C0BA8
QCSAVE_COUNT_COMPLETED = 0x00348D84
QCPROGRESS_GET14 = 0x00343CD4
QCPROGRESS_GET16 = 0x00343C9C
QCPROGRESS_GET18 = 0x00343E00
QCPROGRESS_GET1A = 0x00343C8C
RANDOM_RANGE = 0x002C0BCC
ASDMEM_FREE = 0x002C4360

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x99AABBCCDDEEFF00]

ARM_CALLEE_NAMES = {
    QCTABLE_GET_ROW_COUNT: "QcTable_GetRowCount",
    ASDMEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    QCTABLE_GET_ROWS: "QcTable_GetRows",
    FLAG_CHECK_EVENT_BIT: "Flag_CheckEventBit",
    QCSAVE_COUNT_COMPLETED: "QcSave_CountCompleted",
    QCPROGRESS_GET14: "QcProgress_Get14",
    QCPROGRESS_GET16: "QcProgress_Get16",
    QCPROGRESS_GET18: "QcProgress_Get18",
    QCPROGRESS_GET1A: "QcProgress_Get1a",
    RANDOM_RANGE: "Random_Range",
    ASDMEM_FREE: "AsdMem_Free",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class RowSpec:
    value: int
    flag: int
    quantity: int


@dataclass(frozen=True)
class Scenario:
    label: str
    category: int
    target_index: int
    block: int
    selected: int
    ext_offset: int
    min_index: int
    max_index: int
    rows: tuple[RowSpec, ...]
    set_flags: frozenset[int]
    completed: int
    progress_14: int
    progress_16: int
    progress_18: int
    progress_1a: int
    rand_seed: int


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
    source: Path = SOURCE, symbol: str = "h18_003816e4_candidate"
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
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    state_buf = bytearray(b"\x5A" * STATE_SIZE)
    state_buf[0] = scenario.category & 0xFF
    struct.pack_into("<H", state_buf, 0x0C, scenario.target_index & 0xFFFF)
    uc.mem_write(STATE_ADDR, bytes(state_buf))

    rows_buf = bytearray(len(scenario.rows) * 0x20 + scenario.ext_offset + 0x20)
    for idx, row in enumerate(scenario.rows):
        base = idx * 0x20
        struct.pack_into("<H", rows_buf, base + 0x16, row.value & 0xFFFF)
        struct.pack_into("<H", rows_buf, base + 0x18, row.flag & 0xFFFF)
        rows_buf[base + scenario.ext_offset + 0x1A] = row.quantity & 0xFF
    uc.mem_write(ROWS_ADDR, bytes(rows_buf))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    allocated_size = -1
    freed_ptr = None
    rand_calls = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size, freed_ptr, rand_calls
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "QcTable_GetRowCount":
            ret = len(scenario.rows)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1], "ret": ret})
        elif name == "AsdMem_AllocAlign":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            allocated_size = r3
            if r3 > 0:
                uc_inst.mem_write(ALLOC_ADDR, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ALLOC_ADDR)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ALLOC_ADDR})
        elif name == "QcTable_GetRows":
            uc_inst.reg_write(A.UC_ARM_REG_R0, ROWS_ADDR)
            trace.append({"name": name, "args": [r0, r1, r2], "ret": ROWS_ADDR})
        elif name == "Flag_CheckEventBit":
            ret = 1 if r0 in scenario.set_flags else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0], "ret": ret})
        elif name == "QcSave_CountCompleted":
            ret = scenario.completed & 0xFFFFFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "ret": ret})
        elif name == "QcProgress_Get14":
            ret = scenario.progress_14 & 0xFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "ret": ret})
        elif name == "QcProgress_Get16":
            ret = scenario.progress_16 & 0xFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "ret": ret})
        elif name == "QcProgress_Get18":
            ret = scenario.progress_18 & 0xFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "ret": ret})
        elif name == "QcProgress_Get1a":
            ret = scenario.progress_1a & 0xFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "ret": ret})
        elif name == "Random_Range":
            ret = ((scenario.rand_seed + rand_calls * 17) % r0) if r0 > 0 else 0
            rand_calls += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0], "ret": ret})
        elif name == "AsdMem_Free":
            freed_ptr = r0
            trace.append({"name": name, "args": [r0]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, STATE_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.block & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, CONTEXT_ADDR)
    uc.reg_write(A.UC_ARM_REG_R3, scenario.selected & 0xFFFFFFFF)
    uc.mem_write(
        SP_INIT,
        struct.pack(
            "<Iii",
            scenario.ext_offset & 0xFFFFFFFF,
            scenario.min_index,
            scenario.max_index,
        ),
    )

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    state_after = bytes(uc.mem_read(STATE_ADDR, STATE_SIZE))
    slots_off = scenario.block * 0x50 + 0x10
    slots = list(struct.unpack_from("<20i", state_after, slots_off))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "freed_ptr": freed_ptr,
        "trace": trace,
        "state_bytes": state_after,
        "slots": slots,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_size"] == b["allocated_size"]
        and a["freed_ptr"] == b["freed_ptr"]
        and a["trace"] == b["trace"]
        and a["state_bytes"] == b["state_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    base_rows = (
        RowSpec(value=1, flag=0, quantity=10),
        RowSpec(value=2, flag=101, quantity=20),  # skipped if flag 101 set
        RowSpec(value=3, flag=0, quantity=15),    # type 3: strictly inside (min, max)
        RowSpec(value=4, flag=0, quantity=25),    # type 4: strictly inside (min, max)
        RowSpec(value=5, flag=0, quantity=30),    # type 5: strictly inside (min, max)
        RowSpec(value=99, flag=0, quantity=0),    # skipped: quantity == 0
        RowSpec(value=7, flag=0, quantity=40),    # target_index candidate
        RowSpec(value=8, flag=0, quantity=35),
        RowSpec(value=9, flag=0, quantity=50),
    )
    scenarios = [
        Scenario(
            label="block0_explicit_select_with_target",
            category=2,
            target_index=7,
            block=0,
            selected=5,
            ext_offset=0,
            min_index=2,
            max_index=10,
            rows=base_rows,
            set_flags=frozenset({101}),
            completed=45,
            progress_14=120,
            progress_16=0,
            progress_18=0,
            progress_1a=0,
            rand_seed=11,
        ),
        Scenario(
            label="block1_auto_budget_low_val",
            category=1,
            target_index=0,
            block=1,
            selected=-1,
            ext_offset=0,
            min_index=1,
            max_index=4,
            rows=base_rows,
            set_flags=frozenset(),
            completed=80,
            progress_14=0,
            progress_16=8,
            progress_18=0,
            progress_1a=0,
            rand_seed=23,
        ),
        Scenario(
            label="block2_high_budget_capped",
            category=3,
            target_index=999,
            block=2,
            selected=-1,
            ext_offset=0x10,
            min_index=3,
            max_index=15,
            rows=base_rows,
            set_flags=frozenset({101}),
            completed=300,
            progress_14=0,
            progress_16=0,
            progress_18=600,
            progress_1a=0,
            rand_seed=19,
        ),
        Scenario(
            label="block3_empty_rows",
            category=0,
            target_index=0,
            block=3,
            selected=-1,
            ext_offset=0,
            min_index=0,
            max_index=19,
            rows=(),
            set_flags=frozenset(),
            completed=100,
            progress_14=0,
            progress_16=0,
            progress_18=0,
            progress_1a=250,
            rand_seed=5,
        ),
        Scenario(
            label="block4_default_budget",
            category=4,
            target_index=0,
            block=4,
            selected=-1,
            ext_offset=0,
            min_index=0,
            max_index=2,
            rows=base_rows,
            set_flags=frozenset(),
            completed=200,
            progress_14=200,
            progress_16=200,
            progress_18=200,
            progress_1a=200,
            rand_seed=19,
        ),
    ]
    for idx in range(extra_cases):
        row_n = rng.randint(4, 10)
        rows = tuple(
            RowSpec(
                value=rng.choice([1, 2, 3, 4, 5, 6, 7, 10]),
                flag=rng.choice([0, 101, 202]),
                quantity=rng.randint(0, 60),
            )
            for _ in range(row_n)
        )
        min_idx = rng.randint(0, 6)
        max_idx = rng.randint(min_idx, 19)
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                category=rng.randint(0, 5),
                target_index=rng.choice([0, 7, 10]),
                block=rng.randint(0, 3),
                selected=rng.choice([-1, -1, 3, 8]),
                ext_offset=rng.choice([0, 0x08, 0x10]),
                min_index=min_idx,
                max_index=max_idx,
                rows=rows,
                set_flags=frozenset({101}),
                completed=rng.randint(0, 400),
                progress_14=rng.randint(0, 800),
                progress_16=rng.randint(0, 800),
                progress_18=rng.randint(0, 800),
                progress_1a=rng.randint(0, 800),
                rand_seed=rng.randint(1, 1000),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 2,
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
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        expected_alloc = len(scenario.rows) * 8
        layout_ok = (
            orig["allocated_size"] == expected_alloc
            and cand["allocated_size"] == expected_alloc
            and orig["freed_ptr"] == ALLOC_ADDR
            and cand["freed_ptr"] == ALLOC_ADDR
            and len(cand["slots"]) == 20
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "block": scenario.block,
                "selected": scenario.selected,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "callee_count": len(orig["trace"]),
                "r0": cand["r0"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_slot_init",
            "slots[i] = -2;",
            "slots[i] = -1;",
            scenarios[0],
        ),
        (
            "wrong_target_pin_clear",
            "out[i].quantity = 0u;",
            "out[i].quantity = 1u;",
            scenarios[0],
        ),
        (
            "wrong_budget_cap",
            "if (budget > 0x50) {\n        budget = 0x50;\n    }",
            "if (budget > 0x40) {\n        budget = 0x40;\n    }",
            scenarios[2],
        ),
        (
            "wrong_type_filter",
            "if (type == 3 || type == 4 || type == 5)",
            "if (type == 3 || type == 4)",
            scenarios[1],
        ),
        (
            "wrong_weighted_draw_sub",
            "rem -= static_cast<s32>(entry->quantity);",
            "/* rem unchanged */",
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
            "reason": "Two callers at 0x003816C8 (0x003816A0) and 0x00381B9C (0x00381B68); 7-arg ABI, 20-slot block initialization, target pinning, budget switch/cap, weighted random selection, and type 3/4/5 range filtering are verified directly.",
        },
        "limitations": [
            "All eleven extern callees (QcTable_GetRowCount, AsdMem_AllocAlign, QcTable_GetRows, Flag_CheckEventBit, QcSave_CountCompleted, QcProgress_Get14/16/18/1a, Random_Range, and AsdMem_Free) are stubbed at their code.bin VAs with deterministic memory/return effects and argument tracing.",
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
    parser.add_argument("--cases", type=int, default=2)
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
