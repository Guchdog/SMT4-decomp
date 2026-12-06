#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00249FAC (EftLoadFile_func_00249fac)."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_00249fac_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00249fac-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x00249FAC
FUNC_END = 0x0024A80C
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 2144 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00080000
PATH_ADDR = DATA_ADDR + 0x00000
HEAP_ADDR = DATA_ADDR + 0x10000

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

ADDR_ASD_MEM_ALLOC = 0x002C4B84
ADDR_ASD_MEM_ZERO = 0x002C4B30
ADDR_ASD_MEM_FREE = 0x002C4360
ADDR_ASD_MEM_COPY = 0x002C5FF4
ADDR_ASD_MEM_COPY_LARGE = 0x002BCF58
ADDR_ASD_STR_LEN = 0x002C3290
ADDR_ASD_STR_CMP = 0x002AA7F4
ADDR_EFT_ITEM_SETUP = 0x002216C0
ADDR_EFT_ATTACH_RECORDS = 0x002FDEF8
ADDR_EFT_ATTACH_ITEMS = 0x0031BC30
ADDR_EFT_ATTACH_HEADER = 0x00215938
ADDR_EFT_SET_NAME_A = 0x001AD19C
ADDR_EFT_SET_NAME_B = 0x001AD380
ADDR_EFT_SET_NAME_C = 0x001AD124
ADDR_EFT_SET_NAME_D = 0x001AD160

CALLEE_ADDRS = sorted(
    [
        ADDR_ASD_MEM_ALLOC,
        ADDR_ASD_MEM_ZERO,
        ADDR_ASD_MEM_FREE,
        ADDR_ASD_MEM_COPY,
        ADDR_ASD_MEM_COPY_LARGE,
        ADDR_ASD_STR_LEN,
        ADDR_ASD_STR_CMP,
        ADDR_EFT_ITEM_SETUP,
        ADDR_EFT_ATTACH_RECORDS,
        ADDR_EFT_ATTACH_ITEMS,
        ADDR_EFT_ATTACH_HEADER,
        ADDR_EFT_SET_NAME_A,
        ADDR_EFT_SET_NAME_B,
        ADDR_EFT_SET_NAME_C,
        ADDR_EFT_SET_NAME_D,
    ]
)

