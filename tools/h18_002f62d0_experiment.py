#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002f62d0 (EventOpening3d_func_002f62d0)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002f62d0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002f62d0/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002F62D0
FUNC_END = 0x002F64F8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 552 bytes

G_EVENT_OPENING_WORK_ADDR = 0x0043DF98
EVENT_OPENING_WORK_SIZE = 0x574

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
ASD_CAMERA_INIT_PROJECTION = 0x002C2210
ASD_CAMERA_SET_CLIP_RANGE = 0x002C1774
ASD_CAMERA_LOOK_AT = 0x002C20A8
ASD_CAMERA_SET_PERSPECTIVE = 0x002C1FFC
ASD_CAMERA_BIND_PROJECTION = 0x00298FEC
ASD_PROCESS_CREATE_SIMPLE = 0x002C5978
ASD_SCENE_LOAD_MODE = 0x002C1F28
ENGINE_LOAD_BCENV = 0x002A0C54
CAMP_LOAD_BCCAM = 0x00263E48
ENGINE_LOAD_BAM = 0x0029A2D0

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
    ASD_CAMERA_INIT_PROJECTION: "AsdCamera_InitProjection",
    ASD_CAMERA_SET_CLIP_RANGE: "AsdCamera_SetClipRange",
    ASD_CAMERA_LOOK_AT: "AsdCamera_LookAt",
    ASD_CAMERA_SET_PERSPECTIVE: "AsdCamera_SetPerspective",
    ASD_CAMERA_BIND_PROJECTION: "AsdCamera_BindProjection",
    ASD_PROCESS_CREATE_SIMPLE: "AsdProcess_CreateSimple",
    ASD_SCENE_LOAD_MODE: "AsdScene_LoadMode",
    ENGINE_LOAD_BCENV: "engine_func_002a0c54",
    CAMP_LOAD_BCCAM: "camp_func_00263e48",
    ENGINE_LOAD_BAM: "engine_func_0029a2d0",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    initial_work_ptr: int
    warm_calc_task: int
    alloc_addr: int
    proc_handle: int
    load_mode_ret: int
    cam_loop_handle: int
    cam_start_handle: int
    model_handle: int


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
    source: Path = SOURCE, symbol: str = "h18_002f62d0_candidate"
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

    uc.mem_write(G_EVENT_OPENING_WORK_ADDR, struct.pack("<I", scenario.initial_work_ptr))
    if scenario.initial_work_ptr != 0:
        uc.mem_write(
            scenario.initial_work_ptr,
            struct.pack("<I", scenario.warm_calc_task)
            + b"\x55" * (EVENT_OPENING_WORK_SIZE - 4),
        )

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    allocated_size = 0
    bccam_calls = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size, bccam_calls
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
            ptr = scenario.alloc_addr
            if r3 > 0:
                uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdMem_Zero":
            uc_inst.mem_write(r0, b"\x00" * r1)
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdCamera_InitProjection":
            uc_inst.mem_write(r0, struct.pack("<II", r1, 0x11223344))
            trace.append({"name": name, "args": [r0, r1]})
        elif name == "AsdCamera_SetClipRange":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            s1 = uc_inst.reg_read(A.UC_ARM_REG_S1) & 0xFFFFFFFF
            uc_inst.mem_write(r0 + 0x08, struct.pack("<II", s0, s1))
            trace.append(
                {
                    "name": name,
                    "args": [r0],
                    "vfp_s0_s1_hex": [f"0x{s0:08x}", f"0x{s1:08x}"],
                }
            )
        elif name == "AsdCamera_LookAt":
            eye = bytes(uc_inst.mem_read(r1, 12))
            target = bytes(uc_inst.mem_read(r2, 12))
            up = bytes(uc_inst.mem_read(r3, 12))
            uc_inst.mem_write(r0 + 0x10, eye + target + up)
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1, r2, r3],
                    "eye_hex": eye.hex(),
                    "target_hex": target.hex(),
                    "up_hex": up.hex(),
                }
            )
        elif name == "AsdCamera_SetPerspective":
            s0 = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            s1 = uc_inst.reg_read(A.UC_ARM_REG_S1) & 0xFFFFFFFF
            s2 = uc_inst.reg_read(A.UC_ARM_REG_S2) & 0xFFFFFFFF
            s3 = uc_inst.reg_read(A.UC_ARM_REG_S3) & 0xFFFFFFFF
            uc_inst.mem_write(r0 + 0x40, struct.pack("<IIIII", r1, s0, s1, s2, s3))
            trace.append(
                {
                    "name": name,
                    "args": [r0, r1],
                    "vfp_s0_s3_hex": [f"0x{v:08x}" for v in (s0, s1, s2, s3)],
                }
            )
        elif name == "AsdCamera_BindProjection":
            uc_inst.mem_write(r0 + 0x54, struct.pack("<I", 0xBEEFCAFE))
            trace.append({"name": name, "args": [r0]})
        elif name == "AsdProcess_CreateSimple":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            proc_name = read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.proc_handle)
            trace.append(
                {
                    "name": name,
                    "proc_name": proc_name,
                    "args": [r1, r2, r3, s0, s1, s2],
                    "ret": scenario.proc_handle,
                }
            )
        elif name == "AsdScene_LoadMode":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.load_mode_ret)
            trace.append({"name": name, "ret": scenario.load_mode_ret})
        elif name == "engine_func_002a0c54":
            path = read_cstr(uc_inst, r0)
            trace.append({"name": name, "path": path, "args": [r1]})
        elif name == "camp_func_00263e48":
            path = read_cstr(uc_inst, r0)
            ret = scenario.cam_loop_handle if bccam_calls == 0 else scenario.cam_start_handle
            bccam_calls += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret)
            trace.append({"name": name, "path": path, "ret": ret})
        elif name == "engine_func_0029a2d0":
            path = read_cstr(uc_inst, r0)
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.model_handle)
            trace.append({"name": name, "path": path, "args": [r1], "ret": scenario.model_handle})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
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

    work_ptr = struct.unpack("<I", bytes(uc.mem_read(G_EVENT_OPENING_WORK_ADDR, 4)))[0]
    work_addr = scenario.initial_work_ptr if scenario.initial_work_ptr != 0 else scenario.alloc_addr
    work_bytes = bytes(uc.mem_read(work_addr, EVENT_OPENING_WORK_SIZE))

    return {
        "r0": r0_ret,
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
        a["r0"] == b["r0"]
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
            label="cold_default",
            initial_work_ptr=0,
            warm_calc_task=0,
            alloc_addr=DATA_ADDR + 0x00001000,
            proc_handle=0x11110001,
            load_mode_ret=0,
            cam_loop_handle=0x11110002,
            cam_start_handle=0x11110003,
            model_handle=0x11110004,
        ),
        Scenario(
            label="cold_load_mode_nonzero",
            initial_work_ptr=0,
            warm_calc_task=0,
            alloc_addr=DATA_ADDR + 0x00004000,
            proc_handle=0x22220001,
            load_mode_ret=1,
            cam_loop_handle=0x22220002,
            cam_start_handle=0x22220003,
            model_handle=0x22220004,
        ),
        Scenario(
            label="warm_singleton_reuse",
            initial_work_ptr=DATA_ADDR + 0x00008000,
            warm_calc_task=0xCAFEBABE,
            alloc_addr=DATA_ADDR + 0x0000C000,
            proc_handle=0x33330001,
            load_mode_ret=0,
            cam_loop_handle=0x33330002,
            cam_start_handle=0x33330003,
            model_handle=0x33330004,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                initial_work_ptr=0,
                warm_calc_task=0,
                alloc_addr=DATA_ADDR + 0x00010000 + idx * 0x4000,
                proc_handle=rng.randint(1, 0xFFFFFFFF),
                load_mode_ret=rng.randint(0, 0xFFFFFFFF),
                cam_loop_handle=rng.randint(1, 0xFFFFFFFF),
                cam_start_handle=rng.randint(1, 0xFFFFFFFF),
                model_handle=rng.randint(1, 0xFFFFFFFF),
            )
        )
    return scenarios


