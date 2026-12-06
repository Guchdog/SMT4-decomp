#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0022d5c8 (unite_func_0022d5c8)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang, get_armv6k_flags

SRC = ROOT / "experiments/semantic_equivalence/h18_0022d5c8_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0022d5c8-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0022D5C8
FUNC_END = 0x0022D944
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 892 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
UI_VTABLE_SLOT2_ADDR = INJECT_ADDR + 0xE000
RETURN_ADDR = INJECT_ADDR + 0xF000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000
WORK_ADDR = DATA_ADDR + 0x00000
WORK_SIZE = 0xA5B4
UI_LIST_ADDR = DATA_ADDR + 0x0B000
UI_LIST_SIZE = 0x68
UI_VTABLE_ADDR = DATA_ADDR + 0x0B100
CONFIG_ADDR = DATA_ADDR + 0x0B200
CONFIG_SIZE = 0x20
GAMEDATA_ADDR = DATA_ADDR + 0x10000
GAMEDATA_SIZE = 0x10000
TALK_TABLE_ADDR = DATA_ADDR + 0x20000
TALK_ROW_SIZE = 0x94
GAMEDATA_RECORD_SIZE = 0x604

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

CALLEE_ARITY: dict[int, int] = {
    0x002339E8: 1,          # shop_func_002339e8
    0x002339AC: 1,          # shop_func_002339ac
    0x0022E490: 1,          # unite_func_0022e490
    0x002A8A08: 0,          # camp_func_002a8a08
    0x002CD2CC: 1,          # camp_func_002cd2cc
    0x002B9364: 1,          # Battle_GetTalkEntry
    0x0022E310: 3,          # camp_func_0022e310
    0x0029D100: 5,          # camp_func_0029d100
    0x0022E2EC: 2,          # unite_func_0022e2ec
    0x002338C4: 6,          # unite_func_002338c4
    0x0029ED08: 1,          # camp_func_0029ed08
    0x003AD8C0: 2,          # unite_func_003ad8c0
    0x002A0FAC: 0,          # camp_func_002a0fac
    0x0022E290: 2,          # unite_func_0022e290
    0x0022E244: 1,          # unite_func_0022e244
    0x00233804: 4,          # unite_func_00233804
    0x002C583C: 1,          # AsdSound_GetTableEntry
    UI_VTABLE_SLOT2_ADDR: 2,
}
CALLEE_ADDRS = sorted(CALLEE_ARITY)
CALLEE_SET = set(CALLEE_ADDRS)

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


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

    def sym_name_by_idx(sym_idx: int) -> tuple[str, int, int]:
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
            s_name, s_val, s_shndx = sym_name_by_idx(r_sym)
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


