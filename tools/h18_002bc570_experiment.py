#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002bc570 (AsdGxRenderSystem_func_002bc570)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002bc570_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002bc570/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002BC570
FUNC_END = 0x002BC744
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 468 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00010000
TARGET_ADDR = DATA_ADDR + 0x1000
LAYERS_ADDR = DATA_ADDR + 0x2000
TARGET_SIZE = 0x3C
LAYER_DESC_SIZE = 0x18

ASD_GX_ALLOC_VRAM = 0x002BF798
ASD_GX_ALLOC_HEAP = 0x002C54F0
ASD_GPU_ADDRESS = 0x002BC300

FMT_RGBA4 = 0x8056
FMT_RGB5_A1 = 0x8057
FMT_RGBA8 = 0x8058
FMT_DEPTH16 = 0x81A5
FMT_DEPTH24_STENCIL8 = 0x88F0
FMT_RGB565 = 0x8D62

MEM_VRAM = 0x10000
MEM_FCRAM = 0x20000
MEM_OTHER = 0x30000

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
    ASD_GX_ALLOC_VRAM: "AsdGx_AllocVram",
    ASD_GX_ALLOC_HEAP: "AsdGx_AllocHeap",
    ASD_GPU_ADDRESS: "AsdGpu_Address",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class LayerInput:
    fmt: int
    width: int
    height: int
    memory_kind: int
    field_10: int
    field_14: int


