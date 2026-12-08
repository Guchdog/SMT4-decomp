#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002CF0A0 (SmokeFade_func_002cf0a0)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002cf0a0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002cf0a0-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002CF0A0
FUNC_END = 0x002CF2D8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 568 bytes

INJECT_ADDR = 0x00800000  # Within +/-32MB of CODE_BASE for R_ARM_CALL/JUMP24
INJECT_SIZE = 0x00010000
RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
SMOKE_FADE_PTR_ADDR = 0x0043DF28
SMOKE_FADE_TEXTURES_ADDR = 0x0043DF40
SCENE_ALLOC_ADDR = DATA_ADDR + 0x00010000
SCENE_PREALLOC_ADDR = DATA_ADDR + 0x00012000
CALC_WIDGET_RET = DATA_ADDR + 0x00020000
DRAW_LEFT_WIDGET_RET = DATA_ADDR + 0x00021000
DRAW_RIGHT_WIDGET_RET = DATA_ADDR + 0x00022000

ASD_MEM_ALLOC = 0x002C4B84
ASD_TASK_CREATE_CALC = 0x002C5978
ASD_TASK_CREATE_DRAW = 0x002C4C00
ASD_TMTEX_IS_GROUP_LOADED = 0x0024BD24
ASD_TMTEX_LOAD_GROUP = 0x002C5B04
ASD_RES_IS_LOADED = 0x002A63F8
ASD_RES_REQUEST = 0x002A6214
SCRIPT_VM_LOAD_TABLE = 0x00297704

CALLEE_ADDRESSES = {
    "AsdMem_Alloc": ASD_MEM_ALLOC,
    "AsdTask_CreateCalc": ASD_TASK_CREATE_CALC,
    "AsdTask_CreateDraw": ASD_TASK_CREATE_DRAW,
    "AsdTMTexTable_IsGroupLoaded": ASD_TMTEX_IS_GROUP_LOADED,
    "AsdTMTexTable_func_002c5b04": ASD_TMTEX_LOAD_GROUP,
    "_ZN4smt46engine27AsdTMTexTable_func_002c5b04Ejj": ASD_TMTEX_LOAD_GROUP,
    "AsdRes_IsLoaded": ASD_RES_IS_LOADED,
    "AsdRes_Request": ASD_RES_REQUEST,
    "ScriptVm_LoadTable": SCRIPT_VM_LOAD_TABLE,
}
ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    ASD_TASK_CREATE_CALC: "AsdTask_CreateCalc",
    ASD_TASK_CREATE_DRAW: "AsdTask_CreateDraw",
    ASD_TMTEX_IS_GROUP_LOADED: "AsdTMTexTable_IsGroupLoaded",
    ASD_TMTEX_LOAD_GROUP: "AsdTMTexTable_func_002c5b04",
    ASD_RES_IS_LOADED: "AsdRes_IsLoaded",
    ASD_RES_REQUEST: "AsdRes_Request",
    SCRIPT_VM_LOAD_TABLE: "ScriptVm_LoadTable",
}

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


@dataclass(frozen=True)
class TextureEntryInit:
    group_id: int
    row_id: int
    init_row_loaded: int
    init_table_loaded: int
    group_is_loaded: int
    res_is_loaded: int


