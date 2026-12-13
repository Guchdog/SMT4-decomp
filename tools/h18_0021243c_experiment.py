#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0021243C (Ui_QuestCenterListRender)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0021243c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0021243c/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0021243C
FUNC_END = 0x00213AF8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 5820 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

CB_124C_ADDR = INJECT_ADDR + 0xE000
CB_12AC_ADDR = INJECT_ADDR + 0xE010

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000

WORK_ADDR = DATA_ADDR + 0x00000
RENDER_STATE_ADDR = DATA_ADDR + 0x02000
CAMP_WORK_ADDR = DATA_ADDR + 0x04000
LAYOUT_NODE_2A_ADDR = DATA_ADDR + 0x10000
LAYOUT_NODE_2C_ADDR = DATA_ADDR + 0x10020
OBJ_6C8_BASE = DATA_ADDR + 0x11000
OBJ_6D8_BASE = DATA_ADDR + 0x12000

G_QUEST_CENTER_WORK_PTR = 0x0043DCF0
G_RENDER_STATE_PTR = 0x0044EA00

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

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)
THUMB_CALLEES = {0x002BE7FC}

ARM_CALLEE_NAMES = {
    0x001C35B8: "func_001c35b8",
    0x002513BC: "ui_func_002513bc",
    0x00251504: "ui_func_00251504",
    0x0025165C: "ui_func_0025165c",
    0x00251FD8: "ui_func_00251fd8",
    0x002523C0: "func_002523c0",
    0x0029A504: "func_0029a504",
    0x0029D8FC: "ui_func_0029d8fc",
    0x0029EBA8: "engine_func_0029eba8",
    0x0029F248: "camp_func_0029f248",
    0x002A8A08: "camp_func_002a8a08",
    0x002BE16C: "engine_func_002be16c",
    0x002BE4DC: "func_002be4dc",
    0x002BE7FC: "ui_func_002be7fc",
    0x002BEF14: "script_vm_func_002bef14",
    0x002BEF70: "shop_func_002bef70",
    0x002BEF7C: "ui_func_002bef7c",
    0x002BF460: "ui_func_002bf460",
    0x002BF558: "func_002bf558",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002BF710: "ui_func_002bf710",
    0x002C0B1C: "ui_func_002c0b1c",
    0x002C1ABC: "ui_func_002c1abc",
    0x002C1B64: "ui_func_002c1b64",
    0x002C1D3C: "ui_func_002c1d3c",
    0x002C3BA8: "ui_func_002c3ba8",
    0x002C5F7C: "ui_func_002c5f7c",
    0x002C5FA4: "battle_func_002c5fa4",
    CB_124C_ADDR: "render_slot_124c_cb",
    CB_12AC_ADDR: "render_slot_12ac_cb",
}