BX_LR_BYTES = struct.pack("<I", 0xE12FFF1E)


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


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
            obj, "h18_00249fac_candidate", INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(SRC.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> bytes:
    raw = bytes(uc.mem_read(addr, max_len))
    nul = raw.find(0)
    return raw if nul < 0 else raw[:nul]


def execute_case(
    image: bytes, cand_code: bytes | None, cand_rodata: bytes, case: dict[str, Any]
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_BYTES)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_write(HEAP_ADDR, b"\xA5" * 0x10000)
    uc.mem_write(PATH_ADDR, case["file_bytes"])

    # Enable VFP coprocessor CP10/CP11
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_BYTES)

    state: dict[str, Any] = {
        "heap_cursor": HEAP_ADDR,
        "allocs": [],
        "frees": [],
        "calls": [],
        "attached_records": None,
        "attached_items": None,
        "attached_header_offset": None,
        "names": {},
    }
    check_name0 = case.get("check_name0", True)
    check_names_1_to_3 = case.get("check_names_1_to_3", True)

    def on_code(_uc: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        if address == ADDR_ASD_MEM_ALLOC:
            r0 = _uc.reg_read(A.UC_ARM_REG_R0)
            r1 = _uc.reg_read(A.UC_ARM_REG_R1)
            r2 = _uc.reg_read(A.UC_ARM_REG_R2)
            r3 = _uc.reg_read(A.UC_ARM_REG_R3)
            sp = _uc.reg_read(A.UC_ARM_REG_SP)
            arg4 = struct.unpack("<I", _uc.mem_read(sp, 4))[0]
            ptr = state["heap_cursor"]
            state["heap_cursor"] += ((r3 + 0xFF) // 0x100) * 0x100
            state["allocs"].append((r0, r1, r2, r3, arg4))
            state["calls"].append(("AsdMem_Alloc", r0, r1, r2, r3, arg4))
            _uc.reg_write(A.UC_ARM_REG_R0, ptr)
        elif address == ADDR_ASD_MEM_ZERO:
            ptr = _uc.reg_read(A.UC_ARM_REG_R0)
            size = _uc.reg_read(A.UC_ARM_REG_R1)
            _uc.mem_write(ptr, b"\x00" * size)
            state["calls"].append(("AsdMem_Zero", size))
        elif address == ADDR_ASD_MEM_FREE:
            ptr = _uc.reg_read(A.UC_ARM_REG_R0)
            idx = next(
                (i for i, a in enumerate(state["allocs"]) if HEAP_ADDR <= ptr),
                -1,
            )
            state["frees"].append(ptr != 0 and idx >= 0)
            state["calls"].append(("AsdMem_Free", ptr != 0))
        elif address == ADDR_ASD_MEM_COPY:
            dst = _uc.reg_read(A.UC_ARM_REG_R0)
            src = _uc.reg_read(A.UC_ARM_REG_R1)
            size = _uc.reg_read(A.UC_ARM_REG_R2)
            if size > 0:
                _uc.mem_write(dst, bytes(_uc.mem_read(src, size)))
            state["calls"].append(("AsdMem_Copy", size))
        elif address == ADDR_ASD_MEM_COPY_LARGE:
            dst = _uc.reg_read(A.UC_ARM_REG_R0)
            src = _uc.reg_read(A.UC_ARM_REG_R1)
            size = _uc.reg_read(A.UC_ARM_REG_R2)
            if size > 0:
                _uc.mem_write(dst, bytes(_uc.mem_read(src, size)))
            state["calls"].append(("AsdMem_CopyLarge", size))
        elif address == ADDR_ASD_STR_LEN:
            ptr = _uc.reg_read(A.UC_ARM_REG_R0)
            s = read_cstr(_uc, ptr, 64)
            state["calls"].append(("AsdString_Length", s.hex()))
            _uc.reg_write(A.UC_ARM_REG_R0, len(s))
        elif address == ADDR_ASD_STR_CMP:
            p0 = _uc.reg_read(A.UC_ARM_REG_R0)
            p1 = _uc.reg_read(A.UC_ARM_REG_R1)
            s0 = read_cstr(_uc, p0, 64)
            s1 = read_cstr(_uc, p1, 64)
            state["calls"].append(("AsdString_Compare", s0.hex(), s1.hex()))
            _uc.reg_write(A.UC_ARM_REG_R0, 0 if s0 == s1 else 1)
        elif address == ADDR_EFT_ITEM_SETUP:
            ptr = _uc.reg_read(A.UC_ARM_REG_R0)
            s = read_cstr(_uc, ptr, 64)
            val = (0x12340000 + sum((i + 1) * b for i, b in enumerate(s))) & 0xFFFFFFFF
            state["calls"].append(("EftItem_Setup", s.hex(), val))
            _uc.reg_write(A.UC_ARM_REG_R0, val)
        elif address == ADDR_EFT_ATTACH_RECORDS:
            eid = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            work_ptr = _uc.reg_read(A.UC_ARM_REG_R1)
            count = s32(_uc.reg_read(A.UC_ARM_REG_R2))
            snap = bytes(_uc.mem_read(work_ptr, max(0, count) * 0x348)).hex()
            state["attached_records"] = {"effect_id": eid, "count": count, "data": snap}
            state["calls"].append(("Eft_AttachRecords", eid, count))
        elif address == ADDR_EFT_ATTACH_ITEMS:
            eid = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            items_ptr = _uc.reg_read(A.UC_ARM_REG_R1)
            count = s32(_uc.reg_read(A.UC_ARM_REG_R2))
            snap = bytes(_uc.mem_read(items_ptr, max(0, count) * 0x14)).hex()
            state["attached_items"] = {"effect_id": eid, "count": count, "data": snap}
            state["calls"].append(("Eft_AttachItems", eid, count))
        elif address == ADDR_EFT_ATTACH_HEADER:
            eid = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            hdr_ptr = _uc.reg_read(A.UC_ARM_REG_R1)
            state["attached_header_offset"] = hdr_ptr - PATH_ADDR
            state["calls"].append(("Eft_AttachHeader", eid, hdr_ptr - PATH_ADDR))
        elif address == ADDR_EFT_SET_NAME_A:
            eid = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            ptr = _uc.reg_read(A.UC_ARM_REG_R1)
            if check_name0:
                state["names"]["A"] = bytes(_uc.mem_read(ptr, 0x20)).hex()
            state["calls"].append(("Eft_SetNameA", eid))
        elif address == ADDR_EFT_SET_NAME_B:
            eid = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            ptr = _uc.reg_read(A.UC_ARM_REG_R1)
            if check_names_1_to_3:
                state["names"]["B"] = bytes(_uc.mem_read(ptr, 0x20)).hex()
            state["calls"].append(("Eft_SetNameB", eid))
        elif address == ADDR_EFT_SET_NAME_C:
            eid = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            ptr = _uc.reg_read(A.UC_ARM_REG_R1)
            if check_names_1_to_3:
                state["names"]["C"] = bytes(_uc.mem_read(ptr, 0x20)).hex()
            state["calls"].append(("Eft_SetNameC", eid))
        elif address == ADDR_EFT_SET_NAME_D:
            eid = s32(_uc.reg_read(A.UC_ARM_REG_R0))
            ptr = _uc.reg_read(A.UC_ARM_REG_R1)
            if check_names_1_to_3:
                state["names"]["D"] = bytes(_uc.mem_read(ptr, 0x20)).hex()
            state["calls"].append(("Eft_SetNameD", eid))

    for addr in CALLEE_ADDRS:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_code, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, case["effect_id"] & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, PATH_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS):
        uc.reg_write(reg, val)

    entry = INJECT_ADDR if cand_code is not None else FUNC_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=500000)

    ret = uc.reg_read(A.UC_ARM_REG_R0)
    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    regs_ok = all(uc.reg_read(r) == v for r, v in zip(CALLEE_REGS, CALLEE_SENTINELS))
    vfp_ok = all(uc.reg_read(r) == v for r, v in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS))

    return {
        "ret": ret,
        "abi_ok": (sp_after == SP_INIT) and regs_ok and vfp_ok,
        "sp_ok": sp_after == SP_INIT,
        "regs_ok": regs_ok,
        "vfp_ok": vfp_ok,
        "calls": state["calls"],
        "attached_records": state["attached_records"],
        "attached_items": state["attached_items"],
        "attached_header_offset": state["attached_header_offset"],
        "names": state["names"],
    }


