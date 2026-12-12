#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0034e028 (helper_S4FsReader_func_0034e028)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0034e028_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0034e028-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0034E028
FUNC_END = 0x0034E230
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 520 bytes

G_S4_FS_READER_ADDR = 0x0044D130
G_S4_FS_READER_SIZE = 0x08
S4_FS_READER_SIZE = 0x5C
S4_HEAP_SIZE = 0x18

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000
FILE_GET_SIZE_STUB = INJECT_ADDR + 0xE000
SINK_ALLOC_STUB = INJECT_ADDR + 0xE010

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000
READER_ADDR = DATA_ADDR + 0x00001000
FILE_OBJ_ADDR = DATA_ADDR + 0x00002000
FILE_VTABLE_ADDR = DATA_ADDR + 0x00002100
SINK_OBJ_ADDR = DATA_ADDR + 0x00003000
SINK_VTABLE_ADDR = DATA_ADDR + 0x00003100

UI_LOCK_INIT = 0x002C3B00
NN_EVENT_CREATE = 0x002B5A04
ENGINE_ABORT = 0x002C5468
ENGINE_WORK_ALLOC = 0x002C34A4
ASD_MEM_ALLOC = 0x002C23F8
NN_HEAP_INIT = 0x002BCF34
NN_THREAD_CREATE = 0x002BCE50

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
    FILE_GET_SIZE_STUB: "file_vtable_9_get_size",
    SINK_ALLOC_STUB: "sink_vtable_0_alloc",
    UI_LOCK_INIT: "ui_func_002c3b00",
    NN_EVENT_CREATE: "nn_sdk_func_002b5a04",
    ENGINE_ABORT: "engine_func_002c5468",
    ENGINE_WORK_ALLOC: "engine_func_002c34a4",
    ASD_MEM_ALLOC: "AsdMemory_func_002c23f8",
    NN_HEAP_INIT: "nn_sdk_func_002bcf34",
    NN_THREAD_CREATE: "nn_sdk_func_002bce50",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    initial_byte: int
    file_size: int
    sink_buf_addr: int
    event_a_ret: int
    event_a_handle: int
    event_b_ret: int
    event_b_handle: int
    work_buf_addr: int
    heap_addr: int
    heap_base: int
    heap_size: int
    thread_ret: int
    svc18_ret: int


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
    source: Path = SOURCE, symbol: str = "h18_0034e028_candidate"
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
    uc.mem_write(FILE_GET_SIZE_STUB, BX_LR_ARM)
    uc.mem_write(SINK_ALLOC_STUB, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    fill_byte = bytes([scenario.initial_byte & 0xFF])
    uc.mem_write(READER_ADDR, fill_byte * S4_FS_READER_SIZE)
    uc.mem_write(G_S4_FS_READER_ADDR, fill_byte * G_S4_FS_READER_SIZE)
    uc.mem_write(scenario.heap_addr, fill_byte * S4_HEAP_SIZE)

    uc.mem_write(FILE_OBJ_ADDR, struct.pack("<I", FILE_VTABLE_ADDR))
    uc.mem_write(FILE_VTABLE_ADDR + 0x24, struct.pack("<I", FILE_GET_SIZE_STUB))
    uc.mem_write(SINK_OBJ_ADDR, struct.pack("<I", SINK_VTABLE_ADDR))
    uc.mem_write(SINK_VTABLE_ADDR + 0x00, struct.pack("<I", SINK_ALLOC_STUB))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    event_idx = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal event_idx
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "file_vtable_9_get_size":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.file_size & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": scenario.file_size & 0xFFFFFFFF})
        elif name == "sink_vtable_0_alloc":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.sink_buf_addr & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0, r1, r2], "ret": scenario.sink_buf_addr})
        elif name == "ui_func_002c3b00":
            uc_inst.mem_write(r0, struct.pack("<I", 0x4C4F434B))
            trace.append({"name": name, "args": [r0]})
        elif name == "nn_sdk_func_002b5a04":
            in_val = struct.unpack("<I", bytes(uc_inst.mem_read(r0, 4)))[0]
            if event_idx == 0:
                ret = scenario.event_a_ret
                handle = scenario.event_a_handle
            else:
                ret = scenario.event_b_ret
                handle = scenario.event_b_handle
            event_idx += 1
            if ret >= 0:
                uc_inst.mem_write(r0, struct.pack("<I", handle & 0xFFFFFFFF))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
            trace.append(
                {
                    "name": name,
                    "args": [in_val, r1],
                    "ret": ret & 0xFFFFFFFF,
                }
            )
        elif name == "engine_func_002c5468":
            trace.append({"name": name, "args": [r0]})
        elif name == "engine_func_002c34a4":
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.work_buf_addr & 0xFFFFFFFF)
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1, r2, r3, s0, s1],
                    "ret": scenario.work_buf_addr,
                }
            )
        elif name == "AsdMemory_func_002c23f8":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.heap_addr & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": scenario.heap_addr})
        elif name == "nn_sdk_func_002bcf34":
            uc_inst.mem_write(
                r0 + 0x08,
                struct.pack("<II", scenario.heap_base & 0xFFFFFFFF, scenario.heap_size & 0xFFFFFFFF),
            )
            trace.append({"name": name, "args": [r0, r1, r2]})
        elif name == "nn_sdk_func_002bce50":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            desc = list(struct.unpack("<IIII", bytes(uc_inst.mem_read(r1, 16))))
            arg_val = struct.unpack("<I", bytes(uc_inst.mem_read(r3, 4)))[0]
            uc_inst.mem_write(r0, struct.pack("<II", 0x54485244, r2))
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.thread_ret & 0xFFFFFFFF)
            trace.append(
                {
                    "name": name,
                    "args": [r0, r2, arg_val, s0, s1, s2, s3],
                    "desc": desc,
                    "ret": scenario.thread_ret & 0xFFFFFFFF,
                }
            )

    def on_intr(uc_inst: unicorn.Uc, _intno: int, _user_data: Any) -> None:
        pc = uc_inst.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF
        insn = struct.unpack("<I", bytes(uc_inst.mem_read(pc - 4, 4)))[0]
        svc_num = insn & 0xFF
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        trace.append({"name": f"svc_{svc_num:02x}", "args": [r0], "ret": scenario.svc18_ret & 0xFFFFFFFF})
        if svc_num == 0x18:
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.svc18_ret & 0xFFFFFFFF)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_INTR, on_intr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, READER_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, FILE_OBJ_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, SINK_OBJ_ADDR)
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

    reader_after = bytes(uc.mem_read(READER_ADDR, S4_FS_READER_SIZE))
    global_after = bytes(uc.mem_read(G_S4_FS_READER_ADDR, G_S4_FS_READER_SIZE))
    heap_after = bytes(uc.mem_read(scenario.heap_addr, S4_HEAP_SIZE))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "reader_bytes": reader_after,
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
        and a["reader_bytes"] == b["reader_bytes"]
        and a["global_bytes"] == b["global_bytes"]
        and a["heap_bytes"] == b["heap_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="default_ok",
            initial_byte=0x00,
            file_size=0x00123456,
            sink_buf_addr=DATA_ADDR + 0x00020000,
            event_a_ret=0,
            event_a_handle=0x1001,
            event_b_ret=0,
            event_b_handle=0x1002,
            work_buf_addr=DATA_ADDR + 0x00030000,
            heap_addr=DATA_ADDR + 0x00040000,
            heap_base=DATA_ADDR + 0x00030000,
            heap_size=0x1000,
            thread_ret=0,
            svc18_ret=0,
        ),
        Scenario(
            label="dirty_memory_ok",
            initial_byte=0xA5,
            file_size=0x76543210,
            sink_buf_addr=DATA_ADDR + 0x00024000,
            event_a_ret=0,
            event_a_handle=0x2001,
            event_b_ret=0,
            event_b_handle=0x2002,
            work_buf_addr=DATA_ADDR + 0x00032000,
            heap_addr=DATA_ADDR + 0x00042000,
            heap_base=DATA_ADDR + 0x00032000,
            heap_size=0x1000,
            thread_ret=0,
            svc18_ret=0,
        ),
        Scenario(
            label="event_a_error",
            initial_byte=0x5A,
            file_size=0x00001000,
            sink_buf_addr=DATA_ADDR + 0x00028000,
            event_a_ret=-1,
            event_a_handle=0x3001,
            event_b_ret=0,
            event_b_handle=0x3002,
            work_buf_addr=DATA_ADDR + 0x00034000,
            heap_addr=DATA_ADDR + 0x00044000,
            heap_base=DATA_ADDR + 0x00034000,
            heap_size=0x1000,
            thread_ret=0,
            svc18_ret=0,
        ),
        Scenario(
            label="event_b_thread_svc_errors",
            initial_byte=0x3C,
            file_size=0x00080000,
            sink_buf_addr=DATA_ADDR + 0x0002C000,
            event_a_ret=0,
            event_a_handle=0x4001,
            event_b_ret=-2,
            event_b_handle=0x4002,
            work_buf_addr=DATA_ADDR + 0x00036000,
            heap_addr=DATA_ADDR + 0x00046000,
            heap_base=DATA_ADDR + 0x00036000,
            heap_size=0x1000,
            thread_ret=-3,
            svc18_ret=-4,
        ),
    ]
    for idx in range(extra_cases):
        work_buf = DATA_ADDR + 0x00050000 + idx * 0x2000
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                initial_byte=rng.randint(0, 255),
                file_size=rng.randint(0, 0xFFFFFFFF),
                sink_buf_addr=DATA_ADDR + 0x00060000 + idx * 0x1000,
                event_a_ret=0,
                event_a_handle=rng.randint(1, 0xFFFF),
                event_b_ret=0,
                event_b_handle=rng.randint(1, 0xFFFF),
                work_buf_addr=work_buf,
                heap_addr=DATA_ADDR + 0x00070000 + idx * 0x100,
                heap_base=work_buf,
                heap_size=0x1000,
                thread_ret=0,
                svc18_ret=0,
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
        event_ptrs = struct.unpack_from("<II", cand["reader_bytes"], 0x54)
        global_ptrs = struct.unpack_from("<II", cand["global_bytes"], 0x00)
        layout_ok = (
            cand["r0"] == 1
            and event_ptrs == (READER_ADDR + 0x4C, READER_ADDR + 0x50)
            and global_ptrs == (scenario.work_buf_addr, scenario.heap_addr)
        )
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
            "wrong_sink_alloc_size",
            "sink, 0x40000u, 4u);",
            "sink, 0x20000u, 4u);",
            scenarios[0],
        ),
        (
            "wrong_work_alloc_size",
            "AsdWork_Alloc(0x100u, 0x100u, 0u, 0x1000u, 0x1000u, 1u);",
            "AsdWork_Alloc(0x100u, 0x100u, 0u, 0x2000u, 0x1000u, 1u);",
            scenarios[0],
        ),
        (
            "wrong_thread_priority",
            "stack_top,\n        4u,\n        -2,",
            "stack_top,\n        8u,\n        -2,",
            scenarios[0],
        ),
        (
            "wrong_event_signal_target",
            "AsdEvent_Signal(reader->event_a);",
            "AsdEvent_Signal(reader->event_b);",
            scenarios[0],
        ),
        (
            "wrong_return_value",
            "return 1u;",
            "return 0u;",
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
            "reason": "Single caller at 0x0032B6A4 (nn_sdk_func_0032b5f8+0xAC); S4FsReader layout, vtable calls, lock/event/heap/thread creation, g_S4FsReader globals, svc #0x18, and return value 1 are verified directly.",
        },
        "limitations": [
            "Extern callees (file->vtable[9], sink->vtable[0], ui_func_002c3b00 at 0x002C3B00, nn_sdk_func_002b5a04 at 0x002B5A04, engine_func_002c5468 at 0x002C5468, engine_func_002c34a4 at 0x002C34A4, AsdMemory_func_002c23f8 at 0x002C23F8, nn_sdk_func_002bcf34 at 0x002BCF34, nn_sdk_func_002bce50 at 0x002BCE50) and svc #0x18 are stubbed with deterministic memory/return effects and argument tracing.",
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
