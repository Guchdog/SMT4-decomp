#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003AD300 (bibleLegionDraw_func_003ad300)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SRC = ROOT / "experiments/semantic_equivalence/h18_003ad300_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003ad300-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
TEXT_SIZE = 0x00400000
FUNC_ADDR = 0x003AD300
FUNC_END = 0x003AD554
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 596 bytes
MGR_ADDR = 0x0043D9E0  # g_BibleLegionDrawManager (8 bytes)

RODATA_ADDR = 0x00800000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00010000
RETURN_ADDR = INJECT_ADDR + 0xF000

STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

HEAP_ADDR = 0x20000000
HEAP_SIZE = 0x00010000
ALLOC_WORK_ADDR = HEAP_ADDR + 0x1000
PREEXISTING_WORK_ADDR = HEAP_ADDR + 0x4000
CALC_TASK_ADDR = HEAP_ADDR + 0x8000
WORK_SIZE = 0x474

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
D8_SENTINEL = 0x3FF8000000000000

CALLEES: dict[int, str] = {
    0x002C4B84: "AsdMem_Alloc",
    0x002C0BCC: "Random_Range",
    0x002C4B30: "AsdMem_Zero",
    0x002C5978: "AsdTask_CreateCalc",
    0x002C3344: "UiSpriteGroup_Init",
    0x002C32F8: "UiSpriteGroup_BindTable",
    0x002BDB2C: "camp_func_002bdb2c",
    0x002AF854: "battle_func_002af854",
}

TARGET_SYMBOLS: dict[str, int] = {
    "g_BibleLegionDrawManager": MGR_ADDR,
    **{name: addr for addr, name in CALLEES.items()},
}


def arm_branch(src: int, tgt: int, link: bool = False) -> bytes:
    offset = tgt - (src + 8)
    if offset & 3:
        raise ValueError(f"unaligned branch target 0x{tgt:08x} from 0x{src:08x}")
    imm24 = (offset >> 2) & 0x00FFFFFF
    opcode = 0xEB000000 if link else 0xEA000000
    return struct.pack("<I", opcode | imm24)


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

            if s_name in TARGET_SYMBOLS:
                sym_base = TARGET_SYMBOLS[s_name]
            elif sec_name == ".text" or s_name == ".text":
                sym_base = target_addr + s_val
            elif s_shndx in rodata_map:
                sym_base = rodata_addr + rodata_map[s_shndx] + s_val
            else:
                raise ValueError(
                    f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                )

            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                reloc_vma = target_addr + r_off
                mutable[r_off : r_off + 4] = arm_branch(
                    reloc_vma, sym_base, link=(r_type == 28)
                )
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")
    return bytes(mutable), rodata


