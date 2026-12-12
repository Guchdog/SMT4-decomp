#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x0025c550 (AsdListBox_func_0025c550)."""
from __future__ import annotations

import argparse
import hashlib
import json
import struct
import subprocess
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
from tools.build_check import compile_tu_armv6k, find_clang, get_armv6k_flags

SRC = ROOT / "experiments/semantic_equivalence/h18_0025c550_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-0025c550-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x0025C550
FUNC_END = 0x0025C7C4
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 628 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000

BOX_ADDR = DATA_ADDR + 0x0000
BOX_SIZE = 0x80
ENTRIES_ADDR = DATA_ADDR + 0x1000
STRINGS_ADDR = DATA_ADDR + 0x2000
ITEMS_ADDR = DATA_ADDR + 0x4000
ITEM_SIZE = 0x220
HANDLE_OBJ = 0x21001000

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

CALLEE_VFP_REGS = [
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
    A.UC_ARM_REG_D12,
    A.UC_ARM_REG_D13,
    A.UC_ARM_REG_D14,
    A.UC_ARM_REG_D15,
]
CALLEE_VFP_SENTINELS = [0x3FF0000000000000 + i * 0x0001000100010001 for i in range(8)]

ADDR_ASDREF_GET = 0x002C0AC8
ADDR_ASDMEM_ALLOC = 0x002C4B84
ADDR_ASDSTRING_COPY = 0x00262B60
ADDR_ASDLIST_APPEND = 0x002B2814
ADDR_ASDLISTBOX_RELAYOUT = 0x00259D88
ADDR_ASDLISTBOX_ADVANCE = 0x002D567C
ADDR_ASDLISTBOX_FIND_ITEM = 0x00254FF0

CALLEE_ADDRS = sorted(
    [
        ADDR_ASDREF_GET,
        ADDR_ASDMEM_ALLOC,
        ADDR_ASDSTRING_COPY,
        ADDR_ASDLIST_APPEND,
        ADDR_ASDLISTBOX_RELAYOUT,
        ADDR_ASDLISTBOX_ADVANCE,
        ADDR_ASDLISTBOX_FIND_ITEM,
    ]
)

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 256) -> str:
    if addr == 0:
        return "<NULL>"
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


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

    def sym_name_by_idx(sym_idx: int) -> tuple[str, int, int]:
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

    rel_text = next(
        (s for s in sections if sh_name(s[0]) == ".rel.text"),
        None,
    )
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_name_by_idx(r_sym)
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


