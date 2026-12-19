#!/usr/bin/env python3
"""Shared batch compilation, ELF relocation, and Unicorn harness helpers for H18.

Compiles a multi-function ARMv6K TU into an ELF object ONCE, extracts `.text`
and `.rodata*` with literal pools intact, resolves `R_ARM_*` relocations against
internal sections and an explicit stub symbol map, and executes parameterized
Unicorn ARM11 MPCORE differential cases with callee-save ABI sentinel checks
and stub call tracing.
"""
from __future__ import annotations

from dataclasses import dataclass, field
import hashlib
import json
from pathlib import Path
import struct
import sys
import tempfile
from typing import Any, Callable

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.build_check import compile_tu_armv6k

# Default pinned reference metadata.
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_GAME_INFO = ROOT / "config/game_info.json"
PINNED_CODE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

# Default Unicorn memory map (`INJECT_ADDR` within +/-32 MiB of `code.bin` for R_ARM_CALL).
CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00040000
RODATA_ADDR = 0x01800000
RODATA_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + INJECT_SIZE - 0x1000
DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000

# Shared callee stubs heavily referenced across leaf_batch30/31/32 (see #104).
STUB_00296F60 = 0x00296F60
STUB_00293C98 = 0x00293C98
STUB_0028DF54 = 0x0028DF54
STUB_002C4360 = 0x002C4360

SHARED_CALLEE_STUBS: dict[int, str] = {
    STUB_00296F60: "ui_func_00296f60",
    STUB_00293C98: "ui_func_00293c98",
    STUB_0028DF54: "ui_func_0028df54",
    STUB_002C4360: "AsdMem_Free",
}
SHARED_CALLEE_ADDRS: tuple[int, ...] = tuple(SHARED_CALLEE_STUBS.keys())

CALLEE_REGS: tuple[int, ...] = (
    A.UC_ARM_REG_R4,
    A.UC_ARM_REG_R5,
    A.UC_ARM_REG_R6,
    A.UC_ARM_REG_R7,
    A.UC_ARM_REG_R8,
    A.UC_ARM_REG_R9,
    A.UC_ARM_REG_R10,
    A.UC_ARM_REG_R11,
)
CALLEE_SENTINELS: tuple[int, ...] = tuple(0x44440004 + i * 0x01010101 for i in range(8))

VFP_CALLEE_REGS: tuple[int, ...] = (
    A.UC_ARM_REG_D8,
    A.UC_ARM_REG_D9,
    A.UC_ARM_REG_D10,
    A.UC_ARM_REG_D11,
)
VFP_CALLEE_SENTINELS: tuple[int, ...] = (
    0x1122334455667788,
    0x99AABBCCDDEEFF00,
    0x0F1E2D3C4B5A6978,
    0x87654321FEDCBA98,
)

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
_SHT_SYMTAB = 2
_STT_FUNC = 2
_MASK32 = 0xFFFFFFFF


@dataclass(frozen=True)
class CompiledBatch:
    """Relocated single-TU ARMv6K batch image."""

    text_bytes: bytes
    rodata_bytes: bytes
    functions: dict[str, tuple[int, int]]  # symbol -> (offset_in_text, size)
    text_addr: int
    rodata_addr: int
    source_sha256: str
    object_sha256: str

    def entry_addr(self, symbol: str) -> int:
        if symbol not in self.functions:
            raise KeyError(f"symbol not found in compiled batch: {symbol}")
        off, _ = self.functions[symbol]
        return self.text_addr + off

    def func_size(self, symbol: str) -> int:
        if symbol not in self.functions:
            raise KeyError(f"symbol not found in compiled batch: {symbol}")
        _, size = self.functions[symbol]
        return size

    def func_sha256(self, symbol: str) -> str:
        off, size = self.functions[symbol]
        return hashlib.sha256(self.text_bytes[off : off + size]).hexdigest()


@dataclass
class RunResult:
    """Observable execution result from a single Unicorn ARMv6K invocation."""

    r0: int
    r1: int
    pc: int
    sp: int
    abi_ok: bool
    abi_mismatches: list[str]
    trace: list[dict[str, Any]] = field(default_factory=list)
    error: str | None = None
    uc: unicorn.Uc | None = None


def _align_up(value: int, align: int) -> int:
    if align <= 1:
        return value
    return (value + align - 1) & ~(align - 1)


