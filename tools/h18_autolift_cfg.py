#!/usr/bin/env python3
"""Deterministic ARM32 -> C++ CFG lifter (Auto-Lifter v3) for H18 de-nakeding.

Translates non-SVC / non-coproc / non-jump-table ARMv6K `naked` functions
(up to `--max-size`, default 1024 B) into self-contained, compilable C++
using explicit register state (`r0..r12, lr, sp`), exact CPSR flags (`N,Z,C,V`),
structured `L_00xxxxxx:` CFG labels + `goto` (supporting both forward branches
and backward loops), direct/indirect calls, `ldm`/`stm`/`push`/`pop`,
`ldrd`/`strd`/`smull`/`umull`, and VFP `f32`/`f64` operations.
"""
from __future__ import annotations

import argparse
import csv
import json
import re
import struct
import sys
from collections import Counter
from pathlib import Path
from typing import Any

from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs
from capstone.arm import (
    ARM_CC_AL,
    ARM_CC_EQ,
    ARM_CC_GE,
    ARM_CC_GT,
    ARM_CC_HI,
    ARM_CC_HS,
    ARM_CC_INVALID,
    ARM_CC_LE,
    ARM_CC_LO,
    ARM_CC_LS,
    ARM_CC_LT,
    ARM_CC_MI,
    ARM_CC_NE,
    ARM_CC_PL,
    ARM_CC_VC,
    ARM_CC_VS,
    ARM_OP_FP,
    ARM_OP_IMM,
    ARM_OP_MEM,
    ARM_OP_REG,
    ARM_SFT_ASR,
    ARM_SFT_ASR_REG,
    ARM_SFT_INVALID,
    ARM_SFT_LSL,
    ARM_SFT_LSL_REG,
    ARM_SFT_LSR,
    ARM_SFT_LSR_REG,
    ARM_SFT_ROR,
    ARM_SFT_ROR_REG,
    ARM_SFT_RRX,
)

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_batch_support import CODE_BASE, DEFAULT_IMAGE, load_pinned_image

DEFAULT_FUNCTIONS_CSV = ROOT / "config/functions.csv"

CFG_HELPERS_BLOCK = """#ifndef H18_CFG_HELPERS_H
#define H18_CFG_HELPERS_H
#include <cstdint>
static inline float _cfg_f32(u32 v) { float f; __builtin_memcpy(&f, &v, 4); return f; }
static inline u32 _cfg_u32(float f) { u32 v; __builtin_memcpy(&v, &f, 4); return v; }
static inline double _cfg_f64(u64 v) { double d; __builtin_memcpy(&d, &v, 8); return d; }
static inline u64 _cfg_u64(double d) { u64 v; __builtin_memcpy(&v, &d, 8); return v; }
static inline float _cfg_sqrtf(float x) {
    float r;
    asm volatile("vsqrt.f32 %0, %1" : "=t"(r) : "t"(x));
    return r;
}
static inline u32 _cfg_get_tls(void) {
    u32 r;
    asm volatile("mrc p15, 0, %0, c13, c0, 3" : "=r"(r));
    return r;
}
static inline u32 _cfg_rd8(u32 a) { return *reinterpret_cast<volatile const u8*>(a); }
static inline u32 _cfg_rd8s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s8*>(a))); }
static inline u32 _cfg_rd16(u32 a) { return *reinterpret_cast<volatile const u16*>(a); }
static inline u32 _cfg_rd16s(u32 a) { return static_cast<u32>(static_cast<s32>(*reinterpret_cast<volatile const s16*>(a))); }
static inline u32 _cfg_rd32(u32 a) { return *reinterpret_cast<volatile const u32*>(a); }
static inline void _cfg_wr8(u32 a, u32 v) { *reinterpret_cast<volatile u8*>(a) = static_cast<u8>(v); }
static inline void _cfg_wr16(u32 a, u32 v) { *reinterpret_cast<volatile u16*>(a) = static_cast<u16>(v); }
static inline void _cfg_wr32(u32 a, u32 v) { *reinterpret_cast<volatile u32*>(a) = v; }
static inline void _cfg_zero_sp(u8* p, u32 n) {
    volatile u32* w = reinterpret_cast<volatile u32*>(p);
    for (u32 i = 0; i < (n >> 2); ++i) w[i] = 0u;
}
static inline u32 _cfg_ror32(u32 v, u32 s) { s &= 31u; return s ? ((v >> s) | (v << (32u - s))) : v; }
static inline u32 _cfg_asr32(u32 v, u32 s) { return static_cast<u32>(static_cast<s32>(v) >> (s & 31u)); }
static inline u32 _cfg_add_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u64 wide = static_cast<u64>(a) + static_cast<u64>(b);
    u32 r = static_cast<u32>(wide);
    N = (r >> 31) != 0; Z = (r == 0); C = (wide >> 32) != 0;
    V = (((~(a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline u32 _cfg_sub_f(u32 a, u32 b, bool& N, bool& Z, bool& C, bool& V) {
    u32 r = a - b;
    N = (r >> 31) != 0; Z = (r == 0); C = (a >= b);
    V = ((((a ^ b)) & (a ^ r)) >> 31) != 0;
    return r;
}
static inline void _cfg_logic_f(u32 r, bool& N, bool& Z) { N = (r >> 31) != 0; Z = (r == 0); }
static inline u32 _cfg_clz32(u32 v) { return v ? static_cast<u32>(__builtin_clz(v)) : 32u; }
static inline u32 _cfg_rev32(u32 v) { return __builtin_bswap32(v); }
static inline u32 _cfg_rev16(u32 v) { return ((v & 0x00FF00FFu) << 8) | ((v & 0xFF00FF00u) >> 8); }
static inline u32 _cfg_sbfx(u32 v, u32 lsb, u32 w) { return static_cast<u32>((static_cast<s32>(v << (32u - lsb - w))) >> (32u - w)); }
static inline u32 _cfg_uhadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) >> 1u;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 x = (a >> (i * 8u)) & 0xFFu;
        u32 y = (b >> (i * 8u)) & 0xFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        r |= ((s > 255u ? 255u : s) << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uadd8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_ssub8(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = (((a >> (i * 8u)) & 0xFFu) - ((b >> (i * 8u)) & 0xFFu)) & 0xFFu;
        r |= (s << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uadd8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 s = ((a >> (i * 8u)) & 0xFFu) + ((b >> (i * 8u)) & 0xFFu);
        if (s >= 0x100u) ge |= (1u << i);
        r |= ((s & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}
static inline u32 _cfg_ssub8_ge(u32 a, u32 b, u32& GE) {
    u32 r = 0u, ge = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        s32 d = static_cast<s32>(static_cast<s8>((a >> (i * 8u)) & 0xFFu))
              - static_cast<s32>(static_cast<s8>((b >> (i * 8u)) & 0xFFu));
        if (d >= 0) ge |= (1u << i);
        r |= ((static_cast<u32>(d) & 0xFFu) << (i * 8u));
    }
    GE = ge;
    return r;
}
static inline u32 _cfg_sel(u32 rn, u32 rm, u32 GE) {
    u32 r = 0u;
    for (u32 i = 0; i < 4u; ++i) {
        u32 lane = ((GE >> i) & 1u) ? ((rn >> (i * 8u)) & 0xFFu) : ((rm >> (i * 8u)) & 0xFFu);
        r |= (lane << (i * 8u));
    }
    return r;
}
static inline u32 _cfg_uqsub16(u32 a, u32 b) {
    u32 r = 0u;
    for (u32 i = 0; i < 2u; ++i) {
        u32 x = (a >> (i * 16u)) & 0xFFFFu;
        u32 y = (b >> (i * 16u)) & 0xFFFFu;
        r |= ((x > y ? (x - y) : 0u) << (i * 16u));
    }
    return r;
}
static inline void _cfg_vcmp_f(u32 a_bits, u32 b_bits, bool& N, bool& Z, bool& C, bool& V) {
    float a = _cfg_f32(a_bits), b = _cfg_f32(b_bits);
    if (a != a || b != b) { N = false; Z = false; C = true; V = true; }
    else if (a == b) { N = false; Z = true; C = true; V = false; }
    else if (a < b) { N = true; Z = false; C = false; V = false; }
    else { N = false; Z = false; C = true; V = false; }
}
#endif
"""

_CC_EXPR: dict[int, str] = {
    ARM_CC_EQ: "Z",
    ARM_CC_NE: "!Z",
    ARM_CC_HS: "C",
    ARM_CC_LO: "!C",
    ARM_CC_MI: "N",
    ARM_CC_PL: "!N",
    ARM_CC_VS: "V",
    ARM_CC_VC: "!V",
    ARM_CC_HI: "C && !Z",
    ARM_CC_LS: "!C || Z",
    ARM_CC_GE: "N == V",
    ARM_CC_LT: "N != V",
    ARM_CC_GT: "!Z && (N == V)",
    ARM_CC_LE: "Z || (N != V)",
}

_CC_SUFFIXES = (
    "eq", "ne", "cs", "hs", "cc", "lo", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le", "al",
)

_SKIP_MNEM_PREFIXES = (
    "svc", "swi", "mrc", "mcr", "cdp", "ldc", "stc", "mrs", "msr", "tbb", "tbh", "cps", "bkpt", "wfi", "wfe",
)

_GPR_NAMES = {f"r{i}" for i in range(13)} | {"sp", "lr", "pc", "sb", "sl", "fp", "ip"}
_GPR_ALIAS = {"sb": "r9", "sl": "r10", "fp": "r11", "ip": "r12"}
_DECOMP_RE = re.compile(r"//\s*DECOMP_FUNC\(\s*(0x[0-9a-fA-F]+)\s*,\s*(\d+)\s*\)")


def load_function_names(csv_path: Path = DEFAULT_FUNCTIONS_CSV) -> tuple[dict[int, str], dict[int, int]]:
    names: dict[int, str] = {}
    sizes: dict[int, int] = {}
    with csv_path.open(encoding="utf-8") as fh:
        for row in csv.DictReader(fh):
            addr = int(row["address"], 16)
            names[addr] = row["name"]
            sizes[addr] = int(row["size"])
    return names, sizes


def _reg_name(ins: Any, reg_id: int) -> str:
    nm = ins.reg_name(reg_id)
    return _GPR_ALIAS.get(nm, nm)


def _sreg_idx(name: str) -> int | None:
    if name.startswith("s") and name[1:].isdigit():
        return int(name[1:])
    return None


def _dreg_idx(name: str) -> int | None:
    if name.startswith("d") and name[1:].isdigit():
        return int(name[1:])
    return None


def _base_mnem(mnem: str, cc: int) -> str:
    if cc in _CC_EXPR:
        head, dot, tail = mnem.partition(".")
        for suf in _CC_SUFFIXES:
            if head.endswith(suf) and len(head) > len(suf):
                return head[: -len(suf)] + dot + tail
    return mnem


def _read_u32(image: bytes, va: int) -> int | None:
    off = va - CODE_BASE
    if 0 <= off and off + 4 <= len(image):
        return struct.unpack_from("<I", image, off)[0]
    return None


def _read_u64(image: bytes, va: int) -> int | None:
    off = va - CODE_BASE
    if 0 <= off and off + 8 <= len(image):
        return struct.unpack_from("<Q", image, off)[0]
    return None


def _shift_expr(ins: Any, expr: str, op: Any) -> str | None:
    st = op.shift.type
    sv = op.shift.value
    if st == ARM_SFT_INVALID:
        return expr
    if st == ARM_SFT_LSL:
        return f"({expr} << {sv}u)"
    if st == ARM_SFT_LSR:
        return f"({expr} >> {sv}u)" if sv < 32 else "0u"
    if st == ARM_SFT_ASR:
        return f"_cfg_asr32({expr}, {sv}u)"
    if st == ARM_SFT_ROR:
        return f"_cfg_ror32({expr}, {sv}u)"
    if st == ARM_SFT_RRX:
        return f"((C ? 0x80000000u : 0u) | ({expr} >> 1u))"
    if st == ARM_SFT_LSL_REG:
        rn = _reg_name(ins, sv)
        return f"((({rn} & 0xFFu) >= 32u) ? 0u : ({expr} << ({rn} & 31u)))"
    if st == ARM_SFT_LSR_REG:
        rn = _reg_name(ins, sv)
        return f"((({rn} & 0xFFu) >= 32u) ? 0u : ({expr} >> ({rn} & 31u)))"
    if st == ARM_SFT_ASR_REG:
        rn = _reg_name(ins, sv)
        return f"_cfg_asr32({expr}, (({rn} & 0xFFu) >= 32u ? 31u : ({rn} & 0xFFu)))"
    if st == ARM_SFT_ROR_REG:
        rn = _reg_name(ins, sv)
        return f"_cfg_ror32({expr}, ({rn} & 0xFFu))"
    return None


