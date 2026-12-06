#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential validation for Camp_Calc (0x0028ab8c)."""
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

SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_0028ab8c_candidate.cpp"
CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
LEDGER_PATH = ROOT / "config/functions.csv"

ORIG_ADDR = 0x0028AB8C
ORIG_SIZE = 3796
TAIL_CALL_ADDR = 0x002935EC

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

PARTY_PANEL_WORK_PTR_ADDR = 0x0043DCF0
PARTY_PANEL_WORK_SIZE = 0x17F8
WORK_ADDR = WORK_BASE + 0x10000
PARTY_ADDR = WORK_BASE + 0x20000
UI_OBJ_ADDR = WORK_BASE + 0x30000
DEMON_TABLE_BASE = WORK_BASE + 0x40000
ITEM_TABLE_BASE = WORK_BASE + 0x50000
SKILL_TABLE_BASE = WORK_BASE + 0x60000
SLOTS_BASE = WORK_BASE + 0x70000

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
    "g_PartyPanelWork": PARTY_PANEL_WORK_PTR_ADDR,
    "camp_func_002a8a08": 0x002A8A08,
    "camp_func_002c4450": 0x002C4450,
    "script_vm_func_00292e88": 0x00292E88,
    "ui_func_0029eb14": 0x0029EB14,
    "camp_func_002a89e4": 0x002A89E4,
    "camp_func_002eff60": 0x002EFF60,
    "camp_func_001d12b0": 0x001D12B0,
    "script_vm_func_0026cc2c": 0x0026CC2C,
    "camp_func_002e3684": 0x002E3684,
    "script_vm_func_002b8b78": 0x002B8B78,
    "camp_func_002b4854": 0x002B4854,
    "battle_func_002ae3f0": 0x002AE3F0,
    "camp_func_0026ba2c": 0x0026BA2C,
    "script_vm_func_0026c8c0": 0x0026C8C0,
    "ui_func_00293c98": 0x00293C98,
    "script_vm_func_0025452c": 0x0025452C,
    "camp_func_0026d3b0": 0x0026D3B0,
    "script_vm_func_0026c97c": 0x0026C97C,
    "camp_func_0020592c": 0x0020592C,
    "camp_func_0026d64c": 0x0026D64C,
    "engine_func_0029eba8": 0x0029EBA8,
    "camp_func_0029f248": 0x0029F248,
    "func_001a7c38": 0x001A7C38,
    "camp_func_0029eb58": 0x0029EB58,
    "camp_func_0029edfc": 0x0029EDFC,
    "camp_func_002bdac0": 0x002BDAC0,
    "script_vm_func_00293a30": 0x00293A30,
    "script_vm_func_0026cad4": 0x0026CAD4,
    "script_vm_func_002935ec": TAIL_CALL_ADDR,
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
    mode: int
    param1: int
    param2: int
    work_1c: int = 0
    work_42: int = 0
    work_2c: int = 0
    func_1a7c38_ret: int = 0
    ui_44a8_flags: int = 0
    item_skill_id: int = 0
    item_flags_6a: int = 0
    skill_flags_35: int = 0
    skill_bf_28: int = 0
    skill_type_23: int = 0
    skill_flags_38: int = 0
    party_ids: tuple[int, int, int] = (1, 2, -1)
    stock_ids: tuple[int, ...] = tuple(range(1, 17)) + (-1,) * 8
    stock_flags: dict[int, tuple[int, int]] | None = None
    c8c0_reject_targets: tuple[int, ...] = ()
    c97c_reject_targets: tuple[int, ...] = ()
    clear_leader_0x678: bool = False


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
    if row is None or int(row["size"]) != ORIG_SIZE or row["name"] != "Camp_Calc":
        raise ValueError(f"Unexpected ledger row for Camp_Calc: {row}")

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
    obj_path = out_dir / "h18_0028ab8c_candidate.o"
    elf_path = out_dir / "h18_0028ab8c_candidate.elf"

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
        "h18_0028ab8c_candidate",
    ]
    for sym, addr in sorted(TARGET_SYMBOLS.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes)


def _read_u32(uc: unicorn.Uc, addr: int) -> int:
    return struct.unpack_from("<I", uc.mem_read(addr, 4))[0]


def _s32(val: int) -> int:
    return val - 0x100000000 if val >= 0x80000000 else val


