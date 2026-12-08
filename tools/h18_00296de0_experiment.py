#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for AsdText_func_00296de0 (0x00296DE0)."""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import shutil
import struct
import sys
from pathlib import Path

import capstone
import unicorn
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.semantic_experiment import arm_branch

FUNC = 0x00296DE0
FUNC_END = 0x00296EF8
FUNC_SIZE = FUNC_END - FUNC  # 280 bytes
REFERENCE_SHA256 = "f2924840558c04bf809712cf1788096dbad0cedabd3e4ea5e799b35c81ae12b3"
ENTRY_BYTES = bytes.fromhex("f0432de90050a0e10160a0e10270a0e1")

TEXT = 0x00100000
TEXT_SIZE = 0x00400000
INJECT = 0x01000000
INJECT_SIZE = 0x00020000
RODATA = INJECT + 0x10000
RETURN_ADDR = INJECT + 0x8000

DATA = 0x02000000
DATA_SIZE = 0x00010000
HEAP_BASE = DATA + 0x2000
STRINGS_BASE = DATA + 0x0400
TEXT_OBJ_ADDR = DATA + 0x0100

STACK = 0x08000000
STACK_SIZE = 0x00004000
SP_INIT = STACK + 0x2000

ADDR_ASD_MEM_ALLOC = 0x002C4B84
ADDR_ASD_STRING_LENGTH = 0x002C3290
ADDR_VSNPRINTF_THUMB = 0x002B2574
ADDR_ASD_TEXT_SET = 0x00286C5C
ADDR_ASD_MEM_FREE = 0x002C4360

CALLEE_NAMES = {
    ADDR_ASD_MEM_ALLOC: "AsdMem_Alloc",
    ADDR_ASD_STRING_LENGTH: "AsdString_Length",
    ADDR_VSNPRINTF_THUMB: "vsnprintf",
    ADDR_ASD_TEXT_SET: "AsdText_func_00286c5c",
    ADDR_ASD_MEM_FREE: "AsdMem_Free",
}
ALL_CALLEES = set(CALLEE_NAMES.keys())

PRINTF_SPEC_RE = re.compile(rb"%(0?)(\d*)([diuxXsc%])")


def s32(val: int) -> int:
    val &= 0xFFFFFFFF
    return val - 0x100000000 if val & 0x80000000 else val


def validate_candidate(code: bytes) -> None:
    if len(code) < 4 or len(code) % 4 != 0:
        raise ValueError("candidate size must be a non-empty multiple of 4 bytes")
    cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    cs.detail = True
    has_ret = False
    for off in range(0, len(code), 4):
        insns = list(cs.disasm(code[off : off + 4], INJECT + off))
        if not insns:
            continue
        ins = insns[0]
        if (
            (ins.mnemonic == "pop" and "pc" in ins.op_str)
            or (ins.mnemonic == "bx" and ins.op_str == "lr")
            or ins.mnemonic == "b"
        ):
            has_ret = True
            break
    if not has_ret:
        raise ValueError("candidate lacks a return or tail-call instruction")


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
        raise ValueError(f"candidate symbol {symbol} missing")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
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