def _op_val(ins: Any, op: Any) -> str | None:
    if op.type == ARM_OP_IMM:
        return f"0x{op.imm & 0xFFFFFFFF:x}u"
    if op.type == ARM_OP_REG:
        rn = _reg_name(ins, op.reg)
        if rn == "pc":
            base = f"0x{(ins.address + 8) & 0xFFFFFFFF:x}u"
        elif rn in _GPR_NAMES:
            base = rn
        else:
            return None
        return _shift_expr(ins, base, op)
    return None


def _mem_addr(ins: Any, op: Any, post_op: Any | None = None) -> tuple[str, str | None, str | None] | None:
    """Return `(addr_expr, writeback_base_reg, writeback_expr)` or None."""
    if op.type != ARM_OP_MEM:
        return None
    base_reg = _reg_name(ins, op.mem.base)
    if base_reg == "pc":
        base_expr = f"0x{(ins.address + 8) & 0xFFFFFFFF:x}u"
    elif base_reg in _GPR_NAMES:
        base_expr = base_reg
    else:
        return None
    sign = "-" if op.subtracted else "+"
    if op.mem.index != 0:
        idx_reg = _reg_name(ins, op.mem.index)
        if idx_reg not in _GPR_NAMES:
            return None
        idx_expr = idx_reg
        if op.shift.type == ARM_SFT_LSL:
            idx_expr = f"({idx_reg} << {op.shift.value}u)"
        elif op.shift.type == ARM_SFT_LSR:
            idx_expr = f"({idx_reg} >> {op.shift.value}u)"
        elif op.shift.type == ARM_SFT_ASR:
            idx_expr = f"_cfg_asr32({idx_reg}, {op.shift.value}u)"
        offset_expr = idx_expr
    elif op.mem.disp != 0:
        disp = op.mem.disp
        if disp < 0:
            sign = "-"
            disp = -disp
        offset_expr = f"0x{disp:x}u"
    else:
        offset_expr = None

    if post_op is not None:
        p_val = _op_val(ins, post_op)
        if p_val is None:
            return None
        p_sign = "-" if post_op.subtracted else "+"
        return (base_expr, base_reg, f"({base_expr} {p_sign} {p_val})")

    full = f"({base_expr} {sign} {offset_expr})" if offset_expr else base_expr
    if ins.writeback and offset_expr:
        return (full, base_reg, full)
    return (full, None, None)


