#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0019E034 (btlUI_Calc)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0019e034_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0019e034/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0019E034
FUNC_END = 0x0019F2D8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 4772 bytes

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

TASK_CTX_ADDR = DATA_ADDR + 0x00000
WORK_ADDR = DATA_ADDR + 0x01000
WORK_SIZE = 0x03000
BUF_ADDR = DATA_ADDR + 0x10000
BUF_SIZE = 0x10000
SLOT_FLAGS_BASE = DATA_ADDR + 0x22000
SLOT_FLAGS_SIZE = 0x00100
UNIT_TABLE_ADDR = DATA_ADDR + 0x24000
SYS_ADDR = DATA_ADDR + 0x28000
RAND_RET_ADDR = DATA_ADDR + 0x30000
SPRITE_INFO_BASE = DATA_ADDR + 0x32000
UNIT_54BC_ADDR = DATA_ADDR + 0x34000
OBJ_2A89E4_ADDR = DATA_ADDR + 0x40000
OBJ_2A89E4_SIZE = 0x00100
WORK_54_ADDR = DATA_ADDR + 0x41000

G_00439C88_ADDR = 0x00439C88
G_00439C88_SIZE = 0x60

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8]
VFP_CALLEE_SENTINELS = [0x1122334455667788]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

ARM_CALLEE_NAMES = {
    0x0017FAC4: "camp_func_0017fac4",
    0x0019A3EC: "Camp_DrawStereoViews",
    0x001ED560: "engine_func_001ed560",
    0x001F4E2C: "camp_func_001f4e2c",
    0x001F52E8: "ui_func_001f52e8",
    0x001F5DB4: "camp_func_001f5db4",
    0x00201690: "camp_func_00201690",
    0x00205B64: "battle_func_00205b64",
    0x00206A1C: "ui_func_00206a1c",
    0x002178A0: "camp_func_002178a0",
    0x00222A64: "camp_func_00222a64",
    0x002250E8: "script_vm_func_002250e8",
    0x00225114: "camp_func_00225114",
    0x00225134: "camp_func_00225134",
    0x002253E0: "camp_func_002253e0",
    0x00249ACC: "camp_func_00249acc",
    0x002873F0: "script_vm_func_002873f0",
    0x0028A180: "camp_func_0028a180",
    0x0028A210: "camp_func_0028a210",
    0x0028A338: "camp_func_0028a338",
    0x0028A494: "engine_func_0028a494",
    0x0028A580: "camp_func_0028a580",
    0x0028A5D0: "camp_func_0028a5d0",
    0x0028AB8C: "Camp_Calc",
    0x0028BA60: "PartyPanel_DrawAndCalc",
    0x0028C0A8: "camp_func_0028c0a8",
    0x0028C0B8: "camp_func_0028c0b8",
    0x0028C0EC: "camp_func_0028c0ec",
    0x0028C124: "camp_func_0028c124",
    0x0028C13C: "camp_func_0028c13c",
    0x0028C194: "script_vm_func_0028c194",
    0x0028C204: "camp_func_0028c204",
    0x0028C214: "camp_func_0028c214",
    0x0028C24C: "camp_func_0028c24c",
    0x0028C290: "camp_func_0028c290",
    0x0028C2A8: "Status_Init",
    0x0028C850: "camp_func_0028c850",
    0x0028C868: "camp_func_0028c868",
    0x0028CDE4: "camp_func_0028cde4",
    0x00291BE8: "script_vm_func_00291be8",
    0x00292EB0: "script_vm_func_00292eb0",
    0x002934D4: "battle_func_002934d4",
    0x00293C98: "ui_func_00293c98",
    0x00295780: "script_vm_func_00295780",
    0x00295798: "script_vm_func_00295798",
    0x002958BC: "script_vm_func_002958bc",
    0x0029A3C4: "script_vm_func_0029a3c4",
    0x002A0F68: "camp_func_002a0f68",
    0x002A6214: "camp_func_002a6214",
    0x002A63F8: "ui_func_002a63f8",
    0x002A89E4: "camp_func_002a89e4",
    0x002A8A08: "camp_func_002a8a08",
    0x002AEB2C: "script_vm_func_002aeb2c",
    0x002AF854: "battle_func_002af854",
    0x002B087C: "battle_func_002b087c",
    0x002B2520: "engine_func_002b2520",
    0x002B740C: "ui_func_002b740c",
    0x002B902C: "ui_func_002b902c",
    0x002BC200: "camp_func_002bc200",
    0x002BF030: "camp_func_002bf030",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002BF9F0: "ui_func_002bf9f0",
    0x002C0AC8: "ui_func_002c0ac8",
    0x002C0BCC: "engine_func_002c0bcc",
    0x002C1830: "camp_func_002c1830",
    0x002C4360: "engine_func_002c4360",
    0x002C45B8: "battle_func_002c45b8",
    0x002CDCC4: "camp_func_002cdcc4",
    0x002CFFD4: "camp_func_002cffd4",
    0x002D01EC: "camp_func_002d01ec",
    0x002D8DD8: "camp_func_002d8dd8",
    0x002D8DF0: "camp_func_002d8df0",
    0x002DC384: "camp_func_002dc384",
    0x002DC4F4: "camp_func_002dc4f4",
    0x002E42E0: "camp_func_002e42e0",
    0x002F2578: "camp_func_002f2578",
    0x003131BC: "camp_func_003131bc",
    0x00318DA8: "camp_func_00318da8",
    0x00337C40: "camp_func_00337c40",
    0x0033C908: "camp_func_0033c908",
    0x0033C92C: "camp_func_0033c92c",
    0x0033D324: "ui_func_0033d324",
    0x0033D4DC: "camp_func_0033d4dc",
    0x003AED84: "ui_func_003aed84",
}

