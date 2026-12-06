#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002553EC (battle_func_002553ec)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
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
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002553ec_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002553ec-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002553EC
FUNC_END = 0x00256020
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 3124 bytes

BSS_BASE = 0x00400000
BSS_SIZE = 0x00080000

INJECT_ADDR = 0x00500000
INJECT_SIZE = 0x00010000
RODATA_ADDR = 0x00520000
RODATA_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
UI_ADDR = DATA_ADDR + 0x0000
UNIT_TABLE_ADDR = DATA_ADDR + 0x4000
ATTACK_ADDR = DATA_ADDR + 0xC000
ACTOR_ADDR = DATA_ADDR + 0xC200
ACTION_MGR_ADDR = DATA_ADDR + 0xD000
ACTION_POOL_ADDR = DATA_ADDR + 0xE000
SCRIPT_VM_CTX_ADDR = DATA_ADDR + 0x20000
SCRIPT_SLOT_ADDR = DATA_ADDR + 0x21000
BATTLE_GLOBAL_ADDR = DATA_ADDR + 0x22000
EFFECT_ARG_ADDR = DATA_ADDR + 0x26000
LANE_TABLE_ADDR = DATA_ADDR + 0x27000

UNIT_STRIDE = 0x114
ACTION_STRIDE = 0x60

# Pinned global addresses in code.bin
GLOBAL_ACTION_MGR_SLOT = 0x00434290
GLOBAL_SCRIPT_VM_SLOT = 0x0043427C
GLOBAL_BATTLE_GLOBAL_SLOT = 0x00435D18
GLOBAL_EFFECT_ROWS_ADDR = 0x00439960

# External callees
CALLEE_ADDRS: dict[str, int] = {
    "battle_func_0022686c": 0x0022686C,
    "battle_func_00226948": 0x00226948,
    "battle_func_00226a60": 0x00226A60,
    "btlActionReflect_func_00226b2c": 0x00226B2C,
    "battle_func_00250800": 0x00250800,
    "script_vm_func_00255318": 0x00255318,
    "script_vm_func_00255398": 0x00255398,
    "ui_func_0027dca0": 0x0027DCA0,
    "ui_func_0027dd20": 0x0027DD20,
    "script_vm_func_0027eb98": 0x0027EB98,
    "ui_func_00282b94": 0x00282B94,
    "battle_func_002934d4": 0x002934D4,
    "ui_func_00293c98": 0x00293C98,
    "camp_func_0029c0fc": 0x0029C0FC,
    "camp_func_002b7f08": 0x002B7F0A,  # Thumb
    "battle_func_003bd310": 0x003BD310,
    "battle_func_003de10c": 0x003DE10C,
}
THUMB_CALLEES = {"camp_func_002b7f08"}
ADDR_TO_NAME = {addr: name for name, addr in CALLEE_ADDRS.items()}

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
VFP_SENTINELS = [0x4008112233445500 + i for i in range(8)]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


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
            if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                if s_name not in CALLEE_ADDRS:
                    raise ValueError(f"unexpected external call {s_name!r} at 0x{r_off:x}")
                callee_addr = CALLEE_ADDRS[s_name]
                insn = struct.unpack_from("<I", mutable, r_off)[0]
                pc = target_addr + r_off + 8
                disp = callee_addr - pc
                if disp < -0x02000000 or disp >= 0x02000000:
                    raise ValueError(f"branch out of range to {s_name} at 0x{r_off:x}: {disp:#x}")
                imm24 = (disp >> 2) & 0x00FFFFFF
                if s_name in THUMB_CALLEES:
                    h_bit = (callee_addr >> 1) & 1
                    patched = 0xFA000000 | (h_bit << 24) | imm24
                else:
                    patched = (insn & 0xFF000000) | imm24
                struct.pack_into("<I", mutable, r_off, patched)
            elif r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                if sec_name == ".text" or s_name == ".text":
                    sym_base = target_addr + s_val
                elif s_shndx in rodata_map:
                    sym_base = rodata_addr + rodata_map[s_shndx] + s_val
                else:
                    raise ValueError(
                        f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                    )
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_002553ec_candidate"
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


