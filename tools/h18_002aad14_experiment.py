#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential validation for engine_func_002aad14 (0x002AAD14)."""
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

SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_002aad14_candidate.cpp"
CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
LEDGER_PATH = ROOT / "config/functions.csv"

ORIG_ADDR = 0x002AAD14
ORIG_SIZE = 3484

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

SENTINEL_ADDR = 0x0044E858
RESULT_VTABLE_FN2_ADDR = 0x010E0800

DESC_ADDR = WORK_BASE + 0x1000
OUT_STREAM_ADDR = WORK_BASE + 0x2000
OUT2_STREAM_ADDR = WORK_BASE + 0x2100
CTX_ADDR = WORK_BASE + 0x3000
PACKED_ADDR = WORK_BASE + 0x4000
RESULT_OBJ_ADDR = WORK_BASE + 0x5000
RESULT_VTABLE_ADDR = WORK_BASE + 0x5100
WALK_NODE1_ADDR = WORK_BASE + 0x5200
WALK_NODE2_ADDR = WORK_BASE + 0x5300
TAIL_ARG_ADDR = WORK_BASE + 0x6000
STREAM_BUF_BASE = WORK_BASE + 0x10000
STREAM2_BUF_BASE = WORK_BASE + 0x20000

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

VFP_CALLEE_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
    A.UC_ARM_REG_D12,
    A.UC_ARM_REG_D13,
    A.UC_ARM_REG_D14,
    A.UC_ARM_REG_D15,
]
VFP_CALLEE_SENTINELS = [
    0xD800000000000008 + i * 0x0101010101010101 for i in range(8)
]
VFP_SCRATCH_REGS = [
    A.UC_ARM_REG_D0,
    A.UC_ARM_REG_D1,
    A.UC_ARM_REG_D2,
    A.UC_ARM_REG_D3,
    A.UC_ARM_REG_D4,
    A.UC_ARM_REG_D5,
    A.UC_ARM_REG_D6,
    A.UC_ARM_REG_D7,
]

CALLEE_ADDRS: dict[str, int] = {
    "engine_func_0012f0ec": 0x0012F0EC,
    "engine_func_0012becc": 0x0012BECC,
    "ui_func_0012c97c": 0x0012C97C,
    "engine_func_0012ecdc": 0x0012ECDC,
    "engine_func_0012e6a4": 0x0012E6A4,
    "engine_func_0012daac": 0x0012DAAC,
    "engine_func_002b3cb0": 0x002B3CB0,
    "func_0012b570": 0x0012B570,
    "engine_func_0012b7c4": 0x0012B7C4,
    "engine_func_0012c348": 0x0012C348,
    "engine_func_0012acdc": 0x0012ACDC,
    "engine_func_0012b1ac": 0x0012B1AC,
    "func_0012d444": 0x0012D444,
    "func_002b4454": 0x002B4454,
    "func_0012c69c": 0x0012C69C,
    "func_0012ea84": 0x0012EA84,
    "func_0012e3a0": 0x0012E3A0,
    "func_0012d99c": 0x0012D99C,
    "func_002b43b0": 0x002B43B0,
    "func_0012b478": 0x0012B478,
    "func_0012b638": 0x0012B638,
    "func_0012b728": 0x0012B728,
    "func_0012c090": 0x0012C090,
    "func_0012abe4": 0x0012ABE4,
    "func_0012b0b4": 0x0012B0B4,
    "func_0012d314": 0x0012D314,
    "func_00132904": 0x00132904,
}
ADDR_TO_CALLEE: dict[int, str] = {addr: name for name, addr in CALLEE_ADDRS.items()}

TARGET_SYMBOLS: dict[str, int] = {
    **CALLEE_ADDRS,
    "g_EngineDrawSentinel_44e858": SENTINEL_ADDR,
}

