#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001a969c (qcMain_func_001a969c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001a969c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001a969c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001A969C
FUNC_END = 0x001A9920
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 644 bytes

G_QC_MAIN_STATE_ADDR = 0x0044DB88
QC_MAIN_STATE_SIZE = 0x14
QC_MAIN_WORK_SIZE = 0x20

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

ASD_SOUND_GET_TABLE_ENTRY = 0x002C583C
ASD_MEM_ALLOC = 0x002C4B84
QC_MAIN_SET_TAB = 0x00343D94
QC_MAIN_SET_FLAG = 0x002899C4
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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x99AABBCCDDEEFF00]

ARM_CALLEE_NAMES = {
    ASD_SOUND_GET_TABLE_ENTRY: "AsdSound_GetTableEntry",
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    QC_MAIN_SET_TAB: "QcMain_SetTab",
    QC_MAIN_SET_FLAG: "QcMain_SetFlag",
    ASD_TASK_CREATE_CALC: "AsdTask_CreateCalc",
    ASD_TASK_CREATE_DRAW: "AsdTask_CreateDraw",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    args: tuple[int, int, int] | None
    mode: int
    initial_state: tuple[int, int, int, int, int]
    work_alloc_addr: int
    args_addr: int
    task_handle_base: int
    sound_entry_ret: int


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
    source: Path = SOURCE, symbol: str = "h18_001a969c_candidate"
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

    uc.mem_write(G_QC_MAIN_STATE_ADDR, struct.pack("<5I", *scenario.initial_state))
    if scenario.args is not None:
        uc.mem_write(scenario.args_addr, struct.pack("<3I", *scenario.args))
        arg0 = scenario.args_addr
    else:
        arg0 = 0

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    allocated_size = 0
    task_seq = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size, task_seq
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdSound_GetTableEntry":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.sound_entry_ret)
            trace.append({"name": name, "args": [r0], "ret": scenario.sound_entry_ret})
        elif name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            allocated_size = r3
            ptr = scenario.work_alloc_addr
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "QcMain_SetTab":
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "QcMain_SetFlag":
            trace.append({"name": name, "args": [r0, r1, r2]})
        elif name == "AsdTask_CreateCalc":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            task_name = read_cstr(uc_inst, r0)
            task_seq += 1
            handle = (scenario.task_handle_base + task_seq) & 0xFFFFFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, handle)
            trace.append(
                {
                    "name": name,
                    "task_name": task_name,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": handle,
                }
            )
        elif name == "AsdTask_CreateDraw":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            task_name = read_cstr(uc_inst, r0)
            task_seq += 1
            handle = (scenario.task_handle_base + task_seq) & 0xFFFFFFFF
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

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, arg0 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.mode & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    state_after = bytes(uc.mem_read(G_QC_MAIN_STATE_ADDR, QC_MAIN_STATE_SIZE))
    work_after = bytes(uc.mem_read(scenario.work_alloc_addr, QC_MAIN_WORK_SIZE))

    return {
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "trace": trace,
        "state_bytes": state_after,
        "work_bytes": work_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_size"] == b["allocated_size"]
        and a["trace"] == b["trace"]
        and a["state_bytes"] == b["state_bytes"]
        and a["work_bytes"] == b["work_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="args_null_default",
            args=None,
            mode=0,
            initial_state=(0x12345678, 0, 7, 0x11, 0x22),
            work_alloc_addr=DATA_ADDR + 0x00001000,
            args_addr=DATA_ADDR + 0x00000100,
            task_handle_base=0x50001000,
            sound_entry_ret=0xCAFE0001,
        ),
        Scenario(
            label="mode_0c_normal",
            args=(3, 0x1234, 0x5678),
            mode=0x0C,
            initial_state=(0xAABBCCDD, 0xDEAD0001, 1, 9, 9),
            work_alloc_addr=DATA_ADDR + 0x00002000,
            args_addr=DATA_ADDR + 0x00000200,
            task_handle_base=0x50002000,
            sound_entry_ret=0xCAFE0002,
        ),
        Scenario(
            label="mode_0c_args0_neg1",
            args=(0xFFFFFFFF, 0x77, 0x88),
            mode=0x0C,
            initial_state=(0x11223344, 0xDEAD0002, 5, 0, 0),
            work_alloc_addr=DATA_ADDR + 0x00003000,
            args_addr=DATA_ADDR + 0x00000300,
            task_handle_base=0x50003000,
            sound_entry_ret=0xCAFE0003,
        ),
        Scenario(
            label="mode_4_single",
            args=(9, 0xAAAA, 0xBBBB),
            mode=4,
            initial_state=(0x55667788, 0xDEAD0003, 1, 0x33, 0x44),
            work_alloc_addr=DATA_ADDR + 0x00004000,
            args_addr=DATA_ADDR + 0x00000400,
            task_handle_base=0x50004000,
            sound_entry_ret=0xCAFE0004,
        ),
        Scenario(
            label="mode_other_preserves_state",
            args=(0x10, 0x20, 0x30),
            mode=8,
            initial_state=(0x99887766, 0xDEAD0004, 4, 0x55, 0x66),
            work_alloc_addr=DATA_ADDR + 0x00005000,
            args_addr=DATA_ADDR + 0x00000500,
            task_handle_base=0x50005000,
            sound_entry_ret=0xCAFE0005,
        ),
    ]
    for idx in range(extra_cases):
        has_args = rng.choice([True, False])
        mode_choice = rng.choice([0x0C, 4, 0, 8, rng.randint(0, 0xFF)])
        args_tuple = (
            (
                rng.choice([0xFFFFFFFF, rng.randint(0, 20)]),
                rng.randint(0, 0xFFFFFFFF),
                rng.randint(0, 0xFFFFFFFF),
            )
            if has_args
            else None
        )
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                args=args_tuple,
                mode=mode_choice,
                initial_state=tuple(rng.randint(0, 0xFFFFFFFF) for _ in range(5)),  # type: ignore[arg-type]
                work_alloc_addr=DATA_ADDR + 0x00010000 + idx * 0x1000,
                args_addr=DATA_ADDR + 0x00008000 + idx * 0x100,
                task_handle_base=0x60000000 + idx * 0x100,
                sound_entry_ret=rng.randint(1, 0xFFFFFFFF),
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
        calc_t, draw_up_t, _, draw_down_t = struct.unpack_from("<4I", cand["work_bytes"], 0x00)
        state_work = struct.unpack_from("<I", cand["state_bytes"], 0x04)[0]
        layout_ok = (
            orig["allocated_size"] == QC_MAIN_WORK_SIZE
            and cand["allocated_size"] == QC_MAIN_WORK_SIZE
            and state_work == scenario.work_alloc_addr
            and calc_t == ((scenario.task_handle_base + 1) & 0xFFFFFFFF)
            and draw_up_t == ((scenario.task_handle_base + 2) & 0xFFFFFFFF)
            and draw_down_t == ((scenario.task_handle_base + 5) & 0xFFFFFFFF)
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "args_present": scenario.args is not None,
                "mode": scenario.mode,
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
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(QcMainWork), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(QcMainWork) - 4u, 1u)",
            scenarios[1],
        ),
        (
            "skip_neg_one_guard",
            "if (first != -1) {",
            "if (true) {",
            scenarios[2],
        ),
        (
            "wrong_default_field_10",
            "state->field_10 = 1;",
            "state->field_10 = 0;",
            scenarios[0],
        ),
        (
            "wrong_flag_0x143",
            "QcMain_SetFlag(0x143u, 1u, 1u);",
            "QcMain_SetFlag(0x144u, 1u, 1u);",
            scenarios[0],
        ),
        (
            "wrong_draw_down_prio",
            "        0xE7u,\n        1u,\n        0u,\n        TaskCallback(kDrawDownCallbackAddr),",
            "        0xE8u,\n        1u,\n        0u,\n        TaskCallback(kDrawDownCallbackAddr),",
            scenarios[1],
        ),
        (
            "wrong_draw_up_handle_slot",
            '    work->draw_up = AsdTask_CreateDraw(\n        "QuestCenterDrawUp L",\n        0x6Fu,',
            '    AsdTask_CreateDraw(\n        "QuestCenterDrawUp L",\n        0x6Fu,',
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
            "reason": "Callers at 0x00317F70, 0x00322D2C, and table ptr 0x00446EC0; QcMainWork allocation/field clearing, g_QcMainState mode=0x0C/-1/mode=4/other/null branches, SetTab/SetFlag calls, and all five QuestCenter task registrations are verified directly.",
        },
        "limitations": [
            "All six extern callees (AsdSound_GetTableEntry at 0x002C583C, AsdMem_Alloc at 0x002C4B84, QcMain_SetTab at 0x00343D94, QcMain_SetFlag at 0x002899C4, AsdTask_CreateCalc at 0x002C5978, and AsdTask_CreateDraw at 0x002C4C00) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/string tracing.",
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
