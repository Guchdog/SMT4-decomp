#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential validation for engine_func_00236958 (0x00236958)."""
from __future__ import annotations

import argparse
import csv
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang

SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_00236958_candidate.cpp"
CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
LEDGER_PATH = ROOT / "config/functions.csv"

ORIG_ADDR = 0x00236958
ORIG_SIZE = 3552

TEXT_BASE = 0x00100000
TEXT_MAP_SIZE = 0x00480000
CAND_BASE = 0x01000000
CAND_MAP_SIZE = 0x00100000
WORK_BASE = 0x20000000
WORK_MAP_SIZE = 0x00100000
STACK_BASE = 0x21000000
STACK_MAP_SIZE = 0x00010000
INITIAL_SP = STACK_BASE + 0x0000F000
END_ADDR = 0x010F0000

ALLOC_STUB_ADDR = 0x010E0000
FREE_STUB_ADDR = 0x010E0010
ASD_FLAG_TEST_AND_SET_ADDR = 0x002C00D4

ALLOC_OBJ_ADDR = WORK_BASE + 0x1000
ALLOC_VTABLE_ADDR = WORK_BASE + 0x1100
CTX_ADDR = WORK_BASE + 0x2000
CTX_SIZE = 0x60
SOURCE_ADDR = WORK_BASE + 0x3000
HEAP_BASE = WORK_BASE + 0x10000

BSS_INIT_ADDRS = (
    0x00471F74,
    0x00471F70,
    0x00471F6C,
    0x00471F68,
    0x00471F64,
    0x00471F60,
    0x00471F5C,
    0x00471F58,
    0x00471F54,
    0x00471F50,
    0x00471F4C,
    0x00471F48,
)
BSS_NODE8_ADDRS = (
    0x00471F78,
    0x00471F80,
    0x00471F88,
    0x00471F90,
    0x00471F98,
    0x00471FA0,
    0x00471FA8,
    0x00471FB0,
    0x00471FB8,
    0x00471FC0,
    0x00471FC8,
)
BSS_NODE16_ADDR = 0x004E9DB8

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

TARGET_SYMBOLS: dict[str, int] = {
    "AsdFlag_TestAndSet": ASD_FLAG_TEST_AND_SET_ADDR | 1,  # Thumb entry
    "g_RenderInit_471f74": 0x00471F74,
    "g_RenderInit_471f70": 0x00471F70,
    "g_RenderInit_471f6c": 0x00471F6C,
    "g_RenderInit_471f68": 0x00471F68,
    "g_RenderInit_471f64": 0x00471F64,
    "g_RenderInit_471f60": 0x00471F60,
    "g_RenderInit_471f5c": 0x00471F5C,
    "g_RenderInit_471f58": 0x00471F58,
    "g_RenderInit_471f54": 0x00471F54,
    "g_RenderInit_471f50": 0x00471F50,
    "g_RenderInit_471f4c": 0x00471F4C,
    "g_RenderInit_471f48": 0x00471F48,
    "g_RenderNode_471f78": 0x00471F78,
    "g_RenderNode_471f80": 0x00471F80,
    "g_RenderNode_471f88": 0x00471F88,
    "g_RenderNode_471f90": 0x00471F90,
    "g_RenderNode_471f98": 0x00471F98,
    "g_RenderNode_471fa0": 0x00471FA0,
    "g_RenderNode_471fa8": 0x00471FA8,
    "g_RenderNode_471fb0": 0x00471FB0,
    "g_RenderNode_471fb8": 0x00471FB8,
    "g_RenderNode_471fc0": 0x00471FC0,
    "g_RenderNode_471fc8": 0x00471FC8,
    "g_RenderNode_4e9db8": BSS_NODE16_ADDR,
}


@dataclass(frozen=True)
class PinnedReference:
    image: bytes
    image_sha256: str
    orig_bytes: bytes


@dataclass(frozen=True)
class LinkedCandidate:
    segments: tuple[tuple[int, bytes], ...]
    symbols: dict[str, int]
    function_sizes: dict[str, int]


@dataclass(frozen=True)
class VectorInit:
    has_old: bool = False
    old_count: int = 0
    cap_tag: int = 0


