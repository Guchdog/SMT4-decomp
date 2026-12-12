#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00142bf0 (func_00142bf0)."""
from __future__ import annotations

import argparse
import hashlib
import json
import math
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00142bf0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00142bf0/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x00142BF0
FUNC_END = 0x00143B98
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 4008 bytes

G_LCD_GPU_STATE_ADDR = 0x004655C0
G_GPU_COMMAND_CURSOR_ADDR = 0x004652A0
G_GPU_COMMAND_END_ADDR = 0x004652A4

FUNC_TRANSLATE_FB_ADDR = 0x00147994
FUNC_SUBMIT_PICA_REG = 0x002AA938

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
CONFIG_ADDR = DATA_ADDR + 0x0100
GPU_STATE_ADDR = DATA_ADDR + 0x1000
GPU_STATE_SIZE = 0x0800
CMD_RING_ADDR = DATA_ADDR + 0x20000
CMD_RING_SIZE = 0x40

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
    FUNC_TRANSLATE_FB_ADDR: "func_00147994",
    FUNC_SUBMIT_PICA_REG: "func_002aa938",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    screen: int
    present_bytes: tuple[int, int, int, int]
    gpu_mode_flag: int
    mode_00: int
    mode_04: int
    format_08: int
    format_0c: int
    field_14: int
    colors: tuple[float, float, float, float]
    alpha_28: float
    address_34: int
    field_40: int
    field_44: int
    mode_48: int
    field_50: int
    count_68: int
    cmd_space_words: int = 8
    initial_flags: int = 0x07
    initial_regs_seed: int = 0x13572468


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes, int, int]:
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

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    sym_bytes, _ = symbols[symbol]
    sym_size = len(sym_bytes)
    sym_offset = 0
    for sym_idx in range(symtab[5] // 16):
        s_name, s_val, _s_shndx = sym_info(sym_idx)
        if s_name == symbol:
            sym_offset = s_val
            break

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
                imm24 = orig & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                pc_addr = target_addr + off
                disp = sym_base + (imm24 << 2) - pc_addr
                new_imm24 = (disp >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, off, (orig & 0xFF000000) | new_imm24)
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

    return bytes(mutable), bytes(rodata), sym_offset, sym_size


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_00142bf0_candidate"
) -> tuple[bytes, bytes, int, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata, entry_off, sym_size = extract_rodata_and_apply_relocs(
            obj, symbol, INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": sym_size,
            "text_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, entry_off, meta


def pack_config(scenario: Scenario) -> bytes:
    buf = bytearray(0x6C)
    struct.pack_into("<IIII", buf, 0x00, scenario.mode_00, scenario.mode_04, scenario.format_08, scenario.format_0c)
    struct.pack_into("<i", buf, 0x14, scenario.field_14)
    struct.pack_into("<fffff", buf, 0x18, *scenario.colors, scenario.alpha_28)
    struct.pack_into("<I", buf, 0x34, scenario.address_34)
    struct.pack_into("<III", buf, 0x40, scenario.field_40, scenario.field_44, scenario.mode_48)
    struct.pack_into("<I", buf, 0x50, scenario.field_50)
    struct.pack_into("<I", buf, 0x68, scenario.count_68)
    return bytes(buf)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
    cand_entry_off: int = 0,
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

    uc.mem_write(CONFIG_ADDR, pack_config(scenario))

    gpu_buf = bytearray(GPU_STATE_SIZE)
    struct.pack_into("<I", gpu_buf, 0xF8, scenario.gpu_mode_flag)
    gpu_buf[0x104 : 0x108] = bytes(scenario.present_bytes)
    for word_idx in range(0x7C // 4):
        val = (scenario.initial_regs_seed + word_idx * 0x11111111) & 0xFFFFFFFF
        struct.pack_into("<I", gpu_buf, 0x770 + word_idx * 4, val)
    struct.pack_into("<I", gpu_buf, 0x770, scenario.initial_flags)
    uc.mem_write(GPU_STATE_ADDR, bytes(gpu_buf))

    uc.mem_write(G_LCD_GPU_STATE_ADDR, struct.pack("<I", GPU_STATE_ADDR))
    cmd_end = CMD_RING_ADDR + scenario.cmd_space_words * 4
    uc.mem_write(G_GPU_COMMAND_CURSOR_ADDR, struct.pack("<I", CMD_RING_ADDR))
    uc.mem_write(G_GPU_COMMAND_END_ADDR, struct.pack("<I", cmd_end))
    uc.mem_write(CMD_RING_ADDR, b"\xCC" * CMD_RING_SIZE)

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
        if name == "func_00147994":
            phys = ((r0 ^ 0x10000000) + 0x200) & 0xFFFFFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, phys)
            trace.append({"name": name, "arg": r0, "ret": phys})
        elif name == "func_002aa938":
            packet = bytes(uc_inst.mem_read(r2, r1 * 4)) if r2 != 0 and r1 <= 16 else b""
            trace.append(
                {
                    "name": name,
                    "reg": r0,
                    "count": r1,
                    "data_ptr": r2,
                    "packet_hex": packet.hex(),
                }
            )

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, CONFIG_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.screen & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR + cand_entry_off
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    regs_after = bytes(uc.mem_read(GPU_STATE_ADDR + 0x770, 0x7C))
    cmd_cursor_after = struct.unpack("<I", bytes(uc.mem_read(G_GPU_COMMAND_CURSOR_ADDR, 4)))[0]
    cmd_ring_after = bytes(uc.mem_read(CMD_RING_ADDR, CMD_RING_SIZE))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "regs_bytes": regs_after,
        "cmd_cursor": cmd_cursor_after,
        "cmd_ring_bytes": cmd_ring_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["regs_bytes"] == b["regs_bytes"]
        and a["cmd_cursor"] == b["cmd_cursor"]
        and a["cmd_ring_bytes"] == b["cmd_ring_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="screen0_not_present",
            screen=0,
            present_bytes=(0, 1, 1, 0),
            gpu_mode_flag=0x6E00,
            mode_00=0x2600,
            mode_04=0x2600,
            format_08=0x2901,
            format_0c=0x812D,
            field_14=1,
            colors=(1.0, 0.5, 0.25, 0.0),
            alpha_28=0.5,
            address_34=0x14000000,
            field_40=0x190,
            field_44=0xF0,
            mode_48=0x6700,
            field_50=3,
            count_68=2,
        ),
        Scenario(
            label="screen1_zero_addr_present",
            screen=1,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0,
            mode_00=0x2600,
            mode_04=0x2600,
            format_08=0x812F,
            format_0c=0x8370,
            field_14=0,
            colors=(0.2, 0.4, 0.6, 0.8),
            alpha_28=1.0,
            address_34=0,
            field_40=0x140,
            field_44=0xF0,
            mode_48=0x6700,
            field_50=5,
            count_68=1,
        ),
        Scenario(
            label="screen3_invalid_present",
            screen=3,
            present_bytes=(1, 1, 1, 1),
            gpu_mode_flag=0,
            mode_00=0x2600,
            mode_04=0x2600,
            format_08=0x2901,
            format_0c=0x2901,
            field_14=0,
            colors=(0.0, 0.0, 0.0, 0.0),
            alpha_28=0.0,
            address_34=0,
            field_40=0,
            field_44=0,
            mode_48=0x6700,
            field_50=0,
            count_68=1,
        ),
        Scenario(
            label="screen3_active_addr",
            screen=3,
            present_bytes=(1, 1, 1, 1),
            gpu_mode_flag=0,
            mode_00=0x2600,
            mode_04=0x2600,
            format_08=0x2901,
            format_0c=0x2901,
            field_14=0,
            colors=(0.25, 0.5, 0.75, 1.0),
            alpha_28=0.0,
            address_34=0x18000000,
            field_40=0x100,
            field_44=0x100,
            mode_48=0x6700,
            field_50=0,
            count_68=1,
        ),
        Scenario(
            label="screen0_bad_mode",
            screen=0,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0x6E00,
            mode_00=0x2600,
            mode_04=0x2600,
            format_08=0x2901,
            format_0c=0x812D,
            field_14=2,
            colors=(0.1, 0.2, 0.3, 0.4),
            alpha_28=0.25,
            address_34=0x14001000,
            field_40=0x190,
            field_44=0xF0,
            mode_48=0x9999,
            field_50=0xA,
            count_68=1,
        ),
        Scenario(
            label="screen1_bad_mode_6040",
            screen=1,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0x6E00,
            mode_00=0x2600,
            mode_04=0x2600,
            format_08=0x2901,
            format_0c=0x812D,
            field_14=2,
            colors=(0.1, 0.2, 0.3, 0.4),
            alpha_28=0.25,
            address_34=0x14002000,
            field_40=0x140,
            field_44=0xF0,
            mode_48=0x6040,
            field_50=0xB,
            count_68=1,
        ),
        Scenario(
            label="screen2_bad_mode",
            screen=2,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0,
            mode_00=0x2600,
            mode_04=0x2600,
            format_08=0x8370,
            format_0c=0x812F,
            field_14=0,
            colors=(0.5, 0.5, 0.5, 0.5),
            alpha_28=0.0,
            address_34=0x14003000,
            field_40=0x140,
            field_44=0xF0,
            mode_48=0x1234,
            field_50=0xC,
            count_68=1,
        ),
        Scenario(
            label="screen0_mode6040",
            screen=0,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0x6E00,
            mode_00=0x2601,
            mode_04=0x2702,
            format_08=0x2901,
            format_0c=0x812D,
            field_14=7,
            colors=(1.0, 0.75, 0.5, 0.25),
            alpha_28=2.0,
            address_34=0x14100000,
            field_40=0x190,
            field_44=0xF0,
            mode_48=0x6040,
            field_50=0x9,
            count_68=4,
            cmd_space_words=4,
        ),
        Scenario(
            label="screen0_mode6050_ring_full",
            screen=0,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0,
            mode_00=0x2600,
            mode_04=0x2601,
            format_08=0x812F,
            format_0c=0x8370,
            field_14=3,
            colors=(0.8, 0.6, 0.4, 0.2),
            alpha_28=0.5,
            address_34=0x14200000,
            field_40=0x190,
            field_44=0xF0,
            mode_48=0x6050,
            field_50=0x5,
            count_68=1,
            cmd_space_words=0,
        ),
        Scenario(
            label="screen0_mode675a_6e00",
            screen=0,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0x6E00,
            mode_00=0x2601,
            mode_04=0x2702,
            format_08=0x2901,
            format_0c=0x8370,
            field_14=5,
            colors=(0.9, 0.3, 0.1, 1.0),
            alpha_28=0.5,
            address_34=0x14300000,
            field_40=0x190,
            field_44=0xF0,
            mode_48=0x675A,
            field_50=0xE,
            count_68=3,
        ),
        Scenario(
            label="screen1_mode6050",
            screen=1,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0,
            mode_00=0x2600,
            mode_04=0x2700,
            format_08=0x812D,
            format_0c=0x812F,
            field_14=1,
            colors=(0.4, 0.5, 0.6, 0.7),
            alpha_28=-10.0,
            address_34=0x14400000,
            field_40=0x140,
            field_44=0xF0,
            mode_48=0x6050,
            field_50=0x7,
            count_68=2,
        ),
        Scenario(
            label="screen1_mode1908_2703",
            screen=1,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0x6E00,
            mode_00=0x2600,
            mode_04=0x2703,
            format_08=0x8370,
            format_0c=0x2901,
            field_14=-1,
            colors=(0.15, 0.35, 0.55, 0.75),
            alpha_28=20.0,
            address_34=0x14500000,
            field_40=0x140,
            field_44=0xF0,
            mode_48=0x1908,
            field_50=0x4,
            count_68=8,
        ),
        Scenario(
            label="screen2_mode675b_2601",
            screen=2,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0,
            mode_00=0x2601,
            mode_04=0x2601,
            format_08=0x812F,
            format_0c=0x812D,
            field_14=9,
            colors=(0.0, 1.0, 0.0, 1.0),
            alpha_28=0.0,
            address_34=0x14600000,
            field_40=0x140,
            field_44=0xF0,
            mode_48=0x675B,
            field_50=0xD,
            count_68=5,
        ),
        Scenario(
            label="screen2_mode6700_2701_nan",
            screen=2,
            present_bytes=(1, 1, 1, 0),
            gpu_mode_flag=0x6E00,
            mode_00=0x2600,
            mode_04=0x2701,
            format_08=0x2901,
            format_0c=0x8370,
            field_14=12,
            colors=(1.0, 0.0, 1.0, 0.5),
            alpha_28=math.nan,
            address_34=0x14700000,
            field_40=0x140,
            field_44=0xF0,
            mode_48=0x6700,
            field_50=0x2,
            count_68=6,
        ),
    ]
    modes_0 = [0x1906, 0x1907, 0x1909, 0x190A, 0x6040, 0x6050, 0x6700, 0x675A, 0x675B]
    modes_12 = [0x1906, 0x1907, 0x1909, 0x190A, 0x6050, 0x6700, 0x675A, 0x675B]
    mode00_opts = [0x2600, 0x2601, 0x1234]
    mode04_opts = [0x2600, 0x2601, 0x2700, 0x2701, 0x2702, 0x2703, 0x9999]
    fmt_opts = [0x2901, 0x812D, 0x812F, 0x8370, 0x0000]
    for idx in range(extra_cases):
        scr = rng.choice([0, 1, 2])
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                screen=scr,
                present_bytes=(1, 1, 1, 0),
                gpu_mode_flag=rng.choice([0, 0x6E00]),
                mode_00=rng.choice(mode00_opts),
                mode_04=rng.choice(mode04_opts),
                format_08=rng.choice(fmt_opts),
                format_0c=rng.choice(fmt_opts),
                field_14=rng.randint(-4, 20),
                colors=tuple(rng.uniform(0.0, 1.0) for _ in range(4)),  # type: ignore[arg-type]
                alpha_28=rng.choice([0.0, -5.0, 0.25, 1.5, 18.0]),
                address_34=0x14800000 + idx * 0x10000,
                field_40=rng.randint(1, 0x400),
                field_44=rng.randint(1, 0x400),
                mode_48=rng.choice(modes_0 if scr == 0 else modes_12),
                field_50=rng.randint(0, 0xFF),
                count_68=rng.randint(1, 16),
                cmd_space_words=rng.choice([0, 4]),
                initial_flags=rng.randint(0, 7),
                initial_regs_seed=rng.randint(0, 0xFFFFFFFF),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 3,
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
    by_label = {s.label: s for s in scenarios}
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario, cand_entry_off)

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
                "screen": scenario.screen,
                "mode_48": hex(scenario.mode_48),
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "r0": hex(cand["r0"]),
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "missing_submit_data_arg",
            "CallSubmitPicaReg(kLcdChannel0Reg, kLcdChannel0Count, &regs->color0_04);",
            "CallSubmitPicaReg(kLcdChannel0Reg, kLcdChannel0Count, nullptr);",
            by_label["screen0_mode6040"],
        ),
        (
            "wrong_screen1_extra_order",
            "    if (screen != 0u) {\n        *control &= ~0xC0u;\n    } else {",
            "    if (screen != 0u) {\n        *control &= ~0xC0u;\n        if (screen == 1u) { regs->extra1_58 = (regs->extra1_58 & ~0xFu) | (config->field_50 & 0xFu); }\n    } else {",
            by_label["screen1_bad_mode_6040"],
        ),
        (
            "wrong_channel1_reg",
            "constexpr u32 kLcdChannel1Reg = 0x91u;",
            "constexpr u32 kLcdChannel1Reg = 0x92u;",
            by_label["screen1_mode1908_2703"],
        ),
        (
            "wrong_cmd_ring_magic",
            "constexpr u32 kLcdCommandData = 0x000F008Eu;",
            "constexpr u32 kLcdCommandData = 0x000F008Fu;",
            by_label["screen0_mode6040"],
        ),
        (
            "wrong_invalid_screen_ret",
            "        } else {\n            return 0x501u;\n        }",
            "        } else {\n            return 0x502u;\n        }",
            by_label["screen3_invalid_present"],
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
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario, m_entry_off)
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
            "reason": "Single caller at 0x001370A0 (func_00136fcc+0xD4, leaf_batch34_c.cpp); direct tests cover all three screen channels, disabled/error paths, extra write ordering, PICA200 register packet contents, and command ring appends.",
        },
        "limitations": [
            "Both extern callees (func_00147994 at 0x00147994 and func_002aa938 at 0x002AA938) are stubbed at their code.bin VAs with deterministic address translation and full register-packet/argument tracing.",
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
    parser.add_argument("--cases", type=int, default=3)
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