def init_unit_record(
    buf: bytearray,
    offset: int,
    flags_50: int,
    offset_5c: int,
    id_62: int,
    flags_f8: int,
) -> None:
    struct.pack_into("<I", buf, offset + 0x50, flags_50 & 0xFFFFFFFF)
    struct.pack_into("<i", buf, offset + 0x5C, offset_5c)
    struct.pack_into("<h", buf, offset + 0x62, id_62)
    struct.pack_into("<I", buf, offset + 0xF8, flags_f8 & 0xFFFFFFFF)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    case_cfg: dict[str, Any],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    code_end = CODE_BASE + code_size
    if code_end < BSS_BASE + BSS_SIZE:
        bss_start = max(BSS_BASE, code_end)
        uc.mem_map(bss_start, (BSS_BASE + BSS_SIZE) - bss_start, unicorn.UC_PROT_ALL)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Pin globals
    uc.mem_write(GLOBAL_ACTION_MGR_SLOT, struct.pack("<I", ACTION_MGR_ADDR))
    uc.mem_write(GLOBAL_SCRIPT_VM_SLOT, struct.pack("<I", SCRIPT_VM_CTX_ADDR))
    uc.mem_write(GLOBAL_BATTLE_GLOBAL_SLOT, struct.pack("<I", BATTLE_GLOBAL_ADDR))

    effect_rows = bytearray(16 * 12)
    for idx in range(16):
        struct.pack_into("<H", effect_rows, idx * 12 + 0x0A, (idx + 1) * 10)
    uc.mem_write(GLOBAL_EFFECT_ROWS_ADDR, bytes(effect_rows))

    # UI context
    ui_buf = bytearray(0x4000)
    struct.pack_into("<h", ui_buf, 0x1E84, case_cfg["ui_raw_1e84"])
    struct.pack_into("<I", ui_buf, 0x1E98, UNIT_TABLE_ADDR)
    ui_buf[0x2F04] = case_cfg["ui_speed_byte"] & 0xFF
    uc.mem_write(UI_ADDR, bytes(ui_buf))

    # Unit table (0x6D entries)
    unit_buf = bytearray(0x6D * UNIT_STRIDE)
    for idx, u in enumerate(case_cfg["units"]):
        init_unit_record(
            unit_buf,
            idx * UNIT_STRIDE,
            u["flags_50"],
            u["offset_5c"],
            u["id_62"],
            u["flags_f8"],
        )
    uc.mem_write(UNIT_TABLE_ADDR, bytes(unit_buf))

    # Attack record
    atk = case_cfg["attack"]
    atk_buf = bytearray(UNIT_STRIDE)
    init_unit_record(
        atk_buf, 0, atk["flags_50"], atk["offset_5c"], atk["id_62"], atk["flags_f8"]
    )
    uc.mem_write(ATTACK_ADDR, bytes(atk_buf))

    # Effect arg flags + Lane table
    uc.mem_write(EFFECT_ARG_ADDR, struct.pack("<I", case_cfg["effect_flags"]))
    lane_buf = bytearray(0x60)
    for idx in range(16):
        struct.pack_into("<h", lane_buf, idx * 4 + 0x0C, 300 + idx * 7)
    uc.mem_write(LANE_TABLE_ADDR, bytes(lane_buf))

    # Stub instructions at callee VAs
    for name, addr in CALLEE_ADDRS.items():
        uc.mem_write(addr, BX_LR_THUMB if name in THUMB_CALLEES else BX_LR_ARM)

    action_cursor = ACTION_POOL_ADDR
    actions_emitted: list[int] = []
    trace: list[dict[str, Any]] = []

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal action_cursor
        name = ADDR_TO_NAME.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)

        event: dict[str, Any] = {"name": name}
        if name == "ui_func_00293c98":
            event["args"] = []
            uc_inst.reg_write(A.UC_ARM_REG_R0, UI_ADDR)
        elif name == "ui_func_00282b94":
            event["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, EFFECT_ARG_ADDR if case_cfg["has_effect_arg"] else 0)
        elif name == "script_vm_func_00255318":
            event["args"] = [r0, r1, r2, r3]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "script_vm_func_00255398":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, (r0 & 0xFFFF) + 10)
        elif name == "battle_func_003de10c":
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            event["args"] = [r0, r1, r2, r3, s0, s1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "btlActionReflect_func_00226b2c":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            node_addr = action_cursor
            action_cursor += ACTION_STRIDE
            actions_emitted.append(node_addr)
            event["args"] = [r0, r1, r2, r3, s0]
            event["_node_addr"] = node_addr
            head = struct.unpack("<I", bytes(uc_inst.mem_read(ACTION_MGR_ADDR + 0x08, 4)))[0]
            uc_inst.mem_write(node_addr + 0x08, struct.pack("<II", r3, head))
            uc_inst.mem_write(ACTION_MGR_ADDR + 0x08, struct.pack("<I", node_addr))
            uc_inst.reg_write(A.UC_ARM_REG_R0, node_addr)
        elif name == "battle_func_003bd310":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0 if r0 == 0xDEAD0000 else 1)
        elif name == "script_vm_func_0027eb98":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, SCRIPT_SLOT_ADDR)
        elif name == "camp_func_002b7f08":
            event["args"] = [
                "<stack>" if STACK_ADDR <= r0 < STACK_ADDR + STACK_SIZE else r0,
                r1,
                r2,
                r3,
            ]
            if r1 > 1 and r2 == 4:
                raw = bytes(uc_inst.mem_read(r0, r1 * 4))
                ptrs = list(struct.unpack(f"<{r1}I", raw))
                ptrs.reverse()
                uc_inst.mem_write(r0, struct.pack(f"<{r1}I", *ptrs))
        elif name == "battle_func_00226948":
            event["args"] = [r0, r1, r2]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "battle_func_0022686c":
            event["args"] = [r0, r1, r2, r3]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "ui_func_0027dca0":
            event["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, LANE_TABLE_ADDR)
        elif name == "ui_func_0027dd20":
            event["args"] = [r0, r1]
            idx = (r1 - UNIT_TABLE_ADDR) // UNIT_STRIDE
            uc_inst.reg_write(A.UC_ARM_REG_R0, (idx % 3) - 1 & 0xFFFFFFFF)
        elif name == "battle_func_002934d4":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, case_cfg["ret_2934d4"])
        elif name == "battle_func_00250800":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            event["args"] = [r0, r1, r2, r3, s0, s1, s2]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "battle_func_00226a60":
            s0, s1, s2, s3, s4 = struct.unpack("<IIIII", bytes(uc_inst.mem_read(sp, 20)))
            event["args"] = [r0, r1, r2, r3, s0, s1, s2, s3, s4]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "camp_func_0029c0fc":
            event["args"] = [r0, r1]

        trace.append(event)

    for name, addr in CALLEE_ADDRS.items():
        base_addr = addr & ~1
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=base_addr, end=base_addr)

    # Set up 25 args: r0..r3 + 21 stack words [sp+0x00..0x50]
    args25 = case_cfg["args25"]
    uc.reg_write(A.UC_ARM_REG_R0, args25[0] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, args25[1] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, args25[2] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, args25[3] & 0xFFFFFFFF)
    stack_args = struct.pack("<21I", *[w & 0xFFFFFFFF for w in args25[4:]])
    uc.mem_write(SP_INIT, stack_args)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=500000)

    r0 = uc.reg_read(A.UC_ARM_REG_R0)
    r4_r11 = [uc.reg_read(reg) for reg in CALLEE_REGS]
    d8_d15 = [uc.reg_read(reg) for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP)
    pc_end = uc.reg_read(A.UC_ARM_REG_PC)

    # Collect observable memory effects
    for ev in trace:
        node_addr = ev.pop("_node_addr", None)
        if node_addr is not None:
            kind = uc.mem_read(node_addr + 0x04, 1)[0]
            if kind in (0x06, 0x07, 0x13, 0x17, 0x1B, 0x1C, 0x25):
                ev["args"][4] = "<stale_sp>"
    action_records = [
        bytes(uc.mem_read(addr, ACTION_STRIDE)).hex() for addr in actions_emitted
    ]
    unit_flags_f8 = [
        struct.unpack("<I", bytes(uc.mem_read(UNIT_TABLE_ADDR + i * UNIT_STRIDE + 0xF8, 4)))[0]
        for i in range(0x36)
    ]
    script_latched = uc.mem_read(SCRIPT_SLOT_ADDR + 0x59C, 1)[0]
    global_3028 = struct.unpack("<I", bytes(uc.mem_read(BATTLE_GLOBAL_ADDR + 0x3028, 4)))[0]
    ui_counter = uc.mem_read(UI_ADDR + 0x2F04, 1)[0]

    return {
        "r0": r0,
        "r4_r11": r4_r11,
        "d8_d15": d8_d15,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "actions": action_records,
        "unit_flags_f8": unit_flags_f8,
        "script_latched": script_latched,
        "global_3028": global_3028,
        "ui_counter": ui_counter,
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["r0"] == cand["r0"]
        and orig["trace"] == cand["trace"]
        and orig["actions"] == cand["actions"]
        and orig["unit_flags_f8"] == cand["unit_flags_f8"]
        and orig["script_latched"] == cand["script_latched"]
        and orig["global_3028"] == cand["global_3028"]
        and orig["ui_counter"] == cand["ui_counter"]
    )


