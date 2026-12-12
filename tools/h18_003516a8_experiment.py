#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003516a8 (helper_S4Player_func_003516a8)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003516a8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003516a8-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x003516A8
FUNC_END = 0x003518D0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 552 bytes

G_S4PLAYER_ADDR = 0x0044D158
G_S4PLAYER_SIZE = 0x08
S4PLAYER_SIZE = 0x55C
HEAP_SIZE = 0x18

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

ASD_DECODER_RESET = 0x0034EF48
ASD_SYNC_INIT = 0x002C541C
ASD_PLAYER_INIT_LOCK = 0x002C3B00
ASD_SYNC_SIGNAL = 0x002C4244
ASD_WORK_ALLOC = 0x002C34A4
ASD_MEMORY_ALLOC_HEAP = 0x002C23F8
ASD_HEAP_INIT = 0x002BCF34
ASD_THREAD_CREATE = 0x002BCE50
ASD_KERNEL_ABORT = 0x002C5468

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
    ASD_DECODER_RESET: "AsdDecoder_Reset",
    ASD_SYNC_INIT: "AsdSync_Init",
    ASD_PLAYER_INIT_LOCK: "AsdPlayer_InitLock",
    ASD_SYNC_SIGNAL: "AsdSync_Signal",
    ASD_WORK_ALLOC: "AsdWork_Alloc",
    ASD_MEMORY_ALLOC_HEAP: "AsdMemory_AllocHeap",
    ASD_HEAP_INIT: "AsdHeap_Init",
    ASD_THREAD_CREATE: "AsdThread_Create",
    ASD_KERNEL_ABORT: "AsdKernel_AbortOnFailure",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    player_addr: int
    source: int
    data: int
    frame: int
    arg4: int
    arg5: int
    initial_player_byte: int
    initial_global_byte: int
    work_buf_addr: int
    heap_addr: int
    heap_field_08: int
    heap_field_0c: int
    thread_result: int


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
    source: Path = SOURCE, symbol: str = "h18_003516a8_candidate"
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

    uc.mem_write(
        scenario.player_addr,
        bytes([scenario.initial_player_byte & 0xFF]) * S4PLAYER_SIZE,
    )
    uc.mem_write(
        G_S4PLAYER_ADDR,
        bytes([scenario.initial_global_byte & 0xFF]) * G_S4PLAYER_SIZE,
    )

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
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdDecoder_Reset":
            uc_inst.mem_write(r0, struct.pack("<II", 0x44454300, 0x44454301))
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdSync_Init":
            uc_inst.mem_write(r0, struct.pack("<II", r1, 0x53594E43))
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdPlayer_InitLock":
            uc_inst.mem_write(r0, struct.pack("<I", 0x4C4F434B))
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdSync_Signal":
            uc_inst.mem_write(r0 + 4, struct.pack("<I", 0x5349474E))
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdWork_Alloc":
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            ptr = scenario.work_buf_addr
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xBB" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0, s1], "ret": ptr})
        elif name == "AsdMemory_AllocHeap":
            ptr = scenario.heap_addr
            if ptr != 0 and r0 > 0:
                uc_inst.mem_write(ptr, b"\xCC" * r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0], "ret": ptr})
        elif name == "AsdHeap_Init":
            if r0 != 0:
                uc_inst.mem_write(
                    r0,
                    struct.pack(
                        "<IIIIB",
                        0x11111111,
                        r1,
                        scenario.heap_field_08,
                        scenario.heap_field_0c,
                        1,
                    ),
                )
            trace.append({"name": name, "args": [r0, r1, r2]})
        elif name == "AsdThread_Create":
            stack_size, priority, processor, arg7 = struct.unpack(
                "<IIII", bytes(uc_inst.mem_read(sp, 16))
            )
            desc = list(struct.unpack("<IIII", bytes(uc_inst.mem_read(r1, 16))))
            thread_arg = struct.unpack("<I", bytes(uc_inst.mem_read(r3, 4)))[0]
            uc_inst.mem_write(r0, struct.pack("<II", r2, thread_arg))
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.thread_result & 0xFFFFFFFF)
            trace.append(
                {
                    "name": name,
                    "args": [r0, desc, r2, thread_arg, stack_size, priority, processor, arg7],
                    "ret": scenario.thread_result & 0xFFFFFFFF,
                }
            )
        elif name == "AsdKernel_AbortOnFailure":
            trace.append({"name": name, "args": [r0]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.mem_write(SP_INIT, struct.pack("<II", scenario.arg4 & 0xFFFFFFFF, scenario.arg5 & 0xFFFFFFFF))
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.player_addr & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.source & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.data & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, scenario.frame & 0xFFFFFFFF)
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

    player_after = bytes(uc.mem_read(scenario.player_addr, S4PLAYER_SIZE))
    global_after = bytes(uc.mem_read(G_S4PLAYER_ADDR, G_S4PLAYER_SIZE))
    heap_after = bytes(uc.mem_read(scenario.heap_addr, HEAP_SIZE))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "player_bytes": player_after,
        "global_bytes": global_after,
        "heap_bytes": heap_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["player_bytes"] == b["player_bytes"]
        and a["global_bytes"] == b["global_bytes"]
        and a["heap_bytes"] == b["heap_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="valid_default",
            player_addr=DATA_ADDR + 0x1000,
            source=1,
            data=DATA_ADDR + 0x10000,
            frame=DATA_ADDR + 0x11000,
            arg4=DATA_ADDR + 0x12000,
            arg5=DATA_ADDR + 0x13000,
            initial_player_byte=0xA5,
            initial_global_byte=0x5A,
            work_buf_addr=DATA_ADDR + 0x20000,
            heap_addr=DATA_ADDR + 0x24000,
            heap_field_08=0x100,
            heap_field_0c=0x400,
            thread_result=0,
        ),
        Scenario(
            label="valid_arg5_null_thread_fail",
            player_addr=DATA_ADDR + 0x2000,
            source=3,
            data=DATA_ADDR + 0x14000,
            frame=DATA_ADDR + 0x15000,
            arg4=DATA_ADDR + 0x16000,
            arg5=0,
            initial_player_byte=0x33,
            initial_global_byte=0x00,
            work_buf_addr=DATA_ADDR + 0x25000,
            heap_addr=DATA_ADDR + 0x29000,
            heap_field_08=0x200,
            heap_field_0c=0x600,
            thread_result=0xD8A00001,
        ),
        Scenario(
            label="invalid_source_zero",
            player_addr=DATA_ADDR + 0x3000,
            source=0,
            data=DATA_ADDR + 0x10000,
            frame=DATA_ADDR + 0x11000,
            arg4=DATA_ADDR + 0x12000,
            arg5=DATA_ADDR + 0x13000,
            initial_player_byte=0x77,
            initial_global_byte=0x88,
            work_buf_addr=DATA_ADDR + 0x20000,
            heap_addr=DATA_ADDR + 0x24000,
            heap_field_08=0x100,
            heap_field_0c=0x400,
            thread_result=0,
        ),
        Scenario(
            label="invalid_data_null",
            player_addr=DATA_ADDR + 0x3000,
            source=1,
            data=0,
            frame=DATA_ADDR + 0x11000,
            arg4=DATA_ADDR + 0x12000,
            arg5=DATA_ADDR + 0x13000,
            initial_player_byte=0x77,
            initial_global_byte=0x88,
            work_buf_addr=DATA_ADDR + 0x20000,
            heap_addr=DATA_ADDR + 0x24000,
            heap_field_08=0x100,
            heap_field_0c=0x400,
            thread_result=0,
        ),
        Scenario(
            label="invalid_frame_null",
            player_addr=DATA_ADDR + 0x3000,
            source=1,
            data=DATA_ADDR + 0x10000,
            frame=0,
            arg4=DATA_ADDR + 0x12000,
            arg5=DATA_ADDR + 0x13000,
            initial_player_byte=0x77,
            initial_global_byte=0x88,
            work_buf_addr=DATA_ADDR + 0x20000,
            heap_addr=DATA_ADDR + 0x24000,
            heap_field_08=0x100,
            heap_field_0c=0x400,
            thread_result=0,
        ),
        Scenario(
            label="invalid_arg4_null",
            player_addr=DATA_ADDR + 0x3000,
            source=1,
            data=DATA_ADDR + 0x10000,
            frame=DATA_ADDR + 0x11000,
            arg4=0,
            arg5=DATA_ADDR + 0x13000,
            initial_player_byte=0x77,
            initial_global_byte=0x88,
            work_buf_addr=DATA_ADDR + 0x20000,
            heap_addr=DATA_ADDR + 0x24000,
            heap_field_08=0x100,
            heap_field_0c=0x400,
            thread_result=0,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                player_addr=DATA_ADDR + 0x4000 + idx * 0x1000,
                source=rng.randint(1, 0xFFFFFFFF),
                data=rng.randint(1, 0xFFFFFFFF),
                frame=rng.randint(1, 0xFFFFFFFF),
                arg4=rng.randint(1, 0xFFFFFFFF),
                arg5=rng.randint(0, 0xFFFFFFFF),
                initial_player_byte=rng.randint(0, 255),
                initial_global_byte=rng.randint(0, 255),
                work_buf_addr=DATA_ADDR + 0x2A000 + idx * 0x3000,
                heap_addr=DATA_ADDR + 0x2C000 + idx * 0x3000,
                heap_field_08=rng.randint(0x40, 0x400),
                heap_field_0c=rng.randint(0x40, 0x400),
                thread_result=0 if (idx % 2 == 0) else 0x80000001,
            )
        )
    return scenarios