def make_eft_file(
    *,
    magic: bytes = b"VER\x00",
    version: int = ord("1"),
    sub_version: int = ord("4"),
    effect_count: int = 0,
    item_count: int = 0,
    pre_v4_records: list[bytes] | None = None,
    v4_records: list[bytes] | None = None,
    name_blocks_src: bytes = b"",
    items: list[tuple[int, int, int, int, int]] | None = None,
) -> bytes:
    buf = bytearray(0x4000)
    buf[0:4] = magic
    buf[4] = version & 0xFF
    buf[5] = sub_version & 0xFF
    # Header starts at path + 8
    struct.pack_into("<II", buf, 8 + 4, item_count & 0xFFFFFFFF, effect_count & 0xFFFFFFFF)
    # Fill header+0x0C..header+0x9C with recognizable pattern
    for i in range(0x14, 0xA4):
        buf[i] = (i * 7) & 0xFF

    if items:
        for idx, (f0, f4, ox, oy, oz) in enumerate(items):
            struct.pack_into("<IIiii", buf, 8 + 0x9C + idx * 0x14, f0, f4, ox, oy, oz)

    cursor = 0x1E4
    if v4_records is not None:
        for rec in v4_records:
            assert len(rec) == 0x348
            buf[cursor : cursor + 0x348] = rec
            cursor += 0x348
    elif pre_v4_records is not None:
        for rec in pre_v4_records:
            assert len(rec) == 0x228
            buf[cursor : cursor + 0x228] = rec
            cursor += 0x228

    if name_blocks_src:
        buf[cursor : cursor + len(name_blocks_src)] = name_blocks_src
    return bytes(buf)


def make_pre_v4_record(
    *,
    flag_344: int = 1,
    sub_name: bytes = b"efx_test",
    colors: list[int] | None = None,
    wides: list[int] | None = None,
    fixed_pos: tuple[int, int, int] = (0, 0, 0),
) -> bytes:
    rec = bytearray(0x228)
    for k in range(0x20):
        rec[k] = (k + 1) & 0xFF
    if colors:
        for j, val in enumerate(colors[:4]):
            rec[0x57 + j * 0x44] = val & 0xFF
    for k in range(3):
        struct.pack_into("<i", rec, 0x140 + k * 4, fixed_pos[k])
    if wides:
        for j, val in enumerate(wides[:4]):
            struct.pack_into("<i", rec, 0x1A0 + j * 0x18, val)
    rec[0x204 : 0x204 + len(sub_name)] = sub_name
    rec[0x224] = flag_344 & 0xFF
    return bytes(rec)


def make_v4_record(
    *,
    flag_344: int = 1,
    sub_count: int = 1,
    sub_names: list[bytes] | None = None,
    bit_150: int = 0xFF,
) -> bytes:
    rec = bytearray(0x348)
    rec[0x150] = bit_150 & 0xFF
    rec[0x151] = sub_count & 0xFF
    rec[0x344] = flag_344 & 0xFF
    if sub_names:
        for j, name in enumerate(sub_names):
            off = j * 0x28 + 0x204
            rec[off : off + len(name)] = name
    return bytes(rec)