def load_pinned_image(
    image_path: Path = DEFAULT_IMAGE,
    game_info_path: Path = DEFAULT_GAME_INFO,
) -> bytes:
    """Read `code.bin` and verify size + SHA-256 against `config/game_info.json`."""
    image = Path(image_path).read_bytes()
    info = json.loads(Path(game_info_path).read_text(encoding="utf-8"))
    expected_size = int(info["code_bin_size"])
    expected_sha = str(info["code_sha256"]).lower()
    if len(image) != expected_size:
        raise ValueError(f"code.bin size mismatch: {len(image)} != {expected_size}")
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != expected_sha:
        raise ValueError(f"code.bin SHA-256 mismatch: {actual_sha} != {expected_sha}")
    return image


def _sign_extend(value: int, bits: int) -> int:
    sign_bit = 1 << (bits - 1)
    return (value & (sign_bit - 1)) - (value & sign_bit)


def _apply_reloc(
    buf: bytearray,
    off: int,
    r_type: int,
    sym_addr: int,
    place_addr: int,
) -> None:
    word = struct.unpack_from("<I", buf, off)[0]
    if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
        struct.pack_into("<I", buf, off, (sym_addr + word) & _MASK32)
    elif r_type == 3:  # R_ARM_REL32
        struct.pack_into("<I", buf, off, (sym_addr + word - place_addr) & _MASK32)
    elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
        addend = _sign_extend(word & 0x00FFFFFF, 24) << 2
        signed_delta = sym_addr + addend - place_addr
        if signed_delta & 0x3:
            raise ValueError(
                f"unaligned branch target {sym_addr:#x} from {place_addr:#x} (type {r_type})"
            )
        if not (-0x02000000 <= signed_delta <= 0x01FFFFFC):
            raise ValueError(
                f"branch target {sym_addr:#x} out of +/-32 MiB range from {place_addr:#x} "
                f"(delta={signed_delta:#x}, type={r_type})"
            )
        imm24 = (signed_delta >> 2) & 0x00FFFFFF
        struct.pack_into("<I", buf, off, (word & 0xFF000000) | imm24)
    elif r_type == 43:  # R_ARM_MOVW_ABS_NC
        imm = ((word >> 4) & 0xF000) | (word & 0x0FFF)
        val = (sym_addr + imm) & 0xFFFF
        encoded = ((val & 0xF000) << 4) | (val & 0x0FFF)
        struct.pack_into("<I", buf, off, (word & 0xFFF0F000) | encoded)
    elif r_type == 44:  # R_ARM_MOVT_ABS
        imm = ((word >> 4) & 0xF000) | (word & 0x0FFF)
        val = ((sym_addr + (imm << 16)) >> 16) & 0xFFFF
        encoded = ((val & 0xF000) << 4) | (val & 0x0FFF)
        struct.pack_into("<I", buf, off, (word & 0xFFF0F000) | encoded)
    else:
        raise ValueError(f"unsupported ARM relocation type {r_type} at offset {off:#x}")


