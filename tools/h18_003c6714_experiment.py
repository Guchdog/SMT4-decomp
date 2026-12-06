#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x003c6714 (Battle Debug Menu)."""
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

SRC = ROOT / "experiments/semantic_equivalence/h18_003c6714_candidate.cpp"
BIN = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-003c6714-candidate/run-001"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x003C6714
FUNC_END = 0x003C7988
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 4724 bytes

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
WORK_ADDR = DATA_ADDR + 0x0000
CTX_ADDR = DATA_ADDR + 0x1000
LIST_BOX_ADDR = DATA_ADDR + 0x6000
PARENT_ADDR = DATA_ADDR + 0x6100
VAL_PTR_ADDR = DATA_ADDR + 0x6200
TBB_SUB_ADDR = DATA_ADDR + 0x6300
TBB_PAYLOAD_ADDR = DATA_ADDR + 0x6400
UNIT_SLOTS_ADDR = DATA_ADDR + 0x7000

GLOBAL_434388 = 0x00434388
GLOBAL_435DC0 = 0x00435DC0
GLOBAL_435DD8 = 0x00435DD8
GLOBAL_439A50 = 0x00439A50
GLOBAL_439CE0 = 0x00439CE0
GLOBAL_439CE8 = 0x00439CE8
GLOBAL_439CF0 = 0x00439CF0
GLOBAL_439CF4 = 0x00439CF4
GLOBAL_439CF8 = 0x00439CF8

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

