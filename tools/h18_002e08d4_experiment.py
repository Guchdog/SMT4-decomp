#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential validation for tmnlMain_DrawDown (0x002e08d4)."""
from __future__ import annotations

import argparse
import csv
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import sys
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k, find_clang

SRC_PATH = ROOT / "experiments/semantic_equivalence/h18_002e08d4_candidate.cpp"
CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
LEDGER_PATH = ROOT / "config/functions.csv"

ORIG_ADDR = 0x002E08D4
ORIG_SIZE = 544

TEXT_BASE = 0x00100000
TEXT_MAP_SIZE = 0x00480000
CAND_BASE = 0x01000000
CAND_MAP_SIZE = 0x00100000
WORK_BASE = 0x20000000
WORK_MAP_SIZE = 0x00100000
STACK_BASE = 0x21000000
STACK_MAP_SIZE = 0x00010000
INITIAL_SP = STACK_BASE + 0x0000F000
END_ADDR = 0x010F0000

TERMINAL_MAIN_WORK_PTR_ADDR = 0x00432CE0
ASD_GPU_STATE_PTR_ADDR = 0x0044EA00

WORK_ADDR = WORK_BASE + 0x10000
WORK_SIZE = 0x5E8
GPU_STATE_ADDR = WORK_BASE + 0x20000
GPU_STATE_SIZE = 0x2000

GPU_STACK_OFFSETS = (0x126C, 0x124C, 0x12AC)
FLUSH_STUB_ADDRS = (
    0x010E0000,
    0x010E0010,
    0x010E0020,
)

CALLEE_ENGINE_286834 = 0x00286834
CALLEE_UI_2C5F7C = 0x002C5F7C
CALLEE_BATTLE_2C5FA4 = 0x002C5FA4
CALLEE_UI_PART_SUBMIT = 0x00281ADC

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

TARGET_SYMBOLS: dict[str, int] = {
    "g_TerminalMainWork": TERMINAL_MAIN_WORK_PTR_ADDR,
    "g_AsdGpuState": ASD_GPU_STATE_PTR_ADDR,
    "engine_func_00286834": CALLEE_ENGINE_286834,
    "ui_func_002c5f7c": CALLEE_UI_2C5F7C,
    "battle_func_002c5fa4": CALLEE_BATTLE_2C5FA4,
    "engine_func_00281adc": CALLEE_UI_PART_SUBMIT,
}


@dataclass(frozen=True)
class PinnedReference:
    image: bytes
    image_sha256: str
    orig_bytes: bytes


@dataclass(frozen=True)
class LinkedCandidate:
    segments: tuple[tuple[int, bytes], ...]
    symbols: dict[str, int]
    function_sizes: dict[str, int]


@dataclass(frozen=True)
class StackInit:
    count: int = 0
    prev_val: int = 0x10000000
    dirty: int = 0


@dataclass(frozen=True)
class ScenarioConfig:
    name: str
    field_10: int
    slots: tuple[tuple[int, int], ...] = (
        (0x101, 0),
        (0x102, 0),
        (0x103, 0),
        (0x104, 0),
    )
    ret_286834: int = 0xAAAA0001
    ret_2c5f7c: int = 0xBBBB0002
    ret_2c5fa4: int = 0xCCCC0003
    stacks: tuple[StackInit, StackInit, StackInit] = (
        StackInit(count=0, prev_val=0x11110001, dirty=0),
        StackInit(count=0, prev_val=0x11110002, dirty=0),
        StackInit(count=0, prev_val=0x11110003, dirty=0),
    )
    task_ctx: int = 0xDEADBEEF


def load_pinned_reference(
    code_path: Path = CODE_PATH,
    game_info_path: Path = GAME_INFO_PATH,
    ledger_path: Path = LEDGER_PATH,
) -> PinnedReference:
    image = code_path.read_bytes()
    game_info = json.loads(game_info_path.read_text(encoding="utf-8"))
    image_hash = hashlib.sha256(image).hexdigest()
    if image_hash != game_info["code_sha256"] or len(image) != game_info["code_bin_size"]:
        raise ValueError("code.bin does not match pinned config/game_info.json")

    with ledger_path.open(encoding="utf-8", newline="") as stream:
        rows = list(csv.DictReader(stream))
    row = next((r for r in rows if int(r["address"], 16) == ORIG_ADDR), None)
    if row is None or int(row["size"]) != ORIG_SIZE or row["name"] != "tmnlMain_DrawDown":
        raise ValueError(f"Unexpected ledger row for tmnlMain_DrawDown: {row}")

    offset = ORIG_ADDR - TEXT_BASE
    orig_bytes = image[offset : offset + ORIG_SIZE]
    return PinnedReference(image=image, image_sha256=image_hash, orig_bytes=orig_bytes)


