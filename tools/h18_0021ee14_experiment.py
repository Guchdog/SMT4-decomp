#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0021ee14..0x0021f39c (shopMain_DrawDown span)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0021ee14_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0021ee14-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
SPAN_ADDR = 0x0021EE14
SPAN_END = 0x0021F39C
ORIG_SIZE = SPAN_END - SPAN_ADDR  # 1416 bytes

ENTRY_POINTS: dict[str, dict[str, Any]] = {
    "map_if_draw_down": {
        "symbol": "h18_0021ee14_map_if_draw_down",
        "orig_addr": 0x0021EE14,
        "orig_size_bytes": 920,
        "void_return": False,
    },
    "name_draw_down_a": {
        "symbol": "h18_0021f1ac_name_draw_down_a",
        "orig_addr": 0x0021F1AC,
        "orig_size_bytes": 24,
        "void_return": True,
    },
    "name_draw_down_b": {
        "symbol": "h18_0021f1c4_name_draw_down_b",
        "orig_addr": 0x0021F1C4,
        "orig_size_bytes": 40,
        "void_return": False,
    },
    "shop_draw_down_a": {
        "symbol": "h18_0021f1ec_shop_draw_down_a",
        "orig_addr": 0x0021F1EC,
        "orig_size_bytes": 24,
        "void_return": True,
    },
    "shop_draw_down_b": {
        "symbol": "h18_0021f204_shop_draw_down_b",
        "orig_addr": 0x0021F204,
        "orig_size_bytes": 60,
        "void_return": False,
    },
    "tmnl_draw_down_a": {
        "symbol": "h18_0021f240_tmnl_draw_down_a",
        "orig_addr": 0x0021F240,
        "orig_size_bytes": 24,
        "void_return": True,
    },
    "tmnl_draw_down_b": {
        "symbol": "h18_0021f258_tmnl_draw_down_b",
        "orig_addr": 0x0021F258,
        "orig_size_bytes": 276,
        "void_return": False,
    },
    "title_draw_down": {
        "symbol": "h18_0021f36c_title_draw_down",
        "orig_addr": 0x0021F36C,
        "orig_size_bytes": 48,
        "void_return": False,
    },
}

G_MAP_IF_WORK_PTR_ADDR = 0x00447A78
G_RENDER_MGR_PTR_ADDR = 0x0044EA00
G_NAME_GLOBALS_ADDR = 0x0044D180
G_SHOP_WORK_PTR_ADDR = 0x0044E050
G_TMNL_WORK_PTR_ADDR = 0x00432CE0
G_TMNL_LABEL_TABLE_ADDR = 0x00432CF8
G_TITLE_WORK_PTR_ADDR = 0x0044E300

INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000

MAP_IF_WORK_ADDR = DATA_ADDR + 0x00001000
MAP_IF_WORK_SIZE = 0xCD00
RENDER_MGR_ADDR = DATA_ADDR + 0x00010000
NAME_WORK_ADDR = DATA_ADDR + 0x00014000
SHOP_WORK_ADDR = DATA_ADDR + 0x00015000
TMNL_WORK_ADDR = DATA_ADDR + 0x00016000
TITLE_WORK_ADDR = DATA_ADDR + 0x00017000
LAYOUT_RECT_ADDR = DATA_ADDR + 0x00018000
VM_ENTRIES_ADDR = DATA_ADDR + 0x00019000
ON_CHANGE_STUB_ADDR = DATA_ADDR + 0x00020000

