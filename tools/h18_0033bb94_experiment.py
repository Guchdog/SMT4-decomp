#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0033bb94 (NkmGrowEvent_func_0033bb94)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0033bb94_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0033bb94-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0033BB94
FUNC_END = 0x0033BDC8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 564 bytes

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
WORK_ADDR = DATA_ADDR + 0x0000
WORK_SIZE = 0x50
ENTRY_ADDR = DATA_ADDR + 0x1000
ENTRY_SIZE = 0x94
CANDIDATES_ADDR = DATA_ADDR + 0x2000
CANDIDATES_ALLOC_SIZE = 0x3EA
STATE_TABLE_ADDR = DATA_ADDR + 0x4000
MAX_SPECIES_ID = 0x1F4

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
BATTLE_GET_TALK_ENTRY = 0x002B9364
CAMP_GET_GROW_STATE = 0x0029EC14
RANDOM_RANGE = 0x002C0BCC
QSORT_THUMB = 0x002B7F0A
GROW_COMPARATOR_ARM = 0x0032B570
SCRIPT_VM_NOTIFY_1 = 0x0029C950
SCRIPT_VM_NOTIFY_2 = 0x00295760
ASD_MEM_FREE = 0x002C4360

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
    BATTLE_GET_TALK_ENTRY: "Battle_GetTalkEntry",
    CAMP_GET_GROW_STATE: "Camp_GetGrowState",
    RANDOM_RANGE: "Random_Range",
    SCRIPT_VM_NOTIFY_1: "ScriptVm_Notify1",
    SCRIPT_VM_NOTIFY_2: "ScriptVm_Notify2",
    ASD_MEM_FREE: "AsdMem_Free",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass(frozen=True)
class Scenario:
    label: str
    species: int
    owned: tuple[int, ...]
    members: tuple[int, ...]
    levels: tuple[int, ...]
    states: tuple[int, ...]  # byte +0x03 for ids 0..500
    promo_roll: int
    pick_seed: int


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
    source: Path = SOURCE, symbol: str = "h18_0033bb94_candidate"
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

    work_buf = bytearray(b"\x5A" * WORK_SIZE)
    for i, val in enumerate(scenario.owned):
        struct.pack_into("<H", work_buf, 0x34 + i * 2, val & 0xFFFF)
    struct.pack_into("<H", work_buf, 0x46, scenario.species & 0xFFFF)
    uc.mem_write(WORK_ADDR, bytes(work_buf))

    entry_buf = bytearray(b"\x3C" * ENTRY_SIZE)
    for i, val in enumerate(scenario.members):
        struct.pack_into("<H", entry_buf, 0x3C + i * 2, val & 0xFFFF)
    for i, val in enumerate(scenario.levels):
        struct.pack_into("<H", entry_buf, 0x4E + i * 4, val & 0xFFFF)
    uc.mem_write(ENTRY_ADDR, bytes(entry_buf))

    state_buf = bytearray(len(scenario.states) * 4)
    for idx, field_03 in enumerate(scenario.states):
        state_buf[idx * 4 + 3] = field_03 & 0xFF
    uc.mem_write(STATE_TABLE_ADDR, bytes(state_buf))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(QSORT_THUMB, BX_LR_THUMB)

    allocated_size = 0
    freed_ptr = 0
    qsort_thumb_ok = False
    rng_call_idx = 0
    trace: list[Any] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size, freed_ptr, rng_call_idx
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
            allocated_size = r3
            if r3 > 0:
                uc_inst.mem_write(CANDIDATES_ADDR, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, CANDIDATES_ADDR)
            trace.append(("alloc", r0, r1, r2, r3, s0, CANDIDATES_ADDR))
        elif name == "Battle_GetTalkEntry":
            uc_inst.reg_write(A.UC_ARM_REG_R0, ENTRY_ADDR)
            trace.append(("talk_entry", r0))
        elif name == "Camp_GetGrowState":
            clamped = r0 if r0 <= MAX_SPECIES_ID else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, STATE_TABLE_ADDR + clamped * 4)
            trace.append(("state", r0))
        elif name == "Random_Range":
            if rng_call_idx == 0:
                ret = scenario.promo_roll
            else:
                ret = (scenario.pick_seed % (r0 + 1)) if r0 < 0x10000 else 0
            rng_call_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append(("rng", r0, ret))
        elif name == "ScriptVm_Notify1":
            trace.append(("notify1", r0))
        elif name == "ScriptVm_Notify2":
            trace.append(("notify2", r0))
        elif name == "AsdMem_Free":
            freed_ptr = r0
            trace.append(("free", r0))

    def on_qsort_thumb(uc_inst: unicorn.Uc, _address: int, _size: int, _user_data: Any) -> None:
        nonlocal qsort_thumb_ok
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR) & 0xFFFFFFFF
        qsort_thumb_ok = bool(cpsr & 0x20)
        if r2 == 2 and r3 == GROW_COMPARATOR_ARM and 0 < r1 <= 64:
            raw = bytes(uc_inst.mem_read(r0, r1 * 2))
            vals = list(struct.unpack(f"<{r1}H", raw))
            vals.sort(reverse=True)
            uc_inst.mem_write(r0, struct.pack(f"<{r1}H", *vals))
        trace.append(("qsort", r1, r2, r3, qsort_thumb_ok))

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_qsort_thumb, begin=QSORT_THUMB, end=QSORT_THUMB)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=100000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    work_after = bytes(uc.mem_read(WORK_ADDR, WORK_SIZE))
    candidates_after = bytes(uc.mem_read(CANDIDATES_ADDR, CANDIDATES_ALLOC_SIZE))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "freed_ptr": freed_ptr,
        "qsort_thumb_ok": qsort_thumb_ok,
        "trace": trace,
        "work_bytes": work_after,
        "candidates_bytes": candidates_after,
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
        and a["qsort_thumb_ok"] == b["qsort_thumb_ok"]
        and a["trace"] == b["trace"]
        and a["work_bytes"] == b["work_bytes"]
        and a["candidates_bytes"] == b["candidates_bytes"]
    )


