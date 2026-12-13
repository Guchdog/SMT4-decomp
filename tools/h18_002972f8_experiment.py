#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002972f8 (scrScriptProcess_func_002972f8)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002972f8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002972f8-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002972F8
FUNC_END = 0x00297674
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 892 bytes

G_SCR_SCRIPT_PROCESS_LIST_ADDR = 0x0044DE78
SCR_SCRIPT_PROCESS_LIST_SIZE = 0x0C
SCR_SCRIPT_PROCESS_SIZE = 0x10C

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
SCRIPT_ADDR = DATA_ADDR + 0x00001000
OLD_HEAD_ADDR = DATA_ADDR + 0x00008000
OLD_TAIL_ADDR = DATA_ADDR + 0x00009000
ALLOC_BASE_ADDR = DATA_ADDR + 0x00010000

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_MEM_ZERO = 0x002C4B30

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
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_MEM_ZERO: "AsdMem_Zero",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    magic: bytes
    descriptors: tuple[tuple[int, int], ...]  # (type, offset)
    commands_count: int
    value_count: int
    float_count: int
    proc_name: bytes
    field_018: int
    msg: int
    initial_list_count: int
    has_existing_tail: bool
    fail_alloc: bool = False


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
    source: Path = SOURCE, symbol: str = "h18_002972f8_candidate"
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


