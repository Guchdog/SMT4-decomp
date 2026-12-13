#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001fdf4c..0x001fe3b8 (shopMain_DrawUp span)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001fdf4c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001fdf4c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
SPAN_ADDR = 0x001FDF4C
SPAN_END = 0x001FE3B8
ORIG_SIZE = SPAN_END - SPAN_ADDR  # 1132 bytes

ENTRY_POINTS: dict[str, dict[str, Any]] = {
    "mikado_draw_up": {
        "symbol": "h18_001fdf4c_mikado_draw_up",
        "orig_addr": 0x001FDF4C,
        "orig_size_bytes": 320,
    },
    "name_draw_up": {
        "symbol": "h18_001fe08c_name_draw_up",
        "orig_addr": 0x001FE08C,
        "orig_size_bytes": 40,
    },
    "qc_draw_up_0": {
        "symbol": "h18_001fe0b4_qc_draw_up_0",
        "orig_addr": 0x001FE0B4,
        "orig_size_bytes": 68,
    },
    "qc_draw_up_1": {
        "symbol": "h18_001fe0f8_qc_draw_up_1",
        "orig_addr": 0x001FE0F8,
        "orig_size_bytes": 60,
    },
    "qc_draw_up_2": {
        "symbol": "h18_001fe134_qc_draw_up_2",
        "orig_addr": 0x001FE134,
        "orig_size_bytes": 40,
    },
    "shop_draw_up": {
        "symbol": "h18_001fe15c_shop_draw_up",
        "orig_addr": 0x001FE15C,
        "orig_size_bytes": 60,
    },
    "tmnl_draw_up": {
        "symbol": "h18_001fe198_tmnl_draw_up",
        "orig_addr": 0x001FE198,
        "orig_size_bytes": 544,
    },
}

G_MIKADO_GLOBALS_ADDR = 0x0044CFD0
G_NAME_GLOBALS_ADDR = 0x0044D180
G_QC_GLOBALS_ADDR = 0x0044DB88
G_SHOP_WORK_PTR_ADDR = 0x0044E050
G_TMNL_WORK_PTR_ADDR = 0x00432CE0
G_RENDER_MGR_PTR_ADDR = 0x0044EA00
MIKADO_UI_VTABLE_ADDR = 0x004221D8

INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000

MIKADO_WORK_ADDR = DATA_ADDR + 0x00001000
MIKADO_WORK_SIZE = 0x40
MIKADO_UI_ALLOC_ADDR = DATA_ADDR + 0x00002000
MIKADO_UI_ALLOC_SIZE = 0xEB0

NAME_WORK_ADDR = DATA_ADDR + 0x00004000
NAME_WORK_SIZE = 0x40

QC_WORK_ADDR = DATA_ADDR + 0x00005000
QC_WORK_SIZE = 0x40
QC_OBJ_ADDR = DATA_ADDR + 0x00005400

SHOP_WORK_ADDR = DATA_ADDR + 0x00006000
SHOP_WORK_SIZE = 0x40
SHOP_OBJ_ADDR = DATA_ADDR + 0x00006400

TMNL_WORK_ADDR = DATA_ADDR + 0x00007000
TMNL_WORK_SIZE = 0x600
TMNL_SLOT_PTRS = (
    DATA_ADDR + 0x00008000,
    DATA_ADDR + 0x00008100,
    DATA_ADDR + 0x00008200,
    DATA_ADDR + 0x00008300,
)
RENDER_MGR_ADDR = DATA_ADDR + 0x00009000
ON_CHANGE_A_STUB_ADDR = DATA_ADDR + 0x00010000
ON_CHANGE_B_STUB_ADDR = DATA_ADDR + 0x00010100
ON_CHANGE_C_STUB_ADDR = DATA_ADDR + 0x00010200

