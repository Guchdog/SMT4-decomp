#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0010bd34 (AsdScene_func_0010bd34)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0010bd34_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0010bd34-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0010BD34
FUNC_END = 0x0010BE60
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 300 bytes

G_ASD_SCENE_ADDR = 0x00464C00
DEFAULT_FOGS_ARRAY_ADDR = 0x00464C18

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_RES_GET_CONTEXT = 0x002C31BC
ASD_SCENE_CREATE_FOG_OBJECT = 0x001203D8

FOG_RECORD_SIZE = 0x10
FOG_DATA_SIZE = 0xCC
FOG_PARAMS_SIZE = 0x10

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
    ASD_SCENE_CREATE_FOG_OBJECT: "AsdScene_CreateFogObject",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
EXPECTED_FOG_COLOR = struct.pack("<ffff", 0.3, 0.3, 0.5, 1.0)
EXPECTED_FOG_PARAMS = struct.pack("<Ifff", 3, 100.0, 5000.0, 10.0)


@dataclass(frozen=True)
class Scenario:
    label: str
    fogs_array_addr: int
    fog_alloc_addrs: tuple[int, int]
    obj_addrs: tuple[int, int]
    data_addrs: tuple[int, int]
    params_rel_offsets: tuple[int, int]
    ctx_addrs: tuple[int, int]
    initial_fill_byte: int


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
    source: Path = SOURCE, symbol: str = "h18_0010bd34_candidate"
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

    fill_byte = bytes([scenario.initial_fill_byte & 0xFF])
    uc.mem_write(G_ASD_SCENE_ADDR + 4, struct.pack("<I", scenario.fogs_array_addr))
    uc.mem_write(scenario.fogs_array_addr, fill_byte * 8)

    params_addrs = [
        (scenario.data_addrs[i] + 0xC8 + scenario.params_rel_offsets[i]) & 0xFFFFFFFF
        for i in range(2)
    ]

    for i in range(2):
        uc.mem_write(scenario.fog_alloc_addrs[i], fill_byte * FOG_RECORD_SIZE)
        uc.mem_write(scenario.obj_addrs[i], fill_byte * 0x10)
        uc.mem_write(scenario.obj_addrs[i] + 0x08, struct.pack("<I", scenario.data_addrs[i]))
        uc.mem_write(scenario.data_addrs[i], fill_byte * FOG_DATA_SIZE)
        uc.mem_write(
            scenario.data_addrs[i] + 0xC8,
            struct.pack("<I", scenario.params_rel_offsets[i] & 0xFFFFFFFF),
        )
        uc.mem_write(params_addrs[i], fill_byte * FOG_PARAMS_SIZE)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    alloc_idx = 0
    ctx_idx = 0
    create_idx = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_idx, ctx_idx, create_idx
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
            ptr = scenario.fog_alloc_addrs[alloc_idx]
            alloc_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdRes_GetContext":
            ctx = scenario.ctx_addrs[ctx_idx]
            ctx_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, ctx)
            trace.append({"name": name, "ret": ctx})
        elif name == "AsdScene_CreateFogObject":
            desc_bytes = bytes(uc_inst.mem_read(r0, 0x10))
            enabled = desc_bytes[0]
            visible = desc_bytes[1]
            field_04, field_08, field_0c = struct.unpack_from("<III", desc_bytes, 4)
            obj = scenario.obj_addrs[create_idx]
            create_idx += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, obj)
            trace.append(
                {
                    "name": name,
                    "desc": [enabled, visible, field_04, field_08, field_0c],
                    "ctx": r1,
                    "ret": obj,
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
    uc.emu_start(entry, RETURN_ADDR, count=20000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    fogs_array_bytes = bytes(uc.mem_read(scenario.fogs_array_addr, 8))
    fog_records = [
        bytes(uc.mem_read(scenario.fog_alloc_addrs[i], FOG_RECORD_SIZE)) for i in range(2)
    ]
    fog_data_blocks = [
        bytes(uc.mem_read(scenario.data_addrs[i], FOG_DATA_SIZE)) for i in range(2)
    ]
    fog_params_blocks = [
        bytes(uc.mem_read(params_addrs[i], FOG_PARAMS_SIZE)) for i in range(2)
    ]

    return {
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "fogs_array_bytes": fogs_array_bytes,
        "fog_records": fog_records,
        "fog_data_blocks": fog_data_blocks,
        "fog_params_blocks": fog_params_blocks,
        "params_addrs": params_addrs,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["fogs_array_bytes"] == b["fogs_array_bytes"]
        and a["fog_records"] == b["fog_records"]
        and a["fog_data_blocks"] == b["fog_data_blocks"]
        and a["fog_params_blocks"] == b["fog_params_blocks"]
    )


def verify_semantics(state: dict[str, Any], scenario: Scenario) -> bool:
    if state["fogs_array_bytes"] != struct.pack("<II", *scenario.fog_alloc_addrs):
        return False
    for i in range(2):
        expected_record = struct.pack(
            "<IIII",
            i,
            scenario.obj_addrs[i],
            scenario.data_addrs[i],
            state["params_addrs"][i],
        )
        if state["fog_records"][i] != expected_record:
            return False
        if state["fog_data_blocks"][i][0xB4:0xC4] != EXPECTED_FOG_COLOR:
            return False
        if state["fog_params_blocks"][i] != EXPECTED_FOG_PARAMS:
            return False
    return True


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="rom_default_zero_init",
            fogs_array_addr=DEFAULT_FOGS_ARRAY_ADDR,
            fog_alloc_addrs=(DATA_ADDR + 0x1000, DATA_ADDR + 0x1100),
            obj_addrs=(DATA_ADDR + 0x2000, DATA_ADDR + 0x2100),
            data_addrs=(DATA_ADDR + 0x3000, DATA_ADDR + 0x3400),
            params_rel_offsets=(0x40, 0x80),
            ctx_addrs=(DATA_ADDR + 0x0100, DATA_ADDR + 0x0200),
            initial_fill_byte=0x00,
        ),
        Scenario(
            label="custom_fogs_5a_sentinel",
            fogs_array_addr=DATA_ADDR + 0x5000,
            fog_alloc_addrs=(DATA_ADDR + 0x5100, DATA_ADDR + 0x5200),
            obj_addrs=(DATA_ADDR + 0x5300, DATA_ADDR + 0x5400),
            data_addrs=(DATA_ADDR + 0x5500, DATA_ADDR + 0x5900),
            params_rel_offsets=(0x100, 0x200),
            ctx_addrs=(0x12340001, 0x12340002),
            initial_fill_byte=0x5A,
        ),
        Scenario(
            label="ff_fill_tight_rel",
            fogs_array_addr=DATA_ADDR + 0x8000,
            fog_alloc_addrs=(DATA_ADDR + 0x8100, DATA_ADDR + 0x8200),
            obj_addrs=(DATA_ADDR + 0x8300, DATA_ADDR + 0x8400),
            data_addrs=(DATA_ADDR + 0x8500, DATA_ADDR + 0x8900),
            params_rel_offsets=(0x04, 0x04),
            ctx_addrs=(0xCAFE0000, 0xCAFE0004),
            initial_fill_byte=0xFF,
        ),
    ]
    for idx in range(extra_cases):
        base = DATA_ADDR + 0x10000 + idx * 0x4000
        rel0 = rng.randrange(0x04, 0x200, 4)
        rel1 = rng.randrange(0x04, 0x200, 4)
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                fogs_array_addr=base,
                fog_alloc_addrs=(base + 0x100, base + 0x200),
                obj_addrs=(base + 0x300, base + 0x400),
                data_addrs=(base + 0x500, base + 0x900),
                params_rel_offsets=(rel0, rel1),
                ctx_addrs=(rng.randint(0x1000, 0x7FFFFFFF), rng.randint(0x1000, 0x7FFFFFFF)),
                initial_fill_byte=rng.randint(0, 255),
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
        semantic_ok = verify_semantics(orig, scenario) and verify_semantics(cand, scenario)
        passed = abi_ok and parity_ok and semantic_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "semantic_ok": semantic_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_fog_kind",
            "params->kind = 3u;",
            "params->kind = 2u;",
            scenarios[0],
        ),
        (
            "wrong_fog_near_distance",
            "params->near_distance = 100.0f;",
            "params->near_distance = 200.0f;",
            scenarios[0],
        ),
        (
            "wrong_fog_color_b",
            "data->field_bc = 0.5f;",
            "data->field_bc = 0.25f;",
            scenarios[0],
        ),
        (
            "wrong_fog_field_00_index",
            "fog_bytes[0] = static_cast<u8>(i);",
            "fog_bytes[0] = 0u;",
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
            "reason": (
                "Single caller at 0x00105228 (engine_func_001051f8+0x30) takes no arguments "
                "and uses no return value; both fog records, data colors, fog parameters, "
                "g_AsdScene.fogs[0..1], and ordered 6-call callee trace are verified directly."
            ),
        },
        "limitations": [
            "Extern callees (AsdMem_AllocAlign at 0x002C54F0, AsdRes_GetContext at 0x002C31BC, "
            "and AsdScene_CreateFogObject at 0x001203D8) are stubbed at their code.bin VAs with "
            "deterministic memory/return effects and argument/order tracing.",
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
