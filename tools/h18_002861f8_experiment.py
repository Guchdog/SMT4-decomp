#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002861f8 (Task_func_002861f8)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002861f8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002861f8-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002861F8
FUNC_END = 0x002863F4
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 508 bytes

G_TASK_LISTS_ADDR = 0x004C5830
TASK_LIST_COUNT = 5
TASK_LIST_STRIDE = 0x10
TASK_LISTS_TOTAL_SIZE = TASK_LIST_COUNT * TASK_LIST_STRIDE  # 0x50
TASK_NODE_HEADER_SIZE = 0x34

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
EXISTING_NODES_ADDR = DATA_ADDR + 0x1000
EXISTING_NODES_SPAN = 0x0800
ALLOC_ADDR = DATA_ADDR + 0x4000

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_WORK_ZERO = 0x002C3B48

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
    ASD_WORK_ZERO: "AsdWork_Zero",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


def f32_to_u32(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


@dataclass(frozen=True)
class Scenario:
    label: str
    arg0: int
    arg1: int
    arg2: int
    arg3: float
    arg4: float
    payload_size: int
    task_type: int
    priority: int
    init_payload: int
    existing_priorities: tuple[int, ...] = ()
    alloc_fails: bool = False
    priority_hi_bits: int = 0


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
    source: Path = SOURCE, symbol: str = "h18_002861f8_candidate"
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


def seed_task_lists(uc: unicorn.Uc, scenario: Scenario) -> None:
    uc.mem_write(G_TASK_LISTS_ADDR, b"\x00" * TASK_LISTS_TOTAL_SIZE)
    uc.mem_write(EXISTING_NODES_ADDR, b"\x00" * EXISTING_NODES_SPAN)
    # Seed distinct sentinel field_0c on each list to verify it is untouched.
    for idx in range(TASK_LIST_COUNT):
        uc.mem_write(
            G_TASK_LISTS_ADDR + idx * TASK_LIST_STRIDE + 0x0C,
            struct.pack("<I", 0xCAFE0000 + idx),
        )

    if not scenario.existing_priorities:
        return

    node_addrs = [
        EXISTING_NODES_ADDR + i * 0x100 for i in range(len(scenario.existing_priorities))
    ]
    for i, prio in enumerate(scenario.existing_priorities):
        addr = node_addrs[i]
        prev_addr = node_addrs[i - 1] if i > 0 else 0
        next_addr = node_addrs[i + 1] if i + 1 < len(node_addrs) else 0
        uc.mem_write(addr + 0x00, struct.pack("<HBB", prio & 0xFFFF, 0, scenario.task_type & 0xFF))
        uc.mem_write(addr + 0x08, struct.pack("<I", 0xBEEF0000 + i))
        uc.mem_write(addr + 0x1C, struct.pack("<II", prev_addr, next_addr))

    list_addr = G_TASK_LISTS_ADDR + scenario.task_type * TASK_LIST_STRIDE
    uc.mem_write(
        list_addr,
        struct.pack("<III", node_addrs[0], node_addrs[-1], len(node_addrs)),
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

    seed_task_lists(uc, scenario)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    allocated_size = 0
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal allocated_size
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
            allocated_size = r3
            if scenario.alloc_fails:
                ptr = 0
            else:
                ptr = ALLOC_ADDR
                if r3 > 0:
                    uc_inst.mem_write(ptr, b"\xA5" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdWork_Zero":
            if r1 > 0:
                uc_inst.mem_write(r0, b"\x00" * r1)
            trace.append({"name": name, "args": [r0, r1]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.arg0 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, scenario.arg1 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.arg2 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, f32_to_u32(scenario.arg3))

    prio_word = (scenario.priority_hi_bits << 16) | (scenario.priority & 0xFFFF)
    uc.mem_write(
        SP_INIT,
        struct.pack(
            "<IIIII",
            f32_to_u32(scenario.arg4),
            scenario.payload_size & 0xFFFFFFFF,
            scenario.task_type & 0xFFFFFFFF,
            prio_word & 0xFFFFFFFF,
            scenario.init_payload & 0xFFFFFFFF,
        ),
    )

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=20000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    task_lists_bytes = bytes(uc.mem_read(G_TASK_LISTS_ADDR, TASK_LISTS_TOTAL_SIZE))
    existing_nodes_bytes = bytes(uc.mem_read(EXISTING_NODES_ADDR, EXISTING_NODES_SPAN))
    alloc_span = max(0x40, TASK_NODE_HEADER_SIZE + scenario.payload_size)
    alloc_bytes = (
        b"" if scenario.alloc_fails else bytes(uc.mem_read(ALLOC_ADDR, alloc_span))
    )

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "allocated_size": allocated_size,
        "trace": trace,
        "task_lists_bytes": task_lists_bytes,
        "existing_nodes_bytes": existing_nodes_bytes,
        "alloc_bytes": alloc_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["allocated_size"] == b["allocated_size"]
        and a["trace"] == b["trace"]
        and a["task_lists_bytes"] == b["task_lists_bytes"]
        and a["existing_nodes_bytes"] == b["existing_nodes_bytes"]
        and a["alloc_bytes"] == b["alloc_bytes"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="empty_list_init_zero",
            arg0=0x11110001,
            arg1=0x22220002,
            arg2=0x33330003,
            arg3=1.25,
            arg4=-2.5,
            payload_size=0x40,
            task_type=0,
            priority=10,
            init_payload=1,
            existing_priorities=(),
        ),
        Scenario(
            label="alloc_failure_null",
            arg0=0x11110004,
            arg1=0x22220005,
            arg2=0x33330006,
            arg3=0.5,
            arg4=3.75,
            payload_size=0x20,
            task_type=1,
            priority=5,
            init_payload=1,
            existing_priorities=(10, 20),
            alloc_fails=True,
        ),
        Scenario(
            label="insert_before_head_no_zero",
            arg0=0xAAA00001,
            arg1=0xBBB00002,
            arg2=0xCCC00003,
            arg3=-0.125,
            arg4=42.5,
            payload_size=0x30,
            task_type=1,
            priority=10,
            init_payload=0,
            existing_priorities=(20, 40),
        ),
        Scenario(
            label="insert_after_tail_equal_stable",
            arg0=0x10101010,
            arg1=0x20202020,
            arg2=0x30303030,
            arg3=100.0,
            arg4=-0.0625,
            payload_size=0x18,
            task_type=2,
            priority=20,
            init_payload=1,
            existing_priorities=(10, 20),
        ),
        Scenario(
            label="insert_middle_equal_stable",
            arg0=0x01020304,
            arg1=0x05060708,
            arg2=0x090A0B0C,
            arg3=3.1415927,
            arg4=2.7182817,
            payload_size=0x24,
            task_type=3,
            priority=20,
            init_payload=1,
            existing_priorities=(10, 20, 20, 40),
        ),
        Scenario(
            label="insert_middle_strict",
            arg0=0x12345678,
            arg1=0x9ABCDEF0,
            arg2=0x0FEDCBA9,
            arg3=0.0,
            arg4=1.0,
            payload_size=0x10,
            task_type=2,
            priority=25,
            init_payload=0,
            existing_priorities=(10, 20, 30, 40),
        ),
        Scenario(
            label="type_4_zero_payload",
            arg0=0x55555555,
            arg1=0x66666666,
            arg2=0x77777777,
            arg3=-123.456,
            arg4=789.125,
            payload_size=0,
            task_type=4,
            priority=0xFFFF,
            init_payload=1,
            existing_priorities=(),
        ),
    ]
    for idx in range(extra_cases):
        existing = tuple(sorted(rng.randint(0, 100) for _ in range(rng.randint(0, 5))))
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                arg0=rng.getrandbits(32),
                arg1=rng.getrandbits(32),
                arg2=rng.getrandbits(32),
                arg3=rng.uniform(-500.0, 500.0),
                arg4=rng.uniform(-500.0, 500.0),
                payload_size=rng.randint(0, 0x100),
                task_type=rng.randint(0, TASK_LIST_COUNT - 1),
                priority=rng.randint(0, 120),
                init_payload=rng.randint(0, 1),
                existing_priorities=existing,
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
        expected_ret = 0 if scenario.alloc_fails else (ALLOC_ADDR + TASK_NODE_HEADER_SIZE)
        expected_alloc = scenario.payload_size + TASK_NODE_HEADER_SIZE
        contract_ok = (
            orig["r0"] == expected_ret
            and cand["r0"] == expected_ret
            and orig["allocated_size"] == expected_alloc
            and cand["allocated_size"] == expected_alloc
        )
        passed = abi_ok and parity_ok and contract_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "task_type": scenario.task_type,
                "priority": scenario.priority,
                "payload_size": scenario.payload_size,
                "init_payload": scenario.init_payload,
                "alloc_fails": scenario.alloc_fails,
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
            "wrong_payload_header_offset",
            "const u32 block_size = payload_size + 0x34u;",
            "const u32 block_size = payload_size + 0x30u;",
            scenarios[0],
        ),
        (
            "unstable_equal_priority_tail",
            "else if (tail != nullptr && tail->priority <= node->priority)",
            "else if (tail != nullptr && tail->priority < node->priority)",
            scenarios[3],
        ),
        (
            "inverted_init_payload_check",
            "if (init_payload != 0u)",
            "if (init_payload == 0u)",
            scenarios[0],
        ),
        (
            "wrong_arg4_softfp_store",
            "node->arg4 = arg4;",
            "node->arg4 = arg3;",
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
            "reason": "8 callers in UI/battle/engine pass soft-FP f32 args via pcs(\"aapcs\"); direct Unicorn differential cases cover empty, alloc-failure, head, tail-equal, middle-equal, middle-strict, and type-4 insertion plus soft-FP r3/stack arg4 parity.",
        },
        "limitations": [
            "Both extern callees (AsdMem_AllocAlign at 0x002C54F0 and AsdWork_Zero at 0x002C3B48) are stubbed at their code.bin VAs with deterministic memory/return effects and argument/order tracing.",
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