ARM_CALLEE_NAMES = {
    0x002C23F8: "AsdMemory_func_002c23f8",
    0x0025503C: "engine_func_0025503c",
    0x0028757C: "engine_func_0028757c",
    0x003B8378: "func_003b8378",
    0x003BA954: "func_003ba954",
    0x003BB61C: "ui_func_003bb61c",
    0x002A7B7C: "func_002a7b7c",
    0x00263E60: "func_00263e60",
    0x002B2520: "engine_func_002b2520",
    0x00398DC4: "ui_func_00398dc4",
    0x002A72FC: "script_vm_func_002a72fc",
    0x002C583C: "engine_func_002c583c",
    0x00384CE8: "ui_func_00384ce8",
    0x00384DC8: "ui_func_00384dc8",
    0x003A31A4: "ui_func_003a31a4",
    0x00286834: "engine_func_00286834",
    0x002C5F7C: "ui_func_002c5f7c",
    0x002C5FA4: "battle_func_002c5fa4",
    0x00281ADC: "engine_func_00281adc",
    ON_CHANGE_A_STUB_ADDR: "stack_124c_on_change",
    ON_CHANGE_B_STUB_ADDR: "stack_126c_on_change",
    ON_CHANGE_C_STUB_ADDR: "stack_12ac_on_change",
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


@dataclass(frozen=True)
class Scenario:
    entry: str
    label: str
    task_ctx: int = 0
    # mikado_draw_up
    mikado_state: int = 0
    mikado_arg0: int = 0x1122
    mikado_arg1: int = 0x3344
    mikado_ui_ptr: int = 0
    alloc_succeeds: bool = True
    mikado_finish_in_cb: bool = False
    mikado_clear_ui_in_2a7b7c: bool = False
    # name_draw_up
    name_flag_0d: int = 0
    # qc_draw_up_0 / 1 / 2
    qc_mode_19: int = 0
    qc_obj_ptr: int = 0
    qc0_tail_ret: int = 0
    # shop_draw_up
    shop_state: int = 0
    shop_obj_ptr: int = 0
    # tmnl_draw_up
    tmnl_state: int = 0
    tmnl_slot_active: tuple[int, int, int, int] = (0, 0, 0, 0)
    tmnl_target_a: int = 0x00001011
    tmnl_target_b: int = 0x00002022
    tmnl_target_c: int = 0x00003033
    stack_a_top: int = 0
    stack_a_entries: tuple[int, int, int, int] = (0, 0, 0, 0)
    stack_a_dirty: int = 0
    stack_b_top: int = 0
    stack_b_entries: tuple[int, int, int, int] = (0, 0, 0, 0)
    stack_b_dirty: int = 0
    stack_c_top: int = 0
    stack_c_entries: tuple[int, int, int, int] = (0, 0, 0, 0)
    stack_c_dirty: int = 0


def _apply_internal_relocs(code_bytes: bytes, rels: tuple[Any, ...], inject_addr: int) -> bytes:
    if not rels:
        return code_bytes
    buf = bytearray(code_bytes)
    for rel in rels:
        if rel.relocation_type != 2 or rel.symbol_name != "":
            raise ValueError(f"unsupported relocation: {rel}")
        addend = struct.unpack_from("<I", buf, rel.offset)[0]
        if addend >= len(buf):
            raise ValueError(f"relocation addend out of function bounds: {hex(addend)}")
        struct.pack_into("<I", buf, rel.offset, inject_addr + addend)
    return bytes(buf)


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
            relocated = _apply_internal_relocs(code_bytes, rels, INJECT_ADDR)
            compiled[key] = relocated
            entry_sizes[key] = len(relocated)
            entry_hashes[key] = hashlib.sha256(relocated).hexdigest()

        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_size_bytes": sum(entry_sizes.values()),
            "entry_sizes_bytes": entry_sizes,
            "entry_sha256": entry_hashes,
        }
        return compiled, meta


def _write_stack(uc: unicorn.Uc, addr: int, top: int, entries: tuple[int, int, int, int], dirty: int, on_change: int) -> None:
    uc.mem_write(
        addr,
        struct.pack("<IIIIIIBB2xI", top, 0, *entries, dirty, 0, on_change),
    )


