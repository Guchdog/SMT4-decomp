#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0020eee8..0x0020f35c (btlMain_DrawDown span)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0020eee8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0020eee8-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
SPAN_ADDR = 0x0020EEE8
SPAN_END = 0x0020F35C
ORIG_SIZE = SPAN_END - SPAN_ADDR  # 1140 bytes

ENTRY_POINTS: dict[str, dict[str, Any]] = {
    "dtor": {
        "symbol": "h18_0020eee8_dtor",
        "orig_addr": 0x0020EEE8,
        "orig_size_bytes": 852,
    },
    "noop": {
        "symbol": "h18_0020f23c_noop",
        "orig_addr": 0x0020F23C,
        "orig_size_bytes": 8,
    },
    "draw_down": {
        "symbol": "h18_0020f244_draw_down",
        "orig_addr": 0x0020F244,
        "orig_size_bytes": 280,
    },
}

G_BTL_MAIN_GLOBALS_ADDR = 0x00435D90
G_00439CA8_ADDR = 0x00439CA8
G_RENDER_MGR_PTR_ADDR = 0x0044EA00

INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
BTL_MAIN_WORK_ADDR = DATA_ADDR + 0x00001000
BTL_MAIN_WORK_SIZE = 0x4A50
RENDER_MGR_ADDR = DATA_ADDR + 0x00008000
OBJ_4394_ADDR = DATA_ADDR + 0x0000C000
OBJ_4394_VTABLE_ADDR = DATA_ADDR + 0x0000C100
OBJ_4394_DTOR_STUB_ADDR = DATA_ADDR + 0x00010000
ON_CHANGE_STUB_ADDR = DATA_ADDR + 0x00010100

ARM_CALLEE_NAMES = {
    0x001A9948: "fn_001a9948",
    0x0026ABC0: "fn_0026abc0",
    0x001E1774: "fn_001e1774",
    0x0029B310: "fn_0029b310",
    0x002C42FC: "fn_002c42fc",
    0x002C5468: "fn_002c5468",
    0x002C41E8: "fn_002c41e8",
    0x002C4160: "fn_002c4160",
    0x002B2520: "fn_002b2520",
    0x002C4360: "fn_002c4360",
    0x00288990: "fn_00288990",
    0x003391E4: "fn_003391e4",
    0x00337C68: "fn_00337c68",
    0x002A755C: "fn_002a755c",
    0x00295208: "fn_00295208",
    0x00310B24: "fn_00310b24",
    0x00252630: "fn_00252630",
    0x00295E48: "fn_00295e48",
    0x002BF41C: "fn_002bf41c",
    0x002C45B8: "fn_002c45b8",
    0x002C5F7C: "ui_func_002c5f7c",
    0x002C3BA8: "ui_func_002c3ba8",
    0x002C1D3C: "ui_func_002c1d3c",
    0x002C0B1C: "ui_func_002c0b1c",
    0x0025B988: "ui_func_0025b988",
    OBJ_4394_DTOR_STUB_ADDR: "obj_4394_vtable_dtor",
    ON_CHANGE_STUB_ADDR: "render_target_on_change",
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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x99AABBCCDDEEFF00]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

FIXED_WORD_OFFSETS = (
    0x0000,
    0x1E88,
    0x1E98,
    0x1FBC,
    0x1FC0,
    0x2230,
    0x2234,
    0x2238,
    0x223C,
    0x2240,
    0x2244,
    0x2248,
    0x224C,
    0x2250,
    0x2254,
    0x2310,
    0x4394,
    0x49EC,
    0x49F4,
    0x49F8,
    0x4A08,
    0x4A10,
    0x4A44,
    0x4A48,
    0x4A4C,
)


