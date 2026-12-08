#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0010376C (AsdMemory_func_0010376c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0010376c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0010376c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0010376C
FUNC_END = 0x00103AA0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 820 bytes

ASD_MEMORY_GLOBAL_ADDR = 0x00465170
ASD_MEMORY_GLOBAL_SIZE = 0x1C
ASD_MEMORY_REGION2_ADDR = 0x004E4100
ASD_MEMORY_REGION3_ADDR = 0x004E411C
ASD_MEMORY_REGION_SIZE = 0x1C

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
HEAP_STRUCT_ADDR = DATA_ADDR + 0x00001000
HEAP_STRUCT_SIZE = 0x104
ALLOC_NODES_ADDR = DATA_ADDR + 0x00020000
BLOCK_HANDLE_ADDR = DATA_ADDR + 0x00030000

ASD_GPU_HEAP_START = 0x002C3B98
ASD_GPU_HEAP_SIZE = 0x002C3B88
ASD_WORK_ZERO = 0x002C3B48
ASD_MEM_BLOCK_INIT = 0x002C3B1C
ASD_MEM_BLOCK_INIT_LOCK = 0x002C3B00
ASD_MEM_LOCK_ACQUIRE = 0x002C3AA8
ASD_MEM_BLOCK_ALLOC = 0x002C3A44
ASD_MEM_LOCK_RELEASE = 0x002C3A24
ASD_MEM_BLOCK_RELEASE = 0x0011BF0C
ASD_GPU_BANK_START = 0x002C39A4
ASD_GPU_BANK_END = 0x002C3968
ASD_GPU_SET_REGIONS = 0x0010A10C
ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_MEM_BLOCK_TREE_INSERT = 0x002C38D4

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

