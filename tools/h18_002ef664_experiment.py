#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002ef664 (MobiclipCtrlProcess_func_002ef664)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002ef664_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002ef664/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002EF664
FUNC_END = 0x002EF814
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 432 bytes

G_MOBICLIP_PROCESS_ADDR = 0x0044D048
MOBICLIP_PROCESS_GLOBAL_SIZE = 0x08
MOBICLIP_CTRL_PROCESS_SIZE = 0x74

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

ASD_MEM_ALLOC = 0x002C4B84
ASD_MEM_ZERO = 0x002C4B30
ASD_PROCESS_CREATE_MOVE = 0x002C5978
ASD_PROCESS_CREATE_MOVE_NC = 0x002C4C00
ASD_NODE_HAS_STATE = 0x0025B978
UI_TEXT_FORMAT = 0x002BE7FC  # Thumb in code.bin (blx)
ASD_STR_COPY = 0x002BF86C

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x99AABBCCDDEEFF00]

ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    ASD_MEM_ZERO: "AsdMem_Zero",
    ASD_PROCESS_CREATE_MOVE: "AsdProcess_CreateMove",
    ASD_PROCESS_CREATE_MOVE_NC: "AsdProcess_CreateMoveNc",
    ASD_NODE_HAS_STATE: "AsdNode_HasState",
    ASD_STR_COPY: "AsdStr_Copy",
}