def make_states(overrides: dict[int, int]) -> tuple[int, ...]:
    arr = [0] * (MAX_SPECIES_ID + 1)
    for k, v in overrides.items():
        arr[k] = v & 0xFF
    return tuple(arr)


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="basic_rank_match",
            species=42,
            owned=(10, 20, 0, 0, 0, 0, 0, 0),
            members=(5, 0, 6, 0, 0, 0, 0, 0),
            levels=(100, 101, 0, 0, 0, 0, 0, 0),
            states=make_states({
                5: 0x84,
                6: 0x87,
                10: 0x87,  # excluded because in owned
                100: 0x87,  # excluded because in levels
                200: 0x87,
                500: 0x87,  # boundary id 0x1F4
            }),
            promo_roll=3,  # >= 3: no promotion
            pick_seed=1,
        ),
        Scenario(
            label="rng_promo_and_fallback",
            species=99,
            owned=(0, 300, 0, 0, 0, 0, 0, 0),
            members=(1, 2, 3, 4, 5, 6, 7, 8),
            levels=(301, 0, 0, 0, 0, 0, 0, 0),
            states=make_states({
                3: 0x85,  # max rank = 5, promo -> 6, none at 6, fallback to 5
                300: 0x85,
                301: 0x85,
                302: 0x85,
                303: 0x45,  # bit 0x80 clear -> excluded
            }),
            promo_roll=2,  # < 3: promotes 5 -> 6
            pick_seed=0,
        ),
        Scenario(
            label="no_candidates_returns_zero",
            species=7,
            owned=(11, 0, 0, 0, 0, 0, 0, 0),
            members=(11, 0, 0, 0, 0, 0, 0, 0),
            levels=(0, 0, 0, 0, 0, 0, 0, 0),
            states=make_states({
                11: 0x82,  # in owned, so skipped
                12: 0x02,  # bit 0x80 clear
            }),
            promo_roll=50,
            pick_seed=0,
        ),
        Scenario(
            label="owned_full_returns_zero",
            species=15,
            owned=(1, 2, 3, 4, 5, 6, 7, 8),
            members=(9, 0, 0, 0, 0, 0, 0, 0),
            levels=(10, 11, 12, 13, 14, 15, 16, 17),
            states=make_states({
                9: 0x83,
                50: 0x83,  # eligible, picked, but owned[] is full -> returns 0
                51: 0x83,
            }),
            promo_roll=10,
            pick_seed=1,
        ),
    ]
    for idx in range(extra_cases):
        owned = tuple(rng.randint(0, 500) if rng.random() < 0.5 else 0 for _ in range(8))
        members = tuple(rng.randint(1, 500) if rng.random() < 0.6 else 0 for _ in range(8))
        levels = tuple(rng.randint(0, 500) for _ in range(8))
        states = tuple(
            (0x80 if rng.random() < 0.35 else 0x00) | rng.randint(0, 12)
            for _ in range(MAX_SPECIES_ID + 1)
        )
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                species=rng.randint(1, 500),
                owned=owned,
                members=members,
                levels=levels,
                states=states,
                promo_roll=rng.randint(0, 98),
                pick_seed=rng.randint(0, 1000),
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
        layout_ok = (
            orig["allocated_size"] == CANDIDATES_ALLOC_SIZE
            and cand["allocated_size"] == CANDIDATES_ALLOC_SIZE
            and orig["freed_ptr"] == CANDIDATES_ADDR
            and cand["freed_ptr"] == CANDIDATES_ADDR
            and orig["qsort_thumb_ok"] is True
            and cand["qsort_thumb_ok"] is True
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "species": scenario.species,
                "ret": cand["r0"],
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
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x3EAu, 1u)",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x3E8u, 1u)",
            scenarios[0],
        ),
        (
            "wrong_rng_promo_threshold",
            "if (Random_Range(0x63u) < 3)",
            "if (Random_Range(0x63u) < 4)",
            scenarios[0],
        ),
        (
            "wrong_scan_limit",
            "for (u32 id = 1u; id <= 0x1F4u; ++id)",
            "for (u32 id = 1u; id < 0x1F4u; ++id)",
            scenarios[0],
        ),
        (
            "wrong_flag_mask",
            "if ((state->field_03 & 0x80u) == 0u)",
            "if ((state->field_03 & 0x40u) == 0u)",
            scenarios[0],
        ),
        (
            "missing_thumb_bit",
            "constexpr u32 kQsortThumbAddr = 0x002B7F0Au | 1u;",
            "constexpr u32 kQsortThumbAddr = 0x002B7F0Au;",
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
            try:
                m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
                detected = not states_equal(orig_ref, m_res)
            except unicorn.UcError:
                detected = True
            controls.append({"name": name, "detected": detected})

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
            "reason": "Single caller at ui_func_003004bc+0x3c (0x003004F8); work->species, work->owned[0..7], candidate buffer alloc/free, Thumb qsort interworking, and u16 return value are verified directly.",
        },
        "limitations": [
            "All eight extern callees (AsdMem_AllocAlign at 0x002C54F0, Battle_GetTalkEntry at 0x002B9364, Camp_GetGrowState at 0x0029EC14, Random_Range at 0x002C0BCC, Thumb qsort at 0x002B7F0A with ARM comparator 0x0032B570, ScriptVm_Notify1 at 0x0029C950, ScriptVm_Notify2 at 0x00295760, and AsdMem_Free at 0x002C4360) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/Thumb-mode tracing.",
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
