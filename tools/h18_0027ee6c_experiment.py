#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0027ee6c (mapDepart_func_0027ee6c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0027ee6c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0027ee6c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0027EE6C
FUNC_END = 0x0027F094
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 552 bytes

G_MAP_DEPART_WORK_ADDR = 0x004475B8
G_MAP_RUNTIME_STATE_ADDR = 0x0049F91C
WORK_SIZE = 0x80
ENGINE_SIZE = 0x40
REQ_SIZE = 0x20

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

ASD_MEM_ALLOC = 0x002C4B84
UI_ENGINE_GET_CONTEXT = 0x002C2B1C
ENGINE_FUNC_0025C374 = 0x0025C374
ASD_TASK_CREATE_CALC = 0x002C5978
ASD_TASK_CREATE_DRAW = 0x002C4C00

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
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    UI_ENGINE_GET_CONTEXT: "UiEngine_GetContext",
    ENGINE_FUNC_0025C374: "engine_func_0025c374",
    ASD_TASK_CREATE_CALC: "AsdTask_CreateCalc",
    ASD_TASK_CREATE_DRAW: "AsdTask_CreateDraw",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    req_fields: tuple[int, int, int, int, int, int, int, int] | None
    runtime_state_s32: int
    req_addr: int
    work_alloc_addr: int
    engine_addr: int
    calc_task_handle: int
    draw_task_handles: tuple[int, int]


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
    source: Path = SOURCE, symbol: str = "h18_0027ee6c_candidate"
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


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc_inst.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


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

    uc.mem_write(G_MAP_DEPART_WORK_ADDR, struct.pack("<I", 0xDEADBEEF))
    uc.mem_write(G_MAP_RUNTIME_STATE_ADDR, struct.pack("<i", scenario.runtime_state_s32))
    uc.mem_write(scenario.engine_addr, b"\x55" * ENGINE_SIZE)

    if scenario.req_fields is not None:
        uc.mem_write(scenario.req_addr, struct.pack("<8I", *scenario.req_fields))
        r0_arg = scenario.req_addr
    else:
        r0_arg = 0

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    allocated_size = 0
    draw_idx = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size, draw_idx
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            allocated_size = r3
            ptr = scenario.work_alloc_addr
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "UiEngine_GetContext":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.engine_addr)
            trace.append({"name": name, "ret": scenario.engine_addr})
        elif name == "engine_func_0025c374":
            marker = struct.pack(
                "<11I", r1, *(0x25C37400 + i for i in range(10))
            )
            uc_inst.mem_write(r0 + 0x18, marker)
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdTask_CreateCalc":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            task_name = read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.calc_task_handle)
            trace.append(
                {
                    "name": name,
                    "task_name": task_name,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": scenario.calc_task_handle,
                }
            )
        elif name == "AsdTask_CreateDraw":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            task_name = read_cstr(uc_inst, r0)
            handle = scenario.draw_task_handles[draw_idx % len(scenario.draw_task_handles)]
            draw_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, handle)
            trace.append(
                {
                    "name": name,
                    "task_name": task_name,
                    "args": [r1, r2, r3, s0, s1, s2, s3],
                    "ret": handle,
                }
            )

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, r0_arg)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    work_ptr = struct.unpack("<I", bytes(uc.mem_read(G_MAP_DEPART_WORK_ADDR, 4)))[0]
    work_after = bytes(uc.mem_read(scenario.work_alloc_addr, WORK_SIZE))
    engine_after = bytes(uc.mem_read(scenario.engine_addr, ENGINE_SIZE))

    return {
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "trace": trace,
        "work_ptr": work_ptr,
        "work_bytes": work_after,
        "engine_bytes": engine_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_size"] == b["allocated_size"]
        and a["trace"] == b["trace"]
        and a["work_ptr"] == b["work_ptr"]
        and a["work_bytes"] == b["work_bytes"]
        and a["engine_bytes"] == b["engine_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="null_req_rt_high",
            req_fields=None,
            runtime_state_s32=0x64,
            req_addr=0,
            work_alloc_addr=DATA_ADDR + 0x00001000,
            engine_addr=DATA_ADDR + 0x00001400,
            calc_task_handle=0x11110001,
            draw_task_handles=(0x11110002, 0x11110003),
        ),
        Scenario(
            label="mode0_rt_100",
            req_fields=(0, 0x12345678, 0x9ABCDEF0, 0xAAAAAAAA, 0x11111111, 0x22222222, 0x33333333, 0x44444444),
            runtime_state_s32=0x64,
            req_addr=DATA_ADDR + 0x00002000,
            work_alloc_addr=DATA_ADDR + 0x00002200,
            engine_addr=DATA_ADDR + 0x00002400,
            calc_task_handle=0x22220001,
            draw_task_handles=(0x22220002, 0x22220003),
        ),
        Scenario(
            label="mode0_rt_99",
            req_fields=(0, 0xCAFEBABE, 0x0BADF00D, 0, 0x55555555, 0x66666666, 0x77777777, 0x88888888),
            runtime_state_s32=0x63,
            req_addr=DATA_ADDR + 0x00003000,
            work_alloc_addr=DATA_ADDR + 0x00003200,
            engine_addr=DATA_ADDR + 0x00003400,
            calc_task_handle=0x33330001,
            draw_task_handles=(0x33330002, 0x33330003),
        ),
        Scenario(
            label="mode1_rt_neg1",
            req_fields=(1, 0x10101010, 0x20202020, 0, 0xA1, 0xA2, 0xA3, 0xA4),
            runtime_state_s32=-1,
            req_addr=DATA_ADDR + 0x00004000,
            work_alloc_addr=DATA_ADDR + 0x00004200,
            engine_addr=DATA_ADDR + 0x00004400,
            calc_task_handle=0x44440001,
            draw_task_handles=(0x44440002, 0x44440003),
        ),
        Scenario(
            label="mode2_rt_max",
            req_fields=(2, 0x30303030, 0x40404040, 0, 0xB1B2B3B4, 0xC1C2C3C4, 0xD1D2D3D4, 0xE1E2E3E4),
            runtime_state_s32=0x7FFFFFFF,
            req_addr=DATA_ADDR + 0x00005000,
            work_alloc_addr=DATA_ADDR + 0x00005200,
            engine_addr=DATA_ADDR + 0x00005400,
            calc_task_handle=0x55550001,
            draw_task_handles=(0x55550002, 0x55550003),
        ),
        Scenario(
            label="mode3_default_rt_high",
            req_fields=(3, 0x50505050, 0x60606060, 0, 0xF1, 0xF2, 0xF3, 0xF4),
            runtime_state_s32=0x100,
            req_addr=DATA_ADDR + 0x00006000,
            work_alloc_addr=DATA_ADDR + 0x00006200,
            engine_addr=DATA_ADDR + 0x00006400,
            calc_task_handle=0x66660001,
            draw_task_handles=(0x66660002, 0x66660003),
        ),
    ]
    for idx in range(extra_cases):
        mode = rng.choice([0, 1, 2, 3, 0xFFFFFFFF])
        fields = (mode,) + tuple(rng.randint(0, 0xFFFFFFFF) for _ in range(7))
        rt_state = rng.choice([-100, -1, 0, 99, 100, 101, 0x7FFFFFFF])
        base = DATA_ADDR + 0x00010000 + idx * 0x1000
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                req_fields=fields,  # type: ignore[arg-type]
                runtime_state_s32=rt_state,
                req_addr=base,
                work_alloc_addr=base + 0x200,
                engine_addr=base + 0x400,
                calc_task_handle=0x70000000 + idx * 0x10 + 1,
                draw_task_handles=(0x70000000 + idx * 0x10 + 2, 0x70000000 + idx * 0x10 + 3),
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
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        calc_task_stored = struct.unpack_from("<I", cand["work_bytes"], 0x00)[0]
        field_008 = cand["work_bytes"][0x08]
        layout_ok = (
            orig["allocated_size"] == WORK_SIZE
            and cand["allocated_size"] == WORK_SIZE
            and cand["work_ptr"] == scenario.work_alloc_addr
            and calc_task_stored == scenario.calc_task_handle
            and field_008 == 0
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "mode": None if scenario.req_fields is None else scenario.req_fields[0],
                "runtime_state_s32": scenario.runtime_state_s32,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_alloc_size",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapDepartWork), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapDepartWork) - 4u, 1u)",
            scenarios[1],
        ),
        (
            "wrong_null_mode",
            "    if (request == nullptr) {\n        engine_func_0025c374(work, 1u);",
            "    if (request == nullptr) {\n        engine_func_0025c374(work, 0u);",
            scenarios[0],
        ),
        (
            "wrong_signed_threshold",
            "static_cast<std::uintptr_t>(kMapRuntimeStateAddr)) >= 0x64)",
            "static_cast<std::uintptr_t>(kMapRuntimeStateAddr)) >= 0x65)",
            scenarios[1],
        ),
        (
            "wrong_engine_offset",
            "*reinterpret_cast<u32*>(engine + 0x24) = request->field_04;",
            "*reinterpret_cast<u32*>(engine + 0x28) = request->field_04;",
            scenarios[1],
        ),
        (
            "wrong_calc_task_name",
            '"DEPART C", 2u,',
            '"DEPART X", 2u,',
            scenarios[1],
        ),
        (
            "wrong_draw_prio",
            '"SEARCH3D", 0x6Fu,',
            '"SEARCH3D", 0x70u,',
            scenarios[1],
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
            "reason": "Callers (0x001BBF78, 0x001D73AC, 0x00270BD4) and .data ref 0x00446E6C are documented in h18-map-runtime-contract.md; direct differential coverage exercises nullptr, mode 0/1/2/default, signed g_MapRuntimeState threshold (99/100/-1/max), engine+0x24 cache, and all task creation arguments.",
        },
        "limitations": [
            "All five extern callees (AsdMem_Alloc at 0x002C4B84, UiEngine_GetContext at 0x002C2B1C, engine_func_0025c374 at 0x0025C374, AsdTask_CreateCalc at 0x002C5978, and AsdTask_CreateDraw at 0x002C4C00) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/string tracing.",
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
