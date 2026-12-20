#!/usr/bin/env python3
"""Tier 1 Batch R Unicorn ARMv6K differential runner for the final 3 uncovered NO_SCRIPT gaps.

Covers:
  - 0x00254ca8 (src/engine/leaf_batch45_b.cpp, 840 B) — ui_func_00254ca8
  - 0x002b8d24 (src/engine/leaf_batch46_a.cpp, 360 B) — battle_func_002b8d24
  - 0x002e1b90 (src/engine/leaf_batch45_a.cpp, 596 B) — ui_func_002e1b90

Note: 0x00286928 (leaf_batch45_a.cpp, 820 B) is already covered by H2 evidence
(docs/function-records/0x00286928.md, tools/h2_86928_experiment.py).
"""
from __future__ import annotations

import argparse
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
    SP_INIT,
    STACK_ADDR,
    STACK_SIZE,
    VFP_CALLEE_REGS,
    VFP_CALLEE_SENTINELS,
)

SOURCE = ROOT / "experiments/semantic_equivalence/h18_tier1_batch45_46_gaps.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-tier1-batch45-46-gaps/run-001"
REFERENCE_SHA256 = PINNED_CODE_SHA256

CODE_END = 0x00500000
DATA_BASE = 0x20000000
DATA_SIZE = 0x00020000
GPU_STATE_ADDR = DATA_BASE + 0x1000
OBJ_ADDR = DATA_BASE + 0x4000
CB_STUB_ADDR = 0x003F0000

G_GPU_STATE = 0x0044EA00
G_STATE_OBJ = 0x0044EA80
G_CALIB = 0x00465278
G_CALIB_ENABLE = 0x00465288

STUB_ADDRS: dict[str, int] = {
    "ui_func_002bffbc": 0x002BFFBC,
    "ui_func_002b902c": 0x002B902C,
    "ui_func_002c17d4": 0x002C17D4,
    "script_vm_func_0027fbc8": 0x0027FBC8,
    "ui_func_002820a4": 0x002820A4,
    "reset_002af854": 0x002AF854,
    "process_002bf030": 0x002BF030,
    "set_byte_001384f0": 0x001384F0,
    "ui_func_002c5f7c": 0x002C5F7C,
    "ui_func_002c5218": 0x002C5218,
    "func_00288310": 0x00288310,
    "ui_func_002c5188": 0x002C5188,
    "func_0024a9d4": 0x0024A9D4,
    "func_0024c564": 0x0024C564,
    "engine_func_00281adc": 0x00281ADC,
    "ui_func_002c1abc": 0x002C1ABC,
    "ui_func_002c1b64": 0x002C1B64,
}
ADDR_TO_STUB: dict[int, str] = {v: k for k, v in STUB_ADDRS.items()}
ADDR_TO_STUB[CB_STUB_ADDR] = "stack_callback"

TARGETS = (
    (0x00254CA8, 840, "ui_func_00254ca8", "src/engine/leaf_batch45_b.cpp"),
    (0x002B8D24, 360, "battle_func_002b8d24", "src/engine/leaf_batch46_a.cpp"),
    (0x002E1B90, 596, "ui_func_002e1b90", "src/engine/leaf_batch45_a.cpp"),
)