ARM_CALLEE_NAMES = {
    0x002C5F7C: "ui_func_002c5f7c",
    0x002C3BA8: "ui_func_002c3ba8",
    0x002C1D3C: "ui_func_002c1d3c",
    0x002C0B1C: "ui_func_002c0b1c",
    0x0025B988: "ui_func_0025b988",
    0x002BF6D0: "camp_func_002bf6d0",
    0x0024F7E8: "script_vm_func_0024f7e8",
    0x0024F7A8: "camp_func_0024f7a8",
    0x002F46E4: "func_002f46e4",
    0x002BF460: "ui_func_002bf460",
    0x00250B4C: "func_00250b4c",
    0x002BE77C: "ui_func_002be77c",
    0x00397458: "ui_func_00397458",
    0x003A140C: "shop_func_003a140c",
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


@dataclass(frozen=True)
class Scenario:
    entry: str
    label: str
    task_ctx: int
    # map_if_draw_down
    draw_active: int = 0
    draw_target: int = 0x20028000
    anim_state: int = 0
    anim_timer: int = 0
    area_id: int = 1
    sub_id: int = 2
    rect_x: int = 10
    rect_y: int = 20
    vm_area_ids: tuple[int, ...] = ()
    func_2f46e4_ret: int = 1
    next_target_5_1: int = 0x20029000
    next_target_1_0: int = 0x20029100
    stack_top: int = 0
    stack_entries: tuple[int, int, int, int] = (0x20027000, 0, 0, 0)
    stack_dirty: int = 0
    # name_draw_down
    name_ready_flag: int = 0
    # shop_draw_down
    shop_state: int = 0
    shop_sub_obj: int = 0x2002A000
    # tmnl_draw_down
    tmnl_state: int = 0
    tmnl_label_idx: int = 0
    # title_draw_down
    title_active: int = 0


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
                buf = bytearray(code_bytes)
                for rel in rels:
                    if rel.relocation_type == 2 and rel.symbol_name == "":
                        val = struct.unpack_from("<I", buf, rel.offset)[0]
                        struct.pack_into("<I", buf, rel.offset, (val + INJECT_ADDR) & 0xFFFFFFFF)
                    else:
                        raise ValueError(f"unexpected relocations in {sym}: {rels}")
                code_bytes = bytes(buf)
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

    # Global pointers
    uc.mem_write(G_MAP_IF_WORK_PTR_ADDR, struct.pack("<I", MAP_IF_WORK_ADDR))
    uc.mem_write(G_RENDER_MGR_PTR_ADDR, struct.pack("<I", RENDER_MGR_ADDR))
    uc.mem_write(G_NAME_GLOBALS_ADDR, struct.pack("<II", 0, NAME_WORK_ADDR))
    uc.mem_write(G_SHOP_WORK_PTR_ADDR, struct.pack("<I", SHOP_WORK_ADDR))
    uc.mem_write(G_TMNL_WORK_PTR_ADDR, struct.pack("<I", TMNL_WORK_ADDR))
    uc.mem_write(G_TITLE_WORK_PTR_ADDR, struct.pack("<I", TITLE_WORK_ADDR))

    # MapIfWork
    uc.mem_write(
        MAP_IF_WORK_ADDR + 0x0030,
        struct.pack("<II", scenario.draw_active, scenario.draw_target),
    )
    uc.mem_write(
        MAP_IF_WORK_ADDR + 0xCCB8,
        struct.pack(
            "<hhhh",
            scenario.anim_state,
            scenario.anim_timer,
            scenario.area_id,
            scenario.sub_id,
        ),
    )

    # LayoutRect
    uc.mem_write(LAYOUT_RECT_ADDR + 8, struct.pack("<hh", scenario.rect_x, scenario.rect_y))

    # VM entries
    for idx, vm_area in enumerate(scenario.vm_area_ids):
        uc.mem_write(VM_ENTRIES_ADDR + idx * 0x40 + 0x20, struct.pack("<h", vm_area))

    # RenderTargetStack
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

    # NameWork
    uc.mem_write(NAME_WORK_ADDR + 0x0C, struct.pack("<BB", 0, scenario.name_ready_flag & 0xFF))

    # ShopWork
    uc.mem_write(SHOP_WORK_ADDR + 0x04, struct.pack("<BB", 0, scenario.shop_state & 0xFF))
    uc.mem_write(SHOP_WORK_ADDR + 0x18, struct.pack("<I", scenario.shop_sub_obj & 0xFFFFFFFF))

    # TmnlWork
    uc.mem_write(TMNL_WORK_ADDR + 0x04, struct.pack("<B", 0))
    uc.mem_write(TMNL_WORK_ADDR + 0x09, struct.pack("<B", scenario.tmnl_label_idx & 0xFF))
    uc.mem_write(TMNL_WORK_ADDR + 0x10, struct.pack("<I", scenario.tmnl_state & 0xFFFFFFFF))

    # TitleWork
    uc.mem_write(TITLE_WORK_ADDR + 0x04, struct.pack("<B", 0))
    uc.mem_write(TITLE_WORK_ADDR + 0x10, struct.pack("<B", scenario.title_active & 0xFF))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF

        if name == "ui_func_002c5f7c":
            ret = scenario.next_target_5_1 if r0 == 5 else scenario.next_target_1_0
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0, r1], "ret": ret & 0xFFFFFFFF})
        elif name in ("ui_func_002c3ba8", "ui_func_00397458", "shop_func_003a140c", "render_target_on_change"):
            trace.append({"name": name, "args": [r0]})
        elif name == "ui_func_002c1d3c":
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "ui_func_002c0b1c":
            s_vals = [
                uc_inst.reg_read(reg) & 0xFFFFFFFF
                for reg in (
                    A.UC_ARM_REG_S0,
                    A.UC_ARM_REG_S1,
                    A.UC_ARM_REG_S2,
                    A.UC_ARM_REG_S3,
                    A.UC_ARM_REG_S4,
                )
            ]
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1, r2, r3],
                    "vfp_s0_s4_hex": [f"0x{v:08x}" for v in s_vals],
                }
            )
        elif name == "ui_func_0025b988":
            trace.append({"name": name, "args": []})
        elif name == "camp_func_002bf6d0":
            uc_inst.reg_write(A.UC_ARM_REG_R0, LAYOUT_RECT_ADDR)
            trace.append({"name": name, "args": [r0, r1], "ret": LAYOUT_RECT_ADDR})
        elif name == "script_vm_func_0024f7e8":
            ret = len(scenario.vm_area_ids)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [], "ret": ret})
        elif name == "camp_func_0024f7a8":
            entry_addr = VM_ENTRIES_ADDR + r0 * 0x40
            uc_inst.reg_write(A.UC_ARM_REG_R0, entry_addr)
            trace.append({"name": name, "args": [r0], "ret": entry_addr})
        elif name == "func_002f46e4":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.func_2f46e4_ret & 0xFFFFFFFF)
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1],
                    "ret": scenario.func_2f46e4_ret & 0xFFFFFFFF,
                }
            )
        elif name == "ui_func_002bf460":
            sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
            s4, s5 = struct.unpack("<II", uc_inst.mem_read(sp, 8))
            trace.append({"name": name, "args": [r0, r1, r2, r3, s4, s5]})
        elif name == "func_00250b4c":
            if not (STACK_ADDR <= r3 < STACK_ADDR + STACK_SIZE):
                raise AssertionError(f"func_00250b4c out_buf not on stack: {r3:#x}")
            msg = f"AREA_{r0}_{r1}".encode("ascii") + b"\x00"
            uc_inst.mem_write(r3, msg)
            trace.append({"name": name, "args": [r0, r1, r2], "out_text": msg[:-1].decode("ascii")})
        elif name == "ui_func_002be77c":
            s_vals = [
                uc_inst.reg_read(reg) & 0xFFFFFFFF
                for reg in (
                    A.UC_ARM_REG_S0,
                    A.UC_ARM_REG_S1,
                    A.UC_ARM_REG_S2,
                    A.UC_ARM_REG_S3,
                    A.UC_ARM_REG_S4,
                )
            ]
            raw_str = bytes(uc_inst.mem_read(r2, 32)).split(b"\x00", 1)[0]
            text_info: Any = (
                raw_str.decode("ascii", errors="replace")
                if STACK_ADDR <= r2 < STACK_ADDR + STACK_SIZE
                else r2
            )
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1, text_info],
                    "vfp_s0_s4_hex": [f"0x{v:08x}" for v in s_vals],
                }
            )

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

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

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d9": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
        "trace": trace,
        "stack_bytes": bytes(uc.mem_read(stack_addr, 0x20)),
        "map_if_bytes": bytes(uc.mem_read(MAP_IF_WORK_ADDR + 0xCCB8, 8)),
        "name_bytes": bytes(uc.mem_read(NAME_WORK_ADDR, 0x20)),
        "shop_bytes": bytes(uc.mem_read(SHOP_WORK_ADDR, 0x20)),
        "tmnl_bytes": bytes(uc.mem_read(TMNL_WORK_ADDR, 0x20)),
        "title_bytes": bytes(uc.mem_read(TITLE_WORK_ADDR, 0x20)),
    }


