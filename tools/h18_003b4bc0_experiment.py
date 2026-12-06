#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003b4bc0 (Result party/stock & EXP renderer)."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_003b4bc0_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003b4bc0-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003B4BC0
FUNC_END = 0x003B6150
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 5520 bytes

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
WORK_ADDR = DATA_ADDR + 0x00000        # 0xE000 bytes
PARTY_ADDR = DATA_ADDR + 0x10000       # 0x1000 bytes
RENDER_BASE_ADDR = DATA_ADDR + 0x12000 # +0x12AC and +0x130C
LAYOUT_NODES_ADDR = DATA_ADDR + 0x14000
SUB_COORDS_ADDR = DATA_ADDR + 0x18000
STR_BUF_ADDR = DATA_ADDR + 0x19000
CALLBACK_STUB_ADDR = DATA_ADDR + 0x1A000

GLOBAL_44EA00 = 0x0044EA00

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

CALLEE_VFP_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
]
CALLEE_VFP_SENTINELS = [0x3FF0000000000000 + i * 0x0001000100010001 for i in range(3)]

CALLEE_ADDRS = [
    0x0026A9FC,  # camp_func_0026a9fc
    0x0029A418,  # func_0029a418
    0x0029ABC0,  # battle_func_0029abc0
    0x0029AD98,  # ui_func_0029ad98
    0x0029CB94,  # script_vm_func_0029cb94
    0x0029D080,  # camp_func_0029d080
    0x0029D8FC,  # ui_func_0029d8fc
    0x0029F248,  # camp_func_0029f248
    0x002A89E4,  # camp_func_002a89e4
    0x002AE394,  # script_vm_func_002ae394
    0x002B6F74,  # camp_func_002b6f74
    0x002BCFF0,  # engine_func_002bcff0
    0x002BD258,  # camp_func_002bd258
    0x002BD3EC,  # script_vm_func_002bd3ec
    0x002BE16C,  # engine_func_002be16c
    0x002BE77C,  # ui_func_002be77c
    0x002BE7FC,  # ui_func_002be7fc (Thumb blx target)
    0x002BEF70,  # shop_func_002bef70
    0x002BEF7C,  # ui_func_002bef7c
    0x002BF460,  # ui_func_002bf460
    0x002BF558,  # func_002bf558
    0x002BF6D0,  # camp_func_002bf6d0
    0x002BF710,  # ui_func_002bf710
    0x002C5FA4,  # battle_func_002c5fa4
    0x003340DC,  # battle_func_003340dc
]

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


def s16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if (v & 0x8000) else v