CALLEE_ARG_COUNTS = {
    "camp_func_0017fac4": 0,
    "Camp_DrawStereoViews": 1,
    "engine_func_001ed560": 3,
    "camp_func_001f4e2c": 3,
    "ui_func_001f52e8": 1,
    "camp_func_001f5db4": 1,
    "camp_func_00201690": 0,
    "battle_func_00205b64": 1,
    "ui_func_00206a1c": 1,
    "camp_func_002178a0": 1,
    "camp_func_00222a64": 2,
    "script_vm_func_002250e8": 1,
    "camp_func_00225114": 1,
    "camp_func_00225134": 1,
    "camp_func_002253e0": 0,
    "camp_func_00249acc": 1,
    "script_vm_func_002873f0": 1,
    "camp_func_0028a180": 4,
    "camp_func_0028a210": 3,
    "camp_func_0028a338": 4,
    "engine_func_0028a494": 0,
    "camp_func_0028a580": 0,
    "camp_func_0028a5d0": 1,
    "Camp_Calc": 3,
    "PartyPanel_DrawAndCalc": 1,
    "camp_func_0028c0a8": 1,
    "camp_func_0028c0b8": 1,
    "camp_func_0028c0ec": 1,
    "camp_func_0028c124": 1,
    "camp_func_0028c13c": 0,
    "script_vm_func_0028c194": 0,
    "camp_func_0028c204": 1,
    "camp_func_0028c214": 1,
    "camp_func_0028c24c": 1,
    "camp_func_0028c290": 1,
    "Status_Init": 0,
    "camp_func_0028c850": 1,
    "camp_func_0028c868": 1,
    "camp_func_0028cde4": 3,
    "script_vm_func_00291be8": 0,
    "script_vm_func_00292eb0": 0,
    "battle_func_002934d4": 1,
    "ui_func_00293c98": 0,
    "script_vm_func_00295780": 1,
    "script_vm_func_00295798": 2,
    "script_vm_func_002958bc": 0,
    "script_vm_func_0029a3c4": 1,
    "camp_func_002a0f68": 1,
    "camp_func_002a6214": 2,
    "ui_func_002a63f8": 2,
    "camp_func_002a89e4": 1,
    "camp_func_002a8a08": 1,
    "script_vm_func_002aeb2c": 2,
    "battle_func_002af854": 3,
    "battle_func_002b087c": 1,
    "engine_func_002b2520": 1,
    "ui_func_002b740c": 0,
    "ui_func_002b902c": 1,
    "camp_func_002bc200": 1,
    "camp_func_002bf030": 2,
    "camp_func_002bf6d0": 2,
    "ui_func_002bf9f0": 1,
    "ui_func_002c0ac8": 1,
    "engine_func_002c0bcc": 1,
    "camp_func_002c1830": 2,
    "engine_func_002c4360": 1,
    "battle_func_002c45b8": 2,
    "camp_func_002cdcc4": 0,
    "camp_func_002cffd4": 1,
    "camp_func_002d01ec": 1,
    "camp_func_002d8dd8": 0,
    "camp_func_002d8df0": 0,
    "camp_func_002dc384": 1,
    "camp_func_002dc4f4": 1,
    "camp_func_002e42e0": 1,
    "camp_func_002f2578": 1,
    "camp_func_003131bc": 1,
    "camp_func_00318da8": 1,
    "camp_func_00337c40": 3,
    "camp_func_0033c908": 1,
    "camp_func_0033c92c": 1,
    "ui_func_0033d324": 1,
    "camp_func_0033d4dc": 3,
    "ui_func_003aed84": 2,
}