PACKET16_CALLEES = {
    "engine_func_0012f0ec",
    "engine_func_0012becc",
    "ui_func_0012c97c",
    "engine_func_0012ecdc",
    "engine_func_0012daac",
    "func_0012b570",
    "engine_func_0012c348",
    "engine_func_0012acdc",
    "engine_func_0012b1ac",
    "func_0012d444",
    "func_0012c69c",
}
PACKET32_CALLEES = {
    "engine_func_0012e6a4",
    "engine_func_002b3cb0",
    "engine_func_0012b7c4",
    "func_0012b638",
    "func_0012b728",
}
STREAM_4_2_CALLEES = {
    "func_0012ea84",
    "func_0012d99c",
    "func_0012b478",
    "func_0012c090",
    "func_0012abe4",
    "func_0012b0b4",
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
class ScenarioConfig:
    name: str
    tag: int
    commit: int
    packed_null: bool = False
    out_null: bool = False
    out2_null: bool = False
    tail_arg_null: bool = True
    call_word: int = 0x11223344
    scale_bits: int = 0x3FC00000  # 1.5f
    field_04: int = 0x05
    field_08: int = 0x3F800000  # 1.0f
    field_0c: int = 0x03
    field_10: int = 0x40000000  # 2.0f
    field_14: int = 0x40400000  # 3.0f
    field_18: int = 0x40800000  # 4.0f
    field_1c: int = 0xBF800000  # -1.0f
    field_20: int = 0x10
    field_24: int = 0x02
    packed_count_20: int = 0x07
    packed_count_28: int = 0
    packed_rel_e0: int = 0x05
    lane_count: int = 0
    record_match_index: int | None = None
    stream_align: int = 8
    stream_max_align: int = 8
    stream_cursor_offset: int = 4
    builder_ret_nonnull: bool = False
    vtable_walk_mode: str = "null"  # "null", "sentinel", "chain_sentinel", "chain_null"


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
    if row is None or int(row["size"]) != ORIG_SIZE or row["name"] != "engine_func_002aad14":
        raise ValueError(f"Unexpected ledger row for engine_func_002aad14: {row}")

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
        "h18_002aad14_candidate",
    ]
    for sym, addr in sorted(TARGET_SYMBOLS.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes), function_sizes


def _read_u32(uc: unicorn.Uc, addr: int) -> int:
    return struct.unpack("<I", uc.mem_read(addr, 4))[0]


