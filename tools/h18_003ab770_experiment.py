#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003AB770 (bibleLegionSkill_func_003ab770)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003ab770_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003ab770-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003AB770
FUNC_END = 0x003AB9C0
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 592 bytes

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
WORK_OFFSET = 0x00001000
WORK_SIZE = 0xA5B4
VTABLE_ADDR = DATA_ADDR + 0x00020000
HEAP_ADDR = DATA_ADDR + 0x00021000

VTABLE_SLOT8_STUB = DATA_ADDR + 0x00030000
MGR_ADDR = 0x0043D9F8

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

CALLEE_NAMES = {
    0x0022E490: "unite_func_0022e490",
    VTABLE_SLOT8_STUB: "work_vtable_8",
    0x003ACD48: "engine_func_003acd48",
    0x002C4B84: "AsdMem_Alloc",
    0x002C5978: "AsdTask_CreateCalc",
    0x002C4C00: "AsdTask_CreateDraw",
    0x00232800: "unite_func_00232800",
    0x00233600: "unite_func_00233600",
    0x002333D4: "shop_func_002333d4",
    0x002C23F8: "AsdMemory_func_002c23f8",
    0x002333BC: "unite_func_002333bc",
    0x003AB0D0: "unite_func_003ab0d0",
    0x00233804: "unite_func_00233804",
    0x0029F10C: "camp_func_0029f10c",
    0x003AD300: "bibleLegionDraw_func_003ad300",
}

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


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
            if sec_name == ".text" or s_name == ".text":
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
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidate(source: Path = SOURCE, symbol: str = "h18_003ab770_candidate") -> tuple[bytes, bytes, dict[str, Any]]:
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


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    if addr == 0:
        return "<null>"
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(0)
    data = raw if nul < 0 else raw[:nul]
    return data.decode("ascii", errors="replace")


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    work_init: bytes,
    work_addr: int,
    mgr_init: int,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    # Seed work, vtable, manager global, and stub code.
    uc.mem_write(work_addr, work_init)
    struct_vtable = bytearray(0x40)
    struct.pack_into("<I", struct_vtable, 0x20, VTABLE_SLOT8_STUB)
    uc.mem_write(VTABLE_ADDR, bytes(struct_vtable))
    uc.mem_write(work_addr, struct.pack("<I", VTABLE_ADDR))
    uc.mem_write(MGR_ADDR, struct.pack("<I", mgr_init))

    for addr in CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_BYTES)

    heap_cursor = HEAP_ADDR
    allocs: list[tuple[int, int]] = []
    trace: list[dict[str, Any]] = []
    task_seq = [0]

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal heap_cursor
        name = CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp, 16)))

        event: dict[str, Any] = {"name": name}
        if name in ("unite_func_0022e490", "work_vtable_8", "unite_func_00233600", "unite_func_003ab0d0"):
            event["args"] = [r0]
        elif name in ("engine_func_003acd48", "bibleLegionDraw_func_003ad300"):
            event["args"] = []
        elif name == "AsdMem_Alloc":
            # Keep only semantic allocation args (align_a, align_b, flags, size, count).
            event["args"] = [r0, r1, r2, r3, s0]
            ptr = heap_cursor
            alloc_bytes = max(4, (r3 * s0 + 15) & ~15)
            heap_cursor += alloc_bytes
            allocs.append((ptr, r3 * s0))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdTask_CreateCalc":
            handle_ptr = s2
            handle_val = struct.unpack("<I", bytes(uc_inst.mem_read(handle_ptr, 4)))[0]
            mgr_val = struct.unpack("<I", bytes(uc_inst.mem_read(MGR_ADDR, 4)))[0]
            event["args"] = [read_cstr(uc_inst, r0), r1, r2, r3, s0, s1, handle_ptr, handle_val, mgr_val]
            task_seq[0] += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x30001000 + task_seq[0])
        elif name == "AsdTask_CreateDraw":
            handle_ptr = s2
            handle_val = struct.unpack("<I", bytes(uc_inst.mem_read(handle_ptr, 4)))[0]
            event["args"] = [read_cstr(uc_inst, r0), r1, r2, r3, s0, s1, handle_ptr, handle_val, s3]
            task_seq[0] += 1
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0x30002000 + task_seq[0])
        elif name in ("unite_func_00232800", "unite_func_00233804"):
            event["args"] = [r0, r1, r2, r3]
        elif name in ("shop_func_002333d4", "camp_func_0029f10c"):
            event["args"] = [r0, r1]
        elif name == "AsdMemory_func_002c23f8":
            event["args"] = [r0]
            ptr = heap_cursor
            alloc_bytes = max(16, (r0 + 15) & ~15)
            heap_cursor += alloc_bytes
            allocs.append((ptr, r0))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "unite_func_002333bc":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, r0)

        trace.append(event)
        uc_inst.reg_write(A.UC_ARM_REG_PC, uc_inst.reg_read(A.UC_ARM_REG_LR))

    for addr in CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, work_addr)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF
    work_after = bytes(uc.mem_read(work_addr, WORK_SIZE))
    mgr_after = struct.unpack("<I", bytes(uc.mem_read(MGR_ADDR, 4)))[0]
    heap_after = [
        {"addr": hex(ptr), "size": sz, "bytes_hex": bytes(uc.mem_read(ptr, sz)).hex()}
        for ptr, sz in allocs
    ]

    return {
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "work_sha256": hashlib.sha256(work_after).hexdigest(),
        "work_fields": {
            "calc_task": struct.unpack_from("<I", work_after, 0x04)[0],
            "draw_up_task": struct.unpack_from("<I", work_after, 0x08)[0],
            "draw_down_task": struct.unpack_from("<I", work_after, 0x0C)[0],
            "field_014": struct.unpack_from("<I", work_after, 0x14)[0],
            "field_018": struct.unpack_from("<I", work_after, 0x18)[0],
            "completion": work_after[0x94],
            "result_enabled": work_after[0x56C],
            "ui_list": struct.unpack_from("<I", work_after, 0x590)[0],
            "field_a5b0": work_after[0xA5B0],
        },
        "mgr_handle": mgr_after,
        "heap_allocs": heap_after,
        "work_bytes": work_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["work_bytes"] == b["work_bytes"]
        and a["mgr_handle"] == b["mgr_handle"]
        and a["heap_allocs"] == b["heap_allocs"]
    )


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 8,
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
    direct_results: list[dict[str, Any]] = []

    for i in range(cases):
        work_init = bytearray(rng.randbytes(WORK_SIZE))
        work_addr = DATA_ADDR + WORK_OFFSET + (i % 4) * 0x10
        mgr_init = rng.getrandbits(32)

        orig = execute_case(image, None, b"", bytes(work_init), work_addr, mgr_init)
        cand = execute_case(image, cand_code, cand_rodata, bytes(work_init), work_addr, mgr_init)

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
                "work_addr": hex(work_addr),
                "mgr_init": hex(mgr_init),
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "work_fields": cand["work_fields"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        ("wrong_final_field_014", "work->field_014 = 1;", "work->field_014 = 0;"),
        (
            "wrong_ui_list_vtable",
            "constexpr u32 kUiListVtable = 0x0042207Cu;",
            "constexpr u32 kUiListVtable = 0x00422080u;",
        ),
        (
            "wrong_result_rows_limit",
            "unite_func_00233804(work->result_rows, 0x1Du, 0x40Eu, 0xAu);",
            "unite_func_00233804(work->result_rows, 0x1Du, 0x40Eu, 0x9u);",
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        work_init = rng.randbytes(WORK_SIZE)
        orig_ref = execute_case(image, None, b"", work_init, DATA_ADDR + WORK_OFFSET, 0x12345678)
        for name, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(
                image, m_code, m_rodata, work_init, DATA_ADDR + WORK_OFFSET, 0x12345678
            )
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
            "reason": "Dispatched via vtable slot 0x004220A0 (+0x04 of vtable 0x0042209C); zero direct BL/B callers in code.bin.",
        },
        "limitations": [
            "Extern callees (14 direct + vtable[8]) are stubbed at their code.bin VAs with deterministic return values.",
            "Heap allocations are served from a deterministic linear test arena; AsdMemory_func_002c23f8 returning nullptr is untested.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=8)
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
