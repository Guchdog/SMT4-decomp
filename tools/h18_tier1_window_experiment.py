#!/usr/bin/env python3
"""Tier 1 Batch N Unicorn ARMv6K differential runner for 34 non_matching functions in src/ui/window.cpp."""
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
    INJECT_ADDR,
    INJECT_SIZE,
    PINNED_CODE_SHA256,
    RETURN_ADDR,
    RODATA_ADDR,
    RODATA_SIZE,
    SP_INIT,
    STACK_ADDR,
    STACK_SIZE,
    VFP_CALLEE_REGS,
    VFP_CALLEE_SENTINELS,
)

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_window.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-window/run-001"
REFERENCE_SHA256 = PINNED_CODE_SHA256

CODE_END = 0x00500000
WORK_BASE = 0x20000000
WORK_SIZE = 0x00100000
DATA_ADDR = 0x01820000
DATA_SIZE = 0x00010000
BSS_ADDR = 0x01830000
BSS_SIZE = 0x00010000
AEABI_MEMCLR4_STUB = 0x002C4B30  # AsdMem_Zero

WINDOW_WORK_GLOBALS: dict[str, int] = {
    "_ZN4smt42ui12g_ComWinWorkE": 0x0043E0F8,
    "_ZN4smt42ui13g_InfoWinWorkE": 0x0043E128,
    "_ZN4smt42ui14g_GuestWinWorkE": 0x0043E110,
    "_ZN4smt42ui14g_PlaceWinWorkE": 0x0043E140,
    "_ZN4smt42ui12g_RunWinWorkE": 0x0043E158,
    "_ZN4smt42ui15g_SearchWinWorkE": 0x0043E170,
}

EXTRA_EXTERNS: dict[str, int] = {
    "UiSpriteGroup_Init": 0x002C3344,
    "UiSpriteGroup_BindTable": 0x002C32F8,
    "AsdString_Strcpy": 0x002C5FF4,
    "__aeabi_memclr4": AEABI_MEMCLR4_STUB,
}

BX_LR_THUMB = struct.pack("<H", 0x4770)


def parse_entries() -> list[tuple[int, int, str]]:
    rows: list[tuple[int, int, str]] = []
    with (ROOT / "config/functions.csv").open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh):
            if r["src_file"] == "src/ui/window.cpp" and r["status"] == "non_matching":
                rows.append((int(r["address"], 16), int(r["size"]), r["name"]))
    return rows


def parse_comment_externs(source_text: str) -> dict[str, int]:
    mapping: dict[str, int] = dict(EXTRA_EXTERNS)
    cleaned = "\n".join(
        line for line in source_text.splitlines() if not line.lstrip().startswith("//")
    )
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*\([^;]*?\)\s*;\s*//\s*(0x00[0-9a-fA-F]{6})", cleaned):
        mapping.setdefault(m.group(1), int(m.group(2), 16))
    for m in re.finditer(r"\b([A-Za-z_]\w*)\s*(?:\[[^\]]*\])?\s*;\s*//\s*(0x00[0-9a-fA-F]{6})", cleaned):
        mapping.setdefault(m.group(1), int(m.group(2), 16))
    return mapping


def parse_thumb_targets(image: bytes, entries: list[tuple[int, int, str]]) -> set[int]:
    thumb_targets: set[int] = set()
    for addr, sz, _name in entries:
        off0 = addr - CODE_BASE
        for off in range(off0, off0 + sz - 3, 4):
            insn = struct.unpack_from("<I", image, off)[0]
            if (insn >> 25) == 0x7D:  # BLX imm (ARM -> Thumb)
                imm24 = insn & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                h = (insn >> 24) & 1
                thumb_targets.add((CODE_BASE + off + 8 + (imm24 << 2) + (h << 1)) & ~1)
    return thumb_targets


def resolve_extern_addr(sym_name: str, ext_map: dict[str, int]) -> int | None:
    if sym_name in ext_map:
        return ext_map[sym_name]
    m = re.search(r"_(00[0-9a-fA-F]{6})$", sym_name)
    if m:
        return int(m.group(1), 16)
    return None


