#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002f6734 (WhisperEffect_func_002f6734)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002f6734_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002f6734/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002F6734
FUNC_END = 0x002F6A3C
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 776 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000
WORK_ALLOC_ADDR = DATA_ADDR + 0x0100
TALK_ROW_ADDR = DATA_ADDR + 0x1000
CALC_TASK_ADDR = 0x31001000

GLOBAL_WHISPER_ADDR = 0x0044DC50
WORK_SIZE = 0x1B8

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_MEM_ZERO = 0x002C4B30
ASD_TM_TEX_INIT = 0x002C5B04
ASD_RES_REQUEST = 0x002A6214
UI_RANDOM_RANGE = 0x00297004
BATTLE_GET_TALK_ENTRY = 0x002B9364
ASD_TASK_CREATE_CALC = 0x002C5978
ASD_TASK_CREATE_DRAW = 0x002C4C00
SCRIPT_VM_NOTIFY = 0x0029C650
SOUND_REQUEST_BGM = 0x002A0640

ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_MEM_ZERO: "AsdMem_Zero",
    ASD_TM_TEX_INIT: "AsdTMTexTable_Init",
    ASD_RES_REQUEST: "AsdRes_Request",
    UI_RANDOM_RANGE: "Ui_RandomRange",
    BATTLE_GET_TALK_ENTRY: "Battle_GetTalkEntry",
    ASD_TASK_CREATE_CALC: "AsdTask_CreateCalc",
    ASD_TASK_CREATE_DRAW: "AsdTask_CreateDraw",
    SCRIPT_VM_NOTIFY: "ScriptVm_Notify",
    SOUND_REQUEST_BGM: "Sound_RequestBgm",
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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9, A.UC_ARM_REG_D10, A.UC_ARM_REG_D11]
VFP_CALLEE_SENTINELS = [
    0x1122334455667788,
    0x99AABBCCDDEEFF00,
    0x0F1E2D3C4B5A6978,
    0x87654321FEDCBA98,
]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    id_arg: int
    talk_byte_32: int
    rng_values: tuple[int, ...]  # 7 values: 2 float + 5 entry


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
    source: Path = SOURCE, symbol: str = "h18_002f6734_candidate"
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


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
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

    uc.mem_write(GLOBAL_WHISPER_ADDR, struct.pack("<I", 0xCAFEBABE))
    uc.mem_write(WORK_ALLOC_ADDR, b"\xAA" * WORK_SIZE)
    uc.mem_write(TALK_ROW_ADDR, b"\x00" * 0x40)
    uc.mem_write(TALK_ROW_ADDR + 0x32, bytes([scenario.talk_byte_32 & 0xFF]))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    rng_idx = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal rng_idx
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_AllocAlign":
            (s0,) = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))
            uc_inst.reg_write(A.UC_ARM_REG_R0, WORK_ALLOC_ADDR)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": WORK_ALLOC_ADDR})
        elif name == "AsdMem_Zero":
            uc_inst.mem_write(r0, b"\x00" * r1)
            trace.append({"name": name, "args": [r0, r1]})
        elif name in ("AsdTMTexTable_Init", "AsdRes_Request"):
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "Ui_RandomRange":
            val = scenario.rng_values[rng_idx]
            rng_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0, r1], "ret": val})
        elif name == "Battle_GetTalkEntry":
            uc_inst.reg_write(A.UC_ARM_REG_R0, TALK_ROW_ADDR)
            trace.append({"name": name, "args": [r0], "ret": TALK_ROW_ADDR})
        elif name == "AsdTask_CreateCalc":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            uc_inst.reg_write(A.UC_ARM_REG_R0, CALC_TASK_ADDR)
            trace.append(
                {
                    "name": name,
                    "label": read_cstr(uc_inst, r0),
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": CALC_TASK_ADDR,
                }
            )
        elif name == "AsdTask_CreateDraw":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            trace.append(
                {
                    "name": name,
                    "label": read_cstr(uc_inst, r0),
                    "args": [r1, r2, r3, s0, s1, s2, s3],
                }
            )
        elif name == "ScriptVm_Notify":
            trace.append({"name": name, "args": [r0]})
        elif name == "Sound_RequestBgm":
            trace.append({"name": name, "args": [r0, r1, r2]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.id_arg & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    global_ptr = struct.unpack("<I", bytes(uc.mem_read(GLOBAL_WHISPER_ADDR, 4)))[0]
    work_bytes = bytes(uc.mem_read(WORK_ALLOC_ADDR, WORK_SIZE))

    return {
        "global_ptr": global_ptr,
        "work_bytes": work_bytes,
        "trace": trace,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d11": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["global_ptr"] == b["global_ptr"]
        and a["work_bytes"] == b["work_bytes"]
        and a["trace"] == b["trace"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d11"] == b["d8_d11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario("id_zero_min_rng", 0, 0, (0, 0, 0, 0, 0, 0, 0)),
        Scenario("id_upper_bits_masked", 0xABCD1234, 0x7F, (255, 128, 13, 12, 9, 8, 11)),
        Scenario("talk_byte_max_255", 0xFFFF, 0xFF, (1, 254, 5, 6, 7, 4, 3)),
        Scenario("mid_values", 0x0042, 0x15, (100, 200, 3, 4, 2, 1, 9)),
    ]
    for i in range(extra_cases):
        id_arg = rng.getrandbits(32)
        talk_b = rng.randint(0, 255)
        rvals = (
            rng.randint(0, 255),
            rng.randint(0, 255),
            rng.randint(0, 13),
            rng.randint(0, 13),
            rng.randint(0, 9),
            rng.randint(0, 9),
            rng.randint(0, 13),
        )
        scenarios.append(Scenario(f"random_{i}", id_arg, talk_b, rvals))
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
            and orig["d8_d11"] == VFP_CALLEE_SENTINELS
            and cand["d8_d11"] == VFP_CALLEE_SENTINELS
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
                "event_id": struct.unpack_from("<I", cand["work_bytes"], 0x0C)[0],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_work_alloc_size",
            "static constexpr u32 kWorkSize = 0x1B8u;",
            "static constexpr u32 kWorkSize = 0x1B4u;",
            scenarios[0],
        ),
        (
            "wrong_block_offset",
            "static constexpr u16 kBlockOffsets[5] = {0x000u, 0x05Cu, 0x0B8u, 0x10Cu, 0x160u};",
            "static constexpr u16 kBlockOffsets[5] = {0x000u, 0x05Cu, 0x0B8u, 0x110u, 0x160u};",
            scenarios[0],
        ),
        (
            "wrong_event_id_base",
            "work->event_id = static_cast<u32>(row[0x32]) + 0x0100008Au;",
            "work->event_id = static_cast<u32>(row[0x32]) + 0x0100008Bu;",
            scenarios[1],
        ),
        (
            "missing_id_uxth_mask",
            "const u8* const row = Battle_GetTalkEntry(id & 0xFFFFu);",
            "const u8* const row = Battle_GetTalkEntry(id);",
            scenarios[1],
        ),
        (
            "wrong_entry_count_2",
            "work->entries[2].count = 0x0Au;",
            "work->entries[2].count = 0x0Eu;",
            scenarios[0],
        ),
        (
            "wrong_bgm_fade_frames",
            "Sound_RequestBgm(work->event_id, 0u, 0x3Cu);",
            "Sound_RequestBgm(work->event_id, 0u, 0x3Du);",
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
            "reason": "Direct differential harness verifies full 0x1B8-byte work struct, global pointer write at 0x0044DC50, all 5 entry pointer triples, float/int constants, uxth masking of id, and all 10 callee traces including task label strings.",
        },
        "limitations": [
            "All 10 extern callees are stubbed at their code.bin VAs with deterministic outputs and full argument/string tracing.",
            "Original ends with a tail call `b #0x2a0640` to Sound_RequestBgm; candidate emits a normal call or tail call with identical observable state on return.",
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
                "address": result["address"],
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "direct_cases": result["direct"]["cases"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
