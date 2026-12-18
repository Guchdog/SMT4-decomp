#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0024fab8 (effPolygonTrack_func_0024fab8)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0024fab8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0024fab8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0024FAB8
FUNC_END = 0x0024FD10
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 600 bytes (520 B code + 80 B literal pool)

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
SELF_ADDR = DATA_ADDR + 0x0100
CFG_ADDR = DATA_ADDR + 0x0200
OLD_DATA_ADDR = DATA_ADDR + 0x0300
OLD_MESH_A_ADDR = DATA_ADDR + 0x0380
OLD_MESH_B_ADDR = DATA_ADDR + 0x03C0
NEW_DATA_ADDR = DATA_ADDR + 0x1000
NEW_MESH_A_ADDR = DATA_ADDR + 0x2000
NEW_MESH_B_ADDR = DATA_ADDR + 0x2100
NEW_COLORS_A_ADDR = DATA_ADDR + 0x3000
NEW_COLORS_B_ADDR = DATA_ADDR + 0x5000

EFF_MESH_DESTROY = 0x0024AF9C
ASD_MEM_FREE = 0x002C4360
ASD_MEM_ALLOC_ALIGN = 0x002C34A4
ASD_MEM_ZERO = 0x002C4B30
EFF_MESH_CREATE_STRIP = 0x00246B58
EFF_MESH_CREATE_FAN = 0x002D13D4
EFF_TRACK_DATA_APPLY_CONFIG = 0x003053C4

INDEX_TABLE_A = 0x004736F0
INDEX_TABLE_B = 0x004737CE
DEFAULT_RGBA_ADDR = 0x00472560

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9, A.UC_ARM_REG_D10, A.UC_ARM_REG_D11]
VFP_CALLEE_SENTINELS = [
    0x1122334455667788,
    0x99AABBCCDDEEFF00,
    0x0F1E2D3C4B5A6978,
    0x87654321FEDCBA98,
]