def compile_candidate(extra_defines: list[str] | None = None) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        if not extra_defines:
            res = compile_tu_armv6k(SRC, obj, repo_root=ROOT)
        else:
            clang = find_clang()
            flags = get_armv6k_flags(ROOT, clang) + [f"-D{d}" for d in extra_defines]
            cmd = [str(clang)] + flags + ["-c", str(SRC), "-o", str(obj)]
            res = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"compile failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(
            obj, "h18_0022d5c8_candidate", INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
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
    case: dict[str, Any],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    text_size = max(0x00400000, ((len(image) + 0xFFF) // 0x1000) * 0x1000)
    uc.mem_map(CODE_BASE, text_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(UI_VTABLE_SLOT2_ADDR, BX_LR_BYTES)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Initialize work struct (0xA5B4 bytes)
    uc.mem_write(WORK_ADDR, b"\x00" * WORK_SIZE)
    uc.mem_write(WORK_ADDR + 0x0590, struct.pack("<I", UI_LIST_ADDR))
    uc.mem_write(WORK_ADDR + 0x05A4, struct.pack("<B", case["list_mode"] & 0xFF))
    uc.mem_write(WORK_ADDR + 0x05A5, struct.pack("<B", case.get("sort_mode", 0) & 0xFF))
    uc.mem_write(WORK_ADDR + 0x0094, struct.pack("<b", case.get("init_completion", 0)))
    uc.mem_write(WORK_ADDR + 0x0028, struct.pack("<i", case["result_count"]))
    uc.mem_write(WORK_ADDR + 0x002D, struct.pack("<B", case.get("init_result_field_02d", 0)))
    uc.mem_write(WORK_ADDR + 0x056C, struct.pack("<B", case.get("init_rows_enabled", 0)))

    # Initialize UI list and vtable
    uc.mem_write(UI_LIST_ADDR, b"\x00" * UI_LIST_SIZE)
    uc.mem_write(UI_LIST_ADDR + 0x00, struct.pack("<I", UI_VTABLE_ADDR))
    uc.mem_write(UI_LIST_ADDR + 0x04, struct.pack("<H", case.get("init_ui_flags", 0)))
    uc.mem_write(UI_VTABLE_ADDR + 0x08, struct.pack("<I", UI_VTABLE_SLOT2_ADDR))

    # Initialize global config byte at +0xF
    uc.mem_write(CONFIG_ADDR, b"\x00" * CONFIG_SIZE)
    uc.mem_write(CONFIG_ADDR + 0x0F, struct.pack("<B", case.get("config_selector", 1) & 0xFF))

    # Initialize gamedata roster slots & records
    uc.mem_write(GAMEDATA_ADDR, b"\x00" * GAMEDATA_SIZE)
    roster_slots: list[int] = case.get("roster_slots", [])
    uc.mem_write(GAMEDATA_ADDR + 0x910B, struct.pack("<B", len(roster_slots) & 0xFF))
    for idx, slot in enumerate(roster_slots):
        uc.mem_write(GAMEDATA_ADDR + 0x90F0 + idx, struct.pack("<b", slot))
    for slot, demon_id in case.get("slot_demons", {}).items():
        rec_addr = GAMEDATA_ADDR + 0x90 + slot * GAMEDATA_RECORD_SIZE
        uc.mem_write(rec_addr + 0x46, struct.pack("<H", demon_id & 0xFFFF))

    # Initialize Battle_GetTalkEntry rows
    talk_rows: dict[int, int] = case.get("talk_rows", {})
    for demon_id, flags in talk_rows.items():
        row_addr = TALK_TABLE_ADDR + demon_id * TALK_ROW_SIZE
        uc.mem_write(row_addr + 0x00, struct.pack("<H", demon_id & 0xFFFF))
        uc.mem_write(row_addr + 0x06, struct.pack("<H", flags & 0xFFFF))

    skip_demon_ids = set(case.get("skip_demon_ids", []))
    owned_ids = set(case.get("owned_ids", []))

    for addr in CALLEE_ADDRS:
        if addr != UI_VTABLE_SLOT2_ADDR:
            uc.mem_write(addr, BX_LR_BYTES)

    call_log: list[tuple[str, list[Any]]] = []

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user: Any) -> None:
        if address not in CALLEE_SET:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp_cur = uc_inst.reg_read(A.UC_ARM_REG_SP)

        arity = CALLEE_ARITY[address]
        args: list[Any] = [r0, r1, r2, r3][: min(arity, 4)]
        if arity > 4:
            stack_words = struct.unpack(
                f"<{arity - 4}I", bytes(uc_inst.mem_read(sp_cur, 4 * (arity - 4)))
            )
            args.extend(stack_words)

        tag = "ui_vtable_2" if address == UI_VTABLE_SLOT2_ADDR else f"0x{address:08x}"
        call_log.append((tag, args))

        if address == 0x0022E490:  # unite_func_0022e490(list)
            uc_inst.mem_write(r0 + 0x0000, struct.pack("<h", 0))
            uc_inst.mem_write(r0 + 0xA004, struct.pack("<b", -1))
            uc_inst.mem_write(r0 + 0xA006, struct.pack("<h", 0x500))
        elif address == 0x002A8A08:  # camp_func_002a8a08()
            uc_inst.reg_write(A.UC_ARM_REG_R0, GAMEDATA_ADDR)
        elif address == 0x002CD2CC:  # camp_func_002cd2cc(record)
            rec_demon = struct.unpack("<H", bytes(uc_inst.mem_read(r0 + 0x46, 2)))[0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1 if rec_demon in skip_demon_ids else 0)
        elif address == 0x002B9364:  # Battle_GetTalkEntry(id)
            did = r0 & 0xFFFF
            ptr = (TALK_TABLE_ADDR + did * TALK_ROW_SIZE) if did in talk_rows else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif address == 0x0022E310:  # camp_func_0022e310(entry, id, mode)
            uc_inst.mem_write(r0, b"\x00" * 0x20)
            uc_inst.mem_write(r0 + 0x00, struct.pack("<H", r1 & 0xFFFF))
            uc_inst.mem_write(r0 + 0x02, struct.pack("<B", r2 & 0xFF))
            uc_inst.mem_write(r0 + 0x1C, struct.pack("<I", 0xDEAD0000 | (r1 & 0xFFFF)))
        elif address == 0x0029D100:  # camp_func_0029d100(id, sort_mode, a2, a3, a4)
            val = ((r0 & 0xFFFF) << 16) | ((r1 & 0xFF) << 8) | (r3 & 0xFF)
            uc_inst.reg_write(A.UC_ARM_REG_R0, val)
        elif address == 0x0022E2EC:  # unite_func_0022e2ec(list, entry)
            cnt = struct.unpack("<h", bytes(uc_inst.mem_read(r0, 2)))[0]
            entry_bytes = bytes(uc_inst.mem_read(r1, 0x20))
            uc_inst.mem_write(r0 + 4 + cnt * 0x20, entry_bytes)
            uc_inst.mem_write(r0, struct.pack("<h", cnt + 1))
        elif address == 0x0029ED08:  # camp_func_0029ed08(id)
            did = r0 & 0xFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1 if did in owned_ids else 0)
        elif address == 0x003AD8C0:  # unite_func_003ad8c0(avail, total)
            avail = s32(r0)
            total = s32(r1)
            pct = (avail * 100) // total if total > 0 else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, pct & 0xFFFFFFFF)
        elif address == 0x002A0FAC:  # camp_func_002a0fac()
            uc_inst.reg_write(A.UC_ARM_REG_R0, CONFIG_ADDR)
        elif address == 0x0022E244:  # unite_func_0022e244(list)
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("compendium_completion", 42) & 0xFF)

    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_callee,
        begin=min(CALLEE_ADDRS),
        end=max(CALLEE_ADDRS) + 4,
    )

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=500_000)

    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_REGS, CALLEE_SENTINELS))
    )

    work_bytes = bytes(uc.mem_read(WORK_ADDR, WORK_SIZE))
    ui_list_bytes = bytes(uc.mem_read(UI_LIST_ADDR, UI_LIST_SIZE))
    config_bytes = bytes(uc.mem_read(CONFIG_ADDR, CONFIG_SIZE))

    # Normalize stack-dependent entry pointer in unite_func_0022e2ec / camp_func_0022e310
    # since stack allocation offset of local UnitePickEntry may differ between compiler & code.bin.
    normalized_calls: list[tuple[str, list[Any]]] = []
    for tag, args in call_log:
        norm_args = list(args)
        if tag == "0x0022e310" and len(norm_args) >= 1:
            norm_args[0] = "<stack_entry>"
        elif tag == "0x0022e2ec" and len(norm_args) >= 2:
            norm_args[1] = "<stack_entry>"
        normalized_calls.append((tag, norm_args))

    return {
        "abi_ok": abi_ok,
        "work_sha256": hashlib.sha256(work_bytes).hexdigest(),
        "work_fields": {
            "result_field_02d": work_bytes[0x002D],
            "completion": struct.unpack_from("<b", work_bytes, 0x0094)[0],
            "rows_enabled": work_bytes[0x056C],
            "list_count": struct.unpack_from("<h", work_bytes, 0x05A8)[0],
            "list_capacity": struct.unpack_from("<h", work_bytes, 0xA5AE)[0],
        },
        "ui_list_flags": struct.unpack_from("<H", ui_list_bytes, 0x04)[0],
        "config_selector": config_bytes[0x0F],
        "calls": normalized_calls,
    }