@dataclass(frozen=True)
class ScenarioConfig:
    name: str
    requested: int
    ids: tuple[int, ...] = ()
    list_count: int = 0
    pre_initialized: bool = False
    fail_on_alloc_index: int | None = None
    pre_vectors: tuple[VectorInit, VectorInit, VectorInit, VectorInit, VectorInit] = (
        VectorInit(),
        VectorInit(),
        VectorInit(),
        VectorInit(),
        VectorInit(),
    )


def load_pinned_reference(
    code_path: Path = CODE_PATH,
    game_info_path: Path = GAME_INFO_PATH,
    ledger_path: Path = LEDGER_PATH,
) -> PinnedReference:
    image = code_path.read_bytes()
    game_info = json.loads(game_info_path.read_text(encoding="utf-8"))
    image_hash = hashlib.sha256(image).hexdigest()
    if image_hash != game_info["code_sha256"] or len(image) != game_info["code_bin_size"]:
        raise ValueError("code.bin does not match pinned config/game_info.json")

    with ledger_path.open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))
    row = next((r for r in rows if int(r["address"], 16) == ORIG_ADDR), None)
    if row is None or int(row["size"]) != ORIG_SIZE or row["name"] != "engine_func_00236958":
        raise ValueError(f"Unexpected ledger row for engine_func_00236958: {row}")

    offset = ORIG_ADDR - TEXT_BASE
    orig_bytes = image[offset : offset + ORIG_SIZE]
    return PinnedReference(image=image, image_sha256=image_hash, orig_bytes=orig_bytes)


def _find_lld() -> Path:
    clang = find_clang()
    lld = clang.parent / ("ld.lld.exe" if clang.suffix.lower() == ".exe" else "ld.lld")
    if lld.is_file():
        return lld
    raise FileNotFoundError(f"ld.lld not found next to clang++ at {lld}")


def _parse_elf32(elf_bytes: bytes) -> tuple[tuple[tuple[int, bytes], ...], dict[str, int]]:
    if len(elf_bytes) < 52 or elf_bytes[:4] != b"\x7fELF":
        raise ValueError("Invalid ELF32 image")

    e_phoff, e_shoff = struct.unpack_from("<II", elf_bytes, 28)
    e_phentsize, e_phnum, e_shentsize, e_shnum, _e_shstrndx = struct.unpack_from(
        "<HHHHH", elf_bytes, 42
    )

    segments: list[tuple[int, bytes]] = []
    for idx in range(e_phnum):
        off = e_phoff + idx * e_phentsize
        p_type, p_offset, p_vaddr, _p_paddr, p_filesz, p_memsz, _flags, _align = struct.unpack_from(
            "<IIIIIIII", elf_bytes, off
        )
        if p_type == 1 and p_memsz > 0:
            data = elf_bytes[p_offset : p_offset + p_filesz]
            if p_memsz > len(data):
                data = data + b"\x00" * (p_memsz - len(data))
            segments.append((p_vaddr, data))

    sh_headers = [
        struct.unpack_from("<IIIIIIIIII", elf_bytes, e_shoff + idx * e_shentsize)
        for idx in range(e_shnum)
    ]
    symbols: dict[str, int] = {}
    for _sh_name, sh_type, _flags, _addr, sh_offset, sh_size, sh_link, _info, _align, sh_entsize in sh_headers:
        if sh_type == 2 and sh_entsize >= 16:
            strtab_hdr = sh_headers[sh_link]
            strtab = elf_bytes[strtab_hdr[4] : strtab_hdr[4] + strtab_hdr[5]]
            for sym_off in range(sh_offset, sh_offset + sh_size, sh_entsize):
                st_name, st_value, _st_size, _st_info, _st_other, _st_shndx = struct.unpack_from(
                    "<IIIBBH", elf_bytes, sym_off
                )
                if st_name:
                    end = strtab.find(b"\x00", st_name)
                    name = strtab[st_name:end].decode("utf-8", errors="replace")
                    symbols[name] = st_value

    return tuple(segments), symbols