def states_equal(entry: str, a: dict[str, Any], b: dict[str, Any]) -> bool:
    r0_ok = True if ENTRY_POINTS[entry]["void_return"] else (a["r0"] == b["r0"])
    return (
        r0_ok
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["stack_bytes"] == b["stack_bytes"]
        and a["map_if_bytes"] == b["map_if_bytes"]
        and a["name_bytes"] == b["name_bytes"]
        and a["shop_bytes"] == b["shop_bytes"]
        and a["tmnl_bytes"] == b["tmnl_bytes"]
        and a["title_bytes"] == b["title_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        # Entry 1: map_if_draw_down
        Scenario(
            entry="map_if_draw_down",
            label="map_if_state0_draw0",
            task_ctx=0x20020001,
            draw_active=0,
            anim_state=0,
        ),
        Scenario(
            entry="map_if_draw_down",
            label="map_if_draw1_state1_slide_in",
            task_ctx=0x20020002,
            draw_active=1,
            anim_state=1,
            anim_timer=3,
            area_id=5,
            sub_id=2,
            vm_area_ids=(4, 5),
            func_2f46e4_ret=1,
            stack_dirty=1,
        ),
        Scenario(
            entry="map_if_draw_down",
            label="map_if_state1_transition_to_2",
            task_ctx=0x20020003,
            draw_active=0,
            anim_state=1,
            anim_timer=9,
            area_id=0x18,
            sub_id=1,
            vm_area_ids=(),
            func_2f46e4_ret=0,
        ),
        Scenario(
            entry="map_if_draw_down",
            label="map_if_state2_hold",
            task_ctx=0x20020004,
            draw_active=0,
            anim_state=2,
            anim_timer=12,
            area_id=7,
            sub_id=3,
            vm_area_ids=(1, 2),
            func_2f46e4_ret=1,
        ),
        Scenario(
            entry="map_if_draw_down",
            label="map_if_state3_slide_out",
            task_ctx=0x20020005,
            draw_active=0,
            anim_state=3,
            anim_timer=52,
            area_id=7,
            sub_id=3,
            vm_area_ids=(7,),
            func_2f46e4_ret=1,
        ),
        Scenario(
            entry="map_if_draw_down",
            label="map_if_state3_reset_to_0",
            task_ctx=0x20020006,
            draw_active=0,
            anim_state=3,
            anim_timer=60,
        ),
        Scenario(
            entry="map_if_draw_down",
            label="map_if_vm_minus1_abort",
            task_ctx=0x20020007,
            draw_active=0,
            anim_state=2,
            anim_timer=1,
            area_id=9,
            vm_area_ids=(3, -1, 9),
        ),
        Scenario(
            entry="map_if_draw_down",
            label="map_if_2f46e4_zero_abort",
            task_ctx=0x20020008,
            draw_active=0,
            anim_state=2,
            anim_timer=1,
            area_id=9,
            vm_area_ids=(9,),
            func_2f46e4_ret=0,
        ),
        # Entry 2: name_draw_down_a
        Scenario(entry="name_draw_down_a", label="name_a_set_flag", task_ctx=0x20020010),
        # Entry 3: name_draw_down_b
        Scenario(
            entry="name_draw_down_b",
            label="name_b_ready_1",
            task_ctx=0x20020011,
            name_ready_flag=1,
        ),
        Scenario(
            entry="name_draw_down_b",
            label="name_b_ready_0",
            task_ctx=0x20020012,
            name_ready_flag=0,
        ),
        # Entry 4: shop_draw_down_a
        Scenario(entry="shop_draw_down_a", label="shop_a_set_flag", task_ctx=0x20020020),
        # Entry 5: shop_draw_down_b
        Scenario(
            entry="shop_draw_down_b",
            label="shop_b_state2_nonnull",
            task_ctx=0x20020021,
            shop_state=2,
            shop_sub_obj=0x2002B000,
        ),
        Scenario(
            entry="shop_draw_down_b",
            label="shop_b_state1_null",
            task_ctx=0x20020022,
            shop_state=1,
            shop_sub_obj=0,
        ),
        Scenario(
            entry="shop_draw_down_b",
            label="shop_b_state3_skip",
            task_ctx=0x20020023,
            shop_state=3,
            shop_sub_obj=0x2002B000,
        ),
        # Entry 6: tmnl_draw_down_a
        Scenario(entry="tmnl_draw_down_a", label="tmnl_a_set_flag", task_ctx=0x20020030),
        # Entry 7: tmnl_draw_down_b
        Scenario(
            entry="tmnl_draw_down_b",
            label="tmnl_b_state0_skip",
            task_ctx=0x20020031,
            tmnl_state=0,
        ),
        Scenario(
            entry="tmnl_draw_down_b",
            label="tmnl_b_state1_draw_label",
            task_ctx=0x20020032,
            tmnl_state=1,
            tmnl_label_idx=3,
            stack_dirty=1,
        ),
        Scenario(
            entry="tmnl_draw_down_b",
            label="tmnl_b_state98_target_only",
            task_ctx=0x20020033,
            tmnl_state=0x62,
            stack_dirty=0,
        ),
        Scenario(
            entry="tmnl_draw_down_b",
            label="tmnl_b_state99_skip",
            task_ctx=0x20020034,
            tmnl_state=0x63,
        ),
        # Entry 8: title_draw_down
        Scenario(
            entry="title_draw_down",
            label="title_active_0",
            task_ctx=0x20020040,
            title_active=0,
        ),
        Scenario(
            entry="title_draw_down",
            label="title_active_1",
            task_ctx=0x20020041,
            title_active=1,
        ),
    ]

    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                entry="map_if_draw_down",
                label=f"map_if_rand_{idx}",
                task_ctx=rng.randrange(0x20000000, 0x20040000),
                draw_active=rng.randint(0, 1),
                anim_state=rng.choice([0, 1, 2, 3, 4]),
                anim_timer=rng.randint(0, 65),
                area_id=rng.choice([1, 5, 0x18]),
                sub_id=rng.randint(0, 5),
                rect_x=rng.randint(-50, 200),
                rect_y=rng.randint(-50, 200),
                vm_area_ids=tuple(rng.choice([1, 2, 5, -1]) for _ in range(rng.randint(0, 3))),
                func_2f46e4_ret=rng.randint(0, 1),
                stack_dirty=rng.randint(0, 1),
            )
        )
    return scenarios


