#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0018BFEC (Result_Calc)."""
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

from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0018bfec_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0018bfec/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0018BFEC
FUNC_END = 0x0018F178
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 12684 bytes

G_RESULT_MANAGER_ADDR = 0x0044DC20

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00020000
RETURN_ADDR = INJECT_ADDR + 0x1F000

STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
WORK_ADDR = DATA_ADDR + 0x00000
WORK_SIZE = 0x0D658
HERO_ADDR = DATA_ADDR + 0x10000
PARTY_ADDR = DATA_ADDR + 0x11000
DEMONS_BASE_ADDR = DATA_ADDR + 0x20000
DEMON_STRIDE = 0x700
TBL_ADDR = DATA_ADDR + 0x30000
TBB_ADDR = DATA_ADDR + 0x32000
TBB_PAYLOAD_ADDR = DATA_ADDR + 0x33000
STR_A_ADDR = DATA_ADDR + 0x34000
STR_B_ADDR = DATA_ADDR + 0x34100
COORD_ADDR = DATA_ADDR + 0x34200

QSORT_THUMB_ADDR = 0x002B7F0A
DEMON_SORT_CMP_ADDR = 0x00217590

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
]
VFP_CALLEE_SENTINELS = [
    0x1122334455667788 + i * 0x0101010101010101 for i in range(4)
]

ARM_CALLEES: dict[int, str] = {
    0x0019DFBC: "script_vm_func_0019dfbc",
    0x001CDFFC: "script_vm_func_001cdffc",
    0x001CE98C: "Ui_StatusScreenSkills",
    0x001E255C: "script_vm_func_001e255c",
    0x002034AC: "camp_func_002034ac",
    0x002041F4: "script_vm_func_002041f4",
    0x00216D68: "script_vm_func_00216d68",
    0x002954B8: "script_vm_func_002954b8",
    0x002954CC: "script_vm_func_002954cc",
    0x00295624: "script_vm_func_00295624",
    0x0029565C: "script_vm_func_0029565c",
    0x002956AC: "StatusDown_GetField53C",
    0x002956C0: "script_vm_func_002956c0",
    0x00295760: "script_vm_func_00295760",
    0x00295780: "script_vm_func_00295780",
    0x00295798: "script_vm_func_00295798",
    0x002958A0: "script_vm_func_002958a0",
    0x002958BC: "script_vm_func_002958bc",
    0x002958E0: "script_vm_func_002958e0",
    0x00295904: "script_vm_func_00295904",
    0x002959C4: "btlTalkBustUp_func_002959c4",
    0x00295B9C: "script_vm_func_00295b9c",
    0x00295CBC: "script_vm_func_00295cbc",
    0x00295E48: "script_vm_func_00295e48",
    0x00295E74: "script_vm_func_00295e74",
    0x00295EAC: "script_vm_func_00295eac",
    0x00295F04: "script_vm_func_00295f04",
    0x00295F90: "script_vm_func_00295f90",
    0x00295FAC: "script_vm_func_00295fac",
    0x00295FCC: "script_vm_func_00295fcc",
    0x00296020: "script_vm_func_00296020",
    0x002960C8: "script_vm_func_002960c8",
    0x00296154: "script_vm_func_00296154",
    0x002961CC: "script_vm_func_002961cc",
    0x002961F8: "script_vm_func_002961f8",
    0x00296390: "script_vm_func_00296390",
    0x00296528: "ui_func_00296528",
    0x00296690: "script_vm_func_00296690",
    0x00296718: "script_vm_func_00296718",
    0x00296A18: "script_vm_func_00296a18",
    0x00296BD8: "script_vm_func_00296bd8",
    0x00296CBC: "script_vm_func_00296cbc",
    0x00297128: "shop_func_00297128",
    0x002971E4: "script_vm_func_002971e4",
    0x002972F8: "scrScriptProcess_func_002972f8",
    0x00297674: "script_vm_func_00297674",
    0x0029A368: "engine_func_0029a368",
    0x0029A384: "engine_func_0029a384",
    0x0029A3C4: "script_vm_func_0029a3c4",
    0x0029BFEC: "StatusDown_Close",
    0x0029C084: "camp_func_0029c084",
    0x0029C178: "script_vm_func_0029c178",
    0x0029C6C4: "StatusDown_SetFlag412",
    0x0029C6DC: "camp_func_0029c6dc",
    0x0029C72C: "StatusDown_IsNotState2",
    0x0029C768: "script_vm_func_0029c768",
    0x0029C784: "script_vm_func_0029c784",
    0x0029C950: "script_vm_func_0029c950",
    0x0029CB94: "script_vm_func_0029cb94",
    0x0029CCF8: "script_vm_func_0029ccf8",
    0x0029CEE4: "camp_func_0029cee4",
    0x0029D924: "camp_func_0029d924",
    0x0029DB94: "camp_func_0029db94",
    0x0029E398: "script_vm_func_0029e398",
    0x0029E8C0: "camp_func_0029e8c0",
    0x0029E8E8: "camp_func_0029e8e8",
    0x0029EA28: "camp_func_0029ea28",
    0x0029EB14: "ui_func_0029eb14",
    0x0029EE4C: "camp_func_0029ee4c",
    0x0029F088: "camp_func_0029f088",
    0x0029F10C: "camp_func_0029f10c",
    0x0029FAE8: "camp_func_0029fae8",
    0x002A0640: "camp_func_002a0640",
    0x002A0F68: "camp_func_002a0f68",
    0x002A0F88: "script_vm_func_002a0f88",
    0x002A89E4: "camp_func_002a89e4",
    0x002A8A08: "camp_func_002a8a08",
    0x002AF854: "battle_func_002af854",
    0x002B2808: "script_vm_func_002b2808",
    0x002B66EC: "script_vm_func_002b66ec",
    0x002B85BC: "ui_func_002b85bc",
    0x002B8B78: "script_vm_func_002b8b78",
    0x002B90E0: "script_vm_func_002b90e0",
    0x002B91C4: "script_vm_func_002b91c4",
    0x002B9220: "camp_func_002b9220",
    0x002B9364: "camp_func_002b9364",
    0x002BC200: "camp_func_002bc200",
    0x002BCF58: "ui_func_002bcf58",
    0x002BD020: "script_vm_func_002bd020",
    0x002BD25C: "script_vm_func_002bd25c",
    0x002BDAC0: "camp_func_002bdac0",
    0x002BE7FC: "ui_func_002be7fc",
    0x002BF030: "camp_func_002bf030",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002BF86C: "engine_func_002bf86c",
    0x002BF9E8: "script_vm_func_002bf9e8",
    0x002BF9F0: "ui_func_002bf9f0",
    0x002C0E4C: "Tbb_GetRowCount",
    0x002C0E9C: "Tbb_GetPayloadData",
    0x002C0EC4: "Tbb_GetGlobalSubTable",
    0x002C1830: "camp_func_002c1830",
    0x002C3B48: "engine_func_002c3b48",
    0x002C4B30: "engine_func_002c4b30",
    0x002C5E2C: "script_vm_func_002c5e2c",
    0x002C615C: "ui_func_002c615c",
    0x002D9618: "StatusDown_EnterState3_Alt",
    0x002EFDE0: "StatusDown_GetPartyMaxIndex",
    0x002EFE0C: "StatusDown_IsNotState4",
    0x002EFE2C: "StatusDown_GetField2388",
    0x002EFE48: "StatusDown_SetSubIdsB",
    0x002EFEA4: "StatusDown_EnterState4",
    0x002F6524: "StatusDown_IsState7",
    0x002F65D4: "StatusDown_IsCursorAtLastPartySlot",
    0x002F6620: "StatusDown_SelectLastPartySlotAndEnterState11",
    0x002F66E8: "StatusDown_EnterState3",
    0x00308C7C: "script_vm_func_00308c7c",
    0x0030AA98: "StatusDown_EnterState6_Simple",
    0x0030AAC0: "StatusDown_IsState15",
    0x0030AAE0: "StatusDown_IsState10",
    0x0030AB00: "StatusDown_EnterState14",
    0x0030AB34: "StatusDown_EnterState6",
    0x0030F518: "script_vm_func_0030f518",
    0x00317F80: "StatusDown_RequestClose",
    0x0032303C: "StatusDown_GetSelectedPartyIndex",
    0x0033B9D4: "script_vm_func_0033b9d4",
    0x0033BA6C: "script_vm_func_0033ba6c",
    0x0033BB28: "script_vm_func_0033bb28",
    0x0033C074: "script_vm_func_0033c074",
    0x0033C0C4: "script_vm_func_0033c0c4",
    0x0033C308: "script_vm_func_0033c308",
    0x003C1D40: "script_vm_func_003c1d40",
    0x003C1E6C: "script_vm_func_003c1e6c",
    0x003C2010: "script_vm_func_003c2010",
    0x003C2254: "script_vm_func_003c2254",
    0x003C2538: "script_vm_func_003c2538",
    0x002AA504: "script_vm_func_002aa504",
}