def build_script_blob(scenario: Scenario) -> bytes:
    # Reserve header (0x20) + descriptors (N * 0x10, at least 0x10) + payloads
    desc_bytes_len = max(0x10, len(scenario.descriptors) * 0x10)
    payload_base = 0x20 + desc_bytes_len
    # Align payloads cleanly
    name_off = payload_base
    value_off = name_off + 0x40
    second_off = value_off + 0x40
    extra_off = second_off + 0x40
    total_size = extra_off + 0x40

    buf = bytearray(total_size)
    buf[8:12] = scenario.magic[:4]
    struct.pack_into("<i", buf, 0x10, len(scenario.descriptors))
    struct.pack_into("<hh", buf, 0x14, scenario.value_count, scenario.float_count)

    offset_map = {
        0: name_off,
        1: value_off,
        2: second_off,
        3: extra_off,
        4: extra_off,
    }
    for idx, (dtype, custom_off) in enumerate(scenario.descriptors):
        off_val = custom_off if custom_off >= 0 else offset_map.get(dtype, extra_off)
        struct.pack_into("<IIII", buf, 0x20 + idx * 0x10, dtype, 0x1111 + idx, 0x2222 + idx, off_val)

    struct.pack_into("<i", buf, 0x28, scenario.commands_count)

    name_bytes = scenario.proc_name[:0x17] + b"\x00"
    buf[name_off : name_off + len(name_bytes)] = name_bytes
    struct.pack_into("<i", buf, name_off + 0x18, scenario.field_018)
    return bytes(buf)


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

    script_blob = build_script_blob(scenario)
    uc.mem_write(SCRIPT_ADDR, script_blob)

    uc.mem_write(OLD_HEAD_ADDR, b"\x55" * SCR_SCRIPT_PROCESS_SIZE)
    uc.mem_write(OLD_TAIL_ADDR, b"\x66" * SCR_SCRIPT_PROCESS_SIZE)
    if scenario.has_existing_tail:
        uc.mem_write(
            G_SCR_SCRIPT_PROCESS_LIST_ADDR,
            struct.pack("<III", scenario.initial_list_count, OLD_HEAD_ADDR, OLD_TAIL_ADDR),
        )
    else:
        uc.mem_write(
            G_SCR_SCRIPT_PROCESS_LIST_ADDR,
            struct.pack("<III", scenario.initial_list_count, 0, 0),
        )

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    alloc_cursor = ALLOC_BASE_ADDR
    allocs: list[tuple[int, int]] = []
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_cursor
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_AllocAlign":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            if scenario.fail_alloc:
                ptr = 0
            else:
                ptr = alloc_cursor
                alloc_cursor = (alloc_cursor + max(r3, 0x10) + 0xFF) & ~0xFF
                if r3 > 0:
                    uc_inst.mem_write(ptr, b"\xAA" * r3)
                allocs.append((ptr, r3))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdMem_Zero":
            if r0 != 0 and r1 > 0:
                uc_inst.mem_write(r0, b"\x00" * r1)
            trace.append({"name": name, "args": [r0, r1]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, SCRIPT_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.msg & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    list_after = bytes(uc.mem_read(G_SCR_SCRIPT_PROCESS_LIST_ADDR, SCR_SCRIPT_PROCESS_LIST_SIZE))
    old_tail_after = bytes(uc.mem_read(OLD_TAIL_ADDR, SCR_SCRIPT_PROCESS_SIZE))
    alloc_bytes = [bytes(uc.mem_read(ptr, size)) for ptr, size in allocs]

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "list_bytes": list_after,
        "old_tail_bytes": old_tail_after,
        "allocs": allocs,
        "alloc_bytes": alloc_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["list_bytes"] == b["list_bytes"]
        and a["old_tail_bytes"] == b["old_tail_bytes"]
        and a["allocs"] == b["allocs"]
        and a["alloc_bytes"] == b["alloc_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="valid_empty_list_with_arrays",
            magic=b"FLW0",
            descriptors=((0, -1), (1, -1), (2, -1), (3, -1), (4, -1)),
            commands_count=4,
            value_count=3,
            float_count=4,
            proc_name=b"titleConfig",
            field_018=0x12345678,
            msg=0x20005000,
            initial_list_count=0,
            has_existing_tail=False,
        ),
        Scenario(
            label="valid_append_existing_tail_no_arrays",
            magic=b"FLW0",
            descriptors=((0, -1), (2, -1)),
            commands_count=1,
            value_count=0,
            float_count=-2,
            proc_name=b"onesRoom",
            field_018=-42,
            msg=0,
            initial_list_count=2,
            has_existing_tail=True,
        ),
        Scenario(
            label="invalid_magic",
            magic=b"FLW1",
            descriptors=((0, -1), (2, -1)),
            commands_count=1,
            value_count=2,
            float_count=2,
            proc_name=b"badMagic",
            field_018=1,
            msg=0x1000,
            initial_list_count=0,
            has_existing_tail=False,
        ),
        Scenario(
            label="invalid_descriptor_type_5",
            magic=b"FLW0",
            descriptors=((0, -1), (5, -1), (2, -1)),
            commands_count=1,
            value_count=1,
            float_count=1,
            proc_name=b"badType",
            field_018=2,
            msg=0x2000,
            initial_list_count=0,
            has_existing_tail=False,
        ),
        Scenario(
            label="missing_second_offset",
            magic=b"FLW0",
            descriptors=((0, -1), (1, -1)),
            commands_count=1,
            value_count=1,
            float_count=1,
            proc_name=b"noSecond",
            field_018=3,
            msg=0x3000,
            initial_list_count=0,
            has_existing_tail=False,
        ),
        Scenario(
            label="non_positive_commands_count",
            magic=b"FLW0",
            descriptors=((0, -1), (2, -1)),
            commands_count=0,
            value_count=1,
            float_count=1,
            proc_name=b"zeroCmds",
            field_018=4,
            msg=0x4000,
            initial_list_count=0,
            has_existing_tail=False,
        ),
        Scenario(
            label="alloc_null_failure",
            magic=b"FLW0",
            descriptors=((0, -1), (2, -1)),
            commands_count=2,
            value_count=2,
            float_count=2,
            proc_name=b"oomProc",
            field_018=5,
            msg=0x5000,
            initial_list_count=1,
            has_existing_tail=True,
            fail_alloc=True,
        ),
    ]
    for idx in range(extra_cases):
        descs = [(0, -1), (2, -1)]
        if rng.choice([True, False]):
            descs.append((1, -1))
        if rng.choice([True, False]):
            descs.append((3, -1))
        if rng.choice([True, False]):
            descs.append((4, -1))
        rng.shuffle(descs)
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                magic=b"FLW0",
                descriptors=tuple(descs),
                commands_count=rng.randint(1, 20),
                value_count=rng.randint(-1, 6),
                float_count=rng.randint(-1, 6),
                proc_name=f"scr_{idx}_{rng.randint(10, 99)}".encode("ascii"),
                field_018=rng.randint(-0x7FFFFFFF, 0x7FFFFFFF),
                msg=rng.randint(0, 0xFFFFFFFF),
                initial_list_count=rng.randint(0, 10),
                has_existing_tail=rng.choice([True, False]),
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
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "returned_ptr": hex(cand["r0"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_magic_byte",
            "base[11] != 0x30",
            "base[11] != 0x31",
            scenarios[0],
        ),
        (
            "wrong_descriptor_bound",
            "if (desc->type >= 5u)",
            "if (desc->type >= 6u)",
            scenarios[3],
        ),
        (
            "wrong_alloc_size",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(ScrScriptProcess), 0u)",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(ScrScriptProcess) - 4u, 0u)",
            scenarios[0],
        ),
        (
            "wrong_values_stride",
            "static_cast<u32>(value_count) * 4u",
            "static_cast<u32>(value_count) * 2u",
            scenarios[0],
        ),
        (
            "wrong_list_link_tail",
            "old_tail->next = process;",
            "old_tail->prev = process;",
            scenarios[1],
        ),
        (
            "wrong_list_count",
            "++list->count;",
            "list->count += 2u;",
            scenarios[0],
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
            "reason": "68 callers across script_vm, Result_Calc, FlowScript_EventVmExecute, onesRoom_Init, and clearSave_func_001e1118; FLW0 magic validation, descriptor table dispatch, ScrScriptProcess allocation/initialization, value/float array allocation, and g_ScrScriptProcessList linkage are verified directly.",
        },
        "limitations": [
            "Both extern callees (AsdMem_AllocAlign at 0x002C54F0 and AsdMem_Zero at 0x002C4B30) are stubbed at their code.bin VAs with deterministic memory/return effects and argument tracing.",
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