def _find_lld() -> Path:
    clang = find_clang()
    lld = clang.parent / ("ld.lld.exe" if clang.suffix.lower() == ".exe" else "ld.lld")
    if lld.is_file():
        return lld
    raise FileNotFoundError(f"ld.lld not found next to clang++ at {lld}")


def _parse_elf32(elf_bytes: bytes) -> tuple[tuple[tuple[int, bytes], ...], dict[str, int]]:
    if len(elf_bytes) < 52 or elf_bytes[:4] != b"\x7fELF":
        raise ValueError("Invalid ELF32 image")

    e_phoff, e_shoff = struct.unpack_from("<II", elf_bytes, 28)
    e_phentsize, e_phnum, e_shentsize, e_shnum, _e_shstrndx = struct.unpack_from(
        "<HHHHH", elf_bytes, 42
    )

    segments: list[tuple[int, bytes]] = []
    for idx in range(e_phnum):
        off = e_phoff + idx * e_phentsize
        p_type, p_offset, p_vaddr, _p_paddr, p_filesz, p_memsz, _flags, _align = struct.unpack_from(
            "<IIIIIIII", elf_bytes, off
        )
        if p_type == 1 and p_memsz > 0:
            data = elf_bytes[p_offset : p_offset + p_filesz]
            if p_memsz > len(data):
                data = data + b"\x00" * (p_memsz - len(data))
            segments.append((p_vaddr, data))

    sh_headers = [
        struct.unpack_from("<IIIIIIIIII", elf_bytes, e_shoff + idx * e_shentsize)
        for idx in range(e_shnum)
    ]
    symbols: dict[str, int] = {}
    for _sh_name, sh_type, _flags, _addr, sh_offset, sh_size, sh_link, _info, _align, sh_entsize in sh_headers:
        if sh_type == 2 and sh_entsize >= 16:
            strtab_hdr = sh_headers[sh_link]
            strtab = elf_bytes[strtab_hdr[4] : strtab_hdr[4] + strtab_hdr[5]]
            for sym_off in range(sh_offset, sh_offset + sh_size, sh_entsize):
                st_name, st_value, _st_size, _st_info, _st_other, _st_shndx = struct.unpack_from(
                    "<IIIBBH", elf_bytes, sym_off
                )
                if st_name:
                    end = strtab.find(b"\x00", st_name)
                    name = strtab[st_name:end].decode("utf-8", errors="replace")
                    symbols[name] = st_value

    return tuple(segments), symbols


def build_cpp_object(src_path: Path, out_dir: Path, stem: str) -> tuple[LinkedCandidate, dict[str, int]]:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj_path = out_dir / f"{stem}.o"
    elf_path = out_dir / f"{stem}.elf"

    compile_res = compile_tu_armv6k(src_path, obj_path, ROOT)
    if compile_res.returncode != 0:
        raise RuntimeError(f"Compilation failed:\n{compile_res.stderr}")

    extracted = extract_elf_functions_detailed(obj_path)
    function_sizes = {name: len(code) for name, (code, _relocs) in extracted.items()}

    lld = _find_lld()
    link_cmd = [
        str(lld),
        "-m",
        "armelf_linux_eabi",
        f"--Ttext=0x{CAND_BASE:08X}",
        f"--image-base=0x{CAND_BASE:08X}",
        "-e",
        "h18_002e08d4_candidate",
    ]
    for sym, addr in sorted(TARGET_SYMBOLS.items()):
        link_cmd.append(f"--defsym={sym}=0x{addr:08X}")
    link_cmd.extend([str(obj_path), "-o", str(elf_path)])

    link_res = subprocess.run(link_cmd, capture_output=True, text=True)
    if link_res.returncode != 0:
        raise RuntimeError(f"Linking failed:\n{link_res.stderr}")

    segments, symbols = _parse_elf32(elf_path.read_bytes())
    return LinkedCandidate(segments=segments, symbols=symbols, function_sizes=function_sizes), function_sizes


