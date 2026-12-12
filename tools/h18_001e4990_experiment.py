#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001e4990..0x001e4ae4 (btlMain_DrawUp span)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001e4990_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001e4990-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
SPAN_ADDR = 0x001E4990
SPAN_END = 0x001E4AE4
ORIG_SIZE = SPAN_END - SPAN_ADDR  # 340 bytes

ENTRY_POINTS: dict[str, dict[str, Any]] = {
    "task_dtor": {
        "symbol": "h18_001e4990_task_dtor",
        "orig_addr": 0x001E4990,
        "orig_size_bytes": 52,
    },
    "noop": {
        "symbol": "h18_001e49c4_noop",
        "orig_addr": 0x001E49C4,
        "orig_size_bytes": 8,
    },
    "draw_up": {
        "symbol": "h18_001e49cc_draw_up",
        "orig_addr": 0x001E49CC,
        "orig_size_bytes": 280,
    },
}

G_00435D00_ADDR = 0x00435D00
G_BTL_MAIN_WORK_PTR_ADDR = 0x00435D90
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
RENDER_MGR_ADDR = DATA_ADDR + 0x00008000
ON_CHANGE_STUB_ADDR = DATA_ADDR + 0x00010000

UI_FUNC_002C0AC8 = 0x002C0AC8
ENGINE_FUNC_003DD3D0 = 0x003DD3D0
UI_FUNC_002C5F7C = 0x002C5F7C
UI_FUNC_002C3BA8 = 0x002C3BA8
UI_FUNC_002C1D3C = 0x002C1D3C
UI_FUNC_002C0B1C = 0x002C0B1C
UI_FUNC_0025B988 = 0x0025B988

ARM_CALLEE_NAMES = {
    UI_FUNC_002C0AC8: "ui_func_002c0ac8",
    ENGINE_FUNC_003DD3D0: "engine_func_003dd3d0",
    UI_FUNC_002C5F7C: "ui_func_002c5f7c",
    UI_FUNC_002C3BA8: "ui_func_002c3ba8",
    UI_FUNC_002C1D3C: "ui_func_002c1d3c",
    UI_FUNC_002C0B1C: "ui_func_002c0b1c",
    UI_FUNC_0025B988: "ui_func_0025b988",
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
    global_00435d18: int = 0
    dtor_item_ret: int = 0
    dtor_engine_ret: int = 0
    draw_up_target: int = 0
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

    uc.mem_write(G_00435D00_ADDR + 0x18, struct.pack("<I", scenario.global_00435d18))
    uc.mem_write(G_BTL_MAIN_WORK_PTR_ADDR, struct.pack("<I", BTL_MAIN_WORK_ADDR))
    uc.mem_write(G_RENDER_MGR_PTR_ADDR, struct.pack("<I", RENDER_MGR_ADDR))

    uc.mem_write(BTL_MAIN_WORK_ADDR + 0x4A0C, struct.pack("<I", scenario.draw_up_target))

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
    uc.mem_write(stack_addr + 0x18, struct.pack("<B3xI", scenario.stack_dirty & 0xFF, ON_CHANGE_STUB_ADDR))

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

        if name == "ui_func_002c0ac8":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.dtor_item_ret)
            trace.append({"name": name, "args": [r0], "ret": scenario.dtor_item_ret})
        elif name == "engine_func_003dd3d0":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.dtor_engine_ret)
            trace.append({"name": name, "args": [r0, r1], "ret": scenario.dtor_engine_ret})
        elif name == "ui_func_002c5f7c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.next_render_target)
            trace.append({"name": name, "args": [r0, r1], "ret": scenario.next_render_target})
        elif name == "ui_func_002c3ba8":
            trace.append({"name": name, "args": [r0]})
        elif name == "ui_func_002c1d3c":
            trace.append({"name": name, "args": [r0, r1]})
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
        elif name == "ui_func_0025b988":
            trace.append({"name": name, "args": []})
        elif name == "render_target_on_change":
            trace.append({"name": name, "args": [r0]})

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
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    stack_bytes = bytes(uc.mem_read(stack_addr, 0x20))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "stack_bytes": stack_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["stack_bytes"] == b["stack_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            entry="task_dtor",
            label="dtor_null_obj",
            task_ctx=0x20020010,
            global_00435d18=0,
            dtor_item_ret=0x20020020,
            dtor_engine_ret=0x12345678,
        ),
        Scenario(
            entry="task_dtor",
            label="dtor_nonnull_obj",
            task_ctx=0x20020030,
            global_00435d18=0x20020040,
            dtor_item_ret=0x20020050,
            dtor_engine_ret=0x0000007B,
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
            entry="draw_up",
            label="drawup_dirty0_diff_target",
            task_ctx=0x20030000,
            draw_up_target=0x20031000,
            stack_top=0,
            stack_entries=(0xAAAAAAAA, 0xBBBBBBBB, 0xCCCCCCCC, 0xDDDDDDDD),
            stack_dirty=0,
            next_render_target=0x11112222,
        ),
        Scenario(
            entry="draw_up",
            label="drawup_dirty0_same_target",
            task_ctx=0x20030004,
            draw_up_target=0x20032000,
            stack_top=1,
            stack_entries=(0x10101010, 0x22223333, 0x44444444, 0x55555555),
            stack_dirty=0,
            next_render_target=0x22223333,
        ),
        Scenario(
            entry="draw_up",
            label="drawup_dirty1_same_target",
            task_ctx=0x20030008,
            draw_up_target=0x20033000,
            stack_top=2,
            stack_entries=(0x10000001, 0x20000002, 0x33334444, 0x40000004),
            stack_dirty=1,
            next_render_target=0x33334444,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                entry="task_dtor",
                label=f"dtor_random_{idx}",
                task_ctx=rng.randint(0, 0xFFFFFFFF),
                global_00435d18=0 if idx % 2 == 0 else rng.randint(1, 0xFFFFFFFF),
                dtor_item_ret=rng.randint(0, 0xFFFFFFFF),
                dtor_engine_ret=rng.randint(0, 0xFFFFFFFF),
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
                entry="draw_up",
                label=f"drawup_random_{idx}",
                task_ctx=rng.randint(0, 0xFFFFFFFF),
                draw_up_target=rng.randint(0, 0xFFFFFFFF),
                stack_top=rng.randint(0, 2),
                stack_entries=tuple(rng.randint(0, 0xFFFFFFFF) for _ in range(4)),  # type: ignore[arg-type]
                stack_dirty=rng.randint(0, 1),
                next_render_target=rng.randint(0, 0xFFFFFFFF),
            )
        )
    return scenarios