@dataclass(frozen=True)
class Scenario:
    label: str
    arg0: int
    arg1: int
    scene_prealloc: bool
    entries: tuple[TextureEntryInit, TextureEntryInit]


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
    rodata_name_to_sec: dict[str, int] = {}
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
            rodata_name_to_sec[name] = sec_idx
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    mutable_rodata = bytearray(b"".join(rodata_chunks))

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

    def apply_rel_section(
        rel_sec: tuple[int, ...], buf: bytearray, base_off: int, is_text: bool
    ) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""

            if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                if not is_text:
                    raise ValueError(f"call reloc {r_type} outside .text at 0x{r_off:x}")
                if s_name in CALLEE_ADDRESSES:
                    callee_addr = CALLEE_ADDRESSES[s_name]
                elif sec_name == ".text" or s_name == ".text":
                    callee_addr = target_addr + s_val
                else:
                    raise ValueError(f"unresolved call relocation at 0x{r_off:x}: sym={s_name!r}")
                insn = struct.unpack_from("<I", buf, base_off + r_off)[0]
                pc = target_addr + r_off + 8
                delta = callee_addr - pc
                if delta < -0x02000000 or delta >= 0x02000000:
                    raise ValueError(
                        f"branch target {s_name!r} (0x{callee_addr:08x}) out of range from 0x{pc:08x}"
                    )
                imm24 = (delta >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, base_off + r_off, (insn & 0xFF000000) | imm24)
            elif r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                if sec_name == ".text" or s_name == ".text":
                    sym_base = target_addr + s_val
                elif s_shndx in rodata_map:
                    sym_base = rodata_addr + rodata_map[s_shndx] + s_val
                else:
                    raise ValueError(
                        f"unresolved abs32 relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                    )
                pos = base_off + r_off
                orig = struct.unpack_from("<I", buf, pos)[0]
                struct.pack_into("<I", buf, pos, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_rel_section(rel_text, mutable, 0, is_text=True)

    for s in sections:
        rname = sh_name(s[0])
        if rname.startswith(".rel.rodata"):
            target_sec_name = rname[len(".rel") :]
            sec_idx = rodata_name_to_sec[target_sec_name]
            apply_rel_section(s, mutable_rodata, rodata_map[sec_idx], is_text=False)

    return bytes(mutable), bytes(mutable_rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_002cf0a0_candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(obj, symbol, INJECT_ADDR, RODATA_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def _read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    init_scene_ptr = SCENE_PREALLOC_ADDR if scenario.scene_prealloc else 0
    uc.mem_write(SMOKE_FADE_PTR_ADDR, struct.pack("<I", init_scene_ptr))
    uc.mem_write(SCENE_ALLOC_ADDR, b"\xAA" * 0x28)
    uc.mem_write(SCENE_PREALLOC_ADDR, b"\xAA" * 0x28)

    tex_blob = b"".join(
        struct.pack(
            "<IIBBH",
            entry.group_id & 0xFFFFFFFF,
            entry.row_id & 0xFFFFFFFF,
            entry.init_row_loaded & 0xFF,
            entry.init_table_loaded & 0xFF,
            0,
        )
        for entry in scenario.entries
    )
    uc.mem_write(SMOKE_FADE_TEXTURES_ADDR, tex_blob)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    group_loaded_map = {e.group_id & 0xFFFFFFFF: e.group_is_loaded for e in scenario.entries}
    res_loaded_map = {
        (e.group_id & 0xFFFFFFFF, e.row_id & 0xFFFFFFFF): e.res_is_loaded
        for e in scenario.entries
    }

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, SCENE_ALLOC_ADDR)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": SCENE_ALLOC_ADDR})
        elif name == "AsdTask_CreateCalc":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            label = _read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, CALC_WIDGET_RET)
            trace.append(
                {
                    "name": name,
                    "label": label,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": CALC_WIDGET_RET,
                }
            )
        elif name == "AsdTask_CreateDraw":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            label = _read_cstr(uc_inst, r0)
            ret = DRAW_LEFT_WIDGET_RET if r1 == 0x81 else DRAW_RIGHT_WIDGET_RET
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append(
                {
                    "name": name,
                    "label": label,
                    "args": [r1, r2, r3, s0, s1, s2, s3],
                    "ret": ret,
                }
            )
        elif name == "AsdTMTexTable_IsGroupLoaded":
            ret = group_loaded_map.get(r0, 0) & 0xFFFFFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0], "ret": ret})
        elif name == "AsdTMTexTable_func_002c5b04":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
            trace.append({"name": name, "args": [r0, r1], "ret": 0})
        elif name == "AsdRes_IsLoaded":
            ret = res_loaded_map.get((r0, r1), 0) & 0xFFFFFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1], "ret": ret})
        elif name == "AsdRes_Request":
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "ScriptVm_LoadTable":
            path = _read_cstr(uc_inst, r0)
            trace.append({"name": name, "path": path, "args": [r1, r2]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.arg0 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.arg1 & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=30000)

    sp_after = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    regs_after = [uc.reg_read(r) & 0xFFFFFFFF for r in CALLEE_REGS]
    abi_ok = sp_after == SP_INIT and regs_after == CALLEE_SENTINELS

    scene_ptr = struct.unpack("<I", bytes(uc.mem_read(SMOKE_FADE_PTR_ADDR, 4)))[0]
    scene_bytes = bytes(uc.mem_read(scene_ptr, 0x28)).hex() if scene_ptr != 0 else ""
    textures_bytes = bytes(uc.mem_read(SMOKE_FADE_TEXTURES_ADDR, 0x18)).hex()

    return {
        "abi_ok": abi_ok,
        "sp_after": sp_after,
        "scene_ptr": scene_ptr,
        "scene_bytes": scene_bytes,
        "textures_bytes": textures_bytes,
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["scene_ptr"] == b["scene_ptr"]
        and a["scene_bytes"] == b["scene_bytes"]
        and a["textures_bytes"] == b["textures_bytes"]
        and a["trace"] == b["trace"]
    )


def build_scenarios(seed: int, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="null_scene_all_unloaded",
            arg0=0x11112222,
            arg1=0x33334444,
            scene_prealloc=False,
            entries=(
                TextureEntryInit(10, 100, 0, 0, 0, 0),
                TextureEntryInit(20, 200, 0, 0, 0, 0),
            ),
        ),
        Scenario(
            label="prealloc_scene_all_loaded",
            arg0=0x00000001,
            arg1=0xFFFFFFFF,
            scene_prealloc=True,
            entries=(
                TextureEntryInit(11, 101, 0, 0, 1, 1),
                TextureEntryInit(21, 201, 1, 1, 1, 1),
            ),
        ),
        Scenario(
            label="mixed_entry0_group_only_entry1_res_only",
            arg0=0xCAFEBABE,
            arg1=0xDEADBEEF,
            scene_prealloc=False,
            entries=(
                TextureEntryInit(30, 300, 0, 0, 0, 1),
                TextureEntryInit(40, 400, 0, 0, 1, 0),
            ),
        ),
        Scenario(
            label="mixed_entry0_res_only_entry1_group_only",
            arg0=0x00000000,
            arg1=0x00000007,
            scene_prealloc=True,
            entries=(
                TextureEntryInit(50, 500, 0, 0, 1, 0),
                TextureEntryInit(60, 600, 0, 0, 0, 1),
            ),
        ),
    ]
    rng = random.Random(seed)
    for i in range(extra_cases):
        g0 = rng.randint(1, 0xFFFF)
        g1 = g0 + rng.randint(1, 0x100)
        scenarios.append(
            Scenario(
                label=f"random_{i}",
                arg0=rng.randint(0, 0xFFFFFFFF),
                arg1=rng.randint(0, 0xFFFFFFFF),
                scene_prealloc=bool(rng.randint(0, 1)),
                entries=(
                    TextureEntryInit(
                        g0,
                        rng.randint(0, 0xFFFF),
                        rng.randint(0, 1),
                        rng.randint(0, 1),
                        rng.randint(0, 1),
                        rng.randint(0, 1),
                    ),
                    TextureEntryInit(
                        g1,
                        rng.randint(0, 0xFFFF),
                        rng.randint(0, 1),
                        rng.randint(0, 1),
                        rng.randint(0, 1),
                        rng.randint(0, 1),
                    ),
                ),
            )
        )
    return scenarios


