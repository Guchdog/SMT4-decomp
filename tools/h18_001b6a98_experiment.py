#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001B6A98 (btlMain_Setup)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001b6a98_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001b6a98-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001B6A98
FUNC_END = 0x001B71B8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 1824 bytes

BTL_MAIN_WORK_SIZE = 0x4A58

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

WORK_ADDR = 0x20000000
WORK_MAP_SIZE = 0x00010000
HEAP_ADDR = 0x21000000
HEAP_MAP_SIZE = 0x00100000
UNIT_POOL_ADDR = 0x22000000
UNIT_POOL_SIZE = 0x00020000

BTL_ACTION_INIT = 0x0019D84C
BATTLE_FUNC_2BF41C = 0x002BF41C
SCRIPT_VM_27DD94 = 0x0027DD94
BATTLE_FUNC_394C6C = 0x00394C6C
BTL_MAIN_33A648 = 0x0033A648
ASD_MEM_ZERO = 0x002C4B30
ASD_MEM_ALLOC = 0x002C4B84
BATTLE_FUNC_2A84BC = 0x002A84BC
CAMP_FUNC_2C4450 = 0x002C4450
ENGINE_FUNC_2C4360 = 0x002C4360
SCRIPT_VM_2A755C = 0x002A755C
BATTLE_FUNC_2AE3F0 = 0x002AE3F0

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

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

STUB_ADDRS = {
    BTL_ACTION_INIT,
    BATTLE_FUNC_2BF41C,
    SCRIPT_VM_27DD94,
    BATTLE_FUNC_394C6C,
    BTL_MAIN_33A648,
    ASD_MEM_ZERO,
    ASD_MEM_ALLOC,
    BATTLE_FUNC_2A84BC,
    CAMP_FUNC_2C4450,
    ENGINE_FUNC_2C4360,
    SCRIPT_VM_2A755C,
    BATTLE_FUNC_2AE3F0,
}


@dataclass(frozen=True)
class UnitSpec:
    lookup_id: int
    unit_id: int
    active: int


@dataclass(frozen=True)
class Scenario:
    label: str
    fill_byte: int
    init_arg0: int
    ptr_4a44: int
    ptr_4a48: int
    units: tuple[UnitSpec, ...]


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
    source: Path = SOURCE, symbol: str = "h18_001b6a98_candidate"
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


