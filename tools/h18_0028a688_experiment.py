#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential validation for Camp_Init (0x0028a688)."""
from __future__ import annotations

import argparse
import csv
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import struct
import sys
from typing import Any, Callable

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang

SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_0028a688_candidate.cpp"
CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
LEDGER_PATH = ROOT / "config/functions.csv"

ORIG_ADDR = 0x0028A688
ORIG_SIZE = 1284
CAMP_CALC_ADDR = 0x0028AB8C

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

CAMP_WORK_PTR_ADDR = 0x0043DA90
CAMP_WORK_SIZE = 0x25C4
GLOBAL_493784_ADDR = 0x00493784
GLOBAL_49F91C_ADDR = 0x0049F91C
LAYOUT_402698_ADDR = 0x00402698
LAYOUT_402704_ADDR = 0x00402704
LAYOUT_402734_ADDR = 0x00402734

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
    "g_CampWork": CAMP_WORK_PTR_ADDR,
    "g_camp_state_00493784": GLOBAL_493784_ADDR,
    "g_camp_config_0049f91c": GLOBAL_49F91C_ADDR,
    "g_camp_layout_00402698": LAYOUT_402698_ADDR,
    "g_camp_layout_00402704": LAYOUT_402704_ADDR,
    "g_camp_layout_00402734": LAYOUT_402734_ADDR,
    "engine_func_002c4b84": 0x002C4B84,
    "engine_func_002c4b30": 0x002C4B30,
    "camp_func_003eb280": 0x003EB280,
    "CommonBg_func_00289b4c": 0x00289B4C,
    "engine_func_002c5978": 0x002C5978,
    "camp_func_002c4c00": 0x002C4C00,
    "Camp_SubModeProcess": 0x0032CB08,
    "ui_func_0018b1a4": 0x0018B1A4,
    "ui_func_001a001c": 0x001A001C,
    "camp_func_002976a4": 0x002976A4,
    "ButtonHelp_Init": 0x0028D974,
    "camp_func_002d65fc": 0x002D65FC,
    "camp_func_002c3344": 0x002C3344,
    "camp_func_002c32f8": 0x002C32F8,
    "camp_func_002bdb2c": 0x002BDB2C,
    "camp_func_002bdac0": 0x002BDAC0,
    "camp_func_002bf030": 0x002BF030,
    "camp_func_00298d74": 0x00298D74,
    "camp_func_002c4450": 0x002C4450,
    "camp_func_002a8a08": 0x002A8A08,
    "camp_func_0026a62c": 0x0026A62C,
    "camp_func_00262f6c": 0x00262F6C,
    "camp_func_00262edc": 0x00262EDC,
    "camp_func_002890d0": 0x002890D0,
    "camp_func_0026ace0": 0x0026ACE0,
    "camp_func_0029fae8": 0x0029FAE8,
    "camp_func_002831f0": 0x002831F0,
    "engine_func_0029a03c": 0x0029A03C,
    "PartyPanel_DrawAndCalc": 0x0028BA60,
    "Camp_Calc": CAMP_CALC_ADDR,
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
    if row is None or int(row["size"]) != ORIG_SIZE or row["name"] != "Camp_Init":
        raise ValueError(f"Unexpected ledger row for Camp_Init: {row}")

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


def build_candidate(out_dir: Path) -> LinkedCandidate:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj_path = out_dir / "h18_0028a688_candidate.o"
    elf_path = out_dir / "h18_0028a688_candidate.elf"

    compile_res = compile_tu_armv6k(SRC_PATH, obj_path, ROOT)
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
        "h18_0028a688_candidate",
    ]
    for sym, addr in sorted(TARGET_SYMBOLS.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess_run(link_cmd)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes)


def subprocess_run(cmd: list[str]):
    import subprocess
    return subprocess.run(cmd, capture_output=True, text=True)


def _read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(0)
    if nul >= 0:
        raw = raw[:nul]
    return raw.decode("ascii", errors="replace")


def _read_u32(uc: unicorn.Uc, addr: int) -> int:
    return struct.unpack_from("<I", uc.mem_read(addr, 4))[0]


def _read_s32(uc: unicorn.Uc, addr: int) -> int:
    return struct.unpack_from("<i", uc.mem_read(addr, 4))[0]


