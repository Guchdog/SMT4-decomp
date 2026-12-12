#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001fa408 (mapEpl_func_001fa408)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001fa408_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001fa408-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001FA408
FUNC_END = 0x001FA5DC
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 468 bytes

G_MAP_EPL_WORK_ADDR = 0x00447A10
MAP_EPL_WORK_SIZE = 0x188
MAP_EPL_ENTRY_COUNT = 16
MAP_EPL_ENTRY_SIZE = 0x18
MAP_EPL_ROW_SIZE = 0x18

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
ROWS_BASE = DATA_ADDR + 0x00020000
FORMAT_BUF_FALLBACK = DATA_ADDR + 0x00030000

ASD_MEM_ALLOC = 0x002C4B84
MAP_EPL_GET_ROW_COUNT = 0x002FB3B8
MAP_EPL_GET_ROW = 0x002C9BA4
UI_TEXT_FORMAT = 0x002BE7FC  # Thumb
ASD_FILE_LOAD_SYNC = 0x002C5E3C
EFF_PARTS_OPEN = 0x002A51DC
ASD_PART_SETUP2 = 0x002A3D50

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
    MAP_EPL_GET_ROW_COUNT: "MapEpl_GetRowCount",
    MAP_EPL_GET_ROW: "MapEpl_GetRow",
    ASD_FILE_LOAD_SYNC: "AsdFile_LoadSync",
    EFF_PARTS_OPEN: "EffParts_Open",
    ASD_PART_SETUP2: "AsdPart_Setup2",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass(frozen=True)
class RowSpec:
    group: int
    index: int
    x: int
    y: int
    z: int
    name: str


