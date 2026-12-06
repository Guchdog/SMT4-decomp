#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for Unite_DrawAndCalc (0x001DE238)."""
from __future__ import annotations

import argparse
import hashlib
import json
import shutil
import struct
import sys
from pathlib import Path

import capstone
import unicorn
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.semantic_experiment import arm_branch

FUNC = 0x001DE238
FUNC_END = 0x001DF5D4
FUNC_SIZE = FUNC_END - FUNC  # 5020 bytes
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
ENTRY_BYTES = bytes.fromhex("f04f2de9acd04de20040a0e1950c80e2")

TEXT = 0x00100000
TEXT_SIZE = 0x00400000
INJECT = 0x01000000
INJECT_SIZE = 0x00010000
RETURN_ADDR = INJECT + 0x8000

DATA = 0x02000000
DATA_SIZE = 0x00040000
STACK = 0x08000000
STACK_SIZE = 0x00004000
SP_INIT = STACK + 0x2000

# Fixed memory regions inside DATA
WORK_ADDR = DATA + 0x00000
CALC_ADDR = DATA + 0x0A000
CFG_ADDR = DATA + 0x0A400
PARTY_TABLE_ADDR = DATA + 0x0A600
DEMON_BASE = DATA + 0x14000
STOCK_BASE = DATA + 0x15000
TALK_BASE = DATA + 0x16000
PLAYER_ADDR = DATA + 0x16400
UI_BASE = DATA + 0x17000
HEAP_BASE = DATA + 0x28000

GLOBAL_WORK_PTR = 0x0043DD68
ELEM_TABLE_ADDR = 0x0040333C

# Callee addresses
SLEEP_FN = 0x002BB490
MEM_ZERO_FN = 0x002C4B30
MEM_ALLOC_FN = 0x002C54F0
MEM_FREE_FN = 0x002C4360
QSORT_FN = 0x002B7F0A

GET_CFG_FN = 0x002A0FAC
GET_PARTY_COUNT_FN = 0x002A8A1C
GET_PARTY_TABLE_FN = 0x002A8A08
GET_DEMON_FN = 0x002A89E4
HAS_FLAG_FN = 0x0029EE4C
GET_PLAYER_MAX_LV_FN = 0x0029E080
IS_VALID_COMP_FN = 0x0029ED08
GET_STOCK_DEMON_FN = 0x002B0824
GET_COMP_STATS_FN = 0x002883BC
GET_TALK_ENTRY_FN = 0x002B9364
GET_PLAYER_DATA_FN = 0x002B66EC
GET_UI_BASE_FN = 0x002C0B94
SCRIPT_NOTIFY_FN = 0x002899C4

CALC_RESET_FN = 0x003C9180
CALC_SET_SLOT0_FN = 0x003C8FC8
CALC_SET_SLOT1_FN = 0x003C9314
CALC_SET_RACE_FN = 0x003C91DC
CALC_SET_U16A_FN = 0x003C8DE0
CALC_SET_ELEM_FN = 0x003C996C
CALC_SET_FLAGE_FN = 0x003C9328
CALC_SET_SKILL_FN = 0x003C91F0
CALC_QUERY_FN = 0x003C97B8
CALC_PREP_FN = 0x00269E28
CALC_SET_SLOT_FN = 0x002629A8
CALC_EVAL_FN = 0x002626FC

PANEL_UPDATE_FN = 0x0029FAE8
SET_SELECTED_DEMON_FN = 0x0029E19C
REFRESH_UI_FN = 0x0029D924

