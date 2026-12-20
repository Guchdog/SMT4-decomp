#!/usr/bin/env python3
"""Deterministic Python + Capstone auto-lifter for trivial <= 128 B ARM naked functions.

Scans `src/**/*.cpp` for `__attribute__((naked))` functions preceded by a
`// DECOMP_FUNC(0xADDR, SIZE)` marker, disassembles the pinned `extracted/exefs/code.bin`
ARM instructions, and deterministically lifts recognized leaf/tail/wrapper patterns
into readable, standalone `extern "C"` C++.

Safe by default:
- `--scan-all` is strictly read-only.
- `--src <file>` defaults to `--dry-run`; in-place edits require `--apply`.
"""
from __future__ import annotations

import argparse
from collections import Counter, defaultdict
import csv
import hashlib
import json
from pathlib import Path
import re
import struct
import sys
from typing import Any

from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs

ROOT = Path(__file__).resolve().parents[1]
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_FUNCTIONS_CSV = ROOT / "config/functions.csv"
CODE_BASE = 0x00100000
PINNED_CODE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

_DECOMP_RE = re.compile(r"//\s*DECOMP_FUNC\((0x[0-9a-fA-F]+),\s*(\d+)\)")
_NAKED_SIG_RE = re.compile(
    r'^(?:extern\s+"C"\s+)?__attribute__\(\(naked\)\)\s+([^{;]+?)\s+(\w+)\s*\(([^)]*)\)\s*\{',
    re.MULTILINE,
)

# Regex helpers for Capstone ARM operand strings.
_MEM_IMM_RE = re.compile(r"^(r\d+|sp|lr),\s*\[(r\d+|sp|pc)(?:,\s*#(-?0x[0-9a-fA-F]+|-?\d+))?\]$")
_POOL_RE = re.compile(r"^(r\d+|s\d+),\s*\[pc,\s*#(-?0x[0-9a-fA-F]+|-?\d+)\]$")
_REG_IMM_RE = re.compile(r"^(r\d+),\s*#(-?0x[0-9a-fA-F]+|-?\d+)$")
_REG_REG_IMM_RE = re.compile(r"^(r\d+),\s*(r\d+),\s*#(-?0x[0-9a-fA-F]+|-?\d+)$")
_REG_REG_RE = re.compile(r"^(r\d+),\s*(r\d+)$")
_TARGET_RE = re.compile(r"^#(0x[0-9a-fA-F]+|-?\d+)$")

_LOAD_TYPES: dict[str, tuple[str, str]] = {
    "ldr": ("u32", "u32"),
    "ldrb": ("u8", "u32"),
    "ldrh": ("u16", "u32"),
    "ldrsb": ("s8", "s32"),
    "ldrsh": ("s16", "s32"),
}
_STORE_TYPES: dict[str, str] = {
    "str": "u32",
    "strb": "u8",
    "strh": "u16",
}
_CMP_OPS: dict[str, tuple[str, str]] = {
    "eq": ("==", "ne"),
    "ne": ("!=", "eq"),
    "lt": ("<", "ge"),
    "le": ("<=", "gt"),
    "gt": (">", "le"),
    "ge": (">=", "lt"),
    "lo": ("<", "hs"),
    "ls": ("<=", "hi"),
    "hi": (">", "ls"),
    "hs": (">=", "lo"),
    "cs": (">=", "cc"),
    "cc": ("<", "cs"),
}
_SIGNED_CMPS = {"lt", "le", "gt", "ge"}


def _parse_int(tok: str) -> int:
    return int(tok, 0)


def _sha256_file(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def load_function_names(csv_path: Path) -> dict[int, str]:
    names: dict[int, str] = {}
    if not csv_path.exists():
        return names
    with csv_path.open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh):
            try:
                names[int(r["address"], 16)] = r["name"]
            except (KeyError, ValueError):
                continue
    return names


def _resolve_pool_u32(image: bytes, insn_addr: int, imm: int) -> int | None:
    target = (insn_addr + 8 + imm) & ~3
    off = target - CODE_BASE
    if 0 <= off and off + 4 <= len(image):
        return struct.unpack_from("<I", image, off)[0]
    return None


def _fmt_hex(val: int) -> str:
    return f"0x{val & 0xFFFFFFFF:x}u"


def _fmt_off(off: int) -> str:
    if off == 0:
        return ""
    if off > 0:
        return f" + 0x{off:x}u"
    return f" - 0x{-off:x}u"


def _load_expr(mnem: str, ptr_expr: str, off: int) -> str:
    ctype, _ret = _LOAD_TYPES[mnem]
    return f"*reinterpret_cast<const {ctype}*>({ptr_expr}{_fmt_off(off)})"


def _store_stmt(mnem: str, ptr_expr: str, off: int, val_expr: str) -> str:
    ctype = _STORE_TYPES[mnem]
    return f"*reinterpret_cast<{ctype}*>({ptr_expr}{_fmt_off(off)}) = static_cast<{ctype}>({val_expr});"


def _is_bx_lr(insn: Any) -> bool:
    return insn.mnemonic == "bx" and insn.op_str.strip() == "lr"


def _is_mov_imm(insn: Any) -> tuple[str, int] | None:
    if insn.mnemonic not in ("mov", "mvn", "movw"):
        return None
    m = _REG_IMM_RE.match(insn.op_str.strip())
    if not m:
        return None
    val = _parse_int(m.group(2))
    if insn.mnemonic == "mvn":
        val = (~val) & 0xFFFFFFFF
    else:
        val &= 0xFFFFFFFF
    return m.group(1), val


def _is_pool_load(insn: Any, image: bytes) -> tuple[str, int] | None:
    if insn.mnemonic != "ldr":
        return None
    m = _POOL_RE.match(insn.op_str.strip())
    if not m:
        return None
    reg = m.group(1)
    if not reg.startswith("r"):
        return None
    val = _resolve_pool_u32(image, insn.address, _parse_int(m.group(2)))
    if val is None:
        return None
    return reg, val


def _is_vfp_pool_load(insn: Any, image: bytes) -> tuple[str, int] | None:
    if insn.mnemonic != "vldr":
        return None
    m = _POOL_RE.match(insn.op_str.strip())
    if not m or not m.group(1).startswith("s"):
        return None
    val = _resolve_pool_u32(image, insn.address, _parse_int(m.group(2)))
    if val is None:
        return None
    return m.group(1), val


def _is_load_imm(insn: Any) -> tuple[str, str, str, int] | None:
    if insn.mnemonic not in _LOAD_TYPES:
        return None
    m = _MEM_IMM_RE.match(insn.op_str.strip())
    if not m or m.group(2) == "pc":
        return None
    off = _parse_int(m.group(3)) if m.group(3) else 0
    return insn.mnemonic, m.group(1), m.group(2), off


def _is_store_imm(insn: Any) -> tuple[str, str, str, int] | None:
    if insn.mnemonic not in _STORE_TYPES:
        return None
    m = _MEM_IMM_RE.match(insn.op_str.strip())
    if not m or m.group(2) == "pc":
        return None
    off = _parse_int(m.group(3)) if m.group(3) else 0
    return insn.mnemonic, m.group(1), m.group(2), off


def _target_sym(target_addr: int, func_names: dict[int, str]) -> str:
    raw = func_names.get(target_addr)
    if raw and re.match(r"^[A-Za-z_][A-Za-z0-9_]*$", raw):
        return raw
    return f"func_{target_addr:08x}"


def _wrap_c(func_name: str, ret_type: str, params: str, body: str) -> str:
    if "\n" in body:
        indented = "\n".join(f"    {line}" if line else "" for line in body.splitlines())
        return f'extern "C" {ret_type} {func_name}({params}) {{\n{indented}\n}}'
    return f'extern "C" {ret_type} {func_name}({params}) {{\n    {body}\n}}'


def disassemble_span(
    md: Cs,
    image: bytes,
    addr: int,
    size: int,
    max_insns: int = 32,
) -> list[Any]:
    off = addr - CODE_BASE
    if off < 0 or off + size > len(image) or size <= 0 or size > 128:
        return []
    raw = image[off : off + size]
    insns: list[Any] = []
    for insn in md.disasm(raw, addr):
        insns.append(insn)
        if len(insns) >= max_insns:
            break
    return insns