@dataclass(frozen=True)
class Scenario:
    label: str
    group: int
    index: int
    initial_work_ptr: int
    work_alloc_addr: int
    occupied_slots: tuple[int, ...]
    rows: tuple[RowSpec, ...]
    null_parts_on_calls: tuple[int, ...] = ()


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
    source: Path = SOURCE, symbol: str = "h18_001fa408_candidate"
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


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc_inst.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def pack_row(row: RowSpec) -> bytes:
    name_bytes = row.name.encode("ascii")[:15]
    return struct.pack(
        "<bbhhh16s",
        row.group,
        row.index,
        row.x,
        row.y,
        row.z,
        name_bytes.ljust(16, b"\x00"),
    )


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

    uc.mem_write(G_MAP_EPL_WORK_ADDR, struct.pack("<I", scenario.initial_work_ptr))
    if scenario.initial_work_ptr != 0:
        uc.mem_write(scenario.initial_work_ptr, b"\x00" * MAP_EPL_WORK_SIZE)
        for slot in scenario.occupied_slots:
            entry_addr = scenario.initial_work_ptr + 8 + slot * MAP_EPL_ENTRY_SIZE
            uc.mem_write(entry_addr + 0x10, struct.pack("<II", 0xCAFE0000 + slot, 0xBEEF0000 + slot))

    for idx, row in enumerate(scenario.rows):
        uc.mem_write(ROWS_BASE + idx * MAP_EPL_ROW_SIZE, pack_row(row))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(UI_TEXT_FORMAT, BX_LR_THUMB)

    allocated_size = 0
    load_call_idx = 0
    parts_call_idx = 0
    thumb_interwork_ok = True
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size, load_call_idx, parts_call_idx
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
            allocated_size = r3
            ptr = scenario.work_alloc_addr
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "MapEpl_GetRowCount":
            cnt = len(scenario.rows)
            uc_inst.reg_write(A.UC_ARM_REG_R0, cnt)
            trace.append({"name": name, "ret": cnt})
        elif name == "MapEpl_GetRow":
            row_ptr = ROWS_BASE + r0 * MAP_EPL_ROW_SIZE
            uc_inst.reg_write(A.UC_ARM_REG_R0, row_ptr)
            trace.append({"name": name, "index": r0, "ret": row_ptr})
        elif name == "AsdFile_LoadSync":
            path_str = read_cstr(uc_inst, r0, 128)
            stream_size = 0x1000 + load_call_idx
            uc_inst.mem_write(r1, struct.pack("<I", stream_size))
            res_ptr = DATA_ADDR + 0x00010000 + load_call_idx * 0x100
            load_call_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, res_ptr)
            trace.append(
                {
                    "name": name,
                    "path": path_str,
                    "flags": r2,
                    "user": r3,
                    "ret": res_ptr,
                }
            )
        elif name == "EffParts_Open":
            call_num = parts_call_idx
            parts_call_idx += 1
            if call_num in scenario.null_parts_on_calls:
                parts_ptr = 0
            else:
                parts_ptr = r0 + 0x80
            uc_inst.reg_write(A.UC_ARM_REG_R0, parts_ptr)
            trace.append({"name": name, "resource": r0, "ret": parts_ptr})
        elif name == "AsdPart_Setup2":
            floats_raw = bytes(uc_inst.mem_read(r1, 16))
            trace.append(
                {
                    "name": name,
                    "parts": r0,
                    "pos_addr": r1,
                    "floats_hex": floats_raw.hex(),
                }
            )

    def on_thumb_callee(uc_inst: unicorn.Uc, _address: int, _size: int, _user_data: Any) -> None:
        nonlocal thumb_interwork_ok
        cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR) & 0xFFFFFFFF
        is_thumb = (cpsr & 0x20) != 0
        if not is_thumb:
            thumb_interwork_ok = False
        dst = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        fmt_addr = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        arg_addr = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        fmt_str = read_cstr(uc_inst, fmt_addr, 64)
        arg_str = read_cstr(uc_inst, arg_addr, 32)
        formatted = fmt_str.replace("%s", arg_str, 1)
        uc_inst.mem_write(dst, formatted.encode("ascii", errors="replace") + b"\x00")
        trace.append(
            {
                "name": "UiText_Format",
                "thumb": is_thumb,
                "fmt": fmt_str,
                "arg": arg_str,
                "formatted": formatted,
            }
        )

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_thumb_callee, begin=UI_TEXT_FORMAT, end=UI_TEXT_FORMAT)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.group & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.index & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    emu_error: str | None = None
    try:
        uc.emu_start(entry, RETURN_ADDR, count=50000)
    except unicorn.UcError as exc:
        emu_error = str(exc)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    work_ptr = struct.unpack("<I", bytes(uc.mem_read(G_MAP_EPL_WORK_ADDR, 4)))[0]
    work_bytes = bytes(uc.mem_read(work_ptr, MAP_EPL_WORK_SIZE)) if work_ptr != 0 else b""

    return {
        "emu_error": emu_error,
        "thumb_interwork_ok": thumb_interwork_ok,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "trace": trace,
        "work_ptr": work_ptr,
        "work_bytes": work_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["emu_error"] is None
        and b["emu_error"] is None
        and a["thumb_interwork_ok"] == b["thumb_interwork_ok"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_size"] == b["allocated_size"]
        and a["trace"] == b["trace"]
        and a["work_ptr"] == b["work_ptr"]
        and a["work_bytes"] == b["work_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="empty_table_lazy_init",
            group=1,
            index=2,
            initial_work_ptr=0,
            work_alloc_addr=DATA_ADDR + 0x00001000,
            occupied_slots=(),
            rows=(),
        ),
        Scenario(
            label="matching_and_filtering",
            group=3,
            index=1,
            initial_work_ptr=0,
            work_alloc_addr=DATA_ADDR + 0x00002000,
            occupied_slots=(),
            rows=(
                RowSpec(-1, 1, 10, 20, 30, "skip_term"),
                RowSpec(3, 1, -120, 45, 300, "epl_a"),
                RowSpec(3, 2, 1, 2, 3, "skip_idx"),
                RowSpec(4, 1, 4, 5, 6, "skip_grp"),
                RowSpec(3, 1, 0, -512, 1024, "epl_b"),
            ),
        ),
        Scenario(
            label="negative_selector_match",
            group=0xFFFFFFFE,
            index=0xFFFFFFFD,
            initial_work_ptr=0,
            work_alloc_addr=DATA_ADDR + 0x00003000,
            occupied_slots=(),
            rows=(
                RowSpec(-1, -3, 1, 1, 1, "skip_neg1"),
                RowSpec(-2, -3, -7, 8, -9, "epl_neg"),
                RowSpec(-2, 3, 2, 2, 2, "skip_pos_idx"),
            ),
        ),
        Scenario(
            label="upper_bits_no_match",
            group=0x00000103,
            index=1,
            initial_work_ptr=0,
            work_alloc_addr=DATA_ADDR + 0x00004000,
            occupied_slots=(),
            rows=(
                RowSpec(3, 1, 10, 20, 30, "must_not_match"),
            ),
        ),
        Scenario(
            label="preexisting_work_and_null_parts",
            group=5,
            index=0,
            initial_work_ptr=DATA_ADDR + 0x00005000,
            work_alloc_addr=DATA_ADDR + 0x00006000,
            occupied_slots=(0,),
            rows=(
                RowSpec(5, 0, 100, 200, 300, "null_part"),
                RowSpec(5, 0, -50, 60, -70, "good_part"),
            ),
            null_parts_on_calls=(0,),
        ),
        Scenario(
            label="full_16_slots_overflow",
            group=7,
            index=7,
            initial_work_ptr=DATA_ADDR + 0x00007000,
            work_alloc_addr=DATA_ADDR + 0x00008000,
            occupied_slots=tuple(range(16)),
            rows=(
                RowSpec(7, 7, 11, 22, 33, "no_slot"),
            ),
        ),
    ]
    for idx in range(extra_cases):
        grp = rng.choice([-2, 0, 1, 2, 5])
        ix = rng.choice([-1, 0, 1, 2])
        row_count = rng.randint(1, 6)
        rand_rows = []
        for r_i in range(row_count):
            rg = rng.choice([-1, grp, grp + 1])
            ri = rng.choice([ix, ix + 1])
            rand_rows.append(
                RowSpec(
                    rg,
                    ri,
                    rng.randint(-1000, 1000),
                    rng.randint(-1000, 1000),
                    rng.randint(-1000, 1000),
                    f"r_{idx}_{r_i}",
                )
            )
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                group=grp & 0xFFFFFFFF,
                index=ix & 0xFFFFFFFF,
                initial_work_ptr=0 if idx % 2 == 0 else DATA_ADDR + 0x00009000 + idx * 0x400,
                work_alloc_addr=DATA_ADDR + 0x0000A000 + idx * 0x400,
                occupied_slots=(0, 1) if idx % 2 == 1 else (),
                rows=tuple(rand_rows),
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
            orig["emu_error"] is None
            and cand["emu_error"] is None
            and orig["thumb_interwork_ok"]
            and cand["thumb_interwork_ok"]
            and orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        expected_alloc = MAP_EPL_WORK_SIZE if scenario.initial_work_ptr == 0 else 0
        layout_ok = (
            orig["allocated_size"] == expected_alloc
            and cand["allocated_size"] == expected_alloc
            and cand["work_ptr"]
            == (scenario.work_alloc_addr if scenario.initial_work_ptr == 0 else scenario.initial_work_ptr)
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "group": scenario.group,
                "index": scenario.index,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_alloc_size",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapEplWork), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapEplWork) - 4u, 1u)",
            scenarios[0],
        ),
        (
            "wrong_group_narrow_cast",
            "static_cast<s32>(row->group) == static_cast<s32>(group)",
            "row->group == static_cast<s8>(group)",
            scenarios[3],  # upper_bits_no_match
        ),
        (
            "wrong_thumb_bit_cleared",
            "reinterpret_cast<void (*)(char*, const char*, ...)>(0x002BE7FDu)(dst, fmt, arg);",
            "reinterpret_cast<void (*)(char*, const char*, ...)>(0x002BE7FCu)(dst, fmt, arg);",
            scenarios[1],
        ),
        (
            "wrong_format_string",
            'UiText_Format(path, "effect_editor/%s.EPL", row->name);',
            'UiText_Format(path, "effect_editor/%s.epl", row->name);',
            scenarios[1],
        ),
        (
            "wrong_rot_nonzero",
            "entry.rot = 0.0f;",
            "entry.rot = 1.0f;",
            scenarios[1],
        ),
        (
            "wrong_load_flags",
            "entry.resource = AsdFile_LoadSync(path, &size, 1u, 0x80u);",
            "entry.resource = AsdFile_LoadSync(path, &size, 0u, 0x80u);",
            scenarios[1],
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
            "reason": "Callers at 0x001B9000 and 0x001BF6CC (FlowScript_DispatchNativeCommands) invoke mapEpl_func_001fa408(group, index) via standard ARM AAPCS; lazy manager allocation, row filtering, Thumb UiText_Format interworking, slot allocation, and AsdPart_Setup2 calls are verified directly.",
        },
        "limitations": [
            "All seven extern callees (AsdMem_Alloc at 0x002C4B84, MapEpl_GetRowCount at 0x002FB3B8, MapEpl_GetRow at 0x002C9BA4, Thumb UiText_Format at 0x002BE7FC, AsdFile_LoadSync at 0x002C5E3C, EffParts_Open at 0x002A51DC, and AsdPart_Setup2 at 0x002A3D50) are stubbed at their code.bin VAs with deterministic memory/return effects and Thumb/VFP/argument tracing.",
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