CALLEE_ARITY: dict[int, int] = {
    0x0022A4D8: 2,
    0x0022A53C: 6,
    0x0022A594: 3,
    0x0022A5D8: 2,
    0x0022A5F8: 2,
    0x0024F1A4: 1,
    0x002564CC: 1,
    0x0025C524: 2,
    0x0025C550: 3,
    0x0025C7C4: 4,
    0x00262B40: 2,
    0x002BF41C: 1,
    0x002BFFBC: 1,
    0x002C0E4C: 1,
    0x002C0E9C: 1,
    0x002C0EC4: 2,
    0x002C45B8: 2,
    0x003BC164: 0,
    0x003BC898: 0,
    0x003C3588: 2,
    0x003C35F0: 1,
    0x003C3C24: 1,
    0x003C3FCC: 1,
    0x003C42D4: 1,
    0x003C474C: 1,
    0x003C481C: 1,
    0x003C4970: 1,
    0x003C4BE4: 1,
    0x003C4CEC: 1,
    0x003C5160: 1,
    0x003C55AC: 1,
    0x003C5900: 1,
    0x003C5C24: 1,
    0x003C60D8: 1,
    0x003C6224: 3,
    0x003C65D0: 3,
}
CALLEE_ADDRS = sorted(CALLEE_ARITY)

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

    # Find .rel.text relocations directly so STT_SECTION symbols resolve cleanly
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
            obj, "h18_003c6714_candidate", INJECT_ADDR, RODATA_ADDR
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
    if hasattr(A, "UC_ARM_REG_FPEXC"):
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

    # Initialize work struct
    work_state = case.get("state", 0)
    work_flag = case.get("flag", 0)
    work_mode = case.get("mode", 0)
    work_sub_id = case.get("sub_id", 0)
    work_list_box = case.get("list_box", LIST_BOX_ADDR)
    uc.mem_write(
        WORK_ADDR,
        struct.pack("<5I", work_state, work_flag, work_mode, work_sub_id, work_list_box),
    )

    # Initialize ctx struct
    uc.mem_write(CTX_ADDR + 0x5C, struct.pack("<I", PARENT_ADDR))
    uc.mem_write(CTX_ADDR + 0x1E98, struct.pack("<I", UNIT_SLOTS_ADDR))
    uc.mem_write(CTX_ADDR + 0x2268, struct.pack("<I", case.get("ctx_2268", 0x42)))
    uc.mem_write(CTX_ADDR + 0x44A0, struct.pack("<I", case.get("ctx_44a0", 0)))
    uc.mem_write(CTX_ADDR + 0x44A8, struct.pack("<I", case.get("ctx_44a8", 0)))
    uc.mem_write(CTX_ADDR + 0x44AC, struct.pack("<I", case.get("ctx_44ac", 0)))

    # Initialize unit slots (109 elements, stride 0x114)
    for idx in range(0x6D):
        elem_addr = UNIT_SLOTS_ADDR + idx * 0x114
        flags = 3 if (idx % 2 == 0) else 1
        uc.mem_write(elem_addr + 0x50, struct.pack("<I", flags))

    # Initialize globals
    uc.mem_write(GLOBAL_434388, struct.pack("<BBhII", case.get("g434388_0", 0), 0, 0, 0, WORK_ADDR))
    uc.mem_write(GLOBAL_439CF8, struct.pack("<I", case.get("g439cf8", 0x11223344)))

    # Initialize stub memory targets
    uc.mem_write(VAL_PTR_ADDR, struct.pack("<I", case.get("item_val", 0x1234)))
    tbb_entries = b"".join(struct.pack("<H14x", 100 + i) for i in range(8))
    uc.mem_write(TBB_PAYLOAD_ADDR, tbb_entries)

    # Patch callee entrypoints with BX LR and hook them
    call_log: list[tuple[int, tuple[int, ...]]] = []

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, BX_LR_BYTES)

    def on_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user: Any) -> None:
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)

        arity = CALLEE_ARITY.get(address, 4)
        if address == 0x0022A53C:
            sp_cur = uc_inst.reg_read(A.UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<II", bytes(uc_inst.mem_read(sp_cur, 8)))
            call_log.append((address, (r0, r1, s32(r2), s32(r3), s32(s0), s1)))
            return

        call_log.append((address, (r0, r1, r2, r3)[:arity]))

        if address == 0x002564CC:
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("sel", 0))
        elif address in (0x0022A5F8, 0x0022A4D8):
            uc_inst.reg_write(A.UC_ARM_REG_R0, VAL_PTR_ADDR)
        elif address == 0x0022A5D8:
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("toggle_val", 1))
        elif address == 0x0025C7C4:
            uc_inst.reg_write(A.UC_ARM_REG_R0, LIST_BOX_ADDR)
        elif address == 0x002BF41C:
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("has_lb", 1))
        elif address == 0x002BFFBC:
            btn = r0
            if btn == 0:
                uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("btn0", 0))
            elif btn == 1:
                uc_inst.reg_write(A.UC_ARM_REG_R0, case.get("btn1", 0))
            else:
                uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif address == 0x002C0EC4:
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_SUB_ADDR)
        elif address == 0x002C0E9C:
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_PAYLOAD_ADDR)
        elif address == 0x002C0E4C:
            uc_inst.reg_write(A.UC_ARM_REG_R0, 8)
        elif address == 0x003BC164:
            uc_inst.reg_write(A.UC_ARM_REG_R0, 20)
        elif address == 0x003BC898:
            uc_inst.reg_write(A.UC_ARM_REG_R0, 30)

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
    uc.reg_write(A.UC_ARM_REG_R0, WORK_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, CTX_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, 0xDEADBEEF)  # unused 3rd arg sentinel

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, timeout=5_000_000, count=200_000)

    ret = s32(uc.reg_read(A.UC_ARM_REG_R0))
    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_REGS, CALLEE_SENTINELS))
        and all(uc.reg_read(r) == v for r, v in zip(CALLEE_VFP_REGS, CALLEE_VFP_SENTINELS))
    )

    work_out = struct.unpack("<5II", bytes(uc.mem_read(WORK_ADDR, 24)))
    work_1c = s32(struct.unpack("<I", bytes(uc.mem_read(WORK_ADDR + 0x1C, 4)))[0])
    ctx_68 = struct.unpack("<I", bytes(uc.mem_read(CTX_ADDR + 0x68, 4)))[0]
    ctx_c0, ctx_c4 = struct.unpack("<ii", bytes(uc.mem_read(CTX_ADDR + 0xC0, 8)))
    ctx_13c, ctx_140 = struct.unpack("<II", bytes(uc.mem_read(CTX_ADDR + 0x13C, 8)))
    ctx_14c = uc.mem_read(CTX_ADDR + 0x14C, 1)[0]
    ctx_2f28 = s32(struct.unpack("<I", bytes(uc.mem_read(CTX_ADDR + 0x2F28, 4)))[0])
    ctx_44a8, ctx_44ac = struct.unpack("<II", bytes(uc.mem_read(CTX_ADDR + 0x44A8, 8)))

    slot0_colors = struct.unpack("<3I", bytes(uc.mem_read(UNIT_SLOTS_ADDR + 0x64, 12)))
    slot1_colors = struct.unpack("<3I", bytes(uc.mem_read(UNIT_SLOTS_ADDR + 0x114 + 0x64, 12)))

    g434388_bytes = bytes(uc.mem_read(GLOBAL_434388, 8))
    g435dc0 = struct.unpack("<I", bytes(uc.mem_read(GLOBAL_435DC0, 4)))[0]
    g435dd8 = struct.unpack("<I", bytes(uc.mem_read(GLOBAL_435DD8, 4)))[0]
    g439ce0 = list(uc.mem_read(GLOBAL_439CE0, 4))
    g439ce8 = struct.unpack("<I", bytes(uc.mem_read(GLOBAL_439CE8, 4)))[0]
    g439cf0 = struct.unpack("<I", bytes(uc.mem_read(GLOBAL_439CF0, 4)))[0]
    g439cf4 = struct.unpack("<I", bytes(uc.mem_read(GLOBAL_439CF4, 4)))[0]
    g439cf8 = struct.unpack("<I", bytes(uc.mem_read(GLOBAL_439CF8, 4)))[0]
    g439a50 = list(struct.unpack("<12h", bytes(uc.mem_read(GLOBAL_439A50, 24))))

    return {
        "ret": ret,
        "abi_ok": abi_ok,
        "work": {
            "state": work_out[0],
            "flag": work_out[1],
            "mode": work_out[2],
            "sub_id": work_out[3],
            "list_box": work_out[4],
            "unk_14_18": work_out[5],
            "unk_1c": work_1c,
        },
        "ctx": {
            "off_68": ctx_68,
            "off_c0": ctx_c0,
            "off_c4": ctx_c4,
            "off_13c": ctx_13c,
            "off_140": ctx_140,
            "off_14c": ctx_14c,
            "off_2f28": ctx_2f28,
            "off_44a8": ctx_44a8,
            "off_44ac": ctx_44ac,
            "slot0_colors": list(slot0_colors),
            "slot1_colors": list(slot1_colors),
        },
        "globals": {
            "g434388": list(g434388_bytes),
            "g435dc0": g435dc0,
            "g435dd8": g435dd8,
            "g439ce0": g439ce0,
            "g439ce8": g439ce8,
            "g439cf0": g439cf0,
            "g439cf4": g439cf4,
            "g439cf8": g439cf8,
            "g439a50": g439a50,
        },
        "calls": [(f"0x{a:08x}", list(args)) for a, args in call_log],
    }


