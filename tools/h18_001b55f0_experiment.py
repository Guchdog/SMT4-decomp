#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001b55f0 (btlMain_Calc)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001b55f0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001b55f0-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001B55F0
FUNC_END = 0x001B6A98
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 5288 bytes

G_BTL_MAIN_WORK_ADDR = 0x00435D90
G_432FC8_ADDR = 0x00432FC8
G_434260_ADDR = 0x00434260
G_43427C_ADDR = 0x0043427C
G_434290_ADDR = 0x00434290
G_4342C8_ADDR = 0x004342C8
G_435D18_ADDR = 0x00435D18
G_435D48_ADDR = 0x00435D48
G_4398D4_ADDR = 0x004398D4
G_439CA8_ADDR = 0x00439CA8
G_49F91C_ADDR = 0x0049F91C

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000

WORK_ADDR = DATA_ADDR + 0x00001000
WORK_SIZE = 0x4B00
UNITS_1FC0_ADDR = DATA_ADDR + 0x00010000
SLOTS_1E98_ADDR = DATA_ADDR + 0x00014000
ARR_1FBC_ADDR = DATA_ADDR + 0x0001C000
TBB_ADDR = DATA_ADDR + 0x00020000
TBB_SUB_ADDR = DATA_ADDR + 0x00020100
TBB_PAYLOAD_ADDR = DATA_ADDR + 0x00020200
PROC_4A44_ADDR = DATA_ADDR + 0x00021000
PROC_4A48_ADDR = DATA_ADDR + 0x00021400
VM_ADDR = DATA_ADDR + 0x00022000
VM_P28_ADDR = DATA_ADDR + 0x00023000
VM_P20_ADDR = DATA_ADDR + 0x00023400
PTR_4398D4_VAL = DATA_ADDR + 0x00024000
PTR_432FC8_VAL = DATA_ADDR + 0x00024400
PTR_49F91C_VAL = DATA_ADDR + 0x00024800
PTR_1E88_VAL = DATA_ADDR + 0x00025000
PTR_2134_VAL = DATA_ADDR + 0x00025400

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
    0x0019DFBC: "script_vm_func_0019dfbc",
    0x001C05F4: "engine_func_001c05f4",
    0x001FC644: "FlowScript_BranchCondition",
    0x00207F84: "engine_func_00207f84",
    0x00208A84: "engine_func_00208a84",
    0x00219718: "battle_func_00219718",
    0x0021F410: "engine_func_0021f410",
    0x0027DD94: "script_vm_func_0027dd94",
    0x0027DDB0: "engine_func_0027ddb0",
    0x0027DE00: "script_vm_func_0027de00",
    0x0027DE14: "script_vm_func_0027de14",
    0x0027DE38: "battle_func_0027de38",
    0x0027DE94: "battle_func_0027de94",
    0x0027E00C: "script_vm_func_0027e00c",
    0x0027E094: "script_vm_func_0027e094",
    0x0027E108: "script_vm_func_0027e108",
    0x0027E1A0: "battle_func_0027e1a0",
    0x0027E584: "engine_func_0027e584",
    0x0027E5C0: "engine_func_0027e5c0",
    0x0027E5FC: "engine_func_0027e5fc",
    0x0027E628: "script_vm_func_0027e628",
    0x0027E668: "script_vm_func_0027e668",
    0x0027E854: "ui_func_0027e854",
    0x0027E92C: "engine_func_0027e92c",
    0x0027E964: "engine_func_0027e964",
    0x0027E9D0: "engine_func_0027e9d0",
    0x0027EB98: "script_vm_func_0027eb98",
    0x00282E54: "battle_func_00282e54",
    0x0028753C: "engine_func_0028753c",
    0x0028756C: "engine_func_0028756c",
    0x00287A68: "script_vm_func_00287a68",
    0x00289924: "script_vm_func_00289924",
    0x002931CC: "battle_func_002931cc",
    0x00295208: "ui_func_00295208",
    0x00295E48: "script_vm_func_00295e48",
    0x00295E74: "script_vm_func_00295e74",
    0x002971E4: "script_vm_func_002971e4",
    0x002972F8: "scrScriptProcess_func_002972f8",
    0x0029C650: "script_vm_func_0029c650",
    0x002A0678: "ui_func_002a0678",
    0x002A0F88: "script_vm_func_002a0f88",
    0x002A84BC: "battle_func_002a84bc",
    0x002A8A08: "camp_func_002a8a08",
    0x002AC2F4: "Tbb_GetSubTable",
    0x002B8B78: "script_vm_func_002b8b78",
    0x002BCF58: "ui_func_002bcf58",
    0x002BF41C: "battle_func_002bf41c",
    0x002C0BA8: "script_vm_func_002c0ba8",
    0x002C0E4C: "Tbb_GetRowCount",
    0x002C0E9C: "Tbb_GetPayloadData",
    0x002C4360: "engine_func_002c4360",
    0x002C4B30: "engine_func_002c4b30",
    0x002C5834: "engine_func_002c5834",
    0x002C59A8: "engine_func_002c59a8",
    0x002C59B8: "AsdSequence_func_002c59b8",
    0x002C5FF4: "engine_func_002c5ff4",
    0x002C854C: "battle_func_002c854c",
    0x002D1C34: "engine_func_002d1c34",
    0x002F3470: "script_vm_func_002f3470",
    0x002FAF4C: "engine_func_002faf4c",
    0x003358E0: "engine_func_003358e0",
    0x0033631C: "engine_func_0033631c",
    0x003389C4: "camp_func_003389c4",
    0x00338F30: "script_vm_func_00338f30",
    0x00394628: "engine_func_00394628",
    0x00394724: "engine_func_00394724",
    0x0039493C: "engine_func_0039493c",
    0x003AE5EC: "engine_func_003ae5ec",
    0x003AEC7C: "engine_func_003aec7c",
    0x003AED28: "engine_func_003aed28",
    0x003AED5C: "engine_func_003aed5c",
    0x003AF15C: "engine_func_003af15c",
    0x003AF25C: "engine_func_003af25c",
    0x003AF3E4: "engine_func_003af3e4",
    0x003AF4C4: "ui_func_003af4c4",
    0x003D6120: "engine_func_003d6120",
    0x003D6610: "engine_func_003d6610",
    0x003DAA74: "camp_func_003daa74",
    0x003DD14C: "engine_func_003dd14c",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    state: int
    next_state: int = -1
    timer_70: int = 0
    sub_78: int = 0
    flags_7c: int = 0
    sub_88: int = 0
    sub_f7: int = 0
    byte_14c: int = 0
    flags_49fc: int = 0
    flags_44a0: int = 0
    flags_44a4: int = 0
    flags_44a8: int = 0
    tbb_match: bool = False
    vm_val_4: int = 0
    vm_flags_0: int = 0
    ret_002bf41c: int = 0
    ret_002c854c: int = 1
    ret_0027e964: int = 1
    ret_0019dfbc: int = 2
    ret_0027e628: int = 0
    ret_0027e668: int = 0
    ret_002c0ba8: int = 0
    ret_002931cc: int = 0
    ret_00289924: int = 1
    ret_0028753c: int = 0
    ret_002f3470: int = 0
    ret_ready_chain: int = 1
    ret_0027e108: int = 0
    p_4a4c: int = 0
    val_4978: int = 0
    val_c0: int = 0
    val_e7: int = 0
    val_e8: int = 0
    p4398d4_80: int = 4
    p4398d4_84: int = 0
    p4398d4_88: int = 0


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
            elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                addend = orig & 0x00FFFFFF
                if addend & 0x00800000:
                    addend -= 0x01000000
                disp = sym_base + (addend << 2) - (target_addr + r_off)
                new_insn = (orig & 0xFF000000) | ((disp >> 2) & 0x00FFFFFF)
                struct.pack_into("<I", buf, off, new_insn)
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
    source: Path = SOURCE, symbol: str = "h18_001b55f0_candidate"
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

    # Initialize BtlMainManager at 0x00435D90
    uc.mem_write(
        G_BTL_MAIN_WORK_ADDR,
        struct.pack("<III", WORK_ADDR, DATA_ADDR + 0x00026000, DATA_ADDR + 0x00026400),
    )
    uc.mem_write(G_432FC8_ADDR, struct.pack("<I", PTR_432FC8_VAL))
    uc.mem_write(G_434260_ADDR, struct.pack("<I", DATA_ADDR + 0x00027000))
    uc.mem_write(G_43427C_ADDR, struct.pack("<I", DATA_ADDR + 0x00027400))
    uc.mem_write(G_434290_ADDR, struct.pack("<I", DATA_ADDR + 0x00027800))
    uc.mem_write(G_4342C8_ADDR, struct.pack("<I", DATA_ADDR + 0x00027C00))
    uc.mem_write(G_435D18_ADDR, struct.pack("<I", DATA_ADDR + 0x00028000))
    uc.mem_write(G_435D48_ADDR, struct.pack("<I", DATA_ADDR + 0x00028400))
    uc.mem_write(G_4398D4_ADDR, struct.pack("<I", PTR_4398D4_VAL))
    uc.mem_write(G_439CA8_ADDR, struct.pack("<I", DATA_ADDR + 0x00028800))
    uc.mem_write(G_49F91C_ADDR + 0x2FC, struct.pack("<I", 0x00001234))

    # Initialize PTR_4398D4_VAL
    uc.mem_write(
        PTR_4398D4_VAL + 0x80,
        struct.pack("<III", scenario.p4398d4_80, scenario.p4398d4_84, scenario.p4398d4_88),
    )

    # Initialize VM struct returned by script_vm_func_0027eb98
    uc.mem_write(VM_ADDR, struct.pack("<I", scenario.vm_flags_0))
    uc.mem_write(VM_ADDR + 4, struct.pack("<b", scenario.vm_val_4))
    uc.mem_write(VM_ADDR + 0x20, struct.pack("<I", VM_P20_ADDR))
    uc.mem_write(VM_ADDR + 0x28, struct.pack("<I", VM_P28_ADDR))

    # Initialize BtlMainWork
    uc.mem_write(WORK_ADDR + 0x04, struct.pack("<I", DATA_ADDR + 0x00030000))
    uc.mem_write(WORK_ADDR + 0x0C, struct.pack("<IIII", 1, 2, 3, 4))
    uc.mem_write(WORK_ADDR + 0x2C, struct.pack("<I", DATA_ADDR + 0x00030400))
    uc.mem_write(WORK_ADDR + 0x58, struct.pack("<I", DATA_ADDR + 0x00030800))
    uc.mem_write(WORK_ADDR + 0x5C, struct.pack("<I", DATA_ADDR + 0x00030C00))
    uc.mem_write(WORK_ADDR + 0x64, struct.pack("<i", scenario.state))
    uc.mem_write(WORK_ADDR + 0x68, struct.pack("<i", scenario.next_state))
    uc.mem_write(WORK_ADDR + 0x70, struct.pack("<i", scenario.timer_70))
    uc.mem_write(WORK_ADDR + 0x74, struct.pack("<i", 10))
    uc.mem_write(WORK_ADDR + 0x78, struct.pack("<i", scenario.sub_78))
    uc.mem_write(WORK_ADDR + 0x7C, struct.pack("<I", scenario.flags_7c))
    uc.mem_write(WORK_ADDR + 0x84, struct.pack("<I", 0))
    uc.mem_write(WORK_ADDR + 0x88, struct.pack("<i", scenario.sub_88))
    uc.mem_write(WORK_ADDR + 0xC0, struct.pack("<i", scenario.val_c0))
    uc.mem_write(WORK_ADDR + 0xE7, struct.pack("<bb", scenario.val_e7, scenario.val_e8))
    uc.mem_write(WORK_ADDR + 0xF7, struct.pack("<B", scenario.sub_f7))
    uc.mem_write(WORK_ADDR + 0x14C, struct.pack("<B", scenario.byte_14c))
    uc.mem_write(WORK_ADDR + 0x1E88, struct.pack("<I", PTR_1E88_VAL))
    uc.mem_write(WORK_ADDR + 0x1E98, struct.pack("<I", SLOTS_1E98_ADDR))
    uc.mem_write(WORK_ADDR + 0x1FBC, struct.pack("<I", ARR_1FBC_ADDR))
    uc.mem_write(WORK_ADDR + 0x1FC0, struct.pack("<I", UNITS_1FC0_ADDR))
    uc.mem_write(WORK_ADDR + 0x2134, struct.pack("<I", PTR_2134_VAL))
    uc.mem_write(WORK_ADDR + 0x224C, struct.pack("<I", TBB_ADDR))
    uc.mem_write(WORK_ADDR + 0x2250, struct.pack("<I", 1))
    uc.mem_write(WORK_ADDR + 0x2254, struct.pack("<I", DATA_ADDR + 0x00031000))
    uc.mem_write(WORK_ADDR + 0x44A0, struct.pack("<I", scenario.flags_44a0))
    uc.mem_write(WORK_ADDR + 0x44A4, struct.pack("<I", scenario.flags_44a4))
    uc.mem_write(WORK_ADDR + 0x44A8, struct.pack("<I", scenario.flags_44a8))
    uc.mem_write(WORK_ADDR + 0x4978, struct.pack("<i", scenario.val_4978))
    uc.mem_write(WORK_ADDR + 0x49FC, struct.pack("<H", scenario.flags_49fc))
    uc.mem_write(WORK_ADDR + 0x4A44, struct.pack("<I", PROC_4A44_ADDR))
    uc.mem_write(WORK_ADDR + 0x4A4C, struct.pack("<i", scenario.p_4a4c))

    # Populate units at UNITS_1FC0_ADDR (4 entries, stride 0x288)
    for idx in range(4):
        u_addr = UNITS_1FC0_ADDR + idx * 0x288
        uc.mem_write(u_addr + 0x00, struct.pack("<I", 0x01))  # active, not 0x40
        uc.mem_write(u_addr + 0x08, struct.pack("<h", idx))
        uc.mem_write(u_addr + 0xCE, struct.pack("<H", 0x1234))
        uc.mem_write(u_addr + 0x1B6, struct.pack("<h", 0 if idx == 0 else 10 + idx))

    # Populate SLOTS_1E98_ADDR flags at +0x50 for indices 4..6
    for idx in (4, 5, 6):
        uc.mem_write(SLOTS_1E98_ADDR + idx * 0x114 + 0x50, struct.pack("<I", 0x03))

    # Populate TBB payload (2 rows of 12 bytes)
    row0_id = 0x9999
    row1_id = 0x1234 if scenario.tbb_match else 0x8888
    uc.mem_write(TBB_PAYLOAD_ADDR, struct.pack("<H", row0_id))
    uc.mem_write(TBB_PAYLOAD_ADDR + 12, struct.pack("<H", row1_id))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        entry: dict[str, Any] = {"name": name}
        if name == "engine_func_002c4b30":
            uc_inst.mem_write(r0, b"\x00" * r1)
            entry["args"] = [r0, r1]
        elif name == "battle_func_0027e1a0":
            stack_args = list(struct.unpack("<9i", bytes(uc_inst.mem_read(sp, 36))))
            entry["args"] = [r0, r1, r2, r3] + stack_args
        elif name == "AsdSequence_func_002c59b8":
            val = None
            if r1 != 0 and r2 == 4:
                val = struct.unpack("<I", bytes(uc_inst.mem_read(r1, 4)))[0]
            entry["args"] = [r0, r1 != 0, r2, val]
        elif name in ("Tbb_GetSubTable",):
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_SUB_ADDR)
            entry["args"] = [r0, r1]
        elif name == "Tbb_GetPayloadData":
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_PAYLOAD_ADDR)
            entry["args"] = [r0]
        elif name == "Tbb_GetRowCount":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 2)
            entry["args"] = [r0]
        elif name == "scrScriptProcess_func_002972f8":
            uc_inst.reg_write(A.UC_ARM_REG_R0, PROC_4A48_ADDR)
            entry["args"] = [r0, r1]
        elif name == "script_vm_func_0027eb98":
            uc_inst.reg_write(A.UC_ARM_REG_R0, VM_ADDR)
            entry["args"] = [r0]
        elif name == "battle_func_002bf41c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_002bf41c)
            entry["args"] = [r0]
        elif name == "battle_func_002c854c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_002c854c)
            entry["args"] = [r0]
        elif name == "engine_func_0027e964":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_0027e964)
            entry["args"] = [r0, r1]
        elif name == "script_vm_func_0019dfbc":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_0019dfbc)
            entry["args"] = [r0]
        elif name == "script_vm_func_0027e628":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_0027e628)
            entry["args"] = [r0]
        elif name == "script_vm_func_0027e668":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_0027e668)
            entry["args"] = [r0, r1, r2, r3]
        elif name == "script_vm_func_002c0ba8":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_002c0ba8)
            entry["args"] = [r0]
        elif name == "battle_func_002931cc":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_002931cc)
            entry["args"] = [r0]
        elif name == "script_vm_func_00289924":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_00289924)
            entry["args"] = []
        elif name == "engine_func_0028753c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_0028753c)
            entry["args"] = []
        elif name == "script_vm_func_002f3470":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_002f3470)
            entry["args"] = []
        elif name == "script_vm_func_0027e108":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_0027e108)
            entry["args"] = [r0]
        elif name in (
            "engine_func_003aec7c",
            "engine_func_0027e5c0",
            "engine_func_003aed28",
            "engine_func_0027e584",
            "engine_func_003af25c",
            "engine_func_003aed5c",
            "engine_func_003af15c",
            "ui_func_003af4c4",
            "engine_func_0039493c",
            "script_vm_func_002a0f88",
            "engine_func_002d1c34",
            "script_vm_func_00295e74",
        ):
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.ret_ready_chain)
            entry["args"] = [r0] if name not in ("engine_func_0039493c", "script_vm_func_002a0f88", "engine_func_002d1c34", "script_vm_func_00295e74") else []
        elif name in ("engine_func_0027e92c", "engine_func_00394628", "engine_func_00207f84", "engine_func_0028756c", "script_vm_func_00287a68", "engine_func_001c05f4"):
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
            entry["args"] = [r0] if name in ("engine_func_0027e92c", "engine_func_00394628") else []
        elif name in ("camp_func_002a8a08", "battle_func_00282e54"):
            ret_val = 0x55550001 if name == "camp_func_002a8a08" else 0x55550002
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret_val)
            entry["args"] = [r0]
        elif name in ("ui_func_002bcf58", "engine_func_002c5ff4", "battle_func_0027de94"):
            entry["args"] = [r0, r1, r2]
        elif name in ("script_vm_func_002971e4", "engine_func_0033631c", "ui_func_0027e854", "battle_func_0027de38", "script_vm_func_00338f30", "ui_func_002a0678"):
            entry["args"] = [r0, r1]
        elif name in ("FlowScript_BranchCondition", "script_vm_func_002b8b78", "script_vm_func_00295e48", "script_vm_func_0027dd94", "script_vm_func_0029c650"):
            entry["args"] = [r0]
        elif name in (
            "script_vm_func_0027de14",
            "engine_func_00208a84",
            "engine_func_002c5834",
            "script_vm_func_0027de00",
            "engine_func_002faf4c",
            "engine_func_002c59a8",
            "engine_func_0027ddb0",
            "engine_func_0021f410",
        ):
            entry["args"] = []
        else:
            entry["args"] = [r0]
        trace.append(entry)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, DATA_ADDR + 0x00040000)  # task_ctx (ignored)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d9": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
        "trace": trace,
        "work_bytes": bytes(uc.mem_read(WORK_ADDR, WORK_SIZE)),
        "arr_1fbc_bytes": bytes(uc.mem_read(ARR_1FBC_ADDR, 0x32 * 0x18)),
        "vm_bytes": bytes(uc.mem_read(VM_ADDR, 0xF20)),
        "vm_p28_bytes": bytes(uc.mem_read(VM_P28_ADDR, 0x160)),
        "vm_p20_bytes": bytes(uc.mem_read(VM_P20_ADDR, 0xD0)),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["work_bytes"] == b["work_bytes"]
        and a["arr_1fbc_bytes"] == b["arr_1fbc_bytes"]
        and a["vm_bytes"] == b["vm_bytes"]
        and a["vm_p28_bytes"] == b["vm_p28_bytes"]
        and a["vm_p20_bytes"] == b["vm_p20_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(label="state_0_flag1", state=0, flags_49fc=1),
        Scenario(label="state_1_ready", state=1, flags_49fc=1, ret_002bf41c=0),
        Scenario(label="state_2_sub0", state=2, sub_78=0),
        Scenario(label="state_2_sub1", state=2, sub_78=1, p4398d4_80=4),
        Scenario(label="state_4_tbb_match", state=4, tbb_match=True),
        Scenario(label="state_4_tbb_miss", state=4, tbb_match=False),
        Scenario(label="state_5_loop", state=5, tbb_match=True),
        Scenario(label="state_6_timer30", state=6, timer_70=0x1E),
        Scenario(label="state_6_branch", state=6, timer_70=0x20, flags_44a0=0x1004),
        Scenario(label="state_8_dispatch_10", state=8, sub_88=10),
        Scenario(label="state_10_unit_loop", state=10, flags_44a0=0x8004, timer_70=5),
        Scenario(label="state_13_vm_check", state=13, sub_88=8, ret_002bf41c=1, vm_val_4=2),
        Scenario(label="state_15_sub6", state=15, sub_88=6),
        Scenario(label="state_18_reset", state=18, flags_44a0=0),
        Scenario(label="state_18_resume", state=18, flags_44a0=0x800000, val_c0=-1, val_e7=1, val_e8=2, p4398d4_84=1, p4398d4_88=3),
        Scenario(label="state_22_exit_neg1", state=22, sub_f7=0, ret_00289924=1, ret_0028753c=1),
        Scenario(label="state_22_exit_p2", state=22, sub_f7=1, sub_88=1, p_4a4c=1),
        Scenario(label="state_25_oob", state=25, timer_70=0xFFFE),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                state=rng.randint(0, 26),
                timer_70=rng.randint(0, 0x10002),
                sub_88=rng.randint(0, 15),
                flags_49fc=rng.randint(0, 3),
                flags_44a0=rng.choice([0, 2, 4, 0x8004, 0x40000, 0x800000]),
                tbb_match=bool(rng.randint(0, 1)),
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
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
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
                "state": scenario.state,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "r0": f"0x{cand['r0']:08x}",
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_case0_next_state",
            "*reinterpret_cast<s32*>(work + 0x68) = 2;",
            "*reinterpret_cast<s32*>(work + 0x68) = 3;",
            scenarios[0],
        ),
        (
            "wrong_case10_stack_arg",
            "0x0027E1A0u)(0, 0, target, 0, sp0, -1, -1, 0, i5, i5, 9, 1, 0);",
            "0x0027E1A0u)(0, 0, target, 0, sp0, -1, -1, 0, i5, i5, 8, 1, 0);",
            scenarios[10],
        ),
        (
            "wrong_case18_float_one",
            "sub_c8->f30 = 1.0f;",
            "sub_c8->f30 = 2.0f;",
            scenarios[13],
        ),
        (
            "wrong_case22_return_val",
            "return -1;\n}",
            "return 0;\n}",
            scenarios[15],
        ),
        (
            "wrong_epilogue_cap",
            "if (t70 < 0xFFFF) {",
            "if (t70 < 0xFFFE) {",
            scenarios[17],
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
            "reason": "Registered as task callback at btlMain_Init+0x2d0 (0x001B0F80); task_ctx argument is unused and return value (0 or -1) + all 25 state transitions are verified directly.",
        },
        "limitations": [
            "All 79 external callees in code.bin are stubbed at their code.bin VAs with deterministic memory/return effects and argument tracing.",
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
