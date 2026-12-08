#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002AE6C8 (AsdLoadFile_func_002ae6c8)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002ae6c8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002ae6c8-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002AE6C8
FUNC_END = 0x002AE818
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 336 bytes

ASD_LOAD_FILE_RAW_PATH_ADDR = 0x00465040
ASD_LOAD_FILE_CALLBACK = 0x00155B30
CONTEXT_SIZE = 0x18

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
OUT_STATUS_ADDR = DATA_ADDR + 0x00002000
HEAP_ADDR = DATA_ADDR + 0x00020000
REQUEST_PTR = DATA_ADDR + 0x00030000

ASD_MEM_ZERO = 0x002C4B30
ASD_FILE_HAS_SCHEME = 0x002B0614
UI_TEXT_FORMAT_THUMB = 0x002BE7FC
ASD_MEM_ALLOC = 0x002C4B84
ASD_FILE_CREATE_REQ_CB = 0x00155BBC
ASD_FILE_SET_READ_MODE = 0x002B0418
ASD_FILE_SET_REQUEST_SIZE = 0x0014E744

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
    ASD_MEM_ZERO: "AsdMem_Zero",
    ASD_FILE_HAS_SCHEME: "AsdFile_HasScheme",
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    ASD_FILE_CREATE_REQ_CB: "AsdFile_CreateRequestWithCallback",
    ASD_FILE_SET_READ_MODE: "AsdFile_SetReadMode",
    ASD_FILE_SET_REQUEST_SIZE: "AsdFile_SetRequestSize",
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
    source: Path = SOURCE, symbol: str = "h18_002ae6c8_candidate"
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
    name_str: str | None,
    has_out_status: bool,
    flags: int,
    owner: int,
    scale: float,
    size: int,
    raw_path_flag: int,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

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

    uc.mem_write(ASD_LOAD_FILE_RAW_PATH_ADDR, struct.pack("<B", raw_path_flag & 0xFF))

    if name_str is not None:
        uc.mem_write(PATH_BUF_ADDR, name_str.encode("ascii") + b"\x00")
        name_arg = PATH_BUF_ADDR
    else:
        name_arg = 0

    if has_out_status:
        uc.mem_write(OUT_STATUS_ADDR, struct.pack("<I", 0xDEADBEEF))
        out_status_arg = OUT_STATUS_ADDR
    else:
        out_status_arg = 0

    # Soft-float AAPCS stack arguments: [sp+0] = f32 scale, [sp+4] = u32 size
    uc.mem_write(SP_INIT, struct.pack("<fI", scale, size & 0xFFFFFFFF))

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

        event: dict[str, Any] = {"name": name}
        if name == "AsdMem_Zero":
            event["args"] = [r1]
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif name == "AsdFile_HasScheme":
            if r0 == 0:
                event["args"] = [None]
                has_scheme = 0
            else:
                s = read_cstr(uc_inst, r0).decode("ascii", errors="replace")
                event["args"] = [s]
                has_scheme = 1 if ":" in s[:8] else 0
            uc_inst.reg_write(A.UC_ARM_REG_R0, has_scheme)
        elif name == "AsdMem_Alloc":
            event["args"] = [r0, r1, r2, r3, s0]
            ptr = heap_cursor
            total = r3 * s0 if s0 > 0 else r3
            alloc_bytes = max(4, (total + 15) & ~15)
            heap_cursor += alloc_bytes
            uc_inst.mem_write(ptr, b"\xA5" * total)
            allocs.append((ptr, total))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdFile_CreateRequestWithCallback":
            req_path = read_cstr(uc_inst, r0).decode("ascii", errors="replace") if r0 != 0 else None
            event["args"] = [req_path, r1, r2, r3]
            uc_inst.reg_write(A.UC_ARM_REG_R0, REQUEST_PTR)
        elif name == "AsdFile_SetReadMode":
            event["args"] = [r0, r1]
        elif name == "AsdFile_SetRequestSize":
            event["args"] = [r0, r1]
            ret_val = ((r0 ^ r1) & 0xFFFF) | 0x00010000
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret_val)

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
        fmt = "(null)" if r1 == 0 else read_cstr(uc_inst, r1).decode("ascii", errors="replace")
        if "%s" in fmt:
            arg_str = "(null)" if r2 == 0 else read_cstr(uc_inst, r2).decode("ascii", errors="replace")
            formatted = fmt.replace("%s", arg_str).encode("ascii") + b"\x00"
            trace.append({"name": "UiText_Format", "args": [fmt, arg_str]})
        else:
            formatted = fmt.encode("ascii") + b"\x00"
            trace.append({"name": "UiText_Format", "args": [fmt, None]})
        uc_inst.mem_write(r0, formatted)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_ui_text_format,
        begin=UI_TEXT_FORMAT_THUMB,
        end=UI_TEXT_FORMAT_THUMB,
    )

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, name_arg)
    uc.reg_write(A.UC_ARM_REG_R1, out_status_arg)
    uc.reg_write(A.UC_ARM_REG_R2, flags & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R3, owner & 0xFFFFFFFF)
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

    out_status_after = (
        struct.unpack("<I", bytes(uc.mem_read(OUT_STATUS_ADDR, 4)))[0]
        if has_out_status
        else None
    )
    alloc_bytes = bytes(uc.mem_read(allocs[0][0], allocs[0][1])) if allocs else b""
    ctx_scale_bits = struct.unpack_from("<I", alloc_bytes, 0x08)[0] if len(alloc_bytes) >= 0x18 else None

    return {
        "r0": r0_end,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "thumb_cpsr_ok": thumb_cpsr_ok,
        "trace": trace,
        "out_status_after": out_status_after,
        "alloc_bytes": alloc_bytes,
        "alloc_sha256": hashlib.sha256(alloc_bytes).hexdigest(),
        "ctx_scale_bits": ctx_scale_bits,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["thumb_cpsr_ok"] == b["thumb_cpsr_ok"]
        and a["trace"] == b["trace"]
        and a["out_status_after"] == b["out_status_after"]
        and a["alloc_bytes"] == b["alloc_bytes"]
    )


