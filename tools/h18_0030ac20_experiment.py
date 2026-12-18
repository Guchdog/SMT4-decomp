#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0030ac20 (BustupTex_func_0030ac20)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0030ac20_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0030ac20/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0030AC20
FUNC_END = 0x0030ADBC
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 412 bytes

G_CAMP_MESSAGE_BUNDLE_ADDR = 0x00433158
BUSTUP_TEX_WORK_SIZE = 0x90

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

FLAG_CHECK_EVENT_BIT = 0x002C0BA8
ASD_TABLE_FIND_NPC_ROW = 0x00245B44
ASD_TABLE_GET_ROW_ENTRY = 0x002AEF6C
ASD_MEM_ALLOC = 0x002C4B84
ASD_MEM_ZERO = 0x002C4B30
ASD_SCENE_LOAD_MODE = 0x002C1F28
ASD_ROW_HAS = 0x002AEC20
ASD_ROW_REQUEST = 0x002AEB78
ASD_ROW_LOAD_NOW = 0x002C5AB8
ASD_TASK_CREATE_CALC = 0x002C5978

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
    FLAG_CHECK_EVENT_BIT: "Flag_CheckEventBit",
    ASD_TABLE_FIND_NPC_ROW: "AsdTable_FindNpcRow",
    ASD_TABLE_GET_ROW_ENTRY: "AsdTable_GetRowEntry",
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    ASD_MEM_ZERO: "AsdMem_Zero",
    ASD_SCENE_LOAD_MODE: "AsdScene_LoadMode",
    ASD_ROW_HAS: "AsdRow_Has",
    ASD_ROW_REQUEST: "AsdRow_Request",
    ASD_ROW_LOAD_NOW: "AsdRow_LoadNow",
    ASD_TASK_CREATE_CALC: "AsdTask_CreateCalc",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    request_id: int
    mode: int
    event_bit_set: int
    row_entry_1: int
    scene_load_mode: int
    row_has: int
    bundle_ptr: int
    row_addr: int
    work_alloc_addr: int
    row_data_req: int
    row_data_now: int
    task_handle: int
    row_byte_2b: int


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
    source: Path = SOURCE, symbol: str = "h18_0030ac20_candidate"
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

    uc.mem_write(G_CAMP_MESSAGE_BUNDLE_ADDR, struct.pack("<I", scenario.bundle_ptr))
    row_buf = bytearray(0x40)
    row_buf[0x2B] = scenario.row_byte_2b & 0xFF
    uc.mem_write(scenario.row_addr, bytes(row_buf))
    uc.mem_write(scenario.work_alloc_addr, b"\x55" * BUSTUP_TEX_WORK_SIZE)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    allocated_size = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "Flag_CheckEventBit":
            ret = scenario.event_bit_set
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0], "ret": ret})
        elif name == "AsdTable_FindNpcRow":
            ret = scenario.row_addr
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0], "ret": ret})
        elif name == "AsdTable_GetRowEntry":
            ret = scenario.row_entry_1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1], "ret": ret})
        elif name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            allocated_size = r3
            ptr = scenario.work_alloc_addr
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdMem_Zero":
            if r1 > 0:
                uc_inst.mem_write(r0, b"\x00" * r1)
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdScene_LoadMode":
            ret = scenario.scene_load_mode
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [], "ret": ret})
        elif name == "AsdRow_Has":
            ret = scenario.row_has
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1, r2, r3], "ret": ret})
        elif name == "AsdRow_Request":
            ret = scenario.row_data_req
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1, r2, r3], "ret": ret})
        elif name == "AsdRow_LoadNow":
            ret = scenario.row_data_now
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1], "ret": ret})
        elif name == "AsdTask_CreateCalc":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            task_name = read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.task_handle)
            trace.append(
                {
                    "name": name,
                    "task_name": task_name,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": scenario.task_handle,
                }
            )

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.request_id & 0xFFFFFFFF)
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

    work_after = bytes(uc.mem_read(scenario.work_alloc_addr, BUSTUP_TEX_WORK_SIZE))

    return {
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "trace": trace,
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
        and a["work_bytes"] == b["work_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="gate_blocked_early_exit",
            request_id=0x1234,
            mode=0,
            event_bit_set=1,
            row_entry_1=0,
            scene_load_mode=0,
            row_has=0,
            bundle_ptr=0x21000000,
            row_addr=DATA_ADDR + 0x0100,
            work_alloc_addr=DATA_ADDR + 0x1000,
            row_data_req=0x31000001,
            row_data_now=0x32000001,
            task_handle=0x41000001,
            row_byte_2b=0x5A,
        ),
        Scenario(
            label="gate_open_mode0_idle",
            request_id=0x2222,
            mode=0,
            event_bit_set=1,
            row_entry_1=0x22000100,
            scene_load_mode=0,
            row_has=1,
            bundle_ptr=0x21000002,
            row_addr=DATA_ADDR + 0x0200,
            work_alloc_addr=DATA_ADDR + 0x2000,
            row_data_req=0x31000002,
            row_data_now=0x32000002,
            task_handle=0x41000002,
            row_byte_2b=0xA5,
        ),
        Scenario(
            label="nogate_mode0_busy",
            request_id=0x3333,
            mode=0,
            event_bit_set=0,
            row_entry_1=0,
            scene_load_mode=1,
            row_has=0,
            bundle_ptr=0x21000003,
            row_addr=DATA_ADDR + 0x0300,
            work_alloc_addr=DATA_ADDR + 0x3000,
            row_data_req=0x31000003,
            row_data_now=0x32000003,
            task_handle=0x41000003,
            row_byte_2b=0x3C,
        ),
        Scenario(
            label="nogate_mode1_idle_row_hit",
            request_id=0x4444,
            mode=1,
            event_bit_set=0,
            row_entry_1=0,
            scene_load_mode=0,
            row_has=1,
            bundle_ptr=0x21000004,
            row_addr=DATA_ADDR + 0x0400,
            work_alloc_addr=DATA_ADDR + 0x4000,
            row_data_req=0x31000004,
            row_data_now=0x32000004,
            task_handle=0x41000004,
            row_byte_2b=0x7F,
        ),
        Scenario(
            label="nogate_mode1_idle_row_miss",
            request_id=0x5555,
            mode=1,
            event_bit_set=0,
            row_entry_1=0,
            scene_load_mode=0,
            row_has=0,
            bundle_ptr=0x21000005,
            row_addr=DATA_ADDR + 0x0500,
            work_alloc_addr=DATA_ADDR + 0x5000,
            row_data_req=0x31000005,
            row_data_now=0x32000005,
            task_handle=0x41000005,
            row_byte_2b=0x00,
        ),
        Scenario(
            label="nogate_mode1_busy",
            request_id=0x6666,
            mode=1,
            event_bit_set=0,
            row_entry_1=0,
            scene_load_mode=1,
            row_has=1,
            bundle_ptr=0x21000006,
            row_addr=DATA_ADDR + 0x0600,
            work_alloc_addr=DATA_ADDR + 0x6000,
            row_data_req=0x31000006,
            row_data_now=0x32000006,
            task_handle=0x41000006,
            row_byte_2b=0xFF,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                request_id=rng.randint(0, 0xFFFFFFFF),
                mode=rng.choice([0, 1, rng.randint(2, 0xFFFFFFFF)]),
                event_bit_set=rng.choice([0, 1]),
                row_entry_1=rng.choice([0, rng.randint(1, 0xFFFFFFFF)]),
                scene_load_mode=rng.choice([0, 1, rng.randint(-128, 127) & 0xFFFFFFFF]),
                row_has=rng.choice([0, 1]),
                bundle_ptr=rng.randint(0x10000000, 0xEFFFFFFF),
                row_addr=DATA_ADDR + 0x0700 + idx * 0x40,
                work_alloc_addr=DATA_ADDR + 0x10000 + idx * 0x200,
                row_data_req=rng.randint(1, 0xFFFFFFFF),
                row_data_now=rng.randint(1, 0xFFFFFFFF),
                task_handle=rng.randint(1, 0xFFFFFFFF),
                row_byte_2b=rng.randint(0, 255),
            )
        )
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
        early_exit = scenario.event_bit_set != 0 and scenario.row_entry_1 == 0
        if early_exit:
            layout_ok = (
                orig["allocated_size"] == 0
                and cand["allocated_size"] == 0
                and len(cand["trace"]) == 3
            )
        else:
            req_id, row_ptr = struct.unpack_from("<II", cand["work_bytes"], 0x00)
            field_18 = struct.unpack_from("<i", cand["work_bytes"], 0x18)[0]
            field_84 = struct.unpack_from("<i", cand["work_bytes"], 0x84)[0]
            field_30, field_31 = cand["work_bytes"][0x30], cand["work_bytes"][0x31]
            field_7c = cand["work_bytes"][0x7C]
            expected_7c = 1 if scenario.scene_load_mode != 0 else 0
            layout_ok = (
                orig["allocated_size"] == BUSTUP_TEX_WORK_SIZE
                and cand["allocated_size"] == BUSTUP_TEX_WORK_SIZE
                and req_id == (scenario.request_id & 0xFFFFFFFF)
                and row_ptr == scenario.row_addr
                and field_18 == -1
                and field_84 == -1
                and field_30 == 0
                and field_31 == 1
                and field_7c == expected_7c
            )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "request_id": hex(scenario.request_id),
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
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(BustupTexWork), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(BustupTexWork) - 4u, 1u)",
            scenarios[1],
        ),
        (
            "wrong_gate_bit",
            "constexpr u32 kEventBitBustupTexGate = 0x522u;",
            "constexpr u32 kEventBitBustupTexGate = 0x521u;",
            scenarios[0],
        ),
        (
            "wrong_busy_field_7c",
            "work->field_7c = 1u;",
            "work->field_7c = 0u;",
            scenarios[2],
        ),
        (
            "wrong_default_scale",
            "constexpr f32 kDefaultScale = 25.0f;",
            "constexpr f32 kDefaultScale = 24.0f;",
            scenarios[1],
        ),
        (
            "wrong_request_flags",
            "constexpr u32 kRowRequestFlags = 0x00010000u;",
            "constexpr u32 kRowRequestFlags = 0x00020000u;",
            scenarios[3],
        ),
        (
            "wrong_task_name",
            '"EVE_BustupTex",',
            '"EVE_BustupTey",',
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
            "reason": "Direct differential harness exercises gate early exit, gate open mode 0, busy/idle scene load modes, mode 1 row hit (AsdRow_Request) and row miss (AsdRow_LoadNow), plus randomized cases, BustupTexWork layout (0x90 bytes), and all 10 callee traces.",
        },
        "limitations": [
            "All ten extern callees (Flag_CheckEventBit 0x002C0BA8, AsdTable_FindNpcRow 0x00245B44, AsdTable_GetRowEntry 0x002AEF6C, AsdMem_Alloc 0x002C4B84, AsdMem_Zero 0x002C4B30, AsdScene_LoadMode 0x002C1F28, AsdRow_Has 0x002AEC20, AsdRow_Request 0x002AEB78, AsdRow_LoadNow 0x002C5AB8, AsdTask_CreateCalc 0x002C5978) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/string tracing.",
            "The dead loads of 0x484 and the BustupTex.cpp path literal at 0x0030AC58..0x0030AC5C are overwritten before AsdMem_Alloc and have no observable effect.",
            "The mode==0 path preserves the ROM's unused read of row[0x2B] via a volatile load.",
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