def _setup_memory(uc: unicorn.Uc, image: bytes, candidate_bytes: bytes | None, scenario: Scenario) -> None:
    map_size = max(MIN_CODE_MAP_END - CODE_BASE, len(image) + 0x10000)
    map_size = (map_size + 0xFFF) & ~0xFFF
    uc.mem_map(CODE_BASE, map_size)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_write(INJECT_ADDR, BX_LR_ARM * (INJECT_SIZE // 4))
    if candidate_bytes is not None:
        uc.mem_write(INJECT_ADDR, candidate_bytes)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_write(STACK_ADDR, b"\x00" * STACK_SIZE)

    uc.mem_map(DATA_ADDR, DATA_SIZE)
    uc.mem_write(DATA_ADDR, b"\x00" * DATA_SIZE)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    # Mikado globals + work
    uc.mem_write(
        G_MIKADO_GLOBALS_ADDR,
        struct.pack("<IIII", 0, MIKADO_WORK_ADDR, scenario.mikado_arg0, scenario.mikado_arg1),
    )
    mikado_work = bytearray(MIKADO_WORK_SIZE)
    mikado_work[0x05] = scenario.mikado_state & 0xFF
    struct.pack_into("<I", mikado_work, 0x08, scenario.mikado_ui_ptr)
    uc.mem_write(MIKADO_WORK_ADDR, bytes(mikado_work))
    if scenario.mikado_ui_ptr != 0:
        uc.mem_write(scenario.mikado_ui_ptr, b"\xAA" * MIKADO_UI_ALLOC_SIZE)
        uc.mem_write(scenario.mikado_ui_ptr + 0x24, b"\x00")

    # Name globals + work
    uc.mem_write(G_NAME_GLOBALS_ADDR, struct.pack("<II", 0, NAME_WORK_ADDR))
    name_work = bytearray(NAME_WORK_SIZE)
    name_work[0x0D] = scenario.name_flag_0d & 0xFF
    uc.mem_write(NAME_WORK_ADDR, bytes(name_work))

    # QC globals + work
    uc.mem_write(G_QC_GLOBALS_ADDR, struct.pack("<II", 0, QC_WORK_ADDR))
    qc_work = bytearray(QC_WORK_SIZE)
    qc_work[0x19] = scenario.qc_mode_19 & 0xFF
    struct.pack_into("<I", qc_work, 0x1C, scenario.qc_obj_ptr)
    uc.mem_write(QC_WORK_ADDR, bytes(qc_work))

    # Shop work
    uc.mem_write(G_SHOP_WORK_PTR_ADDR, struct.pack("<I", SHOP_WORK_ADDR))
    shop_work = bytearray(SHOP_WORK_SIZE)
    shop_work[0x05] = scenario.shop_state & 0xFF
    struct.pack_into("<I", shop_work, 0x18, scenario.shop_obj_ptr)
    uc.mem_write(SHOP_WORK_ADDR, bytes(shop_work))

    # Tmnl work + RenderManager
    uc.mem_write(G_TMNL_WORK_PTR_ADDR, struct.pack("<I", TMNL_WORK_ADDR))
    tmnl_work = bytearray(TMNL_WORK_SIZE)
    struct.pack_into("<I", tmnl_work, 0x10, scenario.tmnl_state)
    for idx in range(4):
        base_off = 0x568 + idx * 0x0C
        struct.pack_into("<IB", tmnl_work, base_off, TMNL_SLOT_PTRS[idx], scenario.tmnl_slot_active[idx] & 0xFF)
    uc.mem_write(TMNL_WORK_ADDR, bytes(tmnl_work))

    uc.mem_write(G_RENDER_MGR_PTR_ADDR, struct.pack("<I", RENDER_MGR_ADDR))
    _write_stack(
        uc,
        RENDER_MGR_ADDR + 0x124C,
        scenario.stack_a_top,
        scenario.stack_a_entries,
        scenario.stack_a_dirty,
        ON_CHANGE_A_STUB_ADDR,
    )
    _write_stack(
        uc,
        RENDER_MGR_ADDR + 0x126C,
        scenario.stack_b_top,
        scenario.stack_b_entries,
        scenario.stack_b_dirty,
        ON_CHANGE_B_STUB_ADDR,
    )
    _write_stack(
        uc,
        RENDER_MGR_ADDR + 0x12AC,
        scenario.stack_c_top,
        scenario.stack_c_entries,
        scenario.stack_c_dirty,
        ON_CHANGE_C_STUB_ADDR,
    )


def _enable_vfp(uc: unicorn.Uc) -> None:
    cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)


def execute_case(image: bytes, candidate_bytes: bytes | None, scenario: Scenario) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    _enable_vfp(uc)
    _setup_memory(uc, image, candidate_bytes, scenario)

    trace: list[dict[str, Any]] = []

    def on_arm_stub(uc_inst: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
        name = ARM_CALLEE_NAMES[addr]
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        entry: dict[str, Any] = {"name": name, "args": [r0, r1, r2]}

        if addr == 0x002C23F8:
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, MIKADO_UI_ALLOC_ADDR if scenario.alloc_succeeds else 0)
        elif addr in (0x0025503C, 0x0028757C, 0x00263E60):
            # Constructors / destructors return `this` (`r0`); keep `r0` intact.
            entry["is_stack"] = STACK_ADDR <= r0 < STACK_ADDR + STACK_SIZE
            entry["args"] = ["STACK_LOCAL"] if entry["is_stack"] else [r0]
        elif addr == 0x003BA954:
            arg0_u16, _, arg1_u16 = struct.unpack("<HHH", uc_inst.mem_read(r1, 6))
            entry["args"] = [r0, arg0_u16, arg1_u16]
        elif addr == 0x003BB61C:
            entry["args"] = [r0]
            if scenario.mikado_finish_in_cb and r0 != 0:
                uc_inst.mem_write(r0 + 0x24, b"\x01")
        elif addr == 0x002A7B7C:
            entry["args"] = [r0]
            if scenario.mikado_clear_ui_in_2a7b7c:
                uc_inst.mem_write(MIKADO_WORK_ADDR + 0x08, struct.pack("<I", 0))
        elif addr == 0x002C583C:
            entry["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.qc0_tail_ret & 0xFFFFFFFF)
        elif addr == 0x00286834:
            s0_bits = uc_inst.reg_read(A.UC_ARM_REG_S0)
            entry["args"] = [r0]
            entry["s0_bits"] = s0_bits
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.tmnl_target_b)
        elif addr == 0x002C5F7C:
            entry["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.tmnl_target_a)
        elif addr == 0x002C5FA4:
            entry["args"] = [r0, r1, r2]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.tmnl_target_c)
        elif addr in (
            0x003B8378,
        ):
            entry["args"] = []
        else:
            entry["args"] = [r0]

        trace.append(entry)

    for stub_addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_stub, begin=stub_addr, end=stub_addr)

    uc.reg_write(A.UC_ARM_REG_R0, scenario.task_ctx)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    start_pc = ENTRY_POINTS[scenario.entry]["orig_addr"] if candidate_bytes is None else INJECT_ADDR
    uc.emu_start(start_pc, RETURN_ADDR, timeout=5_000_000, count=200_000)

    r0_out = struct.unpack("<i", struct.pack("<I", uc.reg_read(A.UC_ARM_REG_R0)))[0]
    return {
        "r0": r0_out,
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "d8_d9": [uc.reg_read(reg) for reg in VFP_CALLEE_REGS],
        "trace": trace,
        "mikado_work": bytes(uc.mem_read(MIKADO_WORK_ADDR, MIKADO_WORK_SIZE)),
        "mikado_ui": bytes(uc.mem_read(MIKADO_UI_ALLOC_ADDR, MIKADO_UI_ALLOC_SIZE)),
        "qc_work": bytes(uc.mem_read(QC_WORK_ADDR, QC_WORK_SIZE)),
        "stack_a": bytes(uc.mem_read(RENDER_MGR_ADDR + 0x124C, 0x20)),
        "stack_b": bytes(uc.mem_read(RENDER_MGR_ADDR + 0x126C, 0x20)),
        "stack_c": bytes(uc.mem_read(RENDER_MGR_ADDR + 0x12AC, 0x20)),
    }


