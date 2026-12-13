#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003B35A8 (Ui_ShopInventoryCatalog)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003b35a8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003b35a8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003B35A8
FUNC_END = 0x003B4BC0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 5656 bytes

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
WORK_ADDR = DATA_ADDR + 0x00000         # 0xE000 bytes
PARTY_ADDR = DATA_ADDR + 0x10000        # 0xA000 bytes
UNIT_BASE_ADDR = DATA_ADDR + 0x1A000    # 0x1000 bytes (8 * 0x100)
MC_ADDR = DATA_ADDR + 0x1B000           # 0x0200 bytes
RENDER_BASE_ADDR = DATA_ADDR + 0x1C000  # +0x12AC
LAYOUT_NODES_ADDR = DATA_ADDR + 0x1E000
SUB_COORDS_ADDR = DATA_ADDR + 0x22000
STR_BUF_ADDR = DATA_ADDR + 0x23000
CALLBACK_STUB_ADDR = DATA_ADDR + 0x24000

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
    0x0025B920,
    0x002889F8,
    0x00288AAC,
    0x00295F04,
    0x002961CC,
    0x002A89E4,
    0x002A8A08,
    0x002B0788,
    0x002B0908,
    0x002B2808,
    0x002B66EC,
    0x002B7118,
    0x002B9708,
    0x002BA46C,
    0x002BD258,
    0x002BD3EC,
    0x002BE16C,
    0x002BE4DC,
    0x002BE548,
    0x002BE77C,
    0x002BE7FC,
    0x002BE828,
    0x002BEF14,
    0x002BEF7C,
    0x002BF460,
    0x002BF558,
    0x002BF6D0,
    0x002BF710,
    0x002C5FA4,
    0x002C615C,
    0x0031ED1C,
]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


def s16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if (v & 0x8000) else v