def run_simulation(
    image: bytes,
    candidate: LinkedCandidate | None,
    entry_addr: int,
    cfg: ScenarioConfig,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.mem_map(TEXT_BASE, TEXT_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(TEXT_BASE, image)
    uc.mem_map(CAND_BASE, CAND_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(WORK_BASE, WORK_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_MAP_SIZE, unicorn.UC_PROT_ALL)

    if candidate is not None:
        for vaddr, seg_bytes in candidate.segments:
            uc.mem_write(vaddr, seg_bytes)

    uc.mem_write(TERMINAL_MAIN_WORK_PTR_ADDR, struct.pack("<I", WORK_ADDR))
    uc.mem_write(ASD_GPU_STATE_PTR_ADDR, struct.pack("<I", GPU_STATE_ADDR))

    work_buf = bytearray(WORK_SIZE)
    struct.pack_into("<I", work_buf, 0x10, cfg.field_10 & 0xFFFFFFFF)
    for idx, (handle, active) in enumerate(cfg.slots):
        slot_off = 0x564 + idx * 12
        struct.pack_into("<II", work_buf, slot_off, 0, handle & 0xFFFFFFFF)
        work_buf[slot_off + 8] = active & 0xFF
    uc.mem_write(WORK_ADDR, bytes(work_buf))

    gpu_buf = bytearray(GPU_STATE_SIZE)
    for idx, (stack_off, st, stub_addr) in enumerate(
        zip(GPU_STACK_OFFSETS, cfg.stacks, FLUSH_STUB_ADDRS)
    ):
        struct.pack_into("<I", gpu_buf, stack_off + 0x00, st.count & 0xFFFFFFFF)
        struct.pack_into("<I", gpu_buf, stack_off + 0x08 + st.count * 4, st.prev_val & 0xFFFFFFFF)
        gpu_buf[stack_off + 0x18] = st.dirty & 0xFF
        struct.pack_into("<I", gpu_buf, stack_off + 0x1C, stub_addr)
    uc.mem_write(GPU_STATE_ADDR, bytes(gpu_buf))

    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_R0, cfg.task_ctx & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, INITIAL_SP)
    uc.reg_write(A.UC_ARM_REG_LR, END_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    call_log: list[dict[str, Any]] = []
    fault: dict[str, Any] | None = None
    finished = False

    def on_code(u: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal finished
        if address == END_ADDR:
            finished = True
            u.emu_stop()
            return
        if address == CALLEE_ENGINE_286834:
            a0 = u.reg_read(A.UC_ARM_REG_R0)
            s0 = u.reg_read(A.UC_ARM_REG_S0)
            call_log.append({"callee": "engine_func_00286834", "a0": a0, "f0_bits": s0})
            u.reg_write(A.UC_ARM_REG_R0, cfg.ret_286834 & 0xFFFFFFFF)
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return
        if address == CALLEE_UI_2C5F7C:
            a0 = u.reg_read(A.UC_ARM_REG_R0)
            a1 = u.reg_read(A.UC_ARM_REG_R1)
            call_log.append({"callee": "ui_func_002c5f7c", "mode": a0, "sub_mode": a1})
            u.reg_write(A.UC_ARM_REG_R0, cfg.ret_2c5f7c & 0xFFFFFFFF)
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return
        if address == CALLEE_BATTLE_2C5FA4:
            a0 = u.reg_read(A.UC_ARM_REG_R0)
            a1 = u.reg_read(A.UC_ARM_REG_R1)
            a2 = u.reg_read(A.UC_ARM_REG_R2)
            call_log.append({"callee": "battle_func_002c5fa4", "a0": a0, "a1": a1, "a2": a2})
            u.reg_write(A.UC_ARM_REG_R0, cfg.ret_2c5fa4 & 0xFFFFFFFF)
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return
        if address == CALLEE_UI_PART_SUBMIT:
            handle = u.reg_read(A.UC_ARM_REG_R0)
            call_log.append({"callee": "engine_func_00281adc", "handle": handle})
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return
        if address in FLUSH_STUB_ADDRS:
            stack_idx = FLUSH_STUB_ADDRS.index(address)
            val = u.reg_read(A.UC_ARM_REG_R0)
            call_log.append({"callee": f"flush_stack_{stack_idx}", "val": val})
            u.reg_write(A.UC_ARM_REG_PC, u.reg_read(A.UC_ARM_REG_LR))
            return

    def on_mem_invalid(_u: unicorn.Uc, access: int, address: int, size: int, value: int, _ud: Any) -> bool:
        nonlocal fault
        fault = {
            "access": int(access),
            "address": hex(address),
            "size": size,
            "value": hex(value),
        }
        return False

    uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, on_mem_invalid)

    try:
        uc.emu_start(entry_addr, END_ADDR + 4, count=5000)
    except unicorn.UcError as exc:
        if fault is None:
            fault = {"uc_error": str(exc), "pc": hex(uc.reg_read(A.UC_ARM_REG_PC))}

    ret_r0 = uc.reg_read(A.UC_ARM_REG_R0)
    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    callee_after = [uc.reg_read(r) for r in CALLEE_REGS]
    abi_preserved = (
        finished
        and fault is None
        and sp_after == INITIAL_SP
        and callee_after == CALLEE_SENTINELS
    )

    gpu_after = bytes(uc.mem_read(GPU_STATE_ADDR, GPU_STATE_SIZE))
    stack_states = []
    for stack_off in GPU_STACK_OFFSETS:
        count = struct.unpack_from("<I", gpu_after, stack_off + 0x00)[0]
        top_val = struct.unpack_from("<I", gpu_after, stack_off + 0x08 + count * 4)[0]
        dirty = gpu_after[stack_off + 0x18]
        stack_states.append({"count": count, "top_val": top_val, "dirty": dirty})

    work_after = bytes(uc.mem_read(WORK_ADDR, WORK_SIZE))

    return {
        "ret_r0": ret_r0,
        "finished": finished,
        "fault": fault,
        "abi_preserved": abi_preserved,
        "call_log": call_log,
        "stack_states": stack_states,
        "work_sha256": hashlib.sha256(work_after).hexdigest(),
        "gpu_sha256": hashlib.sha256(gpu_after).hexdigest(),
    }


def build_scenarios() -> list[ScenarioConfig]:
    return [
        ScenarioConfig(name="field_10_zero_early_exit", field_10=0),
        ScenarioConfig(name="field_10_99_early_exit", field_10=99),
        ScenarioConfig(name="field_10_100_early_exit", field_10=100),
        ScenarioConfig(
            name="field_10_1_zero_active_slots_flush_all",
            field_10=1,
            slots=((0x101, 0), (0x102, 0), (0x103, 0), (0x104, 0)),
        ),
        ScenarioConfig(
            name="field_10_50_mixed_active_slots",
            field_10=50,
            slots=((0x201, 1), (0x202, 0), (0x203, 1), (0x204, 0)),
        ),
        ScenarioConfig(
            name="field_10_98_all_4_active_slots",
            field_10=98,
            slots=((0x301, 1), (0x302, 2), (0x303, 0xFF), (0x304, 1)),
        ),
        ScenarioConfig(
            name="field_10_42_no_flush_when_clean_and_equal",
            field_10=42,
            slots=((0x401, 0), (0x402, 1), (0x403, 0), (0x404, 0)),
            ret_286834=0x11110001,
            ret_2c5f7c=0x11110002,
            ret_2c5fa4=0x11110003,
            stacks=(
                StackInit(count=0, prev_val=0x11110001, dirty=0),
                StackInit(count=0, prev_val=0x11110002, dirty=0),
                StackInit(count=0, prev_val=0x11110003, dirty=0),
            ),
        ),
        ScenarioConfig(
            name="field_10_77_dirty_flag_forces_flush_when_equal",
            field_10=77,
            slots=((0x501, 1), (0x502, 0), (0x503, 0), (0x504, 1)),
            ret_286834=0x11110001,
            ret_2c5f7c=0x11110002,
            ret_2c5fa4=0x11110003,
            stacks=(
                StackInit(count=0, prev_val=0x11110001, dirty=1),
                StackInit(count=0, prev_val=0x11110002, dirty=1),
                StackInit(count=0, prev_val=0x11110003, dirty=1),
            ),
        ),
    ]


def run_experiment(out_dir: Path) -> dict[str, Any]:
    pinned = load_pinned_reference()
    candidate, function_sizes = build_cpp_object(SRC_PATH, out_dir, "h18_002e08d4_candidate")
    cand_addr = candidate.symbols["h18_002e08d4_candidate"]

    cases: list[dict[str, Any]] = []
    all_passed = True
    for cfg in build_scenarios():
        orig = run_simulation(pinned.image, None, ORIG_ADDR, cfg)
        cand = run_simulation(pinned.image, candidate, cand_addr, cfg)
        passed = (
            orig["abi_preserved"]
            and cand["abi_preserved"]
            and orig["ret_r0"] == cand["ret_r0"] == 0
            and orig["call_log"] == cand["call_log"]
            and orig["stack_states"] == cand["stack_states"]
            and orig["work_sha256"] == cand["work_sha256"]
            and orig["gpu_sha256"] == cand["gpu_sha256"]
        )
        if not passed:
            all_passed = False
        cases.append(
            {
                "name": cfg.name,
                "field_10": cfg.field_10,
                "passed": passed,
                "orig_abi_preserved": orig["abi_preserved"],
                "cand_abi_preserved": cand["abi_preserved"],
                "ret_match": orig["ret_r0"] == cand["ret_r0"] == 0,
                "calls_match": orig["call_log"] == cand["call_log"],
                "stacks_match": orig["stack_states"] == cand["stack_states"],
                "memory_match": (
                    orig["work_sha256"] == cand["work_sha256"]
                    and orig["gpu_sha256"] == cand["gpu_sha256"]
                ),
                "call_count": len(orig["call_log"]),
                "orig_fault": orig["fault"],
                "cand_fault": cand["fault"],
            }
        )

    # Compiled mutant negative controls
    src_text = SRC_PATH.read_text(encoding="utf-8")
    mutant_specs = [
        (
            "mutant_wrong_guard_upper_bound",
            "if (state - 1 >= 0x62u) {",
            "if (state - 1 >= 0x63u) {",
            ScenarioConfig(name="ctrl_guard_99", field_10=99),
        ),
        (
            "mutant_wrong_pop_order",
            "    PopGpuStack(g_AsdGpuState + kGpuStackOffset2);\n    PopGpuStack(g_AsdGpuState + kGpuStackOffset1);",
            "    PopGpuStack(g_AsdGpuState + kGpuStackOffset1);\n    PopGpuStack(g_AsdGpuState + kGpuStackOffset2);",
            ScenarioConfig(
                name="ctrl_pop_order",
                field_10=50,
                slots=((0x201, 1), (0x202, 0), (0x203, 0), (0x204, 0)),
            ),
        ),
        (
            "mutant_skip_active_check",
            "        if (slots[i].active != 0) {\n            engine_func_00281adc(slots[i].handle);\n        }",
            "        engine_func_00281adc(slots[i].handle);",
            ScenarioConfig(
                name="ctrl_active_check",
                field_10=50,
                slots=((0x201, 1), (0x202, 0), (0x203, 1), (0x204, 0)),
            ),
        ),
    ]

    mutant_dir = out_dir / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    negative_controls: list[dict[str, Any]] = []
    for name, needle, replacement, ctrl_cfg in mutant_specs:
        if src_text.count(needle) != 1:
            raise RuntimeError(f"Mutation anchor not unique: {name}")
        mutant_src = mutant_dir / f"{name}.cpp"
        mutant_src.write_text(src_text.replace(needle, replacement), encoding="utf-8")
        mut_cand, _ = build_cpp_object(mutant_src, mutant_dir, name)
        mut_addr = mut_cand.symbols["h18_002e08d4_candidate"]

        orig_res = run_simulation(pinned.image, None, ORIG_ADDR, ctrl_cfg)
        mut_res = run_simulation(pinned.image, mut_cand, mut_addr, ctrl_cfg)
        detected = (
            orig_res["call_log"] != mut_res["call_log"]
            or orig_res["gpu_sha256"] != mut_res["gpu_sha256"]
        )
        negative_controls.append(
            {
                "name": name,
                "detected": detected,
                "orig_call_count": len(orig_res["call_log"]),
                "mutant_call_count": len(mut_res["call_log"]),
            }
        )

    overall_passed = all_passed and all(c["detected"] for c in negative_controls)
    return {
        "target": "tmnlMain_DrawDown",
        "orig_addr": f"0x{ORIG_ADDR:08X}",
        "orig_size": ORIG_SIZE,
        "compiled_size": function_sizes["h18_002e08d4_candidate"],
        "function_sizes": function_sizes,
        "image_sha256": pinned.image_sha256,
        "cases": cases,
        "negative_controls": negative_controls,
        "passed": overall_passed,
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential validation for tmnlMain_DrawDown (0x002e08d4)."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_experiments/002e08d4",
        help="Directory for compiled object/ELF artifacts and default report.",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help="Optional explicit path for the JSON report.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite an existing --output JSON report if present.",
    )
    args = parser.parse_args(argv)

    out_dir: Path = args.output_dir
    report_path: Path = args.output if args.output is not None else out_dir / "report.json"

    if report_path.exists() and not args.overwrite and args.output is not None:
        print(f"Error: output file already exists (use --overwrite): {report_path}", file=sys.stderr)
        return 2

    report = run_experiment(out_dir)
    report_path.parent.mkdir(parents=True, exist_ok=True)
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")

    print(
        f"H18 tmnlMain_DrawDown: passed={report['passed']} "
        f"compiled_size={report['compiled_size']}B orig_size={report['orig_size']}B "
        f"cases={len(report['cases'])} controls={len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