ARM_CALLEE_NAMES = {
    ASD_GPU_HEAP_START: "AsdGpu_HeapStart",
    ASD_GPU_HEAP_SIZE: "AsdGpu_HeapSize",
    ASD_WORK_ZERO: "AsdWork_Zero",
    ASD_MEM_BLOCK_INIT: "AsdMemBlock_Init",
    ASD_MEM_BLOCK_INIT_LOCK: "AsdMemBlock_InitLock",
    ASD_MEM_LOCK_ACQUIRE: "AsdMemLock_Acquire",
    ASD_MEM_BLOCK_ALLOC: "AsdMemBlock_Alloc",
    ASD_MEM_LOCK_RELEASE: "AsdMemLock_Release",
    ASD_MEM_BLOCK_RELEASE: "AsdMemBlock_Release",
    ASD_GPU_BANK_START: "AsdGpu_BankStart",
    ASD_GPU_BANK_END: "AsdGpu_BankEnd",
    ASD_GPU_SET_REGIONS: "AsdGpu_SetRegions",
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_MEM_BLOCK_TREE_INSERT: "AsdMemBlockTree_Insert",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    heap_start: int
    heap_size: int
    bank2_start: int
    bank2_size: int
    bank3_start: int
    bank3_size: int
    heap_field_14: int
    heap_field_18: int
    global_block_handle: int
    global_block_handle_hi: int
    null_pool_mask: int = 0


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
    source: Path = SOURCE, symbol: str = "h18_0010376c_candidate"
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

    # Seed g_AsdMemory, heap descriptor, and region descriptors with sentinels.
    global_init = bytearray(b"\x55" * ASD_MEMORY_GLOBAL_SIZE)
    struct.pack_into(
        "<II",
        global_init,
        0x04,
        HEAP_STRUCT_ADDR,
        0x11111111,
    )
    struct.pack_into(
        "<II",
        global_init,
        0x14,
        scenario.global_block_handle & 0xFFFFFFFF,
        scenario.global_block_handle_hi & 0xFFFFFFFF,
    )
    uc.mem_write(ASD_MEMORY_GLOBAL_ADDR, bytes(global_init))

    heap_init = bytearray(b"\x33" * HEAP_STRUCT_SIZE)
    struct.pack_into(
        "<II",
        heap_init,
        0x14,
        scenario.heap_field_14 & 0xFFFFFFFF,
        scenario.heap_field_18 & 0xFFFFFFFF,
    )
    uc.mem_write(HEAP_STRUCT_ADDR, bytes(heap_init))
    uc.mem_write(ASD_MEMORY_REGION2_ADDR, b"\x77" * ASD_MEMORY_REGION_SIZE)
    uc.mem_write(ASD_MEMORY_REGION3_ADDR, b"\x88" * ASD_MEMORY_REGION_SIZE)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    alloc_cursor = ALLOC_NODES_ADDR
    allocs: list[tuple[int, int]] = []
    alloc_call_idx = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_cursor, alloc_call_idx
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdGpu_HeapStart":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.heap_start & 0xFFFFFFFF)
            trace.append({"name": name, "ret": scenario.heap_start & 0xFFFFFFFF})
        elif name == "AsdGpu_HeapSize":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.heap_size & 0xFFFFFFFF)
            trace.append({"name": name, "ret": scenario.heap_size & 0xFFFFFFFF})
        elif name == "AsdWork_Zero":
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdMemBlock_Init":
            trace.append({"name": name, "args": [r0, r1, r2, r3]})
        elif name in ("AsdMemBlock_InitLock", "AsdMemLock_Acquire", "AsdMemLock_Release"):
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdMemBlock_Alloc":
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            uc_inst.reg_write(A.UC_ARM_REG_R0, BLOCK_HANDLE_ADDR)
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1, r2, r3, s0, s1],
                    "ret": BLOCK_HANDLE_ADDR,
                }
            )
        elif name == "AsdMemBlock_Release":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
            trace.append({"name": name, "args": [r0, r1, r2], "ret": 0})
        elif name == "AsdGpu_BankStart":
            ret = scenario.bank2_start if r0 == 0x20000 else scenario.bank3_start
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": ret & 0xFFFFFFFF})
        elif name == "AsdGpu_BankEnd":
            ret = (
                scenario.bank2_start + scenario.bank2_size
                if r0 == 0x20000
                else scenario.bank3_start + scenario.bank3_size
            )
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": ret & 0xFFFFFFFF})
        elif name == "AsdGpu_SetRegions":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0, s1, s2, s3]})
        elif name == "AsdMem_AllocAlign":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            if (scenario.null_pool_mask >> alloc_call_idx) & 1:
                ptr = 0
            else:
                ptr = alloc_cursor
                alloc_bytes = max(16, (r3 + 15) & ~15)
                alloc_cursor += alloc_bytes
                allocs.append((ptr, r3))
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            alloc_call_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdMemBlockTree_Insert":
            root, _tail, count = struct.unpack("<III", bytes(uc_inst.mem_read(r0, 12)))
            new_root = root if root != 0 else r1
            uc_inst.mem_write(r0, struct.pack("<III", new_root, r1, (count + 1) & 0xFFFFFFFF))
            trace.append({"name": name, "args": [r0, r1]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=30000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    global_after = bytes(uc.mem_read(ASD_MEMORY_GLOBAL_ADDR, ASD_MEMORY_GLOBAL_SIZE))
    heap_after = bytes(uc.mem_read(HEAP_STRUCT_ADDR, HEAP_STRUCT_SIZE))
    region2_after = bytes(uc.mem_read(ASD_MEMORY_REGION2_ADDR, ASD_MEMORY_REGION_SIZE))
    region3_after = bytes(uc.mem_read(ASD_MEMORY_REGION3_ADDR, ASD_MEMORY_REGION_SIZE))
    alloc_after = [
        {"addr": hex(ptr), "size": sz, "bytes_hex": bytes(uc.mem_read(ptr, sz)).hex()}
        for ptr, sz in allocs
    ]

    return {
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "global_bytes": global_after,
        "heap_bytes": heap_after,
        "region2_bytes": region2_after,
        "region3_bytes": region3_after,
        "alloc_nodes": alloc_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["global_bytes"] == b["global_bytes"]
        and a["heap_bytes"] == b["heap_bytes"]
        and a["region2_bytes"] == b["region2_bytes"]
        and a["region3_bytes"] == b["region3_bytes"]
        and a["alloc_nodes"] == b["alloc_nodes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="heap_below_threshold",
            heap_start=0x14000000,
            heap_size=0x01800000,
            bank2_start=0x1F000000,
            bank2_size=0x00200000,
            bank3_start=0x1F400000,
            bank3_size=0x00400000,
            heap_field_14=0x12345678,
            heap_field_18=0x9ABCDEF0,
            global_block_handle=0xCAFE0001,
            global_block_handle_hi=0xCAFE0002,
        ),
        Scenario(
            label="heap_at_threshold",
            heap_start=0x14100000,
            heap_size=0x02000100,
            bank2_start=0x1F100000,
            bank2_size=0x00180000,
            bank3_start=0x1F500000,
            bank3_size=0x00280000,
            heap_field_14=0x0A0B0C0D,
            heap_field_18=0x0E0F1011,
            global_block_handle=0xBEEF0001,
            global_block_handle_hi=0xBEEF0002,
        ),
        Scenario(
            label="heap_above_threshold",
            heap_start=0x14200000,
            heap_size=0x02400200,
            bank2_start=0x1F200000,
            bank2_size=0x00300000,
            bank3_start=0x1F600000,
            bank3_size=0x00500000,
            heap_field_14=0x55667788,
            heap_field_18=0x99AABBCC,
            global_block_handle=0xDEAD0001,
            global_block_handle_hi=0xDEAD0002,
        ),
        Scenario(
            label="pool_alloc_null",
            heap_start=0x14300000,
            heap_size=0x02200000,
            bank2_start=0x1F300000,
            bank2_size=0x00100000,
            bank3_start=0x1F700000,
            bank3_size=0x00100000,
            heap_field_14=0x01020304,
            heap_field_18=0x05060708,
            global_block_handle=0xFACE0001,
            global_block_handle_hi=0xFACE0002,
            null_pool_mask=(1 << 2) | (1 << 3) | (1 << 4),
        ),
    ]
    for idx in range(extra_cases):
        above = (idx % 2) == 0
        heap_size = (
            0x02000100 + rng.randint(1, 32) * 0x1000
            if above
            else rng.randint(0x10, 0x2000) * 0x1000
        )
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                heap_start=0x15000000 + rng.randint(0, 16) * 0x10000,
                heap_size=heap_size,
                bank2_start=0x1F000000 + rng.randint(0, 8) * 0x10000,
                bank2_size=rng.randint(1, 16) * 0x10000,
                bank3_start=0x1F800000 + rng.randint(0, 8) * 0x10000,
                bank3_size=rng.randint(1, 16) * 0x10000,
                heap_field_14=rng.getrandbits(32),
                heap_field_18=rng.getrandbits(32),
                global_block_handle=rng.getrandbits(32),
                global_block_handle_hi=rng.getrandbits(32),
                null_pool_mask=rng.randint(0, 7) << 2,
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
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "heap_size": hex(scenario.heap_size),
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_threshold_ge",
            "if (asd_mem->heap->heap_size > 0x02000100u)",
            "if (asd_mem->heap->heap_size >= 0x02000100u)",
            scenarios[1],  # heap_at_threshold
        ),
        (
            "wrong_reserve_offset",
            "const u32 reserve = asd_mem->heap->heap_size + 0xFE000080u;",
            "const u32 reserve = asd_mem->heap->heap_size + 0xFE000100u;",
            scenarios[2],  # heap_above_threshold
        ),
        (
            "wrong_set_regions_arg0",
            "heap->field_14,\n        heap->field_18,",
            "asd_mem->block_handle,\n        asd_mem->block_handle_hi,",
            scenarios[0],  # heap_below_threshold
        ),
        (
            "wrong_pool_vtable",
            "CreatePoolObject(kAsdMemoryPool20000VTable)",
            "CreatePoolObject(kAsdMemoryPool100VTable)",
            scenarios[0],  # heap_below_threshold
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
            "reason": "Single void() caller at 0x00101324 (crt_func_00101308+0x1c); global/heap/region mutations and callee traces are verified directly.",
        },
        "limitations": [
            "All 14 extern callees are stubbed at their code.bin VAs with deterministic returns, tree-header updates, and argument/order tracing.",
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
