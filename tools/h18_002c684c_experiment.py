#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c684c (AsdMemory_func_002c684c)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002c684c_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c684c-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

CODE_BASE = 0x00100000
TEXT_MAP_SIZE = 0x00400000
FUNC_ADDR = 0x002C684C
TRUE_END = 0x002C68B4
LEDGER_END = 0x002C68BC
ORIG_SIZE = TRUE_END - FUNC_ADDR  # 104 bytes (52 B code + 52 B string)
LEDGER_SIZE = LEDGER_END - FUNC_ADDR  # 112 bytes (includes 8 B trailing veneer)
VENEER_ADDR = TRUE_END
VENEER_BYTES = bytes.fromhex("01c08fe21cff2fe1")  # add ip, pc, #1; bx ip

INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00010000
RODATA_ADDR = INJECT_ADDR + 0x4000
RETURN_ADDR = INJECT_ADDR + 0xF000

STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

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


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin SHA-256, size, prologue, and compound-span veneer bytes."""
    image = Path(code_path).read_bytes()
    if len(image) != EXPECTED_CODE_SIZE:
        raise ValueError(
            f"code.bin size mismatch: expected {EXPECTED_CODE_SIZE}, got {len(image)}"
        )
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(
            f"code.bin SHA-256 mismatch: expected {REFERENCE_SHA256}, got {actual_sha}"
        )
    off = FUNC_ADDR - CODE_BASE
    if image[off : off + 4] != bytes.fromhex("38402de9"):
        raise ValueError(
            f"Unexpected prologue at 0x{FUNC_ADDR:08x}: {image[off : off + 4].hex()}"
        )
    veneer_off = VENEER_ADDR - CODE_BASE
    if image[veneer_off : veneer_off + 8] != VENEER_BYTES:
        raise ValueError(
            f"Unexpected trailing veneer at 0x{VENEER_ADDR:08x}: "
            f"{image[veneer_off : veneer_off + 8].hex()}"
        )
    return image


def _extract_rodata(obj_path: Path) -> tuple[bytes, dict[int, int]]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for idx, sec in enumerate(sections):
        if sh_name(sec[0]).startswith(".rodata"):
            align = max(1, sec[8])
            pad = (-cursor) & (align - 1)
            if pad:
                chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[idx] = cursor
            chunks.append(data[sec[4] : sec[4] + sec[5]])
            cursor += sec[5]
    return b"".join(chunks), rodata_map


def compile_candidate(
    source: Path, out_dir: Path | None = None, name: str = "candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    """Compile h18_002c684c_candidate for ARMv6K and resolve relocations."""
    with tempfile.TemporaryDirectory() as tmp:
        obj_dir = out_dir if out_dir is not None else Path(tmp)
        obj_dir.mkdir(parents=True, exist_ok=True)
        obj_path = obj_dir / f"{name}.o"
        res = compile_tu_armv6k(source, obj_path, ROOT)
        if res.returncode != 0:
            raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

        extracted = extract_elf_functions_detailed(obj_path)
        item = extracted.get("h18_002c684c_candidate")
        if item is None:
            raise ValueError("h18_002c684c_candidate symbol missing from compiled object")
        raw_code, relocs = item
        rodata, _ = _extract_rodata(obj_path)

        staged = bytearray(raw_code)
        for reloc in relocs:
            if reloc.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                if reloc.symbol_name != "AsdMem_AllocAlign":
                    raise ValueError(f"Unexpected external call relocation: {reloc}")
                insn = struct.unpack_from("<I", staged, reloc.offset)[0]
                pc = INJECT_ADDR + reloc.offset + 8
                imm24 = ((ASD_MEM_ALLOC_ALIGN - pc) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", staged, reloc.offset, (insn & 0xFF000000) | imm24)
            elif reloc.relocation_type == 2:  # R_ARM_ABS32
                addend = struct.unpack_from("<I", staged, reloc.offset)[0]
                if reloc.symbol_name == "" and addend < len(rodata):
                    struct.pack_into("<I", staged, reloc.offset, RODATA_ADDR + addend)
                else:
                    raise ValueError(f"Unsupported R_ARM_ABS32 relocation: {reloc}")
            else:
                raise ValueError(f"Unsupported relocation type: {reloc}")

        code = bytes(staged)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj_path.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
            "relocation_count": len(relocs),
        }
        return code, rodata, meta


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    rodata: bytes,
    size_arg: int,
    alloc_return: int,
) -> dict[str, Any]:
    """Execute either original code.bin (cand_code=None) or compiled candidate."""
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.mem_map(CODE_BASE, TEXT_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(STACK_ADDR, b"\xCC" * STACK_SIZE)

    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        if rodata:
            uc.mem_write(RODATA_ADDR, rodata)
        entry = INJECT_ADDR
    else:
        entry = FUNC_ADDR

    # Stub AsdMem_AllocAlign at its pinned address with BX LR + hook
    uc.mem_write(ASD_MEM_ALLOC_ALIGN, BX_LR_ARM)
    calls: list[dict[str, int]] = []

    def on_alloc_align(emu: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        if addr != ASD_MEM_ALLOC_ALIGN:
            return
        sp = emu.reg_read(A.UC_ARM_REG_SP)
        arg4_flag = struct.unpack("<I", emu.mem_read(sp, 4))[0]
        calls.append(
            {
                "a0": emu.reg_read(A.UC_ARM_REG_R0),
                "a1": emu.reg_read(A.UC_ARM_REG_R1),
                "a2": emu.reg_read(A.UC_ARM_REG_R2),
                "size": emu.reg_read(A.UC_ARM_REG_R3),
                "flag": arg4_flag,
            }
        )
        emu.reg_write(A.UC_ARM_REG_R0, alloc_return & 0xFFFFFFFF)

    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_alloc_align,
        begin=ASD_MEM_ALLOC_ALIGN,
        end=ASD_MEM_ALLOC_ALIGN + 4,
    )

    uc.reg_write(A.UC_ARM_REG_R0, size_arg & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, 0x11111111)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.emu_start(entry, RETURN_ADDR, timeout=1_000_000, count=10_000)

    r0 = uc.reg_read(A.UC_ARM_REG_R0)
    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    pc_after = uc.reg_read(A.UC_ARM_REG_PC)
    callee_after = [uc.reg_read(reg) for reg in CALLEE_REGS]
    abi_ok = (
        callee_after == CALLEE_SENTINELS
        and sp_after == SP_INIT
        and pc_after == RETURN_ADDR
    )
    return {
        "r0": r0,
        "calls": calls,
        "abi_ok": abi_ok,
        "sp_after": sp_after,
        "pc_after": pc_after,
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["r0"] == cand["r0"]
        and orig["calls"] == cand["calls"]
        and orig["abi_ok"]
        and cand["abi_ok"]
    )


def build_cases(seed: int, random_cases: int) -> list[tuple[str, int, int]]:
    cases: list[tuple[str, int, int]] = [
        ("size_zero", 0, 0x20001000),
        ("size_small_1", 1, 0x20001080),
        ("size_small_13", 13, 0x20001100),
        ("size_aligned_100", 0x100, 0x20002000),
        ("size_aligned_1000", 0x1000, 0x20004000),
        ("size_large_16m", 0x01000000, 0x20100000),
        ("size_max_u32_oom", 0xFFFFFFFF, 0x00000000),
    ]
    rng = random.Random(seed)
    for idx in range(random_cases):
        sz = rng.randrange(0, 0x10000000)
        ret = rng.choice([0x00000000, 0x20000000 + rng.randrange(0, 0x100000, 0x100)])
        cases.append((f"rand_{idx}", sz, ret))
    return cases


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 4,
    overwrite: bool = False,
) -> dict[str, Any]:
    output_dir.mkdir(parents=True, exist_ok=True)
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(
            f"Report already exists at {report_path}; pass --overwrite to replace."
        )

    image = verify_reference(image_path)
    cand_code, rodata, meta = compile_candidate(SOURCE, out_dir=output_dir)

    direct_results: list[dict[str, Any]] = []
    for label, size_arg, alloc_ret in build_cases(seed, cases):
        orig = execute_case(image, None, b"", size_arg, alloc_ret)
        cand = execute_case(image, cand_code, rodata, size_arg, alloc_ret)
        expected_calls = [
            {"a0": 0x100, "a1": 0x100, "a2": 0, "size": size_arg, "flag": 1}
        ]
        r0_parity = orig["r0"] == cand["r0"] == alloc_ret
        arg_parity = orig["calls"] == cand["calls"] == expected_calls
        abi_ok = orig["abi_ok"] and cand["abi_ok"]
        passed = r0_parity and arg_parity and abi_ok
        direct_results.append(
            {
                "label": label,
                "size": size_arg,
                "alloc_return": hex(alloc_ret),
                "orig_r0": hex(orig["r0"]),
                "cand_r0": hex(cand["r0"]),
                "r0_parity": r0_parity,
                "arg_parity": arg_parity,
                "abi_ok": abi_ok,
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_arg0_alignment",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 1u)",
            "AsdMem_AllocAlign(0x80u, 0x100u, 0u, size, 1u)",
            0x40,
            0x20001000,
        ),
        (
            "wrong_arg1_alignment",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 1u)",
            "AsdMem_AllocAlign(0x100u, 0x40u, 0u, size, 1u)",
            0x40,
            0x20001000,
        ),
        (
            "wrong_flag",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 1u)",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 0u)",
            0x40,
            0x20001000,
        ),
        (
            "wrong_return_null",
            "return AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 1u);",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, size, 1u); return nullptr;",
            0x40,
            0x20001000,
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_size, ctrl_ret in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_size, ctrl_ret)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_size, ctrl_ret)
            controls.append({"name": name, "detected": not states_equal(orig_ref, m_res)})

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "ledger_size_bytes": LEDGER_SIZE,
        "trailing_veneer_bytes": 8,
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
                "4 BL callers (0x00214284, 0x0023E964, 0x003CF244, 0x003D0FC4) consume r0; "
                "r0 return parity and AsdMem_AllocAlign argument parity are verified directly. "
                "Trailing 8 B veneer at 0x002C68B4 has 3 B callers and is outside the 104 B true span."
            ),
        },
        "limitations": [
            "Extern callee AsdMem_AllocAlign (0x002C54F0) is stubbed at its code.bin VA to capture (a0, a1, a2, size, flag) and return a controlled pointer.",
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
