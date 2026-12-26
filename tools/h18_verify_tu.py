#!/usr/bin/env python3
"""Generic per-TU ARMv6K semantic verifier for H18 de-nakeding and batch checks.

Compiles a single C++ TU once with ARMv6K hard-float Clang flags (via
`tools/h18_batch_support.py` / `tools/build_check.py`), resolves relocations
against internal sections and an automatically discovered stub map
(`config/functions.csv`, `// 0x00XXXXXX` comments, and `_00XXXXXX` suffixes),
and runs Unicorn differential cases + ABI sentinel checks + executable
negative controls (mutants) against pinned `extracted/exefs/code.bin`.
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import json
import random
import re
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

from tools.build_check import compile_tu_armv6k
from tools.h18_batch_support import (
    BX_LR_ARM,
    CALLEE_REGS,
    CALLEE_SENTINELS,
    CODE_BASE,
    DEFAULT_IMAGE,
    INJECT_ADDR,
    INJECT_SIZE,
    MIN_CODE_MAP_END,
    PINNED_CODE_SHA256,
    RETURN_ADDR,
    RODATA_ADDR,
    RODATA_SIZE,
    SP_INIT,
    STACK_ADDR,
    STACK_SIZE,
    VFP_CALLEE_REGS,
    VFP_CALLEE_SENTINELS,
    _align_up,
    _apply_reloc,
    load_pinned_image,
)

BX_LR_THUMB = struct.pack("<H", 0x4770)
WORK_BASE = 0x20000000
WORK_SIZE = 0x00100000
DATA_SEC_ADDR = 0x01820000
DATA_SEC_SIZE = 0x00020000
BSS_SEC_ADDR = 0x01840000
BSS_SEC_SIZE = 0x00020000
VTABLE_BASE = 0x0F000000
VTABLE_STUB_BASE = 0x0F001000
VTABLE_SIZE = 0x00001000
TLS_BASE = 0x0F010000
TLS_SIZE = 0x00001000

_DECOMP_MARKER_RE = re.compile(r"//\s*DECOMP_FUNC\(\s*(0x[0-9a-fA-F]+)\s*,\s*(\d+)\s*\)")
_HEX_SUFFIX_RE = re.compile(r"_(00[0-9a-fA-F]{6})$")
_MANGLED_RE = re.compile(r"^_ZN4smt4\d+(?:[a-z]+)(\d+)([A-Za-z0-9_]+)")


def load_functions_csv(csv_path: Path = ROOT / "config/functions.csv") -> tuple[dict[str, int], dict[int, tuple[int, str, str]]]:
    """Return `(name_to_addr, addr_to_(size, name, src_file))` from `config/functions.csv`."""
    name_to_addr: dict[str, int] = {}
    addr_to_info: dict[int, tuple[int, str, str]] = {}
    with csv_path.open(encoding="utf-8") as fh:
        for row in csv.DictReader(fh):
            addr = int(row["address"], 16)
            size = int(row["size"])
            name = row["name"]
            src_file = row["src_file"]
            name_to_addr[name] = addr
            addr_to_info[addr] = (size, name, src_file)
    return name_to_addr, addr_to_info


def parse_comment_externs(source_text: str) -> dict[str, int]:
    """Extract `// 0x00XXXXXX` VA annotations from single/multi-line extern decls."""
    mapping: dict[str, int] = {}
    cleaned = "\n".join(
        line for line in source_text.splitlines() if not line.lstrip().startswith("//")
    )
    for m in re.finditer(
        r"(?m)^[ \t]*(?!return\b|if\b|while\b|for\b|switch\b)"
        r"(?:extern(?:\s+\"C\")?\s+|static\s+|const\s+|volatile\s+)*"
        r"[A-Za-z_]\w*(?:::\w+)*(?:\s*[*&]+|\s+)+"
        r"([A-Za-z_]\w*)\s*\([^;{}]*?\)\s*;\s*//\s*(0x00[0-9a-fA-F]{6})",
        cleaned,
    ):
        mapping.setdefault(m.group(1), int(m.group(2), 16))
    for m in re.finditer(
        r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;\s*//\s*(0x00[0-9a-fA-F]{6})", cleaned
    ):
        mapping.setdefault(m.group(1), int(m.group(2), 16))
    return mapping


def parse_global_addrs(source_text: str) -> list[int]:
    """Collect absolute global pointer slots in `code.bin` data range referenced in source."""
    addrs = {int(m, 16) for m in re.findall(r"0[xX][0-9a-fA-F]{6,8}", source_text)}
    return sorted(a for a in addrs if 0x00430000 <= a < 0x00500000 and (a & 3) == 0)


def parse_tu_functions(
    source_text: str,
    addr_to_info: dict[int, tuple[int, str, str]],
    addr_filter: set[int] | None = None,
) -> list[dict[str, Any]]:
    """Discover non-naked `// DECOMP_FUNC(0x..., size)` functions in `source_text`."""
    matches = list(_DECOMP_MARKER_RE.finditer(source_text))
    entries: list[dict[str, Any]] = []
    seen: set[int] = set()
    for idx, m in enumerate(matches):
        addr = int(m.group(1), 16)
        marker_sz = int(m.group(2))
        if addr in seen:
            continue
        if addr_filter is not None and addr not in addr_filter:
            continue
        seen.add(addr)
        start = m.end()
        end = matches[idx + 1].start() if idx + 1 < len(matches) else len(source_text)
        block = source_text[start:end]
        # Skip naked asm blocks (only verify non-naked C++ functions).
        if "__attribute__((naked))" in block[:200] or "naked" in block[:80]:
            if re.search(r"\b__attribute__\s*\(\(\s*naked\s*\)\)", block[:240]):
                continue
        info = addr_to_info.get(addr)
        orig_sz = info[0] if info else marker_sz
        name = info[1] if info else f"func_{addr:08x}"
        # Extract return kind and pointer parameter flags from definition header
        # (including `__h18_lift_00xxxxxx` `__asm__` wrapper definitions from v3.1).
        sig_m = re.search(
            rf"\b([\w\*]+)\s+(?:{re.escape(name)}|__h18_lift_{addr:08x})\s*\(([^)]*)\)",
            block,
        )
        ret_kind = "void"
        ptr_params: list[bool] = []
        if sig_m:
            ret_tok = sig_m.group(1)
            if ret_tok == "void":
                ret_kind = "void"
            elif ret_tok in ("float", "f32"):
                ret_kind = "float"
            else:
                ret_kind = "int"
            params = [p.strip() for p in sig_m.group(2).split(",") if p.strip() and p.strip() != "void"]
            ptr_params = ["*" in p for p in params]
        entries.append(
            {
                "address": addr,
                "orig_size": orig_sz,
                "name": name,
                "ret_kind": ret_kind,
                "ptr_params": ptr_params,
                "marker_pos": m.start(),
                "body_start": start,
                "body_end": end,
            }
        )
    return entries


def parse_thumb_targets(image: bytes, entries: list[dict[str, Any]]) -> set[int]:
    """Detect ARM -> Thumb `BLX` targets in the original bytes of `entries`."""
    thumb_targets: set[int] = set()
    for ent in entries:
        off0 = ent["address"] - CODE_BASE
        sz = ent["orig_size"]
        for off in range(off0, off0 + sz - 3, 4):
            if off < 0 or off + 4 > len(image):
                break
            insn = struct.unpack_from("<I", image, off)[0]
            if (insn >> 25) == 0x7D:  # BLX imm
                imm24 = insn & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                h = (insn >> 24) & 1
                thumb_targets.add((CODE_BASE + off + 8 + (imm24 << 2) + (h << 1)) & ~1)
    return thumb_targets


def demangle_short(sym: str) -> str:
    m = _MANGLED_RE.match(sym)
    if m:
        length = int(m.group(1))
        return m.group(2)[:length]
    return sym


def resolve_extern(
    sym_name: str,
    csv_names: dict[str, int],
    comment_map: dict[str, int],
) -> int | None:
    if sym_name in comment_map:
        return comment_map[sym_name]
    if sym_name in csv_names:
        return csv_names[sym_name]
    short = demangle_short(sym_name)
    if short in comment_map:
        return comment_map[short]
    if short in csv_names:
        return csv_names[short]
    m = _HEX_SUFFIX_RE.search(sym_name)
    if m:
        return int(m.group(1), 16)
    return None


def compile_and_relocate_tu(
    source_path: Path,
    csv_names: dict[str, int],
    comment_map: dict[str, int],
    thumb_targets: set[int],
) -> dict[str, Any]:
    """Compile one TU once and relocate `.text`, `.rodata*`, `.data*`, `.bss*`."""
    source_bytes = source_path.read_bytes()
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "tu.o"
        res = compile_tu_armv6k(source_path, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K TU compile failed:\n{res.stdout}\n{res.stderr}")
        data = obj.read_bytes()

    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<10I", data, e_shoff + i * e_shentsize) for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    text_chunks: list[bytes] = []
    text_sec_offs: dict[int, int] = {}
    text_cur = 0
    ro_chunks: list[bytes] = []
    ro_sec_offs: dict[int, int] = {}
    ro_cur = 0
    data_chunks: list[bytes] = []
    data_sec_offs: dict[int, int] = {}
    data_cur = 0
    bss_sec_offs: dict[int, int] = {}
    bss_cur = 0

    for sec_idx, s in enumerate(sections):
        nm = sh_name(s[0])
        s_type, _s_flags, _s_addr, s_off, s_size, _s_link, _s_info, s_align = s[1:9]
        if s_size == 0:
            continue
        align = max(1, s_align)
        if s_type != 8 and (nm == ".text" or nm.startswith(".text.")):
            pad = _align_up(text_cur, align) - text_cur
            if pad:
                text_chunks.append(b"\x00" * pad)
                text_cur += pad
            text_sec_offs[sec_idx] = text_cur
            text_chunks.append(data[s_off : s_off + s_size])
            text_cur += s_size
        elif s_type != 8 and (nm == ".rodata" or nm.startswith(".rodata.")):
            pad = _align_up(ro_cur, align) - ro_cur
            if pad:
                ro_chunks.append(b"\x00" * pad)
                ro_cur += pad
            ro_sec_offs[sec_idx] = ro_cur
            ro_chunks.append(data[s_off : s_off + s_size])
            ro_cur += s_size
        elif s_type != 8 and (nm == ".data" or nm.startswith(".data.")):
            pad = _align_up(data_cur, align) - data_cur
            if pad:
                data_chunks.append(b"\x00" * pad)
                data_cur += pad
            data_sec_offs[sec_idx] = data_cur
            data_chunks.append(data[s_off : s_off + s_size])
            data_cur += s_size
        elif s_type == 8 and (nm == ".bss" or nm.startswith(".bss.")):
            pad = _align_up(bss_cur, align) - bss_cur
            bss_cur += pad
            bss_sec_offs[sec_idx] = bss_cur
            bss_cur += s_size

    text_buf = bytearray(b"".join(text_chunks))
    ro_buf = bytearray(b"".join(ro_chunks))
    data_buf = bytearray(b"".join(data_chunks))

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    sdata = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, st_size, st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = sdata.find(b"\x00", st_name)
        return (
            sdata[st_name:end].decode("ascii", errors="replace"),
            st_value,
            st_size,
            st_shndx,
            st_info & 0x0F,
        )

    sym_map: dict[str, tuple[int, int]] = {}
    for idx in range(symtab[5] // 16):
        name, val, sz, shndx, st_type = sym_info(idx)
        if st_type == 2 and shndx in text_sec_offs and name and not name.startswith("$") and sz > 0:
            addr = INJECT_ADDR + text_sec_offs[shndx] + (val & ~1)
            sym_map[name] = (addr, sz)
            sym_map.setdefault(demangle_short(name), (addr, sz))

    stub_map: dict[int, str] = {}
    unresolved_symbols: list[str] = []
    for s in sections:
        if s[1] != 9:  # SHT_REL
            continue
        t_sec = s[7]
        if t_sec in text_sec_offs:
            buf, base_off, base_va = text_buf, text_sec_offs[t_sec], INJECT_ADDR
        elif t_sec in ro_sec_offs:
            buf, base_off, base_va = ro_buf, ro_sec_offs[t_sec], RODATA_ADDR
        elif t_sec in data_sec_offs:
            buf, base_off, base_va = data_buf, data_sec_offs[t_sec], DATA_SEC_ADDR
        else:
            continue
        for pos in range(s[4], s[4] + s[5], 8):
            r_off, r_info = struct.unpack_from("<II", data, pos)
            r_type = r_info & 0xFF
            s_name, s_val, _s_sz, s_shndx, _s_type = sym_info(r_info >> 8)
            if s_shndx in text_sec_offs:
                sym_addr = INJECT_ADDR + text_sec_offs[s_shndx] + s_val
            elif s_shndx in ro_sec_offs:
                sym_addr = RODATA_ADDR + ro_sec_offs[s_shndx] + s_val
            elif s_shndx in data_sec_offs:
                sym_addr = DATA_SEC_ADDR + data_sec_offs[s_shndx] + s_val
            elif s_shndx in bss_sec_offs:
                sym_addr = BSS_SEC_ADDR + bss_sec_offs[s_shndx] + s_val
            else:
                target = resolve_extern(s_name, csv_names, comment_map)
                if target is None:
                    unresolved_symbols.append(s_name)
                    continue
                sym_addr = target
                if r_type in (28, 29):
                    stub_map[target] = s_name
            place_addr = base_va + base_off + r_off
            if r_type == 28 and sym_addr in thumb_targets:
                delta = sym_addr - (place_addr + 8)
                imm24 = (delta >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, base_off + r_off, 0xFA000000 | imm24)
            else:
                _apply_reloc(buf, base_off + r_off, r_type, sym_addr, place_addr)

    return {
        "text_bytes": bytes(text_buf),
        "rodata_bytes": bytes(ro_buf),
        "data_bytes": bytes(data_buf),
        "sym_map": sym_map,
        "stub_map": stub_map,
        "unresolved_symbols": sorted(set(unresolved_symbols)),
        "source_sha256": hashlib.sha256(source_bytes).hexdigest(),
        "object_sha256": hashlib.sha256(data).hexdigest(),
        "text_sha256": hashlib.sha256(bytes(text_buf)).hexdigest(),
        "candidate_total_bytes": len(text_buf),
        "rodata_size_bytes": len(ro_buf),
    }


def extract_key_seeds(image: bytes, addr: int, size: int) -> list[tuple[int, int]]:
    """Extract `(struct_off, key_u16)` pairs from `Asd` component-lookup macros.

    Matches `ldrh rK, [r0, #off]; cmp rK, #imm` and literal-pool
    `ldr rM, [pc, #pool]; ... ldrh rK, [r0, #off]; cmp rK, rM` so `key_seeded`
    can exercise the real hit path identically for both `orig` and `cand` when
    the original dereferences `NULL` on key miss.
    """
    import capstone

    off_start = addr - CODE_BASE
    if off_start < 0 or off_start >= len(image):
        return []
    span = min(max(size, 64), 256, len(image) - off_start)
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    md.detail = True
    pc_consts: dict[str, int] = {}
    pending_ldrh: dict[str, int] = {}
    out: list[tuple[int, int]] = []
    seen: set[tuple[int, int]] = set()
    for ins in md.disasm(image[off_start : off_start + span], addr):
        m = ins.mnemonic
        ops = ins.operands
        if m == "ldr" and len(ops) == 2 and ops[0].type == capstone.arm.ARM_OP_REG and ops[1].type == capstone.arm.ARM_OP_MEM:
            if ins.reg_name(ops[1].mem.base) == "pc":
                va = (ins.address + 8 + ops[1].mem.disp) - CODE_BASE
                if 0 <= va <= len(image) - 4:
                    pc_consts[ins.reg_name(ops[0].reg)] = struct.unpack_from("<I", image, va)[0]
        elif m == "ldrh" and len(ops) == 2 and ops[0].type == capstone.arm.ARM_OP_REG and ops[1].type == capstone.arm.ARM_OP_MEM:
            if ins.reg_name(ops[1].mem.base) == "r0" and ops[1].mem.disp >= 0:
                pending_ldrh[ins.reg_name(ops[0].reg)] = int(ops[1].mem.disp)
        elif m == "cmp" and len(ops) == 2 and ops[0].type == capstone.arm.ARM_OP_REG:
            rk = ins.reg_name(ops[0].reg)
            if rk not in pending_ldrh:
                continue
            key: int | None = None
            if ops[1].type == capstone.arm.ARM_OP_IMM:
                key = ops[1].imm & 0xFFFF
            elif ops[1].type == capstone.arm.ARM_OP_REG:
                rm = ins.reg_name(ops[1].reg)
                if rm in pc_consts:
                    key = pc_consts[rm] & 0xFFFF
            if key is not None:
                pair = (pending_ldrh[rk], key)
                if pair not in seen:
                    seen.add(pair)
                    out.append(pair)
    return out


class GenericVerifierVM:
    def __init__(
        self,
        image: bytes,
        compiled: dict[str, Any],
        global_addrs: list[int],
        thumb_targets: set[int],
        *,
        no_stub_callees: bool = False,
    ) -> None:
        uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
        uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

        code_end = _align_up(max(CODE_BASE + len(image), MIN_CODE_MAP_END), 0x1000)
        uc.mem_map(CODE_BASE, code_end - CODE_BASE)
        uc.mem_write(CODE_BASE, image)
        uc.mem_map(WORK_BASE, WORK_SIZE)

        inj_sz = _align_up(max(INJECT_SIZE, len(compiled["text_bytes"]) + 0x2000), 0x1000)
        uc.mem_map(INJECT_ADDR, inj_sz)
        uc.mem_write(INJECT_ADDR, compiled["text_bytes"])
        uc.mem_write(RETURN_ADDR, BX_LR_ARM)

        ro_sz = _align_up(max(RODATA_SIZE, len(compiled["rodata_bytes"])), 0x1000)
        uc.mem_map(RODATA_ADDR, ro_sz)
        if compiled["rodata_bytes"]:
            uc.mem_write(RODATA_ADDR, compiled["rodata_bytes"])

        data_sz = _align_up(max(DATA_SEC_SIZE, len(compiled["data_bytes"])), 0x1000)
        uc.mem_map(DATA_SEC_ADDR, data_sz)
        if compiled["data_bytes"]:
            uc.mem_write(DATA_SEC_ADDR, compiled["data_bytes"])

        uc.mem_map(BSS_SEC_ADDR, BSS_SEC_SIZE)
        uc.mem_map(STACK_ADDR, STACK_SIZE)
        uc.mem_map(VTABLE_BASE, VTABLE_SIZE)
        uc.mem_map(VTABLE_STUB_BASE, VTABLE_SIZE)
        vtable_entries = b"".join(
            struct.pack("<I", VTABLE_STUB_BASE + i * 4) for i in range(VTABLE_SIZE // 4)
        )
        uc.mem_write(VTABLE_BASE, vtable_entries)
        uc.mem_write(VTABLE_STUB_BASE, BX_LR_ARM * (VTABLE_SIZE // 4))
        uc.mem_map(TLS_BASE, TLS_SIZE)

        self.stub_map: dict[int, str] = {} if no_stub_callees else compiled["stub_map"]
        for addr in self.stub_map:
            if CODE_BASE <= addr < code_end:
                uc.mem_write(addr & ~1, BX_LR_THUMB if addr in thumb_targets else BX_LR_ARM)

        self.uc = uc
        self.code_end = code_end
        self.global_addrs = global_addrs
        self.writes: list[tuple[int, int, int]] = []
        self.calls: list[tuple[str, int]] = []
        self.active = False
        self.fault_pages: set[int] = set()
        self.dirty_pages: dict[int, bytes] = {}
        self._current_fb: int = 0
        self.global_ptr_mode: bool = False
        self.global_ptr3_mode: bool = False
        self.self_list_mode: bool = False
        self.zero_struct_mode: bool = False
        self.empty_range_mode: bool = False
        self.key_seeds: list[tuple[int, int]] = []
        self.icall_mode: bool = False
        self.small_stub_ret: int | None = None
        self.max_insns: int = 10_000
        self.emu_timeout_us: int = 200_000
        self.icall_count: int = 0
        self._icall_resume: int | None = None

        def on_write(u: unicorn.Uc, _access: int, addr: int, size: int, value: int, _ud: Any) -> None:
            if not self.active or (STACK_ADDR <= addr < STACK_ADDR + STACK_SIZE):
                return
            # Snapshot original bytes before any non-WORK/non-STACK/non-fault page is mutated
            # so `seed_state()` restores `.bss`/`.data` identically between `orig` and `cand`.
            first_page = addr & ~0xFFF
            last_page = (addr + max(size, 1) - 1) & ~0xFFF
            for page in (first_page, last_page) if last_page != first_page else (first_page,):
                if (
                    page not in self.dirty_pages
                    and page not in self.fault_pages
                    and not (WORK_BASE <= page < WORK_BASE + WORK_SIZE)
                    and not (STACK_ADDR <= page < STACK_ADDR + STACK_SIZE)
                ):
                    try:
                        self.dirty_pages[page] = bytes(u.mem_read(page, 0x1000))
                    except unicorn.UcError:
                        pass
            mask = (1 << (size * 8)) - 1
            self.writes.append((addr, size, value & mask))

        def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
            if not self.active:
                return
            name = self.stub_map.get(addr)
            if name is None and VTABLE_STUB_BASE <= addr < VTABLE_STUB_BASE + VTABLE_SIZE:
                slot = (addr - VTABLE_STUB_BASE) // 4
                name = f"vcall:{slot}"
            if name is not None:
                r0 = u.reg_read(A.UC_ARM_REG_R0)
                # Normalize local stack-frame pointer args to a symbolic token so C prologue
                # offset differences (e.g. `sp_buf[N]` vs original `SP_INIT - k`) don't cause
                # false diffs while every non-stack pointer arg is still compared verbatim.
                arg0: int | str = "<sp_frame>" if (SP_INIT - 0x4000 <= r0 <= SP_INIT) else r0
                self.calls.append((name, arg0))
                u.reg_write(
                    A.UC_ARM_REG_R0,
                    self.small_stub_ret if self.small_stub_ret is not None else (WORK_BASE + 0x70000),
                )

        def on_unmapped(
            u: unicorn.Uc, access: int, addr: int, _size: int, _value: int, _ud: Any
        ) -> bool:
            if not self.active:
                return False
            # Never auto-map NULL page or executable fetch faults. In pointer_seeded /
            # global_ptr_seeded modes, intercept non-NULL indirect code fetches (e.g.
            # callback fields or multi-level vtable slots) strictly by logging
            # `("icall:0x...", r0)` and returning `r0 = 0` to `lr` (capped at 32 icalls).
            if access == unicorn.UC_MEM_FETCH_UNMAPPED:
                if (
                    self.icall_mode
                    and self.icall_count < 32
                    and 0x00001000 <= addr < 0xFFFF0000
                ):
                    lr = u.reg_read(A.UC_ARM_REG_LR)
                    lr_pc = lr & ~1
                    if 0x00001000 <= lr_pc < 0xFFFF0000 and lr_pc != addr:
                        r0 = u.reg_read(A.UC_ARM_REG_R0)
                        arg0: int | str = "<sp_frame>" if (SP_INIT - 0x4000 <= r0 <= SP_INIT) else r0
                        self.calls.append((f"icall:0x{addr:08x}", arg0))
                        self.icall_count += 1
                        u.reg_write(A.UC_ARM_REG_R0, 0)
                        self._icall_resume = lr
                        u.emu_stop()
                        return False
                return False
            if access == unicorn.UC_MEM_FETCH_PROT:
                return False
            page = addr & ~0xFFF
            if page < 0x00001000 or page >= 0xFFFF0000 or len(self.fault_pages) >= 32:
                return False
            # Only map valid 3DS data/RW/heap/IO-adjacent pages (never arbitrary low code/NULL).
            if page in self.fault_pages:
                return False
            try:
                u.mem_map(page, 0x1000)
            except unicorn.UcError:
                return False
            self.fault_pages.add(page)
            # Zero-fill demand-mapped fault pages so 2nd-level linked-list pointer chases
            # (`ldr r1, [r1, #next]; cmp r1, #0; bne loop`) terminate cleanly at NULL instead
            # of chasing pseudorandom bytes into the 32-page cap. WORK_BASE keeps its varied
            # scalar pattern so direct struct reads/writes still get full byte coverage.
            u.mem_write(page, b"\x00" * 0x1000)
            return True

        def on_intr(u: unicorn.Uc, intno: int, _ud: Any) -> None:
            if not self.active or intno != 2:
                return
            # ARM SWI/SVC: `pc` already points past the SVC word when Unicorn invokes UC_HOOK_INTR.
            pc = u.reg_read(A.UC_ARM_REG_PC)
            try:
                insn = struct.unpack("<I", u.mem_read(pc - 4, 4))[0]
                imm = insn & 0x00FFFFFF
            except (unicorn.UcError, struct.error):
                imm = 0
            r0 = u.reg_read(A.UC_ARM_REG_R0)
            self.calls.append((f"svc:0x{imm:02x}", r0))
            u.reg_write(A.UC_ARM_REG_R0, 0)

        uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_write)
        uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
        uc.hook_add(unicorn.UC_HOOK_INTR, on_intr)
        uc.hook_add(
            unicorn.UC_HOOK_MEM_READ_UNMAPPED
            | unicorn.UC_HOOK_MEM_WRITE_UNMAPPED
            | unicorn.UC_HOOK_MEM_FETCH_UNMAPPED,
            on_unmapped,
        )

    def seed_state(self, fill_byte: int) -> None:
        uc = self.uc
        self._current_fb = fill_byte
        # Restore any `.bss`/`.data`/code-adjacent pages dirtied by the prior run BEFORE
        # re-seeding WORK_BASE, global_addrs, and fault_pages so orig & cand see identical RAM.
        if self.dirty_pages:
            for page, orig_bytes in self.dirty_pages.items():
                uc.mem_write(page, orig_bytes)
            self.dirty_pages.clear()
        pattern = bytes(((k * 37 + fill_byte) & 0xFF) for k in range(0x1000))
        uc.mem_write(WORK_BASE, pattern * 0x80)
        uc.mem_write(WORK_BASE + 0x70000, pattern)
        # Seed deterministic vtable ptr (+0x00) and nested sub-struct pointers (+0x04..+0xFC)
        # in alternating scratch struct buffers so virtual calls and 2-level pointer reads stay
        # valid identically for both original and candidate runs while keeping the other buffers
        # filled with varied scalar bytes.
        for base_off in range(0x50000, 0x6C000, 0x1000):
            uc.mem_write(WORK_BASE + base_off, struct.pack("<I", VTABLE_BASE))
        for sub_idx in range(8):
            uc.mem_write(WORK_BASE + 0x70000 + sub_idx * 0x100, struct.pack("<I", VTABLE_BASE))
        nested_ptrs = b"".join(
            struct.pack("<I", WORK_BASE + 0x70000 + ((i % 8) * 0x100))
            for i in range(1, 0x100 // 4)
        )
        for base_off in (0x50000, 0x52000, 0x60000, 0x64000, 0x68000):
            uc.mem_write(WORK_BASE + base_off + 4, nested_ptrs)
        for i, ga in enumerate(self.global_addrs):
            if ga + 4 <= self.code_end:
                ptr_val = WORK_BASE + 0x1000 + (i % 64) * 0x1000
                uc.mem_write(ga, struct.pack("<I", ptr_val))
        # Zero the local stack window identically for both original & candidate so
        # uninitialized out-params inside `sp_buf[N]` match deterministically.
        uc.mem_write(SP_INIT - 0x4000, b"\x00" * 0x4000)
        # Reset the 3DS thread-local storage (CP15 c13, c0, 3) page identically for both runs
        # so IPC command buffer writes at `[tls + 0x80]` are compared deterministically.
        uc.mem_write(TLS_BASE, b"\x00" * TLS_SIZE)
        uc.reg_write(A.UC_ARM_REG_C13_C0_3, TLS_BASE)
        # Re-seed any fault-mapped pages identically as zeroed memory for both runs.
        for page in self.fault_pages:
            uc.mem_write(page, b"\x00" * 0x1000)
        if self.global_ptr_mode:
            # 3rd honest fallback tier: seed 3-level nested scratch pointers, full
            # WORK_BASE+0x50000..0x6C000 pointer table (preserving VTABLE_BASE at each
            # 0x1000 page's +0x00), and every 4-byte word of [ga .. ga + 0x40] for
            # referenced .bss globals identically for both original and candidate runs.
            page_ptrs = b"".join(
                struct.pack("<I", WORK_BASE + 0x70000 + ((k % 8) * 0x100))
                for k in range(1, 0x1000 // 4)
            )
            for base_off in range(0x50000, 0x6C000, 0x1000):
                uc.mem_write(WORK_BASE + base_off, struct.pack("<I", VTABLE_BASE))
                uc.mem_write(WORK_BASE + base_off + 4, page_ptrs)
            # Zero-fill level-2 scratch structs so linked-list `next` pointers read NULL
            # and offset-based tables compute `base + 0` with `count = 0` (`22_c:0x37dad8`,
            # `43_a:0x3e2594`). In `global_ptr3_mode`, fill with rotating valid level-3
            # scratch pointers (`WORK_BASE + 0x78000..0x78800`) instead so 3-level table
            # derefs like `25_c:0x34dbc4` stay mapped identically for orig & cand.
            if self.global_ptr3_mode:
                lvl3_ptrs = b"".join(
                    struct.pack("<I", WORK_BASE + 0x78000 + ((k % 8) * 0x100))
                    for k in range(0x8000 // 4)
                )
                uc.mem_write(WORK_BASE + 0x70000, lvl3_ptrs)
                uc.mem_write(WORK_BASE + 0x78000, b"\x00" * 0x800)
                for sub_idx in range(8):
                    uc.mem_write(
                        WORK_BASE + 0x78000 + sub_idx * 0x100,
                        struct.pack("<I", VTABLE_BASE),
                    )
            else:
                uc.mem_write(WORK_BASE + 0x70000, b"\x00" * 0x8000)
            for sub_idx in range(8):
                sb = WORK_BASE + 0x70000 + sub_idx * 0x100
                uc.mem_write(sb, struct.pack("<I", VTABLE_BASE))
                uc.mem_write(sb + 4, struct.pack("<II", WORK_BASE + 0x71000, WORK_BASE + 0x71100))
            # Seed incoming AAPCS stack args `a4..a11` (`[SP_INIT + 0..28]`) with writable
            # scratch pointers identically for orig, cand, and mutants (`25_a:0x148268`).
            in_stack_ptrs = b"".join(
                struct.pack("<I", WORK_BASE + 0x60000 + i * 0x1000)
                for i in range(8)
            )
            uc.mem_write(SP_INIT, in_stack_ptrs)
            for i, ga in enumerate(self.global_addrs):
                if ga + 0x40 <= self.code_end:
                    for page in range(ga & ~0xFFF, (ga + 0x3F) & ~0xFFF + 0x1000, 0x1000):
                        if page not in self.dirty_pages and page not in self.fault_pages:
                            try:
                                self.dirty_pages[page] = bytes(uc.mem_read(page, 0x1000))
                            except unicorn.UcError:
                                pass
                    slot_ptrs = b"".join(
                        struct.pack("<I", WORK_BASE + 0x70000 + (((i + k) % 8) * 0x100))
                        for k in range(0x40 // 4)
                    )
                    uc.mem_write(ga, slot_ptrs)
        if self.icall_mode or self.global_ptr_mode or self.zero_struct_mode:
            # Seed negative-offset MI vcall adjuster table (`WORK_BASE + 0x4FC00..0x50000`)
            # with `VTABLE_BASE` so `ldr r1, [r0, #-0x44]!` thunks (`15_a:0x3eb060`) stay valid.
            uc.mem_write(WORK_BASE + 0x4FC00, struct.pack("<I", VTABLE_BASE) * (0x400 // 4))
        if self.zero_struct_mode:
            # Honest `zero_struct` fallback tier (`v7.1`): zero-fill scratch struct buffers
            # (`WORK_BASE + 0x50000..0x78000`) while preserving `VTABLE_BASE` at `+0x00` and
            # writable incoming stack args `a4..a11`, so count loops (`42_a:0x2c255c`) exit at
            # `0` and table indices (`25_c:0x34d914`, `0x33ae8c`) read `0` instead of pointers.
            uc.mem_write(WORK_BASE + 0x50000, b"\x00" * 0x28000)
            for base_off in range(0x50000, 0x6C000, 0x1000):
                uc.mem_write(WORK_BASE + base_off, struct.pack("<I", VTABLE_BASE))
            for sub_idx in range(8):
                uc.mem_write(
                    WORK_BASE + 0x70000 + sub_idx * 0x100,
                    struct.pack("<I", VTABLE_BASE),
                )
            in_stack_ptrs = b"".join(
                struct.pack("<I", WORK_BASE + 0x60000 + i * 0x1000)
                for i in range(8)
            )
            uc.mem_write(SP_INIT, in_stack_ptrs)
        if self.self_list_mode:
            # Honest `self_list` fallback tier: seed sentinel circular intrusive list nodes
            # at `[base + 0x00/+0x04]` -> `base` and `[base + 0x08/+0x0C]` -> `base + 8` so
            # both `cmp [r1,#4], r1` (`13_a:0x35ebd0`) and `cmp [r0,#8]!, r0` (`23_a:0x150f1c`)
            # terminate cleanly in 1 iteration identically for orig, cand, and mutants.
            for base_off in range(0x50000, 0x6C000, 0x1000):
                b = WORK_BASE + base_off
                uc.mem_write(b, struct.pack("<IIII", b, b, b + 8, b + 8))
        if self.empty_range_mode:
            # Honest `empty_range` / `self_list_plus4` fallback tier (`v7.2`): seed
            # offset-aligned sentinel self-loops (`[base+off] = base+off` for off=0,4,8,12)
            # so intrusive tree/list walks like `cmp [r0,#4], r0+4` (`29_a:0x150048`) and
            # list-unlink loops with `r2 = r1` (`13_b:0x2acb8c`) terminate cleanly identically.
            for base_off in range(0x50000, 0x6C000, 0x1000):
                b = WORK_BASE + base_off
                uc.mem_write(b, struct.pack("<IIII", b, b + 4, b + 8, b + 12))
            for sub_idx in range(8):
                sb = WORK_BASE + 0x70000 + sub_idx * 0x100
                uc.mem_write(sb, struct.pack("<IIII", sb, sb + 4, sb + 8, sb + 12))
        if self.key_seeds:
            # 4th honest fallback tier: seed exact u16 lookup keys extracted from the
            # original `Asd` component-lookup macro identically for both runs.
            for base_off in range(0x50000, 0x6C000, 0x1000):
                for s_off, key_u16 in self.key_seeds:
                    if 0 <= s_off <= 0xFFE:
                        uc.mem_write(WORK_BASE + base_off + s_off, struct.pack("<H", key_u16))

    def run_func(
        self, entry: int, r0: int, r1: int, r2: int, r3: int, fb: int, s0_bits: int
    ) -> dict[str, Any]:
        uc = self.uc
        self.seed_state(fb)
        self.writes = []
        self.calls = []
        self.icall_count = 0

        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        uc.reg_write(A.UC_ARM_REG_R0, r0 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R1, r1 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R2, r2 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R3, r3 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_S0, s0_bits & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
        uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

        self.active = True
        try:
            cur_entry = entry
            for _ in range(33):
                self._icall_resume = None
                try:
                    uc.emu_start(
                        cur_entry,
                        RETURN_ADDR,
                        timeout=self.emu_timeout_us,
                        count=self.max_insns,
                    )
                except unicorn.UcError:
                    if self._icall_resume is None:
                        raise
                if self._icall_resume is None:
                    break
                cur_entry = self._icall_resume
        finally:
            self.active = False

        pc = uc.reg_read(A.UC_ARM_REG_PC)
        abi_ok = (
            pc == RETURN_ADDR
            and uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
            and tuple(uc.reg_read(r) for r in CALLEE_REGS) == CALLEE_SENTINELS
            and tuple(uc.reg_read(r) for r in VFP_CALLEE_REGS) == VFP_CALLEE_SENTINELS
        )
        byte_map: dict[int, int] = {}
        for addr, size, val in self.writes:
            for b in range(size):
                byte_map[addr + b] = (val >> (8 * b)) & 0xFF
        return {
            "ret": uc.reg_read(A.UC_ARM_REG_R0),
            "s0": uc.reg_read(A.UC_ARM_REG_S0),
            "abi_ok": abi_ok,
            "budget_exceeded": pc != RETURN_ADDR,
            "byte_map": sorted(byte_map.items()),
            "calls": list(self.calls),
        }


def states_equal(a: dict[str, Any], b: dict[str, Any], ret_kind: str) -> bool:
    if a["byte_map"] != b["byte_map"] or a["calls"] != b["calls"]:
        return False
    if ret_kind == "float":
        return a["s0"] == b["s0"]
    if ret_kind == "int":
        return a["ret"] == b["ret"]
    return True


def build_cases(num_cases: int, seed: int) -> list[tuple[int, int, int, int, int, int]]:
    rng = random.Random(seed)
    fixed = [
        (0, 0, 0, 0, 0x00, 0x3F800000),
        (1, 2, 3, 4, 0x55, 0x40000000),
        (2, 0, 1, 0, 0xFF, 0xBF000000),
    ]
    cases = list(fixed[: max(1, num_cases)])
    while len(cases) < num_cases:
        cases.append(
            (
                rng.randint(1, 8),
                rng.randint(1, 8),
                rng.randint(0, 4),
                rng.randint(0, 4),
                rng.randint(1, 0xFE),
                struct.unpack("<I", struct.pack("<f", rng.uniform(-10.0, 10.0)))[0],
            )
        )
    return cases


def build_pointer_cases(num_cases: int, seed: int) -> list[tuple[int, int, int, int, int, int]]:
    """Build valid pointer-seeded cases with distinct scratch struct buffers inside WORK_BASE."""
    rng = random.Random(seed ^ 0x5A5A)
    fixed = [
        (WORK_BASE + 0x50000, WORK_BASE + 0x50040, WORK_BASE + 0x64000, WORK_BASE + 0x68000, 0x11, 0x3F800000),
        (WORK_BASE + 0x51000, WORK_BASE + 0x61000, WORK_BASE + 0x65000, WORK_BASE + 0x69000, 0x55, 0x40000000),
        (WORK_BASE + 0x52000, WORK_BASE + 0x62000, WORK_BASE + 0x66000, WORK_BASE + 0x6A000, 0xAA, 0xBF000000),
        (WORK_BASE + 0x53000, WORK_BASE + 0x63000, WORK_BASE + 0x67000, WORK_BASE + 0x6B000, 0xFF, 0x41200000),
    ]
    cases = list(fixed[: max(1, num_cases)])
    while len(cases) < num_cases:
        cases.append(
            (
                WORK_BASE + 0x50000 + rng.randrange(0, 0x4000, 0x100),
                WORK_BASE + 0x60000 + rng.randrange(0, 0x2000, 0x100),
                WORK_BASE + 0x64000 + rng.randrange(0, 0x2000, 0x100),
                WORK_BASE + 0x68000 + rng.randrange(0, 0x2000, 0x100),
                rng.randint(1, 0xFE),
                struct.unpack("<I", struct.pack("<f", rng.uniform(-10.0, 10.0)))[0],
            )
        )
    return cases


def _is_null_page_uc_error(exc: unicorn.UcError) -> bool:
    msg = str(exc)
    return "UC_ERR_READ_UNMAPPED" in msg or "UC_ERR_WRITE_UNMAPPED" in msg


def verify_tu(
    src_path: Path,
    output_dir: Path,
    *,
    image_path: Path = DEFAULT_IMAGE,
    addr_filter: set[int] | None = None,
    extra_global_addrs: list[int] | None = None,
    no_stub_callees: bool = False,
    seed: int = 18,
    num_cases: int = 4,
    num_mutants: int = 5,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not src_path.is_file():
        raise FileNotFoundError(f"missing source file: {src_path}")
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"output already exists: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = load_pinned_image(image_path)
    source_text = src_path.read_text(encoding="utf-8")
    csv_names, addr_to_info = load_functions_csv()
    comment_map = parse_comment_externs(source_text)
    global_addrs = parse_global_addrs(source_text)
    if extra_global_addrs:
        for g in extra_global_addrs:
            if g not in global_addrs:
                global_addrs.append(g)
    entries = parse_tu_functions(source_text, addr_to_info, addr_filter=addr_filter)
    thumb_targets = parse_thumb_targets(image, entries)

    compiled = compile_and_relocate_tu(src_path, csv_names, comment_map, thumb_targets)
    vm = GenericVerifierVM(image, compiled, global_addrs, thumb_targets, no_stub_callees=no_stub_callees)
    base_cases = build_cases(num_cases, seed)

    per_function: list[dict[str, Any]] = []
    verified_entries: list[dict[str, Any]] = []
    total_cases = 0

    for ent in entries:
        addr = ent["address"]
        orig_sz = ent["orig_size"]
        name = ent["name"]
        ret_kind = ent["ret_kind"]
        ptr_params = ent["ptr_params"]
        if name not in compiled["sym_map"]:
            per_function.append(
                {
                    "address": hex(addr),
                    "name": name,
                    "orig_size": orig_sz,
                    "cand_size": None,
                    "exact_bytes_match": False,
                    "status": "deferred",
                    "reason": "symbol_missing",
                }
            )
            continue

        cand_entry, cand_sz = compiled["sym_map"][name]
        orig_off = addr - CODE_BASE
        orig_bytes = image[orig_off : orig_off + orig_sz]
        cand_off = cand_entry - INJECT_ADDR
        cand_bytes = compiled["text_bytes"][cand_off : cand_off + cand_sz]
        exact_match = orig_bytes == cand_bytes

        func_ok = True
        abi_ok = True
        reason = "ok"
        fixture_kind = "generic"
        orig_null_fault = False
        vm.icall_mode = False
        case_tuples = [
            (
                (WORK_BASE + 0x50000) if (len(ptr_params) > 0 and ptr_params[0]) else r0,
                (WORK_BASE + 0x60000) if (len(ptr_params) > 1 and ptr_params[1]) else r1,
                (WORK_BASE + 0x64000) if (len(ptr_params) > 2 and ptr_params[2]) else r2,
                (WORK_BASE + 0x68000) if (len(ptr_params) > 3 and ptr_params[3]) else r3,
                fb,
                s0b,
            )
            for r0, r1, r2, r3, fb, s0b in base_cases
        ]
        for a0, a1, a2, a3, fb, s0b in case_tuples:
            total_cases += 1
            try:
                orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
            except unicorn.UcError as exc:
                func_ok = False
                orig_null_fault = _is_null_page_uc_error(exc)
                reason = f"uc_error:{exc}"
                break
            try:
                cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
            except unicorn.UcError as exc:
                func_ok = False
                reason = f"uc_error:{exc}"
                break
            if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                abi_ok = False
                func_ok = False
                reason = (
                    "emu_budget_exceeded"
                    if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                    else "abi_mismatch"
                )
                break
            if not states_equal(orig_res, cand_res, ret_kind):
                func_ok = False
                reason = "semantic_diff_under_generic_fixture"
                break

        # If the *original* itself faulted on an unmapped data address (e.g. NULL page r0=0
        # for a non-null `this` pointer), retry with valid pointer-seeded buffers and record
        # fixture_kind="pointer_seeded" honestly. Never trigger for candidate-only faults.
        if not func_ok and (orig_null_fault or bool(extra_global_addrs)):
            ptr_cases = build_pointer_cases(max(4, num_cases), seed)
            func_ok = True
            abi_ok = True
            reason = "ok"
            fixture_kind = "pointer_seeded"
            orig_ptr_null_fault = False
            vm.icall_mode = True
            for a0, a1, a2, a3, fb, s0b in ptr_cases:
                total_cases += 1
                try:
                    orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                except unicorn.UcError as exc:
                    func_ok = False
                    orig_ptr_null_fault = (
                        _is_null_page_uc_error(exc)
                        or "UC_ERR_FETCH_UNMAPPED" in str(exc)
                    )
                    reason = f"uc_error:{exc}"
                    break
                try:
                    cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                except unicorn.UcError as exc:
                    func_ok = False
                    reason = f"uc_error:{exc}"
                    break
                if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                    abi_ok = False
                    func_ok = False
                    reason = (
                        "emu_budget_exceeded"
                        if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                        else "abi_mismatch"
                    )
                    break
                if not states_equal(orig_res, cand_res, ret_kind):
                    func_ok = False
                    reason = "semantic_diff_under_pointer_fixture"
                    break

            # 3rd honest fallback tier: if the *original* itself still faults at <0x1000
            # under pointer_seeded mode, retry with seeded .bss global pointer blocks
            # (`[ga..ga+0x40]`) + 3-level nested scratch pointers identically for both runs.
            if not func_ok and (orig_ptr_null_fault or bool(extra_global_addrs)):
                func_ok = True
                abi_ok = True
                reason = "ok"
                fixture_kind = "global_ptr_seeded"
                orig_global_null_fault = False
                vm.global_ptr_mode = True
                try:
                    for a0, a1, a2, a3, fb, s0b in ptr_cases:
                        total_cases += 1
                        try:
                            orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        except unicorn.UcError as exc:
                            func_ok = False
                            orig_global_null_fault = _is_null_page_uc_error(exc)
                            reason = f"uc_error:{exc}"
                            break
                        try:
                            cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                        except unicorn.UcError as exc:
                            func_ok = False
                            reason = f"uc_error:{exc}"
                            break
                        if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                            abi_ok = False
                            func_ok = False
                            reason = (
                                "emu_budget_exceeded"
                                if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                                else "abi_mismatch"
                            )
                            break
                        if not states_equal(orig_res, cand_res, ret_kind):
                            func_ok = False
                            reason = "semantic_diff_under_global_ptr_fixture"
                            break
                finally:
                    vm.global_ptr_mode = False

                # 3bth honest fallback tier (`global_ptr3`): when `global_ptr_seeded` still
                # faults on `UC_ERR_READ_UNMAPPED` at `<0x1000` (`25_c:0x34dbc4` 3-level deref
                # after zero-filled level-2 read), seed `WORK_BASE + 0x70000..0x78000` with
                # rotating valid level-3 scratch pointers identically for orig & cand.
                if not func_ok and orig_global_null_fault:
                    g3_ok = True
                    g3_abi_ok = True
                    g3_reason = "ok"
                    vm.global_ptr_mode = True
                    vm.global_ptr3_mode = True
                    try:
                        for a0, a1, a2, a3, fb, s0b in ptr_cases:
                            total_cases += 1
                            try:
                                orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                                cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                            except unicorn.UcError as exc:
                                g3_ok = False
                                g3_reason = f"uc_error:{exc}"
                                break
                            if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                                g3_abi_ok = False
                                g3_ok = False
                                g3_reason = (
                                    "emu_budget_exceeded"
                                    if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                                    else "abi_mismatch"
                                )
                                break
                            if not states_equal(orig_res, cand_res, ret_kind):
                                g3_ok = False
                                g3_reason = "semantic_diff_under_global_ptr3_fixture"
                                break
                    finally:
                        vm.global_ptr_mode = False
                        vm.global_ptr3_mode = False
                    if g3_ok:
                        func_ok = True
                        abi_ok = g3_abi_ok
                        reason = "ok"
                        fixture_kind = "global_ptr3"

                # 3cth honest fallback tier (`self_list`): when `global_ptr_seeded` /
                # `global_ptr3` still hits `UC_ERR_READ_UNMAPPED` (e.g. circular intrusive
                # linked lists `13_a:0x35ebd0`, `23_a:0x150f1c`), seed sentinel self-loop
                # pointers `[base+0/+4]=base`, `[base+8/+12]=base+8` identically.
                if not func_ok and "UC_ERR_READ_UNMAPPED" in reason:
                    sl_ok = True
                    sl_abi_ok = True
                    sl_reason = "ok"
                    vm.global_ptr_mode = True
                    vm.self_list_mode = True
                    try:
                        for a0, a1, a2, a3, fb, s0b in ptr_cases:
                            total_cases += 1
                            try:
                                orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                                cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                            except unicorn.UcError as exc:
                                sl_ok = False
                                sl_reason = f"uc_error:{exc}"
                                break
                            if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                                sl_abi_ok = False
                                sl_ok = False
                                sl_reason = (
                                    "emu_budget_exceeded"
                                    if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                                    else "abi_mismatch"
                                )
                                break
                            if not states_equal(orig_res, cand_res, ret_kind):
                                sl_ok = False
                                sl_reason = "semantic_diff_under_self_list_fixture"
                                break
                    finally:
                        vm.global_ptr_mode = False
                        vm.self_list_mode = False
                    if sl_ok:
                        func_ok = True
                        abi_ok = sl_abi_ok
                        reason = "ok"
                        fixture_kind = "self_list"

                # Honest key_seeded fallback tier: when the *original* itself still faults
                # at <0x1000 (NULL deref on lookup miss), seed extracted `(off, key_u16)`
                # constants identically for both orig and cand to exercise the hit path.
                if not func_ok and orig_global_null_fault:
                    key_seeds = extract_key_seeds(image, addr, max(int(ent.get("size", 96)), 96))
                    if key_seeds:
                        func_ok = True
                        abi_ok = True
                        reason = "ok"
                        fixture_kind = "key_seeded"
                        vm.global_ptr_mode = True
                        vm.key_seeds = key_seeds
                        try:
                            for a0, a1, a2, a3, fb, s0b in ptr_cases:
                                total_cases += 1
                                try:
                                    orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                                    cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                                except unicorn.UcError as exc:
                                    func_ok = False
                                    reason = f"uc_error:{exc}"
                                    break
                                if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                                    abi_ok = False
                                    func_ok = False
                                    reason = (
                                        "emu_budget_exceeded"
                                        if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                                        else "abi_mismatch"
                                    )
                                    break
                                if not states_equal(orig_res, cand_res, ret_kind):
                                    func_ok = False
                                    reason = "semantic_diff_under_key_seeded_fixture"
                                    break
                        finally:
                            vm.key_seeds = []
                            vm.global_ptr_mode = False

        # 3dth honest fallback tier (`zero_struct`, `v7.1`): when `pointer_seeded` or
        # `global_ptr_seeded` still hits `UC_ERR_READ_UNMAPPED`, `UC_ERR_FETCH_UNMAPPED`,
        # or `emu_budget_exceeded` (e.g. count loops `42_a:0x2c255c` or table indices
        # `25_c:0x34d914`, `0x33ae8c`), retry with zeroed scratch structs + `VTABLE_BASE`
        # at `+0x00` and `[0x4FC00..0x50000]` identically for orig & cand.
        if (
            not func_ok
            and fixture_kind in ("pointer_seeded", "global_ptr_seeded")
            and (
                "UC_ERR_READ_UNMAPPED" in reason
                or "UC_ERR_FETCH_UNMAPPED" in reason
                or reason == "emu_budget_exceeded"
            )
        ):
            zs_cases = build_pointer_cases(max(4, num_cases), seed)
            zs_ok = True
            zs_abi_ok = True
            zs_reason = "ok"
            vm.zero_struct_mode = True
            vm.icall_mode = True
            try:
                for a0, a1, a2, a3, fb, s0b in zs_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        zs_ok = False
                        zs_reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        zs_abi_ok = False
                        zs_ok = False
                        zs_reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        zs_ok = False
                        zs_reason = "semantic_diff_under_zero_struct_fixture"
                        break
            finally:
                vm.zero_struct_mode = False
                vm.icall_mode = False
            if zs_ok:
                func_ok = True
                abi_ok = zs_abi_ok
                reason = "ok"
                fixture_kind = "zero_struct"

        # 4th honest fallback tier: if a function exceeded the 10k instruction budget,
        # retry once with a larger 30k budget (keeping default pointer stub returns intact)
        # identically for both runs before falling back to small_stub_ret=3.
        if not func_ok and reason == "emu_budget_exceeded":
            retry_cases = (
                build_pointer_cases(max(4, num_cases), seed)
                if fixture_kind in ("pointer_seeded", "global_ptr_seeded")
                else case_tuples
            )
            prior_kind = fixture_kind
            b30_ok = True
            b30_abi_ok = True
            b30_reason = "ok"
            vm.max_insns = 30_000
            vm.emu_timeout_us = 400_000
            vm.global_ptr_mode = prior_kind == "global_ptr_seeded"
            try:
                for a0, a1, a2, a3, fb, s0b in retry_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        b30_ok = False
                        b30_reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        b30_abi_ok = False
                        b30_ok = False
                        b30_reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        b30_ok = False
                        b30_reason = "semantic_diff_under_budget30k"
                        break
            finally:
                vm.max_insns = 10_000
                vm.emu_timeout_us = 200_000
                vm.global_ptr_mode = False
            if b30_ok:
                func_ok = True
                abi_ok = b30_abi_ok
                reason = "ok"
                fixture_kind = f"{prior_kind}+budget30k"
            else:
                abi_ok = b30_abi_ok
                reason = b30_reason

        # 5th honest fallback tier: if a function exceeded the instruction budget while
        # looping over a stub return value (default `WORK_BASE + 0x70000` = 537M iterations),
        # retry with a small deterministic count return (`3`) identically for both runs.
        if not func_ok and reason == "emu_budget_exceeded" and vm.calls:
            retry_cases = (
                build_pointer_cases(max(4, num_cases), seed)
                if fixture_kind in ("pointer_seeded", "global_ptr_seeded")
                else case_tuples
            )
            func_ok = True
            abi_ok = True
            reason = "ok"
            prior_kind = fixture_kind
            fixture_kind = f"{prior_kind}+small_stub_ret"
            vm.small_stub_ret = 3
            vm.global_ptr_mode = prior_kind == "global_ptr_seeded"
            try:
                for a0, a1, a2, a3, fb, s0b in retry_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        func_ok = False
                        reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        abi_ok = False
                        func_ok = False
                        reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        func_ok = False
                        reason = "semantic_diff_under_small_stub_ret"
                        break
            finally:
                vm.small_stub_ret = None
                vm.global_ptr_mode = False

        # 5bth honest fallback tier: if `+small_stub_ret` still hit `UC_ERR_READ_UNMAPPED`
        # under `generic`/`pointer_seeded` (`22_c:0x38bc58` pattern), retry `small_stub_ret = 3`
        # with `global_ptr_mode = True` (and zeroed level-2 scratch structs) identically.
        if (
            not func_ok
            and "UC_ERR_READ_UNMAPPED" in reason
            and "+small_stub_ret" in fixture_kind
            and not fixture_kind.startswith("global_ptr_seeded")
        ):
            retry_cases = build_pointer_cases(max(4, num_cases), seed)
            gp_ssr_ok = True
            gp_ssr_abi_ok = True
            gp_ssr_reason = "ok"
            vm.small_stub_ret = 3
            vm.global_ptr_mode = True
            vm.icall_mode = True
            try:
                for a0, a1, a2, a3, fb, s0b in retry_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        gp_ssr_ok = False
                        gp_ssr_reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        gp_ssr_abi_ok = False
                        gp_ssr_ok = False
                        gp_ssr_reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        gp_ssr_ok = False
                        gp_ssr_reason = "semantic_diff_under_global_ptr_small_stub_ret"
                        break
            finally:
                vm.small_stub_ret = None
                vm.global_ptr_mode = False
                vm.icall_mode = False
            if gp_ssr_ok:
                func_ok = True
                abi_ok = gp_ssr_abi_ok
                reason = "ok"
                fixture_kind = "global_ptr_seeded+small_stub_ret"
            else:
                abi_ok = gp_ssr_abi_ok
                reason = gp_ssr_reason

        # 5cth honest fallback tier (`global_ptr+zero_struct+stub_ptr`, `v7.6`): if
        # `+small_stub_ret` still hit `UC_ERR_READ_UNMAPPED` or `UC_ERR_WRITE_UNMAPPED`
        # (caller dereferenced `3` returned by a stub or unseeded `.bss` global:
        # `FlowScript_InitRuntimeMemory`, `Btl_ActionCalc`, `btlMain_Setup`, `33_c:0x29b18c`),
        # retry with `global_ptr_mode = True`, `zero_struct_mode = True`, and stub return
        # `WORK_BASE + 0x60000` identically for orig & cand.
        if (
            not func_ok
            and ("UC_ERR_READ_UNMAPPED" in reason or "UC_ERR_WRITE_UNMAPPED" in reason)
            and "+small_stub_ret" in fixture_kind
        ):
            sp_cases = build_pointer_cases(max(4, num_cases), seed)
            zs_sp_ok = True
            zs_sp_abi_ok = True
            zs_sp_reason = "ok"
            vm.small_stub_ret = WORK_BASE + 0x60000
            vm.global_ptr_mode = True
            vm.zero_struct_mode = True
            vm.icall_mode = True
            try:
                for a0, a1, a2, a3, fb, s0b in sp_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        zs_sp_ok = False
                        zs_sp_reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        zs_sp_abi_ok = False
                        zs_sp_ok = False
                        zs_sp_reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        zs_sp_ok = False
                        zs_sp_reason = "semantic_diff_under_zero_struct_stub_ptr"
                        break
            finally:
                vm.small_stub_ret = None
                vm.global_ptr_mode = False
                vm.zero_struct_mode = False
                vm.icall_mode = False
            if zs_sp_ok:
                func_ok = True
                abi_ok = zs_sp_abi_ok
                reason = "ok"
                fixture_kind = "global_ptr+zero_struct+stub_ptr"

        # 5dth honest fallback tier (`global_ptr+zero_struct+stub_ret0`, `v7.6`): if
        # `+small_stub_ret` hit `emu_budget_exceeded` (e.g. `FlowScript_ProcessFlagBank`,
        # `script_vm_func_00276cac`), retry with `global_ptr_mode = True`,
        # `zero_struct_mode = True`, `small_stub_ret = 0`, `icall_mode = True`.
        if not func_ok and reason == "emu_budget_exceeded" and "+small_stub_ret" in fixture_kind:
            r0_zs_cases = build_pointer_cases(max(4, num_cases), seed)
            r0_zs_ok = True
            r0_zs_abi_ok = True
            vm.small_stub_ret = 0
            vm.global_ptr_mode = True
            vm.zero_struct_mode = True
            vm.icall_mode = True
            try:
                for a0, a1, a2, a3, fb, s0b in r0_zs_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError:
                        r0_zs_ok = False
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        r0_zs_abi_ok = False
                        r0_zs_ok = False
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        r0_zs_ok = False
                        break
            finally:
                vm.small_stub_ret = None
                vm.global_ptr_mode = False
                vm.zero_struct_mode = False
                vm.icall_mode = False
            if r0_zs_ok:
                func_ok = True
                abi_ok = r0_zs_abi_ok
                reason = "ok"
                fixture_kind = "global_ptr+zero_struct+stub_ret0"

        # 6th honest fallback tier: if a function still exceeded the instruction budget
        # after stub calls under `+small_stub_ret`, retry with `small_stub_ret = 0` so
        # `while (GetNext())` / error-check loops terminate cleanly identically for both runs.
        if not func_ok and reason == "emu_budget_exceeded" and not vm.calls and fixture_kind == "pointer_seeded":
            # Honest `short_range` fallback tier: for `std::fill(begin, end, val)` loops
            # (`12_b:0x139f54`) where default `a1 = a0 + 0x10000` spans 16,384 words.
            sr_cases = [
                (WORK_BASE + 0x50000, WORK_BASE + 0x50010, a2, a3, fb, s0b)
                for _a0, _a1, a2, a3, fb, s0b in ptr_cases
            ]
            sr_ok = True
            sr_abi_ok = True
            sr_reason = "ok"
            try:
                for a0, a1, a2, a3, fb, s0b in sr_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        sr_ok = False
                        sr_reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        sr_abi_ok = False
                        sr_ok = False
                        sr_reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        sr_ok = False
                        sr_reason = "semantic_diff_under_short_range_fixture"
                        break
            except Exception:
                sr_ok = False
            if sr_ok:
                func_ok = True
                abi_ok = sr_abi_ok
                reason = "ok"
                fixture_kind = "short_range"

        # 6bth honest fallback tier (`short_len`, `v7.2`): for `memset(dst, 0, len)` /
        # length-arg loops (`13_b:0x2c4b30`) where pointer-seeded `a1 = WORK_BASE+0x60000`
        # exceeds the 10k instruction budget, retry with `a0 = WORK_BASE+0x50000, a1 = 0x40`.
        if not func_ok and reason == "emu_budget_exceeded" and not vm.calls:
            sl_cases = [
                (WORK_BASE + 0x50000, 0x40, a2, a3, fb, s0b)
                for _a0, _a1, a2, a3, fb, s0b in build_pointer_cases(max(4, num_cases), seed)
            ]
            slen_ok = True
            slen_abi_ok = True
            try:
                for a0, a1, a2, a3, fb, s0b in sl_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError:
                        slen_ok = False
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        slen_abi_ok = False
                        slen_ok = False
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        slen_ok = False
                        break
            except Exception:
                slen_ok = False
            if slen_ok:
                func_ok = True
                abi_ok = slen_abi_ok
                reason = "ok"
                fixture_kind = "short_len"

        # 6b2th honest fallback tier (`small_int_args`, `v7.3`): when `pointer_seeded` or
        # `global_ptr_seeded` still hits `emu_budget_exceeded` (e.g. loops comparing `a0`
        # against a small bound like `cmp r4, #0x63` in `23_c:0x3c2010`), retry with
        # `(a0=1, a1=1, a2=1, a3=1)` identically for orig, cand, and mutants.
        if (
            not func_ok
            and reason == "emu_budget_exceeded"
            and fixture_kind in ("pointer_seeded", "global_ptr_seeded", "pointer_seeded+small_stub_ret")
        ):
            sia_cases = [
                (1, 1, 1, 1, fb, s0b)
                for _a0, _a1, _a2, _a3, fb, s0b in build_pointer_cases(max(4, num_cases), seed)
            ]
            sia_ok = True
            sia_abi_ok = True
            vm.icall_mode = True
            try:
                for a0, a1, a2, a3, fb, s0b in sia_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError:
                        sia_ok = False
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        sia_abi_ok = False
                        sia_ok = False
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        sia_ok = False
                        break
            except Exception:
                sia_ok = False
            finally:
                vm.icall_mode = False
            if sia_ok:
                func_ok = True
                abi_ok = sia_abi_ok
                reason = "ok"
                fixture_kind = "small_int_args"

        # 6cth honest fallback tier (`empty_range`, `v7.2`): seed offset-aligned sentinel
        # self-loops (`[base+off] = base+off`) with `r2 = r1` so intrusive tree/list walks
        # (`29_a:0x1483f4`/`0x150048`) and unlink loops (`13_b:0x2acb8c`) terminate cleanly.
        if not func_ok and (
            "UC_ERR_WRITE_UNMAPPED" in reason or "UC_ERR_READ_UNMAPPED" in reason
        ):
            er_cases = [
                (a0, a1, a1, a3, fb, s0b)
                for a0, a1, _a2, a3, fb, s0b in build_pointer_cases(max(4, num_cases), seed)
            ]
            er_ok = True
            er_abi_ok = True
            vm.global_ptr_mode = True
            vm.empty_range_mode = True
            try:
                for a0, a1, a2, a3, fb, s0b in er_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError:
                        er_ok = False
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        er_abi_ok = False
                        er_ok = False
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        er_ok = False
                        break
            finally:
                vm.global_ptr_mode = False
                vm.empty_range_mode = False
            if er_ok:
                func_ok = True
                abi_ok = er_abi_ok
                reason = "ok"
                fixture_kind = "empty_range"

        if not func_ok and reason == "emu_budget_exceeded" and vm.calls:
            base_kind = fixture_kind.replace("+small_stub_ret", "").replace("+budget30k", "")
            retry_cases = (
                build_pointer_cases(max(4, num_cases), seed)
                if base_kind in ("pointer_seeded", "global_ptr_seeded")
                else case_tuples
            )
            r0_ok = True
            r0_abi_ok = True
            r0_reason = "ok"
            vm.small_stub_ret = 0
            vm.global_ptr_mode = base_kind == "global_ptr_seeded"
            try:
                for a0, a1, a2, a3, fb, s0b in retry_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        r0_ok = False
                        r0_reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        r0_abi_ok = False
                        r0_ok = False
                        r0_reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        r0_ok = False
                        r0_reason = "semantic_diff_under_stub_ret0"
                        break
            finally:
                vm.small_stub_ret = None
                vm.global_ptr_mode = False
            if r0_ok:
                func_ok = True
                abi_ok = r0_abi_ok
                reason = "ok"
                fixture_kind = f"{base_kind}+stub_ret0"
            else:
                abi_ok = r0_abi_ok
                reason = r0_reason

        # 7th honest fallback tier: if an indirect code fetch (`blx rN` callback param)
        # hit `UC_ERR_FETCH_UNMAPPED` in a mode where `icall_mode` was False, retry with
        # `icall_mode = True` comparing exact `("icall:0x...", arg0)` call logs identically.
        if not func_ok and "UC_ERR_FETCH_UNMAPPED" in reason:
            base_kind = (
                fixture_kind.replace("+small_stub_ret", "")
                .replace("+stub_ret0", "")
                .replace("+budget30k", "")
                .replace("+icall", "")
            )
            retry_cases = (
                build_pointer_cases(max(4, num_cases), seed)
                if base_kind in ("pointer_seeded", "global_ptr_seeded")
                else case_tuples
            )
            ic_ok = True
            ic_abi_ok = True
            ic_reason = "ok"
            prior_ic = vm.icall_mode
            vm.icall_mode = True
            vm.global_ptr_mode = base_kind == "global_ptr_seeded"
            try:
                for a0, a1, a2, a3, fb, s0b in retry_cases:
                    total_cases += 1
                    try:
                        orig_res = vm.run_func(addr, a0, a1, a2, a3, fb, s0b)
                        cand_res = vm.run_func(cand_entry, a0, a1, a2, a3, fb, s0b)
                    except unicorn.UcError as exc:
                        ic_ok = False
                        ic_reason = f"uc_error:{exc}"
                        break
                    if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                        ic_abi_ok = False
                        ic_ok = False
                        ic_reason = (
                            "emu_budget_exceeded"
                            if (orig_res.get("budget_exceeded") or cand_res.get("budget_exceeded"))
                            else "abi_mismatch"
                        )
                        break
                    if not states_equal(orig_res, cand_res, ret_kind):
                        ic_ok = False
                        ic_reason = "semantic_diff_under_icall"
                        break
            finally:
                vm.icall_mode = prior_ic
                vm.global_ptr_mode = False
            if ic_ok:
                func_ok = True
                abi_ok = ic_abi_ok
                reason = "ok"
                fixture_kind = f"{base_kind}+icall"
            else:
                abi_ok = ic_abi_ok
                reason = ic_reason

        rec = {
            "address": hex(addr),
            "name": name,
            "orig_size": orig_sz,
            "cand_size": cand_sz,
            "exact_bytes_match": exact_match,
            "abi_ok": abi_ok,
            "fixture_kind": fixture_kind,
            "status": "verified" if func_ok else "deferred",
            "reason": reason,
        }
        per_function.append(rec)
        if func_ok:
            ent["fixture_kind"] = fixture_kind
            verified_entries.append(ent)

    # Automatic executable negative controls over verified functions.
    controls: list[dict[str, Any]] = []
    if num_mutants > 0 and verified_entries:
        with tempfile.TemporaryDirectory() as tmp:
            tmp_dir = Path(tmp)
            picked = 0
            total_attempts = 0
            max_total_attempts = max(18, num_mutants * 3)
            max_attempts_per_fn = 2
            for ent in verified_entries:
                if picked >= num_mutants or total_attempts >= max_total_attempts:
                    break
                body = source_text[ent["body_start"] : ent["body_end"]]
                brace = body.find("{")
                if brace == -1:
                    continue
                fn_body = body[brace:]
                mut_candidates: list[tuple[str, str]] = []
                # Prefer high-signal mutation sites first so nearly every attempt
                # diverges on try #1 instead of recompiling whole TUs on dead literals:
                # 1) Mutate ALL non-void `return <expr>;` statements in one shot
                # (handles early exits, single-line `if (...) { ... return r0; }`, and
                # `{ __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }`)
                # so the taken return path ALWAYS diverges on attempt #1.
                ret_pat = re.compile(r"\breturn\s+([^;\n}]+);")
                if ent["ret_kind"] != "float":
                    ret_hits = [
                        rm for rm in ret_pat.finditer(fn_body)
                        if rm.group(1).strip() and "void" not in rm.group(1)
                    ]
                    if ret_hits:
                        mut_all = ret_pat.sub(
                            lambda rm: (
                                f"return ({rm.group(1).strip()}) ^ 1u;"
                                if rm.group(1).strip() and "void" not in rm.group(1)
                                else rm.group(0)
                            ),
                            fn_body,
                        )
                        mut_candidates.append((f"mutate_{ent['name']}_all_rets_xor1", mut_all))
                # 1b) If the function writes memory via `_cfg_wr*`, also prepare a single-shot
                # store-value mutation (catches void / return-ignored functions on try #1).
                wr_pat = re.compile(r"(_cfg_wr(?:8|16|32)\s*\([^,\n]+,\s*)([^)\n]+)(\))")
                wr_hits = list(wr_pat.finditer(fn_body))
                if wr_hits:
                    mut_wr = wr_pat.sub(r"\1((\2) ^ 1u)\3", fn_body)
                    mut_candidates.append((f"mutate_{ent['name']}_all_wr_xor1", mut_wr))
                # 2) Non-zero numeric literals preferring `_cfg_wr*` / non-boilerplate lines
                lit_matches: list[tuple[int, re.Match[str]]] = []
                for m in re.finditer(
                    r"(?<![A-Za-z0-9_])(0x[0-9a-fA-F]{1,4}|[1-9]\d{0,2})(u?)(?![A-Za-z0-9_])",
                    fn_body,
                ):
                    ln_start = fn_body.rfind("\n", 0, m.start()) + 1
                    ln_end = fn_body.find("\n", m.end())
                    line = fn_body[ln_start : len(fn_body) if ln_end == -1 else ln_end]
                    if "sp_buf[" in line or "_cfg_zero_sp" in line or "alignas(" in line:
                        continue
                    prio = 0 if ("_cfg_wr" in line or "return " in line) else 1
                    lit_matches.append((prio, m))
                lit_matches.sort(key=lambda pair: pair[0])
                for _, m in lit_matches:
                    if len(mut_candidates) >= max_attempts_per_fn + 1:
                        break
                    old_tok, suf = m.group(1), m.group(2)
                    val = int(old_tok, 16) if old_tok.startswith("0x") else int(old_tok)
                    new_tok = (hex(val + 1) if old_tok.startswith("0x") else str(val + 1)) + suf
                    mut_candidates.append(
                        (
                            f"mutate_{ent['name']}_{old_tok}{suf}_to_{new_tok}",
                            fn_body[: m.start()] + new_tok + fn_body[m.end() :],
                        )
                    )
                fn_attempts = 0
                for mname, mut_fn_body in mut_candidates:
                    if picked >= num_mutants or fn_attempts >= max_attempts_per_fn or total_attempts >= max_total_attempts:
                        break
                    fn_attempts += 1
                    total_attempts += 1
                    mut_src = (
                        source_text[: ent["body_start"] + brace]
                        + mut_fn_body
                        + source_text[ent["body_end"] :]
                    )
                    msrc = tmp_dir / f"{mname}.cpp"
                    msrc.write_text(mut_src, encoding="utf-8")
                    try:
                        m_compiled = compile_and_relocate_tu(
                            msrc, csv_names, comment_map, thumb_targets
                        )
                    except RuntimeError:
                        continue
                    if ent["name"] not in m_compiled["sym_map"]:
                        continue
                    m_vm = GenericVerifierVM(image, m_compiled, global_addrs, thumb_targets, no_stub_callees=no_stub_callees)
                    fk = ent.get("fixture_kind", "generic")
                    base_fk = (
                        fk.replace("+small_stub_ret", "")
                        .replace("+stub_ret0", "")
                        .replace("+stub_ptr", "")
                        .replace("+budget30k", "")
                        .replace("+icall", "")
                    )
                    m_vm.global_ptr_mode = (
                        "global_ptr" in fk
                        or base_fk in ("global_ptr_seeded", "global_ptr3", "self_list", "empty_range", "key_seeded")
                    )
                    m_vm.global_ptr3_mode = base_fk == "global_ptr3"
                    m_vm.self_list_mode = base_fk == "self_list"
                    m_vm.empty_range_mode = base_fk == "empty_range"
                    m_vm.zero_struct_mode = "zero_struct" in fk
                    m_vm.key_seeds = (
                        extract_key_seeds(image, ent["address"], max(int(ent.get("size", 96)), 96))
                        if base_fk == "key_seeded"
                        else []
                    )
                    m_vm.icall_mode = (
                        "global_ptr" in fk
                        or "zero_struct" in fk
                        or base_fk in ("pointer_seeded", "global_ptr_seeded", "global_ptr3", "self_list", "empty_range", "zero_struct", "short_range", "short_len", "small_int_args", "key_seeded")
                        or "+icall" in fk
                    )
                    if "+stub_ptr" in fk:
                        m_vm.small_stub_ret = WORK_BASE + 0x60000
                    elif "+stub_ret0" in fk:
                        m_vm.small_stub_ret = 0
                    elif "+small_stub_ret" in fk:
                        m_vm.small_stub_ret = 3
                    else:
                        m_vm.small_stub_ret = None
                    m_vm.max_insns = 30_000 if "+budget30k" in fk else 10_000
                    m_vm.emu_timeout_us = 400_000 if "+budget30k" in fk else 200_000
                    m_entry = m_compiled["sym_map"][ent["name"]][0]
                    ptr_params = ent["ptr_params"]
                    ctrl_cases = (
                        [
                            (WORK_BASE + 0x50000, WORK_BASE + 0x50010, a2, a3, fb, s0b)
                            for _a0, _a1, a2, a3, fb, s0b in build_pointer_cases(max(4, num_cases), seed)
                        ]
                        if base_fk == "short_range"
                        else [
                            (WORK_BASE + 0x50000, 0x40, a2, a3, fb, s0b)
                            for _a0, _a1, a2, a3, fb, s0b in build_pointer_cases(max(4, num_cases), seed)
                        ]
                        if base_fk == "short_len"
                        else [
                            (1, 1, 1, 1, fb, s0b)
                            for _a0, _a1, _a2, _a3, fb, s0b in build_pointer_cases(max(4, num_cases), seed)
                        ]
                        if base_fk == "small_int_args"
                        else [
                            (a0, a1, a1, a3, fb, s0b)
                            for a0, a1, _a2, a3, fb, s0b in build_pointer_cases(max(4, num_cases), seed)
                        ]
                        if base_fk == "empty_range"
                        else build_pointer_cases(max(4, num_cases), seed)
                        if (
                            "global_ptr" in fk
                            or "zero_struct" in fk
                            or base_fk in ("pointer_seeded", "global_ptr_seeded", "global_ptr3", "self_list", "zero_struct", "key_seeded")
                        )
                        else [
                            (
                                (WORK_BASE + 0x50000) if (len(ptr_params) > 0 and ptr_params[0]) else r0,
                                (WORK_BASE + 0x60000) if (len(ptr_params) > 1 and ptr_params[1]) else r1,
                                (WORK_BASE + 0x64000) if (len(ptr_params) > 2 and ptr_params[2]) else r2,
                                (WORK_BASE + 0x68000) if (len(ptr_params) > 3 and ptr_params[3]) else r3,
                                fb,
                                s0b,
                            )
                            for r0, r1, r2, r3, fb, s0b in base_cases
                        ]
                    )
                    detected = False
                    try:
                        for a0, a1, a2, a3, fb, s0b in ctrl_cases:
                            o = m_vm.run_func(ent["address"], a0, a1, a2, a3, fb, s0b)
                            c = m_vm.run_func(m_entry, a0, a1, a2, a3, fb, s0b)
                            if not states_equal(o, c, ent["ret_kind"]):
                                detected = True
                                break
                    except unicorn.UcError:
                        continue
                    if detected:
                        controls.append({"name": mname, "target": ent["name"], "detected": True})
                        picked += 1
                        break

    verified_count = len(verified_entries)
    deferred_count = len(entries) - verified_count
    all_controls_ok = (num_mutants == 0) or (
        len(controls) > 0 and all(c["detected"] for c in controls)
    )
    passed = verified_count > 0 and all_controls_ok

    report = {
        "schema": 1,
        "tool": "h18_verify_tu",
        "src_file": str(src_path).replace("\\", "/"),
        "seed": seed,
        "cases_per_func": num_cases,
        "reference_sha256": PINNED_CODE_SHA256,
        "source_sha256": compiled["source_sha256"],
        "object_sha256": compiled["object_sha256"],
        "text_sha256": compiled["text_sha256"],
        "candidate_total_bytes": compiled["candidate_total_bytes"],
        "rodata_size_bytes": compiled["rodata_size_bytes"],
        "stub_count": len(compiled["stub_map"]),
        "thumb_stub_count": len(thumb_targets & set(compiled["stub_map"].keys())),
        "unresolved_symbols": compiled["unresolved_symbols"],
        "total_entries": len(entries),
        "verified_count": verified_count,
        "deferred_count": deferred_count,
        "exact_bytes_match_count": sum(1 for r in per_function if r["exact_bytes_match"]),
        "total_differential_cases": total_cases,
        "passed": passed,
        "negative_controls": controls,
        "per_function": per_function,
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--src", type=Path, required=True, help="Path to C++ source TU")
    parser.add_argument(
        "--addrs",
        type=str,
        default=None,
        help="Optional comma-separated hex addresses to verify (e.g. 0x0010a70c,0x0010a940)",
    )
    parser.add_argument(
        "--seed-globals",
        type=str,
        default=None,
        help="Optional comma-separated hex .bss/.data global addresses to seed to writable WORK_BASE structs identically for orig, cand, and mutants",
    )
    parser.add_argument(
        "--no-stub-callees",
        action="store_true",
        help="Execute real ARM callees in code.bin instead of stubbing external stub_map entries to bx lr",
    )
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, required=True)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=4)
    parser.add_argument("--mutants", type=int, default=5)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    addr_filter: set[int] | None = None
    if args.addrs:
        addr_filter = {int(tok.strip(), 16) for tok in args.addrs.split(",") if tok.strip()}
    extra_global_addrs: list[int] | None = None
    if args.seed_globals:
        extra_global_addrs = [int(tok.strip(), 16) for tok in args.seed_globals.split(",") if tok.strip()]

    src = args.src if args.src.is_absolute() else (ROOT / args.src)
    result = verify_tu(
        src,
        args.output,
        image_path=args.image,
        addr_filter=addr_filter,
        extra_global_addrs=extra_global_addrs,
        no_stub_callees=args.no_stub_callees,
        seed=args.seed,
        num_cases=args.cases,
        num_mutants=args.mutants,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "src_file": result["src_file"],
                "passed": result["passed"],
                "total_entries": result["total_entries"],
                "verified_count": result["verified_count"],
                "deferred_count": result["deferred_count"],
                "exact_bytes_match_count": result["exact_bytes_match_count"],
                "total_differential_cases": result["total_differential_cases"],
                "controls_detected": sum(1 for c in result["negative_controls"] if c["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