def check_contract(scenario: Scenario, res: dict[str, Any]) -> bool:
    e = scenario.entry
    if e == "map_if_draw_down":
        return res["r0"] == 0
    if e == "name_draw_down_a":
        return res["name_bytes"][0x0C] == 1
    if e == "name_draw_down_b":
        called = [t for t in res["trace"] if t["name"] == "ui_func_00397458"]
        expected = 1 if scenario.name_ready_flag == 1 else 0
        return res["r0"] == 0 and len(called) == expected
    if e == "shop_draw_down_a":
        return res["shop_bytes"][4] == 1
    if e == "shop_draw_down_b":
        called = [t for t in res["trace"] if t["name"] == "shop_func_003a140c"]
        expected = 1 if (scenario.shop_state in (0, 1, 2) and scenario.shop_sub_obj != 0) else 0
        return res["r0"] == 0 and len(called) == expected
    if e == "tmnl_draw_down_a":
        return res["tmnl_bytes"][4] == 1
    if e == "tmnl_draw_down_b":
        drawn = [t for t in res["trace"] if t["name"] == "ui_func_002be77c"]
        targets = [t for t in res["trace"] if t["name"] == "ui_func_002c5f7c"]
        exp_drawn = 1 if scenario.tmnl_state == 1 else 0
        exp_target = 1 if 1 <= scenario.tmnl_state <= 0x62 else 0
        return res["r0"] == 0 and len(drawn) == exp_drawn and len(targets) == exp_target
    if e == "title_draw_down":
        return res["r0"] == 0 and res["title_bytes"][4] == 1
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
            "map_if_wrong_width",
            "400.0f,\n            240.0f,",
            "320.0f,\n            240.0f,",
            scenario_by_label["map_if_draw1_state1_slide_in"],
        ),
        (
            "map_if_skip_state3_reset",
            "if (timer > 60) {\n            work->anim_state = 0;",
            "if (timer > 99) {\n            work->anim_state = 0;",
            scenario_by_label["map_if_state3_reset_to_0"],
        ),
        (
            "map_if_skip_002f46e4_check",
            "if (work->area_id != 0x18 && func_002f46e4(work->area_id, work->sub_id) == 0) {",
            "if (false && work->area_id != 0x18 && func_002f46e4(work->area_id, work->sub_id) == 0) {",
            scenario_by_label["map_if_2f46e4_zero_abort"],
        ),
        (
            "map_if_ui_loop_off_by_one",
            "for (s32 elem = 0x107; elem <= 0x10A; ++elem) {",
            "for (s32 elem = 0x107; elem < 0x10A; ++elem) {",
            scenario_by_label["map_if_state2_hold"],
        ),
        (
            "name_a_wrong_flag",
            "globals[1]->draw_flag = 1u;",
            "globals[1]->draw_flag = 0u;",
            scenario_by_label["name_a_set_flag"],
        ),
        (
            "name_b_skip_ready_check",
            "if (work->ready_flag == 1u) {",
            "if (work->ready_flag != 99u) {",
            scenario_by_label["name_b_ready_0"],
        ),
        (
            "shop_a_wrong_flag",
            "work->draw_flag = 1u;\n}\n\n// Entry 5",
            "work->draw_flag = 0u;\n}\n\n// Entry 5",
            scenario_by_label["shop_a_set_flag"],
        ),
        (
            "shop_b_missing_state2",
            "if (work->state == 0u || work->state == 1u || work->state == 2u) {",
            "if (work->state == 0u || work->state == 1u) {",
            scenario_by_label["shop_b_state2_nonnull"],
        ),
        (
            "tmnl_a_wrong_flag",
            "work->draw_flag = 1u;\n}\n\n// Entry 7",
            "work->draw_flag = 0u;\n}\n\n// Entry 7",
            scenario_by_label["tmnl_a_set_flag"],
        ),
        (
            "tmnl_b_wrong_range_bound",
            "if (state - 1u < 0x62u) {",
            "if (state - 1u <= 0x62u) {",
            scenario_by_label["tmnl_b_state99_skip"],
        ),
        (
            "tmnl_b_wrong_x_150",
            "150.0f,\n                0.0f,",
            "160.0f,\n                0.0f,",
            scenario_by_label["tmnl_b_state1_draw_label"],
        ),
        (
            "title_wrong_return",
            "(void)work->active;\n    return 0;",
            "(void)work->active;\n    return 1;",
            scenario_by_label["title_active_1"],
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
            "reason": "All 8 entry points are task callbacks referenced by pointer from UI module initializers (mapIf_func_0018aba8, nameMain_Init, shopMain_Init, tmnlMain_func_001dafbc, titleMain_func_001eb02c) and are verified directly with full ABI/register/VFP/memory/trace parity.",
        },
        "limitations": [
            "All external UI/script/shop callees and the render-target stack on_change callback are stubbed at deterministic VAs with full argument/VFP/memory tracing.",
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