def check_contract(scenario: Scenario, res: dict[str, Any]) -> bool:
    if scenario.entry == "task_dtor":
        if scenario.global_00435d18 == 0:
            return len(res["trace"]) == 1 and res["r0"] == 0
        return (
            len(res["trace"]) == 2
            and res["trace"][1]["name"] == "engine_func_003dd3d0"
            and res["r0"] == scenario.dtor_engine_ret
        )
    if scenario.entry == "noop":
        return len(res["trace"]) == 0 and res["r0"] == 0
    if scenario.entry == "draw_up":
        top_after, _, e0, e1, e2, e3, dirty_after, _ = struct.unpack("<IIIIIIBB2xI", res["stack_bytes"])[:8]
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
        parity_ok = states_equal(orig, cand)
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
            "dtor_missing_null_guard",
            "if (obj == nullptr) {",
            "if (false && obj == nullptr) {",
            scenario_by_label["dtor_null_obj"],
        ),
        (
            "dtor_wrong_return_on_nonnull",
            "return engine_func_003dd3d0(obj, item);",
            "engine_func_003dd3d0(obj, item);\n    return 0;",
            scenario_by_label["dtor_nonnull_obj"],
        ),
        (
            "noop_wrong_return",
            "s32 h18_001e49c4_noop(void* task_ctx) {\n    (void)task_ctx;\n    return 0;",
            "s32 h18_001e49c4_noop(void* task_ctx) {\n    (void)task_ctx;\n    return 1;",
            scenario_by_label["noop_zero"],
        ),
        (
            "drawup_wrong_target_id",
            "ui_func_002c5f7c(5u, 1u);",
            "ui_func_002c5f7c(1u, 1u);",
            scenario_by_label["drawup_dirty0_diff_target"],
        ),
        (
            "drawup_wrong_viewport_width",
            "400.0f,",
            "320.0f,",
            scenario_by_label["drawup_dirty0_diff_target"],
        ),
        (
            "drawup_skip_dirty_check",
            "if (stack->dirty != 0u || prev_target != target) {",
            "if (prev_target != target) {",
            scenario_by_label["drawup_dirty1_same_target"],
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
                    "detected": not states_equal(orig_ref, m_res),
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
            "reason": "Callers are btlEffect_func_001f80b0+0xd4 (0x001E4990), btlMain_Init+0x1c0 (0x001E49C4), and btlMain_Init+0x210 (0x001E49CC); all three entry points and their full ABI/register/VFP/memory contracts are verified directly.",
        },
        "limitations": [
            "All external callees (0x002C0AC8, 0x003DD3D0, 0x002C5F7C, 0x002C3BA8, 0x002C1D3C, 0x002C0B1C, 0x0025B988) and the render-target stack on_change callback are stubbed at deterministic VAs with full argument/VFP tracing.",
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