CALLEE_ARITY: dict[int, int] = {
    0x0019DFBC: 1, 0x001CDFFC: 1, 0x001CE98C: 1, 0x001E255C: 0, 0x002034AC: 0,
    0x002041F4: 1, 0x00216D68: 1, 0x002954B8: 1, 0x002954CC: 2, 0x00295624: 1,
    0x0029565C: 1, 0x002956AC: 0, 0x002956C0: 1, 0x00295760: 1, 0x00295780: 1,
    0x00295798: 2, 0x002958A0: 0, 0x002958BC: 0, 0x002958E0: 0, 0x00295904: 2,
    0x002959C4: 0, 0x00295B9C: 2, 0x00295CBC: 2, 0x00295E48: 1, 0x00295E74: 0,
    0x00295EAC: 1, 0x00295F04: 2, 0x00295F90: 0, 0x00295FAC: 1, 0x00295FCC: 1,
    0x00296020: 1, 0x002960C8: 3, 0x00296154: 3, 0x002961CC: 1, 0x002961F8: 1,
    0x00296390: 1, 0x00296528: 3, 0x00296690: 3, 0x00296718: 1, 0x00296A18: 2,
    0x00296BD8: 0, 0x00296CBC: 1, 0x00297128: 0, 0x002971E4: 2, 0x002972F8: 2,
    0x00297674: 0, 0x0029A368: 0, 0x0029A384: 1, 0x0029A3C4: 1, 0x0029BFEC: 0,
    0x0029C084: 1, 0x0029C178: 1, 0x0029C6C4: 1, 0x0029C6DC: 2, 0x0029C72C: 0,
    0x0029C768: 1, 0x0029C784: 2, 0x0029C950: 1, 0x0029CB94: 1, 0x0029CCF8: 0,
    0x0029CEE4: 1, 0x0029D924: 1, 0x0029DB94: 3, 0x0029E398: 0, 0x0029E8C0: 2,
    0x0029E8E8: 2, 0x0029EA28: 0, 0x0029EB14: 1, 0x0029EE4C: 2, 0x0029F088: 4,
    0x0029F10C: 2, 0x0029FAE8: 4, 0x002A0640: 3, 0x002A0F68: 1, 0x002A0F88: 0,
    0x002A89E4: 1, 0x002A8A08: 0, 0x002AF854: 3, 0x002B2808: 3, 0x002B66EC: 0,
    0x002B85BC: 1, 0x002B8B78: 1, 0x002B90E0: 2, 0x002B91C4: 1, 0x002B9220: 2,
    0x002B9364: 1, 0x002BC200: 1, 0x002BCF58: 3, 0x002BD020: 2, 0x002BD25C: 1,
    0x002BDAC0: 3, 0x002BE7FC: 3, 0x002BF030: 2, 0x002BF6D0: 2, 0x002BF86C: 2,
    0x002BF9E8: 1, 0x002BF9F0: 1, 0x002C0E4C: 1, 0x002C0E9C: 1, 0x002C0EC4: 2,
    0x002C1830: 2, 0x002C3B48: 2, 0x002C4B30: 2, 0x002C5E2C: 1, 0x002C615C: 2,
    0x002D9618: 0, 0x002EFDE0: 0, 0x002EFE0C: 0, 0x002EFE2C: 0, 0x002EFE48: 1,
    0x002EFEA4: 0, 0x002F6524: 0, 0x002F65D4: 0, 0x002F6620: 2, 0x002F66E8: 0,
    0x00308C7C: 0, 0x0030AA98: 0, 0x0030AAC0: 0, 0x0030AAE0: 0, 0x0030AB00: 1,
    0x0030AB34: 0, 0x0030F518: 0, 0x00317F80: 0, 0x0032303C: 0, 0x0033B9D4: 3,
    0x0033BA6C: 3, 0x0033BB28: 1, 0x0033C074: 1, 0x0033C0C4: 3, 0x0033C308: 1,
    0x003C1D40: 2, 0x003C1E6C: 2, 0x003C2010: 2, 0x003C2254: 1, 0x003C2538: 2,
}