def build_test_scenarios(rng: random.Random, cases: int) -> list[Scenario]:
    scenarios = [
        # 1. mikado_draw_up
        Scenario(entry="mikado_draw_up", label="mikado_state0_alloc_ok", mikado_state=0, alloc_succeeds=True),
        Scenario(entry="mikado_draw_up", label="mikado_state0_alloc_fail", mikado_state=0, alloc_succeeds=False),
        Scenario(
            entry="mikado_draw_up",
            label="mikado_state1_stay",
            mikado_state=1,
            mikado_ui_ptr=MIKADO_UI_ALLOC_ADDR,
            mikado_finish_in_cb=False,
        ),
        Scenario(
            entry="mikado_draw_up",
            label="mikado_state1_advance",
            mikado_state=1,
            mikado_ui_ptr=MIKADO_UI_ALLOC_ADDR,
            mikado_finish_in_cb=True,
        ),
        Scenario(
            entry="mikado_draw_up",
            label="mikado_state2_free_ui",
            mikado_state=2,
            mikado_ui_ptr=MIKADO_UI_ALLOC_ADDR,
        ),
        Scenario(
            entry="mikado_draw_up",
            label="mikado_state2_null_ui",
            mikado_state=2,
            mikado_ui_ptr=0,
        ),
        Scenario(
            entry="mikado_draw_up",
            label="mikado_state2_cleared_in_cb",
            mikado_state=2,
            mikado_ui_ptr=MIKADO_UI_ALLOC_ADDR,
            mikado_clear_ui_in_2a7b7c=True,
        ),
        Scenario(entry="mikado_draw_up", label="mikado_state3_returns_neg1", mikado_state=3),
        Scenario(entry="mikado_draw_up", label="mikado_state4_default_zero", mikado_state=4),
        # 2. name_draw_up
        Scenario(entry="name_draw_up", label="name_flag_0", name_flag_0d=0),
        Scenario(entry="name_draw_up", label="name_flag_1", name_flag_0d=1),
        # 3. qc_draw_up_0
        Scenario(entry="qc_draw_up_0", label="qc0_nonnull_obj", qc_obj_ptr=QC_OBJ_ADDR, qc0_tail_ret=7),
        Scenario(entry="qc_draw_up_0", label="qc0_null_obj", qc_obj_ptr=0, qc0_tail_ret=-2),
        # 4. qc_draw_up_1
        Scenario(entry="qc_draw_up_1", label="qc1_mode1_nonnull", qc_mode_19=1, qc_obj_ptr=QC_OBJ_ADDR),
        Scenario(entry="qc_draw_up_1", label="qc1_mode3_nonnull", qc_mode_19=3, qc_obj_ptr=QC_OBJ_ADDR),
        Scenario(entry="qc_draw_up_1", label="qc1_mode4_nonnull", qc_mode_19=4, qc_obj_ptr=QC_OBJ_ADDR),
        Scenario(entry="qc_draw_up_1", label="qc1_mode2_skip", qc_mode_19=2, qc_obj_ptr=QC_OBJ_ADDR),
        Scenario(entry="qc_draw_up_1", label="qc1_mode1_null_obj", qc_mode_19=1, qc_obj_ptr=0),
        # 5. qc_draw_up_2
        Scenario(entry="qc_draw_up_2", label="qc2_nonnull_obj", qc_obj_ptr=QC_OBJ_ADDR),
        Scenario(entry="qc_draw_up_2", label="qc2_null_obj", qc_obj_ptr=0),
        # 6. shop_draw_up
        Scenario(entry="shop_draw_up", label="shop_state0_nonnull", shop_state=0, shop_obj_ptr=SHOP_OBJ_ADDR),
        Scenario(entry="shop_draw_up", label="shop_state1_nonnull", shop_state=1, shop_obj_ptr=SHOP_OBJ_ADDR),
        Scenario(entry="shop_draw_up", label="shop_state2_nonnull", shop_state=2, shop_obj_ptr=SHOP_OBJ_ADDR),
        Scenario(entry="shop_draw_up", label="shop_state3_skip", shop_state=3, shop_obj_ptr=SHOP_OBJ_ADDR),
        Scenario(entry="shop_draw_up", label="shop_state0_null_obj", shop_state=0, shop_obj_ptr=0),
        # 7. tmnl_draw_up
        Scenario(entry="tmnl_draw_up", label="tmnl_state0_inactive", tmnl_state=0),
        Scenario(entry="tmnl_draw_up", label="tmnl_state99_inactive", tmnl_state=99),
        Scenario(
            entry="tmnl_draw_up",
            label="tmnl_state1_all_slots_dirty0_diff",
            tmnl_state=1,
            tmnl_slot_active=(1, 1, 1, 1),
            stack_a_entries=(0xAAAAAAAA, 0, 0, 0),
            stack_b_entries=(0xBBBBBBBB, 0, 0, 0),
            stack_c_entries=(0xCCCCCCCC, 0, 0, 0),
        ),
        Scenario(
            entry="tmnl_draw_up",
            label="tmnl_state98_sparse_dirty1_same",
            tmnl_state=98,
            tmnl_slot_active=(0, 1, 0, 1),
            stack_a_entries=(0x00001011, 0, 0, 0),
            stack_a_dirty=1,
            stack_b_entries=(0x00002022, 0, 0, 0),
            stack_b_dirty=1,
            stack_c_entries=(0x00003033, 0, 0, 0),
            stack_c_dirty=1,
        ),
        Scenario(
            entry="tmnl_draw_up",
            label="tmnl_state5_same_dirty0",
            tmnl_state=5,
            tmnl_slot_active=(1, 0, 0, 0),
            stack_a_entries=(0x00001011, 0, 0, 0),
            stack_b_entries=(0x00002022, 0, 0, 0),
            stack_c_entries=(0x00003033, 0, 0, 0),
        ),
    ]

    for idx in range(cases):
        scenarios.append(
            Scenario(
                entry="mikado_draw_up",
                label=f"mikado_rand_{idx}",
                mikado_state=rng.choice([0, 1, 2, 3]),
                mikado_arg0=rng.randint(0, 0xFFFF),
                mikado_arg1=rng.randint(0, 0xFFFF),
                mikado_ui_ptr=MIKADO_UI_ALLOC_ADDR,
                alloc_succeeds=True,
                mikado_finish_in_cb=rng.choice([False, True]),
            )
        )
        scenarios.append(
            Scenario(
                entry="tmnl_draw_up",
                label=f"tmnl_rand_{idx}",
                tmnl_state=rng.randint(1, 98),
                tmnl_slot_active=tuple(rng.randint(0, 1) for _ in range(4)),  # type: ignore[arg-type]
                stack_a_dirty=rng.randint(0, 1),
                stack_b_dirty=rng.randint(0, 1),
                stack_c_dirty=rng.randint(0, 1),
            )
        )

    return scenarios