def _trim_after_return(insns: list[Any]) -> list[Any]:
    """Slice instruction stream at first unconditional bx lr, b, or pop {..., pc}."""
    out: list[Any] = []
    for insn in insns:
        out.append(insn)
        if _is_bx_lr(insn) or insn.mnemonic == "b":
            return out
        if insn.mnemonic == "pop" and "pc" in insn.op_str:
            return out
    return out


def _eval_shift(reg_expr: str, shift_op: str, shift_val: str) -> str | None:
    if shift_op == "lsl":
        return f"({reg_expr} << {shift_val})"
    if shift_op == "lsr":
        return f"({reg_expr} >> {shift_val})"
    if shift_op == "asr":
        return f"(static_cast<u32>(static_cast<s32>({reg_expr}) >> {shift_val}))"
    if shift_op == "ror":
        return f"(({reg_expr} >> {shift_val}) | ({reg_expr} << (32u - {shift_val})))"
    return None


def _parse_operand_expr(op_str: str, env: dict[str, str]) -> str | None:
    """Parse an ARM ALU RHS operand (imm, reg, or reg with imm shift)."""
    s = op_str.strip()
    if s.startswith("#"):
        return _fmt_hex(_parse_int(s[1:]))
    if s in env:
        return env[s]
    parts = [p.strip() for p in s.split(",")]
    if len(parts) == 2 and parts[0] in env:
        m = re.match(r"^(lsl|lsr|asr|ror)\s+#(0x[0-9a-fA-F]+|\d+)$", parts[1])
        if m:
            return _eval_shift(env[parts[0]], m.group(1), _fmt_hex(_parse_int(m.group(2))))
    return None


def _parse_addr_expr(addr_op: str, insn_addr: int, env: dict[str, str]) -> str | None:
    """Parse `[base]`, `[base, #imm]`, `[base, reg]`, `[base, reg, lsl #s]`."""
    s = addr_op.strip()
    if not (s.startswith("[") and s.endswith("]")):
        return None
    inner = s[1:-1].strip()
    parts = [p.strip() for p in inner.split(",")]
    base = parts[0]
    if base == "pc":
        if len(parts) == 2 and parts[1].startswith("#"):
            return _fmt_hex((insn_addr + 8 + _parse_int(parts[1][1:])) & ~3)
        return None
    if base not in env:
        return None
    if len(parts) == 1:
        return env[base]
    if len(parts) == 2:
        p1 = parts[1]
        if p1.startswith("#"):
            imm = _parse_int(p1[1:])
            return f"({env[base]}{_fmt_off(imm)})" if imm != 0 else env[base]
        neg = p1.startswith("-")
        reg = p1[1:].strip() if neg else p1
        if reg in env:
            op = "-" if neg else "+"
            return f"({env[base]} {op} {env[reg]})"
        return None
    if len(parts) == 3:
        neg = parts[1].startswith("-")
        reg = parts[1][1:].strip() if neg else parts[1]
        if reg not in env:
            return None
        m = re.match(r"^(lsl|lsr|asr|ror)\s+#(0x[0-9a-fA-F]+|\d+)$", parts[2])
        if not m:
            return None
        shifted = _eval_shift(env[reg], m.group(1), _fmt_hex(_parse_int(m.group(2))))
        if shifted is None:
            return None
        op = "-" if neg else "+"
        return f"({env[base]} {op} {shifted})"
    return None


_NEG_COND: dict[str, str] = {
    "eq": "ne", "ne": "eq",
    "lt": "ge", "ge": "lt",
    "le": "gt", "gt": "le",
    "lo": "hs", "hs": "lo",
    "cc": "cs", "cs": "cc",
    "ls": "hi", "hi": "ls",
}


def _cond_expr(cc: str, last_cmp: tuple[str, str] | None) -> str | None:
    if last_cmp is None or cc not in _CMP_OPS:
        return None
    lhs, rhs = last_cmp
    op = _CMP_OPS[cc][0]
    if cc in _SIGNED_CMPS:
        return f"(static_cast<s32>({lhs}) {op} static_cast<s32>({rhs}))"
    return f"({lhs} {op} {rhs})"


def _split_cond_suffix(mnem: str, bases: tuple[str, ...]) -> tuple[str, str] | None:
    """Split e.g. `moveq` -> (`mov`, `eq`), or `mov` -> (`mov`, ``)."""
    if mnem in bases:
        return mnem, ""
    for cc in _CMP_OPS:
        if mnem.endswith(cc):
            stem = mnem[: -len(cc)]
            if stem in bases:
                return stem, cc
    return None