def check_layout(res: dict[str, Any], scenario: Scenario) -> bool:
    if scenario.initial_work_ptr != 0:
        return (
            res["allocated_size"] == 0
            and res["work_ptr"] == scenario.initial_work_ptr
            and res["r0"] == scenario.warm_calc_task
        )
    wb = res["work_bytes"]
    calc_task = struct.unpack_from("<I", wb, 0x000)[0]
    field_550, model, field_558, cam_loop, cam_start, field_564, field_568, _pad, field_570 = (
        struct.unpack_from("<fIIIIIIII", wb, 0x550)
    )
    return (
        res["allocated_size"] == EVENT_OPENING_WORK_SIZE
        and res["work_ptr"] == scenario.alloc_addr
        and res["r0"] == scenario.proc_handle
        and calc_task == scenario.proc_handle
        and field_550 == 5.0
        and model == scenario.model_handle
        and field_558 == 0
        and cam_loop == scenario.cam_loop_handle
        and cam_start == scenario.cam_start_handle
        and field_564 == 1
        and field_568 == 0
        and field_570 == 1
    )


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
        layout_ok = check_layout(orig, scenario) and check_layout(cand, scenario)
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "initial_work_ptr": hex(scenario.initial_work_ptr),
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
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(EventOpeningWork), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(EventOpeningWork) - 4u, 1u)",
            scenarios[0],
        ),
        (
            "wrong_clip_range",
            "AsdCamera_SetClipRange(&work->projection, 5.0f, 1.0f);",
            "AsdCamera_SetClipRange(&work->projection, 1.0f, 5.0f);",
            scenarios[0],
        ),
        (
            "wrong_perspective_aspect",
            "work->perspective[3] = 5.0f / 3.0f;",
            "work->perspective[3] = 4.0f / 3.0f;",
            scenarios[0],
        ),
        (
            "wrong_proc_name",
            '"3dEventOpening Calc",',
            '"3dEventOpening Xalc",',
            scenarios[0],
        ),
        (
            "wrong_model_size_arg",
            'engine_func_0029a2d0("event/oc/oc_loop.bam", 0x38u);',
            'engine_func_0029a2d0("event/oc/oc_loop.bam", 0x3Cu);',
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
            "reason": "Single caller at 0x002F5FD4 (engine_func_002f5fa8+0x2C); singleton reuse, 0x574-byte allocation/zeroing, projection setup, aapcs-vfp SetClipRange/SetPerspective args, 3dEventOpening Calc process creation, asset loading, and return handle are verified directly.",
        },
        "limitations": [
            "All twelve extern callees (0x002C4B84, 0x002C4B30, 0x002C2210, 0x002C1774, 0x002C20A8, 0x002C1FFC, 0x00298FEC, 0x002C5978, 0x002C1F28, 0x002A0C54, 0x00263E48, and 0x0029A2D0) are stubbed at their code.bin VAs with deterministic memory/return effects and full argument/VFP/string tracing.",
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
