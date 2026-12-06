#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for btlUI_DrawDown span (0x001E4AE4..0x001E4C4C)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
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

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001e4afc_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001e4afc-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
SPAN_ADDR = 0x001E4AE4
SPAN_END = 0x001E4C4C
SPAN_ORIG_SIZE = SPAN_END - SPAN_ADDR  # 360 bytes

FUNCTIONS = {
    "fn_001e4ae4": {"addr": 0x001E4AE4, "orig_size": 20},
    "btlUI_CalcDtor": {"addr": 0x001E4AF8, "orig_size": 4},
    "btlUI_DrawDown_impl": {"addr": 0x001E4AFC, "orig_size": 336},
}

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000
APPLY_CB_ADDR = INJECT_ADDR + 0xE000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000
BUF_ADDR = DATA_ADDR + 0x00001000
RENDER_MGR_ADDR = DATA_ADDR + 0x00008000
RENDER_STACK_OFFSET = 0x124C
RENDER_STACK_SIZE = 0x20

G_BTL_UI_MANAGER_ADDR = 0x00439C88
G_RENDER_MANAGER_PTR_ADDR = 0x0044EA00

CAMP_FUNC_002B89A0 = 0x002B89A0
UI_FUNC_002A63F8 = 0x002A63F8
UI_FUNC_002C3BA8 = 0x002C3BA8
UI_FUNC_002C5F7C = 0x002C5F7C
CAMP_FUNC_0028A580 = 0x0028A580
UI_FUNC_001E0618 = 0x001E0618
UI_FUNC_002C1B64 = 0x002C1B64
UI_FUNC_002C1ABC = 0x002C1ABC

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
BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