def build_cases() -> list[dict[str, Any]]:
    talk_std = {1: 1, 2: 1, 3: 0, 4: 1, 10: 1}
    return [
        {
            "name": "mode1_roster_mixed_skip_and_neg",
            "list_mode": 1,
            "sort_mode": 2,
            "init_completion": 100,
            "result_count": 6,
            "roster_slots": [0, -1, 1, 2],
            "slot_demons": {0: 1, 1: 2, 2: 4},
            "skip_demon_ids": [2],
            "talk_rows": talk_std,
            "owned_ids": [1, 4],
            "init_ui_flags": 0x0003,
        },
        {
            "name": "mode1_empty_roster_rows_clamped",
            "list_mode": 1,
            "sort_mode": 0,
            "init_completion": 50,
            "result_count": 15,
            "roster_slots": [],
            "slot_demons": {},
            "skip_demon_ids": [],
            "talk_rows": {5: 1, 6: 1},
            "owned_ids": [5],
            "init_ui_flags": 0x1000,
        },
        {
            "name": "mode0_compendium_selector1_sort",
            "list_mode": 0,
            "sort_mode": 3,
            "init_completion": 99,
            "result_count": 4,
            "talk_rows": talk_std,
            "owned_ids": [1, 10],
            "config_selector": 1,
            "compendium_completion": 75,
        },
        {
            "name": "mode0_compendium_selector2_highbit",
            "list_mode": 0,
            "sort_mode": 1,
            "init_completion": 100,
            "result_count": 10,
            "talk_rows": talk_std,
            "owned_ids": [2, 4],
            "config_selector": 0x82,  # 2 | 0x80 -> sort_mode 4 + 1 = 5
            "compendium_completion": 88,
        },
        {
            "name": "mode0_compendium_selector_default_clamped",
            "list_mode": 0,
            "sort_mode": 0,
            "init_completion": -1,
            "result_count": 12,
            "talk_rows": talk_std,
            "owned_ids": [1],
            "config_selector": 0x89,  # invalid -> writes 0x81, sort_mode 6 + 1 = 7
            "compendium_completion": 25,
        },
        {
            "name": "mode0_compendium_empty_list_skips_sort",
            "list_mode": 0,
            "sort_mode": 0,
            "init_completion": 0,
            "result_count": -1,
            "talk_rows": talk_std,
            "owned_ids": [],
            "config_selector": 3,
            "compendium_completion": 0,
        },
    ]


