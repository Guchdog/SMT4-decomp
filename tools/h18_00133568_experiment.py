#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for func_00133568 (0x00133568)."""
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

FUNC = 0x00133568
FUNC_END = 0x00136FA4
FUNC_SIZE = FUNC_END - FUNC  # 14908 bytes
REFERENCE_SHA256 = "9f2632cb241d3ab6398955ca3337ac40e4c24cf32e153134198b061b2f24c52d"
ENTRY_BYTES = bytes.fromhex("f34f2de9088b2ded02db4de234d04de2")

TEXT = 0x00100000
TEXT_SIZE = 0x00400000
INJECT = 0x01000000
INJECT_SIZE = 0x00020000
RODATA = INJECT + 0x10000
RETURN_ADDR = INJECT + 0x8000
TEX_ALLOC_CB_ADDR = INJECT + 0xF000

DATA = 0x02000000
DATA_SIZE = 0x00040000
STACK = 0x08000000
STACK_SIZE = 0x00004000
SP_INIT = STACK + 0x2000

GPU_ARG_ADDR = DATA + 0x0000
GPU_STRUCT_SIZE = 0x2000
LCD_GPU_ADDR = DATA + 0x2000
PASS_SLOT_ADDR = DATA + 0x4000
PASS_SLOT_SIZE = 0x2000
PASS_ADDR = DATA + 0x6000
PASS_STRUCT_SIZE = 0x1000
CMD_BUF_ADDR = DATA + 0x7000
CMD_BUF_SIZE = 0x2000
UNIFORM_DESC_ADDR = DATA + 0x9000
MATRIX_BASE_ADDR = DATA + 0x9100
UNIFORM_DATA0_ADDR = DATA + 0xA000
UNIFORM_DATA8_ADDR = DATA + 0xB000
MATRIX_DATA_ADDR = DATA + 0xC000
SPAN_DATA_348_ADDR = DATA + 0xD000
SPAN_DATA_1B4_ADDR = DATA + 0xE000
TEX_LUT_DATA_ADDR = DATA + 0xF000
TEX_ALLOC_BUF_ADDR = DATA + 0x10000
TEX_OBJ_BASE = DATA + 0x11000
TEX_BAKED_LUT_BASE = DATA + 0x20000

GLOBAL_TEX_ALLOC_CB = 0x0044E330
GLOBAL_GPU_CMD_CURSOR = 0x004652A0
GLOBAL_GPU_CMD_END = 0x004652A4
GLOBAL_GPU_PIPELINE = 0x004652AC
GLOBAL_LCD_GPU_STATE = 0x004655C0
GLOBAL_PICA_REG_MAP = 0x004E4F54

CALLEE_NAMES = {
    0x002AA908: "func_002aa908",
    0x002AA938: "func_002aa938",
    0x002AAA1C: "func_002aaa1c",
    0x002AABB0: "func_002aabb0",
    TEX_ALLOC_CB_ADDR: "g_TextureAllocCallback",
}
ALL_CALLEES = set(CALLEE_NAMES.keys())


