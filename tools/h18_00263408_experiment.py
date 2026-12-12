#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00263408 (AsdListBox_func_00263408)."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_00263408_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00263408-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00263408
FUNC_END = 0x00263534
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 300 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00010000
NAME_BUF_ADDR = DATA_ADDR + 0x8000
WIDGET_SIZE = 0x18C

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

ADDR_ASDMEM_ALLOC = 0x002C4B84
ADDR_ASDTASK_CREATE_CALC = 0x002C5978
ADDR_ASDUI_IS_REGISTERED = 0x002BF41C
ADDR_ASDPROC_ATTACH = 0x002C4460
ADDR_ASDLAYOUT_SETUP = 0x00296F18
ADDR_ASDLAYOUT_SETUP_SLOTS = 0x00296EF8

CALLEE_ADDRS = sorted(
    [
        ADDR_ASDMEM_ALLOC,
        ADDR_ASDTASK_CREATE_CALC,
        ADDR_ASDUI_IS_REGISTERED,
        ADDR_ASDPROC_ATTACH,
        ADDR_ASDLAYOUT_SETUP,
        ADDR_ASDLAYOUT_SETUP_SLOTS,
    ]
)

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> str:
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
            obj, "h18_00263408_candidate", INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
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

    alloc_ret = case["alloc_ret"]
    fill_byte = case["fill_byte"]
    if alloc_ret != 0:
        uc.mem_write(alloc_ret, bytes([fill_byte]) * WIDGET_SIZE)
        if "pre_field_38" in case:
            uc.mem_write(alloc_ret + 0x38, struct.pack("<I", case["pre_field_38"]))

    name_bytes = case["arg_name"].encode("ascii") + b"\x00"
    uc.mem_write(NAME_BUF_ADDR, name_bytes)

    call_log: list[dict[str, Any]] = []
    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_BYTES)

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp_cur = uc_inst.reg_read(A.UC_ARM_REG_SP)

        if address == ADDR_ASDMEM_ALLOC:
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp_cur, 4)))[0]
            call_log.append({"addr": address, "args": [r0, r1, r2, r3, s0]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, alloc_ret)
        elif address == ADDR_ASDTASK_CREATE_CALC:
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp_cur, 12)))
            call_log.append(
                {
                    "addr": address,
                    "kind": read_cstr(uc_inst, r0),
                    "name": read_cstr(uc_inst, r1),
                    "args": [r2, r3, s0, s1, s2],
                }
            )
            uc_inst.reg_write(A.UC_ARM_REG_R0, case["task_ret"])
        elif address == ADDR_ASDUI_IS_REGISTERED:
            call_log.append({"addr": address, "args": [r0]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, case["is_registered"])
        elif address == ADDR_ASDPROC_ATTACH:
            call_log.append({"addr": address, "args": [r0, r1]})
        elif address == ADDR_ASDLAYOUT_SETUP:
            call_log.append({"addr": address, "args": [r0, r1, r2]})
        elif address == ADDR_ASDLAYOUT_SETUP_SLOTS:
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp_cur, 4)))[0]
            call_log.append({"addr": address, "args": [r0, r1, r2, r3, s0]})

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

    uc.reg_write(A.UC_ARM_REG_R0, case["arg_a"])
    uc.reg_write(A.UC_ARM_REG_R1, NAME_BUF_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, case["arg_x"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, case["arg_y"] & 0xFFFFFFFF)
    uc.mem_write(SP_INIT, struct.pack("<I", case["arg_flags"] & 0xFFFFFFFF))

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    fault: str | None = None
    try:
        uc.emu_start(entry, RETURN_ADDR, count=20000)
    except unicorn.UcError as exc:
        fault = str(exc)

    ret = uc.reg_read(A.UC_ARM_REG_R0)
    sp_end = uc.reg_read(A.UC_ARM_REG_SP)
    gpr_ok = all(
        uc.reg_read(reg) == val for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS)
    )
    vfp_ok = all(
        uc.reg_read(reg) == val for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS)
    )
    abi_ok = gpr_ok and vfp_ok and (sp_end == SP_INIT)

    if alloc_ret != 0:
        widget_bytes = bytes(uc.mem_read(alloc_ret, WIDGET_SIZE))
    else:
        widget_bytes = b""

    return {
        "fault": fault,
        "ret": ret,
        "widget_sha256": hashlib.sha256(widget_bytes).hexdigest(),
        "widget_bytes_hex": widget_bytes.hex(),
        "calls": call_log,
        "abi_ok": abi_ok,
    }


def build_cases() -> list[dict[str, Any]]:
    return [
        {
            "name": "registered_positive_dims",
            "arg_a": 0x20001000,
            "arg_name": "TestListBox",
            "arg_x": 320,
            "arg_y": 240,
            "arg_flags": 0x123456AB,
            "is_registered": 1,
            "alloc_ret": DATA_ADDR + 0x1000,
            "task_ret": 0x22001000,
            "fill_byte": 0xA5,
        },
        {
            "name": "unregistered_negative_dims",
            "arg_a": 0x20002000,
            "arg_name": "ShopMenu",
            "arg_x": -16,
            "arg_y": -32,
            "arg_flags": 0x00000001,
            "is_registered": 0,
            "alloc_ret": DATA_ADDR + 0x2000,
            "task_ret": 0x22002000,
            "fill_byte": 0xFF,
        },
        {
            "name": "null_alloc_early_return",
            "arg_a": 0x20003000,
            "arg_name": "NullCase",
            "arg_x": 100,
            "arg_y": 50,
            "arg_flags": 0x000000FF,
            "is_registered": 1,
            "alloc_ret": 0,
            "task_ret": 0x22003000,
            "fill_byte": 0x00,
        },
        {
            "name": "zero_dims_bitmask_preserve",
            "arg_a": 0x00000000,
            "arg_name": "",
            "arg_x": 0,
            "arg_y": 0,
            "arg_flags": 0x80000000,
            "is_registered": 1,
            "alloc_ret": DATA_ADDR + 0x3000,
            "task_ret": 0xCAFEBABE,
            "fill_byte": 0x00,
            "pre_field_38": 0x12340000,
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
            orig["fault"] is None
            and cand["fault"] is None
            and orig["ret"] == cand["ret"]
            and orig["widget_bytes_hex"] == cand["widget_bytes_hex"]
            and orig["calls"] == cand["calls"]
            and orig["abi_ok"]
            and cand["abi_ok"]
        )
        results.append(
            {
                "name": case["name"],
                "pass": passed,
                "abi_ok": orig["abi_ok"] and cand["abi_ok"],
                "orig_ret": f"0x{orig['ret']:08x}",
                "cand_ret": f"0x{cand['ret']:08x}",
                "orig_widget_sha256": orig["widget_sha256"],
                "cand_widget_sha256": cand["widget_sha256"],
                "callee_addrs": [f"0x{c['addr']:08x}" for c in cand["calls"]],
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
        "mutant_skip_null_check_detected": False,
        "mutant_skip_attach_detected": False,
        "mutant_wrong_field_38_detected": False,
    }
    mutant_defs = [
        ("MUTANT_SKIP_NULL_CHECK", "mutant_skip_null_check_detected"),
        ("MUTANT_SKIP_ATTACH", "mutant_skip_attach_detected"),
        ("MUTANT_WRONG_FIELD_38", "mutant_wrong_field_38_detected"),
    ]
    for define, key in mutant_defs:
        m_code, m_rodata, _ = compile_candidate([define])
        m_res = run_differential(image, m_code, m_rodata, cases)
        mutants[key] = any(not r["pass"] for r in m_res)

    report = {
        "target_address": "0x00263408",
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