def _lift_symbolic_straight_line(
    insns: list[Any],
    image: bytes,
    func_name: str,
    func_names: dict[int, str],
) -> tuple[str, str, list[str]] | None:
    """Generalized straight-line / single-guard / forward-branch symbolic ARM-to-C lifter.

    Supports:
    - ALU/shift/mul/extend/pool loads/indexed loads/stores (`r0..r12`)
    - `cmp`/`tst` + conditional instructions (`mov<cc>`, `add<cc>`, `ldr*<cc>`, `str*<cc>`, `bx<cc> lr`)
    - Simple forward conditional branches (`b<cc> #target`) skipping a straight-line block
      or jumping to an early-return block (`bx lr` / `pop {..., pc}`)
    - Simple stack-frame locals (`sub sp, sp, #imm` / `add sp, sp, #imm`)
    - Simple VFP float loads/stores/moves/arith (`vldr`, `vstr`, `vmov`, `vadd/vsub/vmul/vdiv.f32`)
    - `push/pop`, 1+ `bl` wrappers, direct tail `b` wrappers
    Cleanly rejects `mrc`/`mcr`/`svc`/indirect `blx`/backward loops/unrecognized insns.
    """
    if not insns or len(insns) > 36:
        return None
    addr_to_idx = {ins.address: idx for idx, ins in enumerate(insns)}
    env: dict[str, str] = {"r0": "a0", "r1": "a1", "r2": "a2", "r3": "a3"}
    fenv: dict[str, str] = {}
    stmts: list[str] = []
    decls: list[str] = []
    tmp_idx = 0
    ftmp_idx = 0
    last_cmp: tuple[str, str] | None = None
    sp_frame_size = 0
    sp_declared = False
    used_cond_branch = False
    used_null_guard = False
    used_cond_insn = False
    call_count = 0
    mem_read_count = 0
    mem_write_count = 0
    tail_call = False
    has_vfp = False

    def next_tmp() -> str:
        nonlocal tmp_idx
        t = f"t{tmp_idx}"
        tmp_idx += 1
        return t

    def next_ftmp() -> str:
        nonlocal ftmp_idx
        t = f"f{ftmp_idx}"
        ftmp_idx += 1
        return t

    def is_pure_atom(expr: str) -> bool:
        return bool(re.match(r"^(?:a[0-3]|t\d+|0x[0-9a-fA-F]+u)$", expr))

    def emit(line: str, indent: str = "") -> None:
        stmts.append(f"{indent}{line}")

    def bind(
        reg: str,
        expr: str,
        *,
        force_tmp: bool = False,
        cc: str = "",
        indent: str = "",
        cur_env: dict[str, str] | None = None,
    ) -> bool:
        nonlocal used_cond_insn
        target_env = env if cur_env is None else cur_env
        if cc:
            ce = _cond_expr(cc, last_cmp)
            if ce is None or reg not in target_env:
                return False
            used_cond_insn = True
            t = next_tmp()
            emit(f"u32 {t} = {ce} ? ({expr}) : ({target_env[reg]});", indent)
            target_env[reg] = t
            return True
        if force_tmp or not is_pure_atom(expr):
            t = next_tmp()
            emit(f"u32 {t} = {expr};", indent)
            target_env[reg] = t
        else:
            target_env[reg] = expr
        return True

    def ensure_sp(size: int) -> None:
        nonlocal sp_declared, sp_frame_size
        if not sp_declared:
            sp_frame_size = size
            sp_declared = True
            env["sp"] = "sp_base"

    def step_range(start_i: int, end_i: int, indent: str, allow_branch: bool) -> bool:
        nonlocal last_cmp, used_cond_branch, used_null_guard, used_cond_insn
        nonlocal call_count, mem_read_count, mem_write_count, tail_call, has_vfp

        i = start_i
        while i < end_i:
            insn = insns[i]
            mnem = insn.mnemonic
            op = insn.op_str.strip()

            # Reject IPC / system / indirect / undefined
            if mnem in ("svc", "mrc", "mcr", "cpsid", "cpsie", "blx", "swi", "bkpt", "udf"):
                return False

            # NOP
            if mnem == "nop" or (mnem == "mov" and op == "r0, r0"):
                i += 1
                continue

            # Stack frame alloc/free: sub sp, sp, #imm / add sp, sp, #imm
            if mnem == "sub" and op.startswith("sp, sp, #"):
                sz = _parse_int(op.split("#", 1)[1])
                if 0 < sz <= 256 and not sp_declared:
                    ensure_sp(sz)
                    i += 1
                    continue
                return False
            if mnem == "add" and op.startswith("sp, sp, #"):
                sz = _parse_int(op.split("#", 1)[1])
                if sp_declared and sz == sp_frame_size:
                    i += 1
                    continue
                return False

            # CMP / TST (updates flags)
            if mnem in ("cmp", "tst"):
                comma = op.find(",")
                if comma < 0:
                    return False
                lhs_s = op[:comma].strip()
                rhs = _parse_operand_expr(op[comma + 1 :], env)
                if lhs_s not in env or rhs is None:
                    return False
                if mnem == "cmp":
                    last_cmp = (env[lhs_s], rhs)
                else:
                    last_cmp = (f"({env[lhs_s]} & {rhs})", "0u")
                i += 1
                continue

            # Conditional return `bx<cc> lr`
            sbx = _split_cond_suffix(mnem, ("bx",))
            if sbx and op == "lr":
                _, cc = sbx
                if cc == "":
                    emit(f"return {env.get('r0', 'a0')};", indent)
                    return True
                ce = _cond_expr(cc, last_cmp)
                if ce is None:
                    return False
                if i == 1 and cc == "eq" and last_cmp == ("a0", "0x0u"):
                    used_null_guard = True
                used_cond_branch = True
                emit(f"if {ce} return {env.get('r0', 'a0')};", indent)
                i += 1
                continue

            # Forward conditional branch `b<cc> #target`
            if mnem.startswith("b") and len(mnem) == 3 and mnem[1:] in _CMP_OPS:
                if not allow_branch:
                    return False
                cc = mnem[1:]
                ce = _cond_expr(cc, last_cmp)
                mt = _TARGET_RE.match(op)
                if ce is None or not mt:
                    return False
                tgt = _parse_int(mt.group(1))
                # Forward only (no loops!)
                if tgt <= insn.address or tgt not in addr_to_idx:
                    return False
                tgt_idx = addr_to_idx[tgt]
                if tgt_idx > end_i or tgt_idx <= i:
                    return False
                # Case A: target is a simple single-instruction return (`bx lr` or `pop {..., pc}`)
                tgt_ins = insns[tgt_idx]
                if _is_bx_lr(tgt_ins) or (tgt_ins.mnemonic == "pop" and "pc" in tgt_ins.op_str):
                    used_cond_branch = True
                    emit(f"if {ce} return {env.get('r0', 'a0')};", indent)
                    i += 1
                    continue
                # Case B: skip straight-line block [i+1 .. tgt_idx) when `not cond`
                neg_ce = _cond_expr(_NEG_COND[cc], last_cmp)
                if neg_ce is None:
                    return False
                used_cond_branch = True
                saved_env = dict(env)
                saved_fenv = dict(fenv)
                emit(f"if {neg_ce} {{", indent)
                # Mutate in nested block conservatively: only allow side-effects & returns
                ok = step_range(i + 1, tgt_idx, indent + "    ", False)
                if not ok:
                    return False
                emit("}", indent)
                env.clear()
                env.update(saved_env)
                fenv.clear()
                fenv.update(saved_fenv)
                i = tgt_idx
                continue

            # POP / PUSH
            if mnem == "pop":
                if not (op.startswith("{") and op.endswith("}")):
                    return False
                if "pc" in op:
                    emit(f"return {env.get('r0', 'a0')};", indent)
                    return True
                i += 1
                continue
            if mnem == "push":
                if not (op.startswith("{") and op.endswith("}")):
                    return False
                i += 1
                continue

            # Tail call `b #target`
            if mnem == "b":
                mt = _TARGET_RE.match(op)
                if not mt:
                    return False
                tgt = _parse_int(mt.group(1))
                sym = _target_sym(tgt, func_names)
                if sym == func_name:
                    return False
                decl = f'extern "C" u32 {sym}(u32 a0, u32 a1, u32 a2, u32 a3); // 0x{tgt:08x}'
                if decl not in decls:
                    decls.append(decl)
                emit(f"return {sym}({env.get('r0', '0u')}, {env.get('r1', '0u')}, {env.get('r2', '0u')}, {env.get('r3', '0u')});", indent)
                call_count += 1
                tail_call = True
                return True

            # Direct call `bl #target`
            if mnem == "bl":
                mt = _TARGET_RE.match(op)
                if not mt:
                    return False
                tgt = _parse_int(mt.group(1))
                sym = _target_sym(tgt, func_names)
                if sym == func_name:
                    return False
                decl = f'extern "C" u32 {sym}(u32 a0, u32 a1, u32 a2, u32 a3); // 0x{tgt:08x}'
                if decl not in decls:
                    decls.append(decl)
                t = next_tmp()
                emit(f"u32 {t} = {sym}({env.get('r0', '0u')}, {env.get('r1', '0u')}, {env.get('r2', '0u')}, {env.get('r3', '0u')});", indent)
                env["r0"] = t
                for clob in ("r1", "r2", "r3", "r12"):
                    env.pop(clob, None)
                call_count += 1
                i += 1
                continue

            # VFP instructions: vldr, vstr, vmov, vadd/vsub/vmul/vdiv.f32
            if mnem == "vldr":
                comma = op.find(",")
                if comma < 0:
                    return False
                dst, addr_op = op[:comma].strip(), op[comma + 1 :].strip()
                if not dst.startswith("s"):
                    return False
                vpl = _is_vfp_pool_load(insn, image)
                if vpl is not None:
                    has_vfp = True
                    t_bits = next_tmp()
                    ft = next_ftmp()
                    emit(f"u32 {t_bits} = {_fmt_hex(vpl[1])}; f32 {ft}; __builtin_memcpy(&{ft}, &{t_bits}, 4);", indent)
                    fenv[dst] = ft
                    i += 1
                    continue
                addr_expr = _parse_addr_expr(addr_op, insn.address, env)
                if addr_expr is None:
                    return False
                has_vfp = True
                ft = next_ftmp()
                emit(f"f32 {ft} = *reinterpret_cast<const f32*>({addr_expr});", indent)
                fenv[dst] = ft
                mem_read_count += 1
                i += 1
                continue
            if mnem == "vstr":
                comma = op.find(",")
                if comma < 0:
                    return False
                src, addr_op = op[:comma].strip(), op[comma + 1 :].strip()
                if src not in fenv:
                    return False
                addr_expr = _parse_addr_expr(addr_op, insn.address, env)
                if addr_expr is None:
                    return False
                has_vfp = True
                emit(f"*reinterpret_cast<f32*>({addr_expr}) = {fenv[src]};", indent)
                mem_write_count += 1
                i += 1
                continue
            if mnem == "vmov":
                parts = [p.strip() for p in op.split(",")]
                if len(parts) == 2:
                    dst, src = parts
                    if dst.startswith("s") and src in fenv:
                        has_vfp = True
                        fenv[dst] = fenv[src]
                        i += 1
                        continue
                    if dst.startswith("s") and src in env:
                        has_vfp = True
                        ft = next_ftmp()
                        emit(f"f32 {ft}; __builtin_memcpy(&{ft}, &{env[src]}, 4);", indent)
                        fenv[dst] = ft
                        i += 1
                        continue
                    if dst.startswith("r") and src in fenv:
                        has_vfp = True
                        t = next_tmp()
                        emit(f"u32 {t}; __builtin_memcpy(&{t}, &{fenv[src]}, 4);", indent)
                        env[dst] = t
                        i += 1
                        continue
                return False
            if mnem in ("vadd.f32", "vsub.f32", "vmul.f32", "vdiv.f32"):
                parts = [p.strip() for p in op.split(",")]
                if len(parts) == 3 and parts[1] in fenv and parts[2] in fenv:
                    has_vfp = True
                    fop = {"vadd.f32": "+", "vsub.f32": "-", "vmul.f32": "*", "vdiv.f32": "/"}[mnem]
                    ft = next_ftmp()
                    emit(f"f32 {ft} = ({fenv[parts[1]]} {fop} {fenv[parts[2]]});", indent)
                    fenv[parts[0]] = ft
                    i += 1
                    continue
                return False

            # Literal pool load: ldr<cc> rD, [pc, #imm]
            sld = _split_cond_suffix(mnem, tuple(_LOAD_TYPES.keys()))
            if sld:
                stem, cc = sld
                if stem == "ldr" and cc == "":
                    pl = _is_pool_load(insn, image)
                    if pl is not None:
                        if not bind(pl[0], _fmt_hex(pl[1]), indent=indent):
                            return False
                        i += 1
                        continue
                comma = op.find(",")
                if comma < 0:
                    return False
                dst, addr_op = op[:comma].strip(), op[comma + 1 :].strip()
                if not dst.startswith("r") or "!" in addr_op or "]," in addr_op:
                    return False
                addr_expr = _parse_addr_expr(addr_op, insn.address, env)
                if addr_expr is None:
                    return False
                ctype, _ = _LOAD_TYPES[stem]
                if not bind(dst, f"static_cast<u32>(*reinterpret_cast<const {ctype}*>({addr_expr}))", force_tmp=True, cc=cc, indent=indent):
                    return False
                mem_read_count += 1
                i += 1
                continue

            # Memory stores: str/strb/strh (+ conditional)
            sst = _split_cond_suffix(mnem, tuple(_STORE_TYPES.keys()))
            if sst:
                stem, cc = sst
                comma = op.find(",")
                if comma < 0:
                    return False
                src, addr_op = op[:comma].strip(), op[comma + 1 :].strip()
                if src not in env or "!" in addr_op or "]," in addr_op:
                    return False
                addr_expr = _parse_addr_expr(addr_op, insn.address, env)
                if addr_expr is None:
                    return False
                ctype = _STORE_TYPES[stem]
                stmt = f"*reinterpret_cast<{ctype}*>({addr_expr}) = static_cast<{ctype}>({env[src]});"
                if cc:
                    ce = _cond_expr(cc, last_cmp)
                    if ce is None:
                        return False
                    used_cond_insn = True
                    emit(f"if {ce} {{ {stmt} }}", indent)
                else:
                    emit(stmt, indent)
                mem_write_count += 1
                i += 1
                continue

            # MOV / MVN (+ conditional)
            smv = _split_cond_suffix(mnem, ("mov", "mvn"))
            if smv:
                stem, cc = smv
                comma = op.find(",")
                if comma < 0:
                    return False
                dst = op[:comma].strip()
                rhs = _parse_operand_expr(op[comma + 1 :], env)
                if not dst.startswith("r") or rhs is None:
                    return False
                expr = rhs if stem == "mov" else f"(~({rhs}))"
                if not bind(dst, expr, cc=cc, indent=indent):
                    return False
                i += 1
                continue

            if mnem == "movw":
                mv = _is_mov_imm(insn)
                if not mv:
                    return False
                if not bind(mv[0], _fmt_hex(mv[1]), indent=indent):
                    return False
                i += 1
                continue
            if mnem == "movt":
                m = _REG_IMM_RE.match(op)
                if not m or m.group(1) not in env:
                    return False
                hi = (_parse_int(m.group(2)) & 0xFFFF) << 16
                if not bind(m.group(1), f"(({env[m.group(1)]} & 0xFFFFu) | {_fmt_hex(hi)})", indent=indent):
                    return False
                i += 1
                continue

            # Unary extend ops
            if mnem in ("uxtb", "uxth", "sxtb", "sxth"):
                mr = _REG_REG_RE.match(op)
                if not mr or mr.group(2) not in env:
                    return False
                cast_map = {"uxtb": "u8", "uxth": "u16", "sxtb": "s8", "sxth": "s16"}
                if not bind(mr.group(1), f"static_cast<u32>(static_cast<{cast_map[mnem]}>({env[mr.group(2)]}))", indent=indent):
                    return False
                i += 1
                continue

            # Binary ALU ops (+ conditional)
            salu = _split_cond_suffix(mnem, ("add", "sub", "rsb", "and", "orr", "eor", "bic", "lsl", "lsr", "asr"))
            if salu:
                stem, cc = salu
                parts = [p.strip() for p in op.split(",", 2)]
                if len(parts) == 2:
                    dst, src1, rhs_s = parts[0], parts[0], parts[1]
                elif len(parts) == 3:
                    dst, src1, rhs_s = parts[0], parts[1], parts[2]
                else:
                    return False
                if not dst.startswith("r"):
                    return False
                if src1 == "pc" and rhs_s.startswith("#"):
                    if not bind(dst, _fmt_hex((insn.address + 8 + _parse_int(rhs_s[1:])) & 0xFFFFFFFF), cc=cc, indent=indent):
                        return False
                    i += 1
                    continue
                if src1 not in env:
                    return False
                rhs = _parse_operand_expr(rhs_s, env)
                if rhs is None:
                    return False
                if stem == "rsb":
                    expr = f"({rhs} - {env[src1]})"
                elif stem == "bic":
                    expr = f"({env[src1]} & ~({rhs}))"
                elif stem == "asr":
                    expr = f"static_cast<u32>(static_cast<s32>({env[src1]}) >> ({rhs}))"
                else:
                    op_map = {"add": "+", "sub": "-", "and": "&", "orr": "|", "eor": "^", "lsl": "<<", "lsr": ">>"}
                    expr = f"({env[src1]} {op_map[stem]} {rhs})"
                if not bind(dst, expr, cc=cc, indent=indent):
                    return False
                i += 1
                continue

            # Integer mul
            if mnem == "mul":
                parts = [p.strip() for p in op.split(",")]
                if len(parts) == 3 and parts[1] in env and parts[2] in env:
                    if not bind(parts[0], f"({env[parts[1]]} * {env[parts[2]]})", indent=indent):
                        return False
                    i += 1
                    continue
                return False

            return None
        return True

    ok = step_range(0, len(insns), "", True)
    if not ok:
        return None
    if not stmts or not any(s.lstrip().startswith("return ") for s in stmts):
        return None

    if sp_declared:
        stmts.insert(0, f"u8 sp_buf[{sp_frame_size}] = {{}};")
        stmts.insert(1, "u32 sp_base = static_cast<u32>(reinterpret_cast<std::uintptr_t>(sp_buf));")

    # Classify pattern family honestly
    if has_vfp:
        pat = "sym_vfp"
    elif sp_declared:
        pat = "sym_stack_frame"
    elif used_null_guard:
        pat = "sym_null_guard"
    elif used_cond_branch:
        pat = "sym_cond_branch"
    elif used_cond_insn:
        pat = "sym_cond_insn"
    elif call_count >= 2:
        pat = "sym_multi_call_wrap"
    elif tail_call:
        pat = "sym_tail_wrap"
    elif call_count == 1:
        pat = "sym_1call_wrap"
    elif mem_read_count and mem_write_count:
        pat = "sym_rmw_leaf"
    elif mem_write_count:
        pat = "sym_store_leaf"
    elif mem_read_count:
        pat = "sym_load_leaf"
    else:
        pat = "sym_alu_leaf"

    code = _wrap_c(func_name, "u32", "u32 a0, u32 a1, u32 a2, u32 a3", "\n".join(stmts))
    return (pat, code, decls)