def build_test_scenarios(
    rng: random.Random, extra_cases: int
) -> list[tuple[str, str | None, bool, int, int, float, int, int]]:
    scenarios: list[tuple[str, str | None, bool, int, int, float, int, int]] = [
        ("relative_flags0_with_status", "ui/title.bin", True, 0, 0x30001000, 1.5, 0x400, 0),
        ("relative_flags1_null_status", "bgm/title.bcstm", False, 1, 0x30002000, 0.25, 0x1000, 0),
        ("scheme_flags2_with_status", "rom:/ui/cfg.bin", True, 2, 0x30003000, -2.5, 0x800, 0),
        ("raw_path_override_flags3", "plain/file.bin", True, 3, 0x30004000, 0.0, 0x2000, 1),
        ("flags_upper_bits_ignored", "sd:/save.dat", True, 0x80000004, 0, 123.75, 0x80, 0),
        ("negative_zero_scale", "data/negzero.bin", True, 1, 0x11223344, -0.0, 0x1234, 0),
    ]
    sample_names: list[str | None] = [
        "ui/config.bin",
        "rom:/sound/se.bcsar",
        "sd:/save/slot0.dat",
        "a:b",
        "long/nested/directory/resource.bin",
    ]
    for idx in range(extra_cases):
        name = rng.choice(sample_names)
        has_status = rng.choice([True, False])
        flags = rng.choice([0, 1, 2, 3, rng.randint(0, 0xFF)])
        owner = rng.randint(0, 0xFFFFFFFF)
        scale = rng.uniform(-100.0, 100.0)
        size = rng.randint(0, 0x10000)
        raw_flag = rng.choice([0, 1])
        scenarios.append((f"random_{idx}", name, has_status, flags, owner, scale, size, raw_flag))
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

    for i, (label, name_str, has_status, flags, owner, scale, size, raw_flag) in enumerate(
        scenarios
    ):
        orig = execute_case(
            image, None, b"", name_str, has_status, flags, owner, scale, size, raw_flag
        )
        cand = execute_case(
            image, cand_code, cand_rodata, name_str, has_status, flags, owner, scale, size, raw_flag
        )

        expected_ret = ((REQUEST_PTR ^ (size & 0xFFFFFFFF)) & 0xFFFF) | 0x00010000
        abi_ok = (
            orig["r0"] == expected_ret
            and cand["r0"] == expected_ret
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
                "name": name_str,
                "has_out_status": has_status,
                "flags": flags,
                "scale": scale,
                "size": size,
                "raw_path_flag": raw_flag,
                "r0_parity": orig["r0"] == cand["r0"] == expected_ret,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "alloc_sha256": cand["alloc_sha256"],
                "ctx_scale_bits": cand["ctx_scale_bits"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        ("wrong_read_mode_bit2", "read_mode |= 0x10u;", "read_mode |= 0x20u;"),
        ("wrong_scale_zero", "context->scale = scale;", "context->scale = 0.0f;"),
        ("wrong_out_status_value", "*out_status = 0u;", "*out_status = 1u;"),
        (
            "wrong_raw_path_check",
            "if (raw_path != 0u || AsdFile_HasScheme(name) != 0u)",
            "if (false && raw_path != 0u && AsdFile_HasScheme(name) != 0u)",
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        _, ctrl_name, ctrl_status, ctrl_flags, ctrl_owner, ctrl_scale, ctrl_size, ctrl_raw = (
            scenarios[3]
        )  # raw_path_override_flags3: exercises raw_path, out_status, flags&2, and scale=0.0 -> wait, scale=0.0 wouldn't catch wrong_scale_zero!
        # Use scenarios[0] for scale != 0 and out_status != None, or run mutant against scenario[0] + scenario[3]
        orig_refs = [
            execute_case(image, None, b"", *scenarios[0][1:]),
            execute_case(image, None, b"", *scenarios[3][1:]),
        ]
        for name, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            detected = any(
                not states_equal(
                    orig_ref, execute_case(image, m_code, m_rodata, *sc[1:])
                )
                for orig_ref, sc in zip(orig_refs, (scenarios[0], scenarios[3]))
            )
            controls.append({"name": name, "detected": detected})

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
            "reason": "Callers at 0x0015CDEC, 0x00297718, 0x002A1500, 0x002A6584, and 0x002B67D4 consume r0 (AsdFile_SetRequestSize status); r0 return parity, out_status, and 0x18-byte AsdLoadFileContext parity are verified directly.",
        },
        "limitations": [
            "Extern callees (AsdMem_Zero, AsdFile_HasScheme, AsdMem_Alloc, AsdFile_CreateRequestWithCallback, AsdFile_SetReadMode, AsdFile_SetRequestSize) and Thumb UiText_Format (0x002BE7FC) are stubbed at their code.bin VAs with deterministic behavior.",
            "g_AsdLoadFileRawPath (0x00465040) is explicitly initialized per scenario in Unicorn data memory.",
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
