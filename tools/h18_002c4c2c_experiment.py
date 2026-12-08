#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c4c2c (message_func_002c4c2c)."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_002c4c2c_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c4c2c-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002C4C2C
FUNC_END = 0x002C4E28
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 508 bytes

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
MSG_SIZE = 0xA3C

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
ADDR_ASDMEM_ZERO = 0x002C4B30
ADDR_ASDTEXT_RESET_GLOBALS = 0x002BC2C4
ADDR_ASDSCRIPTTEXT_CREATE = 0x002BDA1C
ADDR_ASDSCRIPTTEXT_SET_COLOR = 0x002BDA10
ADDR_ASDSCRIPTTEXT_SET_PLACEMENT = 0x001182C0
ADDR_ASDSCRIPTTEXT_SET_CHANNELS = 0x002BDA00
ADDR_ASDTASK_CREATE_CALC = 0x002C5978
ADDR_ASDTASK_CREATE_DRAW = 0x002C4C00
ADDR_UISPRITEGROUP_INIT = 0x002C3344
ADDR_UISPRITEGROUP_BIND_TABLE = 0x002C32F8

CALLEE_ADDRS = sorted(
    [
        ADDR_ASDMEM_ALLOC,
        ADDR_ASDMEM_ZERO,
        ADDR_ASDTEXT_RESET_GLOBALS,
        ADDR_ASDSCRIPTTEXT_CREATE,
        ADDR_ASDSCRIPTTEXT_SET_COLOR,
        ADDR_ASDSCRIPTTEXT_SET_PLACEMENT,
        ADDR_ASDSCRIPTTEXT_SET_CHANNELS,
        ADDR_ASDTASK_CREATE_CALC,
        ADDR_ASDTASK_CREATE_DRAW,
        ADDR_UISPRITEGROUP_INIT,
        ADDR_UISPRITEGROUP_BIND_TABLE,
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
            obj, "h18_002c4c2c_candidate", INJECT_ADDR, RODATA_ADDR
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

    msg_addr = case["msg_addr"]
    fill_byte = case["fill_byte"]
    text_handle = case["text_handle"]
    ui_task_handle = case["ui_task_handle"]
    draw_handles = iter(case["draw_handles"])

    uc.mem_write(msg_addr, bytes([fill_byte]) * MSG_SIZE)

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
            uc_inst.reg_write(A.UC_ARM_REG_R0, msg_addr)
        elif address == ADDR_ASDMEM_ZERO:
            call_log.append({"addr": address, "args": [r0, r1]})
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif address == ADDR_ASDTEXT_RESET_GLOBALS:
            call_log.append({"addr": address, "args": []})
        elif address == ADDR_ASDSCRIPTTEXT_CREATE:
            call_log.append({"addr": address, "args": [r0]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, text_handle)
        elif address == ADDR_ASDSCRIPTTEXT_SET_COLOR:
            call_log.append({"addr": address, "args": [r0, r1]})
        elif address == ADDR_ASDSCRIPTTEXT_SET_PLACEMENT:
            s0_bits = uc_inst.reg_read(A.UC_ARM_REG_S0)
            call_log.append({"addr": address, "args": [r0, r1, r2, s0_bits]})
        elif address == ADDR_ASDSCRIPTTEXT_SET_CHANNELS:
            s0_bits = uc_inst.reg_read(A.UC_ARM_REG_S0)
            call_log.append({"addr": address, "args": [r0, r1, r2, s0_bits]})
        elif address == ADDR_ASDTASK_CREATE_CALC:
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp_cur, 12)))
            name = read_cstr(uc_inst, r0)
            call_log.append({"addr": address, "name": name, "args": [r1, r2, r3, s0, s1, s2]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, ui_task_handle)
        elif address == ADDR_ASDTASK_CREATE_DRAW:
            s0, s1, s2, s3 = struct.unpack("<IIII", bytes(uc_inst.mem_read(sp_cur, 16)))
            name = read_cstr(uc_inst, r0)
            call_log.append({"addr": address, "name": name, "args": [r1, r2, r3, s0, s1, s2, s3]})
            uc_inst.reg_write(A.UC_ARM_REG_R0, next(draw_handles))
        elif address == ADDR_UISPRITEGROUP_INIT:
            call_log.append({"addr": address, "args": [r0]})
        elif address == ADDR_UISPRITEGROUP_BIND_TABLE:
            stack_args = list(struct.unpack("<7I", bytes(uc_inst.mem_read(sp_cur, 28))))
            call_log.append({"addr": address, "args": [r0, r1, r2, r3] + stack_args})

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

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=20000)

    ret = uc.reg_read(A.UC_ARM_REG_R0)
    sp_end = uc.reg_read(A.UC_ARM_REG_SP)
    gpr_ok = all(
        uc.reg_read(reg) == val for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS)
    )
    vfp_ok = all(
        uc.reg_read(reg) == val for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS)
    )
    abi_ok = gpr_ok and vfp_ok and (sp_end == SP_INIT)

    msg_bytes = bytes(uc.mem_read(msg_addr, MSG_SIZE))
    return {
        "ret": ret,
        "msg_sha256": hashlib.sha256(msg_bytes).hexdigest(),
        "msg_bytes_hex": msg_bytes.hex(),
        "calls": call_log,
        "abi_ok": abi_ok,
    }


def build_cases() -> list[dict[str, Any]]:
    return [
        {
            "name": "default_a5_fill",
            "msg_addr": DATA_ADDR + 0x0000,
            "fill_byte": 0xA5,
            "text_handle": 0x21001000,
            "ui_task_handle": 0x22002000,
            "draw_handles": [0x23003000, 0x23004000],
        },
        {
            "name": "alt_addr_ff_fill",
            "msg_addr": DATA_ADDR + 0x2000,
            "fill_byte": 0xFF,
            "text_handle": 0xCAFEBABE,
            "ui_task_handle": 0xDEADBEEF,
            "draw_handles": [0x11111111, 0x22222222],
        },
        {
            "name": "zero_fill_control",
            "msg_addr": DATA_ADDR + 0x4000,
            "fill_byte": 0x00,
            "text_handle": 0x00000001,
            "ui_task_handle": 0x00000002,
            "draw_handles": [0x00000003, 0x00000004],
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
            orig["ret"] == cand["ret"]
            and orig["msg_bytes_hex"] == cand["msg_bytes_hex"]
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
                "orig_msg_sha256": orig["msg_sha256"],
                "cand_msg_sha256": cand["msg_sha256"],
                "callee_names": [c["name"] for c in cand["calls"] if "name" in c],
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
        "mutant_skip_zero_detected": False,
        "mutant_wrong_field_a38_detected": False,
        "mutant_wrong_right_prio_detected": False,
    }
    mutant_defs = [
        ("MUTANT_SKIP_ZERO", "mutant_skip_zero_detected"),
        ("MUTANT_WRONG_FIELD_A38", "mutant_wrong_field_a38_detected"),
        ("MUTANT_WRONG_RIGHT_PRIO", "mutant_wrong_right_prio_detected"),
    ]
    for define, key in mutant_defs:
        m_code, m_rodata, _ = compile_candidate([define])
        m_res = run_differential(image, m_code, m_rodata, cases)
        mutants[key] = any(not r["pass"] for r in m_res)

    report = {
        "target_address": "0x002c4c2c",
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