def lift_function(
    md: Cs,
    image: bytes,
    addr: int,
    size: int,
    func_name: str,
    func_names: dict[int, str],
) -> tuple[str, str, list[str]] | None:
    """Attempt deterministic lifting of an ARM function at (addr, size).

    Returns (pattern_name, c_code, extern_decls) or None if unrecognized.
    """
    full = disassemble_span(md, image, addr, size)
    if not full:
        return None
    insns = _trim_after_return(full)
    n = len(insns)
    last = insns[-1]

    # 1. Pure NOP: bx lr or mov r0, r0; ...
    if n == 1 and _is_bx_lr(last):
        return ("nop_bx_lr", _wrap_c(func_name, "void", "", ""), [])

    # 2. Direct tail-branch wrapper: b #target
    if n == 1 and last.mnemonic == "b":
        mt = _TARGET_RE.match(last.op_str.strip())
        if mt:
            tgt = _parse_int(mt.group(1))
            sym = _target_sym(tgt, func_names)
            if sym == func_name:
                return None
            decl = f'extern "C" u32 {sym}(u32 a0, u32 a1, u32 a2, u32 a3); // 0x{tgt:08x}'
            body = f"return {sym}(a0, a1, a2, a3);"
            return ("tail_call_direct", _wrap_c(func_name, "u32", "u32 a0, u32 a1, u32 a2, u32 a3", body), [decl])

    # 3. 2-instruction patterns ending in bx lr
    if n == 2 and _is_bx_lr(last):
        i0 = insns[0]
        # Constant return: mov/mvn/movw r0, #imm; bx lr
        mv = _is_mov_imm(i0)
        if mv and mv[0] == "r0":
            return ("const_ret_imm", _wrap_c(func_name, "u32", "", f"return {_fmt_hex(mv[1])};"), [])
        # Identity register return: mov r0, r1/r2/r3; bx lr
        if i0.mnemonic == "mov":
            mr = _REG_REG_RE.match(i0.op_str.strip())
            if mr and mr.group(1) == "r0" and mr.group(2) in ("r1", "r2", "r3"):
                src = mr.group(2)
                params = ", ".join(f"u32 r{k}" for k in range(int(src[1]) + 1))
                return ("identity_arg", _wrap_c(func_name, "u32", params, f"return {src};"), [])
        # Literal pool constant/pointer return: ldr r0, [pc, #pool]; bx lr
        pl = _is_pool_load(i0, image)
        if pl and pl[0] == "r0":
            return ("global_get_ptr", _wrap_c(func_name, "u32", "", f"return {_fmt_hex(pl[1])};"), [])
        # VFP float literal pool return: vldr s0, [pc, #pool]; bx lr
        vpl = _is_vfp_pool_load(i0, image)
        if vpl and vpl[0] == "s0":
            fval = struct.unpack("<f", struct.pack("<I", vpl[1]))[0]
            body = f"u32 bits = {_fmt_hex(vpl[1])}; f32 out; __builtin_memcpy(&out, &bits, 4); return out; // ~{fval:g}"
            return ("vfp_const_f32", _wrap_c(func_name, "f32", "", body), [])
        # Struct/pointer getter: ldr{,b,h,sb,sh} r0, [r0, #off]; bx lr
        ld = _is_load_imm(i0)
        if ld and ld[1] == "r0" and ld[2] == "r0":
            mnem, _, _, off = ld
            _, ret_t = _LOAD_TYPES[mnem]
            return ("struct_get", _wrap_c(func_name, ret_t, "u32 base", f"return {_load_expr(mnem, 'base', off)};"), [])
        # Struct/pointer setter: str{,b,h} r1, [r0, #off]; bx lr
        st = _is_store_imm(i0)
        if st and st[2] == "r0" and st[1] == "r1":
            mnem, _, _, off = st
            return ("struct_set_reg", _wrap_c(func_name, "void", "u32 base, u32 val", _store_stmt(mnem, "base", off, "val")), [])
        # Pointer/integer add/sub: add/sub r0, r0, #imm; bx lr
        if i0.mnemonic in ("add", "sub"):
            ma = _REG_REG_IMM_RE.match(i0.op_str.strip())
            if ma and ma.group(1) == "r0" and ma.group(2) == "r0":
                op = "+" if i0.mnemonic == "add" else "-"
                imm = _parse_int(ma.group(3))
                return ("struct_addr_off", _wrap_c(func_name, "u32", "u32 base", f"return base {op} {_fmt_hex(imm)};"), [])
        # VFP getter: vldr s0, [r0, #off]; bx lr
        if i0.mnemonic == "vldr":
            mvf = _MEM_IMM_RE.match(i0.op_str.strip())
            if mvf and mvf.group(1) == "s0" and mvf.group(2) == "r0":
                off = _parse_int(mvf.group(3)) if mvf.group(3) else 0
                return ("vfp_get_f32", _wrap_c(func_name, "f32", "u32 base", f"return *reinterpret_cast<const f32*>(base{_fmt_off(off)});"), [])
        # VFP setter: vstr s0, [r0, #off]; bx lr
        if i0.mnemonic == "vstr":
            mvf = _MEM_IMM_RE.match(i0.op_str.strip())
            if mvf and mvf.group(1) == "s0" and mvf.group(2) == "r0":
                off = _parse_int(mvf.group(3)) if mvf.group(3) else 0
                return ("vfp_set_f32", _wrap_c(func_name, "void", "u32 base, f32 val", f"*reinterpret_cast<f32*>(base{_fmt_off(off)}) = val;"), [])
        # Bit/shift/extend unary op on r0
        if i0.mnemonic in ("uxtb", "uxth", "sxtb", "sxth"):
            mr = _REG_REG_RE.match(i0.op_str.strip())
            if mr and mr.group(1) == "r0" and mr.group(2) == "r0":
                cast_map = {"uxtb": "u8", "uxth": "u16", "sxtb": "s8", "sxth": "s16"}
                ret_t = "s32" if i0.mnemonic.startswith("s") else "u32"
                return ("bit_extract", _wrap_c(func_name, ret_t, "u32 x", f"return static_cast<{cast_map[i0.mnemonic]}>(x);"), [])
        if i0.mnemonic in ("and", "orr", "eor", "lsl", "lsr", "asr"):
            mb = _REG_REG_IMM_RE.match(i0.op_str.strip())
            if mb and mb.group(1) == "r0" and mb.group(2) == "r0":
                imm = _parse_int(mb.group(3))
                if i0.mnemonic == "asr":
                    return ("bit_extract", _wrap_c(func_name, "s32", "s32 x", f"return x >> {imm};"), [])
                op_map = {"and": "&", "orr": "|", "eor": "^", "lsl": "<<", "lsr": ">>"}
                return ("bit_extract", _wrap_c(func_name, "u32", "u32 x", f"return x {op_map[i0.mnemonic]} {_fmt_hex(imm)};"), [])

    # 4. 3-instruction patterns ending in bx lr
    if n == 3 and _is_bx_lr(last):
        i0, i1 = insns[0], insns[1]
        # movw r0, #lo; movt r0, #hi; bx lr
        if i0.mnemonic == "movw" and i1.mnemonic == "movt":
            m0 = _REG_IMM_RE.match(i0.op_str.strip())
            m1 = _REG_IMM_RE.match(i1.op_str.strip())
            if m0 and m1 and m0.group(1) == "r0" and m1.group(1) == "r0":
                val = ((_parse_int(m1.group(2)) & 0xFFFF) << 16) | (_parse_int(m0.group(2)) & 0xFFFF)
                return ("const_ret_wide", _wrap_c(func_name, "u32", "", f"return {_fmt_hex(val)};"), [])
        # Global scalar getter: ldr r0, [pc, #pool]; ldr{,b,h,sb,sh} r0, [r0, #off]; bx lr
        pl0 = _is_pool_load(i0, image)
        ld1 = _is_load_imm(i1)
        if pl0 and ld1 and ld1[1] == "r0" and ld1[2] == pl0[0]:
            mnem, _, _, off = ld1
            _, ret_t = _LOAD_TYPES[mnem]
            return ("global_get_val", _wrap_c(func_name, ret_t, "", f"return {_load_expr(mnem, _fmt_hex(pl0[1]), off)};"), [])
        # Global scalar setter: ldr rX, [pc, #pool]; str{,b,h} r0, [rX, #off]; bx lr
        st1 = _is_store_imm(i1)
        if pl0 and st1 and st1[2] == pl0[0] and st1[1] == "r0":
            mnem, _, _, off = st1
            return ("global_set_reg", _wrap_c(func_name, "void", "u32 val", _store_stmt(mnem, _fmt_hex(pl0[1]), off, "val")), [])
        # Struct 2-step getter: ldr r0, [r0, #a]; ldr{,b,h,sb,sh} r0, [r0, #b]; bx lr
        ld0 = _is_load_imm(i0)
        if ld0 and ld0[0] == "ldr" and ld0[1] == "r0" and ld0[2] == "r0" and ld1 and ld1[1] == "r0" and ld1[2] == "r0":
            step1 = _load_expr("ldr", "base", ld0[3])
            mnem, _, _, off2 = ld1
            _, ret_t = _LOAD_TYPES[mnem]
            return ("struct_get_2step", _wrap_c(func_name, ret_t, "u32 base", f"return {_load_expr(mnem, step1, off2)};"), [])
        # Struct setter with immediate: mov r1/r2/r3, #imm; str{,b,h} rX, [r0, #off]; bx lr
        mv0 = _is_mov_imm(i0)
        if mv0 and st1 and st1[1] == mv0[0] and st1[2] == "r0":
            mnem, _, _, off = st1
            return ("struct_set_imm", _wrap_c(func_name, "void", "u32 base", _store_stmt(mnem, "base", off, _fmt_hex(mv0[1]))), [])
        # Null guard getter: cmp r0, #0; bxeq lr; ldr{,b,h,sb,sh} r0, [r0, #off]; bx lr (4 insns handled below)
        # Struct getter + mask/shift: ldr{,b,h,sb,sh} r0, [r0, #off]; and/lsr/lsl r0, r0, #imm; bx lr
        if ld0 and ld0[1] == "r0" and ld0[2] == "r0" and i1.mnemonic in ("and", "lsr", "lsl", "orr", "eor"):
            mb = _REG_REG_IMM_RE.match(i1.op_str.strip())
            if mb and mb.group(1) == "r0" and mb.group(2) == "r0":
                op_map = {"and": "&", "orr": "|", "eor": "^", "lsl": "<<", "lsr": ">>"}
                expr = _load_expr(ld0[0], "base", ld0[3])
                return ("struct_get", _wrap_c(func_name, "u32", "u32 base", f"return ({expr}) {op_map[i1.mnemonic]} {_fmt_hex(_parse_int(mb.group(3)))};"), [])
        # Global add/sub/mask ptr return: ldr r0, [pc, #pool]; add/sub r0, r0, #imm; bx lr
        if pl0 and pl0[0] == "r0" and i1.mnemonic in ("add", "sub"):
            ma = _REG_REG_IMM_RE.match(i1.op_str.strip())
            if ma and ma.group(1) == "r0" and ma.group(2) == "r0":
                op = "+" if i1.mnemonic == "add" else "-"
                return ("global_get_ptr", _wrap_c(func_name, "u32", "", f"return {_fmt_hex(pl0[1])} {op} {_fmt_hex(_parse_int(ma.group(3)))};"), [])

    # 5. 4-instruction patterns ending in bx lr
    if n == 4 and _is_bx_lr(last):
        i0, i1, i2 = insns[0], insns[1], insns[2]
        # Null guard getter: cmp r0, #0; bxeq lr; ldr... r0, [r0, #off]; bx lr
        if i0.mnemonic == "cmp" and i0.op_str.strip() == "r0, #0" and i1.mnemonic == "bxeq" and i1.op_str.strip() == "lr":
            ld2 = _is_load_imm(i2)
            if ld2 and ld2[1] == "r0" and ld2[2] == "r0":
                mnem, _, _, off = ld2
                _, ret_t = _LOAD_TYPES[mnem]
                body = f"if (base == 0u) return 0;\nreturn {_load_expr(mnem, 'base', off)};"
                return ("null_guard_get", _wrap_c(func_name, ret_t, "u32 base", body), [])
            st2 = _is_store_imm(i2)
            if st2 and st2[2] == "r0" and st2[1] == "r1":
                mnem, _, _, off = st2
                body = f"if (base == 0u) return;\n{_store_stmt(mnem, 'base', off, 'val')}"
                return ("null_guard_set", _wrap_c(func_name, "void", "u32 base, u32 val", body), [])
        # Global 2-step getter: ldr r0, [pc, #p]; ldr r0, [r0, #a]; ldr{,b,h,sb,sh} r0, [r0, #b]; bx lr
        pl0 = _is_pool_load(i0, image)
        ld1 = _is_load_imm(i1)
        ld2 = _is_load_imm(i2)
        if pl0 and ld1 and ld1[0] == "ldr" and ld1[2] == pl0[0] and ld2 and ld2[1] == "r0" and ld2[2] == ld1[1]:
            step1 = _load_expr("ldr", _fmt_hex(pl0[1]), ld1[3])
            mnem, _, _, off2 = ld2
            _, ret_t = _LOAD_TYPES[mnem]
            return ("global_get_2step", _wrap_c(func_name, ret_t, "", f"return {_load_expr(mnem, step1, off2)};"), [])
        # Global setter with immediate: ldr rX, [pc, #p]; mov rY, #imm; str{,b,h} rY, [rX, #off]; bx lr
        mv1 = _is_mov_imm(i1)
        st2 = _is_store_imm(i2)
        if pl0 and mv1 and st2 and st2[1] == mv1[0] and st2[2] == pl0[0]:
            mnem, _, _, off = st2
            return ("global_set_imm", _wrap_c(func_name, "void", "", _store_stmt(mnem, _fmt_hex(pl0[1]), off, _fmt_hex(mv1[1]))), [])
        # Struct field inc/dec or bitop: ldr rX, [r0, #off]; add/sub/orr/bic/eor rX, rX, #imm; str rX, [r0, #off]; bx lr
        ld0 = _is_load_imm(i0)
        if ld0 and ld0[2] == "r0" and st2 and st2[2] == "r0" and ld0[3] == st2[3] and ld0[1] == st2[1]:
            if i1.mnemonic in ("add", "sub", "orr", "bic", "eor", "and"):
                mb = _REG_REG_IMM_RE.match(i1.op_str.strip())
                if mb and mb.group(1) == ld0[1] and mb.group(2) == ld0[1]:
                    imm = _parse_int(mb.group(3))
                    cur = _load_expr(ld0[0], "base", ld0[3])
                    if i1.mnemonic == "bic":
                        expr = f"({cur}) & ~{_fmt_hex(imm)}"
                    else:
                        op_map = {"add": "+", "sub": "-", "orr": "|", "eor": "^", "and": "&"}
                        expr = f"({cur}) {op_map[i1.mnemonic]} {_fmt_hex(imm)}"
                    body = _store_stmt(st2[0], "base", st2[3], expr)
                    pat = "struct_field_inc_dec" if i1.mnemonic in ("add", "sub") else "struct_field_bitop"
                    return (pat, _wrap_c(func_name, "void", "u32 base", body), [])
        # Bool compare return: cmp r0, #imm; mov<cond> r0, #1; mov<opp> r0, #0; bx lr
        if i0.mnemonic == "cmp" and i1.mnemonic.startswith("mov") and i2.mnemonic.startswith("mov"):
            mc = _REG_IMM_RE.match(i0.op_str.strip())
            c1, c2 = i1.mnemonic[3:], i2.mnemonic[3:]
            if mc and mc.group(1) == "r0" and c1 in _CMP_OPS and c2 == _CMP_OPS[c1][1]:
                m1 = _REG_IMM_RE.match(i1.op_str.strip())
                m2 = _REG_IMM_RE.match(i2.op_str.strip())
                if m1 and m2 and m1.group(1) == "r0" and m2.group(1) == "r0":
                    op = _CMP_OPS[c1][0]
                    v1, v2 = _parse_int(m1.group(2)), _parse_int(m2.group(2))
                    ctype = "s32" if c1 in _SIGNED_CMPS else "u32"
                    imm = _parse_int(mc.group(2))
                    return ("bool_cmp_ret", _wrap_c(func_name, "u32", f"{ctype} x", f"return (x {op} {imm}) ? {_fmt_hex(v1)} : {_fmt_hex(v2)};"), [])

    # 6. Tail-call with 1..3 simple arg setups: (mov/ldr-pool/add)* b #target
    if 2 <= n <= 5 and last.mnemonic == "b":
        mt = _TARGET_RE.match(last.op_str.strip())
        if mt:
            tgt = _parse_int(mt.group(1))
            sym = _target_sym(tgt, func_names)
            if sym != func_name:
                args: dict[str, str] = {"r0": "a0", "r1": "a1", "r2": "a2", "r3": "a3"}
                ok = True
                for insn in insns[:-1]:
                    mv = _is_mov_imm(insn)
                    pl = _is_pool_load(insn, image)
                    if mv and mv[0] in args:
                        args[mv[0]] = _fmt_hex(mv[1])
                    elif pl and pl[0] in args:
                        args[pl[0]] = _fmt_hex(pl[1])
                    elif insn.mnemonic in ("add", "sub"):
                        ma = _REG_REG_IMM_RE.match(insn.op_str.strip())
                        if ma and ma.group(1) in args and ma.group(2) in args:
                            op = "+" if insn.mnemonic == "add" else "-"
                            args[ma.group(1)] = f"({args[ma.group(2)]} {op} {_fmt_hex(_parse_int(ma.group(3)))})"
                        else:
                            ok = False
                            break
                    elif insn.mnemonic == "mov":
                        mr = _REG_REG_RE.match(insn.op_str.strip())
                        if mr and mr.group(1) in args and mr.group(2) in args:
                            args[mr.group(1)] = args[mr.group(2)]
                        else:
                            ok = False
                            break
                    else:
                        ok = False
                        break
                if ok:
                    decl = f'extern "C" u32 {sym}(u32 a0, u32 a1, u32 a2, u32 a3); // 0x{tgt:08x}'
                    call = f"return {sym}({args['r0']}, {args['r1']}, {args['r2']}, {args['r3']});"
                    return ("tail_call_set_args", _wrap_c(func_name, "u32", "u32 a0, u32 a1, u32 a2, u32 a3", call), [decl])

    # 7. Multi-store setter (2..8 str/strh/strb to [r0, #off] from r1 or imm) ending in bx lr
    if 3 <= n <= 9 and _is_bx_lr(last):
        reg_vals: dict[str, str] = {"r1": "val", "r2": "a2", "r3": "a3"}
        stmts: list[str] = []
        used_params: set[str] = {"r0"}
        ok = True
        for insn in insns[:-1]:
            mv = _is_mov_imm(insn)
            pl = _is_pool_load(insn, image)
            st = _is_store_imm(insn)
            if mv and mv[0] in ("r1", "r2", "r3"):
                reg_vals[mv[0]] = _fmt_hex(mv[1])
            elif pl and pl[0] in ("r1", "r2", "r3"):
                reg_vals[pl[0]] = _fmt_hex(pl[1])
            elif st and st[2] == "r0" and st[1] in reg_vals:
                expr = reg_vals[st[1]]
                if expr == "val":
                    used_params.add("r1")
                elif expr == "a2":
                    used_params.add("r2")
                elif expr == "a3":
                    used_params.add("r3")
                stmts.append(_store_stmt(st[0], "base", st[3], expr))
            else:
                ok = False
                break
        if ok and len(stmts) >= 2:
            plist = ["u32 base"]
            if "r1" in used_params:
                plist.append("u32 val")
            if "r2" in used_params:
                plist.append("u32 a2")
            if "r3" in used_params:
                plist.append("u32 a3")
            return ("multi_str_setter", _wrap_c(func_name, "void", ", ".join(plist), "\n".join(stmts)), [])

    # 8. Simple push {..., lr}; ...; bl #target; pop {..., pc} 1-call wrapper
    if (
        3 <= n <= 6
        and insns[0].mnemonic == "push"
        and "lr" in insns[0].op_str
        and last.mnemonic == "pop"
        and "pc" in last.op_str
        and insns[-2].mnemonic == "bl"
    ):
        mt = _TARGET_RE.match(insns[-2].op_str.strip())
        if mt:
            tgt = _parse_int(mt.group(1))
            sym = _target_sym(tgt, func_names)
            if sym != func_name:
                args = {"r0": "a0", "r1": "a1", "r2": "a2", "r3": "a3"}
                ok = True
                for insn in insns[1:-2]:
                    mv = _is_mov_imm(insn)
                    pl = _is_pool_load(insn, image)
                    if mv and mv[0] in args:
                        args[mv[0]] = _fmt_hex(mv[1])
                    elif pl and pl[0] in args:
                        args[pl[0]] = _fmt_hex(pl[1])
                    elif insn.mnemonic in ("add", "sub"):
                        ma = _REG_REG_IMM_RE.match(insn.op_str.strip())
                        if ma and ma.group(1) in args and ma.group(2) in args:
                            op = "+" if insn.mnemonic == "add" else "-"
                            args[ma.group(1)] = f"({args[ma.group(2)]} {op} {_fmt_hex(_parse_int(ma.group(3)))})"
                        else:
                            ok = False
                            break
                    elif insn.mnemonic == "mov":
                        mr = _REG_REG_RE.match(insn.op_str.strip())
                        if mr and mr.group(1) in args and mr.group(2) in args:
                            args[mr.group(1)] = args[mr.group(2)]
                        else:
                            ok = False
                            break
                    else:
                        ok = False
                        break
                if ok:
                    decl = f'extern "C" u32 {sym}(u32 a0, u32 a1, u32 a2, u32 a3); // 0x{tgt:08x}'
                    call = f"return {sym}({args['r0']}, {args['r1']}, {args['r2']}, {args['r3']});"
                    return ("push_pop_1call", _wrap_c(func_name, "u32", "u32 a0, u32 a1, u32 a2, u32 a3", call), [decl])

    # 9. Generalized straight-line / single-null-guard symbolic ARM-to-C fallback.
    # Handles arbitrary chains of ALU/shift/pool/load/store/indexed-load/push-pop/1-or-more BL/tail B.
    return _lift_symbolic_straight_line(insns, image, func_name, func_names)