def build_cases() -> list[dict[str, Any]]:
    return [
        {"name": "state_00_flag_0", "state": 0x00, "flag": 0},
        {"name": "state_00_flag_1", "state": 0x00, "flag": 1},
        {"name": "state_01_sel_0_g0_0_confirm", "state": 0x01, "sel": 0, "g434388_0": 0, "item_val": 7, "btn0": 1},
        {"name": "state_01_sel_0_g0_1", "state": 0x01, "sel": 0, "g434388_0": 1, "item_val": 9},
        {"name": "state_01_sel_1_cancel", "state": 0x01, "sel": 1, "toggle_val": 1, "btn1": 1},
        {"name": "state_01_sel_10_nonzero", "state": 0x01, "sel": 10, "item_val": 2},
        {"name": "state_01_sel_14_disable", "state": 0x01, "sel": 14, "toggle_val": 0, "ctx_44a8": 0x80000001, "ctx_44ac": 0x55},
        {"name": "state_02_sel_1_confirm", "state": 0x02, "sel": 1, "btn0": 1, "has_lb": 1},
        {"name": "state_02_sel_10_confirm", "state": 0x02, "sel": 10, "btn0": 1, "has_lb": 1},
        {"name": "state_03_mode_1", "state": 0x03, "mode": 1},
        {"name": "state_04_mode_1_confirm", "state": 0x04, "mode": 1, "sel": 1, "btn0": 1, "has_lb": 1},
        {"name": "state_04_cancel_to_19", "state": 0x04, "mode": 0, "btn1": 1, "has_lb": 1},
        {"name": "state_05_sub_0", "state": 0x05, "sub_id": 0},
        {"name": "state_06_sub_1_cancel", "state": 0x06, "sub_id": 1, "sel": 3, "btn1": 1, "has_lb": 1},
        {"name": "state_08_sel_1_color", "state": 0x08, "sel": 1, "item_val": 0xAA, "g439cf8": 0x11223344},
        {"name": "state_08_sel_9_0022a4d8", "state": 0x08, "sel": 9, "item_val": 0x5678},
        {"name": "state_08_sel_11_short_swap", "state": 0x08, "sel": 11, "item_val": 0x1234},
        {"name": "state_0b_param_menu", "state": 0x0B},
        {"name": "state_0d_bad_menu", "state": 0x0D},
        {"name": "state_11_talk_menu", "state": 0x11, "ctx_44a0": 1 << 18, "ctx_44a8": (1 << 12) | (1 << 21), "ctx_2268": 0x77},
        {"name": "state_17_result_menu", "state": 0x17, "ctx_44ac": 0x18},
        {"name": "state_18_sel_1_toggle", "state": 0x18, "sel": 1, "toggle_val": 1, "ctx_44ac": 0x08, "btn0": 1},
        {"name": "state_19_debug_menu", "state": 0x19},
        {"name": "state_1a_exit_minus_1", "state": 0x1A},
        {"name": "state_1b_default_0", "state": 0x1B},
    ]