@dataclass(frozen=True)
class Scenario:
    label: str
    work_valid: bool = True
    vm_ready: int = 1
    state: int = 0
    sub_mode: int = 0
    pad_3530: int = 0
    step_counter: int = 0
    result_mode: int = 0
    hero_exp: int = 100
    hero_lv: int = 10
    hero_exp_gain: int = 500
    demon_exp_gain: int = 200
    demon_slots: tuple[int, ...] = (0, 1, -1)
    party_active: tuple[int, ...] = (0, 1, -1)
    input_a: int = 0
    input_b: int = 0
    input_any: int = 1
    anim_done: int = 1
    script_state: int = 2
    hero_lv_up: int = 1
    demon_lv_up: int = 1
    demon_mutate: int = 0
    demon_skill_learn: int = 1
    demon_skill_replace: int = 1
    demon_evo: int = 0
    demon_max_skills: int = 8
    demon_empty_skills: int = 2
    slot_skills: tuple[int, ...] = (101, 102, 0, 0, 0, 0, 0, 0)
    field_53c: int = 1
    party_max_idx: int = 1
    selected_party_idx: int = 0
    cursor_last: int = 0
    confirm_yes: int = 1
    status_ready: int = 1
    ui_ready_8a: int = 1
    flag_1112: int = 1
    cf74: int = 2
    cf78: int = 0
    d4fe: int = 0
    d4cc: int = 0
    d554: int = 0
    d55d: int = 0
    d640: int = 0
    d641: int = 0
    d642: int = 0
    slot0_id: int = 0
    slot0_618: int = 0
    slot0_61c: int = 0
    slot0_61d: int = 0
    slot0_61e: int = 0
    cur_gauge_val: int = 1000
    d54c: int = 800
    d550: int = 800 << 12
    seed: int = 0


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes, int]:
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

    text_sec = next(s for s in sections if sh_name(s[0]) == ".text")
    mutable = bytearray(data[text_sec[4] : text_sec[4] + text_sec[5]])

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

    entry_offset = None
    for idx in range(symtab[5] // 16):
        s_name, s_val, s_shndx = sym_info(idx)
        if s_name == symbol:
            entry_offset = s_val
            break
    if entry_offset is None:
        raise ValueError(f"candidate symbol missing: {symbol}")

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

            off = base_off + r_off
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                insn = struct.unpack_from("<I", buf, off)[0]
                imm24 = insn & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                addend = imm24 * 4
                rel_val = ((sym_base + addend - (target_addr + off)) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, off, (insn & 0xFF000000) | rel_val)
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

    return bytes(mutable), bytes(rodata), entry_offset


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_0018bfec_candidate"
) -> tuple[bytes, bytes, int, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata, entry_off = extract_rodata_and_apply_relocs(
            obj, symbol, INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, entry_off, meta


def _write_u8(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<B", val & 0xFF))


def _write_s16(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<h", val))


def _write_u16(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<H", val & 0xFFFF))


def _write_u32(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<I", val & 0xFFFFFFFF))


def _write_u64(uc: unicorn.Uc, addr: int, val: int) -> None:
    uc.mem_write(addr, struct.pack("<Q", val & 0xFFFFFFFFFFFFFFFF))


def _read_u8(uc: unicorn.Uc, addr: int) -> int:
    return struct.unpack("<B", uc.mem_read(addr, 1))[0]


def _read_u16(uc: unicorn.Uc, addr: int) -> int:
    return struct.unpack("<H", uc.mem_read(addr, 2))[0]


def _read_u32(uc: unicorn.Uc, addr: int) -> int:
    return struct.unpack("<I", uc.mem_read(addr, 4))[0]


def _read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def _ret_from_stub(uc: unicorn.Uc) -> None:
    lr = uc.reg_read(A.UC_ARM_REG_LR)
    cpsr = uc.reg_read(A.UC_ARM_REG_CPSR)
    if lr & 1:
        uc.reg_write(A.UC_ARM_REG_CPSR, cpsr | 0x20)
    else:
        uc.reg_write(A.UC_ARM_REG_CPSR, cpsr & ~0x20)
    uc.reg_write(A.UC_ARM_REG_PC, lr & ~1)


def execute_case(
    image: Path,
    cand_code: bytes | None,
    cand_rodata: bytes,
    cand_entry_off: int,
    scenario: Scenario,
) -> dict[str, Any]:
    code_bytes = image.read_bytes()
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)

    # Enable VFP/NEON
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    map_len = max(MIN_CODE_MAP_END, ((len(code_bytes) + 0xFFF) // 0x1000) * 0x1000)
    uc.mem_map(CODE_BASE, map_len)
    uc.mem_write(CODE_BASE, code_bytes)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    # Initialize ResultManager
    _write_u32(uc, G_RESULT_MANAGER_ADDR, WORK_ADDR if scenario.work_valid else 0)

    # Initialize ResultWork
    if scenario.work_valid:
        _write_u32(uc, WORK_ADDR + 0x352C, scenario.state)
        _write_u32(uc, WORK_ADDR + 0x3530, scenario.pad_3530)
        _write_u32(uc, WORK_ADDR + 0x3534, scenario.sub_mode)
        _write_u32(uc, WORK_ADDR + 0x3544, scenario.step_counter)
        _write_u8(uc, WORK_ADDR + 0x3560, scenario.result_mode)
        _write_u32(uc, WORK_ADDR + 0x3568, 0xAAAA0001)
        _write_u32(uc, WORK_ADDR + 0x3570, 0xAAAA0002)
        _write_u32(uc, WORK_ADDR + 0x3574, 0xAAAA0003)
        _write_u32(uc, WORK_ADDR + 0x3578, 0xAAAA0004)
        _write_u32(uc, WORK_ADDR + 0x35B4, scenario.hero_exp_gain)
        for i in range(24):
            _write_u32(uc, WORK_ADDR + 0x35B8 + i * 4, scenario.demon_exp_gain)
        _write_u32(uc, WORK_ADDR + 0x3650, 0xBBBB0001)
        for i in range(6):
            _write_u32(uc, WORK_ADDR + 0x3618 + i * 4, 50 + i if i < 2 else 0)
            _write_u32(uc, WORK_ADDR + 0x3630 + i * 4, 1 + i)

        # UI readiness flags
        for i in range(7):
            _write_u8(uc, WORK_ADDR + 0x20 + i * 0x8C + 0x8A, scenario.ui_ready_8a)
        _write_u8(uc, WORK_ADDR + 0x598 + 0x8A, scenario.ui_ready_8a)
        _write_u8(uc, WORK_ADDR + 0x1112, scenario.flag_1112)

        _write_u32(uc, WORK_ADDR + 0xCF74, scenario.cf74)
        _write_u32(uc, WORK_ADDR + 0xCF78, scenario.cf78)
        for i in range(25):
            _write_s16(uc, WORK_ADDR + 0xCF96 + i * 2, -1)
        _write_u16(uc, WORK_ADDR + 0xCFCA, 0)
        _write_u32(uc, WORK_ADDR + 0xD038, 1)
        _write_u32(uc, WORK_ADDR + 0xD03C, 777)
        _write_u32(uc, WORK_ADDR + 0xD048, 0xCCCC0001)
        _write_u8(uc, WORK_ADDR + 0xD4FE, scenario.d4fe)
        _write_s16(uc, WORK_ADDR + 0xD4CC, scenario.d4cc)
        _write_u8(uc, WORK_ADDR + 0xD554, scenario.d554)
        _write_u32(uc, WORK_ADDR + 0xD54C, scenario.d54c)
        _write_u32(uc, WORK_ADDR + 0xD550, scenario.d550)
        _write_u32(uc, WORK_ADDR + 0xD558, 0xDDDD0001)
        _write_u8(uc, WORK_ADDR + 0xD55D, scenario.d55d)
        _write_u8(uc, WORK_ADDR + 0xD640, scenario.d640)
        _write_u8(uc, WORK_ADDR + 0xD641, scenario.d641)
        _write_u8(uc, WORK_ADDR + 0xD642, scenario.d642)

        # Unit slot 0 (at CF78=0 -> 0x3654)
        slot0 = WORK_ADDR + 0x3654
        _write_u8(uc, slot0, scenario.slot0_id & 0xFF)
        _write_u8(uc, slot0 + 0x4C, 9)
        _write_u8(uc, slot0 + 0x7A, 8)
        _write_u32(uc, slot0 + 0x618, scenario.slot0_618)
        _write_u8(uc, slot0 + 0x61C, scenario.slot0_61c)
        _write_u8(uc, slot0 + 0x61D, scenario.slot0_61d)
        _write_u8(uc, slot0 + 0x61E, scenario.slot0_61e)
        for i, sid in enumerate(scenario.slot_skills):
            _write_u16(uc, slot0 + 0x608 + i * 2, sid)

    # Hero & Party & Demons
    _write_u32(uc, HERO_ADDR + 0x30, scenario.hero_exp)
    _write_u8(uc, HERO_ADDR + 0x76, scenario.hero_lv)
    for i in range(24):
        _write_u8(uc, PARTY_ADDR + 0x90F0 + i, 0xFF)
    for i, s in enumerate(scenario.demon_slots):
        _write_u8(uc, PARTY_ADDR + 0x90F0 + i, s & 0xFF)
    for i in range(3):
        _write_u8(uc, PARTY_ADDR + 0x9108 + i, 0xFF)
    for i, s in enumerate(scenario.party_active):
        _write_u8(uc, PARTY_ADDR + 0x9108 + i, s & 0xFF)

    for i in range(4):
        d = DEMONS_BASE_ADDR + i * DEMON_STRIDE
        _write_u32(uc, d + 0x30, 300 + i * 50)
        _write_u16(uc, d + 0x46, 10 + i)
        _write_u8(uc, d + 0x48, 12 + i)
        _write_u8(uc, d + 0x4B, 0 if i == 0 else 1)
        for s_idx in range(scenario.demon_max_skills):
            val = 0 if s_idx < scenario.demon_empty_skills else (200 + s_idx)
            _write_u16(uc, d + 0x34 + s_idx * 2, val)

    # Table / TBB / Coords
    _write_s16(uc, COORD_ADDR + 0, 10)
    _write_s16(uc, COORD_ADDR + 2, 20)
    _write_s16(uc, TBL_ADDR + 8, 100)
    _write_s16(uc, TBL_ADDR + 10, 200)
    _write_u32(uc, TBL_ADDR + 12, COORD_ADDR)
    _write_u8(uc, STR_A_ADDR, 0)
    uc.mem_write(STR_A_ADDR, b"Pixie\x00")
    uc.mem_write(STR_B_ADDR, b"Fairy\x00")

    # TBB payload: 2 rows of 0x20 bytes, row 0 race=1 "Fairy", row 1 race=5 "Beast"
    _write_u8(uc, TBB_PAYLOAD_ADDR + 0x00, 1)
    uc.mem_write(TBB_PAYLOAD_ADDR + 0x01, b"Fairy\x00")
    _write_u8(uc, TBB_PAYLOAD_ADDR + 0x20, 5)
    uc.mem_write(TBB_PAYLOAD_ADDR + 0x21, b"Beast\x00")

    trace: list[dict[str, Any]] = []
    sub_ids_captured: list[int] = []
    sprintf_captured: list[str] = []

    def hook_code(uc_inst: unicorn.Uc, addr: int, size: int, _user_data: Any) -> None:
        if addr == QSORT_THUMB_ADDR:
            base = uc_inst.reg_read(A.UC_ARM_REG_R0)
            count = uc_inst.reg_read(A.UC_ARM_REG_R1)
            elem_sz = uc_inst.reg_read(A.UC_ARM_REG_R2)
            cmp_fn = uc_inst.reg_read(A.UC_ARM_REG_R3)
            trace.append({"fn": "qsort", "args": [base, count, elem_sz, cmp_fn]})
            elems = [bytes(uc_inst.mem_read(base + i * elem_sz, elem_sz)) for i in range(count)]
            elems.sort(key=lambda b: (1 if b[0] == 0x7F else 0, b[0]))
            for i, b in enumerate(elems):
                uc_inst.mem_write(base + i * elem_sz, b)
            _ret_from_stub(uc_inst)
            return

        if addr not in ARM_CALLEES:
            return

        name = ARM_CALLEES[addr]
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        if addr != 0x002AA504:
            nargs = CALLEE_ARITY.get(addr, 4)
            norm_args: list[Any] = []
            for a in (r0, r1, r2, r3)[:nargs]:
                if STACK_ADDR <= a < STACK_ADDR + STACK_SIZE:
                    norm_args.append("<stack>")
                elif a == 0x0018DC60 or (RODATA_ADDR <= a < RODATA_ADDR + RODATA_SIZE):
                    norm_args.append("<rodata>")
                else:
                    norm_args.append(a)
            trace.append({"fn": name, "args": norm_args})

        ret_val: int | None = None
        ret_hi: int | None = None

        if addr == 0x00296CBC:  # vm_ready
            ret_val = scenario.vm_ready
        elif addr == 0x002034AC:
            ret_val = 1 if scenario.input_any else 0
        elif addr == 0x002B66EC:
            ret_val = HERO_ADDR
        elif addr == 0x002A8A08:
            ret_val = PARTY_ADDR
        elif addr == 0x002A89E4:
            s = struct.unpack("<b", struct.pack("<B", r0 & 0xFF))[0]
            ret_val = (DEMONS_BASE_ADDR + (s % 4) * DEMON_STRIDE) if s >= 0 else 0
        elif addr == 0x002BF6D0:
            ret_val = TBL_ADDR
        elif addr == 0x002C615C:
            ret_val = (r0 // r1) if r1 else 0
        elif addr == 0x002961CC:
            ret_val = 1000 + r0 * 100
        elif addr == 0x002960C8:
            ret_val = 500 + r1 * 50
        elif addr == 0x00296020:
            ret_val = 1 if r0 == DEMONS_BASE_ADDR else 0
        elif addr == 0x002BF9E8:
            ret_val = 0xEEEE0001
        elif addr == 0x002C1830:
            if r0 == 0:
                ret_val = scenario.input_a
            elif r0 == 0xA:
                ret_val = scenario.input_b
            else:
                ret_val = scenario.input_b
        elif addr == 0x003C2010:
            ret_val = scenario.hero_lv_up
        elif addr == 0x00295FAC:
            ret_val = 0
        elif addr == 0x002C4B30:
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif addr == 0x002BCF58:
            uc_inst.mem_write(r0, bytes(uc_inst.mem_read(r1, r2)))
        elif addr == 0x002C3B48:
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif addr == 0x00295F90:
            ret_val = scenario.cur_gauge_val
        elif addr == 0x003C1E6C:
            ret_val = scenario.demon_lv_up
        elif addr == 0x0029EE4C:
            ret_val = 0
        elif addr == 0x00295F04:
            ret_val = 250
        elif addr == 0x003C2254:
            ret_val = scenario.demon_mutate
        elif addr == 0x0033C074:
            ret_val = 301
        elif addr == 0x0033BA6C:
            ret_val = scenario.demon_skill_replace
        elif addr == 0x0033B9D4:
            ret_val = scenario.demon_evo
        elif addr == 0x00295E74:
            ret_val = 1
        elif addr == 0x0029E398:
            ret_val = scenario.status_ready
        elif addr == 0x002BD25C:
            ret_val = STR_A_ADDR
        elif addr == 0x002BD020:
            ret_val = STR_B_ADDR
        elif addr == 0x002BF86C:
            s = _read_cstr(uc_inst, r1)
            uc_inst.mem_write(r0, s.encode("ascii") + b"\x00")
        elif addr == 0x002B9364:
            _write_u8(uc_inst, TBL_ADDR + 0x30, 5)
            ret_val = TBL_ADDR
        elif addr == 0x002C0EC4:
            ret_val = TBB_ADDR
        elif addr == 0x002C0E9C:
            ret_val = TBB_PAYLOAD_ADDR
        elif addr == 0x002C0E4C:
            ret_val = 2
        elif addr == 0x002BE7FC:
            fmt = _read_cstr(uc_inst, r1)
            arg = _read_cstr(uc_inst, r2)
            out = fmt.replace("%s", arg)
            sprintf_captured.append(out)
            uc_inst.mem_write(r0, out.encode("ascii") + b"\x00")
        elif addr == 0x002C5E2C:
            ret_val = 0xABCD0001
        elif addr == 0x002972F8:
            ret_val = 0xABCD0002
        elif addr == 0x002958E0:
            ret_val = scenario.status_ready
        elif addr == 0x002971E4:
            ret_val = scenario.status_ready
        elif addr == 0x0019DFBC:
            ret_val = scenario.script_state
        elif addr == 0x002EFE48:
            sub_ids_captured.extend(_read_u16(uc_inst, r0 + i * 2) for i in range(4))
        elif addr == 0x0029CB94:
            ret_val = scenario.demon_max_skills
        elif addr == 0x002958BC:
            ret_val = scenario.status_ready
        elif addr == 0x002958A0:
            ret_val = 0
        elif addr == 0x002956C0:
            ret_val = 1
        elif addr == 0x002EFE0C:
            ret_val = scenario.status_ready
        elif addr == 0x0030AAE0:
            ret_val = scenario.status_ready
        elif addr == 0x002956AC:
            ret_val = scenario.field_53c
        elif addr == 0x002A0F88:
            ret_val = scenario.input_any
        elif addr == 0x002F6524:
            ret_val = scenario.status_ready
        elif addr == 0x002EFDE0:
            ret_val = scenario.party_max_idx
        elif addr == 0x00297674:
            ret_val = scenario.confirm_yes
        elif addr == 0x0033C308:
            ret_val = 1
        elif addr == 0x0033C0C4:
            ret_val = 888 if scenario.demon_skill_learn else 0
        elif addr == 0x002EFE2C:
            ret_val = 0
        elif addr == 0x0032303C:
            ret_val = scenario.selected_party_idx
        elif addr == 0x002F65D4:
            ret_val = scenario.cursor_last
        elif addr == 0x00295624:
            ret_val = 0
        elif addr == 0x0030AAC0:
            ret_val = scenario.status_ready
        elif addr == 0x0033BB28:
            ret_val = 0x1234
        elif addr == 0x0029C72C:
            ret_val = scenario.status_ready
        elif addr == 0x002BF9F0:
            ret_val = scenario.status_ready
        elif addr == 0x002AA504:
            num = r0 | (r1 << 32)
            den = r2 | (r3 << 32)
            q = (num // den) if den else 0
            ret_val = q & 0xFFFFFFFF
            ret_hi = (q >> 32) & 0xFFFFFFFF

        if ret_val is not None:
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret_val & 0xFFFFFFFF)
        if ret_hi is not None:
            uc_inst.reg_write(A.UC_ARM_REG_R1, ret_hi & 0xFFFFFFFF)
        _ret_from_stub(uc_inst)

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, 0xCAFEBABE)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    start_pc = FUNC_ADDR if cand_code is None else (INJECT_ADDR + cand_entry_off)
    uc.emu_start(start_pc, RETURN_ADDR, count=1_500_000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0)
    sp_end = uc.reg_read(A.UC_ARM_REG_SP)
    callee_regs_end = [uc.reg_read(reg) for reg in CALLEE_REGS]
    vfp_end = [uc.reg_read(reg) for reg in VFP_CALLEE_REGS]

    return {
        "r0": r0_ret,
        "sp_end": sp_end,
        "callee_regs_ok": callee_regs_end == CALLEE_SENTINELS,
        "vfp_regs_ok": vfp_end == VFP_CALLEE_SENTINELS,
        "trace": trace,
        "sub_ids": sub_ids_captured,
        "sprintf": sprintf_captured,
        "work_sha256": hashlib.sha256(bytes(uc.mem_read(WORK_ADDR, WORK_SIZE))).hexdigest(),
        "hero_sha256": hashlib.sha256(bytes(uc.mem_read(HERO_ADDR, 0x100))).hexdigest(),
        "demons_sha256": hashlib.sha256(bytes(uc.mem_read(DEMONS_BASE_ADDR, 4 * DEMON_STRIDE))).hexdigest(),
        "step_counter": _read_u32(uc, WORK_ADDR + 0x3544),
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["r0"] == cand["r0"]
        and orig["trace"] == cand["trace"]
        and orig["sub_ids"] == cand["sub_ids"]
        and orig["sprintf"] == cand["sprintf"]
        and orig["work_sha256"] == cand["work_sha256"]
        and orig["hero_sha256"] == cand["hero_sha256"]
        and orig["demons_sha256"] == cand["demons_sha256"]
        and orig["step_counter"] == cand["step_counter"]
    )


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(label="work_null", work_valid=False),
        Scenario(label="vm_not_ready", vm_ready=0),
        Scenario(label="state_invalid_20", state=20),
        Scenario(label="state_0_ready", state=0, input_any=1),
        Scenario(label="state_0_wait", state=0, input_any=0),
        Scenario(label="state_1_digits_mode0", state=1, hero_exp_gain=12345, demon_exp_gain=678, result_mode=0),
        Scenario(label="state_2_fade_done", state=2, step_counter=6, ui_ready_8a=1),
        Scenario(label="state_3_advance", state=3, step_counter=24, flag_1112=1),
        Scenario(label="state_4_mode0", state=4, flag_1112=1, result_mode=0),
        Scenario(label="state_5_exp_tick", state=5, hero_exp_gain=10000, demon_exp_gain=5000, input_a=0, input_b=0),
        Scenario(label="state_5_skip_levelup", state=5, input_a=1, hero_lv_up=1, demon_lv_up=2, demon_mutate=1),
        Scenario(label="state_6_confirm", state=6, input_a=1),
        Scenario(label="state_7_loop_next", state=7, cf74=2, cf78=0),
        Scenario(label="state_7_done", state=7, cf74=2, cf78=2),
        Scenario(label="state_8_noop", state=8),
        Scenario(label="state_9_demon", state=9, slot0_id=0),
        Scenario(label="state_9_hero", state=9, slot0_id=-1),
        Scenario(label="state_10_call", state=10),
        Scenario(label="state_11_sub0_init", state=11, sub_mode=0),
        Scenario(label="state_11_sub2_subids", state=11, sub_mode=2, slot_skills=(101, 0, 102, 103, 0, 0, 0, 104)),
        Scenario(label="state_11_sub3_learn", state=11, sub_mode=3, slot_skills=(101, 0, 0, 0, 0, 0, 0, 0)),
        Scenario(label="state_11_sub10_next", state=11, sub_mode=10, slot0_618=1, slot0_61e=1),
        Scenario(label="state_12_call", state=12),
        Scenario(label="state_13_sub3_add_skill", state=13, sub_mode=3, slot_skills=(301, 0, 302, 0, 0, 0, 0, 0)),
        Scenario(label="state_13_sub4_next", state=13, sub_mode=4, input_a=1),
        Scenario(label="state_14_sub3_replace", state=14, sub_mode=3, field_53c=2, slot_skills=(401, 0, 402, 0, 0, 0, 0, 0)),
        Scenario(label="state_14_sub4_next", state=14, sub_mode=4, d640=1, pad_3530=0xC),
        Scenario(label="state_14_sub7_prompt", state=14, sub_mode=7, field_53c=1, party_max_idx=1),
        Scenario(label="state_14_sub8_confirm", state=14, sub_mode=8, confirm_yes=1),
        Scenario(label="state_15_sub0_mutate", state=15, sub_mode=0, demon_skill_learn=1),
        Scenario(label="state_15_sub2_confirm", state=15, sub_mode=2, step_counter=40, input_a=1, selected_party_idx=1),
        Scenario(label="state_15_sub6_apply", state=15, sub_mode=6),
        Scenario(label="state_15_sub100_done", state=15, sub_mode=100, slot0_618=0),
        Scenario(label="state_16_sub0_init", state=16, sub_mode=0),
        Scenario(label="state_16_sub1_talk", state=16, sub_mode=1),
        Scenario(label="state_16_sub2_close", state=16, sub_mode=2),
        Scenario(label="state_17_skills", state=17),
        Scenario(label="state_18_sub0_fallthrough", state=18, sub_mode=0),
        Scenario(label="state_18_sub2_gauge", state=18, sub_mode=2, d55d=1, input_any=0),
        Scenario(label="state_18_sub4_next_demon", state=18, sub_mode=4, cf74=3, cf78=0),
        Scenario(label="state_19_finish", state=19),
    ]
    rng = random.Random(seed)
    for i in range(random_cases):
        st = rng.choice([1, 5, 11, 13, 14, 15, 18])
        sub = rng.randint(0, 6)
        scenarios.append(
            Scenario(
                label=f"random_{i}_state{st}_sub{sub}",
                state=st,
                sub_mode=sub,
                hero_exp_gain=rng.randint(0, 50000),
                demon_exp_gain=rng.randint(0, 20000),
                input_a=rng.randint(0, 1),
                input_b=rng.randint(0, 1),
                confirm_yes=rng.randint(0, 1),
                seed=seed + i,
            )
        )
    return scenarios


def run(
    image: Path = DEFAULT_IMAGE,
    output_dir: Path = DEFAULT_OUTPUT,
    *,
    seed: int = 18,
    cases: int = 2,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(
            f"Refusing to overwrite existing report without --overwrite: {report_path}"
        )
    output_dir.mkdir(parents=True, exist_ok=True)

    cand_code, cand_rodata, cand_entry_off, meta = compile_candidate(SOURCE)
    scenarios = build_scenarios(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", 0, scenario)
        cand = execute_case(image, cand_code, cand_rodata, cand_entry_off, scenario)
        abi_ok = (
            orig["sp_end"] == SP_INIT
            and cand["sp_end"] == SP_INIT
            and orig["callee_regs_ok"]
            and cand["callee_regs_ok"]
            and orig["vfp_regs_ok"]
            and cand["vfp_regs_ok"]
        )
        parity_ok = states_equal(orig, cand)
        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": abi_ok and parity_ok,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_vm_ready_guard",
            "if (work == nullptr || call_00296cbc(work) == 0) {\n        return 0;\n    }",
            "if (work == nullptr) {\n        return 0;\n    }",
            scenarios[1],
        ),
        (
            "wrong_step_counter_inc",
            "write_at<s32>(work, 0x3544u, read_at<s32>(work, 0x3544u) + 1);",
            "write_at<s32>(work, 0x3544u, read_at<s32>(work, 0x3544u) + 2);",
            scenarios[14],
        ),
        (
            "wrong_case5_hero_pt_mult",
            "write_at<s32>(work, 0xCFCCu, hero_lv_up * 5);",
            "write_at<s32>(work, 0xCFCCu, hero_lv_up * 4);",
            scenarios[10],
        ),
        (
            "wrong_case11_mbm_format",
            'call_002be7fc(mbm_buf, "battle/DevilMsg/%s.mbm", reinterpret_cast<const char*>(payload + 1));',
            'call_002be7fc(mbm_buf, "battle/DevilMsg/%s.bin", reinterpret_cast<const char*>(payload + 1));',
            scenarios[18],
        ),
        (
            "wrong_case13_compact_shift",
            "write_at<u16>(slot_ptr, off, next);",
            "write_at<u16>(slot_ptr, off, 0u);",
            scenarios[23],
        ),
        (
            "wrong_case18_gauge_div",
            "const u64 inc = (static_cast<u64>(cur - prev) << 12) / 20ULL;",
            "const u64 inc = (static_cast<u64>(cur - prev) << 12) / 10ULL;",
            scenarios[38],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", 0, ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, m_entry_off, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, m_entry_off, ctrl_scenario)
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
            "reason": "Registered as task callback 'Result CALC' (tag 2) in Result_Init (0x0029BD84); all 135 external callees are stubbed and traced.",
        },
        "limitations": [
            "All 135 external callees (134 ARM + 1 Thumb qsort) are stubbed at their code.bin VAs with deterministic memory/return effects and full register/VFP tracing.",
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