ALL_CALLEES = {
    SLEEP_FN, MEM_ZERO_FN, MEM_ALLOC_FN, MEM_FREE_FN, QSORT_FN,
    GET_CFG_FN, GET_PARTY_COUNT_FN, GET_PARTY_TABLE_FN, GET_DEMON_FN,
    HAS_FLAG_FN, GET_PLAYER_MAX_LV_FN, IS_VALID_COMP_FN, GET_STOCK_DEMON_FN,
    GET_COMP_STATS_FN, GET_TALK_ENTRY_FN, GET_PLAYER_DATA_FN, GET_UI_BASE_FN,
    SCRIPT_NOTIFY_FN, CALC_RESET_FN, CALC_SET_SLOT0_FN, CALC_SET_SLOT1_FN,
    CALC_SET_RACE_FN, CALC_SET_U16A_FN, CALC_SET_ELEM_FN, CALC_SET_FLAGE_FN,
    CALC_SET_SKILL_FN, CALC_QUERY_FN, CALC_PREP_FN, CALC_SET_SLOT_FN,
    CALC_EVAL_FN, PANEL_UPDATE_FN, SET_SELECTED_DEMON_FN, REFRESH_UI_FN,
}


def validate_candidate(code: bytes) -> None:
    cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    cs.detail = True
    instructions = []
    for ins in cs.disasm(code, INJECT):
        if ins.address != INJECT + sum(item.size for item in instructions):
            break
        instructions.append(ins)
    if not instructions:
        raise ValueError("candidate has no executable instructions")
    has_ret = any(
        (ins.mnemonic == "pop" and "pc" in ins.op_str)
        or (ins.mnemonic == "bx" and ins.op_str == "lr")
        for ins in instructions
    )
    if not has_ret:
        raise ValueError("candidate lacks a return instruction")


