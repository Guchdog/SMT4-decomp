#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0010A588 (AsdFont_func_0010a588)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0010a588_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0010a588-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x0010A588
FUNC_END = 0x0010A620
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 152 bytes

ASD_FONT_MANAGER_ADDR = 0x00464A70
ASD_FONT_MANAGER_SIZE = 0x08

CRT_SET_ENCODING_ADDR = 0x00100238
ASD_MEM_ALLOC_ALIGN_ADDR = 0x002C54F0

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x00600000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000
ALLOC_BASE_ADDR = 0x20001000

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

EXTERN_TARGETS = {
    "Crt_SetEncoding": CRT_SET_ENCODING_ADDR,
    "AsdMem_AllocAlign": ASD_MEM_ALLOC_ALIGN_ADDR,
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


@dataclass(frozen=True)
class Scenario:
    label: str
    count: int
    alloc_return: int


def branch_word(src: int, tgt: int, is_bl: bool = True) -> int:
    offset = tgt - (src + 8)
    if offset % 4 != 0 or not (-0x02000000 <= offset <= 0x01FFFFFC):
        raise ValueError(f"branch out of range: 0x{src:08x} -> 0x{tgt:08x}")
    imm24 = (offset >> 2) & 0x00FFFFFF
    opcode = 0xEB000000 if is_bl else 0xEA000000
    return opcode | imm24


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
    rodata = b"".join(rodata_chunks)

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

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""

            if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                if s_name not in EXTERN_TARGETS:
                    raise ValueError(f"unresolved branch target: {s_name!r}")
                word = branch_word(
                    target_addr + r_off,
                    EXTERN_TARGETS[s_name],
                    is_bl=(r_type == 28),
                )
                struct.pack_into("<I", mutable, r_off, word)
            elif r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                if s_name in EXTERN_TARGETS:
                    sym_base = EXTERN_TARGETS[s_name]
                elif sec_name == ".text" or s_name == ".text":
                    sym_base = target_addr + s_val
                elif s_shndx in rodata_map:
                    sym_base = rodata_addr + rodata_map[s_shndx] + s_val
                else:
                    raise ValueError(
                        f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                    )
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_0010a588_candidate"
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


def read_c_string(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.decode("ascii", errors="replace")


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

    # Seed g_AsdFontManager with sentinels.
    uc.mem_write(ASD_FONT_MANAGER_ADDR, struct.pack("<II", 0xCAFEBABE, 0xDEADBEEF))

    # Original calls Crt_SetEncoding via `blx 0x00100238` (Thumb); candidate via `bl` (ARM).
    uc.mem_write(
        CRT_SET_ENCODING_ADDR,
        BX_LR_THUMB if cand_code is None else BX_LR_ARM,
    )
    uc.mem_write(ASD_MEM_ALLOC_ALIGN_ADDR, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_crt_set_encoding(uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        mode = uc_inst.reg_read(A.UC_ARM_REG_R0)
        enc_ptr = uc_inst.reg_read(A.UC_ARM_REG_R1)
        enc_str = read_c_string(uc_inst, enc_ptr)
        trace.append(
            {
                "callee": "Crt_SetEncoding",
                "mode": mode,
                "encoding": enc_str,
            }
        )

    def on_asd_mem_alloc_align(uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        arg5 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
        trace.append(
            {
                "callee": "AsdMem_AllocAlign",
                "align": r0,
                "pool": r1,
                "flags": r2,
                "size": r3,
                "tag": arg5,
            }
        )
        uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.alloc_return)

    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_crt_set_encoding,
        begin=CRT_SET_ENCODING_ADDR,
        end=CRT_SET_ENCODING_ADDR,
    )
    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_asd_mem_alloc_align,
        begin=ASD_MEM_ALLOC_ALIGN_ADDR,
        end=ASD_MEM_ALLOC_ALIGN_ADDR,
    )

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.count & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=500_000, count=200)

    entries_ptr, mgr_count = struct.unpack(
        "<II", bytes(uc.mem_read(ASD_FONT_MANAGER_ADDR, ASD_FONT_MANAGER_SIZE))
    )
    return {
        "entries_ptr": entries_ptr,
        "mgr_count": mgr_count,
        "trace": trace,
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["entries_ptr"] == cand["entries_ptr"]
        and orig["mgr_count"] == cand["mgr_count"]
        and orig["trace"] == cand["trace"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(label="count_zero", count=0, alloc_return=ALLOC_BASE_ADDR),
        Scenario(label="count_one", count=1, alloc_return=ALLOC_BASE_ADDR + 0x100),
        Scenario(label="count_six_caller", count=6, alloc_return=ALLOC_BASE_ADDR + 0x200),
        Scenario(label="count_multi", count=16, alloc_return=ALLOC_BASE_ADDR + 0x400),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                count=rng.randint(2, 64),
                alloc_return=ALLOC_BASE_ADDR + (idx + 1) * 0x1000,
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
                "count": scenario.count,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_encoding_str",
            'Crt_SetEncoding(2, "SJIS");',
            'Crt_SetEncoding(2, "UTF8");',
            scenarios[1],  # count_one
        ),
        (
            "wrong_encoding_mode",
            'Crt_SetEncoding(2, "SJIS");',
            'Crt_SetEncoding(1, "SJIS");',
            scenarios[1],  # count_one
        ),
        (
            "wrong_entry_stride",
            "constexpr u32 kAsdFontEntryStride = 0x2Cu;",
            "constexpr u32 kAsdFontEntryStride = 0x28u;",
            scenarios[2],  # count_six_caller
        ),
        (
            "wrong_alloc_align",
            "AsdMem_AllocAlign(\n        0x100u,\n        0x100u,",
            "AsdMem_AllocAlign(\n        0x80u,\n        0x100u,",
            scenarios[1],  # count_one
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
            "reason": "Single BL caller at 0x00102AAC (ui_func_00102aa0+0xc, count=6); count=6 case, g_AsdFontManager writes, and callee traces are verified directly.",
        },
        "limitations": [
            "Both extern callees (Crt_SetEncoding at 0x00100238, AsdMem_AllocAlign at 0x002C54F0) are stubbed at their code.bin VAs with deterministic return and argument/order tracing.",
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