def run_simulation(
    image: bytes,
    candidate: LinkedCandidate,
    entry_addr: int,
    cfg: ScenarioConfig,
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

    uc.mem_write(PARTY_PANEL_WORK_PTR_ADDR, struct.pack("<I", WORK_ADDR))
    uc.mem_write(WORK_ADDR, b"\x00" * PARTY_PANEL_WORK_SIZE)

    uc.mem_write(WORK_ADDR + 0x1C, struct.pack("<I", cfg.work_1c))
    uc.mem_write(WORK_ADDR + 0x20, struct.pack("<I", 0x55555555))
    uc.mem_write(WORK_ADDR + 0x2C, struct.pack("<I", cfg.work_2c))
    uc.mem_write(WORK_ADDR + 0x42, bytes([cfg.work_42 & 0xFF]))

    for i in range(4):
        slot_ptr = SLOTS_BASE + i * 0x80
        uc.mem_write(slot_ptr, b"\xAA" * 0x54)
        uc.mem_write(WORK_ADDR + 0x6C8 + i * 4, struct.pack("<I", slot_ptr))

    for i in range(24):
        slot_ptr = SLOTS_BASE + (4 + i) * 0x80
        uc.mem_write(slot_ptr, b"\xBB" * 0x54)
        uc.mem_write(WORK_ADDR + 0x6D8 + i * 4, struct.pack("<I", slot_ptr))
        sid = cfg.stock_ids[i] if i < len(cfg.stock_ids) else -1
        uc.mem_write(WORK_ADDR + 0x738 + i * 8, struct.pack("<i", sid))

    for j in range(3):
        uc.mem_write(PARTY_ADDR + 0x9108 + j, struct.pack("<b", cfg.party_ids[j]))

    stock_flags = cfg.stock_flags or {}
    for did in range(32):
        flags, group = stock_flags.get(did, (0, did % 4))
        d_addr = DEMON_TABLE_BASE + did * 0x80
        uc.mem_write(d_addr + 0x44, struct.pack("<HH", flags, group))

    uc.mem_write(ITEM_TABLE_BASE + 0x62, struct.pack("<H", cfg.item_skill_id))
    uc.mem_write(ITEM_TABLE_BASE + 0x6A, bytes([cfg.item_flags_6a & 0xFF]))

    uc.mem_write(SKILL_TABLE_BASE + 0x23, bytes([cfg.skill_type_23 & 0xFF]))
    uc.mem_write(SKILL_TABLE_BASE + 0x28, struct.pack("<I", (cfg.skill_bf_28 & 0xF) << 5))
    uc.mem_write(SKILL_TABLE_BASE + 0x35, bytes([cfg.skill_flags_35 & 0xFF]))
    uc.mem_write(SKILL_TABLE_BASE + 0x38, struct.pack("<I", cfg.skill_flags_38))

    uc.mem_write(UI_OBJ_ADDR + 0x44A8, struct.pack("<I", cfg.ui_44a8_flags))

    uc.reg_write(A.UC_ARM_REG_R0, cfg.mode & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, cfg.param1 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, cfg.param2 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, INITIAL_SP)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    call_log: list[tuple[Any, ...]] = []
    state: dict[str, Any] = {
        "returned_to_end": False,
        "tail_called": False,
        "tail_args": None,
        "abi_preserved": False,
    }

    def check_abi(is_tail_call: bool) -> bool:
        preserved = [uc.reg_read(reg) for reg in CALLEE_REGS]
        sp = uc.reg_read(A.UC_ARM_REG_SP)
        lr = uc.reg_read(A.UC_ARM_REG_LR)
        if is_tail_call:
            return preserved == CALLEE_SENTINELS and sp == INITIAL_SP and lr == END_ADDR
        return preserved == CALLEE_SENTINELS and sp == INITIAL_SP

    def ret_stub(r0_val: int | None = None) -> None:
        if r0_val is not None:
            uc.reg_write(A.UC_ARM_REG_R0, r0_val & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_PC, uc.reg_read(A.UC_ARM_REG_LR))

    def code_hook(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        if address == END_ADDR:
            state["returned_to_end"] = True
            state["abi_preserved"] = check_abi(is_tail_call=False)
            uc.emu_stop()
            return

        if address == TAIL_CALL_ADDR:
            r0 = uc.reg_read(A.UC_ARM_REG_R0)
            r1 = uc.reg_read(A.UC_ARM_REG_R1)
            state["tail_called"] = True
            state["tail_args"] = (r0, r1)
            state["abi_preserved"] = check_abi(is_tail_call=True)
            call_log.append(("script_vm_func_002935ec", r0, r1))
            uc.emu_stop()
            return

        r0 = uc.reg_read(A.UC_ARM_REG_R0)
        r1 = uc.reg_read(A.UC_ARM_REG_R1)
        r2 = uc.reg_read(A.UC_ARM_REG_R2)
        r3 = uc.reg_read(A.UC_ARM_REG_R3)

        if address == 0x002A8A08:
            call_log.append(("camp_func_002a8a08",))
            ret_stub(PARTY_ADDR)
        elif address == 0x002C4450:
            fill_val = 0 if cfg.clear_leader_0x678 else (r2 & 0xFF)
            uc.mem_write(r0, bytes([fill_val]) * r1)
            call_log.append(("camp_func_002c4450", r0 - WORK_ADDR, r1, _s32(r2)))
            ret_stub()
        elif address == 0x00292E88:
            call_log.append(("script_vm_func_00292e88", r0 - SLOTS_BASE, r1, r2))
            ret_stub()
        elif address == 0x0029EB14:
            call_log.append(("ui_func_0029eb14", r0))
            ret_stub()
        elif address == 0x002A89E4:
            did = _s32(r0)
            call_log.append(("camp_func_002a89e4", did))
            ret_stub(DEMON_TABLE_BASE + (did & 0x1F) * 0x80)
        elif address == 0x002EFF60:
            call_log.append(("camp_func_002eff60", r0))
            ret_stub()
        elif address == 0x001D12B0:
            call_log.append(("camp_func_001d12b0",))
            ret_stub()
        elif address == 0x0026CC2C:
            call_log.append(("script_vm_func_0026cc2c",))
            ret_stub()
        elif address == 0x002E3684:
            call_log.append(("camp_func_002e3684",))
            ret_stub()
        elif address == 0x002B8B78:
            call_log.append(("script_vm_func_002b8b78", r0))
            ret_stub()
        elif address == 0x002B4854:
            call_log.append(("camp_func_002b4854", _s32(r0)))
            ret_stub(ITEM_TABLE_BASE)
        elif address == 0x002AE3F0:
            call_log.append(("battle_func_002ae3f0", r0))
            ret_stub(SKILL_TABLE_BASE)
        elif address == 0x0026BA2C:
            call_log.append(("camp_func_0026ba2c",))
            ret_stub()
        elif address == 0x0026C8C0:
            tgt = _s32(r1)
            res = 1 if tgt in cfg.c8c0_reject_targets else 0
            call_log.append(("script_vm_func_0026c8c0", _s32(r0), tgt, r2, r3, res))
            ret_stub(res)
        elif address == 0x00293C98:
            call_log.append(("ui_func_00293c98",))
            ret_stub(UI_OBJ_ADDR)
        elif address == 0x0025452C:
            call_log.append(("script_vm_func_0025452c", _s32(r0)))
            ret_stub()
        elif address == 0x0026D3B0:
            call_log.append(("camp_func_0026d3b0", r0 - WORK_ADDR, r1))
            ret_stub()
        elif address == 0x0026C97C:
            tgt = _s32(r0)
            res = 1 if tgt in cfg.c97c_reject_targets else 0
            call_log.append(("script_vm_func_0026c97c", tgt, _s32(r1), r2, res))
            ret_stub(res)
        elif address == 0x0020592C:
            call_log.append(("camp_func_0020592c",))
            ret_stub()
        elif address == 0x0026D64C:
            call_log.append(("camp_func_0026d64c", r0 - WORK_ADDR, r1))
            ret_stub()
        elif address == 0x0029EBA8:
            call_log.append(("engine_func_0029eba8", r0 - WORK_ADDR))
            ret_stub(1)
        elif address == 0x0029F248:
            call_log.append(("camp_func_0029f248", r0 - WORK_ADDR))
            ret_stub(2)
        elif address == 0x001A7C38:
            call_log.append(("func_001a7c38", r0, r1, r2, r3))
            ret_stub(cfg.func_1a7c38_ret)
        elif address == 0x0029EB58:
            call_log.append(("camp_func_0029eb58", r0 - WORK_ADDR, r1))
            ret_stub()
        elif address == 0x0029EDFC:
            call_log.append(("camp_func_0029edfc", r0 - WORK_ADDR, r1))
            ret_stub()
        elif address == 0x002BDAC0:
            call_log.append(("camp_func_002bdac0", r0 - WORK_ADDR, r1, r2))
            ret_stub()
        elif address == 0x00293A30:
            call_log.append(("script_vm_func_00293a30", r0 - SLOTS_BASE, r1))
            ret_stub()
        elif address == 0x0026CAD4:
            call_log.append(("script_vm_func_0026cad4",))
            ret_stub()

    uc.hook_add(unicorn.UC_HOOK_CODE, code_hook)
    uc.emu_start(entry_addr, 0, count=200000)

    work_bytes = bytes(uc.mem_read(WORK_ADDR, PARTY_PANEL_WORK_SIZE))
    slots_bytes = bytes(uc.mem_read(SLOTS_BASE, 28 * 0x80))
    return {
        "work_sha256": hashlib.sha256(work_bytes).hexdigest(),
        "work_bytes": work_bytes,
        "slots_bytes": slots_bytes,
        "call_log": call_log,
        "returned_to_end": state["returned_to_end"],
        "tail_called": state["tail_called"],
        "tail_args": state["tail_args"],
        "abi_preserved": state["abi_preserved"],
    }


def build_scenarios() -> list[ScenarioConfig]:
    stock_flags = {
        3: (0x0002, 0),
        4: (0x0004, 1),
        5: (0x0400, 2),
        6: (0x0000, 1),
    }
    return [
        ScenarioConfig("mode_00_normal_ret", mode=0, param1=0, param2=0, work_1c=0),
        ScenarioConfig("mode_01_tail_0x17", mode=1, param1=0, param2=0, work_1c=0x17),
        ScenarioConfig("mode_02_filter_page0", mode=2, param1=0, param2=0, stock_flags=stock_flags),
        ScenarioConfig(
            "mode_03_group_match",
            mode=3,
            param1=1,
            param2=7,
            party_ids=(1, 6, -1),
            stock_ids=(3, 4, 5, 6, 7) + (-1,) * 19,
            stock_flags=stock_flags,
            work_1c=0x17,
        ),
        ScenarioConfig(
            "mode_04_work42_0_page1",
            mode=4,
            param1=0,
            param2=0,
            work_42=0,
            work_2c=1,
            stock_flags=stock_flags,
            clear_leader_0x678=True,
        ),
        ScenarioConfig(
            "mode_04_work42_1",
            mode=4,
            param1=0,
            param2=0,
            work_42=1,
            stock_flags=stock_flags,
            clear_leader_0x678=True,
        ),
        ScenarioConfig(
            "mode_05_skill_flag8",
            mode=5,
            param1=10,
            param2=1,
            skill_flags_35=0x08,
        ),
        ScenarioConfig(
            "mode_06_skill_type7_bf3",
            mode=6,
            param1=0x7C,
            param2=2,
            party_ids=(1, 2, -1),
            skill_bf_28=3,
            skill_type_23=7,
            skill_flags_38=0,
            stock_flags=stock_flags,
        ),
        ScenarioConfig(
            "mode_07_skill_c8c0_page_toggle",
            mode=7,
            param1=20,
            param2=1,
            work_2c=1,
            ui_44a8_flags=0x02000000,
            c8c0_reject_targets=(-1, 1),
            clear_leader_0x678=True,
            stock_ids=(-1,) * 5 + (10, 11) + (-1,) * 17,
        ),
        ScenarioConfig(
            "mode_08_item_with_skill",
            mode=8,
            param1=30,
            param2=1,
            item_skill_id=0x44,
            work_2c=0,
            clear_leader_0x678=True,
            stock_ids=(-1,) * 13 + (12,) + (-1,) * 10,
        ),
        ScenarioConfig(
            "mode_09_item_fallback_flag80",
            mode=9,
            param1=31,
            param2=0,
            item_skill_id=0,
            item_flags_6a=0x80,
            c97c_reject_targets=(-1, 2),
        ),
        ScenarioConfig(
            "mode_09_item_fallback_panel",
            mode=9,
            param1=32,
            param2=0,
            item_skill_id=0,
            item_flags_6a=0x00,
            c97c_reject_targets=(1,),
        ),
        ScenarioConfig("mode_10_clear_b34", mode=10, param1=0, param2=0, work_1c=0x17),
        ScenarioConfig("mode_11_work42_0", mode=11, param1=55, param2=9, work_42=0),
        ScenarioConfig("mode_11_work42_1", mode=11, param1=55, param2=9, work_42=1),
        ScenarioConfig("mode_12_panel_only", mode=12, param1=1, param2=2, func_1a7c38_ret=1),
        ScenarioConfig("mode_13_panel_only", mode=13, param1=3, param2=4),
        ScenarioConfig("mode_14_panel_only", mode=14, param1=5, param2=6),
        ScenarioConfig("mode_15_keeps_bit2", mode=15, param1=0, param2=0, stock_flags=stock_flags),
        ScenarioConfig(
            "mode_16_party_stock_402",
            mode=16,
            param1=0,
            param2=0,
            party_ids=(3, 5, 6),
            stock_flags=stock_flags,
        ),
        ScenarioConfig("mode_17_out_of_range", mode=17, param1=0, param2=0, work_1c=0x17),
        ScenarioConfig("mode_99_out_of_range", mode=99, param1=0, param2=0, work_1c=0),
    ]


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference()
    candidate = build_candidate(out_dir)

    cand_addr = candidate.symbols["h18_0028ab8c_candidate"]
    mut_skip_tail_addr = candidate.symbols["h18_0028ab8c_mutant_skip_tail_call"]
    mut_case15_addr = candidate.symbols["h18_0028ab8c_mutant_wrong_case15_flag"]
    mut_mode11_addr = candidate.symbols["h18_0028ab8c_mutant_wrong_mode11_id"]

    scenarios = build_scenarios()
    case_results: list[dict[str, Any]] = []
    all_cases_passed = True

    for cfg in scenarios:
        orig = run_simulation(pinned.image, candidate, ORIG_ADDR, cfg)
        cand = run_simulation(pinned.image, candidate, cand_addr, cfg)

        work_match = orig["work_bytes"] == cand["work_bytes"] and orig["slots_bytes"] == cand["slots_bytes"]
        calls_match = orig["call_log"] == cand["call_log"]
        expect_tail = cfg.work_1c == 0x17
        tail_match = (
            orig["tail_called"] == expect_tail
            and cand["tail_called"] == expect_tail
            and orig["returned_to_end"] == (not expect_tail)
            and cand["returned_to_end"] == (not expect_tail)
            and orig["tail_args"] == cand["tail_args"]
        )
        abi_match = orig["abi_preserved"] and cand["abi_preserved"]
        passed = work_match and calls_match and tail_match and abi_match
        if not passed:
            all_cases_passed = False

        case_results.append(
            {
                "name": cfg.name,
                "mode": cfg.mode,
                "work_1c": f"0x{cfg.work_1c:02X}",
                "work_sha256": cand["work_sha256"],
                "call_count": len(cand["call_log"]),
                "tail_called": cand["tail_called"],
                "work_match": work_match,
                "calls_match": calls_match,
                "tail_match": tail_match,
                "abi_preserved": abi_match,
                "passed": passed,
            }
        )

    # Compiled mutant negative controls
    cfg_tail = next(c for c in scenarios if c.name == "mode_01_tail_0x17")
    ref_tail = run_simulation(pinned.image, candidate, ORIG_ADDR, cfg_tail)
    mut_tail = run_simulation(pinned.image, candidate, mut_skip_tail_addr, cfg_tail)

    cfg_15 = next(c for c in scenarios if c.name == "mode_15_keeps_bit2")
    ref_15 = run_simulation(pinned.image, candidate, ORIG_ADDR, cfg_15)
    mut_15 = run_simulation(pinned.image, candidate, mut_case15_addr, cfg_15)

    cfg_11 = next(c for c in scenarios if c.name == "mode_11_work42_1")
    ref_11 = run_simulation(pinned.image, candidate, ORIG_ADDR, cfg_11)
    mut_11 = run_simulation(pinned.image, candidate, mut_mode11_addr, cfg_11)

    negative_controls = [
        {
            "name": "mutant_skip_tail_call",
            "detected": (
                mut_tail["tail_called"] != ref_tail["tail_called"]
                or mut_tail["call_log"] != ref_tail["call_log"]
            ),
            "orig_tail_called": ref_tail["tail_called"],
            "mutant_tail_called": mut_tail["tail_called"],
        },
        {
            "name": "mutant_wrong_case15_flag",
            "detected": mut_15["work_bytes"] != ref_15["work_bytes"],
            "orig_work_sha256": ref_15["work_sha256"],
            "mutant_work_sha256": mut_15["work_sha256"],
        },
        {
            "name": "mutant_wrong_mode11_id",
            "detected": mut_11["call_log"] != ref_11["call_log"],
        },
    ]

    overall_passed = all_cases_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "Camp_Calc",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": candidate.function_sizes["h18_0028ab8c_candidate"],
        "function_sizes": candidate.function_sizes,
        "image_sha256": pinned.image_sha256,
        "cases": case_results,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for Camp_Calc (0x0028ab8c)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/0028ab8c",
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
        f"H18 Camp_Calc: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