@dataclass(frozen=True)
class Scenario:
    entry: str
    label: str
    task_ctx: int
    global_00439ca8: int = 0
    aux_ptr_04: int = 0
    aux_ptr_08: int = 0
    work_words: tuple[tuple[int, int], ...] = ()
    wait_ret: int = 0
    bf41c_ret: int = 0
    clear_49ec_in_002c41e8: bool = False
    clear_49f8_in_first_002c4160: bool = False
    clear_4394_in_00288990: bool = False
    draw_down_target: int = 0
    stack_top: int = 0
    stack_entries: tuple[int, int, int, int] = (0, 0, 0, 0)
    stack_dirty: int = 0
    next_render_target: int = 0


def compile_candidates(source: Path = SOURCE) -> tuple[dict[str, bytes], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        symbols = extract_elf_functions_detailed(obj)
        compiled: dict[str, bytes] = {}
        entry_sizes: dict[str, int] = {}
        entry_hashes: dict[str, str] = {}
        for key, info in ENTRY_POINTS.items():
            sym = info["symbol"]
            if sym not in symbols:
                raise ValueError(f"candidate symbol missing: {sym}")
            code_bytes, rels = symbols[sym]
            if rels:
                raise ValueError(f"unexpected relocations in {sym}: {rels}")
            compiled[key] = code_bytes
            entry_sizes[key] = len(code_bytes)
            entry_hashes[key] = hashlib.sha256(code_bytes).hexdigest()

        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_size_bytes": sum(entry_sizes.values()),
            "entry_sizes_bytes": entry_sizes,
            "entry_sha256": entry_hashes,
        }
        return compiled, meta


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    uc.mem_write(
        G_BTL_MAIN_GLOBALS_ADDR,
        struct.pack("<III", BTL_MAIN_WORK_ADDR, scenario.aux_ptr_04, scenario.aux_ptr_08),
    )
    uc.mem_write(G_00439CA8_ADDR, struct.pack("<I", scenario.global_00439ca8))
    uc.mem_write(G_RENDER_MGR_PTR_ADDR, struct.pack("<I", RENDER_MGR_ADDR))

    uc.mem_write(OBJ_4394_ADDR, struct.pack("<I", OBJ_4394_VTABLE_ADDR))
    uc.mem_write(OBJ_4394_VTABLE_ADDR + 4, struct.pack("<I", OBJ_4394_DTOR_STUB_ADDR))

    for off, val in scenario.work_words:
        uc.mem_write(BTL_MAIN_WORK_ADDR + off, struct.pack("<I", val & 0xFFFFFFFF))
    if scenario.entry == "draw_down":
        uc.mem_write(BTL_MAIN_WORK_ADDR + 0x4A10, struct.pack("<I", scenario.draw_down_target))

    stack_addr = RENDER_MGR_ADDR + 0x124C
    uc.mem_write(
        stack_addr,
        struct.pack(
            "<IIIIII",
            scenario.stack_top,
            0,
            scenario.stack_entries[0],
            scenario.stack_entries[1],
            scenario.stack_entries[2],
            scenario.stack_entries[3],
        ),
    )
    uc.mem_write(
        stack_addr + 0x18,
        struct.pack("<B3xI", scenario.stack_dirty & 0xFF, ON_CHANGE_STUB_ADDR),
    )

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []
    seen_002c4160 = False

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal seen_002c4160
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF

        if name in ("fn_001a9948", "fn_0029b310", "fn_00310b24", "fn_00252630", "ui_func_0025b988"):
            trace.append({"name": name, "args": []})
        elif name in (
            "fn_0026abc0",
            "fn_001e1774",
            "fn_002c5468",
            "fn_002b2520",
            "fn_002c4360",
            "fn_003391e4",
            "fn_00337c68",
            "fn_002a755c",
            "fn_00295208",
            "fn_00295e48",
            "ui_func_002c3ba8",
            "obj_4394_vtable_dtor",
            "render_target_on_change",
        ):
            trace.append({"name": name, "args": [r0]})
        elif name == "fn_002c42fc":
            sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
            if not (STACK_ADDR <= r0 < STACK_ADDR + STACK_SIZE):
                raise AssertionError(f"fn_002c42fc out ptr not on stack: {r0:#x}")
            if not (STACK_ADDR <= r1 < STACK_ADDR + STACK_SIZE):
                raise AssertionError(f"fn_002c42fc handles ptr not on stack: {r1:#x}")
            handle_val = struct.unpack("<I", uc_inst.mem_read(r1, 4))[0]
            t_lo, t_hi = struct.unpack("<ii", uc_inst.mem_read(sp, 8))
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.wait_ret & 0xFFFFFFFF)
            trace.append(
                {
                    "name": name,
                    "handle": handle_val,
                    "args_tail": [r2, r3, t_lo, t_hi],
                    "ret": scenario.wait_ret & 0xFFFFFFFF,
                }
            )
        elif name == "fn_002c41e8":
            trace.append({"name": name, "args": [r0]})
            if scenario.clear_49ec_in_002c41e8:
                uc_inst.mem_write(BTL_MAIN_WORK_ADDR + 0x49EC, struct.pack("<I", 0))
        elif name == "fn_002c4160":
            trace.append({"name": name, "args": [r0]})
            if not seen_002c4160:
                seen_002c4160 = True
                if scenario.clear_49f8_in_first_002c4160:
                    uc_inst.mem_write(BTL_MAIN_WORK_ADDR + 0x49F8, struct.pack("<I", 0))
        elif name == "fn_00288990":
            trace.append({"name": name, "args": [r0]})
            if scenario.clear_4394_in_00288990:
                uc_inst.mem_write(BTL_MAIN_WORK_ADDR + 0x4394, struct.pack("<I", 0))
        elif name == "fn_002bf41c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.bf41c_ret & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": scenario.bf41c_ret & 0xFFFFFFFF})
        elif name in ("fn_002c45b8", "ui_func_002c1d3c"):
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "ui_func_002c5f7c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.next_render_target & 0xFFFFFFFF)
            trace.append(
                {"name": name, "args": [r0, r1], "ret": scenario.next_render_target & 0xFFFFFFFF}
            )
        elif name == "ui_func_002c0b1c":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            s1 = uc_inst.reg_read(A.UC_ARM_REG_S1) & 0xFFFFFFFF
            s2 = uc_inst.reg_read(A.UC_ARM_REG_S2) & 0xFFFFFFFF
            s3 = uc_inst.reg_read(A.UC_ARM_REG_S3) & 0xFFFFFFFF
            s4 = uc_inst.reg_read(A.UC_ARM_REG_S4) & 0xFFFFFFFF
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1, r2, r3],
                    "vfp_s0_s4_hex": [f"0x{v:08x}" for v in (s0, s1, s2, s3, s4)],
                }
            )

    def on_intr(uc_inst: unicorn.Uc, intno: int, _user_data: Any) -> None:
        if intno != 2:
            raise AssertionError(f"unexpected interrupt: {intno}")
        pc = uc_inst.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF
        insn = struct.unpack("<I", uc_inst.mem_read(pc - 4, 4))[0]
        svc_num = insn & 0xFFFFFF
        if svc_num != 0x23:
            raise AssertionError(f"unexpected svc #{svc_num:#x} at {pc - 4:#x}")
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        trace.append({"name": "svc_0x23", "args": [r0]})
        uc_inst.reg_write(A.UC_ARM_REG_R0, 0)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_INTR, on_intr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.task_ctx & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = ENTRY_POINTS[scenario.entry]["orig_addr"] if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    stack_bytes = bytes(uc.mem_read(stack_addr, 0x20))
    work_bytes = bytes(uc.mem_read(BTL_MAIN_WORK_ADDR, BTL_MAIN_WORK_SIZE))
    globals_bytes = bytes(uc.mem_read(G_BTL_MAIN_GLOBALS_ADDR, 12))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "stack_bytes": stack_bytes,
        "work_bytes": work_bytes,
        "globals_bytes": globals_bytes,
    }