def run_simulation(
    image: bytes,
    candidate: LinkedCandidate,
    entry_addr: int,
    preallocated_work: bool,
    pred_262edc: Callable[[int], int],
    pred_2890d0: Callable[[int], int],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(unicorn.arm_const.UC_CPU_ARM_11MPCORE)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(TEXT_BASE, TEXT_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(TEXT_BASE, image)

    uc.mem_map(CAND_BASE, CAND_MAP_SIZE, unicorn.UC_PROT_ALL)
    for vaddr, seg_bytes in candidate.segments:
        uc.mem_write(vaddr, seg_bytes)

    uc.mem_map(WORK_BASE, WORK_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_MAP_SIZE, unicorn.UC_PROT_ALL)

    alloc_addr = WORK_BASE + 0x10000
    warm_addr = WORK_BASE + 0x20000
    if preallocated_work:
        uc.mem_write(warm_addr, b"\xCD" * CAMP_WORK_SIZE)
        uc.mem_write(CAMP_WORK_PTR_ADDR, struct.pack("<I", warm_addr))
    else:
        uc.mem_write(CAMP_WORK_PTR_ADDR, struct.pack("<I", 0))

    # Pre-seed globals with non-zero sentinels to verify clearing.
    uc.mem_write(GLOBAL_493784_ADDR + 0x0A, b"\x77")
    uc.mem_write(GLOBAL_49F91C_ADDR + 0x34, b"\x88")

    uc.reg_write(A.UC_ARM_REG_SP, INITIAL_SP)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    call_log: list[tuple[Any, ...]] = []
    state: dict[str, Any] = {
        "tail_called_camp_calc": False,
        "returned_to_end": False,
        "tail_args": None,
        "abi_preserved": False,
        "next_draw_handle": 0xCAFE0100,
    }

    def current_work_ptr() -> int:
        return _read_u32(uc, CAMP_WORK_PTR_ADDR)

    def ret_stub(r0_val: int | None = None) -> None:
        if r0_val is not None:
            uc.reg_write(A.UC_ARM_REG_R0, r0_val & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_PC, uc.reg_read(A.UC_ARM_REG_LR))

    def code_hook(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        if address == END_ADDR:
            state["returned_to_end"] = True
            uc.emu_stop()
            return

        if address == CAMP_CALC_ADDR:
            r0 = uc.reg_read(A.UC_ARM_REG_R0)
            r1 = uc.reg_read(A.UC_ARM_REG_R1)
            r2 = uc.reg_read(A.UC_ARM_REG_R2)
            sp = uc.reg_read(A.UC_ARM_REG_SP)
            lr = uc.reg_read(A.UC_ARM_REG_LR)
            preserved = [uc.reg_read(reg) for reg in CALLEE_REGS]
            state["tail_called_camp_calc"] = True
            state["tail_args"] = (r0, r1, r2)
            state["abi_preserved"] = (
                preserved == CALLEE_SENTINELS and sp == INITIAL_SP and lr == END_ADDR
            )
            call_log.append(("Camp_Calc", r0, r1, r2))
            uc.emu_stop()
            return

        r0 = uc.reg_read(A.UC_ARM_REG_R0)
        r1 = uc.reg_read(A.UC_ARM_REG_R1)
        r2 = uc.reg_read(A.UC_ARM_REG_R2)
        r3 = uc.reg_read(A.UC_ARM_REG_R3)
        sp = uc.reg_read(A.UC_ARM_REG_SP)

        if address == 0x002C4B84:  # engine_func_002c4b84
            flag = _read_u32(uc, sp)
            call_log.append(("engine_func_002c4b84", r0, r1, r2, r3, flag))
            uc.mem_write(alloc_addr, b"\xAA" * r3)
            ret_stub(alloc_addr)
        elif address == 0x002C4B30:  # engine_func_002c4b30
            call_log.append(("engine_func_002c4b30", r0, r1))
            uc.mem_write(r0, b"\x00" * r1)
            ret_stub()
        elif address == 0x003EB280:
            call_log.append(("camp_func_003eb280", r0))
            ret_stub()
        elif address == 0x00289B4C:
            call_log.append(("CommonBg_func_00289b4c",))
            ret_stub()
        elif address == 0x002C5978:
            name = _read_cstr(uc, r0)
            cb = _read_u32(uc, sp)
            a5 = _read_u32(uc, sp + 4)
            a6 = _read_u32(uc, sp + 8)
            call_log.append(("engine_func_002c5978", name, r1, r2, r3, cb, a5, a6))
            ret_stub(0xCAFE0001)
        elif address == 0x002C4C00:
            name = _read_cstr(uc, r0)
            cb = _read_u32(uc, sp)
            a5 = _read_u32(uc, sp + 4)
            a6 = _read_u32(uc, sp + 8)
            parent = _read_u32(uc, sp + 12)
            handle = state["next_draw_handle"]
            state["next_draw_handle"] += 1
            call_log.append(("camp_func_002c4c00", name, r1, r2, r3, cb, a5, a6, parent))
            ret_stub(handle)
        elif address == 0x002976A4:
            call_log.append(("camp_func_002976a4",))
            ret_stub()
        elif address == 0x0028D974:
            call_log.append(("ButtonHelp_Init",))
            ret_stub()
        elif address == 0x002D65FC:
            call_log.append(("camp_func_002d65fc", r0))
            ret_stub()
        elif address == 0x002C3344:
            call_log.append(("camp_func_002c3344", r0 - current_work_ptr()))
            ret_stub()
        elif address == 0x002C32F8:
            stack_args = tuple(_read_u32(uc, sp + i * 4) for i in range(7))
            call_log.append(("camp_func_002c32f8", r0 - current_work_ptr(), r1, r2, r3, *stack_args))
            ret_stub()
        elif address == 0x002BDB2C:
            wp = current_work_ptr()
            arg4 = _read_u32(uc, sp)
            s0_bits = uc.reg_read(A.UC_ARM_REG_S0)
            call_log.append(("camp_func_002bdb2c", r0 - wp, r1, r2, r3 - wp, arg4, s0_bits))
            ret_stub()
        elif address == 0x002BDAC0:
            call_log.append(("camp_func_002bdac0", r0 - current_work_ptr(), r1, r2))
            ret_stub()
        elif address == 0x002BF030:
            call_log.append(("camp_func_002bf030", r0 - current_work_ptr(), r1))
            ret_stub()
        elif address == 0x00298D74:
            call_log.append(("camp_func_00298d74",))
            ret_stub()
        elif address == 0x002C4450:
            a2 = _read_s32(uc, sp) if False else (r2 if r2 < 0x80000000 else r2 - 0x100000000)
            call_log.append(("camp_func_002c4450", r0 - current_work_ptr(), r1, a2))
            ret_stub()
        elif address == 0x002A8A08:
            call_log.append(("camp_func_002a8a08",))
            ret_stub(0x20040000)
        elif address == 0x0026A62C:
            call_log.append(("camp_func_0026a62c", r0))
            ret_stub()
        elif address == 0x00262F6C:
            call_log.append(("camp_func_00262f6c",))
            ret_stub()
        elif address == 0x00262EDC:
            res = pred_262edc(r0 & 0xFFFF)
            call_log.append(("camp_func_00262edc", r0 & 0xFFFF, res))
            ret_stub(res)
        elif address == 0x002890D0:
            res = pred_2890d0(r0)
            call_log.append(("camp_func_002890d0", r0, res))
            ret_stub(res)
        elif address == 0x0026ACE0:
            call_log.append(("camp_func_0026ace0",))
            ret_stub(0x12345678)
        elif address == 0x0029FAE8:
            a4 = _read_u32(uc, sp)
            a5 = _read_u32(uc, sp + 4)
            call_log.append(("camp_func_0029fae8", r0 - current_work_ptr(), r1, r2, r3, a4, a5))
            ret_stub()
        elif address == 0x002831F0:
            call_log.append(("camp_func_002831f0", r0))
            ret_stub()
        elif address == 0x0029A03C:
            call_log.append(("engine_func_0029a03c", r0))
            ret_stub()
        elif address == 0x0028BA60:
            call_log.append(("PartyPanel_DrawAndCalc", r0))
            ret_stub()

    uc.hook_add(unicorn.UC_HOOK_CODE, code_hook)
    uc.emu_start(entry_addr, 0, count=200000)

    work_ptr = current_work_ptr()
    work_bytes = bytes(uc.mem_read(work_ptr, CAMP_WORK_SIZE)) if work_ptr else b""
    return {
        "work_ptr": work_ptr,
        "work_sha256": hashlib.sha256(work_bytes).hexdigest(),
        "work_bytes": work_bytes,
        "global_493784_0a": uc.mem_read(GLOBAL_493784_ADDR + 0x0A, 1)[0],
        "global_49f91c_34": uc.mem_read(GLOBAL_49F91C_ADDR + 0x34, 1)[0],
        "call_log": call_log,
        "tail_called_camp_calc": state["tail_called_camp_calc"],
        "tail_args": state["tail_args"],
        "abi_preserved": state["abi_preserved"],
    }


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference()
    candidate = build_candidate(out_dir)

    cand_addr = candidate.symbols["h18_0028a688_candidate"]
    mut_tail_addr = candidate.symbols["h18_0028a688_mutant_wrong_tail_args"]
    mut_zero_addr = candidate.symbols["h18_0028a688_mutant_skip_zeroing"]
    mut_flag_addr = candidate.symbols["h18_0028a688_mutant_wrong_flag_byte"]

    scenarios = [
        (
            "cold_alloc_even_ids",
            False,
            lambda x: 1 if (x % 2 == 0) else 0,
            lambda x: 1 if (x % 3 != 0) else 0,
        ),
        (
            "warm_prealloc_all_ids",
            True,
            lambda _x: 1,
            lambda _x: 1,
        ),
        (
            "warm_prealloc_no_ids",
            True,
            lambda x: 1 if (x % 2 == 0) else 0,
            lambda _x: 0,
        ),
    ]

    case_results: list[dict[str, Any]] = []
    all_cases_passed = True
    for name, prealloc, p1, p2 in scenarios:
        orig = run_simulation(pinned.image, candidate, ORIG_ADDR, prealloc, p1, p2)
        cand = run_simulation(pinned.image, candidate, cand_addr, prealloc, p1, p2)

        work_match = (
            orig["work_ptr"] == cand["work_ptr"]
            and orig["work_bytes"] == cand["work_bytes"]
            and orig["global_493784_0a"] == cand["global_493784_0a"] == 0
            and orig["global_49f91c_34"] == cand["global_49f91c_34"] == 0
        )
        calls_match = orig["call_log"] == cand["call_log"]
        tail_match = (
            orig["tail_called_camp_calc"]
            and cand["tail_called_camp_calc"]
            and orig["tail_args"] == (1, 0, 0xFFFFFFFF)
            and cand["tail_args"] == (1, 0, 0xFFFFFFFF)
        )
        abi_match = orig["abi_preserved"] and cand["abi_preserved"]
        passed = work_match and calls_match and tail_match and abi_match
        if not passed:
            all_cases_passed = False

        case_results.append(
            {
                "name": name,
                "preallocated_work": prealloc,
                "work_ptr": f"0x{cand['work_ptr']:08X}",
                "work_sha256": cand["work_sha256"],
                "call_count": len(cand["call_log"]),
                "work_match": work_match,
                "calls_match": calls_match,
                "tail_match": tail_match,
                "abi_preserved": abi_match,
                "passed": passed,
            }
        )

    # Compiled mutant negative controls against cold_alloc_even_ids.
    ref_orig = run_simulation(
        pinned.image,
        candidate,
        ORIG_ADDR,
        False,
        lambda x: 1 if (x % 2 == 0) else 0,
        lambda x: 1 if (x % 3 != 0) else 0,
    )
    ref_warm = run_simulation(
        pinned.image,
        candidate,
        ORIG_ADDR,
        True,
        lambda _x: 1,
        lambda _x: 1,
    )

    mut_tail = run_simulation(
        pinned.image,
        candidate,
        mut_tail_addr,
        False,
        lambda x: 1 if (x % 2 == 0) else 0,
        lambda x: 1 if (x % 3 != 0) else 0,
    )
    mut_zero = run_simulation(
        pinned.image,
        candidate,
        mut_zero_addr,
        True,
        lambda _x: 1,
        lambda _x: 1,
    )
    mut_flag = run_simulation(
        pinned.image,
        candidate,
        mut_flag_addr,
        False,
        lambda x: 1 if (x % 2 == 0) else 0,
        lambda x: 1 if (x % 3 != 0) else 0,
    )

    negative_controls = [
        {
            "name": "mutant_wrong_tail_args",
            "detected": mut_tail["tail_args"] != ref_orig["tail_args"],
            "orig_tail_args": list(ref_orig["tail_args"] or ()),
            "mutant_tail_args": list(mut_tail["tail_args"] or ()),
        },
        {
            "name": "mutant_skip_zeroing",
            "detected": (
                mut_zero["work_bytes"] != ref_warm["work_bytes"]
                or mut_zero["call_log"] != ref_warm["call_log"]
            ),
            "orig_work_sha256": ref_warm["work_sha256"],
            "mutant_work_sha256": mut_zero["work_sha256"],
        },
        {
            "name": "mutant_wrong_flag_byte",
            "detected": mut_flag["work_bytes"] != ref_orig["work_bytes"],
            "orig_ad": ref_orig["work_bytes"][0xAD],
            "mutant_ad": mut_flag["work_bytes"][0xAD],
        },
    ]

    overall_passed = all_cases_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "Camp_Init",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": candidate.function_sizes["h18_0028a688_candidate"],
        "function_sizes": candidate.function_sizes,
        "image_sha256": pinned.image_sha256,
        "cases": case_results,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for Camp_Init (0x0028a688)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/0028a688",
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
        f"H18 Camp_Init: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