def _find_matching_brace(text: str, start_idx: int) -> int:
    """Return index immediately after the matching `}`, ignoring strings/chars/comments."""
    depth = 1
    idx = start_idx
    n = len(text)
    while idx < n and depth > 0:
        ch = text[idx]
        if ch == "/" and idx + 1 < n:
            nxt = text[idx + 1]
            if nxt == "/":
                nl = text.find("\n", idx + 2)
                idx = n if nl < 0 else nl + 1
                continue
            if nxt == "*":
                end_c = text.find("*/", idx + 2)
                idx = n if end_c < 0 else end_c + 2
                continue
        if ch == '"':
            idx += 1
            while idx < n:
                if text[idx] == "\\":
                    idx += 2
                    continue
                if text[idx] == '"':
                    idx += 1
                    break
                idx += 1
            continue
        if ch == "'":
            idx += 1
            while idx < n:
                if text[idx] == "\\":
                    idx += 2
                    continue
                if text[idx] == "'":
                    idx += 1
                    break
                idx += 1
            continue
        if ch == "{":
            depth += 1
        elif ch == "}":
            depth -= 1
        idx += 1
    return idx if depth == 0 else -1


def find_naked_blocks(text: str) -> list[dict[str, Any]]:
    """Find `__attribute__((naked))` blocks paired with nearest preceding `// DECOMP_FUNC(...)`."""
    blocks: list[dict[str, Any]] = []
    markers = [(m.start(), int(m.group(1), 16), int(m.group(2))) for m in _DECOMP_RE.finditer(text)]
    for m in _NAKED_SIG_RE.finditer(text):
        sig_start = m.start()
        # Find nearest preceding DECOMP_FUNC within 400 chars
        addr: int | None = None
        size: int | None = None
        for pos, ma, ms in reversed(markers):
            if pos < sig_start and sig_start - pos <= 400:
                addr, size = ma, ms
                break
        if addr is None or size is None:
            continue
        # Match closing brace while ignoring braces inside string literals & comments.
        idx = _find_matching_brace(text, m.end())
        if idx < 0:
            continue
        blocks.append({
            "start": sig_start,
            "end": idx,
            "addr": addr,
            "size": size,
            "name": m.group(2),
            "ret_type": m.group(1).strip(),
            "params": m.group(3).strip(),
        })
    return blocks


