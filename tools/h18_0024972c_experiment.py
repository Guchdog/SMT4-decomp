#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0024972c (effParts_func_0024972c)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0024972c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0024972c/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0024972C
FUNC_END = 0x002497D0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 164 bytes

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
SRC_ADDR = DATA_ADDR + 0x1000
ALLOC_BASE_ADDR = DATA_ADDR + 0x10000
SELF_SIZE = 0x1C

ASD_MEM_FREE = 0x002C4360
ASD_MEM_ALLOC_EFFECT = 0x002C34A4
ASD_MEM_COPY = 0x002C5FF4

CALLEE_NAMES = {
    ASD_MEM_FREE: "AsdMem_Free",
    ASD_MEM_ALLOC_EFFECT: "AsdMem_AllocEffect",
    ASD_MEM_COPY: "AsdMem_Copy",
}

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

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    init_alloc: int
    init_data: int
    init_size: int
    init_tag: int
    src_is_null: bool
    size: int
    tag: int
    src_payload: bytes = b""
    self_fill: int = 0xA5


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

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    return bytes(code_bytes), bytes(rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_0024972c_candidate"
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
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)

    self_buf = bytearray([scenario.self_fill] * SELF_SIZE)
    struct.pack_into("<H", self_buf, 0x0C, scenario.init_tag & 0xFFFF)
    struct.pack_into("<I", self_buf, 0x10, scenario.init_data & 0xFFFFFFFF)
    struct.pack_into("<i", self_buf, 0x14, scenario.init_size)
    struct.pack_into("<I", self_buf, 0x18, scenario.init_alloc & 0xFFFFFFFF)
    uc.mem_write(SELF_ADDR, bytes(self_buf))

    if scenario.src_payload:
        uc.mem_write(SRC_ADDR, scenario.src_payload)

    for addr in CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []
    alloc_cursor = [ALLOC_BASE_ADDR]

    def hook_code(u: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = u.reg_read(A.UC_ARM_REG_R0)
        r1 = u.reg_read(A.UC_ARM_REG_R1)
        r2 = u.reg_read(A.UC_ARM_REG_R2)
        if address == ASD_MEM_FREE:
            trace.append({"callee": name, "args": [r0]})
        elif address == ASD_MEM_ALLOC_EFFECT:
            r3 = u.reg_read(A.UC_ARM_REG_R3)
            sp = u.reg_read(A.UC_ARM_REG_SP)
            align, flag = struct.unpack("<II", u.mem_read(sp, 8))
            ptr = alloc_cursor[0]
            alloc_cursor[0] += ((r3 + 0xF) // 0x10) * 0x10
            trace.append(
                {
                    "callee": name,
                    "args": [r0, r1, r2, r3, align, flag],
                    "ret": ptr,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, ptr)
        elif address == ASD_MEM_COPY:
            copied = bytes(u.mem_read(r1, r2))
            u.mem_write(r0, copied)
            trace.append({"callee": name, "args": [r0, r1, r2], "ret": r0})

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    uc.reg_write(A.UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, 0 if scenario.src_is_null else SRC_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.size & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, scenario.tag & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    self_after = bytes(uc.mem_read(SELF_ADDR, SELF_SIZE))
    alloc_size = alloc_cursor[0] - ALLOC_BASE_ADDR
    alloc_bytes = bytes(uc.mem_read(ALLOC_BASE_ADDR, alloc_size)) if alloc_size > 0 else b""

    return {
        "self_after": self_after.hex(),
        "alloc_bytes": alloc_bytes.hex(),
        "trace": trace,
        "r4_r11": [uc.reg_read(r) for r in CALLEE_REGS],
        "d8_d11": [uc.reg_read(r) for r in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["self_after"] == b["self_after"]
        and a["alloc_bytes"] == b["alloc_bytes"]
        and a["trace"] == b["trace"]
    )


def build_test_scenarios(rng: random.Random, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="null_src_no_alloc",
            init_alloc=0,
            init_data=0x11111111,
            init_size=99,
            init_tag=0x1234,
            src_is_null=True,
            size=16,
            tag=0x5678,
        ),
        Scenario(
            label="null_src_frees_existing",
            init_alloc=0x40001000,
            init_data=0x40001000,
            init_size=64,
            init_tag=0xABCD,
            src_is_null=True,
            size=32,
            tag=0xEF01,
        ),
        Scenario(
            label="zero_size_frees_existing",
            init_alloc=0x40002000,
            init_data=0x40002000,
            init_size=12,
            init_tag=0x2222,
            src_is_null=False,
            size=0,
            tag=0x3333,
        ),
        Scenario(
            label="negative_size_frees_existing",
            init_alloc=0x40003000,
            init_data=0x40003000,
            init_size=8,
            init_tag=0x4444,
            src_is_null=False,
            size=-4,
            tag=0x5555,
        ),
        Scenario(
            label="fresh_alloc_and_copy",
            init_alloc=0,
            init_data=0,
            init_size=0,
            init_tag=0x0001,
            src_is_null=False,
            size=20,
            tag=0x7F02,
            src_payload=bytes(range(1, 21)),
        ),
        Scenario(
            label="replace_existing_and_copy",
            init_alloc=0x40004000,
            init_data=0x40004000,
            init_size=40,
            init_tag=0x9999,
            src_is_null=False,
            size=13,
            tag=0x1357,
            src_payload=bytes([(i * 17 + 3) & 0xFF for i in range(13)]),
        ),
        Scenario(
            label="tag_truncates_to_u16",
            init_alloc=0,
            init_data=0,
            init_size=0,
            init_tag=0,
            src_is_null=False,
            size=4,
            tag=0xBEEF1234,
            src_payload=b"\xDE\xAD\xBE\xEF",
        ),
    ]
    for idx in range(random_cases):
        sz = rng.randint(1, 64)
        scenarios.append(
            Scenario(
                label=f"random_{idx}_sz_{sz}",
                init_alloc=rng.choice([0, rng.getrandbits(32)]),
                init_data=rng.getrandbits(32),
                init_size=rng.randint(-10, 100),
                init_tag=rng.getrandbits(16),
                src_is_null=False,
                size=sz,
                tag=rng.getrandbits(32),
                src_payload=rng.randbytes(sz),
                self_fill=rng.randint(0, 255),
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
    by_label = {s.label: s for s in scenarios}
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d11"] == VFP_CALLEE_SENTINELS
            and cand["d8_d11"] == VFP_CALLEE_SENTINELS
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
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "skip_free_existing",
            "if (self->alloc != nullptr) {",
            "if (false && self->alloc != nullptr) {",
            by_label["replace_existing_and_copy"],
        ),
        (
            "wrong_signed_size_guard",
            "if (src == nullptr || size <= 0) {",
            "if (src == nullptr || size == 0) {",
            by_label["negative_size_frees_existing"],
        ),
        (
            "wrong_alloc_align",
            "0x10000u, 0x100u, 0u, static_cast<u32>(size), 0x10u, 1u);",
            "0x10000u, 0x100u, 0u, static_cast<u32>(size), 0x08u, 1u);",
            by_label["fresh_alloc_and_copy"],
        ),
        (
            "omit_tag_store",
            "self->tag = tag;",
            "/* omitted tag store */",
            by_label["fresh_alloc_and_copy"],
        ),
        (
            "skip_memcpy",
            "AsdMem_Copy(buf, src, static_cast<u32>(size));",
            "/* skipped memcpy */",
            by_label["fresh_alloc_and_copy"],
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
            try:
                m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
                detected = not states_equal(orig_ref, m_res)
            except unicorn.UcError:
                detected = True
            controls.append({"name": name, "detected": detected})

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
            "reason": "Direct differential harness covers free-before-return on null src / zero / negative size, fresh and replace alloc+copy, u16 tag truncation, untouched padding bytes, and all 3 callee traces.",
        },
        "limitations": [
            "All 3 extern callees (AsdMem_Free at 0x002C4360, AsdMem_AllocEffect at 0x002C34A4, and AsdMem_Copy/memcpy at 0x002C5FF4) are stubbed at their code.bin VAs with deterministic behavior and full argument tracing.",
            "Null self pointer is not tested because the original dereferences self+0x18 unconditionally.",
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