def compile_candidate(extra_defines: list[str] | None = None) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        if not extra_defines:
            res = compile_tu_armv6k(SRC, obj, repo_root=ROOT)
        else:
            clang = find_clang()
            flags = get_armv6k_flags(ROOT, clang) + [f"-D{d}" for d in extra_defines]
            cmd = [str(clang)] + flags + ["-c", str(SRC), "-o", str(obj)]
            res = subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"compile failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(
            obj, "h18_0025c550_candidate", INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def write_entries(uc: unicorn.Uc, entries: list[dict[str, Any]]) -> None:
    str_cursor = STRINGS_ADDR
    for idx, entry in enumerate(entries):
        name_addr = 0
        if entry.get("name") is not None:
            raw_name = entry["name"].encode("ascii") + b"\x00"
            uc.mem_write(str_cursor, raw_name)
            name_addr = str_cursor
            str_cursor += (len(raw_name) + 3) & ~3

        text_addr = 0
        if entry.get("text") is not None:
            raw_text = entry["text"].encode("ascii") + b"\x00"
            uc.mem_write(str_cursor, raw_text)
            text_addr = str_cursor
            str_cursor += (len(raw_text) + 3) & ~3

        packed = struct.pack(
            "<IB3xIiIIB3xI",
            name_addr,
            entry.get("type", 0) & 0xFF,
            text_addr,
            int(entry.get("value", 0)),
            int(entry.get("param_a", 0)) & 0xFFFFFFFF,
            int(entry.get("param_b", 0)) & 0xFFFFFFFF,
            entry.get("subtype", 0) & 0xFF,
            int(entry.get("next_ptr", 0)) & 0xFFFFFFFF,
        )
        uc.mem_write(ENTRIES_ADDR + idx * 0x20, packed)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    case: dict[str, Any],
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    text_size = max(0x00400000, ((len(image) + 0xFFF) // 0x1000) * 0x1000)
    uc.mem_map(CODE_BASE, text_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_ALL)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    box_init = bytearray(b"\x00" * BOX_SIZE)
    struct.pack_into("<I", box_init, 0x28, case.get("initial_field_28", 10))
    struct.pack_into("<I", box_init, 0x6C, 0)
    struct.pack_into("<I", box_init, 0x70, case.get("initial_item_count", 0))
    uc.mem_write(BOX_ADDR, bytes(box_init))

    entries = case["entries"]
    if entries:
        write_entries(uc, entries)

    find_null_ids = set(case.get("find_null_ids", []))
    items_by_id: dict[int, int] = {}
    alloc_count = 0
    call_log: list[dict[str, Any]] = []

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_BYTES)

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user: Any) -> None:
        nonlocal alloc_count
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp_cur = uc_inst.reg_read(A.UC_ARM_REG_SP)

        if address == ADDR_ASDREF_GET:
            call_log.append({"addr": address, "args": [r0]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, BOX_ADDR)
        elif address == ADDR_ASDMEM_ALLOC:
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp_cur, 4)))[0]
            call_log.append({"addr": address, "args": [r0, r1, r2, r3, s0]})
            item_addr = ITEMS_ADDR + alloc_count * ITEM_SIZE
            alloc_count += 1
            uc_inst.mem_write(item_addr, b"\xAA" * ITEM_SIZE)
            uc_inst.reg_write(A.UC_ARM_REG_R0, item_addr)
        elif address == ADDR_ASDSTRING_COPY:
            src_str = read_cstr(uc_inst, r1)
            call_log.append({"addr": address, "args": [r0, src_str, r2]})
            encoded = src_str.encode("ascii")[: max(0, r2 - 1)] + b"\x00"
            if len(encoded) < r2:
                encoded = encoded + b"\x00" * (r2 - len(encoded))
            uc_inst.mem_write(r0, encoded[:r2])
        elif address == ADDR_ASDLIST_APPEND:
            call_log.append({"addr": address, "args": [r0, r1, r2]})
            item_id = struct.unpack("<I", bytes(uc_inst.mem_read(r1, 4)))[0]
            items_by_id[item_id] = r1
        elif address == ADDR_ASDLISTBOX_RELAYOUT:
            call_log.append({"addr": address, "args": [r0]})
        elif address == ADDR_ASDLISTBOX_ADVANCE:
            call_log.append({"addr": address, "args": [r0]})
            cur_28 = struct.unpack("<I", bytes(uc_inst.mem_read(r0 + 0x1C, 4)))[0]
            uc_inst.mem_write(r0 + 0x1C, struct.pack("<I", cur_28 + 1))
        elif address == ADDR_ASDLISTBOX_FIND_ITEM:
            call_log.append({"addr": address, "args": [r0, r1]})
            if r1 in find_null_ids:
                uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
            else:
                uc_inst.reg_write(A.UC_ARM_REG_R0, items_by_id.get(r1, 0))

    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_callee,
        begin=min(CALLEE_ADDRS),
        end=max(CALLEE_ADDRS) + 4,
    )

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    uc.reg_write(A.UC_ARM_REG_R0, HANDLE_OBJ)
    uc.reg_write(A.UC_ARM_REG_R1, ENTRIES_ADDR if entries else 0)
    uc.reg_write(A.UC_ARM_REG_R2, case["count"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    sp_end = uc.reg_read(A.UC_ARM_REG_SP)
    gpr_ok = all(
        uc.reg_read(reg) == val for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS)
    )
    vfp_ok = all(
        uc.reg_read(reg) == val for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS)
    )
    abi_ok = gpr_ok and vfp_ok and (sp_end == SP_INIT)

    box_bytes = bytes(uc.mem_read(BOX_ADDR, BOX_SIZE))
    items_bytes = bytes(uc.mem_read(ITEMS_ADDR, alloc_count * ITEM_SIZE)) if alloc_count else b""
    return {
        "box_sha256": hashlib.sha256(box_bytes).hexdigest(),
        "items_sha256": hashlib.sha256(items_bytes).hexdigest(),
        "box_hex": box_bytes.hex(),
        "items_hex": items_bytes.hex(),
        "alloc_count": alloc_count,
        "calls": call_log,
        "abi_ok": abi_ok,
    }