def f32_to_u32(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


def u32_to_f32(v: int) -> float:
    return round(struct.unpack("<f", struct.pack("<I", v & 0xFFFFFFFF))[0], 5)


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<NULL>"
    raw = bytes(uc.mem_read(addr, max_len))
    end = raw.find(b"\x00")
    if end != -1:
        raw = raw[:end]
    return raw.decode("ascii", errors="replace")


@dataclass
class Scenario:
    label: str
    y_offset: int
    param2: int
    mode: int
    party_members: list[int]
    mc_level: int
    mc_skills: int
    unit_levels: list[int]
    unit_skills: list[int]
    unit_demons: list[int]
    lv_gains: list[int]
    prev_lvs: list[int]
    exp_cur: list[int]
    lv_up_flags: list[int]
    flash_timers: list[int]
    bar_widths: list[int]
    skill_timers: list[int]
    skill_indices: list[int]
    skill_gain_vals: list[int]
    work_alpha: float
    drop_phase: int
    drop_vis_count: int
    drop_items: list[int]
    drop_counts: list[int]
    drop_timers: list[int]
    drop_new_flags: list[int]
    drop_anim_alphas: list[float]
    drop_scales: list[float]
    key_items: set[int]
    rs_index: int
    rs_init_val: int
    rs_dirty: int


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    if data[:4] != b"\x7fELF":
        raise ValueError("not an ELF object")

    e_shoff = struct.unpack_from("<I", data, 0x20)[0]
    e_shnum, e_shstrndx = struct.unpack_from("<HH", data, 0x30)
    sections: list[tuple[int, int, int, int, int, int, int, int, int, int]] = []
    for i in range(e_shnum):
        sections.append(struct.unpack_from("<10I", data, e_shoff + i * 40))

    shstr_sec = sections[e_shstrndx]
    shstr_data = data[shstr_sec[4] : shstr_sec[4] + shstr_sec[5]]

    def sh_name(off: int) -> str:
        end = shstr_data.find(b"\x00", off)
        return shstr_data[off:end].decode("ascii", errors="replace")

    rodata_chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for idx, s in enumerate(sections):
        name = sh_name(s[0])
        if name.startswith(".rodata") and s[5] > 0:
            align = max(1, s[8])
            pad = (-cursor) & (align - 1)
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[idx] = cursor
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


def compile_candidate(src_path: Path = SOURCE) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(src_path, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"compile failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(
            obj, "h18_003b35a8_candidate", INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(src_path.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def execute_case(
    image: bytes, cand_code: bytes | None, cand_rodata: bytes, sc: Scenario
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
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Populate work struct (0xE000 bytes)
    uc.mem_write(WORK_ADDR + 0x3560, struct.pack("<B", sc.mode & 0xFF))
    uc.mem_write(WORK_ADDR + 0x0414, struct.pack("<f", sc.work_alpha))
    uc.mem_write(WORK_ADDR + 0x352C, struct.pack("<i", sc.drop_phase))
    uc.mem_write(WORK_ADDR + 0x3544, struct.pack("<i", sc.drop_vis_count))

    for i in range(4):
        uc.mem_write(WORK_ADDR + 0xD560 + i * 4, struct.pack("<i", sc.skill_timers[i]))
        uc.mem_write(WORK_ADDR + 0xD570 + i * 4, struct.pack("<i", sc.skill_indices[i]))

    for u in range(8):
        uc.mem_write(WORK_ADDR + 0xD49A + u * 2, struct.pack("<h", sc.lv_gains[u]))
        uc.mem_write(WORK_ADDR + 0xD530 + u, struct.pack("<b", sc.prev_lvs[u]))
        uc.mem_write(WORK_ADDR + 0xD3A0 + u * 8, struct.pack("<Q", sc.exp_cur[u] << 12))
        uc.mem_write(WORK_ADDR + 0xD4FE + u, struct.pack("<B", sc.lv_up_flags[u] & 0xFF))
        uc.mem_write(WORK_ADDR + 0xD4CC + u * 2, struct.pack("<h", sc.flash_timers[u]))
        uc.mem_write(WORK_ADDR + 0xD468 + u * 2, struct.pack("<h", sc.bar_widths[u]))
        uc.mem_write(WORK_ADDR + 0x35B4 + u * 4, struct.pack("<I", sc.skill_gain_vals[u]))

    for d in range(6):
        uc.mem_write(WORK_ADDR + 0x3618 + d * 4, struct.pack("<I", sc.drop_items[d]))
        uc.mem_write(WORK_ADDR + 0x3630 + d * 4, struct.pack("<i", sc.drop_counts[d]))
        uc.mem_write(WORK_ADDR + 0x3548 + d * 4, struct.pack("<i", sc.drop_timers[d]))
        uc.mem_write(WORK_ADDR + 0x2D84 + d * 0x8C + 0x20, struct.pack("<f", sc.drop_anim_alphas[d]))
        uc.mem_write(WORK_ADDR + 0x3158 + d * 0x8C + 0x20, struct.pack("<f", sc.drop_anim_alphas[d]))
        uc.mem_write(WORK_ADDR + 0x317C + d * 0x8C, struct.pack("<f", sc.drop_scales[d]))
        uc.mem_write(WORK_ADDR + 0x31B6 + d * 0x8C, struct.pack("<h", sc.drop_new_flags[d]))

    # Party & units & MC
    for i in range(3):
        uc.mem_write(PARTY_ADDR + 0x9108 + i, struct.pack("<b", sc.party_members[i]))
    for idx in range(8):
        u_addr = UNIT_BASE_ADDR + idx * 0x100
        uc.mem_write(u_addr + 0x44, struct.pack("<H", sc.unit_skills[idx]))
        uc.mem_write(u_addr + 0x46, struct.pack("<H", sc.unit_demons[idx]))
        uc.mem_write(u_addr + 0x48, struct.pack("<B", sc.unit_levels[idx] & 0xFF))
    uc.mem_write(MC_ADDR + 0x72, struct.pack("<H", sc.mc_skills))
    uc.mem_write(MC_ADDR + 0x76, struct.pack("<B", sc.mc_level & 0xFF))

    work_before = bytes(uc.mem_read(WORK_ADDR, 0xE000))

    # Render state slot +0x12AC
    uc.mem_write(GLOBAL_44EA00, struct.pack("<I", RENDER_BASE_ADDR))
    s_addr = RENDER_BASE_ADDR + 0x12AC
    uc.mem_write(s_addr + 0x00, struct.pack("<I", sc.rs_index))
    uc.mem_write(s_addr + 0x08, struct.pack("<4I", 0, sc.rs_init_val, 0, 0))
    uc.mem_write(s_addr + 0x18, struct.pack("<B", sc.rs_dirty))
    uc.mem_write(s_addr + 0x1C, struct.pack("<I", CALLBACK_STUB_ADDR))

    # Layout nodes & sub-coords
    uc.mem_write(SUB_COORDS_ADDR, struct.pack("<2h", 140, 24))
    for nid in range(0x200):
        n_addr = LAYOUT_NODES_ADDR + nid * 16
        nx = (nid & 0x1F) * 4 - 20
        ny = ((nid >> 2) & 0x1F) * 3 - 10
        uc.mem_write(n_addr + 0x08, struct.pack("<2hI", nx, ny, SUB_COORDS_ADDR))

    # Strings
    uc.mem_write(STR_BUF_ADDR + 0x00, b"FLYNN\x00")
    for idx in range(8):
        uc.mem_write(STR_BUF_ADDR + 0x20 + idx * 0x20, f"DEMON_{idx}\x00".encode("ascii"))
    for d in range(1, 32):
        uc.mem_write(STR_BUF_ADDR + 0x200 + d * 0x20, f"ITEM_{d}\x00".encode("ascii"))

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(CALLBACK_STUB_ADDR, BX_LR_ARM)

    trace: list[list[Any]] = []

    def stack_args(n: int) -> list[int]:
        sp = uc.reg_read(A.UC_ARM_REG_SP)
        return list(struct.unpack(f"<{n}I", bytes(uc.mem_read(sp, 4 * n))))

    def on_callee(uc_inst: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)

        if addr == 0x002BA46C:
            v = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            ret_f = round(v * 100.0, 4)
            trace.append(["ui_002ba46c", r0 - RENDER_BASE_ADDR, v, ret_f])
            uc_inst.reg_write(A.UC_ARM_REG_S0, f32_to_u32(ret_f))
        elif addr == 0x002A8A08:
            trace.append(["camp_002a8a08"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, PARTY_ADDR)
        elif addr == 0x002A89E4:
            idx = s32(r0) & 7
            trace.append(["camp_002a89e4", s32(r0)])
            uc_inst.reg_write(A.UC_ARM_REG_R0, UNIT_BASE_ADDR + idx * 0x100)
        elif addr == 0x002B66EC:
            trace.append(["script_002b66ec"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, MC_ADDR)
        elif addr == 0x002BF558:
            sa = stack_args(2)
            trace.append(["ui_002bf558", r0, r1, r2, s32(r3), s32(sa[0]), sa[1]])
        elif addr == 0x002BF460:
            sa = stack_args(2)
            trace.append(["ui_002bf460", r0, r1, r2, s32(r3), s32(sa[0]), sa[1]])
        elif addr == 0x002BF6D0:
            trace.append(["ui_002bf6d0", r0, r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, LAYOUT_NODES_ADDR + (r1 & 0x1FF) * 16)
        elif addr == 0x002C5FA4:
            ret = (r0 << 16) | (r1 << 8) | r2
            trace.append(["battle_002c5fa4", r0, r1, r2, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x002B0788:
            ret = 100 + s16(r0)
            trace.append(["ui_002b0788", s16(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x002BE4DC:
            trace.append(["ui_002be4dc", r0])
        elif addr == 0x0031ED1C:
            sa = stack_args(5)
            trace.append(
                ["camp_0031ed1c", s16(r0), s32(r1), s32(r2), r3, sa[0], s32(sa[1]), s32(sa[2]), s32(sa[3]), s32(sa[4])]
            )
        elif addr == 0x002BEF14:
            trace.append(["ui_002bef14"])
        elif addr == 0x00288AAC:
            trace.append(["fn_00288aac", s32(r0), s32(r1), r2])
        elif addr == 0x002889F8:
            trace.append(["fn_002889f8", s16(r0), s32(r1), s32(r2), r3])
        elif addr == 0x002C615C:
            num, den = s32(r0), s32(r1)
            q = (num // den) if den else 0
            rem = (num % den) if den else num
            trace.append(["ui_002c615c", num, den, q, rem])
            uc_inst.reg_write(A.UC_ARM_REG_R0, q & 0xFFFFFFFF)
            uc_inst.reg_write(A.UC_ARM_REG_R1, rem & 0xFFFFFFFF)
        elif addr == 0x002BD3EC:
            trace.append(["script_002bd3ec"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR)
        elif addr == 0x002BD258:
            did = r0 & 0xFFFF
            trace.append(["camp_002bd258", did])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x20 + (did & 7) * 0x20)
        elif addr == 0x002BE7FC:
            fmt = read_cstr(uc_inst, r1)
            arg = read_cstr(uc_inst, r2)
            out = (fmt.replace("%s", arg) if "%s" in fmt else fmt)[:63]
            uc_inst.mem_write(r0, out.encode("ascii") + b"\x00")
            trace.append(["ui_002be7fc", fmt, arg, out])
            # Original calls via Thumb blx; return directly to caller in ARM mode
            lr = uc_inst.reg_read(A.UC_ARM_REG_LR)
            cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
            uc_inst.reg_write(A.UC_ARM_REG_CPSR, cpsr & ~0x20)
            uc_inst.reg_write(A.UC_ARM_REG_PC, lr & ~1)
        elif addr == 0x002B7118:
            text = read_cstr(uc_inst, r0)
            w = len(text) * 8
            trace.append(["engine_002b7118", text, r1, w])
            uc_inst.reg_write(A.UC_ARM_REG_R0, w)
        elif addr == 0x002BE77C:
            text = read_cstr(uc_inst, r2)
            fx = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            fy = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S1))
            sx = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S2))
            sy = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S3))
            al = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S4))
            trace.append(["ui_002be77c", r0, r1, text, fx, fy, sx, sy, al])
        elif addr == 0x002BE16C:
            sa = stack_args(4)
            fmt = read_cstr(uc_inst, sa[2])
            trace.append(["engine_002be16c", r0, s32(r1), s32(r2), r3, sa[0], sa[1], fmt, s32(sa[3])])
        elif addr == 0x002961CC:
            ret = 1000 + s32(r0) * 50
            trace.append(["fn_002961cc", s32(r0), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x00295F04:
            ret = 800 + (r0 & 0xFFFF) * 10 + s32(r1) * 40
            trace.append(["fn_00295f04", r0 & 0xFFFF, s32(r1), ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x002B0908:
            sa = stack_args(4)
            trace.append(["ui_002b0908", r0, r1, r2, s32(r3), s32(sa[0]), s32(sa[1]), s32(sa[2]), sa[3]])
        elif addr == 0x002BF710:
            al = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            trace.append(["ui_002bf710", al])
        elif addr == 0x002B9708:
            fx = u32_to_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            trace.append(["ui_002b9708", r0 - WORK_ADDR, fx])
        elif addr == 0x002BEF7C:
            off = r0 - WORK_ADDR
            val = ((off >> 4) & 7) - 3
            trace.append(["ui_002bef7c", off, val])
            uc_inst.reg_write(A.UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif addr == 0x002BE828:
            trace.append(["ui_002be828", r0, r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_BUF_ADDR + 0x200 + (r0 & 31) * 0x20)
        elif addr == 0x002BE548:
            sa = stack_args(1)
            trace.append(["ui_002be548", s16(r0), s32(r1), s32(r2), r3, sa[0]])
        elif addr == 0x0025B920:
            ret = 1 if r0 in sc.key_items else 0
            trace.append(["fn_0025b920", r0, ret])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == 0x002B2808:
            trace.append(["script_002b2808", r0 - WORK_ADDR, s16(r1), s16(r2)])
        elif addr == CALLBACK_STUB_ADDR:
            trace.append(["rs_callback", r0])

    for addr in CALLEE_ADDRS + [CALLBACK_STUB_ADDR]:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=addr, end=addr)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, sc.y_offset & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, sc.param2 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=300_000)

    work_after = bytes(uc.mem_read(WORK_ADDR, 0xE000))
    work_diffs = [
        (i, work_after[i]) for i in range(0xE000) if work_before[i] != work_after[i]
    ]
    rs_slot = list(struct.unpack("<6I", bytes(uc.mem_read(RENDER_BASE_ADDR + 0x12AC, 24))))

    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0),
        "r4_r11": [uc.reg_read(r) for r in CALLEE_REGS],
        "d8_d10": [uc.reg_read(r) for r in CALLEE_VFP_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
        "trace": trace,
        "work_diffs": work_diffs,
        "rs_slot": rs_slot,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    # Caller Result_DrawUp ignores r0; original leaves scratch r0 on early/skip exits.
    return (
        a["trace"] == b["trace"]
        and a["work_diffs"] == b["work_diffs"]
        and a["rs_slot"] == b["rs_slot"]
    )


def build_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="mode0_party_levelup_drops_all",
            y_offset=10,
            param2=6,
            mode=0,
            party_members=[0, 1, 2],
            mc_level=20,
            mc_skills=0b10101010110,
            unit_levels=[15, 18, 22, 10, 12, 14, 16, 19],
            unit_skills=[0b11110, 0b10110, 0b100100, 0, 0, 0, 0, 0],
            unit_demons=[101, 102, 103, 104, 105, 106, 107, 108],
            lv_gains=[1, 0, 2, 0, 0, 0, 0, 0],
            prev_lvs=[19, 15, 18, 22, 10, 12, 14, 16],
            exp_cur=[400, 500, 600, 700, 0, 0, 0, 0],
            lv_up_flags=[1, 0, 1, 0, 0, 0, 0, 0],
            flash_timers=[4, 0, 12, 0, 0, 0, 0, 0],
            bar_widths=[10, 48, 20, 64, 0, 0, 0, 0],
            skill_timers=[47, 10, 47, 0],
            skill_indices=[1, 0, 2, 0],
            skill_gain_vals=[100, 1, 10000, 0, 0, 0, 0, 0],
            work_alpha=0.75,
            drop_phase=4,
            drop_vis_count=6,
            drop_items=[1, 2, 3, 4, 5, 6],
            drop_counts=[2, 1, 5, 3, 1, 4],
            drop_timers=[8, 20, 16, 31, 0, 40],
            drop_new_flags=[14, 10, 20, 15, 14, 5],
            drop_anim_alphas=[0.8, 1.0, 0.5, 0.9, 1.0, 0.25],
            drop_scales=[0.2, 0.5, 0.0, 0.75, 0.1, 0.9],
            key_items={2, 5},
            rs_index=1,
            rs_init_val=0,
            rs_dirty=0,
        ),
        Scenario(
            label="mode1_partial_party_phase3_drops",
            y_offset=-4,
            param2=12,
            mode=1,
            party_members=[3, -1, 5],
            mc_level=30,
            mc_skills=0b11111111110,
            unit_levels=[11, 12, 13, 14, 15, 16, 17, 18],
            unit_skills=[0b100, 0b1000, 0b10000, 0b110110, 0, 0b11100, 0, 0],
            unit_demons=[201, 202, 203, 204, 205, 206, 207, 208],
            lv_gains=[0, 0, 0, 0, 1, 0, 0, 0],
            prev_lvs=[30, 11, 12, 13, 14, 15, 16, 17],
            exp_cur=[100, 200, 300, 400, 500, 600, 700, 800],
            lv_up_flags=[0, 0, 0, 0, 1, 0, 0, 0],
            flash_timers=[0, 0, 0, 0, 2, 0, 0, 0],
            bar_widths=[32, 16, 24, 40, 52, 60, 12, 8],
            skill_timers=[20, 47, 0, 47],
            skill_indices=[0, 1, 0, 0],
            skill_gain_vals=[0, 0, 0, 0, 1000, 0, 10, 0],
            work_alpha=0.5,
            drop_phase=3,
            drop_vis_count=2,
            drop_items=[7, 8, 9, 10, 0, 11],
            drop_counts=[1, 4, 2, 1, 1, 3],
            drop_timers=[24, 12, 5, 6, 7, 8],
            drop_new_flags=[14, 14, 14, 0, 0, 0],
            drop_anim_alphas=[1.0, 0.6, 0.4, 0.2, 1.0, 1.0],
            drop_scales=[0.25, 0.5, 0.1, 0.2, 0.3, 0.4],
            key_items=set(),
            rs_index=2,
            rs_init_val=0x060100,
            rs_dirty=1,
        ),
        Scenario(
            label="mode2_mc_only_no_drops",
            y_offset=0,
            param2=0,
            mode=2,
            party_members=[-1, -1, -1],
            mc_level=5,
            mc_skills=0b100,
            unit_levels=[1] * 8,
            unit_skills=[0] * 8,
            unit_demons=[1] * 8,
            lv_gains=[0] * 8,
            prev_lvs=[5, 1, 1, 1, 1, 1, 1, 1],
            exp_cur=[50] * 8,
            lv_up_flags=[0] * 8,
            flash_timers=[0] * 8,
            bar_widths=[18] * 8,
            skill_timers=[47, 0, 0, 0],
            skill_indices=[0, 0, 0, 0],
            skill_gain_vals=[10] * 8,
            work_alpha=1.0,
            drop_phase=1,
            drop_vis_count=6,
            drop_items=[1, 2, 3, 4, 5, 6],
            drop_counts=[1] * 6,
            drop_timers=[10] * 6,
            drop_new_flags=[14] * 6,
            drop_anim_alphas=[1.0] * 6,
            drop_scales=[0.0] * 6,
            key_items=set(),
            rs_index=0,
            rs_init_val=0,
            rs_dirty=0,
        ),
        Scenario(
            label="mode3_negative_offsets_bar_clamp",
            y_offset=-14,
            param2=-8,
            mode=3,
            party_members=[2, 4, -1],
            mc_level=41,
            mc_skills=0b110010,
            unit_levels=[20, 21, 22, 23, 24, 25, 26, 27],
            unit_skills=[0b1010, 0b1100, 0b11110, 0b10010, 0b110010, 0, 0, 0],
            unit_demons=[301, 302, 303, 304, 305, 306, 307, 308],
            lv_gains=[0, 0, 0, 0, 0, 0, 0, 0],
            prev_lvs=[40, 20, 21, 21, 23, 23, 26, 27],
            exp_cur=[900] * 8,
            lv_up_flags=[1, 0, 0, 1, 0, 0, 0, 0],
            flash_timers=[10, 0, 0, 0, 0, 12, 0, 0],
            bar_widths=[44] * 8,
            skill_timers=[46, 47, 47, 0],
            skill_indices=[0, 2, 1, 0],
            skill_gain_vals=[1000000] * 8,
            work_alpha=0.25,
            drop_phase=5,
            drop_vis_count=0,
            drop_items=[0, 12, 0, 13, 0, 0],
            drop_counts=[0, 9, 0, 2, 0, 0],
            drop_timers=[0, 16, 0, 31, 0, 0],
            drop_new_flags=[0, 14, 0, 13, 0, 0],
            drop_anim_alphas=[1.0, 0.5, 1.0, 0.75, 1.0, 1.0],
            drop_scales=[0.0, 0.3, 0.0, 0.8, 0.0, 0.0],
            key_items={13},
            rs_index=3,
            rs_init_val=0x060700,
            rs_dirty=0,
        ),
    ]

    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                y_offset=rng.randint(-12, 16),
                param2=rng.randint(-10, 14),
                mode=rng.randint(0, 3),
                party_members=[rng.choice([-1, 0, 1, 2, 3, 4]) for _ in range(3)],
                mc_level=rng.randint(1, 90),
                mc_skills=rng.randint(0, 0x7FF),
                unit_levels=[rng.randint(1, 90) for _ in range(8)],
                unit_skills=[rng.randint(0, 0x7FF) for _ in range(8)],
                unit_demons=[rng.randint(1, 400) for _ in range(8)],
                lv_gains=[rng.randint(0, 2) for _ in range(8)],
                prev_lvs=[rng.randint(-1, 80) for _ in range(8)],
                exp_cur=[rng.randint(0, 1000) for _ in range(8)],
                lv_up_flags=[rng.randint(0, 1) for _ in range(8)],
                flash_timers=[rng.randint(0, 12) for _ in range(8)],
                bar_widths=[rng.randint(0, 100) for _ in range(8)],
                skill_timers=[rng.choice([0, 20, 47]) for _ in range(4)],
                skill_indices=[rng.randint(0, 3) for _ in range(4)],
                skill_gain_vals=[rng.choice([0, 1, 100, 100000]) for _ in range(8)],
                work_alpha=rng.choice([0.25, 0.5, 0.75, 1.0]),
                drop_phase=rng.randint(2, 5),
                drop_vis_count=rng.randint(1, 6),
                drop_items=[rng.choice([0, 1, 2, 3, 4, 5]) for _ in range(6)],
                drop_counts=[rng.randint(1, 9) for _ in range(6)],
                drop_timers=[rng.randint(0, 40) for _ in range(6)],
                drop_new_flags=[rng.choice([0, 13, 14, 20]) for _ in range(6)],
                drop_anim_alphas=[rng.choice([0.25, 0.5, 1.0]) for _ in range(6)],
                drop_scales=[rng.choice([0.0, 0.25, 0.5, 0.75]) for _ in range(6)],
                key_items={2, 4},
                rs_index=rng.randint(0, 3),
                rs_init_val=rng.choice([0, 0x060100, 0x060700]),
                rs_dirty=rng.randint(0, 1),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    *,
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
    scenarios = build_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, sc in enumerate(scenarios):
        orig = execute_case(image, None, b"", sc)
        cand = execute_case(image, cand_code, cand_rodata, sc)
        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d10"] == CALLEE_VFP_SENTINELS
            and cand["d8_d10"] == CALLEE_VFP_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        direct_results.append(
            {
                "case": i,
                "label": sc.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": abi_ok and parity_ok,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_header_float_032",
            "call_ui_002ba46c(g_render_state(), 0.32f)",
            "call_ui_002ba46c(g_render_state(), 0.35f)",
            scenarios[0],
        ),
        (
            "wrong_mode0_sprite_3c",
            "call_ui_002bf460(2u, kUiGroupId, 0x3Cu, x_base, param2, 0x6Au);",
            "call_ui_002bf460(2u, kUiGroupId, 0x3Eu, x_base, param2, 0x6Au);",
            scenarios[0],
        ),
        (
            "wrong_skill_cycle_threshold_48",
            "if (timer >= 0x30) {",
            "if (timer >= 0x31) {",
            scenarios[0],
        ),
        (
            "wrong_drop_blink_scale",
            "static_cast<f32>(t) * 0.0625f",
            "static_cast<f32>(t) * 0.125f",
            scenarios[0],
        ),
        (
            "wrong_level_gain_offset",
            "static_cast<s32>(lv) + lv_gain);",
            "static_cast<s32>(lv) + lv_gain + 1);",
            scenarios[2],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_sc in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_sc)
            m_src = tmp_dir / f"{name}.cpp"
            m_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(m_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_sc)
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
            "reason": "Single caller Result_DrawUp (0x001a1894) passes 3-arg (work, y_offset, param2); all 31 external callees and render-state callback are traced with register, VFP, stack, and memory parity.",
        },
        "limitations": [
            "All 31 external callees and the render-state callback are stubbed at their pinned VAs with deterministic memory/return effects.",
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