def compile_candidate(out: Path, source: Path | None = None, name: str = "candidate"):
    source = source or ROOT / "experiments/semantic_equivalence/h18_001de238_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    symbols = extract_elf_functions_detailed(obj)
    item = symbols.get("h18_001de238_candidate")
    if item is None:
        raise ValueError("candidate symbol h18_001de238_candidate missing")
    code, relocs = item
    if relocs:
        raise ValueError(f"unresolved candidate relocations: {relocs}")
    validate_candidate(code)
    return code, {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def make_case_data(
    *,
    exit_flag: int = 0,
    mode: int = 5,
    search_pending: int = 1,
    throttle_cnt: int = 0x1E,
    filter_13: int = 0,
    filter_00: int = -1,
    filter_02: int = -1,
    filter_08: int = 0,
    filter_0a: int = 0,
    filter_0c: int = 0,
    filter_0e: int = -1,
    filter_14: int = 1,
    filter_15: int = 0,
    filter_16: int = 0,
    filter_17: int = 0,
    sort_11: int = 1,
    sort_12: int = 2,
    work_420: int = 0,
    party_count: int = 3,
    sleep_exit_after: int = 1,
    player_max_lv: int = 30,
    work_lv: int = 25,
    player_talk_lv: int = 20,
    talk_levels: tuple[int, ...] = (15, 25, 30, 12, 22, 28),
    stock_ids: tuple[int, ...] = (1,),
    query_ids: tuple[int, ...] = (1, 2, 3),
) -> dict:
    data = bytearray(DATA_SIZE)

    # UniteWork fields
    struct.pack_into("<I", data, WORK_ADDR - DATA + 0x000, CALC_ADDR)
    struct.pack_into("<I", data, WORK_ADDR - DATA + 0x400, mode)
    data[WORK_ADDR - DATA + 0x420] = work_420 & 0xFF
    struct.pack_into("<I", data, WORK_ADDR - DATA + 0x5BC, throttle_cnt)
    data[WORK_ADDR - DATA + 0x9450] = search_pending & 0xFF
    struct.pack_into("<i", data, WORK_ADDR - DATA + 0x9464, work_lv)
    data[WORK_ADDR - DATA + 0x95E0] = exit_flag & 0xFF

    # Cfg (+0x11, +0x12 sort bytes; +0x1C filter)
    data[CFG_ADDR - DATA + 0x11] = sort_11 & 0xFF
    data[CFG_ADDR - DATA + 0x12] = sort_12 & 0xFF
    flt = CFG_ADDR - DATA + 0x1C
    struct.pack_into("<hh", data, flt + 0x00, filter_00, filter_02)
    struct.pack_into("<hHHh", data, flt + 0x08, filter_08, filter_0a, filter_0c, filter_0e)
    data[flt + 0x13] = filter_13 & 0xFF
    data[flt + 0x14] = filter_14 & 0xFF
    data[flt + 0x15] = filter_15 & 0xFF
    data[flt + 0x16] = filter_16 & 0xFF
    data[flt + 0x17] = filter_17 & 0xFF

    # Party table slots at +0x90F0
    for i in range(party_count):
        data[PARTY_TABLE_ADDR - DATA + 0x90F0 + i] = i

    # Party/slot demon structs (0x80 bytes each)
    for i in range(8):
        off = DEMON_BASE - DATA + i * 0x80
        struct.pack_into("<I", data, off + 0x00, 0)  # flags
        struct.pack_into("<H", data, off + 0x46, 10 + i)  # demon id

    # Stock demons for compendium ids
    for sid in stock_ids:
        off = STOCK_BASE - DATA + sid * 0x80
        struct.pack_into("<I", data, off + 0x00, 0)
        struct.pack_into("<H", data, off + 0x46, sid)

    # Talk entries (0x10 bytes each)
    for tid, tlv in enumerate(talk_levels):
        off = TALK_BASE - DATA + tid * 0x10
        data[off + 3] = tlv & 0xFF

    # Player data
    data[PLAYER_ADDR - DATA + 0x76] = player_talk_lv & 0xFF

    # UI compendium entries (UI_BASE + 0xC170 + id * 0x34)
    for did in range(16):
        off = UI_BASE - DATA + 0xC170 + did * 0x34
        struct.pack_into("<H", data, off + 0x00, 10 + did)  # level

    return {
        "data": bytes(data),
        "party_count": party_count,
        "sleep_exit_after": sleep_exit_after,
        "player_max_lv": player_max_lv,
        "stock_ids": set(stock_ids),
        "query_ids": list(query_ids),
    }


class Harness:
    def __init__(self, image: bytes, code: bytes | None, case: dict):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        # Enable CP10/CP11 VFP for vldmia/vstmia in original code.bin
        self.uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0xF << 20)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        self.uc.mem_write(DATA, case["data"])
        self.uc.mem_write(GLOBAL_WORK_PTR, struct.pack("<I", WORK_ADDR))
        self.uc.mem_write(ELEM_TABLE_ADDR, struct.pack("<IIII", 0x11, 0x22, 0x33, 0x44))

        if code is not None:
            self.uc.mem_write(INJECT, code)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.heap_ptr = HEAP_BASE
        self.sleep_count = 0
        self.log: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        # Seed callee-saved registers with sentinel values for ABI check
        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, WORK_ADDR)
        for i in range(4, 12):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), 0xA0000000 + i)
        self.uc.reg_write(arm.UC_ARM_REG_SP, SP_INIT)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN_ADDR)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._invalid)

    def _invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _r(self, idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{idx}")) & 0xFFFFFFFF

    def _s32(self, val: int) -> int:
        return val - 0x100000000 if val & 0x80000000 else val

    def _code(self, uc, address, size, _):
        if address == RETURN_ADDR:
            self.stopped = True
            uc.emu_stop()
            return
        if address not in ALL_CALLEES:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        sp = uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF
        lr = uc.reg_read(arm.UC_ARM_REG_LR) & 0xFFFFFFFF
        thumb = (uc.reg_read(arm.UC_ARM_REG_CPSR) >> 5) & 1

        res: int | None = None
        entry: dict = {"fn": hex(address), "thumb": thumb}

        if address == SLEEP_FN:
            self.sleep_count += 1
            entry["args"] = [r0, r1]
            if self.sleep_count >= self.case["sleep_exit_after"]:
                uc.mem_write(WORK_ADDR + 0x95E0, b"\x01")
        elif address == MEM_ZERO_FN:
            entry["args"] = [r0, r1]
            uc.mem_write(r0, b"\x00" * r1)
        elif address == MEM_ALLOC_FN:
            alloc_sz = max(4, (r3 + 7) & ~7)
            ptr = self.heap_ptr
            self.heap_ptr += alloc_sz
            entry["args"] = [r3]
            res = ptr
        elif address == MEM_FREE_FN:
            entry["args"] = [r0]
        elif address == QSORT_FN:
            entry["args"] = [r0, r1, r2, r3]
            if r1 > 1:
                raw = bytes(uc.mem_read(r0, r1 * r2))
                elems = [raw[i * r2 : (i + 1) * r2] for i in range(r1)]
                reverse = r3 in (0x002DCF34, 0x002E4ABC, 0x002C6E04, 0x002F2878, 0x002DCEAC)
                elems.sort(reverse=reverse)
                uc.mem_write(r0, b"".join(elems))
        elif address == GET_CFG_FN:
            res = CFG_ADDR
        elif address == GET_PARTY_COUNT_FN:
            res = self.case["party_count"]
        elif address == GET_PARTY_TABLE_FN:
            res = PARTY_TABLE_ADDR
        elif address == GET_DEMON_FN:
            slot = self._s32(r0)
            entry["args"] = [slot]
            res = (DEMON_BASE + slot * 0x80) if 0 <= slot < 8 else 0
        elif address == HAS_FLAG_FN:
            flags = struct.unpack("<I", bytes(uc.mem_read(r0, 4)))[0]
            res = 1 if (flags & r1) else 0
            entry["args"] = [r0, r1]
        elif address == GET_PLAYER_MAX_LV_FN:
            res = self.case["player_max_lv"]
        elif address == IS_VALID_COMP_FN:
            res = 1 if r0 < 4 else 0
            entry["args"] = [r0]
        elif address == GET_STOCK_DEMON_FN:
            res = (STOCK_BASE + r0 * 0x80) if r0 in self.case["stock_ids"] else 0
            entry["args"] = [r0]
        elif address == GET_COMP_STATS_FN:
            struct.pack_into("<H", mem := bytearray(0x34), 0, 10 + r0)
            uc.mem_write(r1, bytes(mem))
            entry["args"] = [r0]
        elif address == GET_TALK_ENTRY_FN:
            res = TALK_BASE + (r0 % 6) * 0x10
            entry["args"] = [r0]
        elif address == GET_PLAYER_DATA_FN:
            res = PLAYER_ADDR
        elif address == GET_UI_BASE_FN:
            res = UI_BASE
        elif address == SCRIPT_NOTIFY_FN:
            entry["args"] = [r0, r1, r2]
        elif address in (CALC_RESET_FN, CALC_PREP_FN):
            entry["args"] = [r0]
        elif address in (CALC_SET_SLOT0_FN, CALC_SET_SLOT1_FN):
            entry["args"] = [r0, r1, self._s32(r2), self._s32(r3)]
        elif address in (CALC_SET_RACE_FN, CALC_SET_U16A_FN, CALC_SET_ELEM_FN):
            entry["args"] = [r0, r1, r2]
        elif address == CALC_SET_FLAGE_FN:
            val = struct.unpack("<H", bytes(uc.mem_read(r2, 2)))[0] if r2 else None
            entry["args"] = [r0, r1, val]
        elif address == CALC_SET_SKILL_FN:
            val = struct.unpack("<H", bytes(uc.mem_read(r3, 2)))[0] if r3 else None
            entry["args"] = [r0, r1, r2, val]
        elif address == CALC_QUERY_FN:
            qids = self.case["query_ids"]
            for idx, qid in enumerate(qids):
                uc.mem_write(r1 + idx * 2, struct.pack("<H", qid))
            res = len(qids)
            entry["args"] = [r0, res]
        elif address == CALC_SET_SLOT_FN:
            entry["args"] = [r0, r1]
        elif address == CALC_EVAL_FN:
            rid = (r1 + r2 + 1) & 0x7FFF
            hi = struct.unpack("<I", bytes(uc.mem_read(r3 + 4, 4)))[0]
            hi = (hi & 0x3) | (rid << 2)
            uc.mem_write(r3 + 4, struct.pack("<I", hi))
            res = 1
            entry["args"] = [r0, r1, r2, rid]
        elif address == PANEL_UPDATE_FN:
            s0, s1 = struct.unpack("<II", bytes(uc.mem_read(sp, 8)))
            entry["args"] = [r0, r1, r2, r3, s0, s1]
        elif address == SET_SELECTED_DEMON_FN:
            entry["args"] = [self._s32(r0), r1]
        elif address == REFRESH_UI_FN:
            entry["args"] = [r0]

        self.log.append(entry)
        if res is not None:
            uc.reg_write(arm.UC_ARM_REG_R0, res & 0xFFFFFFFF)
        cpsr = uc.reg_read(arm.UC_ARM_REG_CPSR)
        if lr & 1:
            uc.reg_write(arm.UC_ARM_REG_CPSR, cpsr | (1 << 5))
        else:
            uc.reg_write(arm.UC_ARM_REG_CPSR, cpsr & ~(1 << 5))
        uc.reg_write(arm.UC_ARM_REG_PC, lr & ~1)

    def run(self) -> dict:
        try:
            self.uc.emu_start(FUNC, 0, count=200000)
        except unicorn.UcError as err:
            self.fault = {"error": str(err)}
        state = {f"r{i}": self._r(i) for i in range(4, 12)}
        state["sp"] = self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF
        state["pc"] = self.uc.reg_read(arm.UC_ARM_REG_PC) & 0xFFFFFFFF
        return {
            "state": state,
            "log": self.log,
            "fault": self.fault,
            "stopped": self.stopped,
            "work": bytes(self.uc.mem_read(WORK_ADDR, 0x9600)),
            "calc": bytes(self.uc.mem_read(CALC_ADDR, 0x200)),
        }


def compare_runs(old: dict, new: dict) -> str | None:
    if old["fault"] or new["fault"]:
        return f"fault old={old['fault']} new={new['fault']}"
    if not old["stopped"] or not new["stopped"]:
        return "expected return not reached"
    if old["state"] != new["state"]:
        return "ABI/callee-saved register mismatch"
    if old["log"] != new["log"]:
        return f"callee log mismatch (old={len(old['log'])}, new={len(new['log'])})"
    if old["work"] != new["work"]:
        return "UniteWork memory mismatch"
    if old["calc"] != new["calc"]:
        return "Calc object memory mismatch"
    return None


def build_cases() -> list[tuple[str, dict]]:
    return [
        ("immediate_exit", make_case_data(exit_flag=1)),
        ("sleep_then_exit_inactive_mode", make_case_data(mode=1, search_pending=1, sleep_exit_after=2)),
        ("sleep_then_exit_pending_zero", make_case_data(mode=5, search_pending=0, sleep_exit_after=2)),
        ("active_mode5_branch_a_sort1_asc", make_case_data(
            mode=5, filter_13=0, filter_00=0, filter_02=1, filter_08=2,
            filter_0a=3, filter_0c=4, filter_0e=5, filter_14=1, filter_15=1,
            filter_16=1, filter_17=0, sort_11=1, party_count=3, sleep_exit_after=1,
        )),
        ("active_mode2_branch_a_talk_top3", make_case_data(
            mode=2, filter_13=0, party_count=4, player_talk_lv=20,
            talk_levels=(15, 25, 30, 12, 22, 28), sleep_exit_after=1,
        )),
        ("active_mode5_branch_b_fixed_slot0", make_case_data(
            mode=5, filter_13=1, filter_00=0, filter_17=1, sort_11=0x82,
            stock_ids=(1,), sleep_exit_after=1,
        )),
        ("active_mode6_branch_c_compendium_sort31", make_case_data(
            mode=6, filter_13=1, filter_00=-1, filter_17=0, sort_11=0x31,
            query_ids=(1, 2, 3), stock_ids=(1,), sleep_exit_after=1,
        )),
    ]


def run(image_path: Path, output: Path, seed: int = 7, overwrite: bool = False) -> dict:
    if output.exists() and not overwrite:
        raise FileExistsError(f"Output directory already exists (use --overwrite): {output}")
    output.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    if hashlib.sha256(image).hexdigest() != REFERENCE_SHA256:
        raise ValueError("pinned code.bin SHA-256 mismatch")
    off = FUNC - TEXT
    if image[off : off + len(ENTRY_BYTES)] != ENTRY_BYTES:
        raise ValueError("original entry bytes mismatch at 0x001DE238")

    code, compile_info = compile_candidate(output)
    cases = build_cases()
    outcomes = []
    for label, case in cases:
        old = Harness(image, None, case).run()
        new = Harness(image, code, case).run()
        reason = compare_runs(old, new)
        outcomes.append({
            "label": label,
            "passed": reason is None,
            "reason": reason,
            "callee_calls": len(new["log"]),
            "abi_preserved": old["state"] == new["state"],
        })

    # Compiled mutant negative controls
    source_path = ROOT / "experiments/semantic_equivalence/h18_001de238_candidate.cpp"
    source_text = source_path.read_text(encoding="utf-8")
    mutants = [
        (
            "mutant_wrong_mode5_status",
            "? 0xCu\n                    : 2u;",
            "? 0xCu\n                    : 3u;",
            "active_mode5_branch_a_sort1_asc",
        ),
        (
            "mutant_wrong_qsort_comparator",
            "qsort_fn(work + 0x1390, res_cnt, 8u, 0x002D0498u);",
            "qsort_fn(work + 0x1390, res_cnt, 8u, 0x002DCF34u);",
            "active_mode5_branch_a_sort1_asc",
        ),
        (
            "mutant_wrong_branch_a_flag",
            "if (has_flag(d1, 0xAu) != 0 || has_flag(d2, 0xAu) != 0 ||",
            "if (has_flag(d1, 0x8u) != 0 || has_flag(d2, 0x8u) != 0 ||",
            "active_mode5_branch_a_sort1_asc",
        ),
    ]
    case_map = dict(cases)
    negative_controls = []
    for name, old_s, new_s, target_label in mutants:
        if source_text.count(old_s) != 1:
            raise ValueError(f"mutant anchor not unique: {name}")
        msrc = output / f"{name}.cpp"
        msrc.write_text(source_text.replace(old_s, new_s), encoding="utf-8")
        mcode, _ = compile_candidate(output, msrc, name)
        fx = case_map[target_label]
        old = Harness(image, None, fx).run()
        bad = Harness(image, mcode, fx).run()
        reason = compare_runs(old, bad)
        negative_controls.append({
            "name": name,
            "target_case": target_label,
            "detected": reason is not None,
            "reason": reason,
        })

    passed = all(x["passed"] for x in outcomes) and all(x["detected"] for x in negative_controls)
    report = {
        "schema": 1,
        "address": hex(FUNC),
        "original_size": FUNC_SIZE,
        "seed": seed,
        "passed": passed,
        "reference_sha256": REFERENCE_SHA256,
        **compile_info,
        "cases": outcomes,
        "negative_controls": negative_controls,
        "first_failure": next((x for x in outcomes if not x["passed"]), None),
    }
    (output / "report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, required=True)
    parser.add_argument("--overwrite", action="store_true")
    parser.add_argument("--seed", type=int, default=7)
    args = parser.parse_args()
    try:
        report = run(args.image, args.output, seed=args.seed, overwrite=args.overwrite)
    except FileExistsError as exc:
        print(json.dumps({"passed": False, "error": str(exc)}), file=sys.stderr)
        return 1
    print(json.dumps({"passed": report["passed"], "report": str(args.output / "report.json")}))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