def build_cases() -> list[dict[str, Any]]:
    cases: list[dict[str, Any]] = []

    # 1-3: Bad magic early return (0xFF)
    cases.append(
        {
            "name": "bad_magic_xer",
            "effect_id": 7,
            "file_bytes": make_eft_file(magic=b"XER\x00"),
        }
    )
    cases.append(
        {
            "name": "bad_magic_lowercase_r",
            "effect_id": 42,
            "file_bytes": make_eft_file(magic=b"VEr\x00"),
        }
    )
    cases.append(
        {
            "name": "bad_magic_short",
            "effect_id": 0,
            "file_bytes": make_eft_file(magic=b"VE\x00\x00"),
        }
    )

    # 4: v0.0 (has_names=0, convert_items=1; scratch0 uninitialized on stack)
    cases.append(
        {
            "name": "v0_0_no_names_convert",
            "effect_id": 11,
            "file_bytes": make_eft_file(version=ord("0"), sub_version=ord("0")),
            "check_name0": False,
        }
    )

    # 5: v1.0 (has_names=0, convert_items=1, scratch0[0/8/0x10/0x18] cleared)
    cases.append(
        {
            "name": "v1_0_no_names_zero_counts",
            "effect_id": 12,
            "file_bytes": make_eft_file(version=ord("1"), sub_version=ord("0")),
            "check_name0": False,
        }
    )

    # 6: v1.2 pre-v4 with color_scale, wide s32, fixed-point pos, type-3 0xB4, name_blocks
    name_src_v12 = bytearray(0x38)
    # 4 name blocks overlapping at +0, +8, +0x10, +0x18 (0x20 bytes each)
    for idx, val in enumerate([0, 1, 10, 0x1E, 0x1F, 0x40, 22, 29]):
        name_src_v12[idx * 4 + 3] = val
    cases.append(
        {
            "name": "v1_2_pre_v4_convert_type3_and_colors",
            "effect_id": 100,
            "file_bytes": make_eft_file(
                version=ord("1"),
                sub_version=ord("2"),
                effect_count=2,
                item_count=2,
                pre_v4_records=[
                    make_pre_v4_record(
                        flag_344=3,
                        sub_name=b"fire_35",
                        colors=[0, 1, 0x1E, 0x1F],
                        wides=[0, 15, 0x1F, -5],
                        fixed_pos=(4096, -2048, 8192),
                    ),
                    make_pre_v4_record(
                        flag_344=1,
                        sub_name=b"ice_53",
                        colors=[0x10, 0x1D, 0x80, 2],
                        wides=[30, 31, 1, 100],
                        fixed_pos=(1024, 0, -4096),
                    ),
                ],
                name_blocks_src=bytes(name_src_v12),
                items=[(1, 2, 4096, -4096, 2048), (3, 4, 0, 16384, -1024)],
            ),
        }
    )

    # 7: v1.3 pre-v4 with convert_items=0 (colors/positions untouched)
    cases.append(
        {
            "name": "v1_3_pre_v4_no_convert",
            "effect_id": 101,
            "file_bytes": make_eft_file(
                version=ord("1"),
                sub_version=ord("3"),
                effect_count=1,
                item_count=1,
                pre_v4_records=[
                    make_pre_v4_record(
                        flag_344=3,
                        sub_name=b"bolt",
                        colors=[10, 20, 30, 40],
                        wides=[10, 20, 30, 40],
                        fixed_pos=(4096, 8192, -4096),
                    )
                ],
                name_blocks_src=bytes(name_src_v12),
                items=[(5, 6, 4096, 8192, -4096)],
            ),
        }
    )

    # 8: v1.4 v4 stride, sub_count=0 vs sub_count=3, suffix stripping
    cases.append(
        {
            "name": "v1_4_v4_stride_multi_sub_suffixes",
            "effect_id": 200,
            "file_bytes": make_eft_file(
                version=ord("1"),
                sub_version=ord("4"),
                effect_count=2,
                item_count=1,
                v4_records=[
                    make_v4_record(
                        flag_344=3,
                        sub_count=0,
                        sub_names=[b"slash_35"],
                    ),
                    make_v4_record(
                        flag_344=2,
                        sub_count=3,
                        sub_names=[b"ab", b"hit_53", b"keep_36"],
                    ),
                ],
                name_blocks_src=bytes(name_src_v12),
                items=[(9, 10, 123, 456, 789)],
            ),
        }
    )

    # 9: v1.5 odd effect_count (bit 3 clear in +0x150/+0x498, no 0xB4)
    cases.append(
        {
            "name": "v1_5_odd_count_bit3_clear",
            "effect_id": 301,
            "file_bytes": make_eft_file(
                version=ord("1"),
                sub_version=ord("5"),
                effect_count=3,
                item_count=0,
                v4_records=[
                    make_v4_record(flag_344=3, sub_count=1, sub_names=[b"a_35"], bit_150=0xFF),
                    make_v4_record(flag_344=3, sub_count=1, sub_names=[b"b_53"], bit_150=0x0F),
                    make_v4_record(flag_344=1, sub_count=1, sub_names=[b"c"], bit_150=0x08),
                ],
                name_blocks_src=bytes(name_src_v12),
            ),
        }
    )

    # 10: v1.5 even effect_count
    cases.append(
        {
            "name": "v1_5_even_count_bit3_clear",
            "effect_id": 302,
            "file_bytes": make_eft_file(
                version=ord("1"),
                sub_version=ord("5"),
                effect_count=2,
                item_count=0,
                v4_records=[
                    make_v4_record(flag_344=1, sub_count=1, sub_names=[b"x"], bit_150=0xFF),
                    make_v4_record(flag_344=1, sub_count=1, sub_names=[b"y"], bit_150=0x18),
                ],
                name_blocks_src=bytes(name_src_v12),
            ),
        }
    )

    # 11: v1.6 clears scratch0[0,8,0x10,0x18], keeps bit 3
    cases.append(
        {
            "name": "v1_6_clears_scratch0",
            "effect_id": 400,
            "file_bytes": make_eft_file(
                version=ord("1"),
                sub_version=ord("6"),
                effect_count=1,
                item_count=0,
                v4_records=[make_v4_record(flag_344=3, sub_count=1, sub_names=[b"v16"], bit_150=0xFF)],
                name_blocks_src=bytes([0x55] * 0x38),
            ),
        }
    )

    # 12: v1.7 keeps scratch0[0,8,0x10,0x18]
    cases.append(
        {
            "name": "v1_7_keeps_scratch0",
            "effect_id": 401,
            "file_bytes": make_eft_file(
                version=ord("1"),
                sub_version=ord("7"),
                effect_count=1,
                item_count=0,
                v4_records=[make_v4_record(flag_344=3, sub_count=1, sub_names=[b"v17"], bit_150=0xFF)],
                name_blocks_src=bytes([0x55] * 0x38),
            ),
        }
    )

    return cases