def u32_to_f32(v: int) -> float:
    return round(struct.unpack("<f", struct.pack("<I", v & 0xFFFFFFFF))[0], 5)


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.hex()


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
            obj, "h18_003b4bc0_candidate", INJECT_ADDR, RODATA_ADDR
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
    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    text_size = max(0x00400000, ((len(image) + 0xFFF) // 0x1000) * 0x1000)
    uc.mem_map(CODE_BASE, text_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Initialize work struct (0xE000 bytes)
    idx = case.get("idx", 1)
    slot_id = case.get("slot_id", 2)
    mode = case.get("mode", 0)
    anim_t = case.get("anim_t", 0)
    uc.mem_write(WORK_ADDR + 0xCF78, struct.pack("<i", idx))
    uc.mem_write(WORK_ADDR + idx * 0x620 + 0x3654, struct.pack("<b", slot_id))
    uc.mem_write(WORK_ADDR + 0x3534, struct.pack("<i", mode))
    uc.mem_write(WORK_ADDR + 0x3544, struct.pack("<i", anim_t))
    uc.mem_write(WORK_ADDR + 0x414, struct.pack("<f", case.get("panel_alpha", 0.75)))
    uc.mem_write(WORK_ADDR + 0x628, struct.pack("<I", case.get("header_sprite", 0x301)))
    uc.mem_write(WORK_ADDR + 0x6D0, struct.pack("<f", case.get("anim_alpha_6d0", 0.45)))
    uc.mem_write(WORK_ADDR + 0xD2C4, struct.pack("<I", case.get("filter_val", 0x42)))

    # Active party entries: work + 0xD100 + i*2 + {0x14: demon_id, 0x24: lv_delta}
    active_demons = case.get("active_demons", [101, 0, 103, 104, 105, 106, 107, 108])
    for i, did in enumerate(active_demons[:8]):
        entry = WORK_ADDR + 0xD100 + i * 2
        uc.mem_write(entry + 0x14, struct.pack("<H", did))
        uc.mem_write(entry + 0x24, struct.pack("<H", 0x1200 | ((i + 1) & 0xFF)))

    # Active/stock fade & level-up flags
    for i in range(8):
        fade = 1 if i in case.get("fade_slots", []) else 0
        uc.mem_write(WORK_ADDR + 0xD2D0 + i, struct.pack("<B", fade))
        act_lvup = 1 if i in case.get("active_lvup_slots", []) else 0
        uc.mem_write(WORK_ADDR + 0x7C8 + i * 0x8C + 0x5C, struct.pack("<h", act_lvup))
        uc.mem_write(WORK_ADDR + 0x7C8 + i * 0x8C + 0x20, struct.pack("<f", 0.25 + i * 0.05))
        stk_lvup = 1 if i in case.get("stock_lvup_slots", []) else 0
        uc.mem_write(WORK_ADDR + 0xC28 + i * 0x8C + 0x5C, struct.pack("<h", stk_lvup))
        uc.mem_write(WORK_ADDR + 0xC28 + i * 0x8C + 0x20, struct.pack("<f", 0.35 + i * 0.05))
        uc.mem_write(WORK_ADDR + 0x357E + i * 2, struct.pack("<h", case.get("active_state_id", 10 + i)))
        uc.mem_write(WORK_ADDR + 0x358E + i * 2, struct.pack("<h", case.get("stock_state_id", 20 + i)))

    # Party struct
    uc.mem_write(PARTY_ADDR + 0x46, struct.pack("<H", case.get("title_id", 7)))
    stock_demons = case.get("stock_demons", [201, 202, 0, 204, 205, 206, 207, 208])
    for i, did in enumerate(stock_demons[:8]):
        uc.mem_write(PARTY_ADDR + 0x34 + i * 2, struct.pack("<H", did))

    work_before = bytes(uc.mem_read(WORK_ADDR, 0xE000))

    # Render state slots (+0x12AC and +0x130C)
    uc.mem_write(GLOBAL_44EA00, struct.pack("<I", RENDER_BASE_ADDR))
    for slot_off in (0x12AC, 0x130C):
        s_addr = RENDER_BASE_ADDR + slot_off
        uc.mem_write(s_addr + 0x00, struct.pack("<I", case.get("rs_index", 1)))
        uc.mem_write(s_addr + 0x08, struct.pack("<4I", 0, case.get("rs_init_val", 0), 0, 0))
        uc.mem_write(s_addr + 0x18, struct.pack("<B", case.get("rs_dirty", 0)))
        uc.mem_write(s_addr + 0x1C, struct.pack("<I", CALLBACK_STUB_ADDR))

    # Layout nodes & sub-coords
    uc.mem_write(SUB_COORDS_ADDR, struct.pack("<2h", 120, 16))
    for nid in range(0x400):
        n_addr = LAYOUT_NODES_ADDR + nid * 16
        nx = (nid & 0x3F) - 10
        ny = ((nid >> 2) & 0x3F) - 5
        uc.mem_write(n_addr + 0x08, struct.pack("<2hI", nx, ny, SUB_COORDS_ADDR))

    # Strings
    uc.mem_write(STR_BUF_ADDR + 0x00, b"HERO\x00")
    uc.mem_write(STR_BUF_ADDR + 0x20, b"SAMURAI\x00")
    uc.mem_write(STR_BUF_ADDR + 0x40, b"DEMON\x00")

    # Stubs
    for addr in CALLEE_ADDRS:
        if addr == 0x002BE7FC:
            # 0x002BE7FC is called via Thumb blx in original, and ARM/Thumb in candidate.
            # Put Thumb bx lr at 0x002BE7FC and ARM bx lr at 0x002BE7FE? No, handle return in hook!
            uc.mem_write(addr, struct.pack("<HH", 0x4770, 0x4770))
        else:
            uc.mem_write(addr, BX_LR_BYTES)
    uc.mem_write(CALLBACK_STUB_ADDR, BX_LR_BYTES)

    trace: list[list[Any]] = []
    highlight_ids = set(case.get("highlight_ids", []))
    gray_ids = set(case.get("gray_ids", []))

    def stack_args(n: int) -> list[int]:
        sp = uc.reg_read(A.UC_ARM_REG_SP)
        return list(struct.unpack(f"<{n}I", bytes(uc.mem_read(sp, 4 * n))))

    def on_callee(uc_inst: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)

        if addr == 0x002A89E4:
            trace.append(["camp_002a89e4", s32(r0)])
            uc_inst.reg_write(A.UC_ARM_REG_R0, PARTY_ADDR)
        elif addr == 0x002BF558:
            sa = stack_args(2)
            trace.append(["func_002bf558", r0, r1, r2, s32(r3), s32(sa[0]), sa[1]])
        elif addr == 0x002BF460:
            sa = stack_args(2)
            trace.append(["ui_002bf460", r0, r1, r2, s32(r3), s32(sa[0]), sa[1]])
        elif addr == 0x002BF6D0:
            trace.append(["camp_002bf6d0", r0, r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, LAYOUT_NODES_ADDR + (r1 & 0x3FF) * 16)
        elif addr == 0x002BD3EC:
            trace.append(["script_002bd3ec"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x00)
        elif addr == 0x002BD258:
            trace.append(["camp_002bd258", r0 & 0xFFFF])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x20)
        elif addr == 0x002BCFF0:
            trace.append(["engine_002bcff0", r0 & 0xFFFF])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x40)
        elif addr == 0x002BE7FC:
            fmt_hex = read_cstr(uc_inst, r1)
            if fmt_hex == "2573":  # "%s"
                src_hex = read_cstr(uc_inst, r2)
                out_bytes = bytes.fromhex(src_hex) + b"\x00"
            else:
                out_bytes = bytes.fromhex(fmt_hex) + b"\x00"
            uc_inst.mem_write(r0, out_bytes)
            trace.append(["ui_002be7fc", fmt_hex, out_bytes[:-1].hex()])
            # Return directly to LR (handles both ARM and Thumb callers)
            lr = uc_inst.reg_read(A.UC_ARM_REG_LR)
            cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
            if lr & 1:
                uc_inst.reg_write(A.UC_ARM_REG_CPSR, cpsr | 0x20)
            else:
                uc_inst.reg_write(A.UC_ARM_REG_CPSR, cpsr & ~0x20)
            uc_inst.reg_write(A.UC_ARM_REG_PC, lr & ~1)
        elif addr == 0x002BE77C:
            txt_hex = read_cstr(uc_inst, r2)
            s_vals = [
                u32_to_f32(uc_inst.reg_read(reg))
                for reg in (A.UC_ARM_REG_S0, A.UC_ARM_REG_S1, A.UC_ARM_REG_S2, A.UC_ARM_REG_S3, A.UC_ARM_REG_S4)
            ]
            trace.append(["ui_002be77c", r0, r1, txt_hex] + s_vals)
        elif addr == 0x0029AD98:
            val = case.get("active_count", 4)
            trace.append(["ui_0029ad98", val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val)
        elif addr == 0x0029CB94:
            val = case.get("stock_count", 4)
            trace.append(["script_0029cb94", r0 == PARTY_ADDR, val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val)
        elif addr == 0x0029F248:
            if r0 == WORK_ADDR + 0xD04C:
                val = case.get("active_sel", 0)
            elif r0 == WORK_ADDR + 0xD0B0:
                val = case.get("stock_sel", 0)
            else:
                val = 0
            trace.append(["camp_0029f248", r0 - WORK_ADDR, val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val)
        elif addr == 0x002BEF7C:
            val = case.get("anim_x_6b0", 12) if r0 == WORK_ADDR + 0x6B0 else case.get("anim_x_480", 7)
            trace.append(["ui_002bef7c", r0 - WORK_ADDR, val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif addr == 0x002BEF70:
            val = case.get("anim_y_6b0", -6) if r0 == WORK_ADDR + 0x6B0 else case.get("anim_y_480", 3)
            trace.append(["shop_002bef70", r0 - WORK_ADDR, val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif addr == 0x002BF710:
            alpha = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            trace.append(["ui_002bf710", alpha])
        elif addr == 0x0029D080:
            did = r2 & 0xFFFF
            ret = 1 if did in highlight_ids else 0
            trace.append(["camp_0029d080", r0 - WORK_ADDR, r1, did, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0026A9FC:
            did = r0 & 0xFFFF
            ret = 0 if did in gray_ids else 1
            trace.append(["camp_0026a9fc", did, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x002B6F74:
            sa = stack_args(2)
            trace.append(["camp_002b6f74", s16(r0), s32(r1), s32(r2), r3, sa[0], sa[1]])
        elif addr == 0x002AE394:
            did = r0 & 0xFFFF
            ret = 10 + (did & 0xF)
            trace.append(["script_002ae394", did, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x003340DC:
            did = r0 & 0xFFFF
            ret = did * 100 + s32(r1)
            trace.append(["battle_003340dc", did, s32(r1), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        elif addr == 0x0029ABC0:
            did = r0 & 0xFFFF
            ret = did * 50 + 7
            trace.append(["battle_0029abc0", did, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
        elif addr == 0x002BE16C:
            sa = stack_args(4)
            fmt_hex = read_cstr(uc_inst, sa[2])
            trace.append(["engine_002be16c", r0, s32(r1), s32(r2), r3, sa[0], sa[1], fmt_hex, s32(sa[3])])
        elif addr == 0x002C5FA4:
            ret = 100 + r1
            trace.append(["battle_002c5fa4", r0, r1, r2, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029D8FC:
            ret = case.get("detail_status", 0)
            trace.append(["ui_0029d8fc", s16(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x0029A418:
            sa = stack_args(1)
            trace.append(["func_0029a418", s32(r0), s32(r1), s32(r2), s32(r3), sa[0]])
        elif addr == CALLBACK_STUB_ADDR:
            trace.append(["render_callback", r0])

    for addr in CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=CALLBACK_STUB_ADDR, end=CALLBACK_STUB_ADDR)

    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, case.get("x_offset", 0) & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, case.get("y_offset", 0) & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)

    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_REGS, CALLEE_SENTINELS))
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS))
    )
    work_readonly_ok = bytes(uc.mem_read(WORK_ADDR, 0xE000)) == work_before
    rs_12ac = bytes(uc.mem_read(RENDER_BASE_ADDR + 0x12AC, 0x20))
    rs_130c = bytes(uc.mem_read(RENDER_BASE_ADDR + 0x130C, 0x20))

    return {
        "abi_ok": abi_ok,
        "work_readonly_ok": work_readonly_ok,
        "rs_12ac": rs_12ac.hex(),
        "rs_130c": rs_130c.hex(),
        "trace": trace,
    }


def build_cases() -> list[dict[str, Any]]:
    return [
        {
            "name": "mode_0_default_active_and_stock",
            "mode": 0,
            "x_offset": 10,
            "y_offset": -4,
            "active_count": 4,
            "stock_count": 3,
            "highlight_ids": [101, 202],
            "gray_ids": [201],
        },
        {
            "name": "mode_2_stock_detail_status_1",
            "mode": 2,
            "x_offset": 0,
            "y_offset": 0,
            "active_count": 3,
            "stock_count": 4,
            "stock_sel": 1,
            "detail_status": 1,
            "rs_dirty": 1,
        },
        {
            "name": "mode_3_active_detail_status_4_stock_highlight",
            "mode": 3,
            "x_offset": -12,
            "y_offset": 8,
            "active_count": 4,
            "stock_count": 4,
            "active_sel": 2,
            "stock_sel": 1,
            "detail_status": 4,
            "highlight_ids": [103, 202],
            "gray_ids": [202],
        },
        {
            "name": "mode_4_anim_t0_and_lvup_badge",
            "mode": 4,
            "anim_t": 0,
            "active_sel": 0,
            "active_lvup_slots": [0, 2],
            "active_count": 4,
            "stock_count": 2,
            "rs_dirty": 1,
        },
        {
            "name": "mode_4_anim_t3_scroll_offset",
            "mode": 4,
            "anim_t": 3,
            "active_sel": 2,
            "active_lvup_slots": [2],
            "active_count": 4,
            "stock_count": 2,
            "anim_x_6b0": 15,
            "anim_y_6b0": -9,
        },
        {
            "name": "mode_5_fade_slots_and_stock_detail",
            "mode": 5,
            "anim_t": 2,
            "fade_slots": [0, 2],
            "stock_sel": 3,
            "detail_status": 2,
            "active_count": 4,
            "stock_count": 5,
        },
        {
            "name": "mode_10_active_and_stock_lvup_badges",
            "mode": 10,
            "active_lvup_slots": [1, 3],
            "stock_lvup_slots": [0, 3],
            "active_count": 4,
            "stock_count": 4,
            "rs_init_val": 101,
        },
        {
            "name": "empty_counts_and_zero_ids",
            "mode": 0,
            "active_count": 0,
            "stock_count": 0,
            "active_demons": [0] * 8,
            "stock_demons": [0] * 8,
        },
    ]


def run_differential(output_dir: Path) -> dict[str, Any]:
    image = BIN.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    cases = build_cases()

    results = []
    failures = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        passed = (
            orig["abi_ok"]
            and cand["abi_ok"]
            and orig["work_readonly_ok"]
            and cand["work_readonly_ok"]
            and orig["rs_12ac"] == cand["rs_12ac"]
            and orig["rs_130c"] == cand["rs_130c"]
            and orig["trace"] == cand["trace"]
        )
        entry = {
            "name": case["name"],
            "pass": passed,
            "abi_ok": cand["abi_ok"],
            "work_readonly_ok": cand["work_readonly_ok"],
            "trace_len": len(cand["trace"]),
        }
        results.append(entry)
        if not passed:
            failures.append(case["name"])

    # Compiled mutant negative controls
    mutants = [
        ("mutant_skip_stock_loop_detected", ["H18_MUTANT_SKIP_STOCK_LOOP"]),
        ("mutant_wrong_render_slot_detected", ["H18_MUTANT_WRONG_RENDER_SLOT"]),
        ("mutant_bad_mode3_color_detected", ["H18_MUTANT_BAD_MODE3_COLOR"]),
    ]
    neg_controls: dict[str, bool] = {}
    for label, defs in mutants:
        m_code, m_rodata, _ = compile_candidate(defs)
        detected = False
        for case in cases:
            orig = execute_case(image, None, b"", case)
            mut = execute_case(image, m_code, m_rodata, case)
            if (
                orig["trace"] != mut["trace"]
                or orig["rs_12ac"] != mut["rs_12ac"]
                or orig["rs_130c"] != mut["rs_130c"]
            ):
                detected = True
                break
        neg_controls[label] = detected

    report = {
        "target_address": f"0x{FUNC_ADDR:08x}",
        "target_symbol": "Ui_DemonCompendiumSearch",
        "original_size_bytes": ORIG_SIZE,
        "candidate_size_bytes": meta["candidate_size_bytes"],
        "rodata_size_bytes": meta["rodata_size_bytes"],
        "source_sha256": meta["source_sha256"],
        "object_sha256": meta["object_sha256"],
        "candidate_sha256": meta["candidate_sha256"],
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": neg_controls,
    }

    output_dir.mkdir(parents=True, exist_ok=True)
    (output_dir / "differential.json").write_text(
        json.dumps(report, indent=2), encoding="utf-8"
    )
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Output directory for differential.json",
    )
    p.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow overwriting an existing output directory",
    )
    return p.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    if args.output_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {args.output_dir}", file=sys.stderr)
        return 1
    report = run_differential(args.output_dir)
    ok = not report["failures"] and all(report["negative_controls"].values())
    print(
        f"0x{FUNC_ADDR:08x}: cases={report['case_count']} "
        f"failures={len(report['failures'])} "
        f"cand_size={report['candidate_size_bytes']}B "
        f"neg_controls={all(report['negative_controls'].values())}"
    )
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