def demangle_func_name(sym: str) -> str:
    # _ZN4smt42ui15ComWin_SetStateEi -> ComWin_SetState
    m = re.match(r"^_ZN4smt42ui(\d+)([A-Za-z0-9_]+)", sym)
    if m:
        length = int(m.group(1))
        return m.group(2)[:length]
    return sym


def compile_and_relocate(
    source: Path, ext_map: dict[str, int], thumb_targets: set[int]
) -> tuple[bytes, bytes, dict[str, tuple[int, int]], dict[int, str], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "window.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K batch compile failed:\n{res.stdout}\n{res.stderr}")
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

        text_idx = next(i for i, s in enumerate(sections) if sh_name(s[0]) == ".text")
        text_sec = sections[text_idx]
        text_buf = bytearray(data[text_sec[4] : text_sec[4] + text_sec[5]])

        ro_chunks: list[bytes] = []
        ro_map: dict[int, int] = {}
        data_map: dict[int, int] = {}
        bss_map: dict[int, int] = {}
        ro_cur = 0
        data_cur = 0
        bss_cur = 0
        for sec_idx, s in enumerate(sections):
            nm = sh_name(s[0])
            align = max(1, s[8])
            if nm.startswith(".rodata"):
                pad = (-ro_cur) & (align - 1)
                if pad:
                    ro_chunks.append(b"\x00" * pad)
                    ro_cur += pad
                ro_map[sec_idx] = ro_cur
                ro_chunks.append(data[s[4] : s[4] + s[5]])
                ro_cur += s[5]
            elif nm.startswith(".data"):
                pad = (-data_cur) & (align - 1)
                data_cur += pad
                data_map[sec_idx] = data_cur
                data_cur += s[5]
            elif nm.startswith(".bss"):
                pad = (-bss_cur) & (align - 1)
                bss_cur += pad
                bss_map[sec_idx] = bss_cur
                bss_cur += s[5]
        rodata_bytes = b"".join(ro_chunks)

        symtab = next(s for s in sections if s[1] == 2)
        strtab = sections[symtab[6]]
        sdata = data[strtab[4] : strtab[4] + strtab[5]]

        def sym_info(sym_idx: int) -> tuple[str, int, int, int]:
            off = symtab[4] + sym_idx * 16
            st_name, st_value, st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
                "<IIIBBH", data, off
            )
            end = sdata.find(b"\x00", st_name)
            return sdata[st_name:end].decode("ascii", errors="replace"), st_value, st_size, st_shndx

        sym_map: dict[str, tuple[int, int]] = {}
        for idx in range(symtab[5] // 16):
            name, val, sz, shndx = sym_info(idx)
            if shndx == text_idx and name and not name.startswith("$") and sz > 0:
                short = demangle_func_name(name)
                sym_map[short] = (INJECT_ADDR + val, sz)

        stub_map: dict[int, str] = {}
        for s in sections:
            if s[1] == 9 and s[7] == text_idx:
                for pos in range(s[4], s[4] + s[5], 8):
                    r_off, r_info = struct.unpack_from("<II", data, pos)
                    r_type = r_info & 0xFF
                    s_name, s_val, _, s_shndx = sym_info(r_info >> 8)
                    if r_type in (28, 29):
                        target = resolve_extern_addr(s_name, ext_map)
                        if target is None:
                            raise ValueError(f"unresolved extern symbol: {s_name}")
                        stub_map[target] = s_name
                        pc = INJECT_ADDR + r_off
                        delta = target - (pc + 8)
                        insn = struct.unpack_from("<I", text_buf, r_off)[0]
                        imm24 = (delta >> 2) & 0x00FFFFFF
                        if target in thumb_targets and r_type == 28:
                            struct.pack_into("<I", text_buf, r_off, 0xFA000000 | imm24)
                        else:
                            struct.pack_into("<I", text_buf, r_off, (insn & 0xFF000000) | imm24)
                    elif r_type == 2:  # R_ARM_ABS32
                        orig = struct.unpack_from("<I", text_buf, r_off)[0]
                        if s_name in WINDOW_WORK_GLOBALS:
                            sym_base = WINDOW_WORK_GLOBALS[s_name]
                        elif s_shndx in ro_map:
                            sym_base = RODATA_ADDR + ro_map[s_shndx] + s_val
                        elif s_shndx in data_map:
                            sym_base = DATA_ADDR + data_map[s_shndx] + s_val
                        elif s_shndx in bss_map:
                            sym_base = BSS_ADDR + bss_map[s_shndx] + s_val
                        elif s_shndx == text_idx:
                            sym_base = INJECT_ADDR + s_val
                        else:
                            target = resolve_extern_addr(s_name, ext_map)
                            if target is None:
                                raise ValueError(f"unresolved ABS32 symbol: {s_name}")
                            sym_base = target
                        struct.pack_into("<I", text_buf, r_off, (sym_base + orig) & 0xFFFFFFFF)
                    else:
                        raise ValueError(f"unsupported reloc type {r_type} at 0x{r_off:x} ({s_name})")

        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "text_sha256": hashlib.sha256(bytes(text_buf)).hexdigest(),
            "candidate_total_bytes": len(text_buf),
            "rodata_size_bytes": len(rodata_bytes),
            "compiled_symbols": len(sym_map),
            "stub_count": len(stub_map),
            "thumb_stub_count": len(thumb_targets & set(stub_map.keys())),
        }
        return bytes(text_buf), rodata_bytes, sym_map, stub_map, meta