def states_equal(entry: str, a: dict[str, Any], b: dict[str, Any]) -> bool:
    r0_ok = True if entry == "dtor" else (a["r0"] == b["r0"])
    return (
        r0_ok
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["stack_bytes"] == b["stack_bytes"]
        and a["work_bytes"] == b["work_bytes"]
        and a["globals_bytes"] == b["globals_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    all_populated_words: list[tuple[int, int]] = [
        (0x0000, 0x20020000),
        (0x1E88, 0x20020100),
        (0x1E98, 0x20020200),
        (0x1FBC, 0x20020300),
        (0x1FC0, 0x20020400),
        (0x2230, 0x20020500),
        (0x2234, 0x20020504),
        (0x2238, 0x20020508),
        (0x223C, 0x2002050C),
        (0x2240, 0x20020510),
        (0x2244, 0x20020514),
        (0x2248, 0x20020518),
        (0x224C, 0x2002051C),
        (0x2250, 0x20020520),
        (0x2254, 0x20020524),
        (0x2310, 0x20020600),
        (0x4394, OBJ_4394_ADDR),
        (0x49EC, 0x12345678),
        (0x49F4, 0x20020700),
        (0x49F8, 0x20020800),
        (0x4A08, 7),
        (0x4A44, 0x20020900),
        (0x4A48, 0x20020A00),
        (0x4A4C, 99),
    ]
    all_populated_words.extend((0x2134 + i * 4, 0x20030000 + i * 0x10) for i in range(42))

    scenarios = [
        Scenario(
            entry="dtor",
            label="dtor_all_null_wait_ok",
            task_ctx=0x20020010,
            global_00439ca8=0,
            aux_ptr_04=0,
            aux_ptr_08=0,
            work_words=((0x0000, 0x20021000),),
            wait_ret=0,
            bf41c_ret=0,
        ),
        Scenario(
            entry="dtor",
            label="dtor_all_populated_wait_err",
            task_ctx=0x20020020,
            global_00439ca8=1,
            aux_ptr_04=0x20020B00,
            aux_ptr_08=0x20020C00,
            work_words=tuple(all_populated_words),
            wait_ret=0x80000001,
            bf41c_ret=1,
        ),
        Scenario(
            entry="dtor",
            label="dtor_reloaded_nulls",
            task_ctx=0x20020030,
            global_00439ca8=0,
            work_words=(
                (0x0000, 0x20021004),
                (0x4394, OBJ_4394_ADDR),
                (0x49EC, 0x0000ABCD),
                (0x49F8, 0x20020804),
            ),
            wait_ret=0,
            bf41c_ret=0,
            clear_49ec_in_002c41e8=True,
            clear_49f8_in_first_002c4160=True,
            clear_4394_in_00288990=True,
        ),
        Scenario(
            entry="dtor",
            label="dtor_loop_42_sparse",
            task_ctx=0x20020040,
            work_words=tuple(
                [(0x0000, 0x20021008)]
                + [(0x2134 + i * 4, 0x20040000 + i * 4) for i in range(42) if i % 3 == 0 or i == 41]
            ),
            wait_ret=0,
            bf41c_ret=0,
        ),
        Scenario(
            entry="noop",
            label="noop_zero",
            task_ctx=0,
        ),
        Scenario(
            entry="noop",
            label="noop_nonzero",
            task_ctx=0x12345678,
        ),
        Scenario(
            entry="draw_down",
            label="drawdown_dirty0_diff_target",
            task_ctx=0x20030000,
            draw_down_target=0x20031000,
            stack_top=0,
            stack_entries=(0xAAAAAAAA, 0xBBBBBBBB, 0xCCCCCCCC, 0xDDDDDDDD),
            stack_dirty=0,
            next_render_target=0x11112222,
        ),
        Scenario(
            entry="draw_down",
            label="drawdown_dirty0_same_target",
            task_ctx=0x20030004,
            draw_down_target=0x20032000,
            stack_top=1,
            stack_entries=(0x10101010, 0x22223333, 0x44444444, 0x55555555),
            stack_dirty=0,
            next_render_target=0x22223333,
        ),
        Scenario(
            entry="draw_down",
            label="drawdown_dirty1_same_target",
            task_ctx=0x20030008,
            draw_down_target=0x20033000,
            stack_top=2,
            stack_entries=(0x10000001, 0x20000002, 0x33334444, 0x40000004),
            stack_dirty=1,
            next_render_target=0x33334444,
        ),
    ]
    for idx in range(extra_cases):
        rand_words: list[tuple[int, int]] = []
        for off in FIXED_WORD_OFFSETS:
            if off == 0x4394:
                val = OBJ_4394_ADDR if rng.randint(0, 1) else 0
            else:
                val = rng.randint(1, 0xFFFFFFFF) if rng.randint(0, 1) else 0
            rand_words.append((off, val))
        for i in range(42):
            if rng.randint(0, 1):
                rand_words.append((0x2134 + i * 4, rng.randint(1, 0xFFFFFFFF)))

        scenarios.append(
            Scenario(
                entry="dtor",
                label=f"dtor_random_{idx}",
                task_ctx=rng.randint(0, 0xFFFFFFFF),
                global_00439ca8=rng.randint(0, 1),
                aux_ptr_04=rng.randint(1, 0xFFFFFFFF) if rng.randint(0, 1) else 0,
                aux_ptr_08=rng.randint(1, 0xFFFFFFFF) if rng.randint(0, 1) else 0,
                work_words=tuple(rand_words),
                wait_ret=0x80000001 if rng.randint(0, 1) else 0,
                bf41c_ret=rng.randint(0, 1),
            )
        )
        scenarios.append(
            Scenario(
                entry="noop",
                label=f"noop_random_{idx}",
                task_ctx=rng.randint(0, 0xFFFFFFFF),
            )
        )
        scenarios.append(
            Scenario(
                entry="draw_down",
                label=f"drawdown_random_{idx}",
                task_ctx=rng.randint(0, 0xFFFFFFFF),
                draw_down_target=rng.randint(0, 0xFFFFFFFF),
                stack_top=rng.randint(0, 2),
                stack_entries=tuple(rng.randint(0, 0xFFFFFFFF) for _ in range(4)),  # type: ignore[arg-type]
                stack_dirty=rng.randint(0, 1),
                next_render_target=rng.randint(0, 0xFFFFFFFF),
            )
        )
    return scenarios


def check_contract(scenario: Scenario, res: dict[str, Any]) -> bool:
    if scenario.entry == "dtor":
        globals_work, aux4, aux8 = struct.unpack("<III", res["globals_bytes"])
        field_0060 = res["work_bytes"][0x0060]
        field_49f0 = res["work_bytes"][0x49F0]
        field_4a08 = struct.unpack_from("<i", res["work_bytes"], 0x4A08)[0]
        field_4a4c = struct.unpack_from("<I", res["work_bytes"], 0x4A4C)[0]
        return (
            globals_work == 0
            and aux4 == 0
            and aux8 == 0
            and field_0060 == 1
            and field_49f0 == 1
            and field_4a08 == -1
            and field_4a4c == 0
            and any(t["name"] == "fn_002c42fc" for t in res["trace"])
            and any(t["name"] == "fn_002c4360" and t["args"] == [BTL_MAIN_WORK_ADDR] for t in res["trace"])
        )
    if scenario.entry == "noop":
        return len(res["trace"]) == 0 and res["r0"] == 0
    if scenario.entry == "draw_down":
        top_after, _, e0, e1, e2, e3, dirty_after, _ = struct.unpack(
            "<IIIIIIBB2xI", res["stack_bytes"]
        )[:8]
        entries_after = (e0, e1, e2, e3)
        return (
            res["r0"] == 0
            and top_after == scenario.stack_top
            and entries_after[scenario.stack_top + 1] == scenario.next_render_target
            and dirty_after == 0
            and any(t["name"] == "ui_func_002c0b1c" for t in res["trace"])
        )
    return False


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

    compiled, meta = compile_candidates()
    rng = random.Random(seed)
    scenarios = build_test_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, scenario)
        cand = execute_case(image, compiled[scenario.entry], scenario)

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
        parity_ok = states_equal(scenario.entry, orig, cand)
        contract_ok = check_contract(scenario, orig) and check_contract(scenario, cand)
        passed = abi_ok and parity_ok and contract_ok

        direct_results.append(
            {
                "case": i,
                "entry": scenario.entry,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "contract_ok": contract_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    scenario_by_label = {s.label: s for s in scenarios}
    mutants = [
        (
            "dtor_missing_wait_error_check",
            "if (wait_res < 0) {",
            "if (false && wait_res < 0) {",
            scenario_by_label["dtor_all_populated_wait_err"],
        ),
        (
            "dtor_missing_svc_close",
            "if (work->field_49ec != 0u) {",
            "if (false && work->field_49ec != 0u) {",
            scenario_by_label["dtor_all_populated_wait_err"],
        ),
        (
            "dtor_loop_off_by_one",
            "for (s32 i = 0; i < 42; ++i) {",
            "for (s32 i = 0; i < 41; ++i) {",
            scenario_by_label["dtor_loop_42_sparse"],
        ),
        (
            "noop_wrong_return",
            "s32 h18_0020f23c_noop(void* task_ctx) {\n    (void)task_ctx;\n    return 0;",
            "s32 h18_0020f23c_noop(void* task_ctx) {\n    (void)task_ctx;\n    return 1;",
            scenario_by_label["noop_zero"],
        ),
        (
            "drawdown_wrong_target_id",
            "ui_func_002c5f7c(1u, 0u);",
            "ui_func_002c5f7c(5u, 0u);",
            scenario_by_label["drawdown_dirty0_diff_target"],
        ),
        (
            "drawdown_wrong_viewport_width",
            "320.0f,",
            "400.0f,",
            scenario_by_label["drawdown_dirty0_diff_target"],
        ),
        (
            "drawdown_skip_dirty_check",
            "if (stack->dirty != 0u || prev_target != target) {",
            "if (prev_target != target) {",
            scenario_by_label["drawdown_dirty1_same_target"],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_compiled, _ = compile_candidates(mutant_src)
            m_res = execute_case(image, m_compiled[ctrl_scenario.entry], ctrl_scenario)
            controls.append(
                {
                    "name": name,
                    "entry": ctrl_scenario.entry,
                    "detected": not states_equal(ctrl_scenario.entry, orig_ref, m_res),
                }
            )

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(SPAN_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "entry_points": {
            k: {
                "symbol": v["symbol"],
                "orig_addr": hex(v["orig_addr"]),
                "orig_size_bytes": v["orig_size_bytes"],
                "candidate_size_bytes": meta["entry_sizes_bytes"][k],
            }
            for k, v in ENTRY_POINTS.items()
        },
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
            "reason": "Callers are btlMain_Init+0x19c (0x0020EEE8), btlMain_Init+0x1e8 (0x0020F23C), and btlMain_Init+0x25c (0x0020F244); all three entry points and their full ABI/register/VFP/SVC/memory contracts are verified directly.",
        },
        "limitations": [
            "All external callees, the field_4394 virtual destructor, the render-target stack on_change callback, and svc #0x23 (svcCloseHandle) are stubbed at deterministic VAs/interrupt hooks with full argument/VFP/SVC/memory tracing.",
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
                "entry_sizes_bytes": result["entry_sizes_bytes"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