def run_differential(
    image: bytes, cand_code: bytes, cand_rodata: bytes, cases: list[dict[str, Any]]
) -> list[dict[str, Any]]:
    results = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        passed = (
            orig["ret"] == cand["ret"]
            and orig["calls"] == cand["calls"]
            and orig["attached_records"] == cand["attached_records"]
            and orig["attached_items"] == cand["attached_items"]
            and orig["attached_header_offset"] == cand["attached_header_offset"]
            and orig["names"] == cand["names"]
            and orig["abi_ok"]
            and cand["abi_ok"]
        )
        results.append(
            {
                "name": case["name"],
                "pass": passed,
                "abi_ok": orig["abi_ok"] and cand["abi_ok"],
                "orig_ret": orig["ret"],
                "cand_ret": cand["ret"],
                "orig": orig if not passed else None,
                "cand": cand if not passed else None,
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
        "mutant_bad_magic_returns_zero_detected": False,
        "mutant_wrong_color_scale_detected": False,
        "mutant_skip_suffix_strip_detected": False,
    }
    mutant_defs = [
        ("MUTANT_BAD_MAGIC_RETURNS_ZERO", "mutant_bad_magic_returns_zero_detected"),
        ("MUTANT_WRONG_COLOR_SCALE", "mutant_wrong_color_scale_detected"),
        ("MUTANT_SKIP_SUFFIX_STRIP", "mutant_skip_suffix_strip_detected"),
    ]
    for define, key in mutant_defs:
        m_code, m_rodata, _ = compile_candidate([define])
        m_res = run_differential(image, m_code, m_rodata, cases)
        mutants[key] = any(not r["pass"] for r in m_res)

    report = {
        "target_address": "0x00249fac",
        "original_size_bytes": ORIG_SIZE,
        **meta,
        "case_count": len(results),
        "failures": failures,
        "cases": results,
        "negative_controls": mutants,
    }
    (out_dir / "differential.json").write_text(json.dumps(report, indent=2), encoding="utf-8")

    if failures or not all(mutants.values()):
        print(
            json.dumps({"failures": len(failures), "negative_controls": mutants}, indent=2),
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