ARM_CALLEE_NAMES = {
    EFF_MESH_DESTROY: "EffMesh_Destroy",
    ASD_MEM_FREE: "AsdMem_Free",
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_MEM_ZERO: "AsdMem_Zero",
    EFF_MESH_CREATE_STRIP: "EffMesh_CreateStrip",
    EFF_MESH_CREATE_FAN: "EffMesh_CreateFan",
    EFF_TRACK_DATA_APPLY_CONFIG: "EffTrackData_ApplyConfig",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    count: int
    has_old_data: bool
    cfg_words: tuple[int, int, int, int, int, int, int]
    rgba: tuple[int, int, int, int]
    unused_r1: int = 0xCAFEBABE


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
    source: Path = SOURCE, symbol: str = "h18_0024fab8_candidate"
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
    # Override the 4-byte default RGBA table so non-zero color normalization is exercised.
    uc.mem_write(DEFAULT_RGBA_ADDR, bytes(scenario.rgba))

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Pre-fill self with sentinel bytes so untouched fields and overwritten config are verified.
    uc.mem_write(SELF_ADDR, b"\xAA" * 0x40)
    uc.mem_write(SELF_ADDR + 0x00, struct.pack("<I", scenario.count & 0xFFFFFFFF))
    old_ptr = OLD_DATA_ADDR if scenario.has_old_data else 0
    uc.mem_write(SELF_ADDR + 0x28, struct.pack("<I", old_ptr))

    if scenario.has_old_data:
        uc.mem_write(OLD_DATA_ADDR, b"\x00" * 0x20)
        uc.mem_write(OLD_DATA_ADDR + 0x10, struct.pack("<I", OLD_MESH_A_ADDR))
        uc.mem_write(OLD_DATA_ADDR + 0x14, struct.pack("<I", OLD_MESH_B_ADDR))

    uc.mem_write(CFG_ADDR, struct.pack("<7I", *scenario.cfg_words))

    # Pre-fill new allocation and color buffers with 0xCC to catch missing zero/writes.
    alloc_size = 0x1C + (scenario.count & 0xFFFF) * 2
    uc.mem_write(NEW_DATA_ADDR, b"\xCC" * max(0x100, alloc_size + 0x20))
    uc.mem_write(NEW_MESH_A_ADDR, struct.pack("<II", 0, NEW_COLORS_A_ADDR))
    uc.mem_write(NEW_MESH_B_ADDR, struct.pack("<II", 0, NEW_COLORS_B_ADDR))
    color_buf_bytes = max(0x40, ((scenario.count & 0xFFFF) + 2) * 0x10)
    uc.mem_write(NEW_COLORS_A_ADDR, b"\xDD" * color_buf_bytes)
    uc.mem_write(NEW_COLORS_B_ADDR, b"\xEE" * color_buf_bytes)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        s0, s1 = struct.unpack("<II", uc_inst.mem_read(sp, 8))

        if address == EFF_MESH_DESTROY:
            trace.append({"fn": "EffMesh_Destroy", "mesh": r0})
        elif address == ASD_MEM_FREE:
            trace.append({"fn": "AsdMem_Free", "ptr": r0})
        elif address == ASD_MEM_ALLOC_ALIGN:
            trace.append({
                "fn": "AsdMem_AllocAlign",
                "a0": r0,
                "a1": r1,
                "a2": r2,
                "size": r3,
                "align": s0,
                "flag": s1,
            })
            uc_inst.reg_write(A.UC_ARM_REG_R0, NEW_DATA_ADDR)
        elif address == ASD_MEM_ZERO:
            trace.append({"fn": "AsdMem_Zero", "ptr": r0, "size": r1})
            if r1 > 0:
                uc_inst.mem_write(r0, b"\x00" * r1)
        elif address == EFF_MESH_CREATE_STRIP:
            trace.append({
                "fn": "EffMesh_CreateStrip",
                "count": r0,
                "seg": r1,
                "table": r2,
                "a3": r3,
                "stride": s0,
            })
            uc_inst.reg_write(A.UC_ARM_REG_R0, NEW_MESH_A_ADDR)
        elif address == EFF_MESH_CREATE_FAN:
            trace.append({
                "fn": "EffMesh_CreateFan",
                "count": r0,
                "a1": r1,
                "a2": r2,
                "a3": r3,
                "table": s0,
                "stride": s1,
            })
            uc_inst.reg_write(A.UC_ARM_REG_R0, NEW_MESH_B_ADDR)
        elif address == EFF_TRACK_DATA_APPLY_CONFIG:
            trace.append({"fn": "EffTrackData_ApplyConfig", "track_data": r0, "tail_cfg": r1})

    uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=EFF_MESH_DESTROY, end=EFF_MESH_DESTROY)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=ASD_MEM_FREE, end=ASD_MEM_FREE)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=ASD_MEM_ALLOC_ALIGN, end=ASD_MEM_ALLOC_ALIGN)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=ASD_MEM_ZERO, end=ASD_MEM_ZERO)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=EFF_MESH_CREATE_STRIP, end=EFF_MESH_CREATE_STRIP)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=EFF_MESH_CREATE_FAN, end=EFF_MESH_CREATE_FAN)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=EFF_TRACK_DATA_APPLY_CONFIG, end=EFF_TRACK_DATA_APPLY_CONFIG)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.unused_r1 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, CFG_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = INJECT_ADDR if cand_code is not None else FUNC_ADDR
    error = None
    try:
        uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)
    except unicorn.UcError as exc:
        error = f"{type(exc).__name__}: {exc}"

    end_pc = uc.reg_read(A.UC_ARM_REG_PC)
    end_sp = uc.reg_read(A.UC_ARM_REG_SP)
    callee_after = [uc.reg_read(r) for r in CALLEE_REGS]
    vfp_after = [uc.reg_read(r) for r in VFP_CALLEE_REGS]
    abi_ok = (
        error is None
        and end_pc == RETURN_ADDR
        and end_sp == SP_INIT
        and callee_after == CALLEE_SENTINELS
        and vfp_after == VFP_CALLEE_SENTINELS
    )

    self_bytes = bytes(uc.mem_read(SELF_ADDR, 0x30))
    new_data_bytes = bytes(uc.mem_read(NEW_DATA_ADDR, alloc_size + 0x10))
    colors_a_bytes = bytes(uc.mem_read(NEW_COLORS_A_ADDR, color_buf_bytes))
    colors_b_bytes = bytes(uc.mem_read(NEW_COLORS_B_ADDR, color_buf_bytes))

    return {
        "error": error,
        "abi_ok": abi_ok,
        "end_pc": hex(end_pc),
        "end_sp": hex(end_sp),
        "callee_after": callee_after,
        "vfp_after": vfp_after,
        "self_hex": self_bytes.hex(),
        "new_data_hex": new_data_bytes.hex(),
        "colors_a_hex": colors_a_bytes.hex(),
        "colors_b_hex": colors_b_bytes.hex(),
        "trace": trace,
    }


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="count_zero_no_old_data",
            count=0,
            has_old_data=False,
            cfg_words=(3, 0x11223344, 0x55667788, 0x99AABBCC, 0xDDEEFF00, 1, 2),
            rgba=(255, 128, 64, 32),
        ),
        Scenario(
            label="count_zero_with_old_data",
            count=0,
            has_old_data=True,
            cfg_words=(0x00010005, 0xA5A5A5A5, 10, 20, 30, 40, 50),
            rgba=(10, 20, 30, 40),
        ),
        Scenario(
            label="count_one_no_old_data_real_zero_rgba",
            count=1,
            has_old_data=False,
            cfg_words=(4, 0, 0x11, 0x22, 0x33, 0x44, 0x55),
            rgba=(0, 0, 0, 0),
        ),
        Scenario(
            label="count_one_with_old_data_nonzero_rgba",
            count=1,
            has_old_data=True,
            cfg_words=(0xFFFF0007, 0x12345678, 0x9, 0xA, 0xB, 0xC, 0xD),
            rgba=(255, 200, 100, 1),
        ),
        Scenario(
            label="count_four_with_old_data",
            count=4,
            has_old_data=True,
            cfg_words=(12, 0xDEADBEEF, 0x101, 0x202, 0x303, 0x404, 0x505),
            rgba=(1, 127, 254, 255),
        ),
        Scenario(
            label="count_high_bits_trunc_to_zero",
            count=0x00010000,
            has_old_data=True,
            cfg_words=(0x12340009, 0x87654321, 0xAA, 0xBB, 0xCC, 0xDD, 0xEE),
            rgba=(255, 255, 255, 255),
        ),
        Scenario(
            label="count_high_bits_trunc_to_three",
            count=0x00020003,
            has_old_data=False,
            cfg_words=(0xABCD0002, 0x0F0E0D0C, 7, 8, 9, 10, 11),
            rgba=(17, 51, 153, 221),
        ),
    ]
    rng = random.Random(seed)
    for idx in range(random_cases):
        count = rng.randint(1, 16)
        if rng.random() < 0.25:
            count |= rng.randint(1, 5) << 16
        cfg_words = tuple(rng.getrandbits(32) for _ in range(7))
        rgba = tuple(rng.randint(0, 255) for _ in range(4))
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                count=count,
                has_old_data=rng.choice([False, True]),
                cfg_words=cfg_words,  # type: ignore[arg-type]
                rgba=rgba,  # type: ignore[arg-type]
                unused_r1=rng.getrandbits(32),
            )
        )
    return scenarios