def make_units(rng: random.Random, *, eligible_count: int = 8) -> list[dict[str, int]]:
    units: list[dict[str, int]] = []
    for i in range(0x6D):
        if 4 <= i < 4 + eligible_count:
            flags_50 = 0x13  # bits 0, 1, 4
            flags_f8 = 0
        else:
            flags_50 = 0x01 if (i % 2 == 0) else 0x00
            flags_f8 = 0
        units.append(
            {
                "flags_50": flags_50,
                "offset_5c": (i - 2) * 3,
                "id_62": 10 + i,
                "flags_f8": flags_f8,
            }
        )
    return units


def build_scenarios(seed: int) -> list[tuple[str, dict[str, Any]]]:
    rng = random.Random(seed)
    f32_bits = struct.unpack("<I", struct.pack("<f", 2.75))[0]

    def base_cfg(
        *,
        attack_id: int = 5,
        attack_flags_50: int = 0x13,
        a3: int = 0,
        arg4: int = 2,
        arg5: int = 4,
        arg7: int = 1,
        arg8: int = 2,
        arg9: int = 0,
        arg11: int = 0,
        arg12: int = 0,
        arg13: int = 0,
        arg14: int = 0,
        arg15: int = 10,
        arg16: int = 20,
        arg17: int = 30,
        arg18: int = 40,
        arg19: int = 50,
        arg20: int = 60,
        arg21: int = 0,
        arg22: int = 7,
        arg23_bits: int = f32_bits,
        arg24: int = 1,
        effect_flags: int = 0,
        has_effect_arg: bool = True,
        ret_2934d4: int = 1,
        eligible_count: int = 8,
    ) -> dict[str, Any]:
        args25 = [
            100,        # r0: base
            ACTOR_ADDR, # r1: actor
            ATTACK_ADDR,# r2: attack
            a3,         # r3: a3
            arg4,       # arg4
            arg5,       # arg5
            999,        # arg6 (unused)
            arg7,       # arg7 (s32 -> f32)
            arg8,       # arg8 (s32 -> f32)
            arg9,       # arg9
            888,        # arg10 (unused)
            arg11,      # arg11
            arg12,      # arg12
            arg13,      # arg13
            arg14,      # arg14
            arg15,      # arg15
            arg16,      # arg16
            arg17,      # arg17
            arg18,      # arg18
            arg19,      # arg19
            arg20,      # arg20
            arg21,      # arg21
            arg22,      # arg22
            arg23_bits, # arg23 (u32)
            arg24,      # arg24
        ]
        return {
            "args25": args25,
            "attack": {
                "flags_50": attack_flags_50,
                "offset_5c": 12,
                "id_62": attack_id,
                "flags_f8": 0,
            },
            "units": make_units(rng, eligible_count=eligible_count),
            "ui_raw_1e84": 2,
            "ui_speed_byte": 5,
            "effect_flags": effect_flags,
            "has_effect_arg": has_effect_arg,
            "ret_2934d4": ret_2934d4,
        }

    return [
        (
            "early_exit_id_ge_0x6d",
            base_cfg(attack_id=0x6D, arg4=3, arg5=5, arg21=1, effect_flags=0x10),
        ),
        (
            "arg11_override",
            base_cfg(arg11=1, arg12=3, arg14=0, arg16=15, arg24=1, arg4=-1, arg5=-1),
        ),
        (
            "arg9_allow_emit_false",
            base_cfg(
                attack_flags_50=0x03,
                arg9=0xDEAD0000,
                arg16=10,
                arg17=12,
                arg19=8,
                arg4=-1,
                arg5=-1,
            ),
        ),
        (
            "aoe_shuffle_arg12_0",
            base_cfg(
                attack_flags_50=0x13,
                arg12=0,
                arg7=1,
                arg8=2,
                arg4=-1,
                arg5=3,
                arg13=1,
                a3=1,
                eligible_count=10,
            ),
        ),
        (
            "aoe_shuffle_arg12_9",
            base_cfg(
                attack_flags_50=0x13,
                arg12=9,
                arg7=1,
                arg8=2,
                arg4=5,
                arg5=-1,
                arg13=1,
                a3=2,
                eligible_count=10,
            ),
        ),
        (
            "aoe_shuffle_arg12_5_dedup",
            base_cfg(
                attack_flags_50=0x13,
                arg12=5,
                arg7=3,
                arg8=4,
                arg4=2,
                arg5=4,
                arg21=1,
                effect_flags=0x0A,
                eligible_count=10,
            ),
        ),
    ]


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 6,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"refusing to overwrite existing report: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()

    scenarios = build_scenarios(seed)[: max(1, cases)]
    direct_results: list[dict[str, Any]] = []
    for idx, (label, cfg) in enumerate(scenarios):
        orig = execute_case(image, None, b"", cfg)
        cand = execute_case(image, cand_code, cand_rodata, cfg)

        abi_ok = (
            orig["r0"] == 1
            and cand["r0"] == 1
            and orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d15"] == VFP_SENTINELS
            and cand["d8_d15"] == VFP_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok
        direct_results.append(
            {
                "case": idx,
                "label": label,
                "r0_parity": orig["r0"] == cand["r0"] == 1,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "action_count": len(orig["actions"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        ("wrong_return_zero", "return 1;", "return 0;"),
        (
            "wrong_a3_record_actor",
            "            action->kind = 7;\n            action->record = attack;\n            action->field_28 = 2;",
            "            action->kind = 7;\n            action->record = actor;\n            action->field_28 = 2;",
        ),
        (
            "wrong_arg7_arg8_no_float_div",
            "static_cast<f32>(arg7) / static_cast<f32>(arg8));",
            "1.0f);",
        ),
        (
            "wrong_ui_table_field_24",
            "action->field_24 = *reinterpret_cast<const s16*>(\n                                static_cast<std::uintptr_t>(row + 0xC));",
            "action->field_24 = 0;",
        ),
    ]

    controls: list[dict[str, Any]] = []
    ctrl_scenarios = build_scenarios(seed + 1)
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            detected = False
            for _, cfg in ctrl_scenarios:
                orig_ref = execute_case(image, None, b"", cfg)
                m_res = execute_case(image, m_code, m_rodata, cfg)
                if not states_equal(orig_ref, m_res):
                    detected = True
                    break
            controls.append({"name": name, "detected": detected})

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
        "limitations": [
            "All 17 external callees (16 ARM, 1 Thumb qsort at 0x002B7F0A) are stubbed at their code.bin VAs with deterministic behavior.",
            "Pinned globals (0x00434290, 0x0043427C, 0x00435D18, 0x00439960) are populated in Unicorn memory for both original and candidate runs.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=6)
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