def extract_rodata_and_relocs(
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
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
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
            if r_type in (2, 38):
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidates(source: Path = SOURCE) -> tuple[dict[str, tuple[bytes, bytes]], dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        compiled: dict[str, tuple[bytes, bytes]] = {}
        sizes: dict[str, int] = {}
        for idx, sym in enumerate(FUNCTIONS):
            target_addr = INJECT_ADDR + idx * 0x1000
            code, rodata = extract_rodata_and_relocs(obj, sym, target_addr, RODATA_ADDR)
            compiled[sym] = (code, rodata)
            sizes[sym] = len(code)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "compiled_sizes": sizes,
        }
        return compiled, meta


def make_uc(image: bytes, rodata: bytes = b"") -> unicorn.Uc:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    return uc


def collect_abi(uc: unicorn.Uc) -> dict[str, Any]:
    return {
        "r0": uc.reg_read(A.UC_ARM_REG_R0),
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def abi_ok(state: dict[str, Any]) -> bool:
    return (
        state["r4_r11"] == CALLEE_SENTINELS
        and state["sp"] == SP_INIT
        and state["pc"] == RETURN_ADDR
    )


def exec_fn_001e4ae4(
    image: bytes, cand_code: bytes | None, cand_rodata: bytes, arg: int, callee_ret: int
) -> dict[str, Any]:
    uc = make_uc(image, cand_rodata)
    entry = FUNCTIONS["fn_001e4ae4"]["addr"]
    if cand_code is not None:
        entry = INJECT_ADDR
        uc.mem_write(entry, cand_code)

    uc.mem_write(CAMP_FUNC_002B89A0, BX_LR_ARM)
    trace: list[tuple[Any, ...]] = []

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
        if addr == CAMP_FUNC_002B89A0:
            r0 = u.reg_read(A.UC_ARM_REG_R0)
            trace.append(("camp_func_002b89a0", r0))
            u.reg_write(A.UC_ARM_REG_R0, callee_ret & 0xFFFFFFFF)

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code, begin=CAMP_FUNC_002B89A0, end=CAMP_FUNC_002B89A0)
    uc.reg_write(A.UC_ARM_REG_R0, arg & 0xFFFFFFFF)
    uc.emu_start(entry, RETURN_ADDR, count=5000)

    out = collect_abi(uc)
    out["trace"] = trace
    return out


def exec_dtor(
    image: bytes, cand_code: bytes | None, cand_rodata: bytes, arg: int
) -> dict[str, Any]:
    uc = make_uc(image, cand_rodata)
    entry = FUNCTIONS["btlUI_CalcDtor"]["addr"]
    if cand_code is not None:
        entry = INJECT_ADDR + 0x1000
        uc.mem_write(entry, cand_code)

    uc.reg_write(A.UC_ARM_REG_R0, arg & 0xFFFFFFFF)
    uc.emu_start(entry, RETURN_ADDR, count=1000)

    out = collect_abi(uc)
    out["trace"] = []
    return out


def exec_drawdown(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    *,
    buf_ptr: int,
    ready_set: set[tuple[int, int]],
    stack_index: int,
    tokens: list[int],
    dirty: int,
    token_ret: int,
    visible_ret: int,
) -> dict[str, Any]:
    uc = make_uc(image, cand_rodata)
    entry = FUNCTIONS["btlUI_DrawDown_impl"]["addr"]
    if cand_code is not None:
        entry = INJECT_ADDR + 0x2000
        uc.mem_write(entry, cand_code)

    uc.mem_write(G_BTL_UI_MANAGER_ADDR + 0x20, struct.pack("<I", buf_ptr))
    uc.mem_write(G_RENDER_MANAGER_PTR_ADDR, struct.pack("<I", RENDER_MGR_ADDR))

    stack_addr = RENDER_MGR_ADDR + RENDER_STACK_OFFSET
    uc.mem_write(stack_addr + 0x00, struct.pack("<II", stack_index, 0))
    for idx in range(4):
        val = tokens[idx] if idx < len(tokens) else 0
        uc.mem_write(stack_addr + 0x08 + idx * 4, struct.pack("<I", val & 0xFFFFFFFF))
    uc.mem_write(stack_addr + 0x18, struct.pack("<B3xI", dirty & 0xFF, APPLY_CB_ADDR))

    stubs = [
        UI_FUNC_002A63F8,
        UI_FUNC_002C3BA8,
        UI_FUNC_002C5F7C,
        CAMP_FUNC_0028A580,
        UI_FUNC_001E0618,
        UI_FUNC_002C1B64,
        UI_FUNC_002C1ABC,
        APPLY_CB_ADDR,
    ]
    for addr in stubs:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[tuple[Any, ...]] = []

    def hook_code(u: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
        if addr == UI_FUNC_002A63F8:
            g = u.reg_read(A.UC_ARM_REG_R0)
            idx = u.reg_read(A.UC_ARM_REG_R1)
            ret = 1 if (g, idx) in ready_set else 0
            trace.append(("ui_func_002a63f8", g, idx, ret))
            u.reg_write(A.UC_ARM_REG_R0, ret)
        elif addr == UI_FUNC_002C3BA8:
            trace.append(("ui_func_002c3ba8", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_002C5F7C:
            a = u.reg_read(A.UC_ARM_REG_R0)
            b = u.reg_read(A.UC_ARM_REG_R1)
            trace.append(("ui_func_002c5f7c", a, b, token_ret))
            u.reg_write(A.UC_ARM_REG_R0, token_ret & 0xFFFFFFFF)
        elif addr == CAMP_FUNC_0028A580:
            trace.append(("camp_func_0028a580", visible_ret))
            u.reg_write(A.UC_ARM_REG_R0, visible_ret & 0xFFFFFFFF)
        elif addr == UI_FUNC_001E0618:
            trace.append(("ui_func_001e0618", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_002C1B64:
            trace.append(("ui_func_002c1b64", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == UI_FUNC_002C1ABC:
            trace.append(("ui_func_002c1abc", u.reg_read(A.UC_ARM_REG_R0)))
        elif addr == APPLY_CB_ADDR:
            trace.append(("apply_cb", u.reg_read(A.UC_ARM_REG_R0)))

    for addr in stubs:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_code, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_R0, 0x20000100)
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    out = collect_abi(uc)
    out["trace"] = trace
    out["stack_bytes"] = bytes(uc.mem_read(stack_addr, RENDER_STACK_SIZE))
    return out


ALL_READY = {(0x14, i) for i in range(5)} | {(0x15, i) for i in range(4)}


def build_drawdown_scenarios(rng: random.Random, extra_cases: int) -> list[dict[str, Any]]:
    scenarios: list[dict[str, Any]] = [
        {
            "label": "null_buffer",
            "buf_ptr": 0,
            "ready_set": set(ALL_READY),
            "stack_index": 0,
            "tokens": [0x1111, 0, 0, 0],
            "dirty": 0,
            "token_ret": 0x2222,
            "visible_ret": 1,
        },
        {
            "label": "not_ready_8_of_9",
            "buf_ptr": BUF_ADDR,
            "ready_set": ALL_READY - {(0x15, 3)},
            "stack_index": 0,
            "tokens": [0x1111, 0, 0, 0],
            "dirty": 0,
            "token_ret": 0x2222,
            "visible_ret": 1,
        },
        {
            "label": "ready_visible_clean_same_token",
            "buf_ptr": BUF_ADDR,
            "ready_set": set(ALL_READY),
            "stack_index": 0,
            "tokens": [0x2222, 0, 0, 0],
            "dirty": 0,
            "token_ret": 0x2222,
            "visible_ret": 1,
        },
        {
            "label": "ready_hidden_dirty_diff_token",
            "buf_ptr": BUF_ADDR,
            "ready_set": set(ALL_READY),
            "stack_index": 1,
            "tokens": [0x1000, 0x1111, 0, 0],
            "dirty": 1,
            "token_ret": 0x2222,
            "visible_ret": 0,
        },
        {
            "label": "ready_visible_clean_diff_token",
            "buf_ptr": BUF_ADDR,
            "ready_set": set(ALL_READY),
            "stack_index": 0,
            "tokens": [0xAAAA, 0, 0, 0],
            "dirty": 0,
            "token_ret": 0xBBBB,
            "visible_ret": 1,
        },
    ]
    for idx in range(extra_cases):
        ready = set(ALL_READY)
        if rng.random() < 0.25:
            ready.remove(rng.choice(sorted(ALL_READY)))
        scenarios.append(
            {
                "label": f"random_{idx}",
                "buf_ptr": 0 if rng.random() < 0.15 else BUF_ADDR,
                "ready_set": ready,
                "stack_index": rng.randint(0, 2),
                "tokens": [rng.getrandbits(16) for _ in range(4)],
                "dirty": rng.randint(0, 1),
                "token_ret": rng.getrandbits(16),
                "visible_ret": rng.randint(0, 1),
            }
        )
    return scenarios


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a.get("stack_bytes") == b.get("stack_bytes")
    )


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 4,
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

    compiled, meta = compile_candidates()
    rng = random.Random(seed)
    direct_results: list[dict[str, Any]] = []

    fn_cases = [
        ("fn_001e4ae4_zero", 0x20000100, 0),
        ("fn_001e4ae4_nonzero_pos", 0x20000200, 1),
        ("fn_001e4ae4_nonzero_neg", 0x20000300, -5),
        ("fn_001e4ae4_random", rng.getrandbits(32), rng.randint(1, 0x7FFF)),
    ]
    c_fn, r_fn = compiled["fn_001e4ae4"]
    for label, arg, ret in fn_cases:
        orig = exec_fn_001e4ae4(image, None, b"", arg, ret)
        cand = exec_fn_001e4ae4(image, c_fn, r_fn, arg, ret)
        ok_abi = abi_ok(orig) and abi_ok(cand)
        ok_par = states_equal(orig, cand)
        direct_results.append(
            {
                "function": "fn_001e4ae4",
                "label": label,
                "abi_ok": ok_abi,
                "parity_ok": ok_par,
                "passed": ok_abi and ok_par,
            }
        )

    c_dtor, r_dtor = compiled["btlUI_CalcDtor"]
    for label, arg in [("dtor_null", 0), ("dtor_nonnull", 0x20001234)]:
        orig = exec_dtor(image, None, b"", arg)
        cand = exec_dtor(image, c_dtor, r_dtor, arg)
        ok_abi = abi_ok(orig) and abi_ok(cand)
        ok_par = orig["r4_r11"] == cand["r4_r11"] and orig["sp"] == cand["sp"] and orig["pc"] == cand["pc"]
        direct_results.append(
            {
                "function": "btlUI_CalcDtor",
                "label": label,
                "abi_ok": ok_abi,
                "parity_ok": ok_par,
                "passed": ok_abi and ok_par,
            }
        )

    c_dd, r_dd = compiled["btlUI_DrawDown_impl"]
    dd_scenarios = build_drawdown_scenarios(rng, cases)
    for sc in dd_scenarios:
        kw = {k: v for k, v in sc.items() if k != "label"}
        orig = exec_drawdown(image, None, b"", **kw)
        cand = exec_drawdown(image, c_dd, r_dd, **kw)
        ok_abi = abi_ok(orig) and abi_ok(cand)
        ok_par = states_equal(orig, cand)
        direct_results.append(
            {
                "function": "btlUI_DrawDown_impl",
                "label": sc["label"],
                "abi_ok": ok_abi,
                "parity_ok": ok_par,
                "passed": ok_abi and ok_par,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "fn_001e4ae4_wrong_nonzero_ret",
            "fn_001e4ae4",
            "return camp_func_002b89a0(arg) == 0 ? 0 : -1;",
            "return camp_func_002b89a0(arg) == 0 ? 0 : 1;",
        ),
        (
            "drawdown_wrong_ready_threshold",
            "btlUI_DrawDown_impl",
            "if (ready < 9) {",
            "if (ready < 8) {",
        ),
        (
            "drawdown_wrong_subbuf_offset",
            "btlUI_DrawDown_impl",
            "ui_func_001e0618(static_cast<u8*>(buf) + 0x2460u);",
            "ui_func_001e0618(static_cast<u8*>(buf) + 0x2464u);",
        ),
        (
            "drawdown_skip_dirty_clear",
            "btlUI_DrawDown_impl",
            "stack->dirty = 0;",
            "// mutant: dirty not cleared",
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, sym, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_compiled, _ = compile_candidates(mutant_src)
            m_code, m_rodata = m_compiled[sym]
            if sym == "fn_001e4ae4":
                orig_ref = exec_fn_001e4ae4(image, None, b"", 0x20000200, 1)
                m_res = exec_fn_001e4ae4(image, m_code, m_rodata, 0x20000200, 1)
            elif name == "drawdown_wrong_ready_threshold":
                kw = {k: v for k, v in dd_scenarios[1].items() if k != "label"}
                orig_ref = exec_drawdown(image, None, b"", **kw)
                m_res = exec_drawdown(image, m_code, m_rodata, **kw)
            elif name == "drawdown_wrong_subbuf_offset":
                kw = {k: v for k, v in dd_scenarios[4].items() if k != "label"}
                orig_ref = exec_drawdown(image, None, b"", **kw)
                m_res = exec_drawdown(image, m_code, m_rodata, **kw)
            else:
                kw = {k: v for k, v in dd_scenarios[3].items() if k != "label"}
                orig_ref = exec_drawdown(image, None, b"", **kw)
                m_res = exec_drawdown(image, m_code, m_rodata, **kw)
            controls.append({"name": name, "function": sym, "detected": not states_equal(orig_ref, m_res)})

    all_passed = all(x["passed"] for x in direct_results) and all(x["detected"] for x in controls)
    report = {
        "schema": 1,
        "span_address": hex(SPAN_ADDR),
        "span_orig_size_bytes": SPAN_ORIG_SIZE,
        "functions": FUNCTIONS,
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
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=4)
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
                "compiled_sizes": result["compiled_sizes"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