def compile_and_relocate(source: Path) -> tuple[bytes, dict[str, tuple[int, int]], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "gaps.o"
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
                        target = STUB_ADDRS[s_name]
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


class GapsVM:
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
        uc.mem_map(STACK_ADDR, STACK_SIZE)
        for addr in ADDR_TO_STUB:
            uc.mem_write(addr, BX_LR_ARM)

        self.uc = uc
        self.writes: list[tuple[int, int, int]] = []
        self.calls: list[tuple[str, int, int, int]] = []
        self.active = False
        self.mask_bits = 0
        self.axis_xy = (0.5, 0.5)
        self.angle_rad = 0.7

        def on_write(_u: unicorn.Uc, _access: int, addr: int, size: int, value: int, _ud: Any) -> None:
            if not self.active or (STACK_ADDR <= addr < STACK_ADDR + STACK_SIZE):
                return
            mask = (1 << (size * 8)) - 1
            self.writes.append((addr, size, value & mask))

        def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
            if not self.active:
                return
            name = ADDR_TO_STUB.get(addr)
            if name is None:
                return
            r0 = u.reg_read(A.UC_ARM_REG_R0)
            r1 = u.reg_read(A.UC_ARM_REG_R1)
            r2 = u.reg_read(A.UC_ARM_REG_R2)
            arity = {
                "ui_func_002bffbc": 1,
                "ui_func_002b902c": 1,
                "ui_func_002c17d4": 1,
                "script_vm_func_0027fbc8": 3,
                "ui_func_002820a4": 0,  # VFP s0/s1
                "reset_002af854": 3,
                "process_002bf030": 2,
                "set_byte_001384f0": 2,
                "ui_func_002c5f7c": 2,
                "ui_func_002c5218": 0,
                "func_00288310": 1,
                "ui_func_002c5188": 2,
                "func_0024a9d4": 2,
                "func_0024c564": 1,
                "engine_func_00281adc": 1,
                "ui_func_002c1abc": 1,
                "ui_func_002c1b64": 1,
                "stack_callback": 0,
            }.get(name, 3)
            if name == "script_vm_func_0027fbc8":
                self.calls.append((name, -1, -2, r2))
            else:
                args = (r0, r1, r2)
                self.calls.append((name, *(args[:arity]), *([0] * (3 - arity))))
            if name == "ui_func_002bffbc":
                u.reg_write(A.UC_ARM_REG_R0, (r0 + 3) & 0xFFFFFFFF)
            elif name == "ui_func_002b902c":
                u.reg_write(A.UC_ARM_REG_R0, (1 << (r0 & 7)) & 0xFFFFFFFF)
            elif name == "ui_func_002c17d4":
                u.reg_write(A.UC_ARM_REG_R0, (self.mask_bits >> (r0 & 31)) & 1)
            elif name == "script_vm_func_0027fbc8":
                u.mem_write(r0, struct.pack("<f", self.axis_xy[0]))
                u.mem_write(r1, struct.pack("<f", self.axis_xy[1]))
                u.reg_write(A.UC_ARM_REG_R0, 0)
            elif name == "ui_func_002820a4":
                u.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", self.angle_rad))[0])
            elif name in ("reset_002af854", "process_002bf030", "set_byte_001384f0"):
                u.reg_write(A.UC_ARM_REG_R0, (r0 + 1) & 0xFFFFFFFF)
            elif name == "ui_func_002c5f7c":
                u.reg_write(A.UC_ARM_REG_R0, 0x11110000 | (r0 & 0xFF))
            elif name == "ui_func_002c5218":
                u.reg_write(A.UC_ARM_REG_R0, 0xCAFEBABE)

        self._hw = uc.hook_add(unicorn.UC_HOOK_MEM_WRITE, on_write)
        self._hc = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)

    def exec_case(
        self,
        entry: int,
        r0: int,
        r1: int,
        r2: int,
        setup_fn: Any,
    ) -> dict[str, Any]:
        uc = self.uc
        uc.mem_write(DATA_BASE, b"\x00" * 0x8000)
        setup_fn(self)
        self.writes = []
        self.calls = []
        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        uc.reg_write(A.UC_ARM_REG_R0, r0 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R1, r1 & 0xFFFFFFFF)
        uc.reg_write(A.UC_ARM_REG_R2, r2 & 0xFFFFFFFF)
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


