#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00113D58 (AsdFile_func_00113d58)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00113d58_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00113d58-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00113D58
FUNC_END = 0x00114374
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 1564 bytes

ASD_FILE_GLOBAL_ADDR = 0x00465000
ASD_FILE_FIELD00_ADDR = ASD_FILE_GLOBAL_ADDR + 0x00
ASD_FILE_FIELD04_ADDR = ASD_FILE_GLOBAL_ADDR + 0x04
ASD_FILE_HEAD_ADDR = ASD_FILE_GLOBAL_ADDR + 0x0C
ASD_FILE_MUTEX_ADDR = ASD_FILE_GLOBAL_ADDR + 0x10
ASD_FILE_SYNC_ADDR = ASD_FILE_GLOBAL_ADDR + 0x24
ASD_FILE_READ_LOCK_PTR_ADDR = 0x00465124

REQUEST_SIZE = 0x144
REQUEST_STATE_OFF = 0x000
REQUEST_PENDING_OFF = 0x004
REQUEST_COMPLETED_OFF = 0x008
REQUEST_BUFFER_OFF = 0x00C
REQUEST_FIELD10_OFF = 0x010
REQUEST_FILE_SIZE_OFF = 0x018
REQUEST_READ_MODE_OFF = 0x024
REQUEST_REQ_SIZE_OFF = 0x028
REQUEST_PATH_OFF = 0x02C
REQUEST_FILE_OFF = 0x12C
REQUEST_CB_OFF = 0x130
REQUEST_CB_ARG_OFF = 0x134
REQUEST_CANCEL_CB_OFF = 0x138
REQUEST_NEXT_OFF = 0x13C
REQUEST_PREV_OFF = 0x140

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
CANCEL_CB_ADDR = INJECT_ADDR + 0xE000
COMPLETE_CB_ADDR = INJECT_ADDR + 0xE010
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
REQUESTS_ADDR = DATA_ADDR + 0x00001000
BUFFERS_ADDR = DATA_ADDR + 0x00008000
READ_LOCK_OBJ_ADDR = DATA_ADDR + 0x0000F000
HEAP_ADDR = DATA_ADDR + 0x00010000

# Direct ARM callees
ASD_SYNC_WAIT = 0x002C3628
ASD_SYNC_LOCK = 0x00138F5C
ASD_THREAD_SLEEP = 0x002BB490
WAIT_PROCESS_WIDE_KEY = 0x002C42FC
RELEASE_MUTEX = 0x002C5450
ABORT_ON_FAILURE = 0x002C5468
ASD_MEM_ALLOC_OBJ = 0x002C23F8
ASD_WORK_ALLOC2 = 0x002BF798
ASD_MEM_FREE = 0x002C4360
ASD_FILE_OPEN = 0x002BB8E4
ASD_FILE_NOTIFY_CLOSE = 0x002BCE48
ASD_FILE_RELEASE_HANDLE = 0x002B93F0
ASD_MEM_LOCK_ACQUIRE = 0x002C3AA8
ASD_MEM_LOCK_RELEASE = 0x002C3A24

# Direct Thumb callees
MBS_INIT_THUMB = 0x002B9426
MBR_LEN_THUMB = 0x002B9408
MBR_TO_WC_THUMB = 0x002C6388

# AsdFileObject vtable slots from 0x004208B0
VTBL_DTOR = 0x00354F50
VTBL_SEEK = 0x00354F1C
VTBL_SIZE = 0x003DFBE4
VTBL_READ = 0x00354F48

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