def run_differential(image: bytes, cand_code: bytes, cand_rodata: bytes, cases: list[dict[str, Any]]) -> list[dict[str, Any]]:
    results = []
    for case in cases:
        orig = execute_case(image, None, b"", case)
        cand = execute_case(image, cand_code, cand_rodata, case)
        passed = (
            orig["ret"] == cand["ret"]
            and orig["work"] == cand["work"]
            and orig["ctx"] == cand["ctx"]
            and orig["globals"] == cand["globals"]
            and orig["calls"] == cand["calls"]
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
        "mutant_state_1a_returns_zero_detected": False,
        "mutant_state_0_wrong_flag_branch_detected": False,
        "mutant_skip_ctx_cancel_0x16_detected": False,
    }
    mutant_defs = [
        ("MUTANT_STATE_1A_RETURNS_ZERO", "mutant_state_1a_returns_zero_detected"),
        ("MUTANT_STATE_0_WRONG_FLAG_BRANCH", "mutant_state_0_wrong_flag_branch_detected"),
        ("MUTANT_SKIP_CTX_CANCEL_0x16", "mutant_skip_ctx_cancel_0x16_detected"),
    ]
    for define, key in mutant_defs:
        m_code, m_rodata, _ = compile_candidate([define])
        m_res = run_differential(image, m_code, m_rodata, cases)
        mutants[key] = any(not r["pass"] for r in m_res)

    report = {
        "target_address": "0x003c6714",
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
        print(json.dumps({"failures": len(failures), "negative_controls": mutants}, indent=2), file=sys.stderr)
        return 1
    print(
        f"PASS: {len(results)}/{len(results)} cases matched, "
        f"size={meta['candidate_size_bytes']}+{meta['rodata_size_bytes']} B (orig {ORIG_SIZE} B), "
        f"mutants={sum(mutants.values())}/{len(mutants)}"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