def build_cpp_object(src_path: Path, out_dir: Path, stem: str) -> tuple[LinkedCandidate, dict[str, int]]:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj_path = out_dir / f"{stem}.o"
    elf_path = out_dir / f"{stem}.elf"

    compile_res = compile_tu_armv6k(src_path, obj_path, ROOT)
    if compile_res.returncode != 0:
        raise RuntimeError(f"Compilation failed:\n{compile_res.stderr}")

    extracted = extract_elf_functions_detailed(obj_path)
    function_sizes = {name: len(code) for name, (code, _relocs) in extracted.items()}

    lld = _find_lld()
    link_cmd = [
        str(lld),
        "-m",
        "armelf_linux_eabi",
        f"--Ttext=0x{CAND_BASE:08X}",
        f"--image-base=0x{CAND_BASE:08X}",
        "-e",
        "h18_00236958_candidate",
    ]
    for sym, addr in sorted(TARGET_SYMBOLS.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes), function_sizes


def run_simulation(
    image: bytes,
    candidate: LinkedCandidate | None,
    entry_addr: int,
    cfg: ScenarioConfig,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.mem_map(TEXT_BASE, TEXT_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(TEXT_BASE, image)
    uc.mem_map(CAND_BASE, CAND_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(WORK_BASE, WORK_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_MAP_SIZE, unicorn.UC_PROT_ALL)

    if candidate is not None:
        for vaddr, seg_bytes in candidate.segments:
            uc.mem_write(vaddr, seg_bytes)

    # Zero-init .bss singletons and flags (or pre-initialize flags)
    init_val = 1 if cfg.pre_initialized else 0
    for addr in BSS_INIT_ADDRS:
        uc.mem_write(addr, struct.pack("<I", init_val))
    for addr in BSS_NODE8_ADDRS:
        uc.mem_write(addr, b"\x00" * 8)
    uc.mem_write(BSS_NODE16_ADDR, b"\x00" * 16)

    # Set up allocator object and vtable
    uc.mem_write(ALLOC_OBJ_ADDR, struct.pack("<I", ALLOC_VTABLE_ADDR))
    vtable = bytearray(16)
    struct.pack_into("<II", vtable, 8, ALLOC_STUB_ADDR, FREE_STUB_ADDR)
    uc.mem_write(ALLOC_VTABLE_ADDR, bytes(vtable))

    # Set up RenderListSource
    src_buf = bytearray(0x20 + len(cfg.ids) * 4)
    struct.pack_into("<I", src_buf, 0x10, cfg.list_count & 0xFFFFFFFF)
    struct.pack_into("<I", src_buf, 0x18, len(cfg.ids) & 0xFFFFFFFF)
    struct.pack_into("<I", src_buf, 0x1C, 4)  # id array starts at +0x20
    for idx, val in enumerate(cfg.ids):
        struct.pack_into("<I", src_buf, 0x20 + idx * 4, val & 0xFFFFFFFF)
    uc.mem_write(SOURCE_ADDR, bytes(src_buf))

    # Set up RenderListContext (+0x04 allocator, +0x08 source, +0x0C commands, +0x20/+0x30/+0x40/+0x50 lists)
    ctx_buf = bytearray(CTX_SIZE)
    struct.pack_into("<II", ctx_buf, 0x04, ALLOC_OBJ_ADDR, SOURCE_ADDR)
    vec_offsets = (0x0C, 0x20, 0x30, 0x40, 0x50)
    pre_heap_cursor = WORK_BASE + 0x8000
    for vec_off, vec_init in zip(vec_offsets, cfg.pre_vectors):
        if vec_init.has_old:
            old_begin = pre_heap_cursor
            old_end = old_begin + vec_init.old_count * 4
            pre_heap_cursor += max(vec_init.old_count * 4, 0x20)
            struct.pack_into(
                "<IIII",
                ctx_buf,
                vec_off,
                ALLOC_OBJ_ADDR,
                old_begin,
                old_end,
                (vec_init.cap_tag & 0xC0000000) | (vec_init.old_count & 0x3FFFFFFF),
            )
    uc.mem_write(CTX_ADDR, bytes(ctx_buf))

    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_R0, CTX_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, cfg.requested & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, INITIAL_SP)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    call_log: list[dict[str, Any]] = []
    heap_cursor = HEAP_BASE
    alloc_index = 0
    fault: dict[str, Any] | None = None
    finished = False

    def on_code(u: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal finished, heap_cursor, alloc_index
        if address == END_ADDR:
            finished = True
            u.emu_stop()
            return
        if address == ALLOC_STUB_ADDR:
            owner = u.reg_read(A.UC_ARM_REG_R0)
            size = u.reg_read(A.UC_ARM_REG_R1)
            align = u.reg_read(A.UC_ARM_REG_R2)
            idx = alloc_index
            alloc_index += 1
            if cfg.fail_on_alloc_index is not None and idx == cfg.fail_on_alloc_index:
                ptr = 0
            else:
                eff_align = max(align, 4)
                heap_cursor = (heap_cursor + eff_align - 1) & ~(eff_align - 1)
                ptr = heap_cursor
                heap_cursor += max(size, 4)
            call_log.append(
                {
                    "callee": "alloc",
                    "owner": owner,
                    "size": size,
                    "align": align,
                    "ret": ptr,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, ptr)
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return
        if address == FREE_STUB_ADDR:
            owner = u.reg_read(A.UC_ARM_REG_R0)
            block = u.reg_read(A.UC_ARM_REG_R1)
            call_log.append({"callee": "free", "owner": owner, "block": block})
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return
        if address == ASD_FLAG_TEST_AND_SET_ADDR:
            flag_addr = u.reg_read(A.UC_ARM_REG_R0)
            call_log.append({"callee": "AsdFlag_TestAndSet", "flag": flag_addr})
            cur_val = struct.unpack("<I", u.mem_read(flag_addr, 4))[0]
            if cur_val == 0:
                u.mem_write(flag_addr, struct.pack("<I", 1))
                u.reg_write(A.UC_ARM_REG_R0, 1)
            else:
                u.reg_write(A.UC_ARM_REG_R0, 0)
            lr = u.reg_read(A.UC_ARM_REG_LR)
            cpsr = u.reg_read(A.UC_ARM_REG_CPSR)
            if (lr & 1) == 0:
                u.reg_write(A.UC_ARM_REG_CPSR, cpsr & ~0x20)
            u.reg_write(A.UC_ARM_REG_PC, lr & ~1)
            return

    def on_mem_invalid(_u: unicorn.Uc, access: int, address: int, size: int, value: int, _ud: Any) -> bool:
        nonlocal fault
        fault = {
            "access": int(access),
            "address": hex(address),
            "size": size,
            "value": hex(value),
        }
        return False

    uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, on_mem_invalid)

    try:
        uc.emu_start(entry_addr, END_ADDR + 4, count=50000)
    except unicorn.UcError as exc:
        if fault is None:
            fault = {"uc_error": str(exc), "pc": hex(uc.reg_read(A.UC_ARM_REG_PC))}

    ret_r0 = uc.reg_read(A.UC_ARM_REG_R0)
    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    callee_after = [uc.reg_read(r) for r in CALLEE_REGS]
    abi_preserved = (
        finished
        and fault is None
        and sp_after == INITIAL_SP
        and callee_after == CALLEE_SENTINELS
    )

    ctx_after = bytes(uc.mem_read(CTX_ADDR, CTX_SIZE))
    cmd_begin, cmd_end = struct.unpack_from("<II", ctx_after, 0x0C + 4)
    cmd_ptrs: list[int] = []
    if cmd_begin != 0 and cmd_end >= cmd_begin:
        n_cmds = (cmd_end - cmd_begin) // 4
        cmd_bytes = bytes(uc.mem_read(cmd_begin, n_cmds * 4))
        cmd_ptrs = list(struct.unpack(f"<{n_cmds}I", cmd_bytes))

    bss_snapshot = bytearray()
    for addr in BSS_INIT_ADDRS:
        bss_snapshot.extend(uc.mem_read(addr, 4))
    for addr in BSS_NODE8_ADDRS:
        bss_snapshot.extend(uc.mem_read(addr, 8))
    bss_snapshot.extend(uc.mem_read(BSS_NODE16_ADDR, 16))

    return {
        "ret_r0": ret_r0,
        "finished": finished,
        "fault": fault,
        "abi_preserved": abi_preserved,
        "call_log": call_log,
        "cmd_ptrs": cmd_ptrs,
        "ctx_sha256": hashlib.sha256(ctx_after).hexdigest(),
        "bss_sha256": hashlib.sha256(bytes(bss_snapshot)).hexdigest(),
    }


def build_scenarios() -> list[ScenarioConfig]:
    return [
        ScenarioConfig(name="zero_counts_resize_0", requested=0, ids=(), list_count=0),
        ScenarioConfig(name="zero_counts_resize_1", requested=1, ids=(), list_count=0),
        ScenarioConfig(
            name="all_12_ids_plus_default_resize_1",
            requested=1,
            ids=(0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 99),
            list_count=5,
        ),
        ScenarioConfig(
            name="second_pass_free_old_resize_0",
            requested=0,
            ids=(4, 11, 0, 12),
            list_count=3,
            pre_initialized=True,
            pre_vectors=(
                VectorInit(has_old=True, old_count=2, cap_tag=0),
                VectorInit(has_old=True, old_count=2, cap_tag=0),
                VectorInit(has_old=True, old_count=2, cap_tag=0),
                VectorInit(has_old=True, old_count=2, cap_tag=0),
                VectorInit(has_old=True, old_count=2, cap_tag=0),
            ),
        ),
        ScenarioConfig(
            name="inline_tag_preexisting_vectors_resize_1",
            requested=1,
            ids=(1, 4, 8),
            list_count=8,
            pre_vectors=(
                VectorInit(has_old=True, old_count=1, cap_tag=0x40000000),
                VectorInit(has_old=True, old_count=2, cap_tag=0x40000000),
                VectorInit(has_old=True, old_count=2, cap_tag=0x40000000),
                VectorInit(has_old=True, old_count=2, cap_tag=0x40000000),
                VectorInit(has_old=True, old_count=2, cap_tag=0x40000000),
            ),
        ),
        ScenarioConfig(
            name="alloc_fail_commands_0x80000000",
            requested=1,
            ids=(0, 1),
            list_count=4,
            fail_on_alloc_index=0,
        ),
        ScenarioConfig(
            name="alloc_fail_list_a_0x80000000",
            requested=1,
            ids=(0,),
            list_count=4,
            fail_on_alloc_index=1,
        ),
        ScenarioConfig(
            name="alloc_fail_list_b_0x80000000",
            requested=1,
            ids=(0,),
            list_count=4,
            fail_on_alloc_index=2,
        ),
        ScenarioConfig(
            name="alloc_fail_list_c_0x80000000",
            requested=1,
            ids=(0,),
            list_count=4,
            fail_on_alloc_index=3,
        ),
        ScenarioConfig(
            name="alloc_fail_list_d_0x80000000",
            requested=1,
            ids=(0,),
            list_count=4,
            fail_on_alloc_index=4,
        ),
    ]


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference()
    candidate, function_sizes = build_cpp_object(SRC_PATH, out_dir, "h18_00236958_candidate")
    cand_addr = candidate.symbols["h18_00236958_candidate"]

    cases: list[dict[str, Any]] = []
    all_passed = True
    for cfg in build_scenarios():
        orig = run_simulation(pinned.image, None, ORIG_ADDR, cfg)
        cand = run_simulation(pinned.image, candidate, cand_addr, cfg)
        expected_ret = 0x80000000 if cfg.fail_on_alloc_index is not None else 0
        passed = (
            orig["abi_preserved"]
            and cand["abi_preserved"]
            and orig["ret_r0"] == cand["ret_r0"] == expected_ret
            and orig["call_log"] == cand["call_log"]
            and orig["cmd_ptrs"] == cand["cmd_ptrs"]
            and orig["ctx_sha256"] == cand["ctx_sha256"]
            and orig["bss_sha256"] == cand["bss_sha256"]
        )
        if not passed:
            all_passed = False
        cases.append(
            {
                "name": cfg.name,
                "requested": cfg.requested,
                "command_count": len(cfg.ids),
                "list_count": cfg.list_count,
                "fail_on_alloc_index": cfg.fail_on_alloc_index,
                "passed": passed,
                "orig_abi_preserved": orig["abi_preserved"],
                "cand_abi_preserved": cand["abi_preserved"],
                "ret_r0": hex(orig["ret_r0"]),
                "ret_match": orig["ret_r0"] == cand["ret_r0"] == expected_ret,
                "calls_match": orig["call_log"] == cand["call_log"],
                "cmd_ptrs_match": orig["cmd_ptrs"] == cand["cmd_ptrs"],
                "ctx_match": orig["ctx_sha256"] == cand["ctx_sha256"],
                "bss_match": orig["bss_sha256"] == cand["bss_sha256"],
                "call_count": len(orig["call_log"]),
                "orig_fault": orig["fault"],
                "cand_fault": cand["fault"],
            }
        )

    src_text = SRC_PATH.read_text(encoding="utf-8")
    mutant_specs = [
        (
            "mutant_skip_list_d_when_requested",
            "    if (requested != 0) {",
            "    if (false && requested != 0) {",
            ScenarioConfig(
                name="ctrl_skip_list_d",
                requested=1,
                ids=(0, 4),
                list_count=5,
            ),
        ),
        (
            "mutant_wrong_fail_return",
            "    if (command_block == nullptr) {\n        return static_cast<s32>(0x80000000u);\n    }",
            "    if (command_block == nullptr) {\n        return -1;\n    }",
            ScenarioConfig(
                name="ctrl_fail_ret",
                requested=1,
                ids=(0, 1),
                list_count=4,
                fail_on_alloc_index=0,
            ),
        ),
        (
            "mutant_wrong_node4_flag_0c",
            "        ::g_RenderNode_4e9db8.flag_0c = 1;",
            "        ::g_RenderNode_4e9db8.flag_0c = 0;",
            ScenarioConfig(
                name="ctrl_node4_flag",
                requested=0,
                ids=(4,),
                list_count=1,
            ),
        ),
    ]

    mutant_dir = out_dir / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    negative_controls: list[dict[str, Any]] = []
    for name, needle, replacement, ctrl_cfg in mutant_specs:
        if src_text.count(needle) != 1:
            raise RuntimeError(f"Mutation anchor not unique: {name}")
        mutant_src = mutant_dir / f"{name}.cpp"
        mutant_src.write_text(src_text.replace(needle, replacement), encoding="utf-8")
        mut_cand, _ = build_cpp_object(mutant_src, mutant_dir, name)
        mut_addr = mut_cand.symbols["h18_00236958_candidate"]

        orig_res = run_simulation(pinned.image, None, ORIG_ADDR, ctrl_cfg)
        mut_res = run_simulation(pinned.image, mut_cand, mut_addr, ctrl_cfg)
        detected = (
            orig_res["ret_r0"] != mut_res["ret_r0"]
            or orig_res["call_log"] != mut_res["call_log"]
            or orig_res["ctx_sha256"] != mut_res["ctx_sha256"]
            or orig_res["bss_sha256"] != mut_res["bss_sha256"]
        )
        negative_controls.append(
            {
                "name": name,
                "detected": detected,
                "orig_ret": hex(orig_res["ret_r0"]),
                "mutant_ret": hex(mut_res["ret_r0"]),
                "orig_call_count": len(orig_res["call_log"]),
                "mutant_call_count": len(mut_res["call_log"]),
            }
        )

    overall_passed = all_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "engine_func_00236958",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": function_sizes["h18_00236958_candidate"],
        "function_sizes": function_sizes,
        "image_sha256": pinned.image_sha256,
        "cases": cases,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for engine_func_00236958 (0x00236958)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/00236958",
        help="Directory for compiled object/ELF artifacts and default report.",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help="Optional explicit path for the JSON report.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite an existing --output JSON report if present.",
    )
    args = parser.parse_args(argv)

    out_dir: Path = args.output_dir
    report_path: Path = args.output if args.output is not None else out_dir / "report.json"

    if report_path.exists() and not args.overwrite and args.output is not None:
        print(f"Error: output file already exists (use --overwrite): {report_path}", file=sys.stderr)
        return 2

    report = run_experiment(out_dir)
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    print(
        f"H18 engine_func_00236958: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
