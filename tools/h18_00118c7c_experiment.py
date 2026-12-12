#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00118c7c (AsdScene_func_00118c7c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00118c7c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00118c7c/self"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x00118C7C
FUNC_END = 0x00118E3C
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 448 bytes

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

ENV_OBJ_SIZE = 0x0C
RES_OBJ_SIZE = 0x0C
ENV_DATA_SIZE = 0x118

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_RES_GET_CONTEXT = 0x002C31BC
ASD_SCENE_CREATE_ENV_OBJECT = 0x0012B3B0
ASD_RES_BUILD_KEY = 0x002C2BE8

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

ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC_ALIGN: "AsdMem_AllocAlign",
    ASD_RES_GET_CONTEXT: "AsdRes_GetContext",
    ASD_SCENE_CREATE_ENV_OBJECT: "AsdScene_CreateEnvObject",
    ASD_RES_BUILD_KEY: "AsdRes_BuildKey",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    initial_fill_byte: int
    env_obj_addr: int
    context_ptr: int
    res_obj_addr: int
    env_data_addr: int
    key_salt: int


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
    source: Path = SOURCE, symbol: str = "h18_00118c7c_candidate"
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

    fill_byte = scenario.initial_fill_byte & 0xFF
    uc.mem_write(scenario.env_obj_addr, bytes([fill_byte]) * ENV_OBJ_SIZE)
    uc.mem_write(scenario.res_obj_addr, bytes([fill_byte]) * RES_OBJ_SIZE)
    uc.mem_write(scenario.env_data_addr, bytes([fill_byte]) * ENV_DATA_SIZE)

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

        if name == "AsdMem_AllocAlign":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.env_obj_addr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": scenario.env_obj_addr})
        elif name == "AsdRes_GetContext":
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.context_ptr)
            trace.append({"name": name, "args": [], "ret": scenario.context_ptr})
        elif name == "AsdScene_CreateEnvObject":
            desc_bytes = bytes(uc_inst.mem_read(r0, 16))
            enabled, visible, f04, f08, f0c = struct.unpack("<BB2xIII", desc_bytes)
            struct.pack_into("<I", memoryview(bytearray(4)), 0, 0)
            uc_inst.mem_write(
                scenario.res_obj_addr + 0x08,
                struct.pack("<I", scenario.env_data_addr),
            )
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.res_obj_addr)
            trace.append(
                {
                    "name": name,
                    "desc": [enabled, visible, f04, f08, f0c],
                    "context": r1,
                    "ret": scenario.res_obj_addr,
                }
            )
        elif name == "AsdRes_BuildKey":
            block = bytes(uc_inst.mem_read(r0, 16))
            key = (zlib.crc32(block) ^ scenario.key_salt) & 0xFFFFFFFF
            uc_inst.reg_write(A.UC_ARM_REG_R0, key)
            trace.append(
                {
                    "name": name,
                    "offset": r0 - scenario.env_data_addr,
                    "block_hex": block.hex(),
                    "ret": key,
                }
            )

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    env_obj_after = bytes(uc.mem_read(scenario.env_obj_addr, ENV_OBJ_SIZE))
    res_obj_after = bytes(uc.mem_read(scenario.res_obj_addr, RES_OBJ_SIZE))
    env_data_after = bytes(uc.mem_read(scenario.env_data_addr, ENV_DATA_SIZE))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "env_obj_bytes": env_obj_after,
        "res_obj_bytes": res_obj_after,
        "env_data_bytes": env_data_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["env_obj_bytes"] == b["env_obj_bytes"]
        and a["res_obj_bytes"] == b["res_obj_bytes"]
        and a["env_data_bytes"] == b["env_data_bytes"]
    )