def enable_vfp(uc: unicorn.Uc) -> None:
    cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    enable_vfp(uc)

    code_map_size = max(MIN_CODE_MAP_END - CODE_BASE, (len(image) + 0xFFF) & ~0xFFF)
    uc.mem_map(CODE_BASE, code_map_size)
    uc.mem_write(CODE_BASE, image)
    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(WORK_ADDR, WORK_MAP_SIZE)
    uc.mem_map(HEAP_ADDR, HEAP_MAP_SIZE)
    uc.mem_map(UNIT_POOL_ADDR, UNIT_POOL_SIZE)

    work_init = bytearray([scenario.fill_byte] * BTL_MAIN_WORK_SIZE)
    struct.pack_into("<I", work_init, 0x0000, scenario.init_arg0)
    struct.pack_into("<I", work_init, 0x4A44, scenario.ptr_4a44)
    struct.pack_into("<I", work_init, 0x4A48, scenario.ptr_4a48)
    uc.mem_write(WORK_ADDR, bytes(work_init))

    unit_addrs: dict[int, int] = {}
    for idx, unit in enumerate(scenario.units):
        u_addr = UNIT_POOL_ADDR + idx * 0x80
        unit_buf = bytearray(0x80)
        struct.pack_into("<H", unit_buf, 0x20, unit.unit_id)
        unit_buf[0x4B] = unit.active & 0xFF
        uc.mem_write(u_addr, bytes(unit_buf))
        unit_addrs[unit.lookup_id] = u_addr

    for stub_addr in STUB_ADDRS:
        uc.mem_write(stub_addr, BX_LR_ARM)

    if cand_code is None:
        entry = FUNC_ADDR
    else:
        entry = INJECT_ADDR
        uc.mem_write(entry, cand_code)

    allocs: list[tuple[int, int]] = []
    heap_cursor = [HEAP_ADDR]
    trace: list[tuple[Any, ...]] = []
    unit_lookups: list[int] = []

    def hook_code(emu: unicorn.Uc, addr: int, _size: int, _user_data: Any) -> None:
        if addr not in STUB_ADDRS:
            return
        r0 = emu.reg_read(A.UC_ARM_REG_R0)
        r1 = emu.reg_read(A.UC_ARM_REG_R1)
        r2 = emu.reg_read(A.UC_ARM_REG_R2)
        r3 = emu.reg_read(A.UC_ARM_REG_R3)
        sp = emu.reg_read(A.UC_ARM_REG_SP)

        if addr == BTL_ACTION_INIT:
            trace.append(("btlAction_func_0019d84c",))
        elif addr == BATTLE_FUNC_2BF41C:
            trace.append(("battle_func_002bf41c", r0))
        elif addr == SCRIPT_VM_27DD94:
            trace.append(("script_vm_func_0027dd94", r0))
        elif addr == BATTLE_FUNC_394C6C:
            trace.append(("battle_func_00394c6c",))
        elif addr == BTL_MAIN_33A648:
            trace.append(("btlMain_func_0033a648", r0))
        elif addr == ASD_MEM_ZERO:
            emu.mem_write(r0, b"\x00" * r1)
            trace.append(("AsdMem_Zero", r0, r1))
        elif addr == ASD_MEM_ALLOC:
            arg4 = struct.unpack("<I", emu.mem_read(sp, 4))[0]
            ptr = heap_cursor[0]
            heap_cursor[0] += (r3 + 0xF) & ~0xF
            emu.mem_write(ptr, b"\xCD" * r3)
            allocs.append((ptr, r3))
            trace.append(("AsdMem_Alloc", r0, r1, r2, r3, arg4, ptr))
            emu.reg_write(A.UC_ARM_REG_R0, ptr)
        elif addr == BATTLE_FUNC_2A84BC:
            trace.append(("battle_func_002a84bc", r0))
        elif addr == CAMP_FUNC_2C4450:
            trace.append(("camp_func_002c4450", r0, r1))
        elif addr == ENGINE_FUNC_2C4360:
            trace.append(("engine_func_002c4360", r0))
        elif addr == SCRIPT_VM_2A755C:
            trace.append(("script_vm_func_002a755c", r0))
        elif addr == BATTLE_FUNC_2AE3F0:
            unit_lookups.append(r0)
            emu.reg_write(A.UC_ARM_REG_R0, unit_addrs.get(r0, 0))

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.emu_start(entry, RETURN_ADDR, count=500000)

    heap_buffers = [bytes(uc.mem_read(ptr, sz)) for ptr, sz in allocs]
    return {
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "d8_d9": [uc.reg_read(reg) for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
        "work_bytes": bytes(uc.mem_read(WORK_ADDR, BTL_MAIN_WORK_SIZE)),
        "allocs": allocs,
        "heap_buffers": heap_buffers,
        "trace": trace,
        "unit_lookups": unit_lookups,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["work_bytes"] == b["work_bytes"]
        and a["allocs"] == b["allocs"]
        and a["heap_buffers"] == b["heap_buffers"]
        and a["trace"] == b["trace"]
        and a["unit_lookups"] == b["unit_lookups"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="clean_zero_no_units",
            fill_byte=0x00,
            init_arg0=0x00000000,
            ptr_4a44=0x00000000,
            ptr_4a48=0x00000000,
            units=(),
        ),
        Scenario(
            label="dirty_work_both_ptrs_mixed_units",
            fill_byte=0xAA,
            init_arg0=0x12345678,
            ptr_4a44=0x20050000,
            ptr_4a48=0x20060000,
            units=(
                UnitSpec(1, 0x1001, 1),
                UnitSpec(5, 0x1002, 0),
                UnitSpec(42, 0x2003, 2),
                UnitSpec(0x18F, 0x3FFF, 1),
            ),
        ),
        Scenario(
            label="only_4a44_boundary_unit_399",
            fill_byte=0x55,
            init_arg0=0xDEADBEEF,
            ptr_4a44=0x20070000,
            ptr_4a48=0x00000000,
            units=(
                UnitSpec(0x18F, 0x018F, 1),
                UnitSpec(0x190, 0x9999, 1),  # out of range; must not be queried
            ),
        ),
        Scenario(
            label="only_4a48_ten_active_units",
            fill_byte=0xFF,
            init_arg0=0x00000042,
            ptr_4a44=0x00000000,
            ptr_4a48=0x20080000,
            units=tuple(
                UnitSpec(10 + i * 17, 0x0500 + i, 1) for i in range(10)
            ),
        ),
    ]
    for i in range(extra_cases):
        active_ids = sorted(rng.sample(range(1, 0x190), k=rng.randint(1, 8)))
        units = tuple(
            UnitSpec(uid, rng.randrange(0x10000), rng.choice([0, 1, 1, 2]))
            for uid in active_ids
        )
        scenarios.append(
            Scenario(
                label=f"random_{i}",
                fill_byte=rng.randrange(256),
                init_arg0=rng.randrange(0x100000000),
                ptr_4a44=rng.choice([0, 0x20051000 + i * 0x100]),
                ptr_4a48=rng.choice([0, 0x20061000 + i * 0x100]),
                units=units,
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
        expected_active = [u.unit_id for u in scenario.units if 1 <= u.lookup_id < 0x190 and u.active != 0]
        actual_count = struct.unpack_from("<h", cand["work_bytes"], 0x00B4)[0]
        actual_ids = [
            struct.unpack_from("<H", cand["work_bytes"], 0x008C + idx * 2)[0]
            for idx in range(actual_count)
        ]
        layout_ok = (
            [sz for _, sz in cand["allocs"]] == [0x8F64, 0x4B0, 0x113E8, 0x80]
            and actual_count == len(expected_active)
            and actual_ids == expected_active
            and len(cand["unit_lookups"]) == 0x18F
        )
        passed = abi_ok and parity_ok and layout_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "layout_ok": layout_ok,
                "trace_count": len(orig["trace"]),
                "unit_lookups": len(orig["unit_lookups"]),
                "active_units": actual_count,
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_alloc_114_count",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, 133u * sizeof(BtlAllocEntry114), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, 132u * sizeof(BtlAllocEntry114), 1u)",
            scenarios[1],
        ),
        (
            "wrong_alloc_18_count",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, 50u * sizeof(BtlAllocEntry18), 1u)",
            "AsdMem_Alloc(0x100u, 0x100u, 0u, 49u * sizeof(BtlAllocEntry18), 1u)",
            scenarios[1],
        ),
        (
            "wrong_unit_loop_bound",
            "for (u32 unit_id = 1u; unit_id < 0x190u; ++unit_id)",
            "for (u32 unit_id = 1u; unit_id < 0x18Fu; ++unit_id)",
            scenarios[1],
        ),
        (
            "skip_p4a44_cleanup",
            "if (p4a44 != nullptr) {",
            "if (false && p4a44 != nullptr) {",
            scenarios[1],
        ),
        (
            "wrong_entry114_field9c",
            "entry->field_9C = 0x96u;",
            "entry->field_9C = 0x95u;",
            scenarios[1],
        ),
        (
            "wrong_entry288_slot0",
            "entry->slots[0] = 0u;",
            "entry->slots[0] = 0xFFFFu;",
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
            "reason": "Single caller at btlMain_Init+0xc8 (0x001B0D78) passing BtlMainWork*; all BtlMainWork field writes, 4 heap allocations, conditional +0x4A44/+0x4A48 cleanup, and 1..0x18F active unit scan are verified directly.",
        },
        "limitations": [
            "All 12 extern callees (0x0019D84C, 0x002BF41C, 0x0027DD94, 0x00394C6C, 0x0033A648, 0x002C4B30, 0x002C4B84, 0x002A84BC, 0x002C4450, 0x002C4360, 0x002A755C, 0x002AE3F0) are stubbed at their code.bin VAs with deterministic memory/return effects and argument/call tracing.",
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