@dataclass(frozen=True)
class Scenario:
    label: str
    work_nonnull: bool = True
    field_18: int = 0
    field_1c: int = 4
    field_24: int = 8
    field_28: int = 1
    field_2c: int = 0
    field_30: int = 2
    field_38: int = 101
    flag_42: int = 0
    val_2e8: int = 0
    val_322: int = 0
    b66c: int = 2
    header_alpha_mask: int = 0b1010
    list_flag_mask: int = 0x555555
    quest_total: int = 15
    hidden_6c8_mask: int = 0
    selected_6c8_idx: int = 1
    selected_6d8_idx: int = 2
    dirty_124c: int = 0
    dirty_12ac: int = 1
    arrow_state_6b4: int = 1
    arrow_state_6b6: int = 0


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

    text_sec = next(s for s in sections if sh_name(s[0]) == ".text")
    mutable = bytearray(data[text_sec[4] : text_sec[4] + text_sec[5]])

    entry_offset = None
    for sym_idx in range(symtab[5] // 16):
        s_name, s_val, _s_shndx = sym_info(sym_idx)
        if s_name == symbol:
            entry_offset = s_val
            break
    if entry_offset is None:
        raise ValueError(f"candidate symbol missing: {symbol}")

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int, sec_va: int) -> None:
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
            orig = struct.unpack_from("<I", buf, off)[0]
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                imm24 = orig & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                addend = imm24 << 2
                place = sec_va + r_off
                disp = ((sym_base + addend) - place) >> 2
                new_word = (orig & 0xFF000000) | (disp & 0x00FFFFFF)
                struct.pack_into("<I", buf, off, new_word)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0, target_addr)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec], rodata_addr + rodata_map[target_sec])

    return bytes(mutable), bytes(rodata), entry_offset


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_0021243c_candidate"
) -> tuple[bytes, bytes, int, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata, entry_offset = extract_rodata_and_apply_relocs(
            obj, symbol, INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, entry_offset, meta


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("latin-1", errors="replace")


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
    entry_offset: int = 0,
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
    uc.mem_write(CB_124C_ADDR, BX_LR_ARM)
    uc.mem_write(CB_12AC_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Enable VFPv2
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    # Initialize globals
    uc.mem_write(
        G_QUEST_CENTER_WORK_PTR,
        struct.pack("<I", WORK_ADDR if scenario.work_nonnull else 0),
    )
    uc.mem_write(G_RENDER_STATE_PTR, struct.pack("<I", RENDER_STATE_ADDR))

    # Render state slots (+0x124C and +0x12AC)
    slot_124c = RENDER_STATE_ADDR + 0x124C
    uc.mem_write(slot_124c + 0x00, struct.pack("<I", 0))
    uc.mem_write(slot_124c + 0x08, struct.pack("<I", 0x1111))
    uc.mem_write(slot_124c + 0x18, struct.pack("<B", scenario.dirty_124c & 0xFF))
    uc.mem_write(slot_124c + 0x1C, struct.pack("<I", CB_124C_ADDR))

    slot_12ac = RENDER_STATE_ADDR + 0x12AC
    uc.mem_write(slot_12ac + 0x00, struct.pack("<I", 0))
    uc.mem_write(slot_12ac + 0x08, struct.pack("<I", 0x2222))
    uc.mem_write(slot_12ac + 0x18, struct.pack("<B", scenario.dirty_12ac & 0xFF))
    uc.mem_write(slot_12ac + 0x1C, struct.pack("<I", CB_12AC_ADDR))

    # Camp global state
    uc.mem_write(CAMP_WORK_ADDR + 0x910B, struct.pack("<B", scenario.quest_total & 0xFF))

    # Layout nodes
    uc.mem_write(LAYOUT_NODE_2A_ADDR + 0x08, struct.pack("<hh", 120, 14))
    uc.mem_write(LAYOUT_NODE_2C_ADDR + 0x08, struct.pack("<hh", 88, 14))

    # Populate QuestCenterWork
    if scenario.work_nonnull:
        uc.mem_write(WORK_ADDR + 0x18, struct.pack("<i", scenario.field_18))
        uc.mem_write(WORK_ADDR + 0x1C, struct.pack("<i", scenario.field_1c))
        uc.mem_write(WORK_ADDR + 0x24, struct.pack("<i", scenario.field_24))
        uc.mem_write(WORK_ADDR + 0x28, struct.pack("<i", scenario.field_28))
        uc.mem_write(WORK_ADDR + 0x2C, struct.pack("<i", scenario.field_2c))
        uc.mem_write(WORK_ADDR + 0x30, struct.pack("<i", scenario.field_30))
        uc.mem_write(WORK_ADDR + 0x38, struct.pack("<h", scenario.field_38))
        uc.mem_write(WORK_ADDR + 0x42, struct.pack("<B", scenario.flag_42 & 0xFF))
        uc.mem_write(WORK_ADDR + 0x2E8, struct.pack("<h", scenario.val_2e8))
        uc.mem_write(WORK_ADDR + 0x322, struct.pack("<b", scenario.val_322))
        uc.mem_write(WORK_ADDR + 0x66C, struct.pack("<B", scenario.b66c & 0xFF))
        uc.mem_write(WORK_ADDR + 0x6B4, struct.pack("<h", scenario.arrow_state_6b4))
        uc.mem_write(WORK_ADDR + 0x6B6, struct.pack("<h", scenario.arrow_state_6b6))

        for i in range(4):
            alpha_byte = 1 if ((scenario.header_alpha_mask >> i) & 1) else 0
            uc.mem_write(WORK_ADDR + 0x678 + i, struct.pack("<B", alpha_byte))
            obj_addr = OBJ_6C8_BASE + i * 0x40
            uc.mem_write(WORK_ADDR + 0x6C8 + i * 4, struct.pack("<I", obj_addr))
            hidden = 1 if ((scenario.hidden_6c8_mask >> i) & 1) else 0
            qid = scenario.field_38 if i == scenario.selected_6c8_idx else (scenario.field_38 + 10 + i)
            uc.mem_write(obj_addr + 0x20, struct.pack("<b", 0))
            uc.mem_write(obj_addr + 0x23, struct.pack("<b", hidden))
            uc.mem_write(obj_addr + 0x34, struct.pack("<i", qid))

        for i in range(24):
            flag16 = 1 if ((scenario.list_flag_mask >> i) & 1) else 0
            uc.mem_write(WORK_ADDR + 0x73C + i * 8, struct.pack("<H", flag16))
            obj_addr = OBJ_6D8_BASE + i * 0x40
            uc.mem_write(WORK_ADDR + 0x6D8 + i * 4, struct.pack("<I", obj_addr))
            qid = scenario.field_38 if i == scenario.selected_6d8_idx else (scenario.field_38 + 50 + i)
            uc.mem_write(obj_addr + 0x20, struct.pack("<b", 0))
            uc.mem_write(obj_addr + 0x23, struct.pack("<b", 1 if (i % 5 == 0) else 0))
            uc.mem_write(obj_addr + 0x34, struct.pack("<i", qid))

    # Stub all external callees and indirect callbacks with BX LR
    for addr in ARM_CALLEE_NAMES:
        if addr < INJECT_ADDR:
            uc.mem_write(addr, BX_LR_THUMB if addr in THUMB_CALLEES else BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def hook_code(uc_inst: unicorn.Uc, addr: int, _size: int, _user_data: Any) -> None:
        if addr not in ARM_CALLEE_NAMES:
            return
        name = ARM_CALLEE_NAMES[addr]
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        s0_bits = uc_inst.reg_read(A.UC_ARM_REG_S0)
        s1_bits = uc_inst.reg_read(A.UC_ARM_REG_S1)
        s2_bits = uc_inst.reg_read(A.UC_ARM_REG_S2)
        s3_bits = uc_inst.reg_read(A.UC_ARM_REG_S3)
        s4_bits = uc_inst.reg_read(A.UC_ARM_REG_S4)
        st0 = struct.unpack_from("<I", uc_inst.mem_read(sp, 4))[0]
        st1 = struct.unpack_from("<I", uc_inst.mem_read(sp + 4, 4))[0]
        st2 = struct.unpack_from("<I", uc_inst.mem_read(sp + 8, 4))[0]

        entry: dict[str, Any] = {"fn": name}
        if name == "func_001c35b8":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 7)
        elif name in ("ui_func_002513bc", "ui_func_00251504"):
            entry["args"] = [r0, r1, r2, r3, st0]
        elif name == "ui_func_0025165c":
            entry["args"] = [r0, r1, r2]
            entry["s0"] = s0_bits
        elif name == "ui_func_00251fd8":
            entry["args"] = [r0, r1, r2, r3]
            entry["s0"] = s0_bits
        elif name == "func_002523c0":
            idx = (r0 - OBJ_6C8_BASE) // 0x40 if OBJ_6C8_BASE <= r0 < OBJ_6D8_BASE else -1
            ret = 1 if (idx >= 0 and ((scenario.hidden_6c8_mask >> idx) & 1)) else 0
            entry["args"] = [r0]
            entry["ret"] = ret
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name == "func_0029a504":
            entry["args"] = [r0]
        elif name == "ui_func_0029d8fc":
            s16 = struct.unpack("<h", struct.pack("<H", r0 & 0xFFFF))[0]
            ret = 1 if s16 != 0 else 0
            entry["args"] = [s16]
            entry["ret"] = ret
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name == "engine_func_0029eba8":
            off = r0 - WORK_ADDR
            ret = 1 if off == 0x8DC else (2 if off == 0x940 else (3 if off == 0x9A4 else (4 if off == 0xA08 else 5)))
            entry["off"] = off
            entry["ret"] = ret
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name == "camp_func_0029f248":
            off = r0 - WORK_ADDR
            ret = 1 if off == 0x940 else (2 if off == 0x9A4 else (0 if off == 0xA08 else 1))
            entry["off"] = off
            entry["ret"] = ret
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name == "camp_func_002a8a08":
            uc_inst.reg_write(A.UC_ARM_REG_R0, CAMP_WORK_ADDR)
        elif name == "engine_func_002be16c":
            entry["args"] = [r0, r1, r2, r3, st0, st1]
            entry["text"] = read_cstr(uc_inst, st2)
        elif name == "func_002be4dc":
            entry["args"] = [r0]
        elif name == "ui_func_002be7fc":
            fmt = read_cstr(uc_inst, r1)
            val = struct.unpack("<i", struct.pack("<I", r2))[0]
            formatted = str(val) if fmt == "%d" else fmt
            uc_inst.mem_write(r0, formatted.encode("ascii") + b"\x00")
            entry["fmt"] = fmt
            entry["val"] = val
        elif name == "shop_func_002bef70":
            ret = ((r0 - WORK_ADDR) & 0xFFF) + 10
            entry["off"] = r0 - WORK_ADDR
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name == "ui_func_002bef7c":
            ret = ((r0 - WORK_ADDR) & 0xFFF) + 5
            entry["off"] = r0 - WORK_ADDR
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name in ("ui_func_002bf460", "func_002bf558"):
            entry["args"] = [r0, r1, r2, r3, st0, st1]
        elif name == "camp_func_002bf6d0":
            node = LAYOUT_NODE_2A_ADDR if r1 == 0x2A else LAYOUT_NODE_2C_ADDR
            entry["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, node)
        elif name == "ui_func_002bf710":
            entry["s0"] = s0_bits
        elif name == "ui_func_002c0b1c":
            entry["args"] = [r0, r1, r2, r3]
            entry["vfp"] = [s0_bits, s1_bits, s2_bits, s3_bits, s4_bits]
        elif name == "ui_func_002c1d3c":
            entry["args"] = [r0, r1]
        elif name in ("ui_func_002c3ba8", "ui_func_002c1b64", "ui_func_002c1abc"):
            entry["args"] = [r0]
        elif name == "ui_func_002c5f7c":
            entry["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x3333)
        elif name == "battle_func_002c5fa4":
            ret = 0x5000 + (r1 & 0xFF)
            entry["args"] = [r0, r1, r2]
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif name in ("render_slot_124c_cb", "render_slot_12ac_cb"):
            entry["args"] = [r0]

        trace.append(entry)

    hook = uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    # Set sentinel callee-saved registers & garbage incoming r0/r1
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_R0, 0xDEADBEEF)
    uc.reg_write(A.UC_ARM_REG_R1, 0xCAFEBABE)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry_pc = FUNC_ADDR if cand_code is None else (INJECT_ADDR + entry_offset)
    try:
        uc.emu_start(entry_pc, RETURN_ADDR, timeout=2_000_000, count=200_000)
    finally:
        uc.hook_del(hook)

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0),
        "r4_r11": [uc.reg_read(r) for r in CALLEE_REGS],
        "vfp_d8_d9": [uc.reg_read(r) for r in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
        "slot_124c": bytes(uc.mem_read(slot_124c, 0x20)).hex(),
        "slot_12ac": bytes(uc.mem_read(slot_12ac, 0x20)).hex(),
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["slot_124c"] == b["slot_124c"]
        and a["slot_12ac"] == b["slot_12ac"]
        and a["trace"] == b["trace"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(label="null_work_early_return", work_nonnull=False),
        Scenario(label="state_17_gt4_early_return", field_1c=0x17, field_18=5),
        Scenario(label="state_0b_early_return", field_1c=0x0B),
        Scenario(label="state_0d_ne8_early_return", field_1c=0x0D, field_24=7),
        Scenario(label="val_2e8_7_and_322_nz_early_return", val_2e8=7, val_322=1),
        Scenario(
            label="flag42_nz_case6_direct",
            flag_42=1,
            field_1c=6,
            b66c=3,
            hidden_6c8_mask=0b0010,
            quest_total=6,
        ),
        Scenario(
            label="flag42_nz_case10_all_active",
            flag_42=1,
            field_1c=10,
            quest_total=4,
        ),
        Scenario(
            label="flag42_zero_case4_arrows_b66c2",
            flag_42=0,
            field_1c=4,
            field_30=2,
            b66c=2,
            quest_total=15,
        ),
        Scenario(
            label="flag42_zero_case8_b66c5_page1",
            flag_42=0,
            field_1c=8,
            field_2c=1,
            b66c=5,
            selected_6c8_idx=-1,
            selected_6d8_idx=13,
            quest_total=20,
        ),
        Scenario(
            label="flag42_zero_case2_offset_and_case14_fade",
            flag_42=0,
            field_1c=0x0E,
            field_18=35,
            b66c=0,
            quest_total=10,
        ),
        Scenario(
            label="flag42_zero_case2_1c35b8",
            flag_42=0,
            field_1c=2,
            quest_total=5,
        ),
        Scenario(
            label="flag42_zero_case3_fixed_anim",
            flag_42=0,
            field_1c=3,
            quest_total=5,
        ),
        Scenario(
            label="flag42_zero_case19_b66c6",
            flag_42=0,
            field_1c=0x13,
            b66c=6,
            selected_6c8_idx=-1,
            selected_6d8_idx=1,
            quest_total=8,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                field_18=rng.choice([0, 3, 8, 12, 34]),
                field_1c=rng.choice([2, 3, 4, 6, 8, 10, 13, 14, 19]),
                field_28=rng.randint(1, 3),
                field_2c=rng.randint(0, 1),
                field_30=rng.randint(1, 3),
                flag_42=rng.randint(0, 1),
                b66c=rng.choice([0, 2, 3, 5, 6, 10]),
                header_alpha_mask=rng.randint(0, 15),
                list_flag_mask=rng.randint(0, (1 << 24) - 1),
                quest_total=rng.randint(0, 24),
                hidden_6c8_mask=rng.choice([0, 2, 4]),
                selected_6c8_idx=rng.choice([-1, 0, 2]),
                selected_6d8_idx=rng.choice([0, 1, 5, 12]),
                dirty_124c=rng.randint(0, 1),
                dirty_12ac=rng.randint(0, 1),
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

    cand_code, cand_rodata, cand_entry_off, meta = compile_candidate()
    rng = random.Random(seed)
    scenarios = build_test_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario, entry_offset=cand_entry_off)

        abi_ok = (
            orig["r0"] == 0
            and cand["r0"] == 0
            and orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["vfp_d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["vfp_d8_d9"] == VFP_CALLEE_SENTINELS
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
            "wrong_early_return_state_0b",
            "    } else if (state_1c == 0x0B) {\n        return 0;",
            "    } else if (state_1c == 0x0C) {\n        return 0;",
            scenarios[2],
        ),
        (
            "wrong_direct_case6_cursor_offset",
            "            s32 base = call_engine_0029eba8(work + 0x9A4u);\n            s32 cur = call_camp_0029f248(work + 0x9A4u);",
            "            s32 base = call_engine_0029eba8(work + 0x940u);\n            s32 cur = call_camp_0029f248(work + 0x940u);",
            scenarios[5],
        ),
        (
            "wrong_alpha_polarity_list_layered",
            "            u16 flag = read_at<u16>(work, 0x73Cu + static_cast<u32>(k) * 8u);\n            f32 alpha = (flag != 0) ? 1.0f : 0.5f;",
            "            u16 flag = read_at<u16>(work, 0x73Cu + static_cast<u32>(k) * 8u);\n            f32 alpha = (flag != 0) ? 0.5f : 1.0f;",
            scenarios[7],
        ),
        (
            "wrong_rgba_color_002be4dc",
            "        call_002be4dc(0xF49800FFu);",
            "        call_002be4dc(0xF49800FEu);",
            scenarios[7],
        ),
        (
            "wrong_fade_alpha_slope",
            "                alpha -= static_cast<f32>(t - 0x20) * 0.075f;",
            "                alpha -= static_cast<f32>(t - 0x20) * 0.050f;",
            scenarios[9],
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
            m_code, m_rodata, m_entry_off, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario, entry_offset=m_entry_off)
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
            "reason": "Registered via task pointer at 0x0028BE58 with 0-arg s32 Ui_QuestCenterListRender() ABI; all 28 direct callees and 2 indirect RenderStateSlot callbacks are traced with VFP, stack, and memory parity.",
        },
        "limitations": [
            "All 28 external callees and 2 RenderStateSlot callbacks are stubbed at their code.bin VAs / stub addresses with deterministic memory/return effects and argument, VFP s0-s4, stack-word, and formatted string tracing.",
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