def run_differential(
    image: bytes, cand_code: bytes, cand_rodata: bytes, cases: list[dict[str, Any]]
) -> list[dict[str, Any]]:
    results = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        passed = (
            orig["abi_ok"]
            and cand["abi_ok"]
            and orig["work_sha256"] == cand["work_sha256"]
            and orig["work_fields"] == cand["work_fields"]
            and orig["ui_list_flags"] == cand["ui_list_flags"]
            and orig["config_selector"] == cand["config_selector"]
            and orig["calls"] == cand["calls"]
            and bool(orig["calls"])
            and orig["calls"][-1] == ("0x002c583c", [0])
        )
        results.append(
            {
                "name": case["name"],
                "pass": passed,
                "abi_ok": orig["abi_ok"] and cand["abi_ok"],
                "call_count": len(cand["calls"]),
                "tail_call": cand["calls"][-1][0] if cand["calls"] else None,
                "orig": orig if not passed else None,
                "cand": cand if not passed else None,
            }
        )
    return results


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential.json",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow writing into an existing output directory",
    )
    args = parser.parse_args()

    out_dir: Path = args.output_dir
    if out_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {out_dir}", file=sys.stderr)
        return 2
    out_dir.mkdir(parents=True, exist_ok=True)

    image = BIN.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    cases = build_cases()
    results = run_differential(image, cand_code, cand_rodata, cases)
    failures = [r for r in results if not r["pass"]]

    mutants = {
        "mutant_wrong_list_capacity_detected": False,
        "mutant_skip_high_bit_sort_detected": False,
        "mutant_no_clamp_rows_detected": False,
    }
    mutant_defs = [
        ("MUTANT_WRONG_LIST_CAPACITY", "mutant_wrong_list_capacity_detected"),
        ("MUTANT_SKIP_HIGH_BIT_SORT", "mutant_skip_high_bit_sort_detected"),
        ("MUTANT_NO_CLAMP_ROWS", "mutant_no_clamp_rows_detected"),
    ]
    for define, key in mutant_defs:
        m_code, m_rodata, _ = compile_candidate([define])
        m_res = run_differential(image, m_code, m_rodata, cases)
        mutants[key] = any(not r["pass"] for r in m_res)

    report = {
        "target_address": "0x0022d5c8",
        "original_size_bytes": ORIG_SIZE,
        **meta,
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": mutants,
    }
    (out_dir / "differential.json").write_text(
        json.dumps(report, indent=2), encoding="utf-8"
    )

    if failures or not all(mutants.values()):
        print(
            json.dumps({"failures": len(failures), "negative_controls": mutants}, indent=2),
            file=sys.stderr,
        )
        return 1
    print(
        f"PASS: {len(results)}/{len(results)} cases matched, "
        f"size={meta['candidate_size_bytes']}+{meta['rodata_size_bytes']} B (orig {ORIG_SIZE} B), "
        f"mutants={sum(mutants.values())}/{len(mutants)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