ARM_STUBS = {
    ASD_SYNC_WAIT: "AsdSync_Wait",
    ASD_SYNC_LOCK: "AsdSync_Lock",
    ASD_THREAD_SLEEP: "AsdThread_Sleep",
    WAIT_PROCESS_WIDE_KEY: "AsdKernel_WaitProcessWideKey",
    RELEASE_MUTEX: "AsdKernel_ReleaseMutex",
    ABORT_ON_FAILURE: "AsdKernel_AbortOnFailure",
    ASD_MEM_ALLOC_OBJ: "AsdMemory_func_002c23f8",
    ASD_WORK_ALLOC2: "AsdWork_Alloc2",
    ASD_MEM_FREE: "AsdMem_Free",
    ASD_FILE_OPEN: "AsdFile_Open",
    ASD_FILE_NOTIFY_CLOSE: "AsdFile_NotifyClose",
    ASD_FILE_RELEASE_HANDLE: "AsdFile_ReleaseHandle",
    ASD_MEM_LOCK_ACQUIRE: "AsdMemLock_Acquire",
    ASD_MEM_LOCK_RELEASE: "AsdMemLock_Release",
    VTBL_DTOR: "AsdFileObject_Dtor",
    VTBL_SEEK: "AsdFileObject_Seek",
    VTBL_SIZE: "AsdFileObject_Size",
    VTBL_READ: "AsdFileObject_Read",
    CANCEL_CB_ADDR: "CancelCallback",
    COMPLETE_CB_ADDR: "CompleteCallback",
}

THUMB_STUBS = {
    MBS_INIT_THUMB: "MbsInit",
    MBR_LEN_THUMB: "MbrLen",
    MBR_TO_WC_THUMB: "MbrToWc",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass
class RequestSpec:
    state: int = 0
    pending: int = 1
    completed: int = 0
    has_buffer: bool = False
    field_10: int = 0
    read_mode: int = 0
    request_size: int = 0x80
    path: str = "rom:/test.bin"
    has_callback: bool = False
    callback_arg: int = 0
    has_cancel_callback: bool = False


@dataclass
class Scenario:
    label: str
    initial_field00: int = 0
    requests: tuple[RequestSpec, ...] = ()
    open_ret: int = 0
    open_handle: int = 0x55550001
    file_size_ret: int = 0x40
    read_ret: int = 0
    stop_on_sleep: bool = True
    mutex_handle: int = 0xCAFEBABE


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
    rodata = b"".join(rodata_chunks)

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

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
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
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_00113d58_candidate"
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


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 0x200) -> bytes:
    out = bytearray()
    for i in range(max_len):
        b = uc_inst.mem_read(addr + i, 1)[0]
        if b == 0:
            break
        out.append(b)
    return bytes(out)