def lift_function_cfg(
    addr: int,
    size: int,
    image: bytes,
    md: Cs,
    func_names: dict[int, str],
    *,
    max_size: int = 65536,
    fn_name_override: str | None = None,
    emit_marker: bool = True,
) -> tuple[dict[str, Any] | None, str]:
    """Lift one ARMv6K function into self-contained C++ with CFG `goto` labels.

    Returns `(result_dict, "")` on success or `(None, blocker_reason)` on skip.
    """
    if size <= 0 or size > max_size:
        return None, f"size_out_of_range:{size}"
    off = addr - CODE_BASE
    if off < 0 or off + size > len(image):
        return None, "out_of_image"
    code = image[off : off + size]
    # Detect mis-decoded Thumb functions (e.g. `push {..., lr}` halfword 0xB5xx at entry).
    if size >= 2 and (struct.unpack_from("<H", code, 0)[0] & 0xFF00) == 0xB500:
        return None, "thumb_func"

    # Stop before trailing literal pools: collect instructions up to the last
    # reachable code address implied by literal pool references.
    raw_insns = list(md.disasm(code, addr))
    if not raw_insns:
        return None, "disasm_empty"

    # When Capstone hits an invalid ARM encoding inside an inline switch table
    # (`ldr<cc> pc, [pc, rX, lsl #2]`, e.g. `0x27154c` stops at entry [3] = 0x27157c!),
    # resume disassembling right after the table words so we don't drop 98% of the function.
    func_end = addr + size
    pre_table_data: set[int] = set()
    scan_idx = 0
    while scan_idx < len(raw_insns):
        si = raw_insns[scan_idx]
        scan_idx += 1
        sbm = _base_mnem(si.mnemonic, si.cc)
        if (
            sbm == "ldr"
            and len(si.operands) >= 2
            and si.operands[0].type == ARM_OP_REG
            and _reg_name(si, si.operands[0].reg) == "pc"
            and si.operands[1].type == ARM_OP_MEM
            and _reg_name(si, si.operands[1].mem.base) == "pc"
            and si.operands[1].mem.index != 0
            and si.operands[1].shift.type == ARM_SFT_LSL
            and si.operands[1].shift.value == 2
            and not si.operands[1].subtracted
        ):
            t_base = si.address + 8
            t_entries: list[int] = []
            for k in range(256):
                w_va = t_base + k * 4
                if w_va >= func_end:
                    break
                tgt = _read_u32(image, w_va)
                if tgt is None or (tgt & 3) != 0 or not (addr <= tgt < func_end):
                    break
                if t_entries and w_va in set(t_entries):
                    break
                t_entries.append(tgt)
                pre_table_data.add(w_va)
            if t_entries:
                resume_va = t_base + len(t_entries) * 4
                # If Capstone stopped inside the table (before `resume_va`), drop
                # mis-decoded table words and resume disassembling at `resume_va`.
                if raw_insns[-1].address < resume_va and resume_va < func_end:
                    raw_insns = [ri for ri in raw_insns if ri.address < t_base]
                    tail_off = resume_va - CODE_BASE
                    resumed = list(md.disasm(image[tail_off : off + size], resume_va))
                    raw_insns.extend(resumed)
                    scan_idx = len([ri for ri in raw_insns if ri.address < resume_va])

    # Detect truncated `config/functions.csv` sizes that end mid-basic-block (e.g.
    # `39_b:0x16e438` ends at `movge pc, lr` before reload tail, `40_c:0x3b0498` ends
    # at `blo #0x3b0524` before `pop {r4}`). Safely extend up to +0x100 B to the next
    # unconditional return while preserving the original `size` in DECOMP_FUNC marker.
    eff_end = addr + size
    _last_raw = raw_insns[-1]
    _last_bm = _base_mnem(_last_raw.mnemonic, _last_raw.cc)
    _last_uncond = _last_raw.cc in (ARM_CC_AL, ARM_CC_INVALID)
    _last_is_term = _last_uncond and (
        _last_bm in ("b", "bx")
        or (_last_bm in ("pop", "ldm", "ldmia", "ldmib", "ldmdb", "ldmda") and "pc" in _last_raw.op_str)
        or (_last_bm in ("mov", "ldr") and _last_raw.op_str.startswith("pc,"))
    )
    _ext_branch = any(
        _base_mnem(ri.mnemonic, ri.cc) == "b"
        and ri.operands
        and ri.operands[0].type == ARM_OP_IMM
        and eff_end <= (ri.operands[0].imm & 0xFFFFFFFF) < eff_end + 0x100
        for ri in raw_insns
    )
    if (not _last_is_term or _ext_branch) and _last_raw.address + 4 == eff_end and not _last_raw.op_str.startswith("pc, [pc"):
        ext_max = min(len(image) - off, size + 0x100)
        if ext_max > size:
            tail_code = image[off + size : off + ext_max]
            tail_insns = list(md.disasm(tail_code, eff_end))
            ext_added: list[Any] = []
            found_ret = False
            for ti in tail_insns:
                ext_added.append(ti)
                tbm = _base_mnem(ti.mnemonic, ti.cc)
                tuncond = ti.cc in (ARM_CC_AL, ARM_CC_INVALID)
                if tuncond and (
                    tbm == "bx" and ti.op_str.strip() == "lr"
                    or (tbm == "mov" and ti.op_str.strip() == "pc, lr")
                    or (tbm in ("pop", "ldm", "ldmia", "ldmib", "ldmdb", "ldmda") and "pc" in ti.op_str)
                ):
                    found_ret = True
                    break
                if tbm.startswith("udf") or tbm == "svc":
                    break
            if found_ret and ext_added:
                raw_insns.extend(ext_added)
                eff_end = ext_added[-1].address + 4

    pool_min = eff_end
    for ins in raw_insns:
        if ins.address >= pool_min:
            break
        if ins.address in pre_table_data:
            continue
        if ins.mnemonic.startswith(("ldr", "vldr")) and "[pc" in ins.op_str:
            for op in ins.operands:
                if op.type == ARM_OP_MEM and _reg_name(ins, op.mem.base) == "pc" and op.mem.index == 0:
                    t_va = ins.address + 8 + op.mem.disp
                    if addr < t_va < pool_min:
                        pool_min = t_va
        # Also stop before inline ASCII literal pools (e.g. "SMT4\\..." / "MT4\\" = 0x5c34544d)
        # referenced by `adr rX, #imm` or `add rX, pc, #imm`.
        elif (
            ins.mnemonic in ("adr", "add")
            and len(ins.operands) >= 2
            and ins.operands[-1].type == ARM_OP_IMM
            and (
                ins.mnemonic == "adr"
                or (len(ins.operands) == 3 and ins.operands[1].type == ARM_OP_REG and _reg_name(ins, ins.operands[1].reg) == "pc")
            )
        ):
            t_va = ins.address + 8 + ins.operands[-1].imm
            if addr < t_va < pool_min:
                raw_w = _read_u32(image, t_va)
                if raw_w is not None:
                    bs = struct.pack("<I", raw_w)
                    if raw_w == 0x5C34544D or all(32 <= b < 127 or b == 0 for b in bs):
                        pool_min = t_va
    insns = [ins for ins in raw_insns if ins.address < pool_min]
    if not insns:
        return None, "no_code_insns"

    # True multi-pool skipping (v6.5): if a switch table inside `insns` has targets
    # beyond `pool_min` (e.g. `0x27154c` has 24/39 cases past mid-function pool `0x27190c`,
    # `0x1fc644` has 14/25 cases past `0x1fcb08`), run a reachable-code CFG worklist across
    # `[addr, eff_end)` skipping every referenced literal-pool word and switch-table word.
    _has_post_pool_target = False
    for _ri in insns:
        _rbm = _base_mnem(_ri.mnemonic, _ri.cc)
        if _rbm == "b" and _ri.operands and _ri.operands[0].type == ARM_OP_IMM:
            _btgt = _ri.operands[0].imm & 0xFFFFFFFF
            if pool_min <= _btgt < eff_end:
                _has_post_pool_target = True
                break
        if (
            pre_table_data
            and _rbm == "ldr"
            and len(_ri.operands) >= 2
            and _ri.operands[0].type == ARM_OP_REG
            and _reg_name(_ri, _ri.operands[0].reg) == "pc"
            and _ri.operands[1].type == ARM_OP_MEM
            and _reg_name(_ri, _ri.operands[1].mem.base) == "pc"
            and _ri.operands[1].mem.index != 0
            and _ri.operands[1].shift.type == ARM_SFT_LSL
            and _ri.operands[1].shift.value == 2
            and not _ri.operands[1].subtracted
        ):
            _tb = _ri.address + 8
            for _k in range(256):
                _wva = _tb + _k * 4
                if _wva >= eff_end:
                    break
                _tgt = _read_u32(image, _wva)
                if _tgt is None or (_tgt & 3) != 0 or not (addr <= _tgt < eff_end):
                    break
                if _tgt >= pool_min:
                    _has_post_pool_target = True
                    break
        if _has_post_pool_target:
            break

    if _has_post_pool_target:
        _wl: list[int] = [addr]
        _seen_va: dict[int, Any] = {}
        _pool_words: set[int] = set()
        _tbl_words: set[int] = set()
        while _wl:
            _cur = _wl.pop()
            if not (addr <= _cur < eff_end) or (_cur & 3) != 0:
                continue
            if _cur in _seen_va or _cur in _pool_words or _cur in _tbl_words:
                continue
            _coff = _cur - CODE_BASE
            for _ins in md.disasm(image[_coff : off + (eff_end - addr)], _cur):
                _iva = _ins.address
                if _iva in _seen_va or _iva in _pool_words or _iva in _tbl_words:
                    break
                _seen_va[_iva] = _ins
                _ibm = _base_mnem(_ins.mnemonic, _ins.cc)
                _iuncond = _ins.cc in (ARM_CC_AL, ARM_CC_INVALID)
                # Track literal-pool data words (4B for ldr/vldr s*, 8B for vldr d*).
                if _ins.mnemonic.startswith(("ldr", "vldr")) and "[pc" in _ins.op_str:
                    for _op in _ins.operands:
                        if _op.type == ARM_OP_MEM and _reg_name(_ins, _op.mem.base) == "pc" and _op.mem.index == 0:
                            _tva = _iva + 8 + _op.mem.disp
                            if addr <= _tva < eff_end:
                                _pool_words.add(_tva)
                                if _ins.mnemonic.startswith("vldr") and _ins.op_str.lstrip().startswith("d"):
                                    _pool_words.add(_tva + 4)
                # Track inline switch tables and enqueue all target cases.
                if (
                    _ibm == "ldr"
                    and len(_ins.operands) >= 2
                    and _ins.operands[0].type == ARM_OP_REG
                    and _reg_name(_ins, _ins.operands[0].reg) == "pc"
                    and _ins.operands[1].type == ARM_OP_MEM
                    and _reg_name(_ins, _ins.operands[1].mem.base) == "pc"
                    and _ins.operands[1].mem.index != 0
                    and _ins.operands[1].shift.type == ARM_SFT_LSL
                    and _ins.operands[1].shift.value == 2
                    and not _ins.operands[1].subtracted
                ):
                    _tb = _iva + 8
                    _te: list[int] = []
                    for _k in range(256):
                        _wva = _tb + _k * 4
                        if _wva >= eff_end:
                            break
                        _tgt = _read_u32(image, _wva)
                        if _tgt is None or (_tgt & 3) != 0 or not (addr <= _tgt < eff_end):
                            break
                        if _te and _wva in set(_te):
                            break
                        _te.append(_tgt)
                        _tbl_words.add(_wva)
                        _wl.append(_tgt)
                    if _iuncond:
                        break
                elif _ibm == "b" and _ins.operands and _ins.operands[0].type == ARM_OP_IMM:
                    _tgt = _ins.operands[0].imm & 0xFFFFFFFF
                    if addr <= _tgt < eff_end:
                        _wl.append(_tgt)
                    if _iuncond:
                        break
                elif _iuncond and (
                    _ibm == "bx"
                    or (_ibm in ("pop", "ldm", "ldmia", "ldmib", "ldmdb", "ldmda") and "pc" in _ins.op_str)
                    or (_ibm in ("mov", "ldr") and _ins.op_str.startswith("pc,"))
                ):
                    break
        # Drop any address mistakenly decoded before it was discovered as pool/table data.
        insns = [_seen_va[_a] for _a in sorted(_seen_va) if _a not in _pool_words and _a not in _tbl_words]
        # Allow switch_tables and branch_targets below to include all reachable targets up to `eff_end`.
        pool_min = eff_end

    # Pre-pass: detect switch tables (`ldr<cc> pc, [pc, rX, lsl #2]`), collect their
    # branch targets and table word addresses so table data is never decoded as code.
    branch_targets: set[int] = set()
    switch_tables: dict[int, tuple[str, list[int]]] = {}
    add_pc_tables: dict[int, tuple[str, list[tuple[int, int]], bool]] = {}
    table_data_addrs: set[int] = set()
    pc_sub_base: dict[str, int] = {}
    tbl_ldr_info: dict[str, tuple[str, str]] = {}
    recent_lr_call = False
    for ins in insns:
        if ins.address in table_data_addrs:
            continue
        m = ins.mnemonic
        bm_pre = _base_mnem(m, ins.cc)
        if m.startswith(_SKIP_MNEM_PREFIXES):
            # Allow ARMv6K/3DS TLS pointer read: `mrc p15, #0, rX, c13, c0, #3`
            if (
                m.startswith("mrc")
                and re.match(r"^p15,\s*#?0,\s*(\w+),\s*c13,\s*c0,\s*#?3$", ins.op_str.strip())
            ):
                continue
            # Allow ARMv6K DSB/DMB: `mcr p15, #0, rN, c7, c10, #4` / `#5`
            if (
                m.startswith("mcr")
                and re.match(r"^p15,\s*#?0,\s*(\w+),\s*c7,\s*c10,\s*#?[45]$", ins.op_str.strip())
            ):
                continue
            # Allow ARM32/3DS CTR-SDK supervisor calls (`svc #0xNN`, including conditional `svc<cc>`).
            if _base_mnem(m, ins.cc) == "svc" and ins.operands and ins.operands[0].type == ARM_OP_IMM:
                continue
            # Skip inline byte-table filler word `0x01010101` (disassembles as `mrseq r0, apsr`).
            if m == "mrseq" and _read_u32(image, ins.address) == 0x01010101:
                table_data_addrs.add(ins.address)
                continue
            return None, f"unsupported_sys:{m}"
        # Track RVCT PIC table dispatch pattern:
        #   sub/add <base>, pc, #<imm>
        #   ldr <off>, [<base>, <idx>, lsl #2]
        #   [add lr, pc, #4]
        #   add pc, <off>, <base>   (or add pc, <base>, <off>)
        if (
            bm_pre in ("sub", "add")
            and len(ins.operands) == 3
            and ins.operands[0].type == ARM_OP_REG
            and ins.operands[1].type == ARM_OP_REG
            and _reg_name(ins, ins.operands[1].reg) == "pc"
            and ins.operands[2].type == ARM_OP_IMM
        ):
            base_r = _reg_name(ins, ins.operands[0].reg)
            if base_r != "lr":
                delta = -ins.operands[2].imm if bm_pre == "sub" else ins.operands[2].imm
                pc_sub_base[base_r] = (ins.address + 8) + delta
        elif (
            bm_pre == "ldr"
            and len(ins.operands) == 2
            and ins.operands[0].type == ARM_OP_REG
            and ins.operands[1].type == ARM_OP_MEM
            and ins.operands[1].mem.index != 0
            and ins.operands[1].shift.type == ARM_SFT_LSL
            and ins.operands[1].shift.value == 2
        ):
            off_r = _reg_name(ins, ins.operands[0].reg)
            base_r = _reg_name(ins, ins.operands[1].mem.base)
            idx_r = _reg_name(ins, ins.operands[1].mem.index)
            if base_r in pc_sub_base and idx_r in _GPR_NAMES:
                tbl_ldr_info[off_r] = (base_r, idx_r)
        elif (
            bm_pre == "add"
            and len(ins.operands) == 3
            and ins.operands[0].type == ARM_OP_REG
            and _reg_name(ins, ins.operands[0].reg) == "lr"
            and ins.operands[1].type == ARM_OP_REG
            and _reg_name(ins, ins.operands[1].reg) == "pc"
            and ins.operands[2].type == ARM_OP_IMM
            and ins.operands[2].imm in (4, 0)
        ):
            recent_lr_call = True
        elif (
            bm_pre == "add"
            and len(ins.operands) == 3
            and ins.operands[0].type == ARM_OP_REG
            and _reg_name(ins, ins.operands[0].reg) == "pc"
            and ins.operands[1].type == ARM_OP_REG
            and ins.operands[2].type == ARM_OP_REG
        ):
            r1 = _reg_name(ins, ins.operands[1].reg)
            r2 = _reg_name(ins, ins.operands[2].reg)
            matched_pic: tuple[str, str] | None = None
            if r1 in tbl_ldr_info and tbl_ldr_info[r1][0] == r2:
                matched_pic = tbl_ldr_info[r1]
            elif r2 in tbl_ldr_info and tbl_ldr_info[r2][0] == r1:
                matched_pic = tbl_ldr_info[r2]
            if matched_pic is not None:
                base_r, idx_r = matched_pic
                t_base = pc_sub_base[base_r]
                entries_pic: list[tuple[int, int]] = []
                for k in range(64):
                    w_val = _read_u32(image, t_base + k * 4)
                    if w_val is None:
                        break
                    if w_val == 0:
                        continue
                    if (w_val & 3) != 0 or w_val >= 0x10000:
                        break
                    tgt_va = t_base + w_val
                    if not (CODE_BASE <= tgt_va < CODE_BASE + len(image)):
                        break
                    entries_pic.append((k, tgt_va))
                    if addr <= tgt_va < pool_min:
                        branch_targets.add(tgt_va)
                if entries_pic:
                    add_pc_tables[ins.address] = (idx_r, entries_pic, recent_lr_call)
                    recent_lr_call = False
                    continue
            # Also handle ARM branch-table dispatch: `add pc, pc, <idx>, lsl #2`
            if (
                r1 == "pc"
                and r2 in _GPR_NAMES
                and ins.operands[2].shift.type == ARM_SFT_LSL
                and ins.operands[2].shift.value == 2
            ):
                t_base = ins.address + 8
                entries_b: list[tuple[int, int]] = []
                func_end = addr + size
                for k in range(64):
                    slot_va = t_base + k * 4
                    if slot_va >= func_end:
                        break
                    w_val = _read_u32(image, slot_va)
                    if w_val is None:
                        break
                    # Must be an unconditional `b` (0xEAxxxxxx) or `nop`/`mov r0, r0` (0xE1A00000).
                    if (w_val & 0xFF000000) == 0xEA000000:
                        imm24 = w_val & 0x00FFFFFF
                        if imm24 & 0x00800000:
                            imm24 -= 0x01000000
                        tgt_va = (slot_va + 8 + (imm24 << 2)) & 0xFFFFFFFF
                        entries_b.append((k, tgt_va))
                        if addr <= tgt_va < pool_min:
                            branch_targets.add(tgt_va)
                    elif w_val == 0xE1A00000:
                        continue
                    else:
                        break
                if entries_b:
                    add_pc_tables[ins.address] = (r2, entries_b, recent_lr_call)
                    recent_lr_call = False
                    continue
            return None, "jump_table_add_pc"
        if bm_pre == "ldr" and len(ins.operands) >= 2 and ins.operands[0].type == ARM_OP_REG:
            if _reg_name(ins, ins.operands[0].reg) == "pc":
                op1 = ins.operands[1]
                if (
                    op1.type == ARM_OP_MEM
                    and _reg_name(ins, op1.mem.base) == "pc"
                    and op1.mem.index != 0
                    and op1.shift.type == ARM_SFT_LSL
                    and op1.shift.value == 2
                    and not op1.subtracted
                ):
                    idx_reg = _reg_name(ins, op1.mem.index)
                    t_base = ins.address + 8
                    entries: list[int] = []
                    func_end = addr + size
                    for k in range(256):
                        w_va = t_base + k * 4
                        if w_va >= func_end:
                            break
                        tgt = _read_u32(image, w_va)
                        if tgt is None or (tgt & 3) != 0 or not (addr <= tgt < func_end):
                            break
                        # Stop if we hit already-identified case targets.
                        if entries and w_va in set(entries):
                            break
                        entries.append(tgt)
                        table_data_addrs.add(w_va)
                    if entries and idx_reg in _GPR_NAMES:
                        switch_tables[ins.address] = (idx_reg, entries)
                        branch_targets.update(t for t in entries if t < pool_min)
                        continue
                    return None, "jump_table_ldr_pc"
        if m == "ldr" and ins.op_str.startswith("pc, ["):
            return None, "jump_table_ldr_pc"
        if m == "add" and ins.op_str.startswith("pc,"):
            return None, "jump_table_add_pc"
        if bm_pre == "b":
            if ins.operands and ins.operands[0].type == ARM_OP_IMM:
                tgt = ins.operands[0].imm & 0xFFFFFFFF
                if addr <= tgt < pool_min:
                    branch_targets.add(tgt)

    insns = [ins for ins in insns if ins.address not in table_data_addrs]
    emitted_addrs: set[int] = {ins.address for ins in insns}

    uses_flags = False
    uses_sel = any(_base_mnem(i_pre.mnemonic, i_pre.cc) == "sel" for i_pre in insns)
    uses_vfp = False
    uses_sp = False
    has_backward_branch = False
    sp_frame_bytes = 256
    extern_decls: dict[str, str] = {}
    body_lines: list[str] = []
    fn_name = fn_name_override or func_names.get(addr, f"func_{addr:08x}")

    for ins in insns:
        if ins.address in branch_targets:
            body_lines.append(f"L_{ins.address:08x}:;")
        mnem = ins.mnemonic
        cc = ins.cc
        bm = _base_mnem(mnem, cc)
        ops = ins.operands
        stmts: list[str] = []

        # Strip 's' flag-update suffix for arithmetic/logic decoding.
        sets_flags = False
        base_op = bm
        if bm in (
            "adds", "subs", "rsbs", "ands", "orrs", "eors", "bics", "movs", "mvns", "lsls", "lsrs", "asrs", "muls", "sbcs", "adcs", "mlas",
        ):
            sets_flags = True
            base_op = bm[:-1]
            uses_flags = True

        # --- Switch table (`ldr<cc> pc, [pc, rX, lsl #2]`) ---
        if ins.address in switch_tables:
            idx_reg, entries = switch_tables[ins.address]
            cases_sql = " ".join(
                f"case {k}u: goto L_{t:08x};" for k, t in enumerate(entries) if t in emitted_addrs
            )
            stmts.append(f"switch ({idx_reg}) {{ {cases_sql} default: break; }}")
        # --- RVCT PIC dispatch table (`add pc, off, base`) ---
        elif ins.address in add_pc_tables:
            idx_reg, entries_pic, is_call = add_pc_tables[ins.address]
            case_parts: list[str] = []
            for k, t in entries_pic:
                if t in emitted_addrs:
                    case_parts.append(f"case {k}u: goto L_{t:08x};")
                elif (t & 3) != 0:
                    call_expr = f"reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x{(t | 1):08x}u)(r0, r1, r2, r3)"
                    if is_call:
                        case_parts.append(f"case {k}u: r0 = {call_expr}; break;")
                    else:
                        case_parts.append(f"case {k}u: return {call_expr};")
                else:
                    cname = func_names.get(t, f"func_{t:08x}")
                    call_alias = f"__h18_call_{t:08x}"
                    extern_decls[call_alias] = (
                        f'extern "C" u32 {call_alias}(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("{cname}"); // 0x{t:08x}'
                    )
                    if is_call:
                        case_parts.append(f"case {k}u: r0 = {call_alias}(r0, r1, r2, r3); break;")
                    else:
                        case_parts.append(f"case {k}u: return {call_alias}(r0, r1, r2, r3);")
            stmts.append(f"switch ({idx_reg}) {{ {' '.join(case_parts)} default: break; }}")
        # --- 3DS TLS register read (`mrc p15, #0, rX, c13, c0, #3`) ---
        elif base_op == "mrc":
            mt = re.match(r"^p15,\s*#?0,\s*(\w+),\s*c13,\s*c0,\s*#?3$", ins.op_str.strip())
            if not mt:
                return None, f"unsupported_sys:{mnem}"
            dst = _GPR_ALIAS.get(mt.group(1), mt.group(1))
            if dst not in _GPR_NAMES:
                return None, f"unsupported_mrc_dst:{dst}"
            stmts.append(f"{dst} = _cfg_get_tls();")
        # --- ARMv6K Data Synchronization/Memory Barrier (`mcr p15, #0, rN, c7, c10, #4` / `#5`) ---
        elif base_op == "mcr":
            if not re.match(r"^p15,\s*#?0,\s*(\w+),\s*c7,\s*c10,\s*#?[45]$", ins.op_str.strip()):
                return None, f"unsupported_sys:{mnem}"
            stmts.append("__sync_synchronize();")
        # --- 3DS CTR-SDK supervisor call (`svc #0xNN`, incl. conditional `svc<cc>`) ---
        elif base_op == "svc" and len(ops) == 1 and ops[0].type == ARM_OP_IMM:
            imm = ops[0].imm & 0x00FFFFFF
            stmts.append(
                f'{{ register u32 _s0 asm("r0") = r0; register u32 _s1 asm("r1") = r1; '
                f'register u32 _s2 asm("r2") = r2; register u32 _s3 asm("r3") = r3; '
                f'asm volatile("svc #0x{imm:x}" : "+r"(_s0), "+r"(_s1), "+r"(_s2), "+r"(_s3) :: "memory"); '
                f'r0 = _s0; r1 = _s1; r2 = _s2; r3 = _s3; }}'
            )
        # --- Branches & returns ---
        elif base_op == "b" and len(ops) == 1 and ops[0].type == ARM_OP_IMM:
            tgt = ops[0].imm & 0xFFFFFFFF
            if tgt in emitted_addrs:
                if tgt <= ins.address:
                    has_backward_branch = True
                stmts.append(f"goto L_{tgt:08x};")
            elif (tgt & 3) != 0:
                stmts.append(
                    f"return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x{(tgt | 1):08x}u)(r0, r1, r2, r3);"
                )
            else:
                cname = func_names.get(tgt, f"func_{tgt:08x}")
                call_alias = f"__h18_call_{tgt:08x}"
                extern_decls[call_alias] = (
                    f'extern "C" u32 {call_alias}(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("{cname}"); // 0x{tgt:08x}'
                )
                stmts.append(f"return {call_alias}(r0, r1, r2, r3);")
        elif base_op == "bl" and len(ops) == 1 and ops[0].type == ARM_OP_IMM:
            tgt = ops[0].imm & 0xFFFFFFFF
            cname = func_names.get(tgt, f"func_{tgt:08x}")
            if tgt == addr:
                stmts.append(f"r0 = __h18_lift_{addr:08x}(r0, r1, r2, r3);")
            elif (tgt & 3) != 0:
                stmts.append(
                    f"r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x{(tgt | 1):08x}u)(r0, r1, r2, r3);"
                )
            else:
                call_alias = f"__h18_call_{tgt:08x}"
                extern_decls[call_alias] = (
                    f'extern "C" u32 {call_alias}(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("{cname}"); // 0x{tgt:08x}'
                )
                stmts.append(f"r0 = {call_alias}(r0, r1, r2, r3);")
        elif base_op == "blx" and len(ops) == 1:
            if ops[0].type == ARM_OP_IMM:
                tgt = ops[0].imm & 0xFFFFFFFF
                cname = func_names.get(tgt, f"func_{tgt:08x}")
                if tgt == addr:
                    stmts.append(f"r0 = __h18_lift_{addr:08x}(r0, r1, r2, r3);")
                else:
                    # Immediate ARM `blx #tgt` always targets Thumb code (2-byte aligned);
                    # emit indirect interworking call with bit 0 set so R_ARM_CALL never fails.
                    stmts.append(
                        f"r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x{(tgt | 1):08x}u)(r0, r1, r2, r3);"
                    )
            elif ops[0].type == ARM_OP_REG:
                rn = _reg_name(ins, ops[0].reg)
                if rn not in _GPR_NAMES:
                    return None, f"unsupported_blx:{ins.op_str}"
                stmts.append(f"r0 = reinterpret_cast<u32(*)(u32,u32,u32,u32)>({rn})(r0, r1, r2, r3);")
            else:
                return None, f"unsupported_blx:{ins.op_str}"
        elif base_op == "bx" and len(ops) == 1 and ops[0].type == ARM_OP_REG:
            rn = _reg_name(ins, ops[0].reg)
            if rn == "lr":
                stmts.append("return r0;")
            elif rn in _GPR_NAMES:
                stmts.append(f"return reinterpret_cast<u32(*)(u32,u32,u32,u32)>({rn})(r0, r1, r2, r3);")
            else:
                return None, f"unsupported_bx:{rn}"
        elif base_op in ("nop", "pld", "pldw", "pli", "clrex"):
            stmts.append("/* nop/hint */")

        # --- Compare / test ---
        elif base_op in ("cmp", "cmn", "tst", "teq") and len(ops) == 2:
            a = _op_val(ins, ops[0])
            b = _op_val(ins, ops[1])
            if a is None or b is None:
                return None, f"unsupported_cmp:{mnem}"
            uses_flags = True
            if base_op == "cmp":
                stmts.append(f"(void)_cfg_sub_f({a}, {b}, N, Z, C, V);")
            elif base_op == "cmn":
                stmts.append(f"(void)_cfg_add_f({a}, {b}, N, Z, C, V);")
            elif base_op == "tst":
                stmts.append(f"_cfg_logic_f(({a}) & ({b}), N, Z);")
            else:
                stmts.append(f"_cfg_logic_f(({a}) ^ ({b}), N, Z);")

        # --- MOV / MVN / unary ---
        elif base_op in ("mov", "mvn", "clz", "rev", "rev16", "uxtb", "uxth", "sxtb", "sxth") and len(ops) == 2:
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            src = _op_val(ins, ops[1])
            if dst not in _GPR_NAMES or src is None:
                return None, f"unsupported_unary:{mnem}"
            if dst == "sp":
                uses_sp = True
            if base_op == "mov":
                expr = src
            elif base_op == "mvn":
                expr = f"(~({src}))"
            elif base_op == "clz":
                expr = f"_cfg_clz32({src})"
            elif base_op == "rev":
                expr = f"_cfg_rev32({src})"
            elif base_op == "rev16":
                expr = f"_cfg_rev16({src})"
            elif base_op == "uxtb":
                expr = f"(({src}) & 0xFFu)"
            elif base_op == "uxth":
                expr = f"(({src}) & 0xFFFFu)"
            elif base_op == "sxtb":
                expr = f"static_cast<u32>(static_cast<s32>(static_cast<s8>({src})))"
            else:
                expr = f"static_cast<u32>(static_cast<s32>(static_cast<s16>({src})))"
            if dst == "pc":
                stmts.append(f"return {expr};")
            elif sets_flags:
                stmts.append(f"{dst} = {expr}; _cfg_logic_f({dst}, N, Z);")
            else:
                stmts.append(f"{dst} = {expr};")

        elif base_op in ("sxtab", "sxtah") and len(ops) == 3:
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            rn = _reg_name(ins, ops[1].reg) if ops[1].type == ARM_OP_REG else ""
            src = _op_val(ins, ops[2])
            if dst not in _GPR_NAMES or rn not in _GPR_NAMES or src is None:
                return None, f"unsupported_sxta:{mnem}"
            ext_t = "s8" if base_op == "sxtab" else "s16"
            stmts.append(f"{dst} = {rn} + static_cast<u32>(static_cast<s32>(static_cast<{ext_t}>({src})));")

        # --- Shifts (standalone lsl/lsr/asr/ror/rrx) ---
        elif base_op == "rrx" and len(ops) == 2:
            uses_flags = True
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            src = _op_val(ins, ops[1])
            if dst not in _GPR_NAMES or src is None:
                return None, f"unsupported_shift:{mnem}"
            stmts.append(f"{dst} = (C ? 0x80000000u : 0u) | (({src}) >> 1u);")
        elif base_op in ("lsl", "lsr", "asr", "ror") and len(ops) in (2, 3):
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            if len(ops) == 2 and ops[1].shift.type != 0:
                # Capstone ARM encodes `lsrs r1, r0, #0x1f` (shifted alias) as 2 operands
                # with the shift attached to ops[1]; `_op_val` already emits `(r0 >> 31u)`.
                expr = _op_val(ins, ops[1])
                if dst not in _GPR_NAMES or expr is None:
                    return None, f"unsupported_shift:{mnem}"
                if sets_flags:
                    stmts.append(f"{dst} = {expr}; _cfg_logic_f({dst}, N, Z);")
                else:
                    stmts.append(f"{dst} = {expr};")
            else:
                if len(ops) == 2:
                    a = dst
                    b = _op_val(ins, ops[1])
                else:
                    a = _op_val(ins, ops[1])
                    b = _op_val(ins, ops[2])
                if dst not in _GPR_NAMES or a is None or b is None:
                    return None, f"unsupported_shift:{mnem}"
                if base_op == "lsl":
                    expr = f"((({b}) & 0xFFu) >= 32u ? 0u : (({a}) << (({b}) & 31u)))"
                elif base_op == "lsr":
                    expr = f"((({b}) & 0xFFu) >= 32u ? 0u : (({a}) >> (({b}) & 31u)))"
                elif base_op == "asr":
                    expr = f"_cfg_asr32({a}, (({b}) & 0xFFu) >= 32u ? 31u : (({b}) & 0xFFu))"
                else:
                    expr = f"_cfg_ror32({a}, (({b}) & 0xFFu))"
                if sets_flags:
                    stmts.append(f"{dst} = {expr}; _cfg_logic_f({dst}, N, Z);")
                else:
                    stmts.append(f"{dst} = {expr};")

        # --- Binary ALU ---
        elif base_op in ("add", "sub", "rsb", "adc", "sbc", "rsc", "and", "orr", "eor", "bic", "mul") and (
            len(ops) in (2, 3)
            or (len(ops) == 4 and ops[2].type == ARM_OP_IMM and ops[3].type == ARM_OP_IMM)
        ):
            if len(ops) == 2:
                dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
                a = dst
                b = _op_val(ins, ops[1])
            elif len(ops) == 3:
                dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
                a = _op_val(ins, ops[1])
                b = _op_val(ins, ops[2])
            else:
                # ARM 4-operand rotated immediate form (e.g. `add r0, pc, #156, #30`,
                # `andsne r1, r4, #24, #6`).
                dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
                a = _op_val(ins, ops[1])
                rot = ops[3].imm & 31
                raw_imm = ops[2].imm & 0xFFFFFFFF
                rot_imm = ((raw_imm >> rot) | (raw_imm << ((32 - rot) & 31))) & 0xFFFFFFFF if rot else raw_imm
                b = f"0x{rot_imm:x}u"
            if dst not in _GPR_NAMES or a is None or b is None:
                return None, f"unsupported_alu:{mnem}"
            if dst == "sp":
                uses_sp = True
                if base_op == "sub" and ops[-1].type == ARM_OP_IMM:
                    sp_frame_bytes = max(sp_frame_bytes, ops[-1].imm + 128)
            if base_op == "add":
                stmt = f"{dst} = _cfg_add_f({a}, {b}, N, Z, C, V);" if sets_flags else f"{dst} = ({a}) + ({b});"
            elif base_op == "sub":
                stmt = f"{dst} = _cfg_sub_f({a}, {b}, N, Z, C, V);" if sets_flags else f"{dst} = ({a}) - ({b});"
            elif base_op == "rsb":
                stmt = f"{dst} = _cfg_sub_f({b}, {a}, N, Z, C, V);" if sets_flags else f"{dst} = ({b}) - ({a});"
            elif base_op == "adc":
                uses_flags = True
                if sets_flags:
                    stmt = f"{{ u32 _aa = ({a}), _ab = ({b}), _ac = C ? 1u : 0u; u64 _aw = static_cast<u64>(_aa) + static_cast<u64>(_ab) + static_cast<u64>(_ac); {dst} = static_cast<u32>(_aw); N = ({dst} >> 31) != 0; Z = ({dst} == 0); C = (_aw >> 32) != 0; V = (((~(_aa ^ _ab)) & (_aa ^ {dst})) >> 31) != 0; }}"
                else:
                    stmt = f"{dst} = ({a}) + ({b}) + (C ? 1u : 0u);"
            elif base_op == "sbc":
                uses_flags = True
                if sets_flags:
                    stmt = f"{{ u32 _sa = ({a}), _sb = ({b}), _sc = C ? 0u : 1u; u64 _sw = static_cast<u64>(_sa) - static_cast<u64>(_sb) - static_cast<u64>(_sc); {dst} = static_cast<u32>(_sw); N = ({dst} >> 31) != 0; Z = ({dst} == 0); C = (_sw >> 32) == 0; V = ((((_sa ^ _sb) & (_sa ^ {dst})) >> 31) != 0); }}"
                else:
                    stmt = f"{dst} = ({a}) - ({b}) - (C ? 0u : 1u);"
            elif base_op == "rsc":
                uses_flags = True
                stmt = f"{dst} = ({b}) - ({a}) - (C ? 0u : 1u);"
            elif base_op == "and":
                stmt = f"{dst} = ({a}) & ({b});" + (" _cfg_logic_f(" + dst + ", N, Z);" if sets_flags else "")
            elif base_op == "orr":
                stmt = f"{dst} = ({a}) | ({b});" + (" _cfg_logic_f(" + dst + ", N, Z);" if sets_flags else "")
            elif base_op == "eor":
                stmt = f"{dst} = ({a}) ^ ({b});" + (" _cfg_logic_f(" + dst + ", N, Z);" if sets_flags else "")
            elif base_op == "bic":
                stmt = f"{dst} = ({a}) & ~({b});" + (" _cfg_logic_f(" + dst + ", N, Z);" if sets_flags else "")
            else:
                stmt = f"{dst} = ({a}) * ({b});" + (" _cfg_logic_f(" + dst + ", N, Z);" if sets_flags else "")
            if dst == "pc":
                return None, "alu_write_pc"
            stmts.append(stmt)

        # --- Multiply-accumulate / 64-bit mul ---
        elif base_op in ("mla", "mls") and len(ops) == 4:
            dst = _reg_name(ins, ops[0].reg)
            rn, rm, ra = (_reg_name(ins, ops[i].reg) for i in (1, 2, 3))
            if any(r not in _GPR_NAMES for r in (dst, rn, rm, ra)):
                return None, f"unsupported_mla:{mnem}"
            op_ch = "+" if base_op == "mla" else "-"
            if sets_flags:
                stmts.append(f"{dst} = {ra} {op_ch} ({rn} * {rm}); _cfg_logic_f({dst}, N, Z);")
            else:
                stmts.append(f"{dst} = {ra} {op_ch} ({rn} * {rm});")
        elif base_op in ("uhadd8", "uqsub8", "uqadd8", "uadd8", "ssub8", "uqsub16", "pkhbt", "uxtab", "sel") and len(ops) == 3:
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            rn = _op_val(ins, ops[1])
            rm = _op_val(ins, ops[2])
            if dst not in _GPR_NAMES or rn is None or rm is None:
                return None, f"unsupported_simd:{mnem}"
            if base_op == "uhadd8":
                stmts.append(f"{dst} = _cfg_uhadd8({rn}, {rm});")
            elif base_op == "uqsub8":
                stmts.append(f"{dst} = _cfg_uqsub8({rn}, {rm});")
            elif base_op == "uqadd8":
                stmts.append(f"{dst} = _cfg_uqadd8({rn}, {rm});")
            elif base_op == "uadd8":
                stmts.append(f"{dst} = _cfg_uadd8_ge({rn}, {rm}, GE);" if uses_sel else f"{dst} = _cfg_uadd8({rn}, {rm});")
            elif base_op == "ssub8":
                stmts.append(f"{dst} = _cfg_ssub8_ge({rn}, {rm}, GE);" if uses_sel else f"{dst} = _cfg_ssub8({rn}, {rm});")
            elif base_op == "sel":
                stmts.append(f"{dst} = _cfg_sel({rn}, {rm}, GE);")
            elif base_op == "uqsub16":
                stmts.append(f"{dst} = _cfg_uqsub16({rn}, {rm});")
            elif base_op == "pkhbt":
                stmts.append(f"{dst} = (({rn}) & 0xFFFFu) | (({rm}) & 0xFFFF0000u);")
            else:
                stmts.append(f"{dst} = ({rn}) + (({rm}) & 0xFFu);")
        elif base_op in ("smull", "umull", "smlal", "umlal") and len(ops) == 4:
            lo, hi, rn, rm = (_reg_name(ins, ops[i].reg) for i in range(4))
            if any(r not in _GPR_NAMES for r in (lo, hi, rn, rm)):
                return None, f"unsupported_mul64:{mnem}"
            if base_op in ("smull", "smlal"):
                prod = f"static_cast<u64>(static_cast<s64>(static_cast<s32>({rn})) * static_cast<s64>(static_cast<s32>({rm})))"
            else:
                prod = f"(static_cast<u64>({rn}) * static_cast<u64>({rm}))"
            if base_op in ("smlal", "umlal"):
                prod = f"((static_cast<u64>({hi}) << 32) | static_cast<u64>({lo})) + {prod}"
            stmts.append(f"{{ u64 _p = {prod}; {lo} = static_cast<u32>(_p); {hi} = static_cast<u32>(_p >> 32); }}")
        elif base_op in ("smulbb", "smulbt", "smultb", "smultt") and len(ops) == 3:
            dst, rn, rm = (_reg_name(ins, ops[i].reg) for i in range(3))
            if any(r not in _GPR_NAMES for r in (dst, rn, rm)):
                return None, f"unsupported_smul:{mnem}"
            a_half = f"static_cast<s32>(static_cast<s16>({rn} >> 16))" if base_op[4] == "t" else f"static_cast<s32>(static_cast<s16>({rn}))"
            b_half = f"static_cast<s32>(static_cast<s16>({rm} >> 16))" if base_op[5] == "t" else f"static_cast<s32>(static_cast<s16>({rm}))"
            stmts.append(f"{dst} = static_cast<u32>(({a_half}) * ({b_half}));")
        elif base_op in ("smlabb", "smlabt", "smlatb", "smlatt") and len(ops) == 4:
            dst, rn, rm, ra = (_reg_name(ins, ops[i].reg) for i in range(4))
            if any(r not in _GPR_NAMES for r in (dst, rn, rm, ra)):
                return None, f"unsupported_smlax:{mnem}"
            a_half = f"static_cast<s32>(static_cast<s16>({rn} >> 16))" if base_op[4] == "t" else f"static_cast<s32>(static_cast<s16>({rn}))"
            b_half = f"static_cast<s32>(static_cast<s16>({rm} >> 16))" if base_op[5] == "t" else f"static_cast<s32>(static_cast<s16>({rm}))"
            stmts.append(f"{dst} = {ra} + static_cast<u32>(({a_half}) * ({b_half}));")
        elif base_op == "usat" and len(ops) == 3:
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            sat_bits = ops[1].imm if ops[1].type == ARM_OP_IMM else -1
            src = _op_val(ins, ops[2])
            if dst not in _GPR_NAMES or sat_bits < 0 or sat_bits > 31 or src is None:
                return None, f"unsupported_usat:{mnem}"
            sat_max = (1 << sat_bits) - 1
            stmts.append(
                f"{{ s32 _sv = static_cast<s32>({src}); {dst} = _sv < 0 ? 0u : (static_cast<u32>(_sv) > 0x{sat_max:x}u ? 0x{sat_max:x}u : static_cast<u32>(_sv)); }}"
            )

        # --- Bitfield ops ---
        elif base_op in ("ubfx", "sbfx", "bfi") and len(ops) == 4:
            dst = _reg_name(ins, ops[0].reg)
            src = _reg_name(ins, ops[1].reg)
            lsb = ops[2].imm
            w = ops[3].imm
            mask = (1 << w) - 1
            if dst not in _GPR_NAMES or src not in _GPR_NAMES:
                return None, f"unsupported_bf:{mnem}"
            if base_op == "ubfx":
                stmts.append(f"{dst} = ({src} >> {lsb}u) & 0x{mask:x}u;")
            elif base_op == "sbfx":
                stmts.append(f"{dst} = _cfg_sbfx({src}, {lsb}u, {w}u);")
            else:
                stmts.append(f"{dst} = ({dst} & ~0x{(mask << lsb) & 0xFFFFFFFF:x}u) | (({src} & 0x{mask:x}u) << {lsb}u);")
        elif base_op == "bfc" and len(ops) == 3:
            dst = _reg_name(ins, ops[0].reg)
            lsb = ops[1].imm
            w = ops[2].imm
            mask = ((1 << w) - 1) << lsb
            stmts.append(f"{dst} &= ~0x{mask & 0xFFFFFFFF:x}u;")

        # --- Single loads / stores ---
        elif base_op in ("ldr", "ldrb", "ldrh", "ldrsb", "ldrsh") and len(ops) >= 2:
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            if dst not in _GPR_NAMES:
                return None, f"unsupported_ldr:{mnem}"
            if dst == "pc":
                return None, "ldr_pc"
            # Fold PC-relative literal pool constant directly from code.bin!
            if ops[1].type == ARM_OP_MEM and _reg_name(ins, ops[1].mem.base) == "pc" and ops[1].mem.index == 0 and base_op == "ldr":
                t_va = ins.address + 8 + ops[1].mem.disp
                val = _read_u32(image, t_va)
                if val is not None:
                    stmts.append(f"{dst} = 0x{val:x}u;")
                else:
                    return None, f"pool_oob:0x{t_va:x}"
            else:
                post = ops[2] if len(ops) >= 3 else None
                ma = _mem_addr(ins, ops[1], post_op=post)
                if ma is None:
                    return None, f"unsupported_ldr_mem:{ins.op_str}"
                a_expr, wb_reg, wb_expr = ma
                if wb_reg == "sp" or (ops[1].type == ARM_OP_MEM and _reg_name(ins, ops[1].mem.base) == "sp"):
                    uses_sp = True
                rd_fn = {"ldr": "_cfg_rd32", "ldrb": "_cfg_rd8", "ldrh": "_cfg_rd16", "ldrsb": "_cfg_rd8s", "ldrsh": "_cfg_rd16s"}[base_op]
                if wb_reg and wb_expr and wb_reg != dst:
                    # Capture address & writeback using pre-load register values so
                    # `ldr r1, [r0, r1, lsl #3]!` never clobbers `r1` before updating `r0`.
                    stmts.append(
                        f"{{ u32 _a = {a_expr}; u32 _wb = {wb_expr}; {dst} = {rd_fn}(_a); {wb_reg} = _wb; }}"
                    )
                else:
                    stmts.append(f"{dst} = {rd_fn}({a_expr});")
        elif base_op in ("str", "strb", "strh") and len(ops) >= 2:
            src = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            if src not in _GPR_NAMES:
                return None, f"unsupported_str:{mnem}"
            post = ops[2] if len(ops) >= 3 else None
            ma = _mem_addr(ins, ops[1], post_op=post)
            if ma is None:
                return None, f"unsupported_str_mem:{ins.op_str}"
            a_expr, wb_reg, wb_expr = ma
            if wb_reg == "sp" or (ops[1].type == ARM_OP_MEM and _reg_name(ins, ops[1].mem.base) == "sp"):
                uses_sp = True
            wr_fn = {"str": "_cfg_wr32", "strb": "_cfg_wr8", "strh": "_cfg_wr16"}[base_op]
            stmts.append(f"{wr_fn}({a_expr}, {src});")
            if wb_reg and wb_expr:
                stmts.append(f"{wb_reg} = {wb_expr};")

        # --- Exclusive load/store (single-core / Unicorn model: strex succeeds with 0) ---
        elif base_op in ("ldrex", "ldrexb", "ldrexh") and len(ops) == 2:
            dst = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            ma = _mem_addr(ins, ops[1])
            if dst not in _GPR_NAMES or ma is None:
                return None, f"unsupported_ldrex:{mnem}"
            rd_fn = {"ldrex": "_cfg_rd32", "ldrexb": "_cfg_rd8", "ldrexh": "_cfg_rd16"}[base_op]
            stmts.append(f"{dst} = {rd_fn}({ma[0]});")
        elif base_op in ("strex", "strexb", "strexh") and len(ops) == 3:
            res_r = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            src = _reg_name(ins, ops[1].reg) if ops[1].type == ARM_OP_REG else ""
            ma = _mem_addr(ins, ops[2])
            if res_r not in _GPR_NAMES or src not in _GPR_NAMES or ma is None:
                return None, f"unsupported_strex:{mnem}"
            wr_fn = {"strex": "_cfg_wr32", "strexb": "_cfg_wr8", "strexh": "_cfg_wr16"}[base_op]
            stmts.append(f"{wr_fn}({ma[0]}, {src}); {res_r} = 0u;")
        elif base_op == "ldrexd" and len(ops) == 3:
            r_lo = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            r_hi = _reg_name(ins, ops[1].reg) if ops[1].type == ARM_OP_REG else ""
            ma = _mem_addr(ins, ops[2])
            if r_lo not in _GPR_NAMES or r_hi not in _GPR_NAMES or ma is None:
                return None, f"unsupported_ldrexd:{mnem}"
            stmts.append(f"{{ u32 _ea = {ma[0]}; {r_lo} = _cfg_rd32(_ea); {r_hi} = _cfg_rd32(_ea + 4u); }}")
        elif base_op == "strexd" and len(ops) == 4:
            res_r = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            r_lo = _reg_name(ins, ops[1].reg) if ops[1].type == ARM_OP_REG else ""
            r_hi = _reg_name(ins, ops[2].reg) if ops[2].type == ARM_OP_REG else ""
            ma = _mem_addr(ins, ops[3])
            if res_r not in _GPR_NAMES or r_lo not in _GPR_NAMES or r_hi not in _GPR_NAMES or ma is None:
                return None, f"unsupported_strexd:{mnem}"
            stmts.append(f"{{ u32 _ea = {ma[0]}; _cfg_wr32(_ea, {r_lo}); _cfg_wr32(_ea + 4u, {r_hi}); {res_r} = 0u; }}")

        # --- Dual loads / stores (`ldrd`/`strd`) ---
        elif base_op in ("ldrd", "strd") and len(ops) >= 3:
            r_lo = _reg_name(ins, ops[0].reg)
            r_hi = _reg_name(ins, ops[1].reg)
            post = ops[3] if len(ops) >= 4 else None
            ma = _mem_addr(ins, ops[2], post_op=post)
            if ma is None or r_lo not in _GPR_NAMES or r_hi not in _GPR_NAMES:
                return None, f"unsupported_dmem:{mnem}"
            a_expr, wb_reg, wb_expr = ma
            if wb_reg == "sp" or _reg_name(ins, ops[2].mem.base) == "sp":
                uses_sp = True
            if base_op == "ldrd":
                if wb_reg and wb_expr:
                    stmts.append(
                        f"{{ u32 _a = {a_expr}; u32 _wb = {wb_expr}; {r_lo} = _cfg_rd32(_a); {r_hi} = _cfg_rd32(_a + 4u); {wb_reg} = _wb; }}"
                    )
                else:
                    stmts.append(f"{{ u32 _a = {a_expr}; {r_lo} = _cfg_rd32(_a); {r_hi} = _cfg_rd32(_a + 4u); }}")
            else:
                stmts.append(f"{{ u32 _a = {a_expr}; _cfg_wr32(_a, {r_lo}); _cfg_wr32(_a + 4u, {r_hi}); }}")
                if wb_reg and wb_expr:
                    stmts.append(f"{wb_reg} = {wb_expr};")

        # --- Push / Pop / LDM / STM ---
        elif base_op == "push" and len(ops) >= 1:
            uses_sp = True
            regs = [_reg_name(ins, o.reg) for o in ops if o.type == ARM_OP_REG]
            n = len(regs)
            sp_frame_bytes = max(sp_frame_bytes, n * 4 + 256)
            stmts.append(f"sp -= {n * 4}u;")
            for i, r in enumerate(regs):
                if r not in _GPR_NAMES:
                    return None, f"unsupported_push_reg:{r}"
                stmts.append(f"_cfg_wr32(sp + {i * 4}u, {r});")
        elif base_op == "pop" and len(ops) >= 1:
            uses_sp = True
            regs = [_reg_name(ins, o.reg) for o in ops if o.type == ARM_OP_REG]
            ret_after = False
            for i, r in enumerate(regs):
                if r == "pc":
                    ret_after = True
                elif r in _GPR_NAMES:
                    stmts.append(f"{r} = _cfg_rd32(sp + {i * 4}u);")
                else:
                    return None, f"unsupported_pop_reg:{r}"
            stmts.append(f"sp += {len(regs) * 4}u;")
            if ret_after:
                stmts.append("return r0;")
        elif base_op in ("ldm", "ldmia", "ldmib", "ldmdb", "ldmda", "stm", "stmia", "stmib", "stmdb", "stmda") and len(ops) >= 2:
            base_r = _reg_name(ins, ops[0].reg)
            regs = [_reg_name(ins, o.reg) for o in ops[1:] if o.type == ARM_OP_REG]
            if base_r not in _GPR_NAMES or any(r not in _GPR_NAMES for r in regs):
                return None, f"unsupported_ldm_stm:{mnem}"
            if base_r == "sp":
                uses_sp = True
            n = len(regs)
            is_load = base_op.startswith("ldm")
            if base_op.endswith("ia") or base_op in ("ldm", "stm"):
                start_off, wb_delta = 0, n * 4
            elif base_op.endswith("ib"):
                start_off, wb_delta = 4, n * 4
            elif base_op.endswith("db"):
                start_off, wb_delta = -n * 4, -n * 4
            else:
                start_off, wb_delta = -(n - 1) * 4, -n * 4
            ret_after = False
            stmts.append(f"{{ u32 _b = {base_r};")
            for i, r in enumerate(regs):
                off_i = start_off + i * 4
                addr_e = f"_b + {off_i}u" if off_i >= 0 else f"_b - {-off_i}u"
                if is_load:
                    if r == "pc":
                        ret_after = True
                    else:
                        stmts.append(f"{r} = _cfg_rd32({addr_e});")
                else:
                    stmts.append(f"_cfg_wr32({addr_e}, {r});")
            if ins.writeback:
                stmts.append(f"{base_r} = _b {'+' if wb_delta >= 0 else '-'} {abs(wb_delta)}u;")
            stmts.append("}")
            if ret_after:
                stmts.append("return r0;")

        # --- VFP baseline ---
        elif base_op == "vldr" and len(ops) == 2:
            uses_vfp = True
            dn = ins.reg_name(ops[0].reg)
            si, di = _sreg_idx(dn), _dreg_idx(dn)
            if si is None and di is None:
                return None, f"unsupported_vldr_reg:{dn}"
            if ops[1].type == ARM_OP_MEM and _reg_name(ins, ops[1].mem.base) == "pc":
                t_va = ins.address + 8 + ops[1].mem.disp
                if si is not None:
                    val = _read_u32(image, t_va)
                    if val is None:
                        return None, f"vpool_oob:0x{t_va:x}"
                    stmts.append(f"s[{si}] = 0x{val:x}u;")
                else:
                    val = _read_u64(image, t_va)
                    if val is None:
                        return None, f"vpool_oob:0x{t_va:x}"
                    stmts.append(f"s[{di*2}] = 0x{val & 0xFFFFFFFF:x}u; s[{di*2+1}] = 0x{(val >> 32) & 0xFFFFFFFF:x}u;")
            else:
                ma = _mem_addr(ins, ops[1])
                if ma is None:
                    return None, f"unsupported_vldr_mem:{ins.op_str}"
                a_expr, _, _ = ma
                if si is not None:
                    stmts.append(f"s[{si}] = _cfg_rd32({a_expr});")
                else:
                    stmts.append(f"{{ u32 _a = {a_expr}; s[{di*2}] = _cfg_rd32(_a); s[{di*2+1}] = _cfg_rd32(_a + 4u); }}")
        elif base_op == "vstr" and len(ops) == 2:
            uses_vfp = True
            sn = ins.reg_name(ops[0].reg)
            si, di = _sreg_idx(sn), _dreg_idx(sn)
            ma = _mem_addr(ins, ops[1])
            if ma is None or (si is None and di is None):
                return None, f"unsupported_vstr:{ins.op_str}"
            a_expr, _, _ = ma
            if si is not None:
                stmts.append(f"_cfg_wr32({a_expr}, s[{si}]);")
            else:
                stmts.append(f"{{ u32 _a = {a_expr}; _cfg_wr32(_a, s[{di*2}]); _cfg_wr32(_a + 4u, s[{di*2+1}]); }}")
        elif base_op in ("vmov", "vmov.f32", "vmov.f64") and len(ops) == 2:
            uses_vfp = True
            d0 = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            if ops[1].type == ARM_OP_FP:
                si = _sreg_idx(d0)
                di = _dreg_idx(d0)
                if si is not None:
                    bits = struct.unpack("<I", struct.pack("<f", ops[1].fp))[0]
                    stmts.append(f"s[{si}] = 0x{bits:x}u;")
                elif di is not None:
                    bits = struct.unpack("<Q", struct.pack("<d", ops[1].fp))[0]
                    stmts.append(
                        f"s[{di*2}] = 0x{bits & 0xFFFFFFFF:x}u; s[{di*2+1}] = 0x{(bits >> 32) & 0xFFFFFFFF:x}u;"
                    )
                else:
                    return None, f"unsupported_vmov_fp:{ins.op_str}"
            elif ops[1].type == ARM_OP_REG:
                d1 = _reg_name(ins, ops[1].reg)
                si0, si1 = _sreg_idx(d0), _sreg_idx(d1)
                di0, di1 = _dreg_idx(d0), _dreg_idx(d1)
                if si0 is not None and si1 is not None:
                    stmts.append(f"s[{si0}] = s[{si1}];")
                elif di0 is not None and di1 is not None:
                    stmts.append(f"s[{di0*2}] = s[{di1*2}]; s[{di0*2+1}] = s[{di1*2+1}];")
                elif si0 is not None and d1 in _GPR_NAMES:
                    stmts.append(f"s[{si0}] = {d1};")
                elif d0 in _GPR_NAMES and si1 is not None:
                    stmts.append(f"{d0} = s[{si1}];")
                else:
                    return None, f"unsupported_vmov:{ins.op_str}"
            else:
                return None, f"unsupported_vmov:{ins.op_str}"
        elif base_op == "vmov" and len(ops) == 3:
            uses_vfp = True
            names3 = [_reg_name(ins, o.reg) if o.type == ARM_OP_REG else "" for o in ops]
            di0 = _dreg_idx(names3[0])
            di2 = _dreg_idx(names3[2])
            if di0 is not None and names3[1] in _GPR_NAMES and names3[2] in _GPR_NAMES:
                stmts.append(f"s[{di0*2}] = {names3[1]}; s[{di0*2+1}] = {names3[2]};")
            elif di2 is not None and names3[0] in _GPR_NAMES and names3[1] in _GPR_NAMES:
                stmts.append(f"{names3[0]} = s[{di2*2}]; {names3[1]} = s[{di2*2+1}];")
            else:
                return None, f"unsupported_vmov3:{ins.op_str}"
        elif base_op in ("vadd.f32", "vsub.f32", "vmul.f32", "vdiv.f32", "vnmul.f32") and len(ops) == 3:
            uses_vfp = True
            d0, d1, d2 = (_sreg_idx(ins.reg_name(ops[i].reg)) for i in range(3))
            if d0 is None or d1 is None or d2 is None:
                return None, f"unsupported_vfp_bin:{mnem}"
            if base_op == "vnmul.f32":
                stmts.append(f"s[{d0}] = _cfg_u32(-(_cfg_f32(s[{d1}]) * _cfg_f32(s[{d2}])));")
            else:
                op_ch = {"vadd.f32": "+", "vsub.f32": "-", "vmul.f32": "*", "vdiv.f32": "/"}[base_op]
                stmts.append(f"s[{d0}] = _cfg_u32(_cfg_f32(s[{d1}]) {op_ch} _cfg_f32(s[{d2}]));")
        elif base_op in ("vadd.f64", "vsub.f64", "vmul.f64", "vdiv.f64") and len(ops) == 3:
            uses_vfp = True
            d0, d1, d2 = (_dreg_idx(ins.reg_name(ops[i].reg)) for i in range(3))
            if d0 is None or d1 is None or d2 is None:
                return None, f"unsupported_vfp64_bin:{mnem}"
            op_ch = {"vadd.f64": "+", "vsub.f64": "-", "vmul.f64": "*", "vdiv.f64": "/"}[base_op]
            stmts.append(
                f"{{ double _a = _cfg_f64((static_cast<u64>(s[{d1*2+1}]) << 32) | s[{d1*2}]); "
                f"double _b = _cfg_f64((static_cast<u64>(s[{d2*2+1}]) << 32) | s[{d2*2}]); "
                f"double _r = _a {op_ch} _b; u64 _u; __builtin_memcpy(&_u, &_r, 8); "
                f"s[{d0*2}] = static_cast<u32>(_u); s[{d0*2+1}] = static_cast<u32>(_u >> 32); }}"
            )
        elif base_op in ("vmla.f32", "vmls.f32", "vnmla.f32", "vnmls.f32") and len(ops) == 3:
            uses_vfp = True
            d0, d1, d2 = (_sreg_idx(ins.reg_name(ops[i].reg)) for i in range(3))
            if d0 is None or d1 is None or d2 is None:
                return None, f"unsupported_vfp_mac:{mnem}"
            if base_op == "vmla.f32":
                stmts.append(f"s[{d0}] = _cfg_u32(_cfg_f32(s[{d0}]) + (_cfg_f32(s[{d1}]) * _cfg_f32(s[{d2}])));")
            elif base_op == "vmls.f32":
                stmts.append(f"s[{d0}] = _cfg_u32(_cfg_f32(s[{d0}]) - (_cfg_f32(s[{d1}]) * _cfg_f32(s[{d2}])));")
            elif base_op == "vnmla.f32":
                stmts.append(f"s[{d0}] = _cfg_u32((-_cfg_f32(s[{d0}])) - (_cfg_f32(s[{d1}]) * _cfg_f32(s[{d2}])));")
            else:
                stmts.append(f"s[{d0}] = _cfg_u32((-_cfg_f32(s[{d0}])) + (_cfg_f32(s[{d1}]) * _cfg_f32(s[{d2}])));")
        elif base_op in ("vneg.f32", "vabs.f32", "vsqrt.f32") and len(ops) == 2:
            uses_vfp = True
            d0, d1 = _sreg_idx(ins.reg_name(ops[0].reg)), _sreg_idx(ins.reg_name(ops[1].reg))
            if d0 is None or d1 is None:
                return None, f"unsupported_vfp_un:{mnem}"
            if base_op == "vneg.f32":
                expr = f"(-_cfg_f32(s[{d1}]))"
            elif base_op == "vabs.f32":
                expr = f"__builtin_fabsf(_cfg_f32(s[{d1}]))"
            else:
                expr = f"_cfg_sqrtf(_cfg_f32(s[{d1}]))"
            stmts.append(f"s[{d0}] = _cfg_u32({expr});")
        elif base_op in ("vcmp.f32", "vcmpe.f32") and len(ops) == 2:
            uses_vfp = True
            uses_flags = True
            d0 = _sreg_idx(ins.reg_name(ops[0].reg))
            if d0 is None:
                return None, f"unsupported_vcmp:{ins.op_str}"
            if ops[1].type == ARM_OP_FP:
                b_expr = f"0x{struct.unpack('<I', struct.pack('<f', ops[1].fp))[0]:x}u"
            else:
                d1 = _sreg_idx(ins.reg_name(ops[1].reg))
                if d1 is None:
                    return None, f"unsupported_vcmp:{ins.op_str}"
                b_expr = f"s[{d1}]"
            stmts.append(f"_cfg_vcmp_f(s[{d0}], {b_expr}, N, Z, C, V);")
        elif base_op == "vmrs":
            uses_vfp = True
            uses_flags = True
            stmts.append("/* vmrs apsr_nzcv, fpscr */")
        elif base_op in ("vpush", "vpop"):
            uses_vfp = True
            uses_sp = True
            sregs = [_sreg_idx(ins.reg_name(o.reg)) for o in ops if o.type == ARM_OP_REG]
            dregs = [_dreg_idx(ins.reg_name(o.reg)) for o in ops if o.type == ARM_OP_REG]
            if all(x is not None for x in sregs):
                n = len(sregs)
                if base_op == "vpush":
                    stmts.append(f"sp -= {n * 4}u;")
                    for i, si in enumerate(sregs):
                        stmts.append(f"_cfg_wr32(sp + {i * 4}u, s[{si}]);")
                else:
                    for i, si in enumerate(sregs):
                        stmts.append(f"s[{si}] = _cfg_rd32(sp + {i * 4}u);")
                    stmts.append(f"sp += {n * 4}u;")
            elif all(x is not None for x in dregs):
                n = len(dregs)
                if base_op == "vpush":
                    stmts.append(f"sp -= {n * 8}u;")
                    for i, di in enumerate(dregs):
                        stmts.append(f"_cfg_wr32(sp + {i * 8}u, s[{di*2}]); _cfg_wr32(sp + {i * 8 + 4}u, s[{di*2+1}]);")
                else:
                    for i, di in enumerate(dregs):
                        stmts.append(f"s[{di*2}] = _cfg_rd32(sp + {i * 8}u); s[{di*2+1}] = _cfg_rd32(sp + {i * 8 + 4}u);")
                    stmts.append(f"sp += {n * 8}u;")
            else:
                return None, f"unsupported_{base_op}:{ins.op_str}"
        elif base_op in ("vldm", "vldmia", "vldmdb", "vstm", "vstmia", "vstmdb") and len(ops) >= 2:
            uses_vfp = True
            base_r = _reg_name(ins, ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            if base_r not in _GPR_NAMES:
                return None, f"unsupported_{base_op}:{ins.op_str}"
            if base_r == "sp":
                uses_sp = True
            sregs = [_sreg_idx(ins.reg_name(o.reg)) for o in ops[1:] if o.type == ARM_OP_REG]
            dregs = [_dreg_idx(ins.reg_name(o.reg)) for o in ops[1:] if o.type == ARM_OP_REG]
            is_load = base_op.startswith("vldm")
            is_db = base_op.endswith("db")
            if sregs and all(x is not None for x in sregs):
                n = len(sregs)
                start_off = -n * 4 if is_db else 0
                wb_delta = -n * 4 if is_db else n * 4
                stmts.append(f"{{ u32 _b = {base_r};")
                for i, si in enumerate(sregs):
                    off_i = start_off + i * 4
                    addr_e = f"_b + {off_i}u" if off_i >= 0 else f"_b - {-off_i}u"
                    if is_load:
                        stmts.append(f"s[{si}] = _cfg_rd32({addr_e});")
                    else:
                        stmts.append(f"_cfg_wr32({addr_e}, s[{si}]);")
                if ins.writeback:
                    stmts.append(f"{base_r} = _b {'+' if wb_delta >= 0 else '-'} {abs(wb_delta)}u;")
                stmts.append("}")
            elif dregs and all(x is not None for x in dregs):
                n = len(dregs)
                start_off = -n * 8 if is_db else 0
                wb_delta = -n * 8 if is_db else n * 8
                stmts.append(f"{{ u32 _b = {base_r};")
                for i, di in enumerate(dregs):
                    off_i = start_off + i * 8
                    addr_e = f"_b + {off_i}u" if off_i >= 0 else f"_b - {-off_i}u"
                    if is_load:
                        stmts.append(f"s[{di*2}] = _cfg_rd32({addr_e}); s[{di*2+1}] = _cfg_rd32(({addr_e}) + 4u);")
                    else:
                        stmts.append(f"_cfg_wr32({addr_e}, s[{di*2}]); _cfg_wr32(({addr_e}) + 4u, s[{di*2+1}]);")
                if ins.writeback:
                    stmts.append(f"{base_r} = _b {'+' if wb_delta >= 0 else '-'} {abs(wb_delta)}u;")
                stmts.append("}")
            else:
                return None, f"unsupported_{base_op}:{ins.op_str}"
        elif base_op in (
            "vcvt.f32.s32",
            "vcvt.f32.u32",
            "vcvt.s32.f32",
            "vcvt.u32.f32",
            "vcvtr.s32.f32",
            "vcvtr.u32.f32",
            "vcvt.f32.f64",
            "vcvt.f64.f32",
        ) and len(ops) == 2:
            uses_vfp = True
            d0_nm = ins.reg_name(ops[0].reg) if ops[0].type == ARM_OP_REG else ""
            d1_nm = ins.reg_name(ops[1].reg) if ops[1].type == ARM_OP_REG else ""
            if base_op == "vcvt.f32.f64":
                si0, di1 = _sreg_idx(d0_nm), _dreg_idx(d1_nm)
                if si0 is None or di1 is None:
                    return None, f"unsupported_vcvt:{ins.op_str}"
                stmts.append(
                    f"s[{si0}] = _cfg_u32(static_cast<float>(_cfg_f64((static_cast<u64>(s[{di1*2+1}]) << 32) | s[{di1*2}])));"
                )
            elif base_op == "vcvt.f64.f32":
                di0, si1 = _dreg_idx(d0_nm), _sreg_idx(d1_nm)
                if di0 is None or si1 is None:
                    return None, f"unsupported_vcvt:{ins.op_str}"
                stmts.append(
                    f"{{ u64 _d = _cfg_u64(static_cast<double>(_cfg_f32(s[{si1}]))); s[{di0*2}] = static_cast<u32>(_d); s[{di0*2+1}] = static_cast<u32>(_d >> 32); }}"
                )
            else:
                si0, si1 = _sreg_idx(d0_nm), _sreg_idx(d1_nm)
                if si0 is None or si1 is None:
                    return None, f"unsupported_vcvt:{ins.op_str}"
                if base_op == "vcvt.f32.s32":
                    stmts.append(f"s[{si0}] = _cfg_u32(static_cast<float>(static_cast<s32>(s[{si1}])));")
                elif base_op == "vcvt.f32.u32":
                    stmts.append(f"s[{si0}] = _cfg_u32(static_cast<float>(s[{si1}]));")
                elif base_op in ("vcvt.s32.f32", "vcvtr.s32.f32"):
                    stmts.append(f"s[{si0}] = static_cast<u32>(static_cast<s32>(_cfg_f32(s[{si1}])));")
                else:
                    stmts.append(f"s[{si0}] = static_cast<u32>(_cfg_f32(s[{si1}]));")
        else:
            return None, f"unsupported_mnem:{base_op}"

        if cc in _CC_EXPR:
            uses_flags = True
            joined = " ".join(stmts)
            body_lines.append(f"    if ({_CC_EXPR[cc]}) {{ {joined} }}")
        else:
            for st in stmts:
                body_lines.append(f"    {st}")

    # Detect incoming AAPCS stack arguments: track `stack_depth` across entry-block
    # `push`/`vpush`/`sub sp` and detect any load or `add rX, sp, #imm` referencing
    # `[caller_sp + off]` (`off >= stack_depth`).
    reads_incoming_sp = False
    _stack_depth = 0
    for _ins in insns[:24]:
        _bm = _base_mnem(_ins.mnemonic, _ins.cc)
        if _bm in ("b", "bl", "blx", "bx", "pop", "vpop"):
            break
        if _bm == "push":
            _stack_depth += 4 * len(_ins.operands)
            continue
        if _bm == "vpush":
            _reg_sz = 8 if any("d" in _reg_name(_ins, o.reg) for o in _ins.operands if o.type == ARM_OP_REG) else 4
            _stack_depth += _reg_sz * len(_ins.operands)
            continue
        if _bm == "sub" and len(_ins.operands) == 3 and _reg_name(_ins, _ins.operands[0].reg) == "sp" and _reg_name(_ins, _ins.operands[1].reg) == "sp" and _ins.operands[2].type == ARM_OP_IMM:
            _stack_depth += _ins.operands[2].imm
            continue
        if _bm == "add" and len(_ins.operands) == 3 and _ins.operands[1].type == ARM_OP_REG and _reg_name(_ins, _ins.operands[1].reg) == "sp" and _ins.operands[2].type == ARM_OP_IMM and _reg_name(_ins, _ins.operands[0].reg) != "sp":
            if _ins.operands[2].imm >= _stack_depth:
                reads_incoming_sp = True
                break
        if _bm in ("ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "ldrd", "vldr", "ldm", "ldmia", "vldm", "vldmia"):
            if "[sp" in _ins.op_str:
                _disp = 0
                for _op in _ins.operands:
                    if _op.type == ARM_OP_MEM and _reg_name(_ins, _op.mem.base) == "sp":
                        _disp = _op.mem.disp
                        break
                if _disp >= _stack_depth:
                    reads_incoming_sp = True
                    break
            elif re.match(r"^sp\s*,", _ins.op_str.strip()) and _stack_depth == 0:
                reads_incoming_sp = True
                break

    # Emit clean self-contained function using __asm__ alias so existing header/caller
    # declarations never collide while the ELF symbol remains identical.
    lift_alias = f"__h18_lift_{addr:08x}"
    sig_params = (
        "u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11"
        if reads_incoming_sp
        else "u32 a0, u32 a1, u32 a2, u32 a3"
    )
    header = (
        [f"// DECOMP_FUNC(0x{addr:08x}, {size})"] if emit_marker else []
    ) + [
        f'extern "C" u32 {lift_alias}({sig_params}) __asm__("{fn_name}");',
        f'extern "C" u32 {lift_alias}({sig_params}) {{',
        "    u32 r0 = a0, r1 = a1, r2 = a2, r3 = a3;",
        "    u32 r4 = 0, r5 = 0, r6 = 0, r7 = 0, r8 = 0, r9 = 0, r10 = 0, r11 = 0, r12 = 0, lr = 0;",
    ]
    if reads_incoming_sp:
        uses_sp = True
    if not uses_sp and re.search(r"\bsp\b", "\n".join(body_lines)):
        uses_sp = True
    if uses_sp:
        sp_frame_bytes = (sp_frame_bytes + 7) & ~7
        total_sp_buf = sp_frame_bytes + (32 if reads_incoming_sp else 0)
        header.append(f"    alignas(8) u8 sp_buf[{total_sp_buf}];")
        header.append(f"    _cfg_zero_sp(sp_buf, {total_sp_buf}u);")
        header.append(f"    u32 sp = static_cast<u32>(reinterpret_cast<uintptr_t>(sp_buf + {sp_frame_bytes}));")
        if reads_incoming_sp:
            header.append(
                "    _cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); "
                "_cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);"
            )
    if uses_flags:
        header.append("    bool N = false, Z = false, C = false, V = false;")
    if uses_sel:
        header.append("    u32 GE = 0u; (void)GE;")
    if uses_vfp:
        header.append("    u32 s[32] = {};")
        # Preserve incoming AAPCS-VFP caller-saved float argument registers (s0..s15)
        # referenced by this function, so hard-float callers and differential tests do
        # not silently compute with zeroed `s[k]`.
        body_joined = "\n".join(body_lines)
        live_in_s = sorted(
            {int(m.group(1)) for m in re.finditer(r"\bs\[(\d+)\]", body_joined) if int(m.group(1)) < 16}
        )
        for sk in live_in_s:
            header.append(f'    __asm__ volatile("vmov %0, s{sk}" : "=r"(s[{sk}]));')
        # Mirror `s[0]` back to VFP return register on every exit when `s[0]` is touched.
        writes_s0 = bool(re.search(r"\bs\[0\]\s*=", body_joined)) or (0 in live_in_s)
        if writes_s0:
            new_body: list[str] = []
            for ln in body_lines:
                if "return r0;" in ln:
                    ln = ln.replace(
                        "return r0;",
                        '{ __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }',
                    )
                new_body.append(ln)
            body_lines = new_body
    # Silence unused register warnings in clean builds.
    header.append("    (void)r4; (void)r5; (void)r6; (void)r7; (void)r8; (void)r9; (void)r10; (void)r11; (void)r12; (void)lr;")
    # If the final instruction does not unconditionally terminate (fallthrough stub
    # like `mov r0, r0` or `cmp r0, #0; bxeq lr`), emit a tail-call to `addr + size`
    # when there is no trailing literal pool blocking fallthrough.
    last_ins = insns[-1]
    last_bm = _base_mnem(last_ins.mnemonic, last_ins.cc)
    uncond = last_ins.cc in (ARM_CC_AL, ARM_CC_INVALID)
    is_term = uncond and (
        last_bm in ("b", "bx")
        or (last_bm in ("pop", "ldm", "ldmia", "ldmib", "ldmdb", "ldmda") and "pc" in last_ins.op_str)
        or (last_bm in ("mov", "ldr") and last_ins.op_str.startswith("pc,"))
    )
    ft_va = addr + size
    if not is_term and pool_min == ft_va and last_ins.address + 4 == ft_va and (ft_va - CODE_BASE) < len(image):
        if (ft_va & 3) != 0:
            body_lines.append(
                f"    return reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x{(ft_va | 1):08x}u)(r0, r1, r2, r3);"
            )
        else:
            cname = func_names.get(ft_va, f"func_{ft_va:08x}")
            call_alias = f"__h18_call_{ft_va:08x}"
            extern_decls[call_alias] = (
                f'extern "C" u32 {call_alias}(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("{cname}"); // 0x{ft_va:08x}'
            )
            body_lines.append(f"    return {call_alias}(r0, r1, r2, r3);")
    else:
        if uses_vfp and (
            bool(re.search(r"\bs\[0\]\s*=", "\n".join(body_lines)))
            or "s0" in "\n".join(header)
        ):
            body_lines.append('    __asm__ volatile("vmov s0, %0" : : "r"(s[0]));')
        body_lines.append("    return r0;")
    body_lines.append("}")
    c_code = "\n".join(header + body_lines) + "\n"
    return {
        "addr": addr,
        "size": size,
        "name": fn_name,
        "c_code": c_code,
        "extern_decls": list(extern_decls.values()),
        "uses_vfp": uses_vfp,
        "uses_sp": uses_sp,
        "has_loops": has_backward_branch,
        "branch_targets": len(branch_targets),
    }, ""


def scan_file(
    path: Path,
    md: Cs,
    image: bytes,
    func_names: dict[int, str],
    *,
    max_size: int = 65536,
) -> tuple[int, list[dict[str, Any]]]:
    """Scan one `src/*.cpp` file for naked blocks liftable by the v3 CFG lifter."""
    from tools.h18_autolift_trivial import find_naked_blocks

    md.detail = True
    text = path.read_text(encoding="utf-8", errors="ignore")
    blocks = find_naked_blocks(text)
    matched: list[dict[str, Any]] = []
    for b in blocks:
        res, _reason = lift_function_cfg(
            b["addr"],
            b["size"],
            image,
            md,
            func_names,
            max_size=max_size,
            fn_name_override=b["name"],
            emit_marker=False,
        )
        if res is not None:
            matched.append({**b, "pattern": "cfg_v3", "c_code": res["c_code"].rstrip("\n"), "extern_decls": res["extern_decls"]})
    return len(blocks), matched


def scan_all(
    image: bytes,
    func_names: dict[int, str],
    func_sizes: dict[int, int],
    *,
    max_size: int = 65536,
) -> dict[str, Any]:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    seen: set[int] = set()
    total_naked = 0
    lifted = 0
    lifted_bytes = 0
    total_bytes = 0
    skip_reasons: Counter[str] = Counter()
    top_files: list[dict[str, Any]] = []

    for sf in sorted((ROOT / "src").rglob("*.cpp")):
        txt = sf.read_text(encoding="utf-8")
        if "naked" not in txt:
            continue
        matches = list(_DECOMP_RE.finditer(txt))
        f_tot = 0
        f_ok = 0
        for idx, m in enumerate(matches):
            addr = int(m.group(1), 16)
            if addr in seen:
                continue
            start = m.end()
            end = matches[idx + 1].start() if idx + 1 < len(matches) else len(txt)
            if not re.search(r"\b__attribute__\s*\(\(\s*naked\s*\)\)", txt[start : min(end, start + 260)]):
                continue
            seen.add(addr)
            sz = func_sizes.get(addr, int(m.group(2)))
            total_naked += 1
            total_bytes += sz
            f_tot += 1
            res, reason = lift_function_cfg(addr, sz, image, md, func_names, max_size=max_size)
            if res is not None:
                lifted += 1
                lifted_bytes += sz
                f_ok += 1
            else:
                skip_reasons[reason.split(":", 1)[0] + (":" + reason.split(":", 1)[1] if reason.startswith(("unsupported_mnem", "unsupported_sys")) else "")] += 1
        if f_ok > 0:
            top_files.append({"file": str(sf.relative_to(ROOT)).replace("\\", "/"), "liftable": f_ok, "total_naked": f_tot})

    top_files.sort(key=lambda x: (-x["liftable"], x["file"]))
    return {
        "total_naked": total_naked,
        "total_naked_bytes": total_bytes,
        "liftable_v3": lifted,
        "liftable_v3_bytes": lifted_bytes,
        "liftable_pct_count": round(100.0 * lifted / max(1, total_naked), 2),
        "liftable_pct_bytes": round(100.0 * lifted_bytes / max(1, total_bytes), 2),
        "max_size": max_size,
        "top_skip_reasons": [{"reason": k, "count": v} for k, v in skip_reasons.most_common(25)],
        "top_files": top_files[:60],
    }


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--scan-all", action="store_true")
    parser.add_argument("--max-size", type=int, default=65536)
    parser.add_argument("--output", type=Path, default=None)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    args = parser.parse_args()

    image = load_pinned_image(args.image)
    func_names, func_sizes = load_function_names()
    if args.scan_all:
        report = scan_all(image, func_names, func_sizes, max_size=args.max_size)
        text = json.dumps(report, indent=2) + "\n"
        if args.output:
            args.output.parent.mkdir(parents=True, exist_ok=True)
            args.output.write_text(text, encoding="utf-8")
        print(
            json.dumps(
                {
                    "total_naked": report["total_naked"],
                    "liftable_v3": report["liftable_v3"],
                    "liftable_pct_count": report["liftable_pct_count"],
                    "liftable_v3_bytes": report["liftable_v3_bytes"],
                    "liftable_pct_bytes": report["liftable_pct_bytes"],
                    "top_skip_reasons": report["top_skip_reasons"][:10],
                },
                indent=2,
            )
        )
        return 0
    parser.error("pass --scan-all")
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