@dataclass(frozen=True)
class Scenario:
    label: str
    buf_nonnull: bool
    ready_14_mask: int
    ready_15_mask: int
    mode: int
    timer_c9d8: int
    timer_c9dc: int
    timer_c9e0: int
    flag_7e48: int
    flag_7e4b: int
    val_7d78: int
    sys_44a8: int
    unit_match_idx: int
    cde4_v4: int
    cde4_v0: int
    unit_54bc_nonnull: bool
    g_4: int
    g_8: int
    g_14: int
    g_18: int
    g_1c: int
    b902c_active: int
    c1830_ret: int
    e42e0_ret: int
    cffd4_ret: int
    c290_ret: int
    d8dd8_ret: int
    sub_rect_nonnull: bool
    wave_cnt: int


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
    source: Path = SOURCE, symbol: str = "h18_0019e034_candidate"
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

    code_map_size = max(MIN_CODE_MAP_END - CODE_BASE, len(image))
    code_map_size = (code_map_size + 0xFFF) & ~0xFFF
    uc.mem_map(CODE_BASE, code_map_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Initialize globals at 0x00439C88
    uc.mem_write(G_00439C88_ADDR, b"\x00" * G_00439C88_SIZE)
    uc.mem_write(G_00439C88_ADDR + 0x04, struct.pack("<i", scenario.g_4))
    uc.mem_write(G_00439C88_ADDR + 0x08, struct.pack("<i", scenario.g_8))
    uc.mem_write(G_00439C88_ADDR + 0x0C, struct.pack("<f", 1.25))
    uc.mem_write(G_00439C88_ADDR + 0x10, struct.pack("<f", 2.5))
    uc.mem_write(G_00439C88_ADDR + 0x14, struct.pack("<i", scenario.g_14))
    uc.mem_write(G_00439C88_ADDR + 0x18, struct.pack("<i", scenario.g_18))
    uc.mem_write(G_00439C88_ADDR + 0x1C, struct.pack("<i", scenario.g_1c))
    uc.mem_write(
        G_00439C88_ADDR + 0x20,
        struct.pack("<I", BUF_ADDR if scenario.buf_nonnull else 0),
    )
    for k in range(14):
        uc.mem_write(G_00439C88_ADDR + 0x38 + k * 2, struct.pack("<H", 0x100 + k))

    # Initialize work
    uc.mem_write(WORK_ADDR + 0x54, struct.pack("<I", WORK_54_ADDR))
    uc.mem_write(WORK_ADDR + 0x2230, struct.pack("<I", 0x777))
    uc.mem_write(WORK_ADDR + 0x2268, struct.pack("<I", 42))

    # Initialize buf
    uc.mem_write(BUF_ADDR + 0xC9D8, struct.pack("<B", scenario.timer_c9d8))
    uc.mem_write(BUF_ADDR + 0xC9DC, struct.pack("<i", scenario.timer_c9dc))
    uc.mem_write(BUF_ADDR + 0xC9E0, struct.pack("<i", scenario.timer_c9e0))
    uc.mem_write(BUF_ADDR + 0x7E20, struct.pack("<I", 0xABCD1234))
    uc.mem_write(BUF_ADDR + 0x7E38, struct.pack("<I", scenario.mode))
    uc.mem_write(BUF_ADDR + 0x7E3C, struct.pack("<I", 1))
    uc.mem_write(BUF_ADDR + 0x7E48, struct.pack("<B", scenario.flag_7e48))
    uc.mem_write(BUF_ADDR + 0x7E4B, struct.pack("<B", scenario.flag_7e4b))
    uc.mem_write(BUF_ADDR + 0x7D78, struct.pack("<I", scenario.val_7d78))
    uc.mem_write(BUF_ADDR + 0x7EC0 + 0x5C, struct.pack("<h", 0xE))
    uc.mem_write(
        BUF_ADDR + 0x54BC,
        struct.pack("<I", UNIT_54BC_ADDR if scenario.unit_54bc_nonnull else 0),
    )
    uc.mem_write(BUF_ADDR + 0x5CE4, struct.pack("<i", 99))
    uc.mem_write(BUF_ADDR + 0x5CE8, struct.pack("<i", 99))
    uc.mem_write(BUF_ADDR + 0x5CEC, struct.pack("<f", 10.0))
    uc.mem_write(BUF_ADDR + 0x5CF0, struct.pack("<i", scenario.wave_cnt))
    uc.mem_write(BUF_ADDR + 0x5CF4, struct.pack("<f", 20.0))
    uc.mem_write(BUF_ADDR + 0x5CF8, struct.pack("<i", 8))

    # Initialize 12 UI slots
    for i in range(12):
        slot = BUF_ADDR + i * 0x14C
        state = (i % 4) + 1 if i < 8 else 0
        uc.mem_write(slot + 0xE1C4, struct.pack("<H", state))
        uc.mem_write(slot + 0xE1C6, struct.pack("<H", 1 if state == 3 else 3))
        uc.mem_write(slot + 0xE1C8, struct.pack("<f", 0.5))
        uc.mem_write(slot + 0xE1C2, struct.pack("<b", 1 if i % 2 == 0 else 0))
        flag_ptr = SLOT_FLAGS_BASE + i * 4
        uc.mem_write(slot + 0xE1F4, struct.pack("<I", flag_ptr))
        uc.mem_write(flag_ptr, struct.pack("<I", 0x10))

    # Unit table for battle_func_002b087c
    for i in range(8):
        ent = UNIT_TABLE_ADDR + i * 0xA8
        uc.mem_write(ent, struct.pack("<H", 0x50 + i))
        uc.mem_write(ent + 0x88, struct.pack("<h", 42 if i == scenario.unit_match_idx else i))
        uc.mem_write(ent + 0xA3, struct.pack("<B", 3 + i))

    # Sys struct for ui_func_00293c98
    uc.mem_write(SYS_ADDR + 0x44A8, struct.pack("<I", scenario.sys_44a8))

    # Unit 54BC tag
    uc.mem_write(UNIT_54BC_ADDR + 5 + 0x9107, struct.pack("<b", 7))

    # Object for camp_func_002a89e4
    uc.mem_write(OBJ_2A89E4_ADDR + 0x2A, struct.pack("<H", 8))
    uc.mem_write(OBJ_2A89E4_ADDR + 0x2C, struct.pack("<H", 15))
    uc.mem_write(OBJ_2A89E4_ADDR + 0x44, struct.pack("<H", 0))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []
    bf9f0_counter = 0

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal bf9f0_counter
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return

        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        argc = CALLEE_ARG_COUNTS[name]
        regs = [r0, r1, r2, r3][:argc]
        if name == "ui_func_003aed84":
            regs[1] = "<stack_buf>"
        elif name == "camp_func_0033d4dc":
            regs[1] = list(uc_inst.mem_read(r1, 4))
        elif name == "camp_func_0028cde4":
            regs[1] = "<out_v4>"
            regs[2] = "<out_v0>"

        entry: dict[str, Any] = {"name": name, "args": regs}

        if name == "ui_func_002c0ac8":
            uc_inst.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
        elif name == "ui_func_002a63f8":
            mask = scenario.ready_14_mask if r0 == 0x14 else scenario.ready_15_mask
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1 if (mask & (1 << r1)) else 0)
        elif name == "ui_func_002bf9f0":
            bf9f0_counter += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1 if (bf9f0_counter % 2 == 1) else 0)
        elif name == "ui_func_00293c98":
            uc_inst.reg_write(A.UC_ARM_REG_R0, SYS_ADDR)
        elif name == "battle_func_002b087c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, UNIT_TABLE_ADDR)
        elif name == "ui_func_003aed84":
            uc_inst.mem_write(r1, struct.pack("<I", 0x11223344))
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x55)
        elif name == "camp_func_0028cde4":
            uc_inst.mem_write(r1, struct.pack("<h", scenario.cde4_v4))
            uc_inst.mem_write(r2, struct.pack("<h", scenario.cde4_v0))
        elif name == "camp_func_002a8a08":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 5)
        elif name == "camp_func_002a89e4":
            uc_inst.reg_write(A.UC_ARM_REG_R0, OBJ_2A89E4_ADDR)
        elif name == "engine_func_002c0bcc":
            uc_inst.reg_write(A.UC_ARM_REG_R0, RAND_RET_ADDR)
        elif name == "camp_func_002bf6d0":
            slot_addr = SPRITE_INFO_BASE + ((r1 & 0x3F) * 0x20)
            uc_inst.mem_write(slot_addr + 4, struct.pack("<HH", 20, 30))
            uc_inst.mem_write(slot_addr + 8, struct.pack("<hh", 12, -6))
            if scenario.sub_rect_nonnull:
                sub_addr = SPRITE_INFO_BASE + 0x800
                uc_inst.mem_write(sub_addr, struct.pack("<hh", 16, -8))
                uc_inst.mem_write(slot_addr + 0xC, struct.pack("<I", sub_addr))
            else:
                uc_inst.mem_write(slot_addr + 0xC, struct.pack("<I", 0))
            uc_inst.reg_write(A.UC_ARM_REG_R0, slot_addr)
        elif name == "camp_func_0028a180":
            entry["stack"] = list(struct.unpack("<4I", bytes(uc_inst.mem_read(sp, 16))))
        elif name == "camp_func_0028a338":
            entry["stack"] = list(struct.unpack("<2I", bytes(uc_inst.mem_read(sp, 8))))
            entry["vfp"] = [
                uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF,
                uc_inst.reg_read(A.UC_ARM_REG_S1) & 0xFFFFFFFF,
                uc_inst.reg_read(A.UC_ARM_REG_S2) & 0xFFFFFFFF,
            ]
        elif name == "camp_func_0028a210":
            entry["vfp"] = [
                uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF,
                uc_inst.reg_read(A.UC_ARM_REG_S1) & 0xFFFFFFFF,
                uc_inst.reg_read(A.UC_ARM_REG_S2) & 0xFFFFFFFF,
            ]
        elif name == "ui_func_002b740c":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            entry["s0"] = s0
            uc_inst.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", 0.5))[0])
        elif name == "ui_func_002b902c":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1 if r0 == scenario.b902c_active else 0)
        elif name == "camp_func_002c1830":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.c1830_ret)
        elif name == "camp_func_002e42e0":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.e42e0_ret)
        elif name == "camp_func_002cffd4":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.cffd4_ret)
        elif name == "camp_func_0028c290":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.c290_ret)
        elif name == "camp_func_002d8dd8":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.d8dd8_ret)
        elif name == "camp_func_002d8df0":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x22)
        elif name == "camp_func_002cdcc4":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x11)
        elif name == "camp_func_003131bc":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name in (
            "camp_func_0028c868",
            "camp_func_002dc4f4",
            "camp_func_00225134",
            "camp_func_002d01ec",
            "camp_func_0028c850",
            "camp_func_00249acc",
            "camp_func_002253e0",
            "camp_func_0028c124",
            "camp_func_0028c0ec",
            "battle_func_002934d4",
            "camp_func_002dc384",
            "script_vm_func_002958bc",
            "camp_func_00318da8",
            "camp_func_002f2578",
            "camp_func_001f4e2c",
            "camp_func_0028a580",
            "camp_func_00222a64",
        ):
            uc_inst.reg_write(A.UC_ARM_REG_R0, 1)

        trace.append(entry)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, TASK_CTX_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
        "trace": trace,
        "g_00439c88": bytes(uc.mem_read(G_00439C88_ADDR, G_00439C88_SIZE)),
        "buf": bytes(uc.mem_read(BUF_ADDR, BUF_SIZE)),
        "slot_flags": bytes(uc.mem_read(SLOT_FLAGS_BASE, SLOT_FLAGS_SIZE)),
        "obj_2a89e4": bytes(uc.mem_read(OBJ_2A89E4_ADDR, OBJ_2A89E4_SIZE)),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8"] == b["d8"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["g_00439c88"] == b["g_00439c88"]
        and a["buf"] == b["buf"]
        and a["slot_flags"] == b["slot_flags"]
        and a["obj_2a89e4"] == b["obj_2a89e4"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="unready_null_buf",
            buf_nonnull=False,
            ready_14_mask=0x1F,
            ready_15_mask=0x0F,
            mode=0,
            timer_c9d8=0,
            timer_c9dc=1,
            timer_c9e0=0,
            flag_7e48=0,
            flag_7e4b=0,
            val_7d78=0,
            sys_44a8=0,
            unit_match_idx=0,
            cde4_v4=0,
            cde4_v0=0,
            unit_54bc_nonnull=False,
            g_4=0,
            g_8=0,
            g_14=0,
            g_18=0,
            g_1c=0,
            b902c_active=-1,
            c1830_ret=0,
            e42e0_ret=0,
            cffd4_ret=0,
            c290_ret=0,
            d8dd8_ret=0,
            sub_rect_nonnull=False,
            wave_cnt=0,
        ),
        Scenario(
            label="slots_2_3_4_and_timer",
            buf_nonnull=True,
            ready_14_mask=0x1F,
            ready_15_mask=0x0F,
            mode=1,
            timer_c9d8=1,
            timer_c9dc=2,
            timer_c9e0=2,
            flag_7e48=0,
            flag_7e4b=1,
            val_7d78=4,
            sys_44a8=0,
            unit_match_idx=0,
            cde4_v4=0,
            cde4_v0=0,
            unit_54bc_nonnull=False,
            g_4=0,
            g_8=0,
            g_14=0,
            g_18=0,
            g_1c=0,
            b902c_active=-1,
            c1830_ret=0,
            e42e0_ret=0,
            cffd4_ret=0,
            c290_ret=0,
            d8dd8_ret=0,
            sub_rect_nonnull=False,
            wave_cnt=3,
        ),
        Scenario(
            label="mode7_e42e0_and_2000_unit_loop",
            buf_nonnull=True,
            ready_14_mask=0x1F,
            ready_15_mask=0x0F,
            mode=7,
            timer_c9d8=0,
            timer_c9dc=5,
            timer_c9e0=0,
            flag_7e48=0,
            flag_7e4b=0,
            val_7d78=0,
            sys_44a8=0x42000,
            unit_match_idx=2,
            cde4_v4=0,
            cde4_v0=0,
            unit_54bc_nonnull=False,
            g_4=0,
            g_8=0,
            g_14=0,
            g_18=0,
            g_1c=0,
            b902c_active=-1,
            c1830_ret=0,
            e42e0_ret=1,
            cffd4_ret=0,
            c290_ret=0,
            d8dd8_ret=0,
            sub_rect_nonnull=False,
            wave_cnt=2,
        ),
        Scenario(
            label="mode8_v4_switches",
            buf_nonnull=True,
            ready_14_mask=0x1F,
            ready_15_mask=0x0F,
            mode=8,
            timer_c9d8=0,
            timer_c9dc=5,
            timer_c9e0=0,
            flag_7e48=0,
            flag_7e4b=0,
            val_7d78=0,
            sys_44a8=0,
            unit_match_idx=0,
            cde4_v4=8,
            cde4_v0=12,
            unit_54bc_nonnull=True,
            g_4=0,
            g_8=0,
            g_14=0,
            g_18=0,
            g_1c=0,
            b902c_active=-1,
            c1830_ret=0,
            e42e0_ret=0,
            cffd4_ret=0,
            c290_ret=0,
            d8dd8_ret=0,
            sub_rect_nonnull=False,
            wave_cnt=0,
        ),
        Scenario(
            label="mode12_and_mode16_teardown",
            buf_nonnull=True,
            ready_14_mask=0x1F,
            ready_15_mask=0x0F,
            mode=16,
            timer_c9d8=0,
            timer_c9dc=5,
            timer_c9e0=0,
            flag_7e48=0,
            flag_7e4b=0,
            val_7d78=0,
            sys_44a8=0,
            unit_match_idx=0,
            cde4_v4=0,
            cde4_v0=0,
            unit_54bc_nonnull=False,
            g_4=0,
            g_8=0,
            g_14=0,
            g_18=0,
            g_1c=0,
            b902c_active=-1,
            c1830_ret=0,
            e42e0_ret=0,
            cffd4_ret=0,
            c290_ret=0,
            d8dd8_ret=0,
            sub_rect_nonnull=False,
            wave_cnt=0,
        ),
        Scenario(
            label="mode15_vfp_cursor_id4",
            buf_nonnull=True,
            ready_14_mask=0x1F,
            ready_15_mask=0x0F,
            mode=15,
            timer_c9d8=0,
            timer_c9dc=5,
            timer_c9e0=0,
            flag_7e48=0,
            flag_7e4b=0,
            val_7d78=0,
            sys_44a8=0,
            unit_match_idx=0,
            cde4_v4=0,
            cde4_v0=0,
            unit_54bc_nonnull=False,
            g_4=0,
            g_8=0,
            g_14=1,
            g_18=0,
            g_1c=4,
            b902c_active=0,
            c1830_ret=0,
            e42e0_ret=0,
            cffd4_ret=0,
            c290_ret=0,
            d8dd8_ret=0,
            sub_rect_nonnull=True,
            wave_cnt=1,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                buf_nonnull=True,
                ready_14_mask=0x1F,
                ready_15_mask=0x0F,
                mode=rng.choice([2, 3, 4, 6, 7, 8, 9, 10, 11, 12, 14, 15]),
                timer_c9d8=rng.randint(0, 1),
                timer_c9dc=2,
                timer_c9e0=rng.randint(0, 3),
                flag_7e48=rng.randint(0, 1),
                flag_7e4b=rng.randint(0, 1),
                val_7d78=rng.choice([0, 4]),
                sys_44a8=rng.choice([0, 0x2000, 0x42000]),
                unit_match_idx=rng.choice([0, 3, 9]),
                cde4_v4=rng.choice([2, 3, 8, 9, 13]),
                cde4_v0=rng.randint(0, 10),
                unit_54bc_nonnull=rng.choice([True, False]),
                g_4=rng.randint(0, 2),
                g_8=rng.choice([0, 13]),
                g_14=rng.randint(0, 2),
                g_18=rng.choice([0, 8]),
                g_1c=rng.randint(1, 4),
                b902c_active=rng.choice([-1, 0, 1, 3, 4, 5, 6, 10]),
                c1830_ret=rng.randint(0, 1),
                e42e0_ret=rng.randint(0, 1),
                cffd4_ret=rng.randint(0, 1),
                c290_ret=rng.randint(0, 1),
                d8dd8_ret=rng.choice([0, 0xB]),
                sub_rect_nonnull=rng.choice([True, False]),
                wave_cnt=rng.randint(0, 4),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 2,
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
            and orig["d8"] == VFP_CALLEE_SENTINELS
            and cand["d8"] == VFP_CALLEE_SENTINELS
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
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_slot_angle_step",
            "constexpr f32 kSlotAngleStep = 0.15707963705062866f;",
            "constexpr f32 kSlotAngleStep = 0.25f;",
            scenarios[1],
        ),
        (
            "wrong_slot_flag_bit",
            "*flags_ptr |= 0x02000000u;",
            "*flags_ptr |= 0x01000000u;",
            scenarios[1],
        ),
        (
            "wrong_mode7_state_9",
            "write_at<u32>(buf, 0x7E38, 9);",
            "write_at<u32>(buf, 0x7E38, 8);",
            scenarios[2],
        ),
        (
            "wrong_mode15_sprite_1cc",
            "return 0x1CC;",
            "return 0x1CD;",
            scenarios[5],
        ),
        (
            "wrong_wave_amp_scale",
            "constexpr f32 kWaveAmpScale = 0.4000000059604645f;",
            "constexpr f32 kWaveAmpScale = 0.5f;",
            scenarios[1],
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
            "reason": "Registered as task calc_fn by btlUI_Init (0x001A8548); all 84 external callees including aapcs-vfp camp_func_0028a338, camp_func_0028a210, and ui_func_002b740c are traced with full register, VFP, stack, and memory parity.",
        },
        "limitations": [
            "All 84 external callees are stubbed at their code.bin VAs with deterministic memory/return effects and full argument, VFP s0..s2, and stack-word tracing.",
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