@dataclass(frozen=True)
class Scenario:
    label: str
    layers: tuple[LayerInput, LayerInput]
    allocate: int
    initial_target_byte: int
    alloc_base: int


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
    source: Path = SOURCE, symbol: str = "h18_002bc570_candidate"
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

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    uc.mem_write(TARGET_ADDR, bytes([scenario.initial_target_byte & 0xFF]) * TARGET_SIZE)
    packed_layers = b"".join(
        struct.pack(
            "<IIIIII",
            layer.fmt & 0xFFFFFFFF,
            layer.width & 0xFFFFFFFF,
            layer.height & 0xFFFFFFFF,
            layer.memory_kind & 0xFFFFFFFF,
            layer.field_10 & 0xFFFFFFFF,
            layer.field_14 & 0xFFFFFFFF,
        )
        for layer in scenario.layers
    )
    uc.mem_write(LAYERS_ADDR, packed_layers)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    alloc_seq = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_seq
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdGx_AllocVram":
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            ret = (scenario.alloc_base + alloc_seq * 0x1000) & 0xFFFFFFFF
            alloc_seq += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0, s1], "ret": ret})
        elif name == "AsdGx_AllocHeap":
            (s0,) = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))
            ret = (scenario.alloc_base + 0x800000 + alloc_seq * 0x1000) & 0xFFFFFFFF
            alloc_seq += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ret})
        elif name == "AsdGpu_Address":
            ret = ((r0 ^ 0x18000000) + 0x100) & 0xFFFFFFFF if r0 != 0 else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "args": [r0], "ret": ret})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, TARGET_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, LAYERS_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.allocate & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    return {
        "target_bytes": bytes(uc.mem_read(TARGET_ADDR, TARGET_SIZE)),
        "trace": trace,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d9": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["target_bytes"] == b["target_bytes"]
        and a["trace"] == b["trace"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="rgba4_depth16_vram_fcram_alloc",
            layers=(
                LayerInput(FMT_RGBA4, 400, 240, MEM_VRAM, 0x11111111, 0xAAAA0001),
                LayerInput(FMT_DEPTH16, 256, 128, MEM_FCRAM, 0x22222222, 0xBBBB0002),
            ),
            allocate=1,
            initial_target_byte=0x5A,
            alloc_base=0x1F000000,
        ),
        Scenario(
            label="rgb5a1_rgba8_other_alloc",
            layers=(
                LayerInput(FMT_RGB5_A1, 320, 240, MEM_OTHER, 0x33333333, 0xCCCC0003),
                LayerInput(FMT_RGBA8, 512, 256, MEM_VRAM, 0x44444444, 0xDDDD0004),
            ),
            allocate=1,
            initial_target_byte=0xA5,
            alloc_base=0x1F100000,
        ),
        Scenario(
            label="depth24s8_rgb565_alloc_nonzero",
            layers=(
                LayerInput(FMT_DEPTH24_STENCIL8, 64, 32, MEM_FCRAM, 0x55555555, 0xEEEE0005),
                LayerInput(FMT_RGB565, 128, 96, MEM_OTHER, 0x66666666, 0xFFFF0006),
            ),
            allocate=0x12345678,
            initial_target_byte=0x33,
            alloc_base=0x1F200000,
        ),
        Scenario(
            label="no_allocate_preserves_ptrs",
            layers=(
                LayerInput(FMT_RGBA8, 100, 50, MEM_VRAM, 0x12340001, 0x00001111),
                LayerInput(FMT_RGB5_A1, 200, 75, MEM_OTHER, 0x12340002, 0x00002222),
            ),
            allocate=0,
            initial_target_byte=0x7E,
            alloc_base=0x1F300000,
        ),
        Scenario(
            label="unknown_formats_and_unknown_mem_kind",
            layers=(
                LayerInput(0x8055, 16, 16, 0x40000, 0x77777777, 0x01020304),
                LayerInput(0x8D63, 32, 32, 0x00000, 0x88888888, 0x05060708),
            ),
            allocate=1,
            initial_target_byte=0x99,
            alloc_base=0x1F400000,
        ),
        Scenario(
            label="signed_negative_format_and_wrap_dims",
            layers=(
                LayerInput(0xFFFFFFFF, 0x10001, 0x10003, MEM_VRAM, 0x99999999, 0x13572468),
                LayerInput(0x80000000, 0xFFFF, 0x20, MEM_FCRAM, 0xAAAAAAAA, 0x24681357),
            ),
            allocate=1,
            initial_target_byte=0x11,
            alloc_base=0x1F500000,
        ),
    ]

    fmts = [
        FMT_RGBA4,
        FMT_RGB5_A1,
        FMT_RGBA8,
        FMT_DEPTH16,
        FMT_DEPTH24_STENCIL8,
        FMT_RGB565,
        0x1234,
        0x8059,
        0x88F1,
        0xFFFF0000,
    ]
    mem_kinds = [MEM_VRAM, MEM_FCRAM, MEM_OTHER, 0x0, 0x40000]
    for i in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{i}",
                layers=(
                    LayerInput(
                        rng.choice(fmts),
                        rng.randint(0, 1024),
                        rng.randint(0, 1024),
                        rng.choice(mem_kinds),
                        rng.getrandbits(32),
                        rng.getrandbits(32),
                    ),
                    LayerInput(
                        rng.choice(fmts),
                        rng.randint(0, 1024),
                        rng.randint(0, 1024),
                        rng.choice(mem_kinds),
                        rng.getrandbits(32),
                        rng.getrandbits(32),
                    ),
                ),
                allocate=rng.choice([0, 1, rng.randint(1, 0xFFFFFFFF)]),
                initial_target_byte=rng.randint(0, 255),
                alloc_base=0x1F600000 + i * 0x10000,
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
        tail_w, tail_h, tail_f14 = struct.unpack_from("<III", cand["target_bytes"], 0x30)
        layout_ok = (
            tail_w == (scenario.layers[1].width & 0xFFFFFFFF)
            and tail_h == (scenario.layers[1].height & 0xFFFFFFFF)
            and tail_f14 == (scenario.layers[1].field_14 & 0xFFFFFFFF)
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "allocate": scenario.allocate,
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
            "wrong_rgba8_shift",
            "case kFmtRgba8:\n            return {0u, 2u, pixels << 2};",
            "case kFmtRgba8:\n            return {0u, 2u, pixels << 1};",
            scenarios[1],
        ),
        (
            "wrong_depth16_shift",
            "case kFmtDepth16:\n            return {0u, 0u, pixels << 1};",
            "case kFmtDepth16:\n            return {0u, 0u, pixels << 2};",
            scenarios[0],
        ),
        (
            "wrong_vram_param4",
            "AsdGx_AllocVram(kMemKindVram, 0x100u, 0u, info.stride, 0x40u, 1u)",
            "AsdGx_AllocVram(kMemKindVram, 0x100u, 0u, info.stride, 0x20u, 1u)",
            scenarios[0],
        ),
        (
            "missing_other_mem_branch",
            "else if (source->memory_kind == kMemKindOther) {",
            "else if (source->memory_kind == 0x99999u) {",
            scenarios[1],
        ),
        (
            "wrong_tail_field38",
            "target->field_38 = source->field_14;",
            "target->field_38 = source->field_10;",
            scenarios[0],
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
            "reason": "Direct differential harness covers all 6 format cases, unknown formats, signed negatives, allocate 0/1/nonzero, all 3 memory_kind branches plus unknown, tail fields +0x30/+0x34/+0x38, and all 3 callee traces.",
        },
        "limitations": [
            "All three extern callees (AsdGx_AllocVram at 0x002BF798, AsdGx_AllocHeap at 0x002C54F0, and AsdGpu_Address at 0x002BC300) are stubbed at their code.bin VAs with deterministic return values and full argument tracing.",
            "Null target/layers pointers are not tested because the original dereferences both unconditionally.",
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