def check_layout(cand: dict[str, Any], scenario: Scenario) -> bool:
    if scenario.source == 0 or scenario.data == 0 or scenario.frame == 0 or scenario.arg4 == 0:
        return (
            cand["r0"] == 0
            and len(cand["trace"]) == 0
            and cand["player_bytes"] == bytes([scenario.initial_player_byte]) * S4PLAYER_SIZE
            and cand["global_bytes"] == bytes([scenario.initial_global_byte]) * G_S4PLAYER_SIZE
        )

    expected_calls = 9 if (scenario.thread_result & 0x80000000) else 8
    if cand["r0"] != 1 or len(cand["trace"]) != expected_calls:
        return False

    global_ptrs = struct.unpack_from("<II", cand["global_bytes"], 0)
    if global_ptrs != (scenario.work_buf_addr, scenario.heap_addr):
        return False

    p = cand["player_bytes"]
    return (
        struct.unpack_from("<II", p, 0x14) == (scenario.source, scenario.data)
        and struct.unpack_from("<III", p, 0x1B8)
        == (scenario.frame, scenario.arg4, scenario.arg5)
        and struct.unpack_from("<I", p, 0x548)[0] == 0xFFFFFFFF
        and struct.unpack_from("<I", p, 0x46C)[0] == 0xFFFFFFFF
        and struct.unpack_from("<I", p, 0x470)[0] == 0xFFFFFFFF
        and p[0x10] == 0
        and p[0x11] == 0
        and p[0x54C] == 0
    )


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
        layout_ok = check_layout(cand, scenario)
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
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
            "missing_arg4_null_check",
            "if (source == 0u || data == nullptr || frame == nullptr || arg4 == nullptr)",
            "if (source == 0u || data == nullptr || frame == nullptr)",
            scenarios[5],  # invalid_arg4_null
        ),
        (
            "wrong_field_548_init",
            "player->field_548 = 0xFFFFFFFFu;",
            "player->field_548 = 0u;",
            scenarios[0],
        ),
        (
            "wrong_work_buffer_size",
            "AsdWork_Alloc(0x100u, 0x100u, 0u, 0x2000u, 0x1000u, 1u)",
            "AsdWork_Alloc(0x100u, 0x100u, 0u, 0x1000u, 0x1000u, 1u)",
            scenarios[0],
        ),
        (
            "wrong_thread_priority",
            "0x11u,",
            "0x10u,",
            scenarios[0],
        ),
        (
            "missing_abort_on_failure",
            "if (res < 0) {",
            "if (res > 0) {",
            scenarios[1],  # valid_arg5_null_thread_fail
        ),
        (
            "wrong_thread_desc_fn1",
            "kS4PlayerDesc1Addr,",
            "kS4PlayerDesc2Addr,",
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
            "reason": "Single caller at 0x0032B6E0 (nn_sdk_func_0032b5f8+0xe8); 6-arg AAPCS validation, S4Player field resets, g_S4Player global buffer/heap initialization, and thread creation are verified directly.",
        },
        "limitations": [
            "All nine extern callees (AsdDecoder_Reset at 0x0034EF48, AsdSync_Init at 0x002C541C, AsdPlayer_InitLock at 0x002C3B00, AsdSync_Signal at 0x002C4244, AsdWork_Alloc at 0x002C34A4, AsdMemory_AllocHeap at 0x002C23F8, AsdHeap_Init at 0x002BCF34, AsdThread_Create at 0x002BCE50, and AsdKernel_AbortOnFailure at 0x002C5468) are stubbed at their code.bin VAs with deterministic memory/return effects and argument tracing.",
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