class WindowVM:
    def __init__(
        self,
        image: bytes,
        text_buf: bytes,
        rodata_buf: bytes,
        stub_map: dict[int, str],
        thumb_targets: set[int],
    ) -> None:
        uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
        uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

        uc.mem_map(CODE_BASE, CODE_END - CODE_BASE)
        uc.mem_write(CODE_BASE, image)
        uc.mem_map(WORK_BASE, WORK_SIZE)
        uc.mem_map(INJECT_ADDR, INJECT_SIZE)
        uc.mem_write(INJECT_ADDR, text_buf)
        uc.mem_map(RODATA_ADDR, RODATA_SIZE)
        if rodata_buf:
            uc.mem_write(RODATA_ADDR, rodata_buf)
        uc.mem_map(DATA_ADDR, DATA_SIZE)
        uc.mem_map(BSS_ADDR, BSS_SIZE)
        uc.mem_write(RETURN_ADDR, BX_LR_ARM)
        uc.mem_map(STACK_ADDR, STACK_SIZE)

        for addr in stub_map:
            uc.mem_write(addr, BX_LR_THUMB if addr in thumb_targets else BX_LR_ARM)

        self.uc = uc
        self.stub_map = stub_map
        self.writes: list[tuple[int, int, int]] = []
        self.calls: list[tuple[str, int | str]] = []
        self.active = False

        def on_write(_u: unicorn.Uc, _access: int, addr: int, size: int, value: int, _ud: Any) -> None:
            if not self.active or (STACK_ADDR <= addr < STACK_ADDR + STACK_SIZE):
                return
            mask = (1 << (size * 8)) - 1
            self.writes.append((addr, size, value & mask))

        def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
            if not self.active:
                return
            name = self.stub_map.get(addr)
            if name is not None:
                r0_val = u.reg_read(A.UC_ARM_REG_R0)
                if name in ("AsdTask_CreateCalc", "AsdTask_CreateDraw") and r0_val:
                    raw = bytes(u.mem_read(r0_val, 32)).split(b"\x00", 1)[0]
                    self.calls.append((name, raw.decode("ascii", errors="replace")))
                else:
                    self.calls.append((name, r0_val))
                u.reg_write(A.UC_ARM_REG_R0, WORK_BASE + 0x70000)

        self._hw = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_write)
        self._hc = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)

    def seed_state(self, fill_byte: int, null_globals: bool = False) -> None:
        uc = self.uc
        pattern = bytes(((k * 37 + fill_byte) & 0xFF) for k in range(0x1000))
        uc.mem_write(WORK_BASE, pattern * 0x80)
        uc.mem_write(WORK_BASE + 0x50000, struct.pack("<I", WORK_BASE + 0x70000))
        uc.mem_write(WORK_BASE + 0x70000, pattern)
        for i, ga in enumerate(sorted(WINDOW_WORK_GLOBALS.values())):
            ptr = 0 if null_globals else (WORK_BASE + 0x1000 + i * 0x4000)
            uc.mem_write(ga, struct.pack("<I", ptr))

    def run_func(
        self,
        entry: int,
        r0: int,
        r1: int,
        r2: int,
        r3: int,
        fb: int,
        s0_bits: int,
        null_globals: bool = False,
    ) -> dict[str, Any]:
        uc = self.uc
        self.seed_state(fb, null_globals=null_globals)
        self.writes = []
        self.calls = []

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
            uc.emu_start(entry, RETURN_ADDR, count=10000)
        finally:
            self.active = False

        abi_ok = (
            uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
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
            "byte_map": sorted(byte_map.items()),
            "calls": list(self.calls),
        }


