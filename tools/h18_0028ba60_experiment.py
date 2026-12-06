#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential validation for 0x0028BA60 PartyPanel_DrawAndCalc."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import sys
from pathlib import Path
from typing import Any

import unicorn
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_R4,
    UC_ARM_REG_R5,
    UC_ARM_REG_R6,
    UC_ARM_REG_R7,
    UC_ARM_REG_R8,
    UC_ARM_REG_R9,
    UC_ARM_REG_R10,
    UC_ARM_REG_R11,
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
)

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.semantic_experiment_support import load_pinned_reference

CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
FUNCTIONS_CSV_PATH = ROOT / "config/functions.csv"
SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_0028ba60_candidate.cpp"

ORIG_ADDR = 0x0028BA60
ORIG_SIZE = 1608
CAND_ADDR = 0x00600000
RODATA_ADDR = 0x00700000
GLOBAL_WORK_PTR_ADDR = 0x0043DCF0
PARTY_PANEL_WORK_SIZE = 0x17F8

CALLEE_TARGETS: dict[str, int] = {
    "engine_func_002c4b84": 0x002C4B84,
    "engine_func_002c4b30": 0x002C4B30,
    "camp_func_002a0fac": 0x002A0FAC,
    "engine_func_002c5978": 0x002C5978,
    "camp_func_002c4c00": 0x002C4C00,
    "script_vm_func_00297704": 0x00297704,
    "Status_Init": 0x0028C2A8,
    "ui_func_0029eb14": 0x0029EB14,
    "camp_func_0029ea28": 0x0029EA28,
    "AsdMemory_func_002c23f8": 0x002C23F8,
    "UniteCtrl_func_003c9ebc": 0x003C9EBC,
    "camp_func_002a8a08": 0x002A8A08,
    "camp_func_00269ee0": 0x00269EE0,
    "camp_func_0026bed8": 0x0026BED8,
    "camp_func_002c3344": 0x002C3344,
    "camp_func_002c32f8": 0x002C32F8,
    "camp_func_002bdb2c": 0x002BDB2C,
    "camp_func_002bf030": 0x002BF030,
    "camp_func_002bdac0": 0x002BDAC0,
    "camp_func_0029fae8": 0x0029FAE8,
    "camp_func_0026bc28": 0x0026BC28,
}
ADDR_TO_CALLEE = {addr: name for name, addr in CALLEE_TARGETS.items()}

TARGET_SYMBOLS: dict[str, int] = {
    **CALLEE_TARGETS,
    "g_PartyPanelWork_0043dcf0": GLOBAL_WORK_PTR_ADDR,
}

CALLEE_SAVE_REGS = (
    UC_ARM_REG_R4,
    UC_ARM_REG_R5,
    UC_ARM_REG_R6,
    UC_ARM_REG_R7,
    UC_ARM_REG_R8,
    UC_ARM_REG_R9,
    UC_ARM_REG_R10,
    UC_ARM_REG_R11,
)


def branch_word(src: int, tgt: int, is_bl: bool = True) -> int:
    offset = tgt - (src + 8)
    imm24 = (offset >> 2) & 0x00FFFFFF
    opcode = 0xEB000000 if is_bl else 0xEA000000
    return opcode | imm24


def extract_rodata_str(obj_path: Path) -> bytes:
    """Extract concatenated .rodata.str* section bytes from a 32-bit LE ELF object."""
    data = obj_path.read_bytes()
    (e_shoff,) = struct.unpack_from("<I", data, 32)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    shstr_off, shstr_size = struct.unpack_from(
        "<II", data, e_shoff + e_shstrndx * e_shentsize + 16
    )
    shstr = data[shstr_off : shstr_off + shstr_size]
    for i in range(e_shnum):
        sh_name, _, _, _, sh_offset, sh_size = struct.unpack_from(
            "<6I", data, e_shoff + i * e_shentsize
        )
        end = shstr.find(b"\x00", sh_name)
        name = shstr[sh_name:end].decode("ascii", "replace")
        if name.startswith(".rodata.str"):
            return data[sh_offset : sh_offset + sh_size]
    return b""