def build_cases(seed: int) -> dict[str, list[tuple[int, int, int, Any]]]:
    rng = random.Random(seed)
    cases_254ca8: list[tuple[int, int, int, Any]] = []
    for mode in (0, 1, 2, 3):
        for id0, id1, en, mask, xy, ang in [
            (0, 1, 0, 0, (0.0, 0.0), 0.0),
            (14, 2, 1, (1 << 14), (0.5, 0.5), 0.5),
            (1, 15, 1, (1 << 15), (0.5, 0.5), -1.0),
            (12, 13, 1, (1 << 12) | (1 << 13), (1.0, 0.0), 2.0),
            (13, 0, 1, (1 << 13), (0.0, 1.0), 1.5),
            (14, 15, 1, (1 << 14) | (1 << 15), (0.0, 0.0), 0.0),
        ]:
            def mk_s(en=en, mask=mask, xy=xy, ang=ang):
                def setup(vm: GapsVM) -> None:
                    vm.mask_bits = mask
                    vm.axis_xy = xy
                    vm.angle_rad = ang
                    calib = (180, 45, 90, 30, 270, 30, 0, 45)
                    vm.uc.mem_write(G_CALIB, struct.pack("<8h", *calib))
                    vm.uc.mem_write(G_CALIB_ENABLE, struct.pack("<B", en))
                return setup
            cases_254ca8.append((id0, id1, mode, mk_s()))
    for _ in range(10):
        id0 = rng.randint(0, 18)
        id1 = rng.randint(0, 18)
        mode = rng.randint(0, 3)
        en = rng.randint(0, 1)
        mask = rng.randint(0, 0xFFFFF)
        xy = (rng.uniform(-1.0, 1.0), rng.uniform(-1.0, 1.0))
        ang = rng.uniform(-3.14, 3.14)
        def mk_sr(en=en, mask=mask, xy=xy, ang=ang):
            def setup(vm: GapsVM) -> None:
                vm.mask_bits = mask
                vm.axis_xy = xy
                vm.angle_rad = ang
                calib = (90, 60, 180, 60, 270, 60, 45, 45)
                vm.uc.mem_write(G_CALIB, struct.pack("<8h", *calib))
                vm.uc.mem_write(G_CALIB_ENABLE, struct.pack("<B", en))
            return setup
        cases_254ca8.append((id0, id1, mode, mk_sr()))

    cases_2b8d24: list[tuple[int, int, int, Any]] = []
    for sel in list(range(22)) + [0xFFFFFFFF]:
        for e4, flags in [(0x3F800000, 0x1F), (0x00000000, 0x05)]:
            def mk_b(e4=e4, flags=flags):
                def setup(vm: GapsVM) -> None:
                    buf = bytearray(0x800)
                    struct.pack_into("<I", buf, 0xE4, e4)
                    struct.pack_into("<I", buf, 0x28, 0xDEADBEEF)
                    for i in range(5):
                        buf[0x37 + i] = (flags >> i) & 1
                    vm.uc.mem_write(OBJ_ADDR, bytes(buf))
                return setup
            cases_2b8d24.append((OBJ_ADDR, sel, 0, mk_b()))

    cases_2e1b90: list[tuple[int, int, int, Any]] = []
    for flag, v20, v10, v2c, cb_flag in [
        (0, 0, 0, 0, 0),
        (1, 0, 0, 0, 1),
        (0, 0x123, 0x456, 0x789, 1),
        (1, 0xAAA, 0, 0xBBB, 0),
        (0, 0, 0xCCC, 0, 1),
        (1, 0x111, 0x222, 0x333, 1),
    ]:
        def mk_e(flag=flag, v20=v20, v10=v10, v2c=v2c, cb_flag=cb_flag):
            def setup(vm: GapsVM) -> None:
                vm.uc.mem_write(G_GPU_STATE, struct.pack("<I", GPU_STATE_ADDR))
                state = bytearray(0x40)
                state[0] = flag
                struct.pack_into("<I", state, 0x10, v10)
                struct.pack_into("<I", state, 0x20, v20)
                struct.pack_into("<I", state, 0x2C, v2c)
                vm.uc.mem_write(G_STATE_OBJ, bytes(state))
                for off in (0x11EC, 0x124C, 0x12AC):
                    stk = bytearray(0x28)
                    struct.pack_into("<I", stk, 0x00, 1)  # depth = 1
                    struct.pack_into("<I", stk, 0x08, 0x10)
                    struct.pack_into("<I", stk, 0x0C, 0x20)
                    stk[0x18] = cb_flag
                    struct.pack_into("<I", stk, 0x1C, CB_STUB_ADDR)
                    vm.uc.mem_write(GPU_STATE_ADDR + off, bytes(stk))
            return setup
        cases_2e1b90.append((0, 0, 0, mk_e()))

    return {
        "ui_func_00254ca8": cases_254ca8,
        "battle_func_002b8d24": cases_2b8d24,
        "ui_func_002e1b90": cases_2e1b90,
    }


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
    text_buf, sym_map, meta = compile_and_relocate(SOURCE)
    vm = GapsVM(image, text_buf)
    cases_by_func = build_cases(seed)

    results: list[dict[str, Any]] = []
    total_cases = 0
    orig_total_bytes = 0
    cand_total_bytes = 0

    for addr, orig_sz, name, src_file in TARGETS:
        cand_entry, cand_sz = sym_map[name]
        check_ret = name != "ui_func_002e1b90"
        f_cases = cases_by_func[name]
        passed = True
        abi_ok = True
        first_diff: dict[str, Any] | None = None
        for r0, r1, r2, setup in f_cases:
            total_cases += 1
            o = vm.exec_case(addr, r0, r1, r2, setup)
            c = vm.exec_case(cand_entry, r0, r1, r2, setup)
            if not (o["abi_ok"] and c["abi_ok"]):
                abi_ok = False
                passed = False
            if not states_equal(o, c, check_ret):
                passed = False
                if first_diff is None:
                    first_diff = {
                        "args": (hex(r0), hex(r1), hex(r2)),
                        "orig_ret": hex(o["ret"]),
                        "cand_ret": hex(c["ret"]),
                        "orig_calls": o["calls"][:4],
                        "cand_calls": c["calls"][:4],
                    }
        orig_total_bytes += orig_sz
        cand_total_bytes += cand_sz
        results.append(
            {
                "address": hex(addr),
                "name": name,
                "src_file": src_file,
                "orig_size": orig_sz,
                "cand_size": cand_sz,
                "cases": len(f_cases),
                "passed": passed,
                "abi_ok": abi_ok,
                "first_diff": first_diff,
            }
        )

    mutants = [
        ("ui_func_00254ca8", "wrong_254ca8_or_to_and", "const u32 base = first | second;", "const u32 base = first & second;"),
        ("ui_func_00254ca8", "wrong_254ca8_selector_14", "if (query_mask_2c17d4(14))", "if (query_mask_2c17d4(15))"),
        ("battle_func_002b8d24", "wrong_2b8d24_sel19_to_18", "if (selector >= 19)", "if (selector >= 18)"),
        ("battle_func_002b8d24", "wrong_2b8d24_sel12_count", "for (uint32_t i = 0; i < 5; ++i)", "for (uint32_t i = 0; i < 4; ++i)"),
        ("ui_func_002e1b90", "wrong_2e1b90_mode_2_to_1", "func_0024a9d4(2, 1);", "func_0024a9d4(1, 1);"),
        ("ui_func_002e1b90", "wrong_2e1b90_val20_offset", "state_obj + 0x20", "state_obj + 0x24"),
    ]
    addr_by_name = {name: addr for addr, _sz, name, _sf in TARGETS}
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for fn_name, mname, before, after in mutants:
            assert source_text.count(before) == 1, f"mutant anchor {before!r} count != 1"
            msrc = tmp_dir / f"{mname}.cpp"
            msrc.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_text, m_syms, _ = compile_and_relocate(msrc)
            m_vm = GapsVM(image, m_text)
            check_ret = fn_name != "ui_func_002e1b90"
            detected = False
            for r0, r1, r2, setup in cases_by_func[fn_name]:
                o = m_vm.exec_case(addr_by_name[fn_name], r0, r1, r2, setup)
                c = m_vm.exec_case(m_syms[fn_name][0], r0, r1, r2, setup)
                if not states_equal(o, c, check_ret):
                    detected = True
                    break
            controls.append({"name": mname, "target": fn_name, "detected": detected})

    all_passed = all(r["passed"] and r["abi_ok"] for r in results) and all(
        c["detected"] for c in controls
    )
    report = {
        "schema": 1,
        "batch": "h18_tier1_batch45_46_gaps",
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "total_entries": len(TARGETS),
        "passed_count": sum(1 for r in results if r["passed"]),
        "orig_total_bytes": orig_total_bytes,
        "cand_total_bytes": cand_total_bytes,
        "total_differential_cases": total_cases,
        "passed": all_passed,
        "negative_controls": controls,
        "results": results,
        "documented_elsewhere": [
            "0x00286928 (leaf_batch45_a.cpp, 820 B): already validated under H2 titleConfig (docs/function-records/0x00286928.md, tools/h2_86928_experiment.py)."
        ],
        "limitations": [
            "Direct callees and stack callbacks are stubbed with deterministic bx lr stubs and argument tracing.",
            "For ui_func_00254ca8, script_vm_func_0027fbc8 writes both x/y output floats in the valid domain.",
            "Standalone batch TU is semantic verification evidence only; config/functions.csv is unchanged.",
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