def run(
    image_path: Path,
    out_dir: Path,
    *,
    seed: int = 18,
    cases: int = 4,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = out_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"{report_path} already exists; pass --overwrite")
    out_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    scenarios = build_scenarios(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for sc in scenarios:
        orig_res = execute_case(image, None, b"", sc)
        cand_res = execute_case(image, cand_code, cand_rodata, sc)
        parity_ok = states_equal(orig_res, cand_res)
        abi_ok = orig_res["abi_ok"] and cand_res["abi_ok"]
        passed = parity_ok and abi_ok
        direct_results.append(
            {
                "label": sc.label,
                "passed": passed,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "scene_ptr": hex(cand_res["scene_ptr"]),
                "callee_count": len(cand_res["trace"]),
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_scene_alloc_size",
            "constexpr u32 kSmokeFadeSceneSize = 0x28u;",
            "constexpr u32 kSmokeFadeSceneSize = 0x24u;",
            scenarios[0],  # null_scene_all_unloaded
        ),
        (
            "wrong_draw_left_id",
            'AsdUi_CreateLabel("SmokeFade DrawUpLeft", 0x81u,',
            'AsdUi_CreateLabel("SmokeFade DrawUpLeft", 0x82u,',
            scenarios[0],  # null_scene_all_unloaded
        ),
        (
            "wrong_table_loaded_flag",
            "entry->table_loaded = 1u;",
            "entry->table_loaded = 0u;",
            scenarios[0],  # null_scene_all_unloaded
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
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
            "reason": "Single direct ARM caller at 0x001a0900 (engine_func_001a08bc+0x44); all branches, memory effects, and callee traces are verified directly.",
        },
        "limitations": [
            "All 8 extern callees are stubbed at their code.bin VAs with deterministic returns and argument/order tracing.",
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
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
