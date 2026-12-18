#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00192594 (AsdModel_func_00192594)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00192594_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00192594/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x00192594
FUNC_END = 0x00192778
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 484 bytes

ASD_MODEL_MANAGER_ADDR = 0x00464AF0
ASD_MODEL_MANAGER_SIZE = 0x48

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

ASD_RES_GET_DEVICE = 0x002C31D8
ASD_GFX_CREATE_RESOURCE = 0x002B3CB0
ASD_GFX_RELEASE_RESOURCE = 0x002FB5C8
ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_MODEL_2A94E8 = 0x002A94E8
ASD_MODEL_14515C = 0x0014515C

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
    ASD_RES_GET_DEVICE: "AsdRes_GetDevice",
    ASD_GFX_CREATE_RESOURCE: "AsdGfx_CreateResource",
    ASD_GFX_RELEASE_RESOURCE: "AsdGfx_ReleaseResource",
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_MODEL_2A94E8: "AsdModel_func_002a94e8",
    ASD_MODEL_14515C: "AsdModel_func_0014515c",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

MODEL_SIZE = 0x30
DATA_OBJ_SIZE = 0x10
RES_OBJ_SIZE = 0x228
SUB_220_SIZE = 0x10
FLAGS_OBJ_SIZE = 0x30
RES_LIST_SIZE = 0x08