THUMB_CALLEE_NAMES = {
    UI_TEXT_FORMAT: "UiText_Format",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass(frozen=True)
class Scenario:
    label: str
    movie_index: int
    flag: int
    has_state: int
    initial_global_byte: int
    ctrl_alloc_addr: int
    move_handle: int
    move_ncl_handle: int
    move_ncr_handle: int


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
    rodata = bytearray(b"".join(rodata_chunks))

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

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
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
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec])

    return bytes(mutable), bytes(rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_002ef664_candidate"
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


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 96) -> str:
    raw = bytes(uc_inst.mem_read(addr, max_len))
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

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    uc.mem_write(
        G_MOBICLIP_PROCESS_ADDR,
        bytes([scenario.initial_global_byte & 0xFF]) * MOBICLIP_PROCESS_GLOBAL_SIZE,
    )

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    for addr in THUMB_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_THUMB)

    allocated_size = 0
    trace: list[dict[str, Any]] = []

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size
        name = ARM_CALLEE_NAMES.get(address) or THUMB_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            allocated_size = r3
            ptr = scenario.ctrl_alloc_addr
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdMem_Zero":
            uc_inst.mem_write(r0, b"\x00" * r1)
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdProcess_CreateMove":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            proc_name = read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.move_handle)
            trace.append(
                {
                    "name": name,
                    "proc_name": proc_name,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": scenario.move_handle,
                }
            )
        elif name == "AsdProcess_CreateMoveNc":
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))
            proc_name = read_cstr(uc_inst, r0)
            ret = scenario.move_ncl_handle if proc_name == "Move NCL" else scenario.move_ncr_handle
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append(
                {
                    "name": name,
                    "proc_name": proc_name,
                    "args": [r1, r2, r3, s0, s1, s2, s3],
                    "ret": ret,
                }
            )
        elif name == "AsdNode_HasState":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.has_state & 0xFFFFFFFF)
            trace.append({"name": name, "ret": scenario.has_state & 0xFFFFFFFF})
        elif name == "UiText_Format":
            fmt = read_cstr(uc_inst, r1)
            arg2 = read_cstr(uc_inst, r2)
            arg3 = read_cstr(uc_inst, r3)
            if fmt == "%s/%s.moflex":
                formatted = f"{arg2}/{arg3}.moflex"
            else:
                formatted = fmt.replace("%s", arg2, 1).replace("%s", arg3, 1)
            encoded = formatted.encode("ascii") + b"\x00"
            uc_inst.mem_write(r0, encoded[:0x40])
            trace.append(
                {
                    "name": name,
                    "fmt": fmt,
                    "arg2": arg2,
                    "arg3": arg3,
                    "formatted": formatted,
                }
            )
        elif name == "AsdStr_Copy":
            src_str = read_cstr(uc_inst, r1)
            uc_inst.mem_write(r0, src_str.encode("ascii") + b"\x00")
            trace.append({"name": name, "dst": r0, "src": src_str})

    for addr in (*ARM_CALLEE_NAMES, *THUMB_CALLEE_NAMES):
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.movie_index & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.flag & 0xFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    global_after = bytes(uc.mem_read(G_MOBICLIP_PROCESS_ADDR, MOBICLIP_PROCESS_GLOBAL_SIZE))
    ctrl_after = bytes(uc.mem_read(scenario.ctrl_alloc_addr, MOBICLIP_CTRL_PROCESS_SIZE))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "trace": trace,
        "global_bytes": global_after,
        "ctrl_bytes": ctrl_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_size"] == b["allocated_size"]
        and a["trace"] == b["trace"]
        and a["global_bytes"] == b["global_bytes"]
        and a["ctrl_bytes"] == b["ctrl_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="has_state_1",
            movie_index=0,
            flag=1,
            has_state=1,
            initial_global_byte=0x5A,
            ctrl_alloc_addr=DATA_ADDR + 0x00001000,
            move_handle=0x11110001,
            move_ncl_handle=0x11110002,
            move_ncr_handle=0x11110003,
        ),
        Scenario(
            label="movie_neg1",
            movie_index=-1,
            flag=0,
            has_state=0,
            initial_global_byte=0x00,
            ctrl_alloc_addr=DATA_ADDR + 0x00002000,
            move_handle=0x22220001,
            move_ncl_handle=0x22220002,
            move_ncr_handle=0x22220003,
        ),
        Scenario(
            label="movie_0_normal",
            movie_index=0,
            flag=1,
            has_state=0,
            initial_global_byte=0x00,
            ctrl_alloc_addr=DATA_ADDR + 0x00003000,
            move_handle=0x33330001,
            move_ncl_handle=0x33330002,
            move_ncr_handle=0x33330003,
        ),
        Scenario(
            label="movie_3_flag18",
            movie_index=3,
            flag=2,
            has_state=0,
            initial_global_byte=0xFF,
            ctrl_alloc_addr=DATA_ADDR + 0x00004000,
            move_handle=0x44440001,
            move_ncl_handle=0x44440002,
            move_ncr_handle=0x44440003,
        ),
        Scenario(
            label="movie_0x0b_flag19",
            movie_index=0x0B,
            flag=0,
            has_state=0,
            initial_global_byte=0x00,
            ctrl_alloc_addr=DATA_ADDR + 0x00005000,
            move_handle=0x55550001,
            move_ncl_handle=0x55550002,
            move_ncr_handle=0x55550003,
        ),
        Scenario(
            label="movie_0x0d_flag19",
            movie_index=0x0D,
            flag=1,
            has_state=0,
            initial_global_byte=0x00,
            ctrl_alloc_addr=DATA_ADDR + 0x00006000,
            move_handle=0x66660001,
            move_ncl_handle=0x66660002,
            move_ncr_handle=0x66660003,
        ),
        Scenario(
            label="movie_0x10_flag19",
            movie_index=0x10,
            flag=0,
            has_state=0,
            initial_global_byte=0x00,
            ctrl_alloc_addr=DATA_ADDR + 0x00007000,
            move_handle=0x77770001,
            move_ncl_handle=0x77770002,
            move_ncr_handle=0x77770003,
        ),
        Scenario(
            label="movie_0x18_flag19",
            movie_index=0x18,
            flag=1,
            has_state=0,
            initial_global_byte=0x00,
            ctrl_alloc_addr=DATA_ADDR + 0x00008000,
            move_handle=0x88880001,
            move_ncl_handle=0x88880002,
            move_ncr_handle=0x88880003,
        ),
        Scenario(
            label="movie_0x19_flag19",
            movie_index=0x19,
            flag=0,
            has_state=0,
            initial_global_byte=0x00,
            ctrl_alloc_addr=DATA_ADDR + 0x00009000,
            move_handle=0x99990001,
            move_ncl_handle=0x99990002,
            move_ncr_handle=0x99990003,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                movie_index=rng.choice([-1, *range(0x1A)]),
                flag=rng.randint(0, 255),
                has_state=rng.choice([0, 0, 0, 1]),
                initial_global_byte=rng.randint(0, 255),
                ctrl_alloc_addr=DATA_ADDR + 0x00010000 + idx * 0x1000,
                move_handle=rng.randint(1, 0xFFFFFFFF),
                move_ncl_handle=rng.randint(1, 0xFFFFFFFF),
                move_ncr_handle=rng.randint(1, 0xFFFFFFFF),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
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
    scenarios = build_test_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        stored_proc = struct.unpack_from("<I", cand["global_bytes"], 4)[0]
        move_ptrs = struct.unpack_from("<III", cand["ctrl_bytes"], 0x00)
        layout_ok = (
            orig["allocated_size"] == MOBICLIP_CTRL_PROCESS_SIZE
            and cand["allocated_size"] == MOBICLIP_CTRL_PROCESS_SIZE
            and stored_proc == scenario.ctrl_alloc_addr
            and move_ptrs
            == (
                scenario.move_handle,
                scenario.move_ncl_handle,
                scenario.move_ncr_handle,
            )
            and cand["r0"] == scenario.move_handle
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "movie_index": scenario.movie_index,
                "flag": scenario.flag,
                "has_state": scenario.has_state,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    by_label = {s.label: s for s in scenarios}
    mutants = [
        (
            "wrong_alloc_size",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MobiclipCtrlProcess), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MobiclipCtrlProcess) - 4u, 1u)",
            by_label["movie_0_normal"],
        ),
        (
            "wrong_state_has_state",
            "ctrl->state = 9;",
            "ctrl->state = 8;",
            by_label["has_state_1"],
        ),
        (
            "wrong_movie3_flag18",
            "ctrl->flag_18 = 1u;",
            "ctrl->flag_18 = 0u;",
            by_label["movie_3_flag18"],
        ),
        (
            "wrong_movie18_flag19",
            "ctrl->flag_19 = 1u;",
            "ctrl->flag_19 = 0u;",
            by_label["movie_0x18_flag19"],
        ),
        (
            "wrong_neg1_flag5b",
            "ctrl->flag_5b = 1u;",
            "ctrl->flag_5b = 0u;",
            by_label["movie_neg1"],
        ),
        (
            "wrong_flag_1a",
            "ctrl->flag_1a = flag;",
            "ctrl->flag_1a = 0u;",
            by_label["movie_0_normal"],
        ),
        (
            "wrong_format_str",
            '"%s/%s.moflex"',
            '"%s/%s.mp4"',
            by_label["movie_0_normal"],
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
            "reason": "Two callers at 0x001ED438 (nn_sdk_func_001ed3f4+0x44) and 0x0023F38C (nn_sdk_func_0023f2f0+0x9c); direct differential harness covers all branches (HasState!=0, movie_index==-1, movie_index==3, movie_index in {0x0B,0x0D,0x10,0x18,0x19}, normal movie_index) and all memory/register/trace effects.",
        },
        "limitations": [
            "All seven extern callees (AsdMem_Alloc at 0x002C4B84, AsdMem_Zero at 0x002C4B30, AsdProcess_CreateMove at 0x002C5978, AsdProcess_CreateMoveNc at 0x002C4C00, AsdNode_HasState at 0x0025B978, UiText_Format Thumb at 0x002BE7FC, and AsdStr_Copy at 0x002BF86C) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/string tracing.",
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