def relocate_function(raw: bytes, relocs: list[Any], base_addr: int, rodata_addr: int) -> bytes:
    blob = bytearray(raw)
    for r in relocs:
        reloc_vma = base_addr + r.offset
        if r.relocation_type == 2:  # R_ARM_ABS32
            if r.symbol_name in TARGET_SYMBOLS:
                struct.pack_into("<I", blob, r.offset, TARGET_SYMBOLS[r.symbol_name])
            elif r.symbol_name == "":
                (cur,) = struct.unpack_from("<I", blob, r.offset)
                struct.pack_into("<I", blob, r.offset, rodata_addr + cur)
            else:
                raise KeyError(f"Unresolved ABS32 symbol: {r.symbol_name}")
        elif r.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
            if r.symbol_name not in TARGET_SYMBOLS:
                raise KeyError(f"Unresolved branch symbol: {r.symbol_name}")
            w = branch_word(
                reloc_vma,
                TARGET_SYMBOLS[r.symbol_name],
                is_bl=(r.relocation_type == 28),
            )
            struct.pack_into("<I", blob, r.offset, w)
        else:
            raise ValueError(f"Unsupported relocation type {r.relocation_type} for {r.symbol_name}")
    return bytes(blob)


def build_candidates(out_dir: Path) -> dict[str, Any]:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj_path = out_dir / "h18_0028ba60_candidate.o"
    res = compile_tu_armv6k(SRC_PATH, obj_path, ROOT)
    if res.returncode != 0:
        raise RuntimeError(f"Compilation failed:\n{res.stderr}")

    rodata = extract_rodata_str(obj_path)
    funcs = extract_elf_functions_detailed(obj_path)

    built: dict[str, bytes] = {}
    sizes: dict[str, int] = {}
    for sym in (
        "h18_0028ba60_candidate",
        "h18_0028ba60_mutant_flag_invert",
        "h18_0028ba60_mutant_slot_count",
    ):
        raw, rels = funcs[sym]
        built[sym] = relocate_function(raw, rels, CAND_ADDR, RODATA_ADDR)
        sizes[sym] = len(raw)

    return {
        "rodata": rodata,
        "blobs": built,
        "sizes": sizes,
        "obj_path": str(obj_path),
    }


def _read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 96) -> str:
    if addr == 0:
        return "<NULL>"
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(b"\x00")
    if nul >= 0:
        raw = raw[:nul]
    return raw.decode("ascii", "replace")


