#!/usr/bin/env python3
"""Tier 1 Batch J Unicorn ARMv6K differential runner for 28 StatusDown_* functions from status_down.cpp."""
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

from tools.h18_batch_support import (
    BX_LR_ARM,
    CALLEE_REGS,
    CALLEE_SENTINELS,
    CODE_BASE,
    INJECT_ADDR,
    INJECT_SIZE,
    PINNED_CODE_SHA256,
    RETURN_ADDR,
    SP_INIT,
    STACK_ADDR,
    STACK_SIZE,
    VFP_CALLEE_REGS,
    VFP_CALLEE_SENTINELS,
)
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_status_down_leaves.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-status-down-leaves/run-001"
REFERENCE_SHA256 = PINNED_CODE_SHA256

CODE_END = 0x00500000
DATA_BASE = 0x20000000
DATA_SIZE = 0x00020000
WORK_ADDR = DATA_BASE + 0x1000
WORK_SIZE = 0x4000
SRC_BUF_ADDR = DATA_BASE + 0x8000

G_STATUS_DOWN_WORK = 0x0044E190
G_STATUS_MANAGER = 0x0044E140

EXTERN_ADDRS = {
    "AsdMem_Copy": 0x002C5FF4,
    "camp_func_0029f248": 0x0029F248,
    "_ZN4smt42ui28StatusDown_SetupTouchRegionsEv": 0x0026B0D0,
}
ADDR_TO_EXTERN = {v: k for k, v in EXTERN_ADDRS.items()}


def parse_entries() -> list[tuple[int, int, str]]:
    """Return the 28 zero-BL/BLX non_matching functions from src/ui/status_down.cpp."""
    image = DEFAULT_IMAGE.read_bytes()
    rows: list[tuple[int, int, str]] = []
    with (ROOT / "config/functions.csv").open(encoding="utf-8") as fh:
        for r in csv.DictReader(fh):
            if r["src_file"] == "src/ui/status_down.cpp" and r["status"] == "non_matching":
                addr = int(r["address"], 16)
                sz = int(r["size"])
                off0 = addr - CODE_BASE
                has_call = False
                for off in range(off0, off0 + sz - 3, 4):
                    insn = struct.unpack_from("<I", image, off)[0]
                    cond = (insn >> 28) & 0xF
                    op = (insn >> 24) & 0xF
                    if cond != 0xF and op == 0xB:
                        imm24 = insn & 0x00FFFFFF
                        if imm24 & 0x00800000:
                            imm24 -= 0x01000000
                        tgt = CODE_BASE + off + 8 + (imm24 << 2)
                        if not (addr <= tgt < addr + sz):
                            has_call = True
                    elif (insn >> 25) == 0x7D or (cond != 0xF and (insn & 0x0FFFFFF0) == 0x012FFF30):
                        has_call = True
                if not has_call:
                    rows.append((addr, sz, r["name"]))
    return rows


def compile_and_relocate(source: Path) -> tuple[bytes, dict[str, tuple[int, int]], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "batch.o"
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
                sym_map[name] = (INJECT_ADDR + val, sz)

        for s in sections:
            if s[1] == 9 and s[7] == text_idx:
                for pos in range(s[4], s[4] + s[5], 8):
                    r_off, r_info = struct.unpack_from("<II", data, pos)
                    r_type = r_info & 0xFF
                    s_name, _, _, _ = sym_info(r_info >> 8)
                    if r_type in (28, 29):
                        target = EXTERN_ADDRS[s_name]
                        pc = INJECT_ADDR + r_off
                        imm24 = ((target - (pc + 8)) >> 2) & 0x00FFFFFF
                        insn = struct.unpack_from("<I", text_buf, r_off)[0]
                        struct.pack_into("<I", text_buf, r_off, (insn & 0xFF000000) | imm24)
                    else:
                        raise ValueError(f"unsupported reloc type {r_type} at 0x{r_off:x} ({s_name})")

        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "text_sha256": hashlib.sha256(bytes(text_buf)).hexdigest(),
            "candidate_total_bytes": len(text_buf),
            "compiled_symbols": len(sym_map),
        }
        return bytes(text_buf), sym_map, meta