def _read_u32_list(uc: unicorn.Uc, addr: int, count: int) -> list[int]:
    return list(struct.unpack(f"<{count}I", uc.mem_read(addr, count * 4)))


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

    # Set up EngineDrawDesc
    desc_buf = bytearray(0x28)
    desc_buf[0x04] = cfg.field_04 & 0xFF
    struct.pack_into(
        "<IIIIIII",
        desc_buf,
        0x08,
        cfg.field_08 & 0xFFFFFFFF,
        cfg.field_0c & 0xFFFFFFFF,
        cfg.field_10 & 0xFFFFFFFF,
        cfg.field_14 & 0xFFFFFFFF,
        cfg.field_18 & 0xFFFFFFFF,
        cfg.field_1c & 0xFFFFFFFF,
        cfg.field_20 & 0xFFFFFFFF,
    )
    desc_buf[0x24] = cfg.field_24 & 0xFF
    uc.mem_write(DESC_ADDR, bytes(desc_buf))

    # Set up DrawStream out & out2
    uc.mem_write(
        OUT_STREAM_ADDR,
        struct.pack("<III", STREAM_BUF_BASE + cfg.stream_cursor_offset, cfg.stream_align, cfg.stream_max_align),
    )
    uc.mem_write(
        OUT2_STREAM_ADDR,
        struct.pack("<III", STREAM2_BUF_BASE + cfg.stream_cursor_offset, cfg.stream_align, cfg.stream_max_align),
    )

    # Set up EngineDrawPacked (with optional +0xE0 lane table and +0x2C records for 0x40000092)
    packed_buf = bytearray(0x400)
    struct.pack_into("<I", packed_buf, 0x00, cfg.tag & 0xFFFFFFFF)
    struct.pack_into("<I", packed_buf, 0x20, cfg.packed_count_20 & 0xFFFFFFFF)
    struct.pack_into("<I", packed_buf, 0x28, cfg.packed_count_28 & 0xFFFFFFFF)
    if cfg.tag == 0x40000092:
        # Place lane struct at PACKED_ADDR + 0x100 (rel_e0 = 0x20 from +0xE0)
        struct.pack_into("<I", packed_buf, 0xE0, 0x20)
        struct.pack_into("<I", packed_buf, 0x100 + 0x18, cfg.lane_count & 0xFFFFFFFF)
        if cfg.packed_count_28 > 0:
            # Place entries array at PACKED_ADDR + 0x140 (rel_2c = 0x114 from +0x2C)
            entries_off = 0x140
            struct.pack_into("<I", packed_buf, 0x2C, entries_off - 0x2C)
            records_base_off = 0x200
            for idx in range(cfg.packed_count_28):
                entry_off = entries_off + idx * 16
                rec_off = records_base_off + idx * 16
                # entry + 0x28 points to rec_off
                struct.pack_into("<I", packed_buf, entry_off + 0x28, rec_off - (entry_off + 0x28))
                if cfg.record_match_index is not None and idx == cfg.record_match_index:
                    struct.pack_into("<I", packed_buf, rec_off + 4, 1)
                    struct.pack_into("<I", packed_buf, rec_off + 0xC, 1)
                else:
                    struct.pack_into("<I", packed_buf, rec_off + 4, 0)
                    struct.pack_into("<I", packed_buf, rec_off + 0xC, 0)
    else:
        struct.pack_into("<I", packed_buf, 0xE0, cfg.packed_rel_e0 & 0xFFFFFFFF)
    uc.mem_write(PACKED_ADDR, bytes(packed_buf))

    # Set up result object & vtable for vtable_walk
    uc.mem_write(RESULT_OBJ_ADDR, struct.pack("<I", RESULT_VTABLE_ADDR))
    vtable = bytearray(16)
    struct.pack_into("<I", vtable, 8, RESULT_VTABLE_FN2_ADDR)
    uc.mem_write(RESULT_VTABLE_ADDR, bytes(vtable))
    uc.mem_write(WALK_NODE1_ADDR, struct.pack("<I", WALK_NODE2_ADDR))
    if cfg.vtable_walk_mode == "chain_sentinel":
        uc.mem_write(WALK_NODE2_ADDR, struct.pack("<I", SENTINEL_ADDR))
    else:
        uc.mem_write(WALK_NODE2_ADDR, struct.pack("<I", 0))

    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    # Set registers & stack args (softfp ABI: 5 stack words at INITIAL_SP + 0x00..0x10)
    uc.reg_write(A.UC_ARM_REG_R0, DESC_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, 0 if cfg.out_null else OUT_STREAM_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, 0 if cfg.out2_null else OUT2_STREAM_ADDR)
    uc.reg_write(A.UC_ARM_REG_R3, CTX_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, INITIAL_SP)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)

    stack_args = struct.pack(
        "<IIIII",
        0 if cfg.packed_null else PACKED_ADDR,
        cfg.call_word & 0xFFFFFFFF,
        cfg.scale_bits & 0xFFFFFFFF,
        0 if cfg.tail_arg_null else TAIL_ARG_ADDR,
        cfg.commit & 0xFFFFFFFF,
    )
    uc.mem_write(INITIAL_SP, stack_args)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg in VFP_SCRATCH_REGS:
        uc.reg_write(reg, 0xDEADBEEFDEADBEEF)

    call_log: list[dict[str, Any]] = []
    fault: dict[str, Any] | None = None
    finished = False

    def on_code(u: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal finished
        if address == END_ADDR:
            finished = True
            u.emu_stop()
            return

        if address == RESULT_VTABLE_FN2_ADDR:
            self_ptr = u.reg_read(A.UC_ARM_REG_R0)
            call_log.append({"callee": "result_vtable_fn2", "self": self_ptr})
            if cfg.vtable_walk_mode == "sentinel":
                ret_node = SENTINEL_ADDR
            elif cfg.vtable_walk_mode in ("chain_sentinel", "chain_null"):
                ret_node = WALK_NODE1_ADDR
            else:
                ret_node = 0
            u.reg_write(A.UC_ARM_REG_R0, ret_node)
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return

        callee = ADDR_TO_CALLEE.get(address)
        if callee is None:
            return

        r0 = u.reg_read(A.UC_ARM_REG_R0)
        r1 = u.reg_read(A.UC_ARM_REG_R1)
        r2 = u.reg_read(A.UC_ARM_REG_R2)
        r3 = u.reg_read(A.UC_ARM_REG_R3)
        sp = u.reg_read(A.UC_ARM_REG_SP)

        entry: dict[str, Any] = {"callee": callee}
        ret_val = 0

        if callee == "func_00132904":
            s0, s1, s2, s3 = _read_u32_list(u, sp, 4)
            entry.update(
                {
                    "r0": r0,
                    "r1": r1,
                    "r2": r2,
                    "r3": r3,
                    "packed": s0,
                    "w1": s1,
                    "w2": s2,
                    "w3": s3,
                }
            )
        elif callee == "func_002b4454":
            f0_bits, f1_bits = _read_u32_list(u, sp, 2)
            entry.update(
                {"stream": r0, "packed": r1, "flags": r2, "four": r3, "f0": f0_bits, "f1": f1_bits}
            )
        elif callee == "func_0012e3a0":
            f_bits = _read_u32_list(u, sp, 5)
            entry.update({"stream": r0, "packed": r1, "flags": r2, "four": r3, "floats": f_bits})
        elif callee in STREAM_4_2_CALLEES:
            s0, s1 = _read_u32_list(u, sp, 2)
            entry.update({"stream": r0, "packed": r1, "flags": r2, "four": r3, "s0": s0, "s1": s1})
        elif callee == "func_0012d314":
            entry.update({"stream": r0, "packed": r1})
        elif callee == "func_002b43b0":
            entry.update({"stream": r0})
        elif callee in ("func_0012c69c", "func_0012b638", "func_0012b728"):
            nwords = 4 if callee == "func_0012c69c" else 8
            entry.update({"stream": r0, "packed": r1, "packet": _read_u32_list(u, r2, nwords)})
        elif callee == "func_0012d444":
            entry.update({"packed": r0, "packet": _read_u32_list(u, r1, 4), "call_word": r2})
            ret_val = RESULT_OBJ_ADDR if cfg.builder_ret_nonnull else 0
        elif callee == "engine_func_002b3cb0":
            entry.update(
                {
                    "packet": _read_u32_list(u, r0, 8),
                    "ctx": r1,
                    "packed": r2,
                    "call_word": r3,
                }
            )
            ret_val = RESULT_OBJ_ADDR if cfg.builder_ret_nonnull else 0
        elif callee == "engine_func_0012b7c4":
            scale_stack = _read_u32(u, sp)
            entry.update(
                {
                    "ctx": r0,
                    "packed": r1,
                    "packet": _read_u32_list(u, r2, 8),
                    "call_word": r3,
                    "scale_bits": scale_stack,
                }
            )
            ret_val = RESULT_OBJ_ADDR if cfg.builder_ret_nonnull else 0
        elif callee in PACKET16_CALLEES or callee in PACKET32_CALLEES:
            nwords = 8 if callee in PACKET32_CALLEES else 4
            entry.update(
                {
                    "ctx": r0,
                    "packed": r1,
                    "packet": _read_u32_list(u, r2, nwords),
                    "call_word": r3,
                }
            )
            ret_val = RESULT_OBJ_ADDR if cfg.builder_ret_nonnull else 0
        else:
            raise AssertionError(f"Unhandled callee: {callee}")

        call_log.append(entry)
        u.reg_write(A.UC_ARM_REG_R0, ret_val)
        u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))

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
    vfp_callee_after = [uc.reg_read(r) for r in VFP_CALLEE_REGS]
    abi_preserved = (
        finished
        and fault is None
        and sp_after == INITIAL_SP
        and callee_after == CALLEE_SENTINELS
        and vfp_callee_after == VFP_CALLEE_SENTINELS
    )

    out_stream = tuple(_read_u32_list(uc, OUT_STREAM_ADDR, 3))
    out2_stream = tuple(_read_u32_list(uc, OUT2_STREAM_ADDR, 3))

    return {
        "ret_r0": ret_r0,
        "finished": finished,
        "fault": fault,
        "abi_preserved": abi_preserved,
        "call_log": call_log,
        "out_stream": list(out_stream),
        "out2_stream": list(out2_stream),
    }


