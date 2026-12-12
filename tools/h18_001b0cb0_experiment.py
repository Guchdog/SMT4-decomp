#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001B0CB0 (btlMain_Init)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001b0cb0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001b0cb0-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001B0CB0
FUNC_END = 0x001B0FDC
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 812 bytes

G_BTL_MAIN_MANAGER_ADDR = 0x00435D90
BTL_MAIN_MANAGER_SIZE = 12
BTL_MAIN_WORK_SIZE = 0x4A58
BUF_A_SIZE = 0x97E8
BUF_B_SIZE = 0x104A

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000
ARG0_BUF_ADDR = DATA_ADDR + 0x1000
ALLOC_BASE_ADDR = DATA_ADDR + 0x10000

ASD_MEM_ALLOC = 0x002C4B84
CAMP_FUNC_002A8A08 = 0x002A8A08
UI_FUNC_002BCF58 = 0x002BCF58
BATTLE_FUNC_00282E54 = 0x00282E54
ENGINE_FUNC_002C5FF4 = 0x002C5FF4
BTL_MAIN_SETUP = 0x001B6A98
ENGINE_FUNC_002C5978 = 0x002C5978
CAMP_FUNC_002C4C00 = 0x002C4C00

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
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    CAMP_FUNC_002A8A08: "camp_func_002a8a08",
    UI_FUNC_002BCF58: "ui_func_002bcf58",
    BATTLE_FUNC_00282E54: "battle_func_00282e54",
    ENGINE_FUNC_002C5FF4: "engine_func_002c5ff4",
    BTL_MAIN_SETUP: "btlMain_Setup",
    ENGINE_FUNC_002C5978: "engine_func_002c5978",
    CAMP_FUNC_002C4C00: "camp_func_002c4c00",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    arg0_is_null: bool
    arg1: int
    arg0_bytes: bytes
    initial_mgr_byte: int
    setup_44a8_init: int
    val_002a8a08: int
    val_00282e54: int
    proc_handle: int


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
    source: Path = SOURCE, symbol: str = "h18_001b0cb0_candidate"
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

    uc.mem_write(
        G_BTL_MAIN_MANAGER_ADDR,
        bytes([scenario.initial_mgr_byte & 0xFF]) * BTL_MAIN_MANAGER_SIZE,
    )
    if not scenario.arg0_is_null and scenario.arg0_bytes:
        uc.mem_write(ARG0_BUF_ADDR, scenario.arg0_bytes)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    alloc_cursor = ALLOC_BASE_ADDR
    allocated_ptrs: list[tuple[int, int]] = []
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

        if name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            ptr = alloc_cursor
            alloc_cursor = (alloc_cursor + max(r3, 0x100) + 0xFF) & ~0xFF
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            allocated_ptrs.append((ptr, r3))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "camp_func_002a8a08":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.val_002a8a08)
            trace.append({"name": name, "ret": scenario.val_002a8a08})
        elif name == "ui_func_002bcf58":
            uc_inst.mem_write(r0, struct.pack("<III", r1, r2, 0x11112222))
            trace.append({"name": name, "args": [r0, r1, r2]})
        elif name == "battle_func_00282e54":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.val_00282e54)
            trace.append({"name": name, "ret": scenario.val_00282e54})
        elif name == "engine_func_002c5ff4":
            uc_inst.mem_write(r0, struct.pack("<III", r1, r2, 0x33334444))
            trace.append({"name": name, "args": [r0, r1, r2]})
        elif name == "btlMain_Setup":
            uc_inst.mem_write(r0 + 0x60, b"\x55")
            uc_inst.mem_write(r0 + 0x68, struct.pack("<I", 0x12345678))
            uc_inst.mem_write(r0 + 0xC0, struct.pack("<II", 0xAAAAAAA0, 0xAAAAAAA1))
            uc_inst.mem_write(r0 + 0x44A8, struct.pack("<I", scenario.setup_44a8_init))
            trace.append({"name": name, "args": [r0]})
        elif name == "engine_func_002c5978":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            proc_name = read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.proc_handle)
            trace.append(
                {
                    "name": name,
                    "proc_name": proc_name,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": scenario.proc_handle,
                }
            )
        elif name == "camp_func_002c4c00":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            task_name = read_cstr(uc_inst, r0)
            trace.append(
                {
                    "name": name,
                    "task_name": task_name,
                    "args": [r1, r2, r3, s0, s1, s2, s3],
                }
            )

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(
        A.UC_ARM_REG_R0, 0 if scenario.arg0_is_null else (ARG0_BUF_ADDR & 0xFFFFFFFF)
    )
    uc.reg_write(A.UC_ARM_REG_R1, scenario.arg1 & 0xFFFFFFFF)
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

    mgr_after = bytes(uc.mem_read(G_BTL_MAIN_MANAGER_ADDR, BTL_MAIN_MANAGER_SIZE))
    work_ptr, buf_a_ptr, buf_b_ptr = struct.unpack("<III", mgr_after)
    work_after = bytes(uc.mem_read(work_ptr, BTL_MAIN_WORK_SIZE))
    buf_a_after = bytes(uc.mem_read(buf_a_ptr, BUF_A_SIZE))
    buf_b_after = bytes(uc.mem_read(buf_b_ptr, BUF_B_SIZE))

    return {
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_sizes": [sz for _, sz in allocated_ptrs],
        "trace": trace,
        "mgr_bytes": mgr_after,
        "work_bytes": work_after,
        "buf_a_bytes": buf_a_after,
        "buf_b_bytes": buf_b_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_sizes"] == b["allocated_sizes"]
        and a["trace"] == b["trace"]
        and a["mgr_bytes"] == b["mgr_bytes"]
        and a["work_bytes"] == b["work_bytes"]
        and a["buf_a_bytes"] == b["buf_a_bytes"]
        and a["buf_b_bytes"] == b["buf_b_bytes"]
    )