def run_simulation(
    image: bytes,
    cand_blob: bytes,
    rodata: bytes,
    entry: int,
    flag: int,
    *,
    camp_ctx_flag40: int = 0,
    party_count: int = 5,
    preallocated_work: bool = False,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(unicorn.arm_const.UC_CPU_ARM_11MPCORE)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00100000, 0x00480000, unicorn.UC_PROT_ALL)
    uc.mem_write(0x00100000, image)

    uc.mem_map(CAND_ADDR, 0x2000, unicorn.UC_PROT_ALL)
    uc.mem_write(CAND_ADDR, cand_blob + b"\x00" * (0x2000 - len(cand_blob)))

    uc.mem_map(RODATA_ADDR, 0x1000, unicorn.UC_PROT_ALL)
    uc.mem_write(RODATA_ADDR, rodata + b"\x00" * (0x1000 - len(rodata)))

    STACK_BASE = 0x0FFF0000
    uc.mem_map(STACK_BASE, 0x10000, unicorn.UC_PROT_ALL)
    SP_INIT = STACK_BASE + 0x8000

    HEAP_BASE = 0x08000000
    uc.mem_map(HEAP_BASE, 0x40000, unicorn.UC_PROT_ALL)
    WORK_ADDR = 0x08001000
    CAMP_CTX_ADDR = 0x08004000
    PARTY_ADDR = 0x08008000
    ALLOC_START = 0x08020000

    uc.mem_write(WORK_ADDR, b"\xAA" * PARTY_PANEL_WORK_SIZE)
    uc.mem_write(CAMP_CTX_ADDR + 0x40, bytes([camp_ctx_flag40 & 0xFF]))
    uc.mem_write(PARTY_ADDR + 0x910B, bytes([party_count & 0xFF]))
    uc.mem_write(
        GLOBAL_WORK_PTR_ADDR,
        struct.pack("<I", WORK_ADDR if preallocated_work else 0),
    )

    # Stub all external callees with `bx lr`
    for addr in CALLEE_TARGETS.values():
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    state: dict[str, Any] = {
        "alloc_cursor": ALLOC_START,
        "allocs": [],
        "trace": [],
    }

    def hook_code(uc_inst: unicorn.Uc, address: int, size: int, user_data: Any) -> None:
        name = ADDR_TO_CALLEE.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)

        entry_rec: dict[str, Any] = {"callee": name}

        if name == "engine_func_002c4b84":
            stack0 = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
            entry_rec["args"] = [r0, r1, r2, r3, stack0]
            uc_inst.reg_write(UC_ARM_REG_R0, WORK_ADDR)
        elif name == "engine_func_002c4b30":
            entry_rec["args"] = [r0, r1]
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif name == "camp_func_002a0fac":
            entry_rec["args"] = []
            uc_inst.reg_write(UC_ARM_REG_R0, CAMP_CTX_ADDR)
        elif name == "engine_func_002c5978":
            stack_args = list(struct.unpack("<3I", uc_inst.mem_read(sp, 12)))
            entry_rec["args"] = [_read_cstr(uc_inst, r0), r1, r2, r3, *stack_args]
            uc_inst.reg_write(UC_ARM_REG_R0, 0x11110001)
        elif name == "camp_func_002c4c00":
            stack_args = list(struct.unpack("<4I", uc_inst.mem_read(sp, 16)))
            entry_rec["args"] = [_read_cstr(uc_inst, r0), r1, r2, r3, *stack_args]
            uc_inst.reg_write(UC_ARM_REG_R0, 0x11110002)
        elif name == "script_vm_func_00297704":
            path_str = _read_cstr(uc_inst, r0)
            entry_rec["args"] = [path_str, r1, r2]
            handle = 0x22220001 if "mbm" in path_str else 0x22220002
            uc_inst.mem_write(r1, struct.pack("<I", handle))
        elif name in ("Status_Init", "camp_func_0029ea28", "camp_func_002a8a08", "camp_func_0026bed8", "camp_func_0026bc28"):
            entry_rec["args"] = []
            if name == "camp_func_002a8a08":
                uc_inst.reg_write(UC_ARM_REG_R0, PARTY_ADDR)
        elif name in ("ui_func_0029eb14", "camp_func_002c3344"):
            entry_rec["args"] = [r0]
        elif name == "AsdMemory_func_002c23f8":
            entry_rec["args"] = [r0]
            ptr = state["alloc_cursor"]
            aligned = (r0 + 7) & ~7
            state["alloc_cursor"] += aligned
            uc_inst.mem_write(ptr, b"\x00" * aligned)
            state["allocs"].append((ptr, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, ptr)
        elif name == "UniteCtrl_func_003c9ebc":
            entry_rec["args"] = [r0]
            uc_inst.reg_write(UC_ARM_REG_R0, r0)
        elif name in ("camp_func_00269ee0", "camp_func_002bf030"):
            entry_rec["args"] = [r0, r1]
        elif name == "camp_func_002bdac0":
            entry_rec["args"] = [r0, r1, r2]
        elif name == "camp_func_002c32f8":
            stack_args = list(struct.unpack("<7I", uc_inst.mem_read(sp, 28)))
            entry_rec["args"] = [r0, r1, r2, r3, *stack_args]
        elif name == "camp_func_002bdb2c":
            stack0 = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
            s0 = uc_inst.reg_read(UC_ARM_REG_S0)
            entry_rec["args"] = [r0, r1, r2, r3, stack0, s0]
        elif name == "camp_func_0029fae8":
            stack_args = list(struct.unpack("<2I", uc_inst.mem_read(sp, 8)))
            entry_rec["args"] = [r0, r1, r2, r3, *stack_args]

        state["trace"].append(entry_rec)

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00480000)

    sentinels = {reg: 0xDEAD0000 + idx for idx, reg in enumerate(CALLEE_SAVE_REGS, start=4)}
    for reg, val in sentinels.items():
        uc.reg_write(reg, val)

    RETURN_ADDR = 0x00100004
    uc.reg_write(UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(UC_ARM_REG_R0, flag & 0xFFFFFFFF)

    uc.emu_start(entry, RETURN_ADDR, timeout=1_000_000, count=200_000)

    abi_ok = (uc.reg_read(UC_ARM_REG_SP) == SP_INIT) and all(
        uc.reg_read(reg) == val for reg, val in sentinels.items()
    )
    work_mem = bytes(uc.mem_read(WORK_ADDR, PARTY_PANEL_WORK_SIZE))
    global_ptr = struct.unpack("<I", uc.mem_read(GLOBAL_WORK_PTR_ADDR, 4))[0]
    alloc_snaps = [
        (ptr, sz, bytes(uc.mem_read(ptr, sz))) for ptr, sz in state["allocs"]
    ]

    return {
        "abi_ok": abi_ok,
        "global_ptr": global_ptr,
        "work_sha256": hashlib.sha256(work_mem).hexdigest(),
        "work_bytes": work_mem,
        "alloc_snaps": alloc_snaps,
        "trace": state["trace"],
    }


def _strip_bytes(sim: dict[str, Any]) -> dict[str, Any]:
    return {
        "abi_ok": sim["abi_ok"],
        "global_ptr": hex(sim["global_ptr"]),
        "work_sha256": sim["work_sha256"],
        "trace_len": len(sim["trace"]),
        "alloc_count": len(sim["alloc_snaps"]),
    }


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference(CODE_PATH, GAME_INFO_PATH, FUNCTIONS_CSV_PATH)
    image = pinned.image
    built = build_candidates(out_dir)
    rodata = built["rodata"]
    cand_blob = built["blobs"]["h18_0028ba60_candidate"]
    mut_flag_blob = built["blobs"]["h18_0028ba60_mutant_flag_invert"]
    mut_slot_blob = built["blobs"]["h18_0028ba60_mutant_slot_count"]

    vectors = [
        {"flag": 0, "camp_ctx_flag40": 0, "party_count": 5, "preallocated_work": False},
        {"flag": 1, "camp_ctx_flag40": 1, "party_count": 12, "preallocated_work": False},
        {"flag": 0xFFFFFFFF, "camp_ctx_flag40": 0, "party_count": 16, "preallocated_work": True},
        {"flag": 1, "camp_ctx_flag40": 0, "party_count": 0, "preallocated_work": False},
    ]

    vector_results: list[dict[str, Any]] = []
    for vec in vectors:
        orig = run_simulation(image, cand_blob, rodata, ORIG_ADDR, **vec)
        cand = run_simulation(image, cand_blob, rodata, CAND_ADDR, **vec)

        assert orig["abi_ok"], f"Origin ABI check failed for {vec}"
        assert cand["abi_ok"], f"Candidate ABI check failed for {vec}"
        assert orig["global_ptr"] == cand["global_ptr"], f"Global ptr mismatch for {vec}"
        assert orig["trace"] == cand["trace"], f"Callee trace mismatch for {vec}"
        assert orig["work_bytes"] == cand["work_bytes"], f"PartyPanelWork memory mismatch for {vec}"
        assert orig["alloc_snaps"] == cand["alloc_snaps"], f"Allocated objects mismatch for {vec}"

        vector_results.append(
            {
                "vector": vec,
                "passed": True,
                "orig": _strip_bytes(orig),
                "cand": _strip_bytes(cand),
            }
        )

    # Negative controls: both compiled mutants must diverge from orig
    vec_nc = vectors[0]
    orig_nc = run_simulation(image, cand_blob, rodata, ORIG_ADDR, **vec_nc)
    mut_flag = run_simulation(image, mut_flag_blob, rodata, CAND_ADDR, **vec_nc)
    mut_slot = run_simulation(image, mut_slot_blob, rodata, CAND_ADDR, **vec_nc)

    detects_flag_invert = mut_flag["trace"] != orig_nc["trace"]
    detects_slot_count = (
        mut_slot["trace"] != orig_nc["trace"]
        or mut_slot["work_bytes"] != orig_nc["work_bytes"]
    )
    assert detects_flag_invert, "mutant_flag_invert was not detected!"
    assert detects_slot_count, "mutant_slot_count was not detected!"

    return {
        "symbol": "PartyPanel_DrawAndCalc",
        "address": f"0x{ORIG_ADDR:08x}",
        "orig_size": ORIG_SIZE,
        "code_sha256": pinned.game_info["code_sha256"],
        "compiled_sizes": built["sizes"],
        "vector_count": len(vector_results),
        "vectors": vector_results,
        "negative_controls": {
            "mutant_flag_invert_detected": detects_flag_invert,
            "mutant_slot_count_detected": detects_slot_count,
        },
        "passed": True,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline ARMv6K differential validation for 0x0028BA60 PartyPanel_DrawAndCalc."
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help="Output JSON report path (defaults to <output-dir>/h18_0028ba60_report.json).",
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/0028ba60",
        help="Directory for compiled objects and default report output.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite existing output report file if present.",
    )
    args = parser.parse_args(argv)

    out_dir: Path = args.output_dir
    out_dir.mkdir(parents=True, exist_ok=True)
    report_path = args.output if args.output is not None else (out_dir / "h18_0028ba60_report.json")
    if report_path.exists() and not args.overwrite:
        raise FileExistsError(f"Output report already exists: {report_path} (pass --overwrite)")

    report = run_experiment(out_dir)
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(
        f"[PASS] h18_0028ba60 PartyPanel_DrawAndCalc: {report['vector_count']} vectors matched, "
        f"cand={report['compiled_sizes']['h18_0028ba60_candidate']} B, "
        f"2 mutants detected -> {report_path}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