def compare_runs(orig: dict[str, Any], cand: dict[str, Any]) -> tuple[bool, list[str]]:
    diffs: list[str] = []
    for key in ("self_hex", "new_data_hex", "colors_a_hex", "colors_b_hex", "trace"):
        if orig[key] != cand[key]:
            diffs.append(key)
    return len(diffs) == 0, diffs


def run_negative_controls(image: bytes, base_source: str) -> list[dict[str, Any]]:
    mutants: list[tuple[str, str, str, Scenario]] = [
        (
            "skip_config_copy_on_zero",
            "    self->config = *cfg;\n    if (self->count == 0u) {\n        return;\n    }",
            "    if (self->count == 0u) {\n        return;\n    }\n    self->config = *cfg;",
            Scenario(
                label="neg_cfg_copy",
                count=0,
                has_old_data=False,
                cfg_words=(3, 1, 2, 3, 4, 5, 6),
                rgba=(0, 0, 0, 0),
            ),
        ),
        (
            "single_inv255_multiply",
            "    return (static_cast<f32>(channel) * inv255) * inv255;",
            "    return static_cast<f32>(channel) * inv255;",
            Scenario(
                label="neg_single_mul",
                count=2,
                has_old_data=False,
                cfg_words=(4, 0, 1, 2, 3, 4, 5),
                rgba=(255, 128, 64, 32),
            ),
        ),
        (
            "wrong_alloc_element_size",
            "sizeof(EffPolygonTrackData)) + static_cast<u32>(count) * 2u",
            "sizeof(EffPolygonTrackData)) + static_cast<u32>(count) * 4u",
            Scenario(
                label="neg_alloc_size",
                count=3,
                has_old_data=False,
                cfg_words=(4, 0, 1, 2, 3, 4, 5),
                rgba=(10, 20, 30, 40),
            ),
        ),
        (
            "skip_old_mesh_b_destroy",
            "        EffMesh_Destroy(old_data->mesh_b);\n",
            "",
            Scenario(
                label="neg_destroy_b",
                count=2,
                has_old_data=True,
                cfg_words=(4, 0, 1, 2, 3, 4, 5),
                rgba=(10, 20, 30, 40),
            ),
        ),
        (
            "wrong_tail_config_offset",
            "EffTrackData_ApplyConfig(track_data, cfg->tail_config);",
            "EffTrackData_ApplyConfig(track_data, cfg);",
            Scenario(
                label="neg_tail_cfg",
                count=2,
                has_old_data=False,
                cfg_words=(4, 0, 1, 2, 3, 4, 5),
                rgba=(10, 20, 30, 40),
            ),
        ),
    ]

    results: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        for name, target, replacement, scenario in mutants:
            if base_source.count(target) != 1:
                raise RuntimeError(f"mutant anchor not unique for {name}: {target!r}")
            mut_path = Path(tmp) / f"{name}.cpp"
            mut_path.write_text(base_source.replace(target, replacement), encoding="utf-8")
            mut_code, mut_rodata, _ = compile_candidate(mut_path)
            orig = execute_case(image, None, b"", scenario)
            mut = execute_case(image, mut_code, mut_rodata, scenario)
            parity_ok, diffs = compare_runs(orig, mut)
            detected = (not parity_ok) or (not mut["abi_ok"])
            results.append({"name": name, "detected": detected, "diffs": diffs})
    return results