def build_cases() -> list[dict[str, Any]]:
    return [
        {
            "name": "count_zero",
            "count": 0,
            "entries": [],
            "initial_field_28": 10,
            "initial_item_count": 3,
        },
        {
            "name": "count_negative",
            "count": -1,
            "entries": [],
            "initial_field_28": 10,
            "initial_item_count": 3,
        },
        {
            "name": "single_entry_type1_linked",
            "count": 1,
            "initial_field_28": 100,
            "initial_item_count": 5,
            "entries": [
                {
                    "name": "RowOne",
                    "type": 1,
                    "text": "LabelOne",
                    "value": 0,
                    "param_a": 0,
                    "param_b": 0,
                    "subtype": 0,
                    "next_ptr": 0x22004000,
                }
            ],
        },
        {
            "name": "multi_entries_all_types",
            "count": 7,
            "initial_field_28": 20,
            "initial_item_count": 0,
            "find_null_ids": [6],
            "entries": [
                {"name": "T0_Plain", "type": 0, "next_ptr": 0},
                {"name": "T1_NullText", "type": 1, "text": None, "next_ptr": 0},
                {"name": "T2_BoolTrue", "type": 2, "value": 42, "next_ptr": 0},
                {"name": "T2_BoolFalse", "type": 2, "value": 0, "next_ptr": 0},
                {
                    "name": "T3_Raw",
                    "type": 3,
                    "value": 0x12345678,
                    "param_a": 0x11112222,
                    "param_b": 0x33334444,
                    "subtype": 0x07,
                    "next_ptr": 0x22005000,
                },
                {
                    "name": "T4_FloatNeg",
                    "type": 4,
                    "value": -7,
                    "param_a": 0x41200000,
                    "param_b": 0x42480000,
                    "next_ptr": 0,
                },
                {
                    "name": "T5_Default_FindNull",
                    "type": 5,
                    "value": 99,
                    "next_ptr": 0x22006000,
                },
            ],
        },
    ]


def run_differential(
    image: bytes, cand_code: bytes, cand_rodata: bytes, cases: list[dict[str, Any]]
) -> list[dict[str, Any]]:
    results = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        passed = (
            orig["box_hex"] == cand["box_hex"]
            and orig["items_hex"] == cand["items_hex"]
            and orig["alloc_count"] == cand["alloc_count"]
            and orig["calls"] == cand["calls"]
            and orig["abi_ok"]
            and cand["abi_ok"]
        )
        results.append(
            {
                "name": case["name"],
                "pass": passed,
                "abi_ok": orig["abi_ok"] and cand["abi_ok"],
                "alloc_count": cand["alloc_count"],
                "call_count": len(cand["calls"]),
                "orig_box_sha256": orig["box_sha256"],
                "cand_box_sha256": cand["box_sha256"],
                "orig_items_sha256": orig["items_sha256"],
                "cand_items_sha256": cand["items_sha256"],
                "orig": None if passed else orig,
                "cand": None if passed else cand,
            }
        )
    return results


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT,
        help="Directory to write differential.json",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Allow writing into an existing output directory",
    )
    args = parser.parse_args()

    out_dir: Path = args.output_dir
    if out_dir.exists() and not args.overwrite:
        print(f"error: output directory already exists: {out_dir}", file=sys.stderr)
        return 2
    out_dir.mkdir(parents=True, exist_ok=True)

    image = BIN.read_bytes()
    cand_code, cand_rodata, meta = compile_candidate()
    cases = build_cases()
    results = run_differential(image, cand_code, cand_rodata, cases)
    failures = [r for r in results if not r["pass"]]

    mutants = {
        "mutant_wrong_bool_norm_detected": False,
        "mutant_raw_case4_value_detected": False,
        "mutant_skip_link_detected": False,
    }
    mutant_defs = [
        ("MUTANT_WRONG_BOOL_NORM", "mutant_wrong_bool_norm_detected"),
        ("MUTANT_RAW_CASE4_VALUE", "mutant_raw_case4_value_detected"),
        ("MUTANT_SKIP_LINK", "mutant_skip_link_detected"),
    ]
    for define, key in mutant_defs:
        m_code, m_rodata, _ = compile_candidate([define])
        m_res = run_differential(image, m_code, m_rodata, cases)
        mutants[key] = any(not r["pass"] for r in m_res)

    report = {
        "target_address": "0x0025c550",
        "original_size_bytes": ORIG_SIZE,
        **meta,
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": mutants,
    }
    (out_dir / "differential.json").write_text(
        json.dumps(report, indent=2), encoding="utf-8"
    )

    if failures or not all(mutants.values()):
        print(
            json.dumps(
                {"failures": len(failures), "negative_controls": mutants}, indent=2
            ),
            file=sys.stderr,
        )
        return 1
    print(
        f"PASS: {len(results)}/{len(results)} cases matched, "
        f"size={meta['candidate_size_bytes']}+{meta['rodata_size_bytes']} B (orig {ORIG_SIZE} B), "
        f"mutants={sum(mutants.values())}/{len(mutants)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