def compile_candidate(
    out_dir: Path, source: Path = SRC, name: str = "candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj = out_dir / f"{name}.o"
    res = compile_tu_armv6k(source, obj, repo_root=ROOT)
    if res.returncode != 0:
        raise RuntimeError(res.stderr or res.stdout or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(
        obj, "h18_003ad300_candidate", INJECT_ADDR, RODATA_ADDR
    )
    meta = {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size_bytes": len(code),
        "rodata_size_bytes": len(rodata),
    }
    return code, rodata, meta


def read_c_string(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.decode("ascii", errors="replace")


def execute_case(
    image: bytes,
    code: bytes | None,
    rodata: bytes,
    *,
    draw_ref_count: int,
    tex_ref_count: int,
    initial_work_ptr: int,
    random_draws: list[int],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(CODE_BASE, TEXT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image[:TEXT_SIZE])
    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(HEAP_ADDR, HEAP_SIZE, unicorn.UC_PROT_ALL)

    # Poison ALLOC_WORK_ADDR and prefill PREEXISTING_WORK_ADDR if used
    uc.mem_write(ALLOC_WORK_ADDR, b"\xAA" * WORK_SIZE)
    if initial_work_ptr != 0:
        uc.mem_write(initial_work_ptr, b"\x5A" * WORK_SIZE)

    # Initialize g_BibleLegionDrawManager at 0x0043D9E0
    mgr_bytes = struct.pack("<bbHI", draw_ref_count, tex_ref_count, 0, initial_work_ptr)
    uc.mem_write(MGR_ADDR, mgr_bytes)

    # Stub all 8 callees with `bx lr`
    bx_lr = struct.pack("<I", 0xE12FFF1E)
    for addr in CALLEES:
        uc.mem_write(addr, bx_lr)

    if code is not None:
        uc.mem_write(INJECT_ADDR, code)
        uc.mem_write(FUNC_ADDR, arm_branch(FUNC_ADDR, INJECT_ADDR, link=False))

    trace: list[dict[str, Any]] = []
    rand_idx = 0

    def on_code(uc_inst: unicorn.Uc, addr: int, _size: int, _user_data: Any) -> None:
        nonlocal rand_idx
        name = CALLEES.get(addr)
        if name is None:
            return
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)

        if name == "AsdMem_Alloc":
            flag = struct.unpack_from("<I", uc_inst.mem_read(sp, 4))[0]
            trace.append({"fn": name, "args": [r0, r1, r2, r3, flag]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, ALLOC_WORK_ADDR)
        elif name == "Random_Range":
            val = random_draws[rand_idx % len(random_draws)] % max(1, r0)
            rand_idx += 1
            trace.append({"fn": name, "args": [r0], "ret": val})
            uc_inst.reg_write(A.UC_ARM_REG_R0, val)
        elif name == "AsdMem_Zero":
            trace.append({"fn": name, "args": [r0, r1]})
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif name == "AsdTask_CreateCalc":
            cb, a5, a6 = struct.unpack_from("<III", uc_inst.mem_read(sp, 12))
            task_name = read_c_string(uc_inst, r0)
            trace.append({"fn": name, "args": [task_name, r1, r2, r3, cb, a5, a6]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, CALC_TASK_ADDR)
        elif name == "UiSpriteGroup_Init":
            trace.append({"fn": name, "args": [r0]})
        elif name == "UiSpriteGroup_BindTable":
            stack_args = list(struct.unpack_from("<7I", uc_inst.mem_read(sp, 28)))
            trace.append({"fn": name, "args": [r0, r1, r2, r3, *stack_args]})
        elif name == "camp_func_002bdb2c":
            s0_bits = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            a4 = struct.unpack_from("<I", uc_inst.mem_read(sp, 4))[0]
            trace.append({"fn": name, "args": [r0, r1, r2, r3, s0_bits, a4]})
        elif name == "battle_func_002af854":
            trace.append({"fn": name, "args": [r0, r1, r2]})

    hook = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    try:
        uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
        for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
            uc.reg_write(reg, val)
        uc.reg_write(A.UC_ARM_REG_D8, D8_SENTINEL)
        uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
        uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
        uc.emu_start(FUNC_ADDR, RETURN_ADDR, count=5000)
    finally:
        uc.hook_del(hook)

    mgr_after = bytes(uc.mem_read(MGR_ADDR, 8))
    ref_after, tex_after, _pad, work_after = struct.unpack("<bbHI", mgr_after)
    work_bytes = bytes(uc.mem_read(work_after, WORK_SIZE)) if work_after != 0 else b""

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_after = uc.reg_read(A.UC_ARM_REG_D8)
    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    pc_after = uc.reg_read(A.UC_ARM_REG_PC)

    return {
        "pc": pc_after,
        "sp": sp_after,
        "r4_r11": r4_r11,
        "d8": d8_after,
        "abi_ok": (
            pc_after == RETURN_ADDR
            and sp_after == SP_INIT
            and r4_r11 == CALLEE_SENTINELS
            and d8_after == D8_SENTINEL
        ),
        "mgr_bytes": mgr_after.hex(),
        "draw_ref_count_after": ref_after,
        "tex_ref_count_after": tex_after,
        "work_ptr_after": work_after,
        "work_sha256": hashlib.sha256(work_bytes).hexdigest() if work_bytes else None,
        "work_bytes": work_bytes.hex(),
        "trace": trace,
    }


CASES: list[dict[str, Any]] = [
    {
        "name": "refcount_0_work_null",
        "draw_ref_count": 0,
        "tex_ref_count": 0,
        "initial_work_ptr": 0,
        "random_draws": [17, 143],
    },
    {
        "name": "refcount_neg1_work_null",
        "draw_ref_count": -1,
        "tex_ref_count": 2,
        "initial_work_ptr": 0,
        "random_draws": [0, 199],
    },
    {
        "name": "refcount_0_work_nonnull",
        "draw_ref_count": 0,
        "tex_ref_count": 1,
        "initial_work_ptr": PREEXISTING_WORK_ADDR,
        "random_draws": [5, 10],
    },
    {
        "name": "refcount_1_early_return",
        "draw_ref_count": 1,
        "tex_ref_count": 0,
        "initial_work_ptr": PREEXISTING_WORK_ADDR,
        "random_draws": [5, 10],
    },
    {
        "name": "refcount_5_early_return",
        "draw_ref_count": 5,
        "tex_ref_count": 3,
        "initial_work_ptr": 0,
        "random_draws": [5, 10],
    },
    {
        "name": "refcount_127_wrap",
        "draw_ref_count": 127,
        "tex_ref_count": 0,
        "initial_work_ptr": 0,
        "random_draws": [5, 10],
    },
]

MUTANTS: list[tuple[str, str, str]] = [
    (
        "mutant_invert_refcount_gate",
        "if (mgr->draw_ref_count > 0) {",
        "if (mgr->draw_ref_count < 0) {",
    ),
    (
        "mutant_wrong_random_offset",
        "Random_Range(0xC8) + 0x64",
        "Random_Range(0xC8) + 0x65",
    ),
    (
        "mutant_wrong_sprite_loop_count",
        "for (u32 i = 0; i < 2; ++i) {",
        "for (u32 i = 0; i < 1; ++i) {",
    ),
]


def run_differential(output_dir: Path, image_path: Path = BIN) -> dict[str, Any]:
    image = image_path.read_bytes()
    if hashlib.sha256(image).hexdigest() != REFERENCE_SHA256:
        raise ValueError("pinned code.bin sha256 mismatch")

    code, rodata, meta = compile_candidate(output_dir)
    results: list[dict[str, Any]] = []
    failures: list[str] = []

    for case in CASES:
        kw = {
            "draw_ref_count": case["draw_ref_count"],
            "tex_ref_count": case["tex_ref_count"],
            "initial_work_ptr": case["initial_work_ptr"],
            "random_draws": case["random_draws"],
        }
        orig = execute_case(image, None, b"", **kw)
        cand = execute_case(image, code, rodata, **kw)

        passed = (
            orig["abi_ok"]
            and cand["abi_ok"]
            and orig["mgr_bytes"] == cand["mgr_bytes"]
            and orig["work_bytes"] == cand["work_bytes"]
            and orig["trace"] == cand["trace"]
        )
        if not passed:
            failures.append(case["name"])

        results.append(
            {
                "name": case["name"],
                "pass": passed,
                "abi_ok": orig["abi_ok"] and cand["abi_ok"],
                "mgr_parity": orig["mgr_bytes"] == cand["mgr_bytes"],
                "work_parity": orig["work_bytes"] == cand["work_bytes"],
                "trace_parity": orig["trace"] == cand["trace"],
                "trace_len": len(orig["trace"]),
                "draw_ref_count_after": orig["draw_ref_count_after"],
                "work_ptr_after": hex(orig["work_ptr_after"]),
            }
        )

    source_text = SRC.read_text(encoding="utf-8")
    neg_controls: dict[str, bool] = {}
    for m_name, before, after in MUTANTS:
        if before not in source_text:
            raise ValueError(f"mutant pattern not found for {m_name}: {before!r}")
        mutant_src = output_dir / f"{m_name}.cpp"
        mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
        m_code, m_rodata, _ = compile_candidate(output_dir, mutant_src, m_name)
        detected = False
        for case in CASES:
            kw = {
                "draw_ref_count": case["draw_ref_count"],
                "tex_ref_count": case["tex_ref_count"],
                "initial_work_ptr": case["initial_work_ptr"],
                "random_draws": case["random_draws"],
            }
            orig = execute_case(image, None, b"", **kw)
            mut = execute_case(image, m_code, m_rodata, **kw)
            if (
                orig["mgr_bytes"] != mut["mgr_bytes"]
                or orig["work_bytes"] != mut["work_bytes"]
                or orig["trace"] != mut["trace"]
            ):
                detected = True
                break
        neg_controls[m_name] = detected

    report = {
        "schema": 1,
        "target_address": f"0x{FUNC_ADDR:08x}",
        "target_symbol": "bibleLegionDraw_func_003ad300",
        "reference_sha256": REFERENCE_SHA256,
        "original_size_bytes": ORIG_SIZE,
        **meta,
        "passed": (not failures) and all(neg_controls.values()),
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": neg_controls,
    }

    output_dir.mkdir(parents=True, exist_ok=True)
    (output_dir / "differential.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Output directory for compiled objects and differential.json",
    )
    p.add_argument(
        "--image",
        type=Path,
        default=BIN,
        help="Path to pinned code.bin",
    )
    p.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow overwriting an existing output directory",
    )
    return p.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    if args.output_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {args.output_dir}", file=sys.stderr)
        return 1
    report = run_differential(args.output_dir, args.image)
    ok = report["passed"]
    print(
        f"0x{FUNC_ADDR:08x}: cases={report['case_count']} "
        f"failures={len(report['failures'])} "
        f"cand_size={report['candidate_size_bytes']}B "
        f"neg_controls={all(report['negative_controls'].values())}"
    )
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
