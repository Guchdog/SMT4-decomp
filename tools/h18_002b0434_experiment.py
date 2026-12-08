#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002B0434 (AsdFile_func_002b0434)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002b0434_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002b0434-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002B0434
FUNC_END = 0x002B0614
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 480 bytes

ASD_FILE_GLOBAL_ADDR = 0x00465000
ASD_FILE_HEAD_ADDR = ASD_FILE_GLOBAL_ADDR + 0x0C
ASD_FILE_MUTEX_ADDR = ASD_FILE_GLOBAL_ADDR + 0x10
REQUEST_SIZE = 0x144
REQUEST_NEXT_OFF = 0x13C
REQUEST_PREV_OFF = 0x140
REQUEST_PATH_OFF = 0x02C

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
PATH_BUF_ADDR = DATA_ADDR + 0x00001000
EXISTING_LIST_ADDR = DATA_ADDR + 0x00010000
HEAP_ADDR = DATA_ADDR + 0x00020000

WAIT_PROCESS_WIDE_KEY = 0x002C42FC
RELEASE_MUTEX = 0x002C5450
ABORT_ON_FAILURE = 0x002C5468
ASD_MEM_ALLOC = 0x002C4B84
ASD_MEM_ZERO = 0x002C4B30
ASD_STRING_LENGTH = 0x002C3290
ASD_STRING_STRCPY = 0x002BF86C
UI_TEXT_FORMAT_THUMB = 0x002BE7FC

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
    WAIT_PROCESS_WIDE_KEY: "AsdKernel_WaitProcessWideKey",
    RELEASE_MUTEX: "AsdKernel_ReleaseMutex",
    ABORT_ON_FAILURE: "AsdKernel_AbortOnFailure",
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    ASD_MEM_ZERO: "AsdMem_Zero",
    ASD_STRING_LENGTH: "AsdString_Length",
    ASD_STRING_STRCPY: "AsdString_Strcpy",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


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
    source: Path = SOURCE, symbol: str = "h18_002b0434_candidate"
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


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 0x200) -> bytes:
    out = bytearray()
    for i in range(max_len):
        b = uc_inst.mem_read(addr + i, 1)[0]
        if b == 0:
            break
        out.append(b)
    return bytes(out)


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    path_str: str | None,
    mode: int,
    existing_list_len: int,
    mutex_handle: int = 0xCAFEBABE,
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

    # Set up g_AsdFile.head and g_AsdFile.mutex
    existing_addrs: list[int] = []
    for idx in range(existing_list_len):
        node_addr = EXISTING_LIST_ADDR + idx * ((REQUEST_SIZE + 0x1F) & ~0x1F)
        existing_addrs.append(node_addr)
        uc.mem_write(node_addr, b"\x00" * REQUEST_SIZE)
    for idx, node_addr in enumerate(existing_addrs):
        prev_addr = existing_addrs[idx - 1] if idx > 0 else 0
        next_addr = existing_addrs[idx + 1] if idx + 1 < len(existing_addrs) else 0
        uc.mem_write(node_addr + REQUEST_NEXT_OFF, struct.pack("<I", next_addr))
        uc.mem_write(node_addr + REQUEST_PREV_OFF, struct.pack("<I", prev_addr))

    head_init = existing_addrs[0] if existing_addrs else 0
    uc.mem_write(ASD_FILE_HEAD_ADDR, struct.pack("<II", head_init, mutex_handle))

    if path_str is not None:
        uc.mem_write(PATH_BUF_ADDR, path_str.encode("ascii") + b"\x00")
        path_arg = PATH_BUF_ADDR
    else:
        path_arg = 0

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(UI_TEXT_FORMAT_THUMB, BX_LR_THUMB)

    heap_cursor = HEAP_ADDR
    allocs: list[tuple[int, int]] = []
    trace: list[dict[str, Any]] = []
    thumb_cpsr_ok = True

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal heap_cursor
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP)
        s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
        s1 = struct.unpack("<I", bytes(uc_inst.mem_read(sp + 4, 4)))[0]

        event: dict[str, Any] = {"name": name}
        if name == "AsdKernel_WaitProcessWideKey":
            key_val = struct.unpack("<I", bytes(uc_inst.mem_read(r1, 4)))[0]
            event["args"] = [key_val, r2, r3, s0, s1]
            if r0 != 0:
                uc_inst.mem_write(r0, struct.pack("<I", 0x11110001))
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "AsdKernel_ReleaseMutex":
            event["args"] = [r1, r2]
            if r0 != 0:
                uc_inst.mem_write(r0, struct.pack("<I", 0x11110002))
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif name == "AsdKernel_AbortOnFailure":
            event["args"] = [r0]
        elif name == "AsdMem_Alloc":
            event["args"] = [r0, r1, r2, r3, s0]
            ptr = heap_cursor
            total = r3 * s0
            alloc_bytes = max(4, (total + 15) & ~15)
            heap_cursor += alloc_bytes
            uc_inst.mem_write(ptr, b"\xA5" * total)
            allocs.append((ptr, total))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdMem_Zero":
            event["args"] = [r0, r1]
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif name == "AsdString_Length":
            if r0 == 0:
                event["args"] = [None]
                uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
            else:
                s = read_cstr(uc_inst, r0)
                event["args"] = [s.decode("ascii", errors="replace")]
                uc_inst.reg_write(A.UC_ARM_REG_R0, len(s))
        elif name == "AsdString_Strcpy":
            src = read_cstr(uc_inst, r1) if r1 != 0 else b""
            event["args"] = [r0, src.decode("ascii", errors="replace")]
            uc_inst.mem_write(r0, src + b"\x00")

        trace.append(event)

    def on_ui_text_format(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal thumb_cpsr_ok
        if address != UI_TEXT_FORMAT_THUMB:
            return
        cpsr = uc_inst.reg_read(A.UC_ARM_REG_CPSR)
        if (cpsr & 0x20) == 0:
            thumb_cpsr_ok = False
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        fmt = read_cstr(uc_inst, r1).decode("ascii", errors="replace")
        arg_str = "(null)" if r2 == 0 else read_cstr(uc_inst, r2).decode("ascii", errors="replace")
        formatted = fmt.replace("%s", arg_str).encode("ascii") + b"\x00"
        uc_inst.mem_write(r0, formatted)
        trace.append({"name": "UiText_Format", "args": [r0, fmt, None if r2 == 0 else arg_str]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_ui_text_format,
        begin=UI_TEXT_FORMAT_THUMB,
        end=UI_TEXT_FORMAT_THUMB,
    )

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, path_arg)
    uc.reg_write(A.UC_ARM_REG_R1, mode & 0xFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r0_end = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    head_after = struct.unpack("<I", bytes(uc.mem_read(ASD_FILE_HEAD_ADDR, 4)))[0]
    existing_after = [bytes(uc.mem_read(addr, REQUEST_SIZE)) for addr in existing_addrs]
    alloc_bytes = bytes(uc.mem_read(allocs[0][0], allocs[0][1])) if allocs else b""
    req_path = (
        alloc_bytes[REQUEST_PATH_OFF : REQUEST_PATH_OFF + 0x100]
        .split(b"\x00", 1)[0]
        .decode("ascii", errors="replace")
        if alloc_bytes
        else ""
    )

    return {
        "r0": r0_end,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "thumb_cpsr_ok": thumb_cpsr_ok,
        "trace": trace,
        "head_after": head_after,
        "existing_after": existing_after,
        "alloc_bytes": alloc_bytes,
        "alloc_sha256": hashlib.sha256(alloc_bytes).hexdigest(),
        "req_path": req_path,
        "req_mode": alloc_bytes[0x20] if alloc_bytes else None,
        "req_size_field": struct.unpack_from("<I", alloc_bytes, 0x28)[0] if alloc_bytes else None,
        "req_pending": struct.unpack_from("<i", alloc_bytes, 0x04)[0] if alloc_bytes else None,
        "req_completed": struct.unpack_from("<i", alloc_bytes, 0x08)[0] if alloc_bytes else None,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["thumb_cpsr_ok"] == b["thumb_cpsr_ok"]
        and a["trace"] == b["trace"]
        and a["head_after"] == b["head_after"]
        and a["existing_after"] == b["existing_after"]
        and a["alloc_bytes"] == b["alloc_bytes"]
    )


def build_test_scenarios(
    rng: random.Random, extra_cases: int
) -> list[tuple[str, str | None, int, int]]:
    scenarios: list[tuple[str, str | None, int, int]] = [
        ("null_path_mode0", None, 0, 0),
        ("relative_path_mode1", "data/test.bin", 1, 0),
        ("scheme_rom_mode2", "rom:/ui/title.bin", 2, 0),
        ("scheme_at_index7_boundary", "1234567:file.bin", 3, 0),
        ("colon_at_index8_outside_scan", "12345678:file.bin", 4, 0),
        ("append_to_existing_list", "snd/bgm.bcstm", 0xFF, 2),
    ]
    sample_paths: list[str | None] = [
        None,
        "ui/config.bin",
        "rom:/sound/se.bcsar",
        "sd:/save/slot0.dat",
        "a:b",
        "abcdefgh:outside.bin",
        "long/nested/directory/resource.bin",
    ]
    for idx in range(extra_cases):
        p = rng.choice(sample_paths)
        m = rng.randint(0, 255)
        n = rng.randint(0, 3)
        scenarios.append((f"random_{idx}", p, m, n))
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

    for i, (label, path_str, mode, existing_len) in enumerate(scenarios):
        orig = execute_case(image, None, b"", path_str, mode, existing_len)
        cand = execute_case(image, cand_code, cand_rodata, path_str, mode, existing_len)

        abi_ok = (
            orig["r0"] == HEAP_ADDR
            and cand["r0"] == HEAP_ADDR
            and orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
            and orig["thumb_cpsr_ok"]
            and cand["thumb_cpsr_ok"]
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": label,
                "path": path_str,
                "mode": mode,
                "existing_list_len": existing_len,
                "r0_parity": orig["r0"] == cand["r0"] == HEAP_ADDR,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "req_path": cand["req_path"],
                "req_mode": cand["req_mode"],
                "req_size_field": cand["req_size_field"],
                "alloc_sha256": cand["alloc_sha256"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        ("wrong_return_null", "return request;", "return nullptr;"),
        ("wrong_request_size", "request->request_size = 0x80u;", "request->request_size = 0x40u;"),
        ("wrong_pending_flag", "request->pending = 1;", "request->pending = 0;"),
        ("wrong_scheme_scan_limit", "length = 8;", "length = 4;"),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        _, ctrl_path, ctrl_mode, ctrl_existing = scenarios[3]  # scheme_at_index7_boundary
        orig_ref = execute_case(image, None, b"", ctrl_path, ctrl_mode, ctrl_existing)
        for name, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_path, ctrl_mode, ctrl_existing)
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
            "reason": "Callers at 0x00155BC8, 0x0029A2F4, 0x0029BE00, and 0x002C5EB4 consume r0 (AsdFileRequest*); r0 return parity and struct parity are verified directly.",
        },
        "limitations": [
            "Extern callees (AsdKernel_WaitProcessWideKey, AsdKernel_ReleaseMutex, AsdKernel_AbortOnFailure, AsdMem_Alloc, AsdMem_Zero, AsdString_Length, AsdString_Strcpy) and Thumb UiText_Format (0x002BE7FC) are stubbed at their code.bin VAs with deterministic behavior.",
            "AsdString_Length stub returns 0 on nullptr and UiText_Format formats nullptr as '(null)' so null-path parity can be tested without a data abort.",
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