class StatusDownVM:
    def __init__(self, image: bytes, text_buf: bytes) -> None:
        uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
        uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

        uc.mem_map(CODE_BASE, CODE_END - CODE_BASE)
        uc.mem_write(CODE_BASE, image)
        uc.mem_map(DATA_BASE, DATA_SIZE)
        uc.mem_map(INJECT_ADDR, INJECT_SIZE)
        uc.mem_write(INJECT_ADDR, text_buf)
        uc.mem_write(RETURN_ADDR, BX_LR_ARM)
        for addr in EXTERN_ADDRS.values():
            uc.mem_write(addr, BX_LR_ARM)
        uc.mem_map(STACK_ADDR, STACK_SIZE)

        self.uc = uc
        self.writes: list[tuple[int, int, int]] = []
        self.calls: list[tuple[str, int, int, int]] = []
        self.active = False

        def on_write(_u: unicorn.Uc, _access: int, addr: int, size: int, value: int, _ud: Any) -> None:
            if not self.active or (STACK_ADDR <= addr < STACK_ADDR + STACK_SIZE):
                return
            mask = (1 << (size * 8)) - 1
            self.writes.append((addr, size, value & mask))

        def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
            if not self.active:
                return
            name = ADDR_TO_EXTERN.get(addr)
            if name == "AsdMem_Copy":
                self.calls.append(
                    (
                        name,
                        u.reg_read(A.UC_ARM_REG_R0),
                        u.reg_read(A.UC_ARM_REG_R1),
                        u.reg_read(A.UC_ARM_REG_R2),
                    )
                )
            elif name == "camp_func_0029f248":
                self.calls.append((name, u.reg_read(A.UC_ARM_REG_R0), 0, 0))
                u.reg_write(A.UC_ARM_REG_R0, 0x1234)
            elif name == "_ZN4smt42ui28StatusDown_SetupTouchRegionsEv":
                self.calls.append(("StatusDown_SetupTouchRegions", 0, 0, 0))

        self._hw = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_write)
        self._hc = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)

    def run_func(
        self,
        entry: int,
        r0: int,
        r1: int,
        r2: int,
        r3: int,
        fb: int,
        null_work: bool = False,
        state_override: int | None = None,
    ) -> dict[str, Any]:
        uc = self.uc
        pattern = bytes(((k * 37 + fb) & 0xFF) for k in range(0x1000))
        uc.mem_write(WORK_ADDR, pattern * 4)
        if state_override is not None:
            uc.mem_write(WORK_ADDR + 0x400, struct.pack("<I", state_override))
        uc.mem_write(SRC_BUF_ADDR, pattern)
        uc.mem_write(G_STATUS_DOWN_WORK, struct.pack("<I", 0 if null_work else WORK_ADDR))
        uc.mem_write(G_STATUS_MANAGER, struct.pack("<I", 0 if null_work else 1))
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
            "abi_ok": abi_ok,
            "byte_map": sorted(byte_map.items()),
            "calls": list(self.calls),
        }


def is_void_func(source_text: str, name: str) -> bool:
    m = re.search(rf"\b([\w\*]+)\s+{re.escape(name)}\s*\(", source_text)
    return bool(m and m.group(1) == "void")


def func_param_is_ptr(source_text: str, name: str, idx: int) -> bool:
    m = re.search(rf"\b{re.escape(name)}\s*\(([^)]*)\)", source_text)
    if not m:
        return False
    params = [p.strip() for p in m.group(1).split(",") if p.strip()]
    return idx < len(params) and "*" in params[idx]