def compile_candidate(out: Path, source: Path | None = None, name: str = "candidate"):
    source = source or ROOT / "experiments/semantic_equivalence/h18_00296de0_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_00296de0_candidate", INJECT, RODATA)
    validate_candidate(code)
    return (code, rodata), {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def read_c_bytes(uc: unicorn.Uc, addr: int, max_len: int = 0x2000) -> bytes:
    chunk = bytes(uc.mem_read(addr, max_len))
    nul = chunk.find(b"\x00")
    return chunk if nul < 0 else chunk[:nul]


def format_from_va_list(uc: unicorn.Uc, fmt_bytes: bytes, ap: int) -> bytes:
    out = bytearray()
    pos = 0
    cur_ap = ap
    for m in PRINTF_SPEC_RE.finditer(fmt_bytes):
        out.extend(fmt_bytes[pos : m.start()])
        zero_pad = m.group(1) == b"0"
        width = int(m.group(2)) if m.group(2) else 0
        conv = m.group(3)
        if conv == b"%":
            out.extend(b"%")
        elif conv in (b"d", b"i"):
            val = s32(struct.unpack_from("<I", uc.mem_read(cur_ap, 4), 0)[0])
            cur_ap += 4
            if zero_pad and width:
                text = f"{val:0{width}d}".encode("ascii")
            elif width:
                text = f"{val:{width}d}".encode("ascii")
            else:
                text = str(val).encode("ascii")
            out.extend(text)
        elif conv == b"u":
            val = struct.unpack_from("<I", uc.mem_read(cur_ap, 4), 0)[0]
            cur_ap += 4
            text = (f"{val:0{width}d}" if zero_pad and width else f"{val:{width}d}" if width else str(val)).encode("ascii")
            out.extend(text)
        elif conv in (b"x", b"X"):
            val = struct.unpack_from("<I", uc.mem_read(cur_ap, 4), 0)[0]
            cur_ap += 4
            spec = "x" if conv == b"x" else "X"
            text = (f"{val:0{width}{spec}}" if zero_pad and width else f"{val:{width}{spec}}" if width else format(val, spec)).encode("ascii")
            out.extend(text)
        elif conv == b"c":
            val = struct.unpack_from("<I", uc.mem_read(cur_ap, 4), 0)[0]
            cur_ap += 4
            out.append(val & 0xFF)
        elif conv == b"s":
            ptr = struct.unpack_from("<I", uc.mem_read(cur_ap, 4), 0)[0]
            cur_ap += 4
            out.extend(read_c_bytes(uc, ptr, 0x2000))
        pos = m.end()
    out.extend(fmt_bytes[pos:])
    return bytes(out)


def make_case(
    name: str,
    *,
    text_ptr: int = TEXT_OBJ_ADDR,
    a: int = 1,
    b: int = 0,
    c: int = 320,
    d: int = 240,
    fmt: bytes = b"hello",
    va_args: tuple[int | bytes, ...] = (),
) -> dict:
    data = bytearray(DATA_SIZE)
    cursor = STRINGS_BASE - DATA

    fmt_addr = DATA + cursor
    data[cursor : cursor + len(fmt) + 1] = fmt + b"\x00"
    cursor += (len(fmt) + 1 + 3) & ~3

    encoded_va: list[int] = []
    for arg in va_args:
        if isinstance(arg, bytes):
            s_addr = DATA + cursor
            data[cursor : cursor + len(arg) + 1] = arg + b"\x00"
            cursor += (len(arg) + 1 + 3) & ~3
            encoded_va.append(s_addr)
        else:
            encoded_va.append(arg & 0xFFFFFFFF)

    return {
        "name": name,
        "text_ptr": text_ptr & 0xFFFFFFFF,
        "a": a & 0xFFFFFFFF,
        "b": b & 0xFFFFFFFF,
        "c": c & 0xFFFFFFFF,
        "d": d & 0xFFFFFFFF,
        "fmt_addr": fmt_addr,
        "va_words": tuple(encoded_va),
        "data": bytes(data),
    }


def build_cases() -> list[dict]:
    return [
        make_case("zero_va_plain", a=0, b=0, c=100, d=200, fmt=b"Hello SMT4", va_args=()),
        make_case("zero_va_empty", a=1, b=-1, c=0, d=-42, fmt=b"", va_args=()),
        make_case("one_va_signed_int", a=2, b=1, c=400, d=240, fmt=b"HP=%d", va_args=(-125,)),
        make_case("one_va_string", a=3, b=2, c=128, d=64, fmt=b"Name:%s", va_args=(b"Flynn",)),
        make_case(
            "multi_va_mixed_and_stack_args",
            a=7,
            b=-1,
            c=0x1234,
            d=-0x5678,
            fmt=b"%s:%d/0x%04X(%u)%c%%",
            va_args=(b"MP", -42, 0xBEEF, 999, ord("!")),
        ),
        make_case(
            "boundary_len_0xffb",
            a=1,
            b=0,
            c=10,
            d=20,
            fmt=b"A" * 0xFFB,
            va_args=(),
        ),
        make_case(
            "boundary_len_0xffc",
            a=1,
            b=0,
            c=10,
            d=20,
            fmt=b"B" * 0xFFC,
            va_args=(),
        ),
        make_case(
            "boundary_len_0xffd_clamp",
            a=1,
            b=0,
            c=10,
            d=20,
            fmt=b"C" * 0xFFD,
            va_args=(),
        ),
        make_case(
            "overflow_len_4200_clamp",
            a=4,
            b=5,
            c=300,
            d=0x7FFFFFFF,
            fmt=b"%s",
            va_args=(b"X" * 4200,),
        ),
    ]


class Harness:
    def __init__(self, image: bytes, code_pair: tuple[bytes, bytes] | None, case: dict):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0xF << 20)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        self.uc.mem_write(DATA, case["data"])

        if code_pair is not None:
            code, rodata = code_pair
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.heap_cursor = HEAP_BASE
        self.alloc_ptrs: list[int] = []
        self.log: list[dict] = []
        self.captured_buffers: list[bytes] = []
        self.thumb_interwork_ok = False
        self.fault: dict | None = None
        self.stopped = False

        # Populate stack args at SP_INIT: [sp+0]=d, [sp+4]=fmt, [sp+8..]=va_words
        stack_args = [case["d"], case["fmt_addr"], *case["va_words"]]
        self.uc.mem_write(SP_INIT, struct.pack(f"<{len(stack_args)}I", *stack_args))

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, case["text_ptr"])
        self.uc.reg_write(arm.UC_ARM_REG_R1, case["a"])
        self.uc.reg_write(arm.UC_ARM_REG_R2, case["b"])
        self.uc.reg_write(arm.UC_ARM_REG_R3, case["c"])
        for i in range(4, 12):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), 0xA0000000 + i)
        for s_idx in range(16, 32):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_S{s_idx}"), 0x5A000000 + s_idx)
        self.uc.reg_write(arm.UC_ARM_REG_SP, SP_INIT)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN_ADDR)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._invalid)

    def _invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _r(self, idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{idx}")) & 0xFFFFFFFF

    def _code(self, uc, address, size, _):
        if address == RETURN_ADDR:
            self.stopped = True
            uc.emu_stop()
            return
        if address not in ALL_CALLEES:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        sp = uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF
        lr = uc.reg_read(arm.UC_ARM_REG_LR) & 0xFFFFFFFF
        cpsr = uc.reg_read(arm.UC_ARM_REG_CPSR) & 0xFFFFFFFF
        entry: dict = {"fn": CALLEE_NAMES[address]}

        if address == ADDR_ASD_MEM_ALLOC:
            arg4 = struct.unpack_from("<I", uc.mem_read(sp, 4), 0)[0]
            ptr = self.heap_cursor
            self.heap_cursor += (r3 + 15) & ~15
            uc.mem_write(ptr, b"\xAA" * r3)
            self.alloc_ptrs.append(ptr)
            entry["args"] = [r0, r1, r2, r3, arg4]
            entry["ret"] = ptr
            uc.reg_write(arm.UC_ARM_REG_R0, ptr)
        elif address == ADDR_ASD_STRING_LENGTH:
            s_bytes = read_c_bytes(uc, r0, 0x2000)
            entry["ptr"] = hex(r0)
            entry["len"] = len(s_bytes)
            uc.reg_write(arm.UC_ARM_REG_R0, len(s_bytes))
        elif address == ADDR_VSNPRINTF_THUMB:
            is_thumb = (cpsr & 0x20) != 0
            self.thumb_interwork_ok = is_thumb
            fmt_bytes = read_c_bytes(uc, r2, 0x2000)
            formatted = format_from_va_list(uc, fmt_bytes, r3)
            if r1 > 0:
                uc.mem_write(r0, formatted[: r1 - 1] + b"\x00")
            entry["thumb"] = is_thumb
            entry["size"] = r1
            entry["full_len"] = len(formatted)
            uc.reg_write(arm.UC_ARM_REG_R0, len(formatted))
        elif address == ADDR_ASD_TEXT_SET:
            arg4, buf_ptr = struct.unpack_from("<II", uc.mem_read(sp, 8), 0)
            buf_snapshot = bytes(uc.mem_read(buf_ptr, 0x1000))
            self.captured_buffers.append(buf_snapshot)
            entry["args"] = [r0, r1, r2, r3, arg4, hex(buf_ptr)]
        elif address == ADDR_ASD_MEM_FREE:
            entry["ptr"] = hex(r0)
            entry["matches_alloc"] = r0 in self.alloc_ptrs

        self.log.append(entry)
        if lr & 1:
            uc.reg_write(arm.UC_ARM_REG_CPSR, cpsr | 0x20)
            uc.reg_write(arm.UC_ARM_REG_PC, lr & ~1)
        else:
            uc.reg_write(arm.UC_ARM_REG_CPSR, cpsr & ~0x20)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)

    def run(self) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN_ADDR + 4, count=500000)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"error": str(exc), "pc": hex(self.uc.reg_read(arm.UC_ARM_REG_PC))}

        gp_preserved = all(
            self._r(i) == 0xA0000000 + i for i in range(4, 12)
        )
        vfp_preserved = all(
            (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_S{s}")) & 0xFFFFFFFF) == 0x5A000000 + s
            for s in range(16, 32)
        )
        sp_preserved = (self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF) == SP_INIT
        abi_preserved = gp_preserved and vfp_preserved and sp_preserved

        return {
            "stopped": self.stopped,
            "fault": self.fault,
            "abi_preserved": abi_preserved,
            "gp_preserved": gp_preserved,
            "vfp_preserved": vfp_preserved,
            "sp_preserved": sp_preserved,
            "thumb_interwork_ok": self.thumb_interwork_ok,
            "log": self.log,
            "buffers": self.captured_buffers,
        }


def compare_outputs(orig: dict, cand: dict) -> tuple[bool, str | None]:
    for tag, res in (("orig", orig), ("cand", cand)):
        if not res["stopped"] or res["fault"] is not None:
            return False, f"{tag} did not stop cleanly: {res['fault']}"
        if not res["abi_preserved"]:
            return False, f"{tag} failed ABI preservation"
        if not res["thumb_interwork_ok"]:
            return False, f"{tag} did not enter 0x002B2574 in Thumb mode"
    if orig["log"] != cand["log"]:
        return False, f"callee trace mismatch: orig={orig['log']} cand={cand['log']}"
    if orig["buffers"] != cand["buffers"]:
        for i, (ob, cb) in enumerate(zip(orig["buffers"], cand["buffers"])):
            if ob != cb:
                for off, (x, y) in enumerate(zip(ob, cb)):
                    if x != y:
                        return False, f"buffer[{i}] mismatch at offset 0x{off:x}: orig=0x{x:02x} cand=0x{y:02x}"
        return False, "buffer count mismatch"
    return True, None


def run_differential(image: bytes, code_pair: tuple[bytes, bytes]) -> dict:
    cases_out = []
    first_failure = None
    for case in build_cases():
        orig = Harness(image, None, case).run()
        cand = Harness(image, code_pair, case).run()
        passed, reason = compare_outputs(orig, cand)
        rec = {
            "name": case["name"],
            "passed": passed,
            "abi_preserved": cand["abi_preserved"],
            "gp_preserved": cand["gp_preserved"],
            "vfp_preserved": cand["vfp_preserved"],
            "sp_preserved": cand["sp_preserved"],
            "thumb_interwork_ok": cand["thumb_interwork_ok"],
            "orig_calls": len(orig["log"]),
            "cand_calls": len(cand["log"]),
        }
        if not passed and first_failure is None:
            first_failure = {
                "case": case["name"],
                "reason": reason,
            }
        cases_out.append(rec)
    return {
        "passed": all(c["passed"] for c in cases_out),
        "cases": cases_out,
        "first_failure": first_failure,
    }


def make_mutants(src_text: str) -> list[tuple[str, str]]:
    m1_target = "if (length >= 0xFFDu)"
    assert m1_target in src_text
    m1 = src_text.replace(m1_target, "if (length >= 0xFFEu)", 1)

    m2_target = "constexpr u32 ADDR_VSNPRINTF_THUMB = 0x002B2574u | 1u;"
    assert m2_target in src_text
    m2 = src_text.replace(m2_target, "constexpr u32 ADDR_VSNPRINTF_THUMB = 0x002B2574u;", 1)

    m3_target = "asd_text_set(text, a, b, c, d, reinterpret_cast<const char*>(buffer));"
    assert m3_target in src_text
    m3 = src_text.replace(m3_target, "asd_text_set(text, a, b, c, c, reinterpret_cast<const char*>(buffer));", 1)

    return [
        ("mutant_wrong_terminator_clamp", m1),
        ("mutant_missing_thumb_bit", m2),
        ("mutant_wrong_stack_arg_d", m3),
    ]


def run(image_path: Path, out_dir: Path, overwrite: bool = False) -> dict:
    if out_dir.exists():
        if not overwrite:
            raise FileExistsError(f"{out_dir} exists; pass --overwrite")
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    ref_bytes = image[FUNC - TEXT : FUNC_END - TEXT]
    assert hashlib.sha256(ref_bytes).hexdigest() == REFERENCE_SHA256
    assert ref_bytes[:16] == ENTRY_BYTES

    src_path = ROOT / "experiments/semantic_equivalence/h18_00296de0_candidate.cpp"
    code_pair, meta = compile_candidate(out_dir, src_path, "candidate")
    diff = run_differential(image, code_pair)

    src_text = src_path.read_text(encoding="utf-8")
    neg_controls = []
    for m_name, m_text in make_mutants(src_text):
        m_src = out_dir / f"{m_name}.cpp"
        m_src.write_text(m_text, encoding="utf-8")
        m_code_pair, _ = compile_candidate(out_dir, m_src, m_name)
        m_diff = run_differential(image, m_code_pair)
        neg_controls.append({
            "name": m_name,
            "detected": not m_diff["passed"],
            "first_failure_case": (m_diff["first_failure"] or {}).get("case"),
            "reason": (m_diff["first_failure"] or {}).get("reason"),
        })

    report = {
        "symbol": "AsdText_func_00296de0",
        "address": hex(FUNC),
        "original_size": FUNC_SIZE,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": diff["passed"] and all(c["detected"] for c in neg_controls),
        "cases": diff["cases"],
        "first_failure": diff["first_failure"],
        "negative_controls": neg_controls,
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for AsdText_func_00296de0 (0x00296DE0)."
    )
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument(
        "--output", "--output-dir", dest="output_dir", type=Path, default=ROOT / "build/h18_00296de0"
    )
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(args.image, args.output_dir, overwrite=args.overwrite)
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