def pack_init_params(
    mode_flag: int,
    val_02: int,
    val_04: int,
    val_06: int,
    val_08: int,
    val_0a: int,
    val_0c: int,
    val_0e: int,
    val_10: int,
) -> bytes:
    return struct.pack(
        "<bBhhhhhBBhh",
        mode_flag,
        0xCC,
        val_02,
        val_04,
        val_06,
        val_08,
        val_0a,
        val_0c,
        0xDD,
        val_0e,
        val_10,
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="null_arg0",
            arg0_is_null=True,
            arg1=0x12,
            arg0_bytes=b"",
            initial_mgr_byte=0x00,
            setup_44a8_init=0x00001000,
            val_002a8a08=0x30001000,
            val_00282e54=0x30002000,
            proc_handle=0x11110001,
        ),
        Scenario(
            label="zero_arg1",
            arg0_is_null=False,
            arg1=0,
            arg0_bytes=struct.pack("<I", 0x12345678),
            initial_mgr_byte=0x5A,
            setup_44a8_init=0x00000001,
            val_002a8a08=0x30001004,
            val_00282e54=0x30002004,
            proc_handle=0x22220002,
        ),
        Scenario(
            label="neg_arg1",
            arg0_is_null=False,
            arg1=-4,
            arg0_bytes=struct.pack("<I", 0xCAFEBABE),
            initial_mgr_byte=0xFF,
            setup_44a8_init=0x80000000,
            val_002a8a08=0x30001008,
            val_00282e54=0x30002008,
            proc_handle=0x33330003,
        ),
        Scenario(
            label="arg1_4",
            arg0_is_null=False,
            arg1=4,
            arg0_bytes=struct.pack("<i", -42),
            initial_mgr_byte=0x11,
            setup_44a8_init=0x00000000,
            val_002a8a08=0x3000100C,
            val_00282e54=0x3000200C,
            proc_handle=0x44440004,
        ),
        Scenario(
            label="arg1_12_mode0",
            arg0_is_null=False,
            arg1=0x12,
            arg0_bytes=pack_init_params(0, -10, 20, -30, 40, -50, 0x7B, -60, 70),
            initial_mgr_byte=0x22,
            setup_44a8_init=0x00000000,
            val_002a8a08=0x30001010,
            val_00282e54=0x30002010,
            proc_handle=0x55550005,
        ),
        Scenario(
            label="arg1_12_mode1",
            arg0_is_null=False,
            arg1=0x12,
            arg0_bytes=pack_init_params(-1, -100, 200, -300, 400, -500, 0xFE, 600, -700),
            initial_mgr_byte=0x33,
            setup_44a8_init=0x00000000,
            val_002a8a08=0x30001014,
            val_00282e54=0x30002014,
            proc_handle=0x66660006,
        ),
        Scenario(
            label="arg1_other",
            arg0_is_null=False,
            arg1=8,
            arg0_bytes=b"\x01\x02\x03\x04\x05\x06\x07\x08",
            initial_mgr_byte=0x44,
            setup_44a8_init=0x00000000,
            val_002a8a08=0x30001018,
            val_00282e54=0x30002018,
            proc_handle=0x77770007,
        ),
    ]
    for idx in range(extra_cases):
        arg1_choice = rng.choice([4, 0x12, 0, -1, 8])
        arg0_bytes = bytes(rng.randint(0, 255) for _ in range(0x14))
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                arg0_is_null=(rng.random() < 0.15),
                arg1=arg1_choice,
                arg0_bytes=arg0_bytes,
                initial_mgr_byte=rng.randint(0, 255),
                setup_44a8_init=rng.randint(0, 0xFFFFFFFF),
                val_002a8a08=rng.randint(1, 0xFFFFFFFF),
                val_00282e54=rng.randint(1, 0xFFFFFFFF),
                proc_handle=rng.randint(1, 0xFFFFFFFF),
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
        expected_sizes = [BTL_MAIN_WORK_SIZE, BUF_A_SIZE, BUF_B_SIZE]
        layout_ok = (
            orig["allocated_sizes"] == expected_sizes
            and cand["allocated_sizes"] == expected_sizes
            and len(orig["trace"]) == 14
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "arg0_is_null": scenario.arg0_is_null,
                "arg1": scenario.arg1,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    by_label = {s.label: s for s in scenarios}
    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_work_size",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(BtlMainWork), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(BtlMainWork) - 4u, 1u)",
            by_label["arg1_4"],
        ),
        (
            "wrong_mode_flag_c4_branch",
            "work->unk_c4 = params->val_02;",
            "work->unk_c0 = params->val_02;",
            by_label["arg1_12_mode1"],
        ),
        (
            "wrong_unk_14c_when_mode_nonzero",
            "work->unk_14c = (params->mode_flag == 0) ? params->val_0c : 0u;",
            "work->unk_14c = params->val_0c;",
            by_label["arg1_12_mode1"],
        ),
        (
            "wrong_fallback_flags",
            "work->flags_44a8 |= 0x202u;",
            "work->flags_44a8 |= 0x200u;",
            by_label["null_arg0"],
        ),
        (
            "wrong_draw_task_priority",
            'camp_func_002c4c00("BTLFADE UR", 0xDEu,',
            'camp_func_002c4c00("BTLFADE UR", 0xDFu,',
            by_label["arg1_4"],
        ),
        (
            "wrong_task_name",
            '"BTLFADE UL"',
            '"BTLFADE XX"',
            by_label["arg1_4"],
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
            "reason": "Registered via function pointer in .data at 0x00446E3C; all arg0/arg1 branches (null/<=0, arg1==4, arg1==0x12 with mode_flag==0 and !=0, other arg1>0), BtlMainManager/BtlMainWork memory effects, and process/draw-task registrations are verified directly.",
        },
        "limitations": [
            "All eight extern callees (AsdMem_Alloc at 0x002C4B84, camp_func_002a8a08 at 0x002A8A08, ui_func_002bcf58 at 0x002BCF58, battle_func_00282e54 at 0x00282E54, engine_func_002c5ff4 at 0x002C5FF4, btlMain_Setup at 0x001B6A98, engine_func_002c5978 at 0x002C5978, and camp_func_002c4c00 at 0x002C4C00) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/string tracing.",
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