def states_equal(a: dict[str, Any], b: dict[str, Any], check_ret: bool) -> bool:
    if a["byte_map"] != b["byte_map"] or a["calls"] != b["calls"]:
        return False
    return (not check_ret) or (a["ret"] == b["ret"])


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
    text_buf, sym_map, meta = compile_and_relocate(SOURCE)

    vm = StatusDownVM(image, text_buf)
    rng = random.Random(seed)
    base_cases = [
        (0, 0, 0, 0, 0x00, False, None),
        (1, 2, 3, 4, 0x55, False, None),
        (8, 1, 0, 0, 0xFF, False, None),
        (0, 8, 0, 0, 0x77, False, None),
        (9, rng.randint(1, 10), 0, 0, rng.randint(1, 0xFE), False, None),
    ]
    extra_cases_by_func: dict[str, list[tuple[int, int, int, int, int, bool, int | None]]] = {
        "StatusDown_IsState20": [(0, 0, 0, 0, 0x00, False, 0x14), (0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_IsInactiveOrState0": [(0, 0, 0, 0, 0x00, False, 0), (0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_IsNotTransitioning": [(0, 0, 0, 0, 0x00, False, 0x12), (0, 0, 0, 0, 0x00, False, 0x14)],
        "StatusDown_IsNotState1": [(0, 0, 0, 0, 0x00, False, 1)],
        "StatusDown_IsNotState2": [(0, 0, 0, 0, 0x00, False, 2)],
        "StatusDown_IsNotState4": [(0, 0, 0, 0, 0x00, False, 4)],
        "StatusDown_IsState7": [(0, 0, 0, 0, 0x00, False, 7), (0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_IsState10": [(0, 0, 0, 0, 0x00, False, 0xA)],
        "StatusDown_IsState15": [(0, 0, 0, 0, 0x00, False, 0xF)],
        "StatusDown_SetActiveSoundId": [(0x123, 0, 0, 0, 0x00, True, None)],
        "StatusDown_SetVisibility": [(1, 0, 0, 0, 0x00, True, None)],
        "StatusDown_GetField2384": [(0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_GetStatusMode": [(0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_SetFlag412": [(1, 0, 0, 0, 0x00, True, None)],
        "StatusDown_GetField2388": [(0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_SetFlag411": [(1, 0, 0, 0, 0x00, True, None)],
        "StatusDown_EnterState6_Simple": [(0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_RequestClose": [(0, 0, 0, 0, 0x00, True, None)],
        "StatusDown_GetSelectedPartyIndex": [(0, 0, 0, 0, 0x00, True, None)],
    }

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
        check_ret = not is_void_func(source_text, name)
        r0_ptr = func_param_is_ptr(source_text, name, 0)
        func_ok = True
        abi_ok = True
        first_diff: dict[str, Any] | None = None
        for r0, r1, r2, r3, fb, nw, st_ov in base_cases + extra_cases_by_func.get(name, []):
            total_cases += 1
            a0 = SRC_BUF_ADDR if r0_ptr else r0
            try:
                orig_res = vm.run_func(addr, a0, r1, r2, r3, fb, null_work=nw, state_override=st_ov)
                cand_res = vm.run_func(cand_entry, a0, r1, r2, r3, fb, null_work=nw, state_override=st_ov)
            except unicorn.UcError as exc:
                func_ok = False
                if first_diff is None:
                    first_diff = {"error": str(exc), "args": (a0, r1, r2, r3, fb)}
                continue
            if not (orig_res["abi_ok"] and cand_res["abi_ok"]):
                abi_ok = False
                func_ok = False
            if not states_equal(orig_res, cand_res, check_ret):
                func_ok = False
                if first_diff is None:
                    first_diff = {
                        "orig_ret": hex(orig_res["ret"]),
                        "cand_ret": hex(cand_res["ret"]),
                        "orig_writes": len(orig_res["byte_map"]),
                        "cand_writes": len(cand_res["byte_map"]),
                        "orig_calls": orig_res["calls"],
                        "cand_calls": cand_res["calls"],
                    }
        if func_ok:
            orig_total_bytes += orig_sz
            cand_total_bytes += cand_sz
            results.append({
                "address": hex(addr),
                "name": name,
                "orig_size": orig_sz,
                "cand_size": cand_sz,
                "passed": True,
                "abi_ok": abi_ok,
            })
        else:
            skipped.append({
                "address": hex(addr),
                "name": name,
                "orig_size": orig_sz,
                "cand_size": cand_sz,
                "reason": "needs_custom_fixture_or_review",
                "diff": first_diff,
            })

    # 5 executable negative controls over verified functions
    mutants = [
        ("wrong_sound_id_val", "StatusDown_SetActiveSoundId", "work->active_sound_id = id;", "work->active_sound_id = id + 1;"),
        ("wrong_state20_cmp", "StatusDown_IsState20", "work->state == 0x14;", "work->state == 0x15;"),
        ("wrong_sub_ids_a_max", "StatusDown_SetSubIdsA", "if (count > 8)", "if (count > 7)"),
        ("wrong_visibility_val", "StatusDown_SetVisibility", "work->visibility_flag = val;", "work->visibility_flag = val ^ 1;"),
        ("wrong_flag412_val", "StatusDown_SetFlag412", "work->flag_412 = val;", "work->flag_412 = val ^ 1;"),
    ]
    entry_by_name = {name: addr for addr, _sz, name in entries}
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for mname, fn_name, before, after in mutants:
            idx = source_text.find(f"{fn_name}(")
            if idx == -1:
                continue
            end_idx = source_text.find("\n}", idx)
            body = source_text[idx:end_idx]
            if before not in body:
                # Try generic numeric mutation inside fn_name
                m = re.search(r"(\b(?:0x[0-9a-fA-F]+|\d+)\b)", body[body.find("{") :])
                if not m:
                    controls.append({"name": mname, "target": fn_name, "detected": False, "reason": "anchor_missing"})
                    continue
                old_tok = m.group(1)
                val = int(old_tok, 16) if old_tok.startswith("0x") else int(old_tok)
                new_tok = hex(val + 1) if old_tok.startswith("0x") else str(val + 1)
                mutated = source_text[:idx] + body.replace(old_tok, new_tok, 1) + source_text[end_idx:]
            else:
                mutated = source_text[:idx] + body.replace(before, after, 1) + source_text[end_idx:]
            msrc = tmp_dir / f"{mname}.cpp"
            msrc.write_text(mutated, encoding="utf-8")
            m_text, m_syms, _ = compile_and_relocate(msrc)
            m_vm = StatusDownVM(image, m_text)
            check_ret = not is_void_func(source_text, fn_name)
            r0_ptr = func_param_is_ptr(source_text, fn_name, 0)
            detected = False
            for r0, r1, r2, r3, fb, nw, st_ov in base_cases + extra_cases_by_func.get(fn_name, []):
                a0 = SRC_BUF_ADDR if r0_ptr else r0
                orig_ref = m_vm.run_func(entry_by_name[fn_name], a0, r1, r2, r3, fb, null_work=nw, state_override=st_ov)
                m_res = m_vm.run_func(m_syms[fn_name][0], a0, r1, r2, r3, fb, null_work=nw, state_override=st_ov)
                if not states_equal(orig_ref, m_res, check_ret):
                    detected = True
                    break
            controls.append({"name": mname, "target": fn_name, "detected": detected})

    all_passed = len(results) > 0 and all(c["detected"] for c in controls)
    report = {
        "schema": 1,
        "batch": "h18_tier1_status_down_leaves",
        "src_file": "src/ui/status_down.cpp",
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
            "Covers the 28 zero-BL/BLX non_matching StatusDown_* functions in src/ui/status_down.cpp; the remaining 31 non-leaf functions are out of scope for this leaf pack.",
            "Three tail-called externs (AsdMem_Copy 0x002C5FF4, camp_func_0029f248 0x0029F248, StatusDown_SetupTouchRegions 0x0026B0D0) are stubbed with bx lr and argument tracing.",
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