def verify_env_semantics(state: dict[str, Any], scenario: Scenario) -> bool:
    if state["r0"] != scenario.env_obj_addr:
        return False
    idx, obj_ptr, data_ptr = struct.unpack("<iII", state["env_obj_bytes"])
    if idx != -1 or obj_ptr != scenario.res_obj_addr or data_ptr != scenario.env_data_addr:
        return False

    data = state["env_data_bytes"]
    kind = struct.unpack_from("<I", data, 0xB8)[0]
    if kind != 0:
        return False

    dir_words = struct.unpack_from("<III", data, 0x10C)
    if dir_words != (0xBED105EB, 0xBF5105EB, 0xBED105EB):
        return False

    c0 = struct.unpack_from("<IIII", data, 0xBC)
    c1 = struct.unpack_from("<IIII", data, 0xCC)
    c2 = struct.unpack_from("<IIII", data, 0xDC)
    c3 = struct.unpack_from("<IIII", data, 0xEC)
    if c0 != (0x3E4CCCCD, 0x3E4CCCCD, 0x3E4CCCCD, 0x3F800000):
        return False
    if c1 != (0x3F800000, 0x3F800000, 0x3F800000, 0x3F800000):
        return False
    if c2 != (0x3F4CCCCD, 0x3F4CCCCD, 0x3F4CCCCD, 0x3F800000):
        return False
    if c3 != (0x3F4CCCCD, 0x3F4CCCCD, 0x3F4CCCCD, 0x3F800000):
        return False

    keys = struct.unpack_from("<IIII", data, 0xFC)
    expected_keys = tuple(
        (zlib.crc32(data[off : off + 16]) ^ scenario.key_salt) & 0xFFFFFFFF
        for off in (0xBC, 0xCC, 0xDC, 0xEC)
    )
    return keys == expected_keys


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="zero_init_base",
            initial_fill_byte=0x00,
            env_obj_addr=DATA_ADDR + 0x00001000,
            context_ptr=DATA_ADDR + 0x00002000,
            res_obj_addr=DATA_ADDR + 0x00003000,
            env_data_addr=DATA_ADDR + 0x00004000,
            key_salt=0x13572468,
        ),
        Scenario(
            label="sentinel_5a",
            initial_fill_byte=0x5A,
            env_obj_addr=DATA_ADDR + 0x00006000,
            context_ptr=DATA_ADDR + 0x00007000,
            res_obj_addr=DATA_ADDR + 0x00008000,
            env_data_addr=DATA_ADDR + 0x00009000,
            key_salt=0xCAFEBABE,
        ),
        Scenario(
            label="sentinel_ff",
            initial_fill_byte=0xFF,
            env_obj_addr=DATA_ADDR + 0x0000B000,
            context_ptr=DATA_ADDR + 0x0000C000,
            res_obj_addr=DATA_ADDR + 0x0000D000,
            env_data_addr=DATA_ADDR + 0x0000E000,
            key_salt=0x80000001,
        ),
    ]
    for idx in range(extra_cases):
        base = DATA_ADDR + 0x00010000 + idx * 0x5000
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                initial_fill_byte=rng.randint(0, 255),
                env_obj_addr=base,
                context_ptr=base + 0x1000,
                res_obj_addr=base + 0x2000,
                env_data_addr=base + 0x3000,
                key_salt=rng.getrandbits(32),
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
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        semantics_ok = verify_env_semantics(orig, scenario) and verify_env_semantics(
            cand, scenario
        )
        passed = abi_ok and parity_ok and semantics_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "semantics_ok": semantics_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_env_index",
            "env->index = -1;",
            "env->index = 0;",
            scenarios[1],
        ),
        (
            "wrong_kind",
            "data->kind = 0u;",
            "data->kind = 1u;",
            scenarios[1],
        ),
        (
            "wrong_direction_y",
            "data->field_110 = -0.81649655f;",
            "data->field_110 = 0.81649655f;",
            scenarios[1],
        ),
        (
            "wrong_color_r",
            "data->color_r = 0.2f;",
            "data->color_r = 0.3f;",
            scenarios[1],
        ),
        (
            "wrong_key_target",
            "data->field_108 = AsdRes_BuildKey(&data->field_ec);",
            "data->field_108 = AsdRes_BuildKey(&data->field_dc);",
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
            "reason": "Single caller at 0x0010E784 (AsdScene_func_0010e5f0+0x194) taking no arguments and storing the returned AsdSceneObject* into g_AsdScene.slot->environments[i].",
        },
        "limitations": [
            "Extern callees (AsdMem_AllocAlign at 0x002C54F0, AsdRes_GetContext at 0x002C31BC, AsdScene_CreateEnvObject at 0x0012B3B0, and AsdRes_BuildKey at 0x002C2BE8) are stubbed at their code.bin VAs with deterministic memory/return effects and argument/order tracing.",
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