def run(
    image_path: Path,
    output_dir: Path,
    seed: int = 19,
    cases: int = 4,
    overwrite: bool = False,
) -> dict[str, Any]:
    if output_dir.exists() and any(output_dir.iterdir()) and not overwrite:
        raise FileExistsError(f"output directory not empty: {output_dir}")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    image_sha = hashlib.sha256(image).hexdigest()
    if image_sha != REFERENCE_SHA256:
        raise RuntimeError(f"code.bin SHA-256 mismatch: {image_sha} != {REFERENCE_SHA256}")

    cand_code, cand_rodata, meta = compile_candidate()
    scenarios = build_scenarios(seed=seed, random_cases=cases)

    case_results: list[dict[str, Any]] = []
    all_passed = True
    for scenario in scenarios:
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)
        parity_ok, diffs = compare_runs(orig, cand)
        abi_ok = bool(orig["abi_ok"] and cand["abi_ok"])
        passed = bool(parity_ok and abi_ok)
        all_passed = all_passed and passed
        case_results.append(
            {
                "label": scenario.label,
                "count": scenario.count,
                "has_old_data": scenario.has_old_data,
                "rgba": list(scenario.rgba),
                "orig_abi_ok": orig["abi_ok"],
                "cand_abi_ok": cand["abi_ok"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "diffs": diffs,
                "passed": passed,
                "orig_error": orig["error"],
                "cand_error": cand["error"],
            }
        )

    neg_results = run_negative_controls(image, SOURCE.read_text(encoding="utf-8"))
    neg_passed = all(r["detected"] for r in neg_results)

    report = {
        "address": hex(FUNC_ADDR),
        "end_address": hex(FUNC_END),
        "orig_size_bytes": ORIG_SIZE,
        "image_sha256": image_sha,
        **meta,
        "direct": {
            "cases": len(case_results),
            "passed": all_passed,
            "results": case_results,
        },
        "negative_controls": neg_results,
        "passed": bool(all_passed and neg_passed),
    }

    (output_dir / "report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=19)
    parser.add_argument("--cases", type=int, default=4)
    parser.add_argument("--overwrite", action="store_true")
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    report = run(
        image_path=args.image,
        output_dir=args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "address": report["address"],
                "candidate_size_bytes": report["candidate_size_bytes"],
                "rodata_size_bytes": report["rodata_size_bytes"],
                "cases": report["direct"]["cases"],
                "mutants_detected": sum(1 for r in report["negative_controls"] if r["detected"]),
                "mutants_total": len(report["negative_controls"]),
                "passed": report["passed"],
            },
            indent=2,
        )
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