def build_scenarios() -> list[ScenarioConfig]:
    scenarios: list[ScenarioConfig] = [
        ScenarioConfig(name="packed_null_early_return", tag=0x40000000, commit=1, packed_null=True),
        ScenarioConfig(name="default_tag_commit_0", tag=0x12345678, commit=0, tail_arg_null=False),
        ScenarioConfig(name="default_tag_commit_1_tail", tag=0x12345678, commit=1, tail_arg_null=False),
    ]

    tags = [
        0x40000000,
        0x40000002,
        0x40000006,
        0x4000000A,
        0x40000012,
        0x40000042,
        0x40000092,
        0x400000A2,
        0x40000112,
        0x40000122,
        0x40000222,
        0x40000422,
        0x00800000,
    ]
    for tag in tags:
        scenarios.append(
            ScenarioConfig(
                name=f"tag_{tag:08x}_commit_0",
                tag=tag,
                commit=0,
                scale_bits=0x40A00000,  # 5.0f
                builder_ret_nonnull=(tag == 0x40000112),
                vtable_walk_mode="sentinel" if tag == 0x40000112 else "null",
                tail_arg_null=(tag != 0x40000112),
            )
        )
        scenarios.append(
            ScenarioConfig(
                name=f"tag_{tag:08x}_commit_1",
                tag=tag,
                commit=1,
                packed_count_28=3 if tag == 0x40000000 else 0,
                lane_count=2 if tag == 0x40000092 else 0,
                tail_arg_null=(tag not in (0x40000112, 0x40000092)),
            )
        )

    # Extra edge cases for 0x40000000, 0x40000092, 0x40000112, and vtable_walk
    scenarios.extend(
        [
            ScenarioConfig(
                name="tag_40000000_commit_1_out_null",
                tag=0x40000000,
                commit=1,
                out_null=True,
                tail_arg_null=False,
            ),
            ScenarioConfig(
                name="tag_40000000_commit_1_zero_field04_zero_flag24",
                tag=0x40000000,
                commit=1,
                field_0c=0,
                field_24=0,
                packed_count_28=4,
            ),
            ScenarioConfig(
                name="tag_40000092_commit_1_record_match",
                tag=0x40000092,
                commit=1,
                lane_count=3,
                packed_count_28=3,
                record_match_index=1,
                tail_arg_null=False,
            ),
            ScenarioConfig(
                name="tag_40000092_commit_1_record_nomatch",
                tag=0x40000092,
                commit=1,
                lane_count=0,
                packed_count_28=2,
                record_match_index=None,
            ),
            ScenarioConfig(
                name="tag_40000112_commit_1_out_null_only_out2",
                tag=0x40000112,
                commit=1,
                out_null=True,
                out2_null=False,
            ),
            ScenarioConfig(
                name="vtable_walk_chain_hits_sentinel_calls_tail",
                tag=0x40000000,
                commit=0,
                builder_ret_nonnull=True,
                vtable_walk_mode="chain_sentinel",
                tail_arg_null=False,
                scale_bits=0xC1200000,  # -10.0f
            ),
            ScenarioConfig(
                name="vtable_walk_chain_hits_null_no_tail",
                tag=0x40000000,
                commit=0,
                builder_ret_nonnull=True,
                vtable_walk_mode="chain_null",
                tail_arg_null=False,
            ),
        ]
    )
    return scenarios


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference()
    candidate, function_sizes = build_cpp_object(SRC_PATH, out_dir, "h18_002aad14_candidate")
    cand_addr = candidate.symbols["h18_002aad14_candidate"]

    cases: list[dict[str, Any]] = []
    all_passed = True
    for cfg in build_scenarios():
        orig = run_simulation(pinned.image, None, ORIG_ADDR, cfg)
        cand = run_simulation(pinned.image, candidate, cand_addr, cfg)
        passed = (
            orig["abi_preserved"]
            and cand["abi_preserved"]
            and orig["ret_r0"] == cand["ret_r0"]
            and orig["call_log"] == cand["call_log"]
            and orig["out_stream"] == cand["out_stream"]
            and orig["out2_stream"] == cand["out2_stream"]
        )
        if not passed:
            all_passed = False
        cases.append(
            {
                "name": cfg.name,
                "tag": f"0x{cfg.tag:08X}",
                "commit": cfg.commit,
                "passed": passed,
                "orig_abi_preserved": orig["abi_preserved"],
                "cand_abi_preserved": cand["abi_preserved"],
                "ret_r0": hex(orig["ret_r0"]),
                "ret_match": orig["ret_r0"] == cand["ret_r0"],
                "calls_match": orig["call_log"] == cand["call_log"],
                "streams_match": (
                    orig["out_stream"] == cand["out_stream"]
                    and orig["out2_stream"] == cand["out2_stream"]
                ),
                "call_count": len(orig["call_log"]),
                "orig_fault": orig["fault"],
                "cand_fault": cand["fault"],
            }
        )

    src_text = SRC_PATH.read_text(encoding="utf-8")
    mutant_specs = [
        (
            "mutant_hardfp_scale_abi_mismatch",
            "                                      u32 scale_bits, void* tail_arg,",
            "                                      f32 scale_bits_f, void* tail_arg,",
            ScenarioConfig(
                name="ctrl_scale_abi",
                tag=0x40000112,
                commit=0,
                scale_bits=0x40A00000,
                tail_arg_null=False,
            ),
        ),
        (
            "mutant_skip_out2_in_40000112",
            "                if (out2 != nullptr) {\n                    func_0012b728(out2, packed, &packet);\n                }",
            "                if (false && out2 != nullptr) {\n                    func_0012b728(out2, packed, &packet);\n                }",
            ScenarioConfig(
                name="ctrl_out2",
                tag=0x40000112,
                commit=1,
            ),
        ),
        (
            "mutant_skip_vtable_walk_sentinel_tail",
            "            if (node == &g_EngineDrawSentinel_44e858 && tail_arg != nullptr) {",
            "            if (false && node == &g_EngineDrawSentinel_44e858 && tail_arg != nullptr) {",
            ScenarioConfig(
                name="ctrl_vtable_tail",
                tag=0x40000000,
                commit=0,
                builder_ret_nonnull=True,
                vtable_walk_mode="chain_sentinel",
                tail_arg_null=False,
            ),
        ),
    ]

    # Note: for mutant_hardfp_scale_abi_mismatch, also replace scale_bits usages inside body
    mutant_dir = out_dir / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    negative_controls: list[dict[str, Any]] = []
    for name, needle, replacement, ctrl_cfg in mutant_specs:
        if src_text.count(needle) != 1:
            raise RuntimeError(f"Mutation anchor not unique: {name}")
        mut_text = src_text.replace(needle, replacement)
        if name == "mutant_hardfp_scale_abi_mismatch":
            mut_text = mut_text.replace(
                "engine_func_0012b7c4(ctx, packed, &packet, call_word,\n                                              scale_bits);",
                "engine_func_0012b7c4(ctx, packed, &packet, call_word,\n                                              static_cast<u32>(scale_bits_f));",
            ).replace(
                "                func_00132904(\n                    desc, nullptr, nullptr,\n                    static_cast<u32>(reinterpret_cast<std::uintptr_t>(result)),\n                    packed, call_word, scale_bits, 0);",
                "                func_00132904(\n                    desc, nullptr, nullptr,\n                    static_cast<u32>(reinterpret_cast<std::uintptr_t>(result)),\n                    packed, call_word, static_cast<u32>(scale_bits_f), 0);",
            )
        mutant_src = mutant_dir / f"{name}.cpp"
        mutant_src.write_text(mut_text, encoding="utf-8")
        mut_cand, _ = build_cpp_object(mutant_src, mutant_dir, name)
        mut_addr = mut_cand.symbols["h18_002aad14_candidate"]

        orig_res = run_simulation(pinned.image, None, ORIG_ADDR, ctrl_cfg)
        mut_res = run_simulation(pinned.image, mut_cand, mut_addr, ctrl_cfg)
        detected = (
            orig_res["ret_r0"] != mut_res["ret_r0"]
            or orig_res["call_log"] != mut_res["call_log"]
            or orig_res["out_stream"] != mut_res["out_stream"]
            or orig_res["out2_stream"] != mut_res["out2_stream"]
            or not mut_res["abi_preserved"]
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
        "target": "engine_func_002aad14",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": function_sizes["h18_002aad14_candidate"],
        "function_sizes": function_sizes,
        "image_sha256": pinned.image_sha256,
        "cases": cases,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for engine_func_002aad14 (0x002AAD14)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/002aad14",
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
        f"H18 engine_func_002aad14: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