def f32_bits(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def validate_candidate(code: bytes) -> None:
    if len(code) < 4 or len(code) % 4 != 0:
        raise ValueError("candidate size must be a non-empty multiple of 4 bytes")
    cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    cs.detail = True
    has_ret = False
    for off in range(0, len(code), 4):
        insns = list(cs.disasm(code[off : off + 4], INJECT + off))
        if not insns:
            continue
        ins = insns[0]
        if (
            (ins.mnemonic == "pop" and "pc" in ins.op_str)
            or (ins.mnemonic == "ldm" and "pc" in ins.op_str)
            or (ins.mnemonic == "bx" and ins.op_str in ("lr", "ip", "r12"))
        ):
            has_ret = True
            break
    if not has_ret:
        raise ValueError("candidate lacks a return instruction")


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
        raise ValueError(f"candidate symbol {symbol} missing")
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
            elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                insn = struct.unpack_from("<I", mutable, r_off)[0]
                imm24 = insn & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                addend = imm24 * 4
                rel = (sym_base + addend - (target_addr + r_off + 8)) >> 2
                struct.pack_into(
                    "<I", mutable, r_off, (insn & 0xFF000000) | (rel & 0x00FFFFFF)
                )
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")
    return bytes(mutable), rodata


def compile_candidate(out: Path, source: Path | None = None, name: str = "candidate"):
    source = source or ROOT / "experiments/semantic_equivalence/h18_00133568_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_00133568_candidate", INJECT, RODATA)
    validate_candidate(code)
    return (code, rodata), {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def make_case_data(
    *,
    dirty_flags: int = 0,
    gpu_arg_flags: int = 0xFFFFFFFF,
    lcd_flags_04: int = 0,
    null_pass: bool = False,
    prev_flag_424: int = 0xFFFFFFFF,
    byte_424: int = 0,
    scissor_enabled: int = 0,
    scissor_rect: tuple[int, int, int, int] = (10, 20, 100, 80),
    screen_size: tuple[int, int] = (400, 240),
    uniform_count_04: int = 4,
    uniform_count_0c: int = 2,
    matrix_count_41c: int = 2,
    matrix_count_418: int = 1,
    lights: list[tuple[int, int, int, int]] | None = None,
    byte_76c: int = 0,
    byte_19: int = 0,
    dword_6a0: int = 0x100,
    pass_dword_8f4: int = 0,
    pass_dword_938: int = 0,
    mask_348: tuple[int, int, int] = (0, 0, 0),
    count_344: int = 0,
    mask_1b4: tuple[int, int, int] = (0, 0, 0),
    count_1b0: int = 0,
    dirty_regs: list[int] | None = None,
    float_e4c: float = 0.0,
    float_4c: tuple[float, float] = (10.0, 2.0),
    float_44: float = 0.5,
    byte_54: int = 0,
    dword_68c: int = 0,
    byte_0c: int = 0,
    dword_540: int = 0,
    dword_544: int = 0,
    dword_624: int = 0,
    byte_e74: int = 0,
    dword_590: int = 0,
    dword_a0c: int = 0,
    dword_7c0: int = 0,
    tex_slots_9f4: tuple[int, ...] = (1, 2, 0xFFFFFFFF, 3, 0, 1),
    dword_e64: int = 4,
    tex_cube_slots: tuple[int, int, int, int] = (1, 2, 3, 0),
    draw_mode_e38: int = 0x6030,
    dword_644: int = 0,
    byte_654_657: tuple[int, int, int, int] = (1, 1, 1, 1),
    dword_688: int = 0,
    byte_64a_64d: tuple[int, int, int, int] = (1, 1, 0, 0),
    byte_658: int = 1,
    byte_65c: int = 1,
    invalid_tex_idx: int = 99,
) -> dict:
    data = bytearray(DATA_SIZE)
    gpu_arg = GPU_ARG_ADDR - DATA
    lcd = LCD_GPU_ADDR - DATA
    pass_slot = PASS_SLOT_ADDR - DATA
    p = PASS_ADDR - DATA

    # Separate gpu_arg (r0) from lcd_gpu (*g_LcdGpuState)
    struct.pack_into("<I", data, gpu_arg + 0x000, gpu_arg_flags)

    # lcd_gpu setup
    struct.pack_into("<I", data, lcd + 0x000, 0x12345678)
    struct.pack_into("<I", data, lcd + 0x004, lcd_flags_04)
    data[lcd + 0x00C] = byte_0c & 0xFF
    data[lcd + 0x019] = byte_19 & 0xFF
    struct.pack_into("<f", data, lcd + 0x044, float_44)
    struct.pack_into("<ff", data, lcd + 0x04C, float_4c[0], float_4c[1])
    data[lcd + 0x054] = byte_54 & 0xFF
    for i in range(16):
        struct.pack_into("<I", data, lcd + 0x074 + i * 4, 0x7000 + i)

    struct.pack_into("<iiii", data, lcd + 0x5E4, *scissor_rect)
    struct.pack_into("<I", data, lcd + 0x644, dword_644)
    data[lcd + 0x648] = scissor_enabled & 0xFF
    data[lcd + 0x64A] = byte_64a_64d[0] & 0xFF
    data[lcd + 0x64B] = byte_64a_64d[1] & 0xFF
    data[lcd + 0x64C] = byte_64a_64d[2] & 0xFF
    data[lcd + 0x64D] = byte_64a_64d[3] & 0xFF
    data[lcd + 0x654] = byte_654_657[0] & 0xFF
    data[lcd + 0x655] = byte_654_657[1] & 0xFF
    data[lcd + 0x656] = byte_654_657[2] & 0xFF
    data[lcd + 0x657] = byte_654_657[3] & 0xFF
    data[lcd + 0x658] = byte_658 & 0xFF
    data[lcd + 0x65C] = byte_65c & 0xFF
    struct.pack_into("<I", data, lcd + 0x688, dword_688)
    struct.pack_into("<I", data, lcd + 0x68C, dword_68c)
    struct.pack_into("<ii", data, lcd + 0x698, screen_size[0], screen_size[1])
    struct.pack_into("<I", data, lcd + 0x6A0, dword_6a0)
    data[lcd + 0x76C] = byte_76c & 0xFF

    # Lights: list of (slot_idx, light_type, light_val, dist)
    for i in range(16):
        struct.pack_into("<I", data, p + 0x358 + i * 12, 0xFFFFFFFF)
    if lights:
        for slot_idx, ltype, lval, dist in lights:
            struct.pack_into("<I", data, p + 0x358 + slot_idx * 12, slot_idx)
            data[lcd + 0x46D + slot_idx * 24] = ltype & 0xFF
            struct.pack_into("<I", data, lcd + 0x468 + slot_idx * 24, lval)
            struct.pack_into("<I", data, lcd + 0x464 + slot_idx * 24, 0x900 + slot_idx)
            struct.pack_into("<I", data, lcd + 0x6A4 + slot_idx * 4, dist)
            struct.pack_into(
                "<III",
                data,
                lcd + 0x398 + slot_idx * 12,
                0x1100 + slot_idx,
                0x2200 + slot_idx,
                0x3300 + slot_idx,
            )

    # Active pass slot
    if not null_pass:
        struct.pack_into("<I", data, pass_slot + 0, PASS_ADDR)
    struct.pack_into("<I", data, pass_slot + 4, 0)

    # Pass state
    struct.pack_into("<I", data, p + 0x02C, SPAN_DATA_1B4_ADDR)
    struct.pack_into("<I", data, p + 0x1B0, count_1b0)
    struct.pack_into("<III", data, p + 0x1B4, *mask_1b4)
    struct.pack_into("<I", data, p + 0x1C0, SPAN_DATA_348_ADDR)
    struct.pack_into("<I", data, p + 0x344, count_344)
    struct.pack_into("<III", data, p + 0x348, *mask_348)
    for i in range(96):
        struct.pack_into("<I", data, p + 0x030 + i * 4, 0x10 + i * (1 if i % 3 != 2 else 2))
        struct.pack_into("<I", data, p + 0x1C4 + i * 4, 0x40 + i * (1 if i % 4 != 3 else 2))

    struct.pack_into("<I", data, p + 0x414, UNIFORM_DESC_ADDR)
    struct.pack_into("<I", data, p + 0x418, 0)
    struct.pack_into("<I", data, p + 0x41C, 1)
    data[p + 0x424] = byte_424 & 0xFF
    struct.pack_into("<I", data, p + 0x540, dword_540)
    struct.pack_into("<I", data, p + 0x544, dword_544)
    struct.pack_into("<I", data, p + 0x590, dword_590)
    struct.pack_into("<I", data, p + 0x624, dword_624)
    struct.pack_into("<I", data, p + 0x7C0, dword_7c0)
    struct.pack_into("<I", data, p + 0x8F4, pass_dword_8f4)
    struct.pack_into("<I", data, p + 0x938, pass_dword_938)
    for i in range(0x27):
        struct.pack_into("<I", data, p + 0x940 + i * 4, 0x5000 + i)
    struct.pack_into("<IIII", data, p + 0x9DC, 0x9DC0, 0x9E00, 0x9E40, 0x9E80)
    struct.pack_into("<I", data, p + 0xA0C, dword_a0c)
    for i, t in enumerate(tex_slots_9f4):
        struct.pack_into("<I", data, p + 0x9F4 + i * 4, t)
    struct.pack_into("<I", data, p + 0xDF8, TEX_LUT_DATA_ADDR)
    struct.pack_into("<I", data, p + 0xE38, draw_mode_e38)
    struct.pack_into("<f", data, p + 0xE4C, float_e4c)
    struct.pack_into("<I", data, p + 0xE64, dword_e64)
    data[p + 0xE74] = byte_e74 & 0xFF
    struct.pack_into("<IIII", data, p + 0xE78, *tex_cube_slots)

    # Register flags (+0x426 + reg) and values (+0x4E4 + reg * 4)
    for reg in range(0xBD):
        data[p + 0x426 + reg] = 1 if (reg % 2 == 0) else 0
        struct.pack_into("<I", data, p + 0x4E4 + reg * 4, 0xA000 + reg)
        struct.pack_into("<I", data, pass_slot + 0x100C + reg * 4, 0xB000 + reg)

    # Re-apply explicit PassState fields that overlap the 0x4E4..0x7D4 register table
    struct.pack_into("<I", data, p + 0x540, dword_540)
    struct.pack_into("<I", data, p + 0x544, dword_544)
    struct.pack_into("<I", data, p + 0x590, dword_590)
    struct.pack_into("<I", data, p + 0x624, dword_624)
    struct.pack_into("<I", data, p + 0x7C0, dword_7c0)

    # Pre-baked TexObj structs returned by func_002aa908(idx)
    for tidx in range(8):
        tobj = TEX_OBJ_BASE - DATA + tidx * 0x1000
        lut0 = TEX_BAKED_LUT_BASE + tidx * 0x1000 + 0x000
        lut1 = TEX_BAKED_LUT_BASE + tidx * 0x1000 + 0x400
        lut2 = TEX_BAKED_LUT_BASE + tidx * 0x1000 + 0x800
        struct.pack_into("<III", data, tobj + 0x804, lut0, lut1, lut2)
        struct.pack_into("<I", data, tobj + 0x81C, 0)
        for w in range(256):
            struct.pack_into("<I", data, lut0 - DATA + w * 4, 0x10000000 | (tidx << 16) | w)
            if w < 128:
                struct.pack_into("<I", data, lut1 - DATA + w * 4, 0x20000000 | (tidx << 16) | w)
            if w < 16:
                struct.pack_into("<I", data, lut2 - DATA + w * 4, (tidx + 1) * 0x11 + w)
    if dirty_regs:
        for reg in dirty_regs:
            w = reg >> 5
            b = reg & 0x1F
            cur = struct.unpack_from("<I", data, p + 0x7D8 + w * 4)[0]
            struct.pack_into("<I", data, p + 0x7D8 + w * 4, cur | (1 << b))

    # UniformDescriptor & MatrixBlocks
    ud = UNIFORM_DESC_ADDR - DATA
    struct.pack_into("<IIIII", data, ud, UNIFORM_DATA0_ADDR, uniform_count_04, UNIFORM_DATA8_ADDR, uniform_count_0c, MATRIX_BASE_ADDR)
    mb = MATRIX_BASE_ADDR - DATA
    struct.pack_into("<II", data, mb + 0 * 232 + 0x30, MATRIX_DATA_ADDR, matrix_count_418)
    struct.pack_into("<II", data, mb + 1 * 232 + 0x30, MATRIX_DATA_ADDR + 0x100, matrix_count_41c)

    for off_base in (UNIFORM_DATA0_ADDR, UNIFORM_DATA8_ADDR, MATRIX_DATA_ADDR, SPAN_DATA_348_ADDR, SPAN_DATA_1B4_ADDR, TEX_LUT_DATA_ADDR):
        rel = off_base - DATA
        for i in range(256):
            struct.pack_into("<I", data, rel + i * 4, (off_base & 0xFFFF0000) | i)

    return {
        "data": bytes(data),
        "dirty_flags": dirty_flags,
        "prev_flag_424": prev_flag_424,
        "invalid_tex_idx": invalid_tex_idx,
    }


class Harness:
    def __init__(self, image: bytes, code_pair: tuple[bytes, bytes] | None, case: dict):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0xF << 20)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        self.uc.mem_write(DATA, case["data"])

        # Initialize pinned globals
        self.uc.mem_write(GLOBAL_GPU_CMD_CURSOR, struct.pack("<I", CMD_BUF_ADDR))
        self.uc.mem_write(GLOBAL_GPU_CMD_END, struct.pack("<I", CMD_BUF_ADDR + CMD_BUF_SIZE))
        self.uc.mem_write(
            GLOBAL_GPU_PIPELINE,
            struct.pack("<IIII", 0, 0, PASS_SLOT_ADDR, case["prev_flag_424"] & 0xFFFFFFFF),
        )
        self.uc.mem_write(GLOBAL_LCD_GPU_STATE, struct.pack("<I", LCD_GPU_ADDR))
        self.uc.mem_write(GLOBAL_TEX_ALLOC_CB, struct.pack("<I", TEX_ALLOC_CB_ADDR))
        reg_map = b"".join(struct.pack("<I", 0x000F0000 | r) for r in range(256))
        self.uc.mem_write(GLOBAL_PICA_REG_MAP, reg_map)

        if code_pair is not None:
            code, rodata = code_pair
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.log: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, GPU_ARG_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R1, case["dirty_flags"] & 0xFFFFFFFF)
        for i in range(4, 12):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), 0xA0000000 + i)
        for i in range(8, 12):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_D{i}"), 0x4008000000000000 + i)
        self.uc.reg_write(arm.UC_ARM_REG_SP, SP_INIT)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN_ADDR)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._invalid)

    def _invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _r(self, idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{idx}")) & 0xFFFFFFFF

    def _code(self, uc, address, size, _):
        if address == RETURN_ADDR:
            self.stopped = True
            uc.emu_stop()
            return
        if address not in ALL_CALLEES:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        lr = uc.reg_read(arm.UC_ARM_REG_LR) & 0xFFFFFFFF
        entry: dict = {"fn": CALLEE_NAMES[address]}

        if address == 0x002AA908:  # u32 func_002aa908(u32 index)
            entry["args"] = [r0]
            ret = 0 if r0 == self.case["invalid_tex_idx"] else (TEX_OBJ_BASE + (r0 & 7) * 0x1000)
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
        elif address in (0x002AA938, 0x002AAA1C):  # (reg, count, data)
            nbytes = min(r1, 0x200) * 4
            payload = bytes(uc.mem_read(r2, nbytes)).hex() if (r1 > 0 and r2 != 0) else ""
            entry["args"] = [hex(r0), r1, payload]
        elif address == 0x002AABB0:  # (reg, count)
            entry["args"] = [hex(r0), r1]
        elif address == TEX_ALLOC_CB_ADDR:  # (size, align, flags, extra)
            entry["args"] = [hex(r0), hex(r1), r2, hex(r3)]
            uc.reg_write(arm.UC_ARM_REG_R0, TEX_ALLOC_BUF_ADDR)

        self.log.append(entry)
        uc.reg_write(arm.UC_ARM_REG_PC, lr)

    def run(self) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN_ADDR, timeout=2_000_000, count=300_000)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"error": str(exc), "pc": hex(self.uc.reg_read(arm.UC_ARM_REG_PC))}

        gp_ok = (
            (self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF) == SP_INIT
            and all(
                (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{i}")) & 0xFFFFFFFF) == 0xA0000000 + i
                for i in range(4, 12)
            )
            and all(
                (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_D{i}")) & 0xFFFFFFFFFFFFFFFF)
                == 0x4008000000000000 + i
                for i in range(8, 12)
            )
        )
        cmd_cursor = struct.unpack("<I", self.uc.mem_read(GLOBAL_GPU_CMD_CURSOR, 4))[0]
        cmd_len = max(0, min(CMD_BUF_SIZE, cmd_cursor - CMD_BUF_ADDR))
        cmd_bytes = bytes(self.uc.mem_read(CMD_BUF_ADDR, cmd_len))
        pipeline_mem = bytes(self.uc.mem_read(GLOBAL_GPU_PIPELINE, 16))
        pass_slot_mem = bytes(self.uc.mem_read(PASS_SLOT_ADDR, PASS_SLOT_SIZE))
        gpu_arg_mem = bytes(self.uc.mem_read(GPU_ARG_ADDR, GPU_STRUCT_SIZE))
        lcd_gpu_mem = bytes(self.uc.mem_read(LCD_GPU_ADDR, GPU_STRUCT_SIZE))
        pass_mem = bytes(self.uc.mem_read(PASS_ADDR, PASS_STRUCT_SIZE))
        pc = self.uc.reg_read(arm.UC_ARM_REG_PC) & 0xFFFFFFFF
        return {
            "stopped": self.stopped or (pc == RETURN_ADDR),
            "fault": self.fault,
            "abi_preserved": gp_ok,
            "cmd_cursor": cmd_cursor,
            "cmd_bytes": cmd_bytes,
            "pipeline_mem": pipeline_mem,
            "pass_slot_mem": pass_slot_mem,
            "gpu_arg_mem": gpu_arg_mem,
            "lcd_gpu_mem": lcd_gpu_mem,
            "pass_mem": pass_mem,
            "log": self.log,
        }


def _first_diff(label: str, a: bytes, b: bytes) -> str:
    for off in range(0, min(len(a), len(b)), 4):
        if a[off : off + 4] != b[off : off + 4]:
            return f"{label} mismatch at +0x{off:x}: {a[off:off+4].hex()} != {b[off:off+4].hex()}"
    return f"{label} length mismatch {len(a)} != {len(b)}"


def compare_outputs(orig: dict, cand: dict) -> tuple[bool, str | None]:
    if not (orig["stopped"] and cand["stopped"]):
        return False, "execution did not stop cleanly"
    if orig["fault"] is not None or cand["fault"] is not None:
        return False, f"fault orig={orig['fault']} cand={cand['fault']}"
    if not cand["abi_preserved"]:
        return False, "ABI (r4..r11, d8..d11, sp) not preserved"
    if orig["cmd_cursor"] != cand["cmd_cursor"]:
        return False, f"cmd_cursor mismatch 0x{orig['cmd_cursor']:x} != 0x{cand['cmd_cursor']:x}"
    if orig["cmd_bytes"] != cand["cmd_bytes"]:
        return False, _first_diff("cmd_bytes", orig["cmd_bytes"], cand["cmd_bytes"])
    if orig["pipeline_mem"] != cand["pipeline_mem"]:
        return False, _first_diff("pipeline_mem", orig["pipeline_mem"], cand["pipeline_mem"])
    if orig["pass_slot_mem"] != cand["pass_slot_mem"]:
        return False, _first_diff("pass_slot_mem", orig["pass_slot_mem"], cand["pass_slot_mem"])
    if orig["gpu_arg_mem"] != cand["gpu_arg_mem"]:
        return False, _first_diff("gpu_arg_mem", orig["gpu_arg_mem"], cand["gpu_arg_mem"])
    if orig["lcd_gpu_mem"] != cand["lcd_gpu_mem"]:
        return False, _first_diff("lcd_gpu_mem", orig["lcd_gpu_mem"], cand["lcd_gpu_mem"])
    if orig["pass_mem"] != cand["pass_mem"]:
        return False, _first_diff("pass_mem", orig["pass_mem"], cand["pass_mem"])
    if orig["log"] != cand["log"]:
        for idx, (o_e, c_e) in enumerate(zip(orig["log"], cand["log"])):
            if o_e != c_e:
                return False, f"callee log[{idx}] mismatch: {o_e} != {c_e}"
        return False, f"callee log length mismatch {len(orig['log'])} != {len(cand['log'])}"
    return True, None


def build_cases() -> list[tuple[str, dict]]:
    return [
        (
            "stage1_null_pass_early_return",
            make_case_data(dirty_flags=0x1FFF, null_pass=True, scissor_enabled=0),
        ),
        (
            "stage1_scissor_enabled_clamped",
            make_case_data(
                dirty_flags=0x1000,
                scissor_enabled=1,
                scissor_rect=(-10, -5, 500, 300),
                screen_size=(400, 240),
            ),
        ),
        (
            "stage1_scissor_disabled",
            make_case_data(dirty_flags=0x1000, scissor_enabled=0, screen_size=(400, 240)),
        ),
        (
            "stage2_tev_config_changed",
            make_case_data(dirty_flags=0x0004, byte_424=1, prev_flag_424=0),
        ),
        (
            "stage3_vs_uniforms_424_on",
            make_case_data(dirty_flags=0x0001, byte_424=1, uniform_count_04=6, uniform_count_0c=3),
        ),
        (
            "stage3_vs_uniforms_424_off_split",
            make_case_data(dirty_flags=0x0001, byte_424=0, uniform_count_04=0x205, uniform_count_0c=2),
        ),
        (
            "stage4_vs_inverted_bitmasks",
            make_case_data(dirty_flags=0x0004, byte_424=1, gpu_arg_flags=0x01800000),
        ),
        (
            "stage5_vs_matrix_regs",
            make_case_data(
                dirty_flags=0x0008,
                byte_424=1,
                gpu_arg_flags=0x00600000,
                matrix_count_41c=2,
                matrix_count_418=3,
            ),
        ),
        (
            "stage6_lighting_sort_and_emit",
            make_case_data(
                dirty_flags=0x0200,
                gpu_arg_flags=0x00008042,
                byte_424=1,
                lights=[
                    (0, 1, 1, 300),
                    (2, 0, 0, 100),
                    (5, 1, 1, 150),
                    (9, 1, 1, 200),
                ],
            ),
        ),
        (
            "stage7_8_9_10_13_14_15_tables_and_spans",
            make_case_data(
                dirty_flags=0x0032,
                lcd_flags_04=0x0032,
                byte_424=1,
                count_344=6,
                count_1b0=6,
                dirty_regs=[0x00, 0x01, 0x09, 0x17, 0x54, 0xBC],
            ),
        ),
        (
            "stage10_noncontiguous_spans",
            make_case_data(
                dirty_flags=0x0010,
                lcd_flags_04=0,
                count_344=8,
                mask_348=(0xB5, 0, 0),
                count_1b0=8,
                mask_1b4=(0x6D, 0, 0),
            ),
        ),
        (
            "stage11_fog_depth_near_zero_byte0c",
            make_case_data(
                dirty_flags=0x0400,
                float_e4c=0.0,
                float_4c=(12.5, 3.25),
                float_44=2.0,
                byte_54=1,
                dword_68c=0,
                byte_0c=1,
            ),
        ),
        (
            "stage11_fog_depth_nonzero_near",
            make_case_data(
                dirty_flags=0x0400,
                float_e4c=1.5,
                float_44=4.0,
                byte_54=1,
                dword_68c=1,
                byte_0c=0,
                dword_540=0xDEADBEEF,
                dword_544=0xCAFEBABE,
            ),
        ),
        (
            "stage12_cull_mode_override",
            make_case_data(dirty_flags=0x0020, dword_624=7, byte_e74=0),
        ),
        (
            "stage16_textures_and_cube_luts",
            make_case_data(
                dirty_flags=0x0040,
                dword_590=1,
                dword_a0c=0x3F,
                dword_7c0=0,
                dword_624=0,
                gpu_arg_flags=0x02004008,
            ),
        ),
        (
            "stage16_tex_e64_branch",
            make_case_data(
                dirty_flags=0x0040,
                dword_590=0,
                dword_a0c=0,
                dword_624=1,
                gpu_arg_flags=0x00004010,
            ),
        ),
        (
            "stage16_cube_lut_mode7",
            make_case_data(
                dirty_flags=0x0040,
                dword_590=0,
                dword_a0c=0,
                dword_624=7,
                gpu_arg_flags=0x02004000,
            ),
        ),
        (
            "stage17_draw_mode_6030",
            make_case_data(
                dirty_flags=0x0800,
                draw_mode_e38=0x6030,
                dword_644=0,
                byte_64a_64d=(1, 1, 1, 0),
                byte_658=1,
                byte_65c=1,
            ),
        ),
        (
            "stage17_draw_mode_6048",
            make_case_data(dirty_flags=0x0800, draw_mode_e38=0x6048, dword_644=0),
        ),
        (
            "stage17_draw_mode_6051",
            make_case_data(dirty_flags=0x0800, draw_mode_e38=0x6051, dword_644=0),
        ),
        (
            "all_stages_combined",
            make_case_data(
                dirty_flags=0x1FFF,
                gpu_arg_flags=0xFFFFFFFF,
                lcd_flags_04=0xFFFFFFFF,
                byte_424=1,
                scissor_enabled=1,
                lights=[(1, 1, 1, 200), (4, 0, 0, 50)],
                count_344=4,
                count_1b0=4,
                dirty_regs=[0x01, 0x09, 0x17],
                dword_590=1,
                dword_a0c=0x03,
                dword_624=0,
                draw_mode_e38=0x6030,
            ),
        ),
    ]


def run_differential(image: bytes, code_pair: tuple[bytes, bytes]) -> dict:
    cases_out = []
    first_failure = None
    for name, case in build_cases():
        orig = Harness(image, None, case).run()
        cand = Harness(image, code_pair, case).run()
        passed, reason = compare_outputs(orig, cand)
        rec = {
            "name": name,
            "passed": passed,
            "abi_preserved": cand["abi_preserved"],
            "orig_calls": len(orig["log"]),
            "cand_calls": len(cand["log"]),
        }
        if not passed and first_failure is None:
            first_failure = {
                "case": name,
                "reason": reason,
                "orig_calls": len(orig["log"]),
                "cand_calls": len(cand["log"]),
            }
        cases_out.append(rec)
    return {
        "passed": all(c["passed"] for c in cases_out),
        "cases": cases_out,
        "first_failure": first_failure,
    }


def make_mutants(src_text: str) -> list[tuple[str, str]]:
    m1_target = "mode = 3;"
    assert m1_target in src_text
    m1 = src_text.replace(m1_target, "mode = 1;", 1)

    m2_target = "EmitCmd(3u, 0x000F0114u);"
    assert m2_target in src_text
    m2 = src_text.replace(m2_target, "EmitCmd(0u, 0x000F0114u);", 1)

    m3_target = "return (sign << 23) | (static_cast<u32>(exp) << 16) | mant;"
    assert m3_target in src_text
    m3 = src_text.replace(m3_target, "return (sign << 23) | (static_cast<u32>(exp) << 15) | mant;", 1)

    return [
        ("mutant_wrong_scissor_mode", m1),
        ("mutant_wrong_mode6051_cmd114", m2),
        ("mutant_wrong_depth_exp_shift", m3),
    ]


def run(image_path: Path, out_dir: Path, overwrite: bool = False) -> dict:
    if out_dir.exists():
        if not overwrite:
            raise FileExistsError(f"{out_dir} exists; pass --overwrite")
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    ref_bytes = image[FUNC - TEXT : FUNC_END - TEXT]
    assert hashlib.sha256(ref_bytes).hexdigest() == REFERENCE_SHA256
    assert ref_bytes[:16] == ENTRY_BYTES

    src_path = ROOT / "experiments/semantic_equivalence/h18_00133568_candidate.cpp"
    code_pair, meta = compile_candidate(out_dir, src_path, "candidate")
    diff = run_differential(image, code_pair)

    src_text = src_path.read_text(encoding="utf-8")
    neg_controls = []
    for m_name, m_text in make_mutants(src_text):
        m_src = out_dir / f"{m_name}.cpp"
        m_src.write_text(m_text, encoding="utf-8")
        m_code_pair, _ = compile_candidate(out_dir, m_src, m_name)
        m_diff = run_differential(image, m_code_pair)
        neg_controls.append(
            {
                "name": m_name,
                "detected": not m_diff["passed"],
                "first_failure_case": (m_diff["first_failure"] or {}).get("case"),
            }
        )

    report = {
        "symbol": "func_00133568",
        "address": hex(FUNC),
        "original_size": FUNC_SIZE,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": diff["passed"] and all(c["detected"] for c in neg_controls),
        "cases": diff["cases"],
        "first_failure": diff["first_failure"],
        "negative_controls": neg_controls,
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for func_00133568 (0x00133568)."
    )
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument(
        "--output", "--output-dir", dest="output_dir", type=Path, default=ROOT / "build/h18_00133568"
    )
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(args.image, args.output_dir, overwrite=args.overwrite)
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
