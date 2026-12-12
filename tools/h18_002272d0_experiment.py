#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002272D0 (AsdListBox_func_002272d0)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002272d0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002272d0-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002272D0
FUNC_END = 0x0022737C
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 172 bytes

ASD_REF_GET_ADDR = 0x002C0AC8
ASD_MEM_ALLOC_ADDR = 0x002C4B84
ASD_STRING_COPY_ADDR = 0x00262B60
ASD_LIST_ADD_ADDR = 0x002B2814
ASD_LISTBOX_RELAYOUT_ADDR = 0x00259D88
ASD_LISTBOX_ADVANCE_COUNTER_ADDR = 0x002D567C

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INPUT_ADDR = 0x04000000
INPUT_SIZE = 0x00010000
INJECT_ADDR = 0x00600000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

HEAP_ADDR = 0x20000000
HEAP_SIZE = 0x00010000
BOX_ADDR = HEAP_ADDR + 0x0000
BOX_SIZE = 0x100
ITEM_ADDR = HEAP_ADDR + 0x2000
ITEM_SIZE = 0x220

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
    "AsdRef_Get": ASD_REF_GET_ADDR,
    "AsdMem_Alloc": ASD_MEM_ALLOC_ADDR,
    "AsdString_Copy": ASD_STRING_COPY_ADDR,
    "AsdList_func_002b2814": ASD_LIST_ADD_ADDR,
    "AsdListBox_Relayout": ASD_LISTBOX_RELAYOUT_ADDR,
    "AsdListBox_AdvanceCounter": ASD_LISTBOX_ADVANCE_COUNTER_ADDR,
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    handle: int
    name_bytes: bytes | None
    initial_item_count: int
    initial_field_28: int
    initial_field_6c: int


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
    source: Path = SOURCE, symbol: str = "h18_002272d0_candidate"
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


