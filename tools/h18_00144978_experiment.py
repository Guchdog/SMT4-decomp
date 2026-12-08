#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00144978 (AsdMemory_func_00144978)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00144978_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00144978-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00144978
FUNC_END = 0x00144AB8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 320 bytes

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
HEAP_STRUCT_ADDR = DATA_ADDR + 0x00001000
HEAP_STRUCT_SIZE = 0x1C
FREE_NODES_ADDR = DATA_ADDR + 0x00002000
FREE_NODES_REGION_SIZE = 0x1000
BLOCK_NODE_SIZE = 0x10
ALLOC_NODES_ADDR = DATA_ADDR + 0x00010000

ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_MEM_BLOCK_TREE_INSERT = 0x002C38D4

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
    ASD_MEM_BLOCK_TREE_INSERT: "AsdMemBlockTree_Insert",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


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


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_00144978_candidate"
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


def build_heap_memory(
    free_blocks: list[tuple[int, int]],
    tree_root: int = 0,
    tree_tail: int = 0,
    tree_count: int = 0,
) -> tuple[bytes, bytes]:
    """Serialize AsdMemBlockHeap (0x1C bytes) and linked AsdMemoryBlock free nodes."""
    nodes_buf = bytearray(FREE_NODES_REGION_SIZE)
    n = len(free_blocks)
    if n * BLOCK_NODE_SIZE > FREE_NODES_REGION_SIZE:
        raise ValueError("too many free blocks for test region")

    total_free_bytes = 0
    for idx, (blk_start, blk_size) in enumerate(free_blocks):
        total_free_bytes += blk_size
        prev_addr = FREE_NODES_ADDR + (idx - 1) * BLOCK_NODE_SIZE if idx > 0 else 0
        next_addr = FREE_NODES_ADDR + (idx + 1) * BLOCK_NODE_SIZE if idx + 1 < n else 0
        struct.pack_into(
            "<IIII",
            nodes_buf,
            idx * BLOCK_NODE_SIZE,
            blk_start & 0xFFFFFFFF,
            blk_size & 0xFFFFFFFF,
            prev_addr & 0xFFFFFFFF,
            next_addr & 0xFFFFFFFF,
        )

    free_head = FREE_NODES_ADDR if n > 0 else 0
    free_tail = FREE_NODES_ADDR + (n - 1) * BLOCK_NODE_SIZE if n > 0 else 0
    heap_buf = struct.pack(
        "<IIIIIII",
        tree_root & 0xFFFFFFFF,
        tree_tail & 0xFFFFFFFF,
        tree_count & 0xFFFFFFFF,
        free_head & 0xFFFFFFFF,
        free_tail & 0xFFFFFFFF,
        n & 0xFFFFFFFF,
        total_free_bytes & 0xFFFFFFFF,
    )
    return heap_buf, bytes(nodes_buf)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    free_blocks: list[tuple[int, int]],
    req_size: int,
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
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    heap_init, nodes_init = build_heap_memory(free_blocks)
    uc.mem_write(HEAP_STRUCT_ADDR, heap_init)
    uc.mem_write(FREE_NODES_ADDR, nodes_init)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    alloc_cursor = ALLOC_NODES_ADDR
    allocs: list[tuple[int, int]] = []
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal alloc_cursor
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
        s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]

        if name == "AsdMem_AllocAlign":
            ptr = alloc_cursor
            alloc_bytes = max(16, (r3 + 15) & ~15)
            alloc_cursor += alloc_bytes
            allocs.append((ptr, r3))
            # Fill with sentinel pattern so uninitialized fields are caught.
            uc_inst.mem_write(ptr, b"\xAA" * r3)
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0], "ret": ptr})
        elif name == "AsdMemBlockTree_Insert":
            root, _tail, count = struct.unpack("<III", bytes(uc_inst.mem_read(r0, 12)))
            new_root = root if root != 0 else r1
            uc_inst.mem_write(r0, struct.pack("<III", new_root, r1, (count + 1) & 0xFFFFFFFF))
            trace.append({"name": name, "args": [r0, r1]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, HEAP_STRUCT_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, req_size & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=20000)

    r0_end = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    heap_after = bytes(uc.mem_read(HEAP_STRUCT_ADDR, HEAP_STRUCT_SIZE))
    nodes_after = bytes(uc.mem_read(FREE_NODES_ADDR, max(1, len(free_blocks)) * BLOCK_NODE_SIZE))
    alloc_after = [
        {"addr": hex(ptr), "size": sz, "bytes_hex": bytes(uc.mem_read(ptr, sz)).hex()}
        for ptr, sz in allocs
    ]
    t_root, t_tail, t_count, f_head, f_tail, f_count, f_bytes = struct.unpack("<IIIIIII", heap_after)

    return {
        "r0": r0_end,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "heap_bytes": heap_after,
        "nodes_bytes": nodes_after,
        "alloc_nodes": alloc_after,
        "heap_summary": {
            "tree_root": hex(t_root),
            "tree_tail": hex(t_tail),
            "tree_count": t_count,
            "free_head": hex(f_head),
            "free_tail": hex(f_tail),
            "free_count": f_count,
            "free_bytes": f_bytes,
        },
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["heap_bytes"] == b["heap_bytes"]
        and a["nodes_bytes"] == b["nodes_bytes"]
        and a["alloc_nodes"] == b["alloc_nodes"]
    )


def build_test_scenarios(
    rng: random.Random, extra_cases: int
) -> list[tuple[str, list[tuple[int, int]], int]]:
    scenarios: list[tuple[str, list[tuple[int, int]], int]] = [
        ("oom_empty_free_list", [], 0x80),
        (
            "oom_no_block_large_enough",
            [(0x30000000, 0x80), (0x30001000, 0x100)],
            0x180,
        ),
        (
            "exact_fit_single_block",
            [(0x30000000, 0x200)],
            0x181,  # rounds up to 0x200
        ),
        (
            "exact_fit_head_of_multi",
            [(0x30000000, 0x100), (0x30001000, 0x200), (0x30002000, 0x400)],
            0x100,
        ),
        (
            "exact_fit_middle_of_multi",
            [(0x30000000, 0x80), (0x30001000, 0x180), (0x30002000, 0x400)],
            0x101,  # skips 0x80, rounds 0x101 -> 0x180, exact fits middle
        ),
        (
            "exact_fit_tail_of_multi",
            [(0x30000000, 0x80), (0x30001000, 0x100), (0x30002000, 0x300)],
            0x281,  # skips first two, rounds 0x281 -> 0x300, exact fits tail
        ),
        (
            "split_unaligned_front",
            [(0x30000000, 0x80), (0x30001000, 0x400)],
            0x105,  # skips 0x80, rounds 0x105 -> 0x180, splits 0x400 -> 0x180 + 0x280
        ),
        (
            "split_zero_size",
            [(0x30000000, 0x100)],
            0x0,
        ),
    ]
    for idx in range(extra_cases):
        n_blocks = rng.randint(1, 6)
        blocks: list[tuple[int, int]] = []
        addr_cursor = 0x31000000
        for _ in range(n_blocks):
            blk_sz = rng.randint(1, 12) * 0x80
            blocks.append((addr_cursor, blk_sz))
            addr_cursor += blk_sz + 0x100
        req = rng.randint(1, 14) * 0x40 - rng.randint(0, 0x1F)
        if req < 0:
            req = 0x80
        scenarios.append((f"random_{idx}", blocks, req))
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

    for i, (label, free_blocks, req_size) in enumerate(scenarios):
        orig = execute_case(image, None, b"", free_blocks, req_size)
        cand = execute_case(image, cand_code, cand_rodata, free_blocks, req_size)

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
                "label": label,
                "block_count": len(free_blocks),
                "req_size": hex(req_size),
                "r0_orig": hex(orig["r0"]),
                "r0_cand": hex(cand["r0"]),
                "r0_parity": orig["r0"] == cand["r0"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "heap_summary": cand["heap_summary"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_oom_return",
            "return nullptr;",
            "return reinterpret_cast<void*>(0xDEAD0001u);",
            [],
            0x80,
        ),
        (
            "wrong_align_mask",
            "if ((size & 0x7Fu) != 0u) {\n        size += 0x80u - (size & 0x7Fu);\n    }",
            "if ((size & 0x3Fu) != 0u) {\n        size += 0x40u - (size & 0x3Fu);\n    }",
            [(0x30000000, 0x400)],
            0x81,
        ),
        (
            "wrong_exact_fit_free_count",
            "heap->free_count -= 1;",
            "heap->free_count += 1;",
            [(0x30000000, 0x200)],
            0x200,
        ),
        (
            "wrong_split_alloc_size",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x10u, 1u)",
            "AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x20u, 1u)",
            [(0x30000000, 0x400)],
            0x100,
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_blocks, ctrl_req in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_blocks, ctrl_req)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_blocks, ctrl_req)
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
            "reason": "Callers at 0x002B27D4 and 0x002B27E8 consume r0 (block->start or nullptr); r0 return parity and heap/free-list mutations are verified directly.",
        },
        "limitations": [
            "Extern callees (AsdMem_AllocAlign at 0x002C54F0 and AsdMemBlockTree_Insert at 0x002C38D4) are stubbed at their code.bin VAs with deterministic node allocation and tree-header updates.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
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