def extract_and_relocate_batch(
    obj_path: Path,
    *,
    text_addr: int = INJECT_ADDR,
    rodata_addr: int = RODATA_ADDR,
    stub_symbols: dict[str, int] | None = None,
    source_sha256: str = "",
) -> CompiledBatch:
    """Extract `.text`/`.rodata*` and all function symbols from one ELF object."""
    data = Path(obj_path).read_bytes()
    stub_map = stub_symbols or {}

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

    text_chunks: list[bytes] = []
    text_sec_offsets: dict[int, int] = {}
    text_cursor = 0

    rodata_chunks: list[bytes] = []
    rodata_sec_offsets: dict[int, int] = {}
    rodata_cursor = 0

    for sec_idx, s in enumerate(sections):
        name = sh_name(s[0])
        s_type, s_flags, _s_addr, s_off, s_size, _s_link, _s_info, s_align = s[1:9]
        if s_size == 0 or s_type == 8:  # skip empty / SHT_NOBITS
            continue
        if name == ".text" or name.startswith(".text."):
            pad = _align_up(text_cursor, max(1, s_align)) - text_cursor
            if pad:
                text_chunks.append(b"\x00" * pad)
                text_cursor += pad
            text_sec_offsets[sec_idx] = text_cursor
            text_chunks.append(data[s_off : s_off + s_size])
            text_cursor += s_size
        elif name == ".rodata" or name.startswith(".rodata."):
            pad = _align_up(rodata_cursor, max(1, s_align)) - rodata_cursor
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                rodata_cursor += pad
            rodata_sec_offsets[sec_idx] = rodata_cursor
            rodata_chunks.append(data[s_off : s_off + s_size])
            rodata_cursor += s_size

    text_buf = bytearray(b"".join(text_chunks))
    rodata_buf = bytearray(b"".join(rodata_chunks))

    symtab = next((s for s in sections if s[1] == _SHT_SYMTAB), None)
    if symtab is None:
        raise ValueError(f"ELF object has no symbol table: {obj_path}")
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, st_size, st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        name = str_data[st_name:end].decode("ascii", errors="replace")
        return name, st_value, st_size, st_shndx | ((st_info & 0x0F) << 16)

    functions: dict[str, tuple[int, int]] = {}
    num_syms = symtab[5] // 16
    for idx in range(num_syms):
        s_name, s_val, s_size, packed = sym_info(idx)
        s_shndx = packed & 0xFFFF
        s_type = packed >> 16
        if s_type == _STT_FUNC and s_name and s_shndx in text_sec_offsets and s_size > 0:
            functions[s_name] = (text_sec_offsets[s_shndx] + (s_val & ~1), s_size)

    def resolve_sym(sym_idx: int) -> int:
        s_name, s_val, _s_size, packed = sym_info(sym_idx)
        s_shndx = packed & 0xFFFF
        if s_shndx in text_sec_offsets:
            return text_addr + text_sec_offsets[s_shndx] + s_val
        if s_shndx in rodata_sec_offsets:
            return rodata_addr + rodata_sec_offsets[s_shndx] + s_val
        if s_name in stub_map:
            return stub_map[s_name]
        sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
        raise ValueError(
            f"unresolved symbol {s_name!r} (sec={sec_name!r}, shndx={s_shndx})"
        )

    for s in sections:
        if s[1] != 9:  # SHT_REL
            continue
        target_sec = s[7]
        if target_sec in text_sec_offsets:
            buf, base_off, base_va = text_buf, text_sec_offsets[target_sec], text_addr
        elif target_sec in rodata_sec_offsets:
            buf, base_off, base_va = rodata_buf, rodata_sec_offsets[target_sec], rodata_addr
        else:
            continue
        rel_off, rel_size = s[4], s[5]
        for i in range(rel_size // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_off + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            sym_addr = resolve_sym(r_sym)
            _apply_reloc(buf, base_off + r_off, r_type, sym_addr, base_va + base_off + r_off)

    return CompiledBatch(
        text_bytes=bytes(text_buf),
        rodata_bytes=bytes(rodata_buf),
        functions=functions,
        text_addr=text_addr,
        rodata_addr=rodata_addr,
        source_sha256=source_sha256,
        object_sha256=hashlib.sha256(data).hexdigest(),
    )


def compile_batch_tu(
    source_path: Path,
    object_path: Path | None = None,
    *,
    stub_symbols: dict[str, int] | None = None,
    text_addr: int = INJECT_ADDR,
    rodata_addr: int = RODATA_ADDR,
    repo_root: Path = ROOT,
) -> CompiledBatch:
    """Compile one multi-function ARMv6K C++ TU once and return a relocated batch."""
    src = Path(source_path)
    src_sha = hashlib.sha256(src.read_bytes()).hexdigest()

    if object_path is not None:
        obj = Path(object_path)
        obj.parent.mkdir(parents=True, exist_ok=True)
        res = compile_tu_armv6k(src, obj, repo_root=repo_root)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K batch compilation failed:\n{res.stdout}\n{res.stderr}")
        return extract_and_relocate_batch(
            obj,
            text_addr=text_addr,
            rodata_addr=rodata_addr,
            stub_symbols=stub_symbols,
            source_sha256=src_sha,
        )

    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "batch.o"
        res = compile_tu_armv6k(src, obj, repo_root=repo_root)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K batch compilation failed:\n{res.stdout}\n{res.stderr}")
        return extract_and_relocate_batch(
            obj,
            text_addr=text_addr,
            rodata_addr=rodata_addr,
            stub_symbols=stub_symbols,
            source_sha256=src_sha,
        )


def run_arm_case(
    image: bytes,
    entry_addr: int,
    *,
    batch: CompiledBatch | None = None,
    args: tuple[int, ...] = (),
    stubs: dict[int, str] | None = None,
    stub_handler: Callable[[unicorn.Uc, int, str, dict[str, Any]], int | None] | None = None,
    setup: Callable[[unicorn.Uc], None] | None = None,
    data_addr: int = DATA_ADDR,
    data_size: int = DATA_SIZE,
    max_insns: int = 20000,
    timeout_us: int = 1_000_000,
) -> RunResult:
    """Execute one ARMv6K function call in Unicorn with ABI sentinel checks & stub tracing."""
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = _align_up(max(CODE_BASE + len(image), MIN_CODE_MAP_END), 0x1000)
    uc.mem_map(CODE_BASE, code_end - CODE_BASE, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(data_addr, data_size, unicorn.UC_PROT_ALL)

    inject_size = _align_up(max(INJECT_SIZE, len(batch.text_bytes) + 0x2000 if batch else 0), 0x1000)
    uc.mem_map(INJECT_ADDR, inject_size, unicorn.UC_PROT_ALL)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    if batch is not None:
        uc.mem_write(batch.text_addr, batch.text_bytes)
        if batch.rodata_bytes:
            ro_size = _align_up(max(RODATA_SIZE, len(batch.rodata_bytes)), 0x1000)
            uc.mem_map(batch.rodata_addr, ro_size, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
            uc.mem_write(batch.rodata_addr, batch.rodata_bytes)

    trace: list[dict[str, Any]] = []
    stub_map = stubs or {}
    for addr in stub_map:
        uc.mem_write(addr & ~1, BX_LR_ARM)

    if stub_map:
        def _on_stub(mu: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
            name = stub_map.get(addr)
            if name is None:
                return
            entry = {
                "addr": hex(addr),
                "name": name,
                "r0": mu.reg_read(A.UC_ARM_REG_R0),
                "r1": mu.reg_read(A.UC_ARM_REG_R1),
                "r2": mu.reg_read(A.UC_ARM_REG_R2),
                "r3": mu.reg_read(A.UC_ARM_REG_R3),
            }
            trace.append(entry)
            if stub_handler is not None:
                ret = stub_handler(mu, addr, name, entry)
                if ret is not None:
                    mu.reg_write(A.UC_ARM_REG_R0, ret & _MASK32)

        for addr in stub_map:
            uc.hook_add(unicorn.UC_HOOK_CODE, _on_stub, begin=addr, end=addr)

    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    for idx, val in enumerate(args[:4]):
        uc.reg_write(getattr(A, f"UC_ARM_REG_R{idx}"), val & _MASK32)
    if len(args) > 4:
        for idx, val in enumerate(args[4:]):
            uc.mem_write(SP_INIT + idx * 4, struct.pack("<I", val & _MASK32))

    if setup is not None:
        setup(uc)

    error: str | None = None
    try:
        uc.emu_start(entry_addr, RETURN_ADDR, timeout=timeout_us, count=max_insns)
    except unicorn.UcError as exc:
        error = str(exc)

    pc = uc.reg_read(A.UC_ARM_REG_PC)
    sp = uc.reg_read(A.UC_ARM_REG_SP)
    mismatches: list[str] = []
    if error is not None:
        mismatches.append(f"uc_error:{error}")
    if pc != RETURN_ADDR:
        mismatches.append(f"pc:{pc:#x}!={RETURN_ADDR:#x}")
    if sp != SP_INIT:
        mismatches.append(f"sp:{sp:#x}!={SP_INIT:#x}")
    for i, (reg, exp) in enumerate(zip(CALLEE_REGS, CALLEE_SENTINELS)):
        got = uc.reg_read(reg)
        if got != exp:
            mismatches.append(f"r{i + 4}:{got:#x}!={exp:#x}")
    for i, (reg, exp) in enumerate(zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS)):
        got = uc.reg_read(reg)
        if got != exp:
            mismatches.append(f"d{i + 8}:{got:#x}!={exp:#x}")

    return RunResult(
        r0=uc.reg_read(A.UC_ARM_REG_R0),
        r1=uc.reg_read(A.UC_ARM_REG_R1),
        pc=pc,
        sp=sp,
        abi_ok=len(mismatches) == 0,
        abi_mismatches=mismatches,
        trace=trace,
        error=error,
        uc=uc,
    )
