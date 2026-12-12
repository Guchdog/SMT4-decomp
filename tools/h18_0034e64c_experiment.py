#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0034e64c (helper_S4AudioDevice_func_0034e64c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0034e64c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0034e64c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0034E64C
FUNC_END = 0x0034E828
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 476 bytes

G_S4_AUDIO_DEVICE_ADDR = 0x0044D0F8
S4_AUDIO_DEVICE_SIZE = 0x20
G_S4_AUDIO_THREAD_ADDR = 0x0044D128
S4_AUDIO_THREAD_SIZE = 0x08
G_MOBICLIP_LOCK_ADDR = 0x004C40F8
MOBICLIP_LOCK_SIZE = 0x0C
S4_HEAP_SIZE = 0x18

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
DEVICE_ALLOC_STUB = INJECT_ADDR + 0xE000
RETURN_ADDR = INJECT_ADDR + 0xF000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000

ASD_SOUND_INIT_DSP = 0x0011BD78
NN_SDK_0035A52C = 0x0035A52C
ENGINE_0011BE44 = 0x0011BE44
ENGINE_0011CB3C = 0x0011CB3C
ENGINE_002BCE38 = 0x002BCE38
ASD_MEM_ZERO = 0x002C4B30
ASD_MEMBLOCK_INIT_LOCK = 0x002C3B00
ASD_WORK_ALLOC = 0x002C34A4
ASD_MEMORY_002C23F8 = 0x002C23F8
ASD_HEAP_INIT = 0x002BCF34
ASD_THREAD_CREATE = 0x002BCE50
ASD_KERNEL_ABORT_ON_FAILURE = 0x002C5468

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
    ASD_SOUND_INIT_DSP: "AsdSound_InitDsp",
    NN_SDK_0035A52C: "nn_sdk_func_0035a52c",
    ENGINE_0011BE44: "engine_func_0011be44",
    ENGINE_0011CB3C: "engine_func_0011cb3c",
    ENGINE_002BCE38: "engine_func_002bce38",
    DEVICE_ALLOC_STUB: "device_vtable0_alloc",
    ASD_MEM_ZERO: "AsdMem_Zero",
    ASD_MEMBLOCK_INIT_LOCK: "AsdMemBlock_InitLock",
    ASD_WORK_ALLOC: "AsdWork_Alloc",
    ASD_MEMORY_002C23F8: "AsdMemory_func_002c23f8",
    ASD_HEAP_INIT: "AsdHeap_Init",
    ASD_THREAD_CREATE: "AsdThread_Create",
    ASD_KERNEL_ABORT_ON_FAILURE: "AsdKernel_AbortOnFailure",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    device_addr: int
    count: int
    data_ptr: int
    size: int
    existing_device_ptr: int
    alloc_succeeds: bool
    buffer_addr: int
    heap_buffer_addr: int
    heap_addr: int
    thread_rc: int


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
    source: Path = SOURCE, symbol: str = "h18_0034e64c_candidate"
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
    uc.mem_write(DEVICE_ALLOC_STUB, BX_LR_ARM)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    vtable_addr = scenario.device_addr + 0x40
    uc.mem_write(scenario.device_addr, struct.pack("<I", vtable_addr))
    uc.mem_write(vtable_addr, struct.pack("<I", DEVICE_ALLOC_STUB))

    initial_audio = bytearray([0x5A] * S4_AUDIO_DEVICE_SIZE)
    struct.pack_into("<I", initial_audio, 0x04, scenario.existing_device_ptr)
    uc.mem_write(G_S4_AUDIO_DEVICE_ADDR, bytes(initial_audio))
    uc.mem_write(G_S4_AUDIO_THREAD_ADDR, b"\x5B" * S4_AUDIO_THREAD_SIZE)
    uc.mem_write(G_MOBICLIP_LOCK_ADDR, b"\x5C" * MOBICLIP_LOCK_SIZE)

    for addr in ARM_CALLEE_NAMES:
        if addr != DEVICE_ALLOC_STUB:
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

        if name == "AsdSound_InitDsp":
            trace.append({"name": name})
        elif name == "nn_sdk_func_0035a52c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
            trace.append({"name": name, "args": [r0, r1, r2, r3], "ret": 0})
        elif name == "engine_func_0011be44":
            trace.append({"name": name})
        elif name == "engine_func_0011cb3c":
            trace.append({"name": name})
        elif name == "engine_func_002bce38":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            trace.append({"name": name, "vfp_s0_hex": f"0x{s0:08x}"})
        elif name == "device_vtable0_alloc":
            ret = scenario.buffer_addr if scenario.alloc_succeeds else 0
            if ret != 0 and r1 > 0:
                uc_inst.mem_write(ret, b"\xAA" * min(r1, 0x2000))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1, r2], "ret": ret})
        elif name == "AsdMem_Zero":
            if r1 > 0:
                uc_inst.mem_write(r0, b"\x00" * min(r1, 0x2000))
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdMemBlock_InitLock":
            uc_inst.mem_write(r0, struct.pack("<I", 0xCAFE0001))
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdWork_Alloc":
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            uc_inst.mem_write(scenario.heap_buffer_addr, b"\xBB" * 0x1000)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.heap_buffer_addr)
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1, r2, r3, s0, s1],
                    "ret": scenario.heap_buffer_addr,
                }
            )
        elif name == "AsdMemory_func_002c23f8":
            uc_inst.mem_write(scenario.heap_addr, b"\xCC" * S4_HEAP_SIZE)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.heap_addr)
            trace.append({"name": name, "args": [r0], "ret": scenario.heap_addr})
        elif name == "AsdHeap_Init":
            uc_inst.mem_write(r0 + 0x08, struct.pack("<II", r1 & 0xFFFFFFFF, r2 & 0xFFFFFFFF))
            trace.append({"name": name, "args": [r0, r1, r2]})
        elif name == "AsdThread_Create":
            desc = list(struct.unpack("<IIII", bytes(uc_inst.mem_read(r1, 16))))
            thread_arg = struct.unpack("<I", bytes(uc_inst.mem_read(r3, 4)))[0]
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            uc_inst.mem_write(r0, struct.pack("<II", 0x77770001, scenario.thread_rc & 0xFFFFFFFF))
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.thread_rc & 0xFFFFFFFF)
            trace.append(
                {
                    "name": name,
                    "args": [r0, desc, r2, thread_arg, s0, s1, s2, s3],
                    "ret": scenario.thread_rc & 0xFFFFFFFF,
                }
            )
        elif name == "AsdKernel_AbortOnFailure":
            trace.append({"name": name, "args": [r0]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.device_addr & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.count & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.data_ptr & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, scenario.size & 0xFFFFFFFF)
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

    audio_bytes = bytes(uc.mem_read(G_S4_AUDIO_DEVICE_ADDR, S4_AUDIO_DEVICE_SIZE))
    thread_bytes = bytes(uc.mem_read(G_S4_AUDIO_THREAD_ADDR, S4_AUDIO_THREAD_SIZE))
    lock_bytes = bytes(uc.mem_read(G_MOBICLIP_LOCK_ADDR, MOBICLIP_LOCK_SIZE))
    heap_bytes = bytes(uc.mem_read(scenario.heap_addr, S4_HEAP_SIZE))
    buf_bytes = (
        bytes(uc.mem_read(scenario.buffer_addr, min(scenario.count * 0x70, 0x2000)))
        if scenario.alloc_succeeds and scenario.count > 0
        else b""
    )

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "audio_bytes": audio_bytes,
        "thread_bytes": thread_bytes,
        "lock_bytes": lock_bytes,
        "heap_bytes": heap_bytes,
        "buf_bytes": buf_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["audio_bytes"] == b["audio_bytes"]
        and a["thread_bytes"] == b["thread_bytes"]
        and a["lock_bytes"] == b["lock_bytes"]
        and a["heap_bytes"] == b["heap_bytes"]
        and a["buf_bytes"] == b["buf_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="data_and_size_success",
            device_addr=DATA_ADDR + 0x00001000,
            count=4,
            data_ptr=DATA_ADDR + 0x00002000,
            size=0x80,
            existing_device_ptr=0,
            alloc_succeeds=True,
            buffer_addr=DATA_ADDR + 0x00004000,
            heap_buffer_addr=DATA_ADDR + 0x00008000,
            heap_addr=DATA_ADDR + 0x0000A000,
            thread_rc=0,
        ),
        Scenario(
            label="null_data_else_branch",
            device_addr=DATA_ADDR + 0x00001100,
            count=2,
            data_ptr=0,
            size=0x40,
            existing_device_ptr=0,
            alloc_succeeds=True,
            buffer_addr=DATA_ADDR + 0x00004400,
            heap_buffer_addr=DATA_ADDR + 0x00008000,
            heap_addr=DATA_ADDR + 0x0000A100,
            thread_rc=0,
        ),
        Scenario(
            label="zero_size_else_branch",
            device_addr=DATA_ADDR + 0x00001200,
            count=3,
            data_ptr=DATA_ADDR + 0x00002200,
            size=0,
            existing_device_ptr=0,
            alloc_succeeds=True,
            buffer_addr=DATA_ADDR + 0x00004800,
            heap_buffer_addr=DATA_ADDR + 0x00008000,
            heap_addr=DATA_ADDR + 0x0000A200,
            thread_rc=0,
        ),
        Scenario(
            label="already_initialized_early_exit",
            device_addr=DATA_ADDR + 0x00001300,
            count=5,
            data_ptr=DATA_ADDR + 0x00002400,
            size=0x20,
            existing_device_ptr=0x12345678,
            alloc_succeeds=True,
            buffer_addr=DATA_ADDR + 0x00004C00,
            heap_buffer_addr=DATA_ADDR + 0x00008000,
            heap_addr=DATA_ADDR + 0x0000A300,
            thread_rc=0,
        ),
        Scenario(
            label="vtable_alloc_failure",
            device_addr=DATA_ADDR + 0x00001400,
            count=6,
            data_ptr=0,
            size=0,
            existing_device_ptr=0,
            alloc_succeeds=False,
            buffer_addr=0,
            heap_buffer_addr=DATA_ADDR + 0x00008000,
            heap_addr=DATA_ADDR + 0x0000A400,
            thread_rc=0,
        ),
        Scenario(
            label="thread_create_negative_abort",
            device_addr=DATA_ADDR + 0x00001500,
            count=1,
            data_ptr=DATA_ADDR + 0x00002600,
            size=0x10,
            existing_device_ptr=0,
            alloc_succeeds=True,
            buffer_addr=DATA_ADDR + 0x00005000,
            heap_buffer_addr=DATA_ADDR + 0x00008000,
            heap_addr=DATA_ADDR + 0x0000A500,
            thread_rc=-1,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                device_addr=DATA_ADDR + 0x00010000 + idx * 0x100,
                count=rng.randint(1, 16),
                data_ptr=0 if rng.random() < 0.5 else DATA_ADDR + 0x00014000 + idx * 0x100,
                size=0 if rng.random() < 0.3 else rng.randint(1, 0x200),
                existing_device_ptr=0,
                alloc_succeeds=True,
                buffer_addr=DATA_ADDR + 0x00020000 + idx * 0x2000,
                heap_buffer_addr=DATA_ADDR + 0x00030000 + idx * 0x1000,
                heap_addr=DATA_ADDR + 0x00018000 + idx * 0x100,
                thread_rc=0 if rng.random() < 0.5 else -rng.randint(1, 0x100),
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
        expected_ret = 0 if (scenario.existing_device_ptr != 0 or not scenario.alloc_succeeds) else 1
        contract_ok = cand["r0"] == expected_ret and orig["r0"] == expected_ret
        passed = abi_ok and parity_ok and contract_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "contract_ok": contract_ok,
                "callee_count": len(orig["trace"]),
                "ret": cand["r0"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_vfp_float",
            "engine_func_002bce38(1.0f);",
            "engine_func_002bce38(2.0f);",
            scenarios[0],
        ),
        (
            "wrong_buffer_stride",
            "void* const buffer = vtable[0](device, count * 0x70u, 4u);",
            "void* const buffer = vtable[0](device, count * 0x6Cu, 4u);",
            scenarios[0],
        ),
        (
            "wrong_thread_priority",
            "2u,",
            "3u,",
            scenarios[0],
        ),
        (
            "wrong_thread_processor",
            "-2,",
            "-1,",
            scenarios[0],
        ),
        (
            "missing_abort_on_neg",
            "if (res < 0) {",
            "if (res < -10) {",
            scenarios[5],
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
            "reason": "Single caller at 0x0017FD34 (MobiclipCtrl_func_0017fb6c+0x1C8) tail-calling with (g_MobiclipAudioBuffer, 1, nullptr, 0); all four branches, aapcs-vfp 1.0f call, S4AudioDevice/lock/thread globals, heap/buffer init, and thread creation are verified directly.",
        },
        "limitations": [
            "All external callees (0x0011BD78, 0x0035A52C, 0x0011BE44, 0x0011CB3C, 0x002BCE38, device->vtable[0], 0x002C4B30, 0x002C3B00, 0x002C34A4, 0x002C23F8, 0x002BCF34, 0x002BCE50, and 0x002C5468) are stubbed with deterministic memory/return effects and full argument/VFP/descriptor tracing.",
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
