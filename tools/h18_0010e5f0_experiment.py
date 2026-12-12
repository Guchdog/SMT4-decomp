#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0010e5f0 (AsdScene_func_0010e5f0)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
import zlib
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0010e5f0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0010e5f0/self"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0010E5F0
FUNC_END = 0x0010E7CC
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 476 bytes

G_ASD_SCENE_ADDR = 0x00464C00
G_ASD_SCENE_SLOT_DEFAULT = 0x004DAEA0
SCENE_SLOT_SIZE = 0x20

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

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_RES_GET_CONTEXT = 0x002C31BC
ASD_SCENE_CREATE_NODE_OBJ = 0x0011D8E4
ASD_RES_BUILD_KEY = 0x002C2BE8
ASD_SCENE_CREATE_EFFECT_OBJ = 0x0011FF20
ASD_SCENE_CREATE_LIGHT = 0x001186B4
ASD_SCENE_CREATE_ENV = 0x00118C7C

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

VFP_CALLEE_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
    A.UC_ARM_REG_D12,
    A.UC_ARM_REG_D13,
    A.UC_ARM_REG_D14,
    A.UC_ARM_REG_D15,
]
VFP_CALLEE_SENTINELS = [0x3FF0000011110008 + i * 0x0001000100010001 for i in range(8)]

ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_RES_GET_CONTEXT: "AsdRes_GetContext",
    ASD_SCENE_CREATE_NODE_OBJ: "AsdScene_CreateNodeObject",
    ASD_RES_BUILD_KEY: "AsdRes_BuildKey",
    ASD_SCENE_CREATE_EFFECT_OBJ: "AsdScene_CreateEffectObject",
    ASD_SCENE_CREATE_LIGHT: "AsdScene_func_001186b4",
    ASD_SCENE_CREATE_ENV: "AsdScene_func_00118c7c",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    slot_addr: int
    initial_slot_byte: int
    data_fill_byte: int
    res_context: int
    key_seed: int
    light_ptrs: tuple[int, int]
    env_ptrs: tuple[int, int]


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
    source: Path = SOURCE, symbol: str = "h18_0010e5f0_candidate"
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

    # Point g_AsdScene.slot to scenario.slot_addr and initialize the 0x20-byte slot.
    uc.mem_write(G_ASD_SCENE_ADDR, struct.pack("<I", scenario.slot_addr))
    uc.mem_write(
        scenario.slot_addr,
        bytes([scenario.initial_slot_byte & 0xFF]) * SCENE_SLOT_SIZE,
    )

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    bump_cursor = DATA_ADDR + 0x1000
    light_idx = 0
    env_idx = 0
    trace: list[dict[str, Any]] = []

    def bump_alloc(size: int, fill_byte: int) -> int:
        nonlocal bump_cursor
        aligned = (size + 0xF) & ~0xF
        ptr = bump_cursor
        bump_cursor += aligned
        uc.mem_write(ptr, bytes([fill_byte & 0xFF]) * size)
        return ptr

    def read_create_desc(desc_addr: int) -> dict[str, int]:
        raw = bytes(uc.mem_read(desc_addr, 16))
        enabled, visible = struct.unpack_from("<BB", raw, 0)
        f04, f08, f0c = struct.unpack_from("<III", raw, 4)
        return {
            "enabled": enabled,
            "visible": visible,
            "field_04": f04,
            "field_08": f08,
            "field_0c": f0c,
        }

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal light_idx, env_idx
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if name == "AsdMem_AllocAlign":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            ptr = bump_alloc(r3, scenario.data_fill_byte)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdRes_GetContext":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.res_context)
            trace.append({"name": name, "ret": scenario.res_context})
        elif name in ("AsdScene_CreateNodeObject", "AsdScene_CreateEffectObject"):
            desc = read_create_desc(r0)
            obj_ptr = bump_alloc(0x10, scenario.data_fill_byte)
            data_ptr = bump_alloc(0x100, scenario.data_fill_byte)
            uc_inst.mem_write(obj_ptr + 8, struct.pack("<I", data_ptr))
            uc_inst.reg_write(A.UC_ARM_REG_R0, obj_ptr)
            trace.append(
                {
                    "name": name,
                    "desc": desc,
                    "ctx": r1,
                    "ret_obj": obj_ptr,
                    "data_ptr": data_ptr,
                }
            )
        elif name == "AsdRes_BuildKey":
            color_bytes = bytes(uc_inst.mem_read(r0, 16))
            key = (zlib.crc32(color_bytes) ^ scenario.key_seed) & 0xFFFFFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, key)
            trace.append({"name": name, "ptr": r0, "input_hex": color_bytes.hex(), "ret": key})
        elif name == "AsdScene_func_001186b4":
            ptr = scenario.light_ptrs[light_idx]
            light_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "ret": ptr})
        elif name == "AsdScene_func_00118c7c":
            ptr = scenario.env_ptrs[env_idx]
            env_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "ret": ptr})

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

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d15 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    slot_after = bytes(uc.mem_read(scenario.slot_addr, SCENE_SLOT_SIZE))
    heap_after = bytes(uc.mem_read(DATA_ADDR + 0x1000, bump_cursor - (DATA_ADDR + 0x1000)))

    return {
        "r4_r11": r4_r11,
        "d8_d15": d8_d15,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "slot_bytes": slot_after,
        "heap_bytes": heap_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["d8_d15"] == b["d8_d15"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["slot_bytes"] == b["slot_bytes"]
        and a["heap_bytes"] == b["heap_bytes"]
    )


def verify_slot_and_heap_contract(state: dict[str, Any], scenario: Scenario) -> bool:
    slot_ptrs = struct.unpack("<8I", state["slot_bytes"])
    # nodes[0..1], effects[0..1], lights[0..1], environments[0..1]
    if (slot_ptrs[4], slot_ptrs[5]) != scenario.light_ptrs:
        return False
    if (slot_ptrs[6], slot_ptrs[7]) != scenario.env_ptrs:
        return False
    node_traces = [t for t in state["trace"] if t["name"] == "AsdScene_CreateNodeObject"]
    eff_traces = [t for t in state["trace"] if t["name"] == "AsdScene_CreateEffectObject"]
    key_traces = [t for t in state["trace"] if t["name"] == "AsdRes_BuildKey"]
    if len(node_traces) != 2 or len(eff_traces) != 2 or len(key_traces) != 2:
        return False
    expected_node_floats = struct.pack("<4f", 0.2, 0.2, 0.2, 1.0)
    for t in key_traces:
        if bytes.fromhex(t["input_hex"]) != expected_node_floats:
            return False
    return True


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="default_slot_zero_init",
            slot_addr=G_ASD_SCENE_SLOT_DEFAULT,
            initial_slot_byte=0x00,
            data_fill_byte=0xAA,
            res_context=0x21001000,
            key_seed=0x13572468,
            light_ptrs=(0x22001000, 0x22001010),
            env_ptrs=(0x22002000, 0x22002010),
        ),
        Scenario(
            label="custom_slot_ff_init",
            slot_addr=DATA_ADDR + 0x00000100,
            initial_slot_byte=0xFF,
            data_fill_byte=0x5A,
            res_context=0x21002000,
            key_seed=0xCAFEBABE,
            light_ptrs=(0x23003000, 0x23003020),
            env_ptrs=(0x23004000, 0x23004020),
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                slot_addr=DATA_ADDR + 0x00000200 + idx * 0x40,
                initial_slot_byte=rng.randint(0, 255),
                data_fill_byte=rng.randint(0, 255),
                res_context=rng.randint(0x21000000, 0x21FFFFFF) & ~0xF,
                key_seed=rng.randint(0, 0xFFFFFFFF),
                light_ptrs=(
                    0x24000000 + idx * 0x100,
                    0x24000020 + idx * 0x100,
                ),
                env_ptrs=(
                    0x25000000 + idx * 0x100,
                    0x25000020 + idx * 0x100,
                ),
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
            and orig["d8_d15"] == VFP_CALLEE_SENTINELS
            and cand["d8_d15"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        contract_ok = verify_slot_and_heap_contract(orig, scenario) and verify_slot_and_heap_contract(
            cand, scenario
        )
        passed = abi_ok and parity_ok and contract_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "contract_ok": contract_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_loop_count",
            "for (u32 i = 0u; i < 2u; ++i) {",
            "for (u32 i = 0u; i < 1u; ++i) {",
            scenarios[0],
        ),
        (
            "wrong_node_color_r",
            "node_data->color_r = 0.2f;",
            "node_data->color_r = 0.3f;",
            scenarios[0],
        ),
        (
            "wrong_effect_field_e4",
            "effect_data->field_e4 = 0.5f;",
            "effect_data->field_e4 = 0.25f;",
            scenarios[0],
        ),
        (
            "wrong_object_index",
            "obj->index = -1;",
            "obj->index = 0;",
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
            "reason": "Single caller at 0x00105224 (engine_func_001051f8+0x2C) with no arguments; g_AsdScene.slot entries, allocated AsdSceneObject/node/effect data, and ordered 18-call trace are verified directly.",
        },
        "limitations": [
            "All 7 extern callees (AsdMem_AllocAlign, AsdRes_GetContext, AsdScene_CreateNodeObject, AsdRes_BuildKey, AsdScene_CreateEffectObject, AsdScene_func_001186b4, AsdScene_func_00118c7c) are stubbed at their code.bin VAs with deterministic memory/return effects and argument/order tracing.",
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