def read_u16str(uc_inst: unicorn.Uc, addr: int, max_chars: int = 0x100) -> list[int]:
    out: list[int] = []
    for i in range(max_chars):
        ch = struct.unpack("<H", bytes(uc_inst.mem_read(addr + i * 2, 2)))[0]
        if ch == 0:
            break
        out.append(ch)
    return out


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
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

    # Set up g_AsdFile and read lock pointer
    req_addrs: list[int] = []
    for idx, req in enumerate(scenario.requests):
        addr = REQUESTS_ADDR + idx * 0x160
        req_addrs.append(addr)
        uc.mem_write(addr, b"\x00" * REQUEST_SIZE)

    for idx, (addr, req) in enumerate(zip(req_addrs, scenario.requests)):
        prev_addr = req_addrs[idx - 1] if idx > 0 else 0
        next_addr = req_addrs[idx + 1] if idx + 1 < len(req_addrs) else 0
        buf_addr = BUFFERS_ADDR + idx * 0x1000 if req.has_buffer else 0
        cb_addr = COMPLETE_CB_ADDR if req.has_callback else 0
        cancel_addr = CANCEL_CB_ADDR if req.has_cancel_callback else 0
        path_bytes = req.path.encode("latin-1")[:0xFF] + b"\x00"

        uc.mem_write(addr + REQUEST_STATE_OFF, struct.pack("<i", req.state))
        uc.mem_write(addr + REQUEST_PENDING_OFF, struct.pack("<i", req.pending))
        uc.mem_write(addr + REQUEST_COMPLETED_OFF, struct.pack("<i", req.completed))
        uc.mem_write(addr + REQUEST_BUFFER_OFF, struct.pack("<I", buf_addr))
        uc.mem_write(addr + REQUEST_FIELD10_OFF, struct.pack("<I", req.field_10))
        uc.mem_write(addr + REQUEST_READ_MODE_OFF, struct.pack("<I", req.read_mode))
        uc.mem_write(addr + REQUEST_REQ_SIZE_OFF, struct.pack("<I", req.request_size))
        uc.mem_write(addr + REQUEST_PATH_OFF, path_bytes)
        uc.mem_write(addr + REQUEST_CB_OFF, struct.pack("<I", cb_addr))
        uc.mem_write(addr + REQUEST_CB_ARG_OFF, struct.pack("<I", req.callback_arg))
        uc.mem_write(addr + REQUEST_CANCEL_CB_OFF, struct.pack("<I", cancel_addr))
        uc.mem_write(addr + REQUEST_NEXT_OFF, struct.pack("<I", next_addr))
        uc.mem_write(addr + REQUEST_PREV_OFF, struct.pack("<I", prev_addr))

    head_init = req_addrs[0] if req_addrs else 0
    uc.mem_write(ASD_FILE_FIELD00_ADDR, struct.pack("<B3xI", scenario.initial_field00, 0))
    uc.mem_write(ASD_FILE_HEAD_ADDR, struct.pack("<II", head_init, scenario.mutex_handle))
    uc.mem_write(ASD_FILE_SYNC_ADDR, struct.pack("<I", 0x12345678))
    uc.mem_write(ASD_FILE_READ_LOCK_PTR_ADDR, struct.pack("<I", READ_LOCK_OBJ_ADDR))
    uc.mem_write(READ_LOCK_OBJ_ADDR, b"\x00" * 0x20)

    for addr in ARM_STUBS:
        uc.mem_write(addr, BX_LR_ARM)
    for addr in THUMB_STUBS:
        uc.mem_write(addr, BX_LR_THUMB)

    heap_cursor = HEAP_ADDR
    allocs: list[tuple[int, int]] = []
    trace: list[dict[str, Any]] = []
    thumb_cpsr_ok = True
    arm_cpsr_ok = True
    sleep_count = 0

    def active_req_state() -> int | None:
        for ra in req_addrs:
            f = struct.unpack("<I", bytes(uc.mem_read(ra + REQUEST_FILE_OFF, 4)))[0]
            if f != 0:
                return struct.unpack("<i", bytes(uc.mem_read(ra + REQUEST_STATE_OFF, 4)))[0]
        return None

    def on_arm_stub(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal heap_cursor, arm_cpsr_ok, sleep_count
        name = ARM_STUBS.get(address)
        if name is None:
            return
        cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
        if (cpsr & 0x20) != 0:
            arm_cpsr_ok = False

        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
        s1 = struct.unpack("<I", bytes(uc_inst.mem_read(sp + 4, 4)))[0]

        event: dict[str, Any] = {"name": name}
        if name == "AsdSync_Wait":
            event["args"] = [r0]
        elif name == "AsdSync_Lock":
            event["args"] = [r0]
        elif name == "AsdThread_Sleep":
            event["args"] = [r0, r1]
            sleep_count += 1
            if scenario.stop_on_sleep and sleep_count >= 1:
                uc_inst.mem_write(ASD_FILE_FIELD00_ADDR, b"\x01")
        elif name == "AsdKernel_WaitProcessWideKey":
            key_val = struct.unpack("<I", bytes(uc_inst.mem_read(r1, 4)))[0]
            event["args"] = [key_val, r2, r3, s0, s1]
            if r0 != 0:
                uc_inst.mem_write(r0, struct.pack("<I", 0x11110001))
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "AsdKernel_ReleaseMutex":
            event["args"] = [r1, r2]
            if r0 != 0:
                uc_inst.mem_write(r0, struct.pack("<I", 0x11110002))
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "AsdKernel_AbortOnFailure":
            event["args"] = [r0]
        elif name == "AsdMemory_func_002c23f8":
            event["args"] = [r0]
            ptr = heap_cursor
            alloc_bytes = max(4, (r0 + 15) & ~15)
            heap_cursor += alloc_bytes
            uc_inst.mem_write(ptr, b"\xA5" * r0)
            allocs.append((ptr, r0))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdWork_Alloc2":
            event["args"] = [r0, r1, r2, r3, s0, s1]
            ptr = heap_cursor
            total = max(4, r3)
            alloc_bytes = (total + 15) & ~15
            heap_cursor += alloc_bytes
            uc_inst.mem_write(ptr, b"\x00" * total)
            allocs.append((ptr, total))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdMem_Free":
            event["args"] = [r0]
        elif name == "AsdFile_Open":
            wchars = read_u16str(uc_inst, r1)
            event["args"] = [wchars, r2]
            if scenario.open_ret >= 0 and r0 != 0:
                uc_inst.mem_write(r0, struct.pack("<I", scenario.open_handle))
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.open_ret & 0xFFFFFFFF)
        elif name == "AsdFile_NotifyClose":
            event["args"] = []
        elif name == "AsdFile_ReleaseHandle":
            event["args"] = [r0]
        elif name == "AsdMemLock_Acquire":
            event["args"] = [r0]
        elif name == "AsdMemLock_Release":
            event["args"] = [r0]
        elif name == "AsdFileObject_Size":
            event["args"] = [r0, active_req_state()]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.file_size_ret & 0xFFFFFFFF)
        elif name == "AsdFileObject_Seek":
            # Ignore r1 (ARM EABI 64-bit alignment padding)
            event["args"] = [r0, r2, r3, s0]
        elif name == "AsdFileObject_Read":
            field04 = struct.unpack("<I", bytes(uc_inst.mem_read(ASD_FILE_FIELD04_ADDR, 4)))[0]
            event["args"] = [r0, r2, r3, field04, active_req_state()]
            if r1 != 0:
                uc_inst.mem_write(r1, struct.pack("<I", r3))
            if scenario.read_ret >= 0 and r2 != 0 and r3 > 0:
                pattern = bytes(((i * 17 + 5) & 0xFF) for i in range(r3))
                uc_inst.mem_write(r2, pattern)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.read_ret & 0xFFFFFFFF)
        elif name == "AsdFileObject_Dtor":
            event["args"] = [r0, active_req_state()]
        elif name == "CancelCallback":
            event["args"] = [read_cstr(uc_inst, r0).decode("latin-1")]
        elif name == "CompleteCallback":
            event["args"] = [r0]

        trace.append(event)

    def on_thumb_stub(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal thumb_cpsr_ok
        name = THUMB_STUBS.get(address)
        if name is None:
            return
        cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
        if (cpsr & 0x20) == 0:
            thumb_cpsr_ok = False

        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)

        if name == "MbsInit":
            uc_inst.mem_write(r0, b"\x00" * 8)
            trace.append({"name": name, "args": []})
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "MbrLen":
            ch = uc_inst.mem_read(r0, 1)[0] if r0 != 0 else 0
            ret = 0 if ch == 0 else (2 if ch >= 0x80 else 1)
            trace.append({"name": name, "args": [ch, r1]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name == "MbrToWc":
            ch0 = uc_inst.mem_read(r1, 1)[0] if r1 != 0 else 0
            if r2 == 0 or ch0 == 0:
                uc_inst.mem_write(r0, struct.pack("<H", 0))
                ret = 0
            else:
                wc = ((ch0 & 0x3F) << 8) | uc_inst.mem_read(r1 + 1, 1)[0] if r2 >= 2 else ch0
                uc_inst.mem_write(r0, struct.pack("<H", wc))
                ret = r2
            trace.append({"name": name, "args": [r2]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)

    for addr in ARM_STUBS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_stub, begin=addr, end=addr)
    for addr in THUMB_STUBS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_thumb_stub, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=100000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    global_after = bytes(uc.mem_read(ASD_FILE_GLOBAL_ADDR, 0x28))
    reqs_after = [bytes(uc.mem_read(addr, REQUEST_SIZE)) for addr in req_addrs]
    allocs_after = [bytes(uc.mem_read(ptr, sz)) for ptr, sz in allocs]

    return {
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "thumb_cpsr_ok": thumb_cpsr_ok,
        "arm_cpsr_ok": arm_cpsr_ok,
        "trace": trace,
        "global_after": global_after,
        "reqs_after": reqs_after,
        "allocs_after": allocs_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["thumb_cpsr_ok"] == b["thumb_cpsr_ok"]
        and a["arm_cpsr_ok"] == b["arm_cpsr_ok"]
        and a["trace"] == b["trace"]
        and a["global_after"] == b["global_after"]
        and a["reqs_after"] == b["reqs_after"]
        and a["allocs_after"] == b["allocs_after"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios: list[Scenario] = [
        Scenario(label="clean_exit_immediate", initial_field00=1, requests=()),
        Scenario(label="idle_sleep_then_exit", initial_field00=0, requests=()),
        Scenario(
            label="state0_read_mode_default_and_cb",
            requests=(
                RequestSpec(
                    state=0,
                    read_mode=0,
                    has_buffer=False,
                    request_size=0x80,
                    path="rom:/ui/title.bin",
                    has_callback=True,
                    callback_arg=0,
                ),
            ),
            open_handle=0x55550001,
            file_size_ret=0x40,
        ),
        Scenario(
            label="state0_read_mode_0x10_prealloc_buf",
            requests=(
                RequestSpec(
                    state=0,
                    read_mode=0x10,
                    has_buffer=True,
                    request_size=0x40,
                    path="sd:/save/slot0.dat",
                    has_callback=True,
                    callback_arg=0xDEADBEEF,
                ),
            ),
            open_handle=0x55550002,  # bit 0 clear -> skips NotifyClose
            file_size_ret=0x28,
        ),
        Scenario(
            label="state0_read_modes_1_and_0x11",
            requests=(
                RequestSpec(state=0, read_mode=1, path="rom:/a.bin"),
                RequestSpec(state=0, read_mode=0x11, path="rom:/b.bin"),
            ),
            file_size_ret=0x20,
        ),
        Scenario(
            label="state0_open_error_path",
            requests=(
                RequestSpec(state=0, read_mode=0, path="rom:/missing.bin", has_callback=True),
            ),
            open_ret=-0x7FFFFFFF,  # bit 31 set
            file_size_ret=0x10,
        ),
        Scenario(
            label="state0_read_error_path",
            requests=(
                RequestSpec(state=0, read_mode=0, path="rom:/corrupt.bin", has_callback=True),
            ),
            read_ret=-0x7FFFFFFE,  # bit 31 set
            file_size_ret=0x18,
        ),
        Scenario(
            label="state3_promote_and_cancel_cb",
            requests=(
                RequestSpec(
                    state=3,
                    path="rom:/cancel.bin",
                    has_cancel_callback=True,
                    has_callback=True,
                    callback_arg=0xCAFE0001,
                ),
            ),
        ),
        Scenario(
            label="state4_5_unlink_and_pending_queue",
            requests=(
                RequestSpec(state=4, pending=1, completed=1, has_buffer=True, field_10=0),
                RequestSpec(state=5, pending=3, completed=1, has_buffer=True, field_10=0),
                RequestSpec(state=4, pending=1, completed=2, has_buffer=True, field_10=1),
            ),
        ),
        Scenario(
            label="state1_and_state2_noop_advance",
            requests=(
                RequestSpec(state=1, path="rom:/s1.bin", has_callback=True),
                RequestSpec(state=2, path="rom:/s2.bin", has_callback=True),
            ),
        ),
    ]

    for idx in range(extra_cases):
        n_reqs = rng.randint(1, 3)
        reqs: list[RequestSpec] = []
        for r_idx in range(n_reqs):
            reqs.append(
                RequestSpec(
                    state=rng.choice([0, 1, 2, 3, 4, 5]),
                    pending=rng.randint(1, 3),
                    completed=rng.randint(0, 2),
                    has_buffer=rng.choice([False, True]),
                    field_10=rng.choice([0, 1]),
                    read_mode=rng.choice([0, 1, 0x10, 0x11, 0x22]),
                    request_size=rng.choice([0x40, 0x80, 0x100]),
                    path=f"rom:/rand_{idx}_{r_idx}.bin",
                    has_callback=rng.choice([False, True]),
                    callback_arg=rng.choice([0, 0x12340000 + r_idx]),
                    has_cancel_callback=rng.choice([False, True]),
                )
            )
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                initial_field00=0,
                requests=tuple(reqs),
                open_ret=rng.choice([0, -0x7FFFFFFF]),
                open_handle=rng.choice([0x55550001, 0x55550002, 0]),
                file_size_ret=rng.choice([0x10, 0x24, 0x40]),
                read_ret=rng.choice([0, -0x7FFFFFFE]),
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
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
            and orig["thumb_cpsr_ok"]
            and cand["thumb_cpsr_ok"]
            and orig["arm_cpsr_ok"]
            and cand["arm_cpsr_ok"]
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "requests": len(scenario.requests),
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_read_mode_0x10_flag",
            "0x100u, 0x100u, 0u, request->file_size, request->request_size, 0u);",
            "0x100u, 0x100u, 0u, request->file_size, request->request_size, 1u);",
            scenarios[3],  # state0_read_mode_0x10_prealloc_buf? Wait: needs has_buffer=False -> use read_mode=0x10 without buffer
            Scenario(
                label="mutant_0x10_alloc",
                requests=(RequestSpec(state=0, read_mode=0x10, has_buffer=False),),
            ),
        ),
        (
            "wrong_unlink_skip_buffer_free",
            "if (request->field_10 == 0 && request->buffer != nullptr) {",
            "if (false && request->field_10 == 0 && request->buffer != nullptr) {",
            scenarios[8],
            scenarios[8],
        ),
        (
            "wrong_open_error_no_state5",
            "if ((open_result & static_cast<s32>(0x80000000u)) != 0) {\n                    request->state = 5;",
            "if ((open_result & static_cast<s32>(0x80000000u)) != 0) {\n                    request->state = 0;",
            scenarios[5],
            scenarios[5],
        ),
        (
            "wrong_sleep_duration",
            "AsdThread_Sleep(0x002DC6C0u, 0u);",
            "AsdThread_Sleep(0x00100000u, 0u);",
            scenarios[1],
            scenarios[1],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, _unused, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            orig_ref = execute_case(image, None, b"", ctrl_scenario)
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
            "reason": "0x00113D58 is a void() thread entry point passed via literal pool at 0x0010D170 to AsdThread_Create; there are 0 direct BL callers.",
        },
        "limitations": [
            "Extern callees (AsdSync_*, AsdThread_Sleep, AsdKernel_*, AsdMemory_func_002c23f8, AsdWork_Alloc2, AsdMem_Free, AsdFile_*, AsdMemLock_*), Thumb Mbs* callees, and AsdFileObject vtable slots are stubbed at their code.bin VAs with deterministic behavior.",
            "AsdThread_Sleep sets g_AsdFile.field_00 = 1 after the first idle sleep so the infinite worker loop terminates deterministically in offline emulation.",
            "AsdFileObject::Seek stub ignores r1 because ARM EABI aligns the 64-bit offset argument to r2:r3, leaving r1 as unspecified padding.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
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