def read_c_string(uc: unicorn.Uc, addr: int, max_len: int = 512) -> str | None:
    if addr == 0:
        return None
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

    uc.mem_map(INPUT_ADDR, INPUT_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    name_ptr = 0
    if scenario.name_bytes is not None:
        name_ptr = INPUT_ADDR + 0x100
        uc.mem_write(name_ptr, scenario.name_bytes + b"\x00")

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(HEAP_ADDR, HEAP_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)

    # Seed AsdListBox and pre-fill AsdListBoxItem with deterministic sentinel bytes.
    uc.mem_write(BOX_ADDR, b"\x5A" * BOX_SIZE)
    uc.mem_write(BOX_ADDR + 0x28, struct.pack("<I", scenario.initial_field_28))
    uc.mem_write(BOX_ADDR + 0x6C, struct.pack("<I", scenario.initial_field_6c))
    uc.mem_write(BOX_ADDR + 0x70, struct.pack("<I", scenario.initial_item_count))
    uc.mem_write(ITEM_ADDR, b"\xA5" * ITEM_SIZE)

    for addr in EXTERN_TARGETS.values():
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_asd_ref_get(uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        handle = uc_inst.reg_read(A.UC_ARM_REG_R0)
        trace.append({"callee": "AsdRef_Get", "handle": handle})
        uc_inst.reg_write(A.UC_ARM_REG_R0, BOX_ADDR)

    def on_asd_mem_alloc(uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        arg5 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
        trace.append(
            {
                "callee": "AsdMem_Alloc",
                "align": r0,
                "pool": r1,
                "flags": r2,
                "size": r3,
                "tag": arg5,
            }
        )
        uc_inst.reg_write(A.UC_ARM_REG_R0, ITEM_ADDR)

    def on_asd_string_copy(uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        dst = uc_inst.reg_read(A.UC_ARM_REG_R0)
        src = uc_inst.reg_read(A.UC_ARM_REG_R1)
        max_len = uc_inst.reg_read(A.UC_ARM_REG_R2)
        src_str = read_c_string(uc_inst, src)
        trace.append(
            {
                "callee": "AsdString_Copy",
                "dst": dst,
                "src": src_str,
                "max_len": max_len,
            }
        )
        if max_len > 0:
            if src == 0:
                uc_inst.mem_write(dst, b"\x00")
            else:
                raw = bytes(uc_inst.mem_read(src, max_len))
                nul = raw.find(b"\x00")
                if nul != -1:
                    payload = raw[: nul + 1]
                else:
                    payload = raw[: max_len - 1] + b"\x00"
                uc_inst.mem_write(dst, payload)

    def on_asd_list_add(uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        list_ptr = uc_inst.reg_read(A.UC_ARM_REG_R0)
        item_ptr = uc_inst.reg_read(A.UC_ARM_REG_R1)
        callback = uc_inst.reg_read(A.UC_ARM_REG_R2)
        trace.append(
            {
                "callee": "AsdList_func_002b2814",
                "list": list_ptr,
                "item": item_ptr,
                "callback": callback,
            }
        )

    def on_asd_listbox_relayout(uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        handle = uc_inst.reg_read(A.UC_ARM_REG_R0)
        trace.append({"callee": "AsdListBox_Relayout", "handle": handle})

    def on_asd_listbox_advance_counter(
        uc_inst: unicorn.Uc, _addr: int, _size: int, _user: Any
    ) -> None:
        counter = uc_inst.reg_read(A.UC_ARM_REG_R0)
        trace.append({"callee": "AsdListBox_AdvanceCounter", "counter": counter})
        cur = struct.unpack("<I", bytes(uc_inst.mem_read(counter + 0x1C, 4)))[0]
        uc_inst.mem_write(counter + 0x1C, struct.pack("<I", (cur + 1) & 0xFFFFFFFF))

    hooks = [
        (ASD_REF_GET_ADDR, on_asd_ref_get),
        (ASD_MEM_ALLOC_ADDR, on_asd_mem_alloc),
        (ASD_STRING_COPY_ADDR, on_asd_string_copy),
        (ASD_LIST_ADD_ADDR, on_asd_list_add),
        (ASD_LISTBOX_RELAYOUT_ADDR, on_asd_listbox_relayout),
        (ASD_LISTBOX_ADVANCE_COUNTER_ADDR, on_asd_listbox_advance_counter),
    ]
    for addr, cb in hooks:
        uc.hook_add(unicorn.UC_HOOK_CODE, cb, begin=addr, end=addr)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.handle & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, name_ptr & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=500_000, count=500)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0)
    box_bytes = bytes(uc.mem_read(BOX_ADDR, BOX_SIZE))
    item_bytes = bytes(uc.mem_read(ITEM_ADDR, ITEM_SIZE))
    return {
        "r0": r0_ret,
        "box_bytes": box_bytes,
        "item_bytes": item_bytes,
        "box_field_28": struct.unpack_from("<I", box_bytes, 0x28)[0],
        "box_field_6c": struct.unpack_from("<I", box_bytes, 0x6C)[0],
        "box_item_count": struct.unpack_from("<I", box_bytes, 0x70)[0],
        "item_id": struct.unpack_from("<I", item_bytes, 0x00)[0],
        "item_type": item_bytes[0x04],
        "trace": trace,
        "r4_r11": [uc.reg_read(reg) for reg in CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["r0"] == cand["r0"]
        and orig["box_bytes"] == cand["box_bytes"]
        and orig["item_bytes"] == cand["item_bytes"]
        and orig["trace"] == cand["trace"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="null_name",
            handle=0x12340001,
            name_bytes=None,
            initial_item_count=0,
            initial_field_28=10,
            initial_field_6c=0,
        ),
        Scenario(
            label="empty_name",
            handle=0x12340002,
            name_bytes=b"",
            initial_item_count=3,
            initial_field_28=42,
            initial_field_6c=7,
        ),
        Scenario(
            label="normal_name",
            handle=0x12340003,
            name_bytes=b"Option_BGM_Volume",
            initial_item_count=7,
            initial_field_28=99,
            initial_field_6c=55,
        ),
        Scenario(
            label="long_name_300",
            handle=0x12340004,
            name_bytes=(b"LongEntry_" * 30)[:300],
            initial_item_count=15,
            initial_field_28=0xFFFFFFFE,
            initial_field_6c=12,
        ),
    ]
    for idx in range(extra_cases):
        name_len = rng.randint(1, 280)
        name_bytes = bytes(rng.choice(b"ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_") for _ in range(name_len))
        scenarios.append(
            Scenario(
                label=f"random_{idx}",
                handle=0x22000000 + idx,
                name_bytes=name_bytes,
                initial_item_count=rng.randint(0, 1000),
                initial_field_28=rng.randint(0, 0xFFFF),
                initial_field_6c=rng.randint(0, 0xFFFF),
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
                "r0": orig["r0"],
                "item_count_after": orig["box_item_count"],
                "field_6c_after": orig["box_field_6c"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_item_size",
            "constexpr u32 kAsdListBoxItemSize = 0x220u;",
            "constexpr u32 kAsdListBoxItemSize = 0x21Cu;",
            scenarios[2],  # normal_name
        ),
        (
            "wrong_item_type",
            "item->type = 0u;",
            "item->type = 1u;",
            scenarios[2],  # normal_name
        ),
        (
            "wrong_name_max_len",
            "constexpr u32 kAsdListBoxNameMax = 0x100u;",
            "constexpr u32 kAsdListBoxNameMax = 0x80u;",
            scenarios[3],  # long_name_300
        ),
        (
            "wrong_callback_addr",
            "constexpr u32 kAsdListCallbackAddr = 0x002E117Cu;",
            "constexpr u32 kAsdListCallbackAddr = 0x002E1180u;",
            scenarios[2],  # normal_name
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
            "reason": "16 BL callers in ui_func_003d8d60/003d8eb4/003d918c; direct contract, 0x220-byte row parity, and callee traces are verified directly.",
        },
        "limitations": [
            "All 6 extern callees (AsdRef_Get, AsdMem_Alloc, AsdString_Copy, AsdList_func_002b2814, AsdListBox_Relayout, AsdListBox_AdvanceCounter) are stubbed at their code.bin VAs with deterministic return/state effects and argument/order tracing.",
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