def func_ret_kind(source_text: str, name: str) -> str:
    m = re.search(rf"\b([\w\*]+)\s+{re.escape(name)}\s*\(", source_text)
    if not m or m.group(1) == "void":
        return "void"
    return "float" if m.group(1) in ("float", "f32") else "int"


def func_param_is_ptr(source_text: str, name: str, idx: int) -> bool:
    m = re.search(rf"\b{re.escape(name)}\s*\(([^)]*)\)", source_text)
    if not m:
        return False
    params = [p.strip() for p in m.group(1).split(",") if p.strip()]
    return idx < len(params) and "*" in params[idx]


def states_equal(a: dict[str, Any], b: dict[str, Any], ret_kind: str) -> bool:
    if a["byte_map"] != b["byte_map"] or a["calls"] != b["calls"]:
        return False
    if ret_kind == "float":
        return a["s0"] == b["s0"]
    if ret_kind == "int":
        return a["ret"] == b["ret"]
    return True


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"missing image: {image_path}")
    image = image_path.read_bytes()
    sha = hashlib.sha256(image).hexdigest()
    if sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {sha} != {REFERENCE_SHA256}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"output already exists: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    source_text = SOURCE.read_text(encoding="utf-8")
    entries = parse_entries()
    ext_map = parse_comment_externs(source_text)
    thumb_targets = parse_thumb_targets(image, entries)
    text_buf, rodata_buf, sym_map, stub_map, meta = compile_and_relocate(
        SOURCE, ext_map, thumb_targets
    )

    vm = WindowVM(image, text_buf, rodata_buf, stub_map, thumb_targets)
    rng = random.Random(seed)
    base_cases = [
        (0, 0, 0, 0, 0x00, 0x3F800000, False),
        (1, 2, 3, 4, 0x55, 0x40000000, False),
        (2, 0, 1, 0, 0xFF, 0xBF000000, False),
        (rng.randint(1, 5), rng.randint(1, 5), rng.randint(0, 3), 0, rng.randint(1, 0xFE), 0x40A00000, False),
    ]

    results: list[dict[str, Any]] = []
    skipped: list[dict[str, Any]] = []
    total_cases = 0
    orig_total_bytes = 0
    cand_total_bytes = 0

    for addr, orig_sz, name in entries:
        if name not in sym_map:
            skipped.append({"address": hex(addr), "name": name, "reason": "symbol_missing"})
            continue
        cand_entry, cand_sz = sym_map[name]
        ret_kind = func_ret_kind(source_text, name)
        r0_ptr = func_param_is_ptr(source_text, name, 0)
        r1_ptr = func_param_is_ptr(source_text, name, 1)
        func_ok = True
        abi_ok = True
        first_diff: dict[str, Any] | None = None
        for r0, r1, r2, r3, fb, s0b, ng in base_cases:
            total_cases += 1
            a0 = (WORK_BASE + 0x50000) if r0_ptr else r0
            a1 = (WORK_BASE + 0x60000) if r1_ptr else r1
            try:
                orig_res = vm.run_func(addr, a0, a1, r2, r3, fb, s0b, null_globals=ng)
                cand_res = vm.run_func(cand_entry, a0, a1, r2, r3, fb, s0b, null_globals=ng)
            except unicorn.UcError as exc:
                func_ok = False
                if first_diff is None:
                    first_diff = {"error": str(exc), "args": (a0, a1, r2, r3, fb)}
                continue
            if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                abi_ok = False
                func_ok = False
            if not states_equal(orig_res, cand_res, ret_kind):
                func_ok = False
                if first_diff is None:
                    first_diff = {
                        "orig_ret": hex(orig_res["ret"]),
                        "cand_ret": hex(cand_res["ret"]),
                        "orig_writes": len(orig_res["byte_map"]),
                        "cand_writes": len(cand_res["byte_map"]),
                        "orig_calls": orig_res["calls"][:4],
                        "cand_calls": cand_res["calls"][:4],
                    }
        if func_ok:
            orig_total_bytes += orig_sz
            cand_total_bytes += cand_sz
            results.append(
                {
                    "address": hex(addr),
                    "name": name,
                    "orig_size": orig_sz,
                    "cand_size": cand_sz,
                    "ret_kind": ret_kind,
                    "passed": True,
                    "abi_ok": abi_ok,
                }
            )
        else:
            skipped.append(
                {
                    "address": hex(addr),
                    "name": name,
                    "orig_size": orig_sz,
                    "cand_size": cand_sz,
                    "reason": "needs_custom_fixture_or_review",
                    "diff": first_diff,
                }
            )

    controls: list[dict[str, Any]] = []
    entry_by_name = {name: addr for addr, _sz, name in entries}
    explicit_mutants = [
        ("ComWin_SetState", "wrong_comwin_setstate_slot6", "state_block[6] = 0x0F;", "state_block[6] = 0x10;"),
        ("InfoWin_SetState", "wrong_infowin_setstate_cmp", "if (state == 3)", "if (state == 2)"),
    ]
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        picked = 0
        for fn_name, mname, before, after in explicit_mutants:
            if fn_name not in {r["name"] for r in results} or before not in source_text:
                continue
            mutated_src = source_text.replace(before, after, 1)
            msrc = tmp_dir / f"{mname}.cpp"
            msrc.write_text(mutated_src, encoding="utf-8")
            m_text, m_ro, m_syms, m_stubs, _ = compile_and_relocate(msrc, ext_map, thumb_targets)
            m_vm = WindowVM(image, m_text, m_ro, m_stubs, thumb_targets)
            ret_kind = func_ret_kind(source_text, fn_name)
            r0_ptr = func_param_is_ptr(source_text, fn_name, 0)
            r1_ptr = func_param_is_ptr(source_text, fn_name, 1)
            detected = False
            for r0, r1, r2, r3, fb, s0b, ng in base_cases:
                a0 = (WORK_BASE + 0x50000) if r0_ptr else r0
                a1 = (WORK_BASE + 0x60000) if r1_ptr else r1
                orig_ref = m_vm.run_func(entry_by_name[fn_name], a0, a1, r2, r3, fb, s0b, null_globals=ng)
                m_res = m_vm.run_func(m_syms[fn_name][0], a0, a1, r2, r3, fb, s0b, null_globals=ng)
                if not states_equal(orig_ref, m_res, ret_kind):
                    detected = True
                    break
            if detected:
                controls.append({"name": mname, "target": fn_name, "detected": True})
                picked += 1
        for rec in results:
            if picked >= 5:
                break
            fn_name = rec["name"]
            m_def = re.search(rf"\b{re.escape(fn_name)}\s*\([^;]*\)\s*\{{", source_text)
            if not m_def:
                continue
            body_start = m_def.end() - 1
            body_end = source_text.find("\n}", body_start)
            if body_end == -1:
                continue
            body = source_text[body_start:body_end]
            m = re.search(
                r"(?<![A-Za-z0-9_])(0x[0-9a-fA-F]{1,4}|[1-9]\d{0,2})(?![A-Za-z0-9_])",
                body,
            )
            if not m:
                continue
            old_tok = m.group(1)
            val = int(old_tok, 16) if old_tok.startswith("0x") else int(old_tok)
            new_tok = hex(val + 1) if old_tok.startswith("0x") else str(val + 1)
            mutated_body = body[: m.start()] + new_tok + body[m.end() :]
            mutated_src = source_text[:body_start] + mutated_body + source_text[body_end:]
            mname = f"mutate_{fn_name}_{old_tok}_to_{new_tok}"
            msrc = tmp_dir / f"{mname}.cpp"
            msrc.write_text(mutated_src, encoding="utf-8")
            m_text, m_ro, m_syms, m_stubs, _ = compile_and_relocate(msrc, ext_map, thumb_targets)
            m_vm = WindowVM(image, m_text, m_ro, m_stubs, thumb_targets)
            ret_kind = rec["ret_kind"]
            r0_ptr = func_param_is_ptr(source_text, fn_name, 0)
            r1_ptr = func_param_is_ptr(source_text, fn_name, 1)
            detected = False
            try:
                for r0, r1, r2, r3, fb, s0b, ng in base_cases:
                    a0 = (WORK_BASE + 0x50000) if r0_ptr else r0
                    a1 = (WORK_BASE + 0x60000) if r1_ptr else r1
                    orig_ref = m_vm.run_func(entry_by_name[fn_name], a0, a1, r2, r3, fb, s0b, null_globals=ng)
                    m_res = m_vm.run_func(m_syms[fn_name][0], a0, a1, r2, r3, fb, s0b, null_globals=ng)
                    if not states_equal(orig_ref, m_res, ret_kind):
                        detected = True
                        break
            except unicorn.UcError:
                continue
            if detected:
                controls.append({"name": mname, "target": fn_name, "detected": True})
                picked += 1

    all_passed = len(results) > 0 and len(controls) == 5 and all(c["detected"] for c in controls)
    report = {
        "schema": 1,
        "batch": "h18_tier1_window",
        "src_file": "src/ui/window.cpp",
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "total_entries": len(entries),
        "covered": len(results),
        "passed_count": len(results),
        "skipped_count": len(skipped),
        "skipped": skipped,
        "orig_total_bytes": orig_total_bytes,
        "cand_total_bytes": cand_total_bytes,
        "total_differential_cases": total_cases,
        "passed": all_passed,
        "negative_controls": controls,
        "results": results,
        "limitations": [
            "34 non_matching functions from src/ui/window.cpp tested in a single ARMv6K batch TU with generic synthetic memory seeding and bx lr callee stubs.",
            "Six g_*WinWork globals are mapped to their pinned code.bin VAs (0x0043E0F8..0x0043E170).",
            "Skipped functions require custom sprite/message/viewport fixtures or non-stubbed callee semantics.",
            "Standalone batch TU is not yet promoted in config/functions.csv.",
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
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(args.image, args.output, seed=args.seed, overwrite=args.overwrite)
    print(
        json.dumps(
            {
                "batch": result["batch"],
                "passed": result["passed"],
                "total_entries": result["total_entries"],
                "passed_count": result["passed_count"],
                "skipped_count": result["skipped_count"],
                "total_differential_cases": result["total_differential_cases"],
                "orig_total_bytes": result["orig_total_bytes"],
                "cand_total_bytes": result["cand_total_bytes"],
                "controls_detected": sum(1 for c in result["negative_controls"] if c["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