@dataclass(frozen=True)
class Scenario:
    label: str
    mode: int
    source_flags: int
    model_flags: int
    initial_model_res: int
    initial_ref_count: int
    initial_released_count: int
    initial_sub_flags: int
    src_field_08: int
    data_field_0c: int
    device_ptr: int
    created_res_ptr: int
    alloc_list_ptr: int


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
    source: Path = SOURCE, symbol: str = "h18_00192594_candidate"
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

    model_addr = DATA_ADDR + 0x00001000
    source_addr = DATA_ADDR + 0x00002000
    data_obj_addr = DATA_ADDR + 0x00003000
    src_res_addr = DATA_ADDR + 0x00004000
    sub_220_addr = DATA_ADDR + 0x00005000
    flags_obj_addr = DATA_ADDR + 0x00006000
    alloc_list_addr = scenario.alloc_list_ptr

    # Initialize manager released_count
    uc.mem_write(ASD_MODEL_MANAGER_ADDR, b"\x00" * ASD_MODEL_MANAGER_SIZE)
    uc.mem_write(
        ASD_MODEL_MANAGER_ADDR + 0x40, struct.pack("<I", scenario.initial_released_count)
    )

    # Initialize model
    uc.mem_write(model_addr, b"\x00" * MODEL_SIZE)
    uc.mem_write(model_addr + 0x00, struct.pack("<I", scenario.model_flags))
    uc.mem_write(model_addr + 0x2C, struct.pack("<I", scenario.initial_model_res))

    # Initialize source
    uc.mem_write(source_addr, b"\x00" * MODEL_SIZE)
    uc.mem_write(source_addr + 0x00, struct.pack("<I", scenario.source_flags))
    uc.mem_write(source_addr + 0x04, struct.pack("<I", data_obj_addr))
    uc.mem_write(source_addr + 0x2C, struct.pack("<I", src_res_addr))

    # Initialize source->data
    uc.mem_write(data_obj_addr, b"\x00" * DATA_OBJ_SIZE)
    uc.mem_write(data_obj_addr + 0x00, struct.pack("<I", scenario.initial_ref_count))
    uc.mem_write(data_obj_addr + 0x0C, struct.pack("<I", scenario.data_field_0c))

    # Initialize source->resource
    uc.mem_write(src_res_addr, b"\x00" * RES_OBJ_SIZE)
    uc.mem_write(src_res_addr + 0x08, struct.pack("<I", scenario.src_field_08))
    uc.mem_write(src_res_addr + 0x220, struct.pack("<I", sub_220_addr))

    # Initialize source->resource->sub_220
    uc.mem_write(sub_220_addr, b"\x00" * SUB_220_SIZE)
    uc.mem_write(sub_220_addr + 0x08, struct.pack("<I", flags_obj_addr))

    # Initialize source->resource->sub_220->obj
    uc.mem_write(flags_obj_addr, b"\x00" * FLAGS_OBJ_SIZE)
    uc.mem_write(flags_obj_addr + 0x28, struct.pack("<I", scenario.initial_sub_flags))

    # Initialize alloc_list_addr
    uc.mem_write(alloc_list_addr, b"\xAA" * RES_LIST_SIZE)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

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

        if name == "AsdRes_GetDevice":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.device_ptr)
            trace.append({"name": name, "ret": scenario.device_ptr})
        elif name == "AsdGfx_CreateResource":
            desc_raw = bytes(uc_inst.mem_read(r0, 0x20))
            b0, b1 = desc_raw[0], desc_raw[1]
            f04, f08, f0c, f10, f14, f18, f1c = struct.unpack_from("<IIIIIII", desc_raw, 4)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.created_res_ptr)
            trace.append(
                {
                    "name": name,
                    "desc": {
                        "flag_00": b0,
                        "flag_01": b1,
                        "field_04": f04,
                        "field_08": f08,
                        "field_0c": f0c,
                        "default_size": f10,
                        "src_res_a": f14,
                        "src_res_b": f18,
                        "src_sub": f1c,
                    },
                    "args": [r1, r2, r3],
                    "ret": scenario.created_res_ptr,
                }
            )
        elif name == "AsdGfx_ReleaseResource":
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdMem_AllocAlign":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, alloc_list_addr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": alloc_list_addr})
        elif name == "AsdModel_func_002a94e8":
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdModel_func_0014515c":
            trace.append({"name": name, "args": [r0, r1]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, model_addr)
    uc.reg_write(A.UC_ARM_REG_R1, source_addr)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.mode & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    return {
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "model_bytes": bytes(uc.mem_read(model_addr, MODEL_SIZE)),
        "data_obj_bytes": bytes(uc.mem_read(data_obj_addr, DATA_OBJ_SIZE)),
        "flags_obj_bytes": bytes(uc.mem_read(flags_obj_addr, FLAGS_OBJ_SIZE)),
        "res_list_bytes": bytes(uc.mem_read(alloc_list_addr, RES_LIST_SIZE)),
        "manager_released_count": struct.unpack(
            "<I", bytes(uc.mem_read(ASD_MODEL_MANAGER_ADDR + 0x40, 4))
        )[0],
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["model_bytes"] == b["model_bytes"]
        and a["data_obj_bytes"] == b["data_obj_bytes"]
        and a["flags_obj_bytes"] == b["flags_obj_bytes"]
        and a["res_list_bytes"] == b["res_list_bytes"]
        and a["manager_released_count"] == b["manager_released_count"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="mode_1_no_release",
            mode=1,
            source_flags=0x00000000,
            model_flags=0x00000010,
            initial_model_res=0xDEAD0001,
            initial_ref_count=5,
            initial_released_count=10,
            initial_sub_flags=0x00000004,
            src_field_08=0x11223344,
            data_field_0c=0x55667788,
            device_ptr=0xCAFE0001,
            created_res_ptr=0xBEEF0001,
            alloc_list_ptr=DATA_ADDR + 0x00008000,
        ),
        Scenario(
            label="mode_1_with_release",
            mode=1,
            source_flags=0x00000002,
            model_flags=0x00000020,
            initial_model_res=0xDEAD0002,
            initial_ref_count=0,
            initial_released_count=41,
            initial_sub_flags=0x00000000,
            src_field_08=0x22334455,
            data_field_0c=0x66778899,
            device_ptr=0xCAFE0002,
            created_res_ptr=0xBEEF0002,
            alloc_list_ptr=DATA_ADDR + 0x00008100,
        ),
        Scenario(
            label="mode_0_no_release",
            mode=0,
            source_flags=0x00000001,
            model_flags=0x00000000,
            initial_model_res=0xDEAD0003,
            initial_ref_count=2,
            initial_released_count=7,
            initial_sub_flags=0x00000008,
            src_field_08=0x33445566,
            data_field_0c=0x778899AA,
            device_ptr=0xCAFE0003,
            created_res_ptr=0xBEEF0003,
            alloc_list_ptr=DATA_ADDR + 0x00008200,
        ),
        Scenario(
            label="mode_0_with_release",
            mode=0,
            source_flags=0x00000006,
            model_flags=0x00000004,
            initial_model_res=0xDEAD0004,
            initial_ref_count=99,
            initial_released_count=0,
            initial_sub_flags=0x00000002,
            src_field_08=0x44556677,
            data_field_0c=0x8899AABB,
            device_ptr=0xCAFE0004,
            created_res_ptr=0xBEEF0004,
            alloc_list_ptr=DATA_ADDR + 0x00008300,
        ),
        Scenario(
            label="mode_2_skip_create_with_release",
            mode=2,
            source_flags=0x00000002,
            model_flags=0x00000008,
            initial_model_res=0xDEAD0005,
            initial_ref_count=12,
            initial_released_count=3,
            initial_sub_flags=0x00000010,
            src_field_08=0x55667788,
            data_field_0c=0x99AABBCC,
            device_ptr=0xCAFE0005,
            created_res_ptr=0xBEEF0005,
            alloc_list_ptr=DATA_ADDR + 0x00008400,
        ),
        Scenario(
            label="mode_neg1_skip_create_no_release",
            mode=-1,
            source_flags=0xFFFFFFFD,
            model_flags=0x00000001,
            initial_model_res=0xDEAD0006,
            initial_ref_count=0xFFFFFFFE,
            initial_released_count=0xFFFFFFFF,
            initial_sub_flags=0x00000000,
            src_field_08=0x66778899,
            data_field_0c=0xAABBCCDD,
            device_ptr=0xCAFE0006,
            created_res_ptr=0xBEEF0006,
            alloc_list_ptr=DATA_ADDR + 0x00008500,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                mode=rng.choice([0, 1, 2, -1, 3]),
                source_flags=rng.randint(0, 0xFFFFFFFF),
                model_flags=rng.randint(0, 0xFFFFFFFF),
                initial_model_res=rng.randint(1, 0xFFFFFFFF),
                initial_ref_count=rng.randint(0, 0xFFFFFFFF),
                initial_released_count=rng.randint(0, 0xFFFFFFFF),
                initial_sub_flags=rng.randint(0, 0xFFFFFFFF),
                src_field_08=rng.randint(0, 0xFFFFFFFF),
                data_field_0c=rng.randint(0, 0xFFFFFFFF),
                device_ptr=rng.randint(1, 0xFFFFFFFF),
                created_res_ptr=rng.randint(1, 0xFFFFFFFF),
                alloc_list_ptr=DATA_ADDR + 0x00009000 + idx * 0x100,
            )
        )
    return scenarios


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
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "mode": scenario.mode,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_default_size",
            "desc.default_size = 0x834u;",
            "desc.default_size = 0x830u;",
            scenarios[2],
        ),
        (
            "skip_sub_flag_or",
            "source->resource->sub_220->obj->flags |= 1u;",
            "(void)source->resource->sub_220->obj->flags;",
            scenarios[0],
        ),
        (
            "wrong_release_flag_mask",
            "if ((source->flags & 2u) != 0u)",
            "if ((source->flags & 4u) != 0u)",
            scenarios[1],
        ),
        (
            "skip_mode0_post_hook",
            "if (mode == 0) {\n        AsdModel_func_002a94e8(model);\n    }",
            "if (mode == 99) {\n        AsdModel_func_002a94e8(model);\n    }",
            scenarios[2],
        ),
        (
            "wrong_alloc_size",
            "model->res_count * 4u",
            "model->res_count * 8u",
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
            "reason": "Direct differential harness exercises mode=1, mode=0, mode=2/-1 (skip-create), source->flags & 2 release path, g_AsdModelManager.released_count, ref_count, resource list allocation, and all 6 callee traces.",
        },
        "limitations": [
            "All six extern callees (AsdRes_GetDevice at 0x002C31D8, AsdGfx_CreateResource at 0x002B3CB0, AsdGfx_ReleaseResource at 0x002FB5C8, AsdMem_AllocAlign at 0x002C54F0, AsdModel_func_002a94e8 at 0x002A94E8, and AsdModel_func_0014515c at 0x0014515C) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/descriptor tracing.",
            "The original binary loads source path string/line 0x1244 into r0/r1 at 0x001926DC..0x001926E0 and immediately overwrites them with 0x100/0x100 before calling AsdMem_AllocAlign (0x002C54F0); the candidate passes only the live 5 ABI arguments.",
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