def scan_file(
    path: Path,
    md: Cs,
    image: bytes,
    func_names: dict[int, str],
) -> tuple[int, list[dict[str, Any]]]:
    text = path.read_text(encoding="utf-8", errors="ignore")
    blocks = find_naked_blocks(text)
    matched: list[dict[str, Any]] = []
    for b in blocks:
        res = lift_function(md, image, b["addr"], b["size"], b["name"], func_names)
        if res is not None:
            pat, code, decls = res
            matched.append({**b, "pattern": pat, "c_code": code, "extern_decls": decls})
    return len(blocks), matched


def apply_to_file(
    path: Path,
    md: Cs,
    image: bytes,
    func_names: dict[int, str],
    *,
    apply: bool,
) -> dict[str, Any]:
    text = path.read_text(encoding="utf-8")
    total, matched = scan_file(path, md, image, func_names)
    if not apply or not matched:
        return {"file": str(path), "total_naked": total, "matched": len(matched), "applied": False}

    # Apply replacements back-to-front so offsets stay valid.
    new_text = text
    decls_by_sym: dict[str, str] = {}
    for m in sorted(matched, key=lambda x: x["start"], reverse=True):
        new_text = new_text[: m["start"]] + m["c_code"] + new_text[m["end"] :]
        for d in m["extern_decls"]:
            ms = re.match(r'^extern\s+"C"\s+\S+\s+(\w+)\s*\(', d)
            if ms:
                decls_by_sym.setdefault(ms.group(1), d)
    removed_decls = 0
    # Also remove any pre-existing colliding forward decls for functions WE just lifted
    # (e.g. `extern "C" void func_0031ec60();` left over above a newly-lifted `u32 func_0031ec60(...)`).
    lifted_names = {m["name"] for m in matched}
    for sym in sorted(lifted_names):
        pat_ext = re.compile(
            rf'^[ \t]*extern\s+"C"\s+[^;{{}}\n]+\b{re.escape(sym)}\s*\([^;\n]*\);[ \t]*(?://[^\n]*)?\r?\n?',
            re.MULTILINE,
        )
        new_text, n_sub = pat_ext.subn("", new_text)
        removed_decls += n_sub
        pat_bare = re.compile(
            rf'^[ \t]*(?:void|u32|s32|f32|bool|u16|u8|s16|s8)\s+{re.escape(sym)}\s*\([^;\n]*\);[ \t]*(?://[^\n]*)?\r?\n?',
            re.MULTILINE,
        )
        new_text, n_sub2 = pat_bare.subn("", new_text)
        removed_decls += n_sub2
    if decls_by_sym:
        # Collect function definitions already present in this TU so we don't emit
        # a conflicting forward declaration for a symbol defined right here.
        local_defs = set(
            re.findall(
                r'^(?:extern\s+"C"\s+)?(?:__attribute__\(\(naked\)\)\s+)?(?:u32|s32|void|f32|bool|u16|u8|s16|s8)\s+(\w+)\s*\([^)]*\)\s*\{',
                new_text,
                re.MULTILINE,
            )
        )
        # Remove any pre-existing colliding `extern "C" <ret> <sym>(...);` forward decls
        # (and bare `<ret> <sym>(...);` decls inside `extern "C" { ... }` blocks).
        for sym in sorted(decls_by_sym):
            pat_ext = re.compile(
                rf'^[ \t]*extern\s+"C"\s+[^;{{}}\n]+\b{re.escape(sym)}\s*\([^;\n]*\);[ \t]*(?://[^\n]*)?\r?\n?',
                re.MULTILINE,
            )
            new_text, n_sub = pat_ext.subn("", new_text)
            removed_decls += n_sub
            # Also handle bare forward decls inside `extern "C" { ... }`
            pat_bare = re.compile(
                rf'^[ \t]*(?:void|u32|s32|f32|bool|u16|u8|s16|s8)\s+{re.escape(sym)}\s*\([^;\n]*\);[ \t]*(?://[^\n]*)?\r?\n?',
                re.MULTILINE,
            )
            new_text, n_sub2 = pat_bare.subn("", new_text)
            removed_decls += n_sub2
        emit_decls = [
            decls_by_sym[k]
            for k in sorted(decls_by_sym)
            if k not in local_defs or k in lifted_names
        ]
        if emit_decls:
            decl_block = "\n".join(emit_decls) + "\n\n"
            # Insert after the last #include line (or at file top).
            inc_matches = list(re.finditer(r"^#include[^\n]*\n", new_text, re.MULTILINE))
            ins_pos = inc_matches[-1].end() if inc_matches else 0
            new_text = new_text[:ins_pos] + "\n" + decl_block + new_text[ins_pos:]
    path.write_text(new_text, encoding="utf-8")
    return {
        "file": str(path),
        "total_naked": total,
        "matched": len(matched),
        "applied": True,
        "decls_added": len(decls_by_sym),
        "decls_replaced": removed_decls,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Deterministic Capstone auto-lifter for trivial ARM naked functions")
    mode = parser.add_mutually_exclusive_group(required=True)
    mode.add_argument("--scan-all", action="store_true", help="Read-only scan across all src/**/*.cpp files")
    mode.add_argument("--src", type=Path, help="Target src/*.cpp file")
    parser.add_argument("--dry-run", action="store_true", help="Show what would be lifted without modifying files")
    parser.add_argument("--apply", action="store_true", help="Apply replacements in-place (only with --src)")
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--functions-csv", type=Path, default=DEFAULT_FUNCTIONS_CSV)
    parser.add_argument("--json", type=Path, default=None, help="Optional JSON report output path")
    args = parser.parse_args(argv)

    sha = _sha256_file(args.image)
    if sha != PINNED_CODE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {sha} != {PINNED_CODE_SHA256}")
    image = args.image.read_bytes()
    func_names = load_function_names(args.functions_csv)
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)

    if args.scan_all:
        src_dir = ROOT / "src"
        total_naked = 0
        total_matched = 0
        by_pattern: Counter[str] = Counter()
        by_file: list[tuple[int, int, str]] = []
        for p in sorted(src_dir.rglob("*.cpp")):
            t, m = scan_file(p, md, image, func_names)
            if t:
                total_naked += t
                total_matched += len(m)
                for item in m:
                    by_pattern[item["pattern"]] += 1
                if m:
                    rel = str(p.relative_to(ROOT)).replace("\\", "/")
                    by_file.append((len(m), t, rel))
        by_file.sort(reverse=True)
        pct = (100.0 * total_matched / total_naked) if total_naked else 0.0
        summary = {
            "reference_sha256": sha,
            "total_naked_with_marker": total_naked,
            "total_liftable": total_matched,
            "liftable_pct": round(pct, 2),
            "by_pattern": dict(by_pattern.most_common()),
            "top_files": [
                {"src_file": rel, "liftable": m, "total_naked": t}
                for m, t, rel in by_file[:15]
            ],
        }
        if args.json:
            args.json.parent.mkdir(parents=True, exist_ok=True)
            args.json.write_text(json.dumps(summary, indent=2) + "\n", encoding="utf-8")
        print(f"Total naked blocks (with DECOMP_FUNC marker): {total_naked}")
        print(f"Deterministically liftable: {total_matched} ({pct:.2f}%)")
        print("\nBy pattern:")
        for pat, cnt in by_pattern.most_common():
            print(f"  {cnt:5d}  {pat}")
        print("\nTop 10 files by liftable count:")
        for m, t, rel in by_file[:10]:
            print(f"  {m:4d}/{t:<4d}  {rel}")
        return 0

    target = args.src if args.src.is_absolute() else (ROOT / args.src)
    if args.apply and args.dry_run:
        raise ValueError("Cannot pass both --apply and --dry-run")
    res = apply_to_file(target, md, image, func_names, apply=bool(args.apply))
    if args.json:
        args.json.parent.mkdir(parents=True, exist_ok=True)
        args.json.write_text(json.dumps(res, indent=2) + "\n", encoding="utf-8")
    print(json.dumps(res, indent=2))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