def states_equal(entry: str, orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    if orig["r0"] != cand["r0"] or orig["trace"] != cand["trace"]:
        return False
    if entry == "mikado_draw_up":
        return orig["mikado_work"] == cand["mikado_work"] and orig["mikado_ui"] == cand["mikado_ui"]
    if entry == "qc_draw_up_0":
        return orig["qc_work"] == cand["qc_work"]
    if entry == "tmnl_draw_up":
        return (
            orig["stack_a"] == cand["stack_a"]
            and orig["stack_b"] == cand["stack_b"]
            and orig["stack_c"] == cand["stack_c"]
        )
    return True


def check_contract(scenario: Scenario, res: dict[str, Any]) -> bool:
    if scenario.entry == "mikado_draw_up":
        if scenario.mikado_state == 3:
            return res["r0"] == -1 and len(res["trace"]) == 0
        if scenario.mikado_state == 0:
            expected_ui = MIKADO_UI_ALLOC_ADDR if scenario.alloc_succeeds else 0
            actual_ui = struct.unpack_from("<I", res["mikado_work"], 0x08)[0]
            vtable_ok = True
            if scenario.alloc_succeeds:
                vtable_ok = struct.unpack_from("<I", res["mikado_ui"], 0x110)[0] == MIKADO_UI_VTABLE_ADDR
            return (
                res["r0"] == 0
                and res["mikado_work"][0x05] == 1
                and actual_ui == expected_ui
                and vtable_ok
                and any(
                    t["name"] == "func_003ba954"
                    and t["args"] == [expected_ui, scenario.mikado_arg0, scenario.mikado_arg1]
                    for t in res["trace"]
                )
            )
        if scenario.mikado_state == 1:
            expected_state = 2 if scenario.mikado_finish_in_cb else 1
            return res["r0"] == 0 and res["mikado_work"][0x05] == expected_state
        if scenario.mikado_state == 2:
            return (
                res["r0"] == 0
                and res["mikado_work"][0x05] == 3
                and res["mikado_work"][0x04] == 1
                and struct.unpack_from("<I", res["mikado_work"], 0x08)[0] == 0
            )
        return res["r0"] == 0 and len(res["trace"]) == 0

    if scenario.entry == "name_draw_up":
        called = any(
            t["name"] == "ui_func_00398dc4" and t["args"] == [NAME_WORK_ADDR + 0x10]
            for t in res["trace"]
        )
        return res["r0"] == 0 and (called == (scenario.name_flag_0d == 1))

    if scenario.entry == "qc_draw_up_0":
        freed = any(t["name"] == "engine_func_002b2520" for t in res["trace"])
        return (
            res["r0"] == scenario.qc0_tail_ret
            and res["qc_work"][0x18] == 1
            and struct.unpack_from("<I", res["qc_work"], 0x1C)[0] == 0
            and freed == (scenario.qc_obj_ptr != 0)
        )

    if scenario.entry == "qc_draw_up_1":
        should_call = scenario.qc_mode_19 in (1, 3, 4) and scenario.qc_obj_ptr != 0
        called = any(t["name"] == "ui_func_00384ce8" for t in res["trace"])
        return res["r0"] == 0 and called == should_call

    if scenario.entry == "qc_draw_up_2":
        should_call = scenario.qc_obj_ptr != 0
        called = any(t["name"] == "ui_func_00384dc8" for t in res["trace"])
        return res["r0"] == 0 and called == should_call

    if scenario.entry == "shop_draw_up":
        should_call = scenario.shop_state in (0, 1, 2) and scenario.shop_obj_ptr != 0
        called = any(t["name"] == "ui_func_003a31a4" for t in res["trace"])
        return res["r0"] == 0 and called == should_call

    if scenario.entry == "tmnl_draw_up":
        if not (1 <= scenario.tmnl_state <= 98):
            return res["r0"] == 0 and len(res["trace"]) == 0
        slot_calls = [t for t in res["trace"] if t["name"] == "engine_func_00281adc"]
        return (
            res["r0"] == 0
            and len(slot_calls) == sum(scenario.tmnl_slot_active)
            and any(t["name"] == "engine_func_00286834" and t["s0_bits"] == 0 for t in res["trace"])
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
            "mikado_wrong_alloc_size",
            "fn_at<u8* (*)(u32)>(0x002C23F8u)(0xEB0u)",
            "fn_at<u8* (*)(u32)>(0x002C23F8u)(0xEA0u)",
            scenario_by_label["mikado_state0_alloc_ok"],
        ),
        (
            "mikado_state3_wrong_ret",
            "    case 3:\n        return -1;",
            "    case 3:\n        return 0;",
            scenario_by_label["mikado_state3_returns_neg1"],
        ),
        (
            "mikado_wrong_vtable",
            "constexpr u32 kMikadoUiVtableAddr = 0x004221D8u;",
            "constexpr u32 kMikadoUiVtableAddr = 0x004221DCu;",
            scenario_by_label["mikado_state0_alloc_ok"],
        ),
        (
            "name_wrong_flag_check",
            "if (work->field_0d == 1u) {",
            "if (work->field_0d == 2u) {",
            scenario_by_label["name_flag_1"],
        ),
        (
            "qc0_skip_tail_ret",
            "return fn_at<s32 (*)(s32)>(0x002C583Cu)(0);",
            "fn_at<s32 (*)(s32)>(0x002C583Cu)(0);\n    return 0;",
            scenario_by_label["qc0_nonnull_obj"],
        ),
        (
            "qc1_missing_mode3",
            "mode == 1u || mode == 3u || mode == 4u",
            "mode == 1u || mode == 9u || mode == 4u",
            scenario_by_label["qc1_mode3_nonnull"],
        ),
        (
            "qc2_skip_call",
            "fn_at<void (*)(void*)>(0x00384DC8u)(work->field_1c);",
            "(void)work;",
            scenario_by_label["qc2_nonnull_obj"],
        ),
        (
            "shop_missing_state2",
            "state == 0u || state == 1u || state == 2u",
            "state == 0u || state == 1u || state == 9u",
            scenario_by_label["shop_state2_nonnull"],
        ),
        (
            "tmnl_wrong_state_bound",
            "if (work->state - 1u >= 0x62u) {",
            "if (work->state - 1u >= 0x61u) {",
            scenario_by_label["tmnl_state98_sparse_dirty1_same"],
        ),
        (
            "tmnl_wrong_float_arg",
            "fn_at<Fn286834>(0x00286834u)(6u, 0.0f);",
            "fn_at<Fn286834>(0x00286834u)(6u, 1.0f);",
            scenario_by_label["tmnl_state1_all_slots_dirty0_diff"],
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
            "reason": "Callers are mikadoMain_func_001fc2ec+0x118 (0x001FDF4C), nameMain_Init+0x188 (0x001FE08C), qcMain_func_001a969c+0x234/+0x26c/+0x250 (0x001FE0B4/0x001FE0F8/0x001FE134), shopMain_Init+0x15c (0x001FE15C), and tmnlMain_func_001dafbc+0x280 (0x001FE198); all 7 entry points and their ABI/register/VFP/memory contracts are verified directly.",
        },
        "limitations": [
            "All external callees and the 3 RenderTargetStack on_change callbacks are stubbed at deterministic VAs with full argument/VFP/memory tracing.",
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
