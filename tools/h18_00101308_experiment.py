#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for crt_func_00101308 (0x00101308..0x00102338)."""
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

from tools.asm_diff import extract_elf_functions_detailed  # noqa: E402
from tools.build_check import compile_tu_armv6k  # noqa: E402

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00101308_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00101308/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x00101308
FUNC_END = 0x00102338
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 4144 bytes

RODATA_ADDR = 0x01100000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00010000
STUB_ADDR = INJECT_ADDR + 0x8000
MEMCLR_ADDR = STUB_ADDR + 0x0000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000

# Pinned .data/.bss globals referenced by crt_func_00101308
G_CRT_MAIN_STATE = 0x00446DB0
G_CRT_OVERLAY_FLAG = 0x0044D048
G_CRT_MODE_CONTEXT = 0x0044E368
G_RENDER_REGISTER_BASE = 0x0044EA00

# Fixed data buffers in DATA_ADDR
RENDER_REG_BUF = DATA_ADDR + 0x00000
RENDER_REG_SIZE = 0x02000
MODE_CTX_BUF = DATA_ADDR + 0x02000
FLOAT_SLOTS_ADDR = DATA_ADDR + 0x03000  # 6 x 4-byte float slots
SCENE_OBJ_ADDR = DATA_ADDR + 0x04000
HOLDER_ADDR = DATA_ADDR + 0x05000
HOLDER_VTABLE_ADDR = DATA_ADDR + 0x05100
HOLDER_GET_STUB = STUB_ADDR + 0x0100
RECT_ADDR = DATA_ADDR + 0x06000
UI_DESC_ALT_ADDR = DATA_ADDR + 0x07000
GX_LIST_0 = DATA_ADDR + 0x08000
GX_LIST_1 = DATA_ADDR + 0x08100
SOUND_ENTRY_ADDR = DATA_ADDR + 0x09000

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)

CALLEE_NAMES = {
    0x00102438: "crt_func_00102438",
    0x0010250C: "AsdFile_func_0010250c",
    0x00102848: "ui_func_00102848",
    0x0010299C: "IfTouch_Init",
    0x00102AA0: "ui_func_00102aa0",
    0x00102CF0: "GameData_func_00102cf0",
    0x00102DC4: "engine_func_00102dc4",
    0x00102E80: "AsdProcess_func_00102e80",
    0x00102F18: "engine_func_00102f18",
    0x00103484: "func_00103484",
    0x001034C8: "engine_func_001034c8",
    0x001035D4: "func_001035d4",
    0x0010368C: "soundEffect_func_0010368c",
    0x00103744: "func_00103744",
    0x00103754: "func_00103754",
    0x00103760: "func_00103760",
    0x0010376C: "AsdMemory_func_0010376c",
    0x00103AA0: "AsdNgc_func_00103aa0",
    0x00103C08: "func_00103c08",
    0x00103C20: "script_vm_func_00103c20",
    0x00103C54: "func_00103c54",
    0x00103C70: "func_00103c70",
    0x00103CBC: "func_00103cbc",
    0x00103CCC: "func_00103ccc",
    0x00103DD4: "func_00103dd4",
    0x00103DE4: "func_00103de4",
    0x00103DF4: "func_00103df4",
    0x00103E4C: "engine_func_00103e4c",
    0x00103EF8: "func_00103ef8",
    0x00103F14: "func_00103f14",
    0x00103F70: "func_00103f70",
    0x00103F8C: "func_00103f8c",
    0x00103FB0: "func_00103fb0",
    0x00103FF8: "AsdModelProcess_func_00103ff8",
    0x00104184: "func_00104184",
    0x00104194: "func_00104194",
    0x001041A4: "func_001041a4",
    0x001041D8: "script_vm_func_001041d8",
    0x00104274: "engine_func_00104274",
    0x0010428C: "func_0010428c",
    0x00104298: "func_00104298",
    0x001042C8: "AsdPrim_func_001042c8",
    0x00104378: "FrameTex_func_00104378",
    0x0010495C: "AsdModel_func_0010495c",
    0x00104DB0: "func_00104db0",
    0x00104DCC: "func_00104dcc",
    0x00104DE8: "func_00104de8",
    0x00104DF8: "engine_func_00104df8",
    0x00104E68: "script_vm_func_00104e68",
    0x00105070: "func_00105070",
    0x00105080: "AsdTMTexTable_func_00105080",
    0x00105194: "engine_func_00105194",
    0x001051F8: "engine_func_001051f8",
    0x0010527C: "func_0010527c",
    0x00105338: "engine_func_00105338",
    0x0010541C: "func_0010541c",
    0x00105438: "engine_func_00105438",
    0x00105460: "battle_func_00105460",
    0x00105848: "engine_func_00105848",
    0x001058EC: "engine_func_001058ec",
    0x00105914: "engine_func_00105914",
    0x001059B4: "engine_func_001059b4",
    0x00105B38: "engine_func_00105b38",
    0x00105BAC: "func_00105bac",
    0x00105C1C: "func_00105c1c",
    0x00105C44: "func_00105c44",
    0x00105C50: "AsdCamera_func_00105c50",
    0x00105DA4: "func_00105da4",
    0x00105DB4: "func_00105db4",
    0x00105DCC: "func_00105dcc",
    0x00105DDC: "func_00105ddc",
    0x00105DF4: "func_00105df4",
    0x00105E2C: "func_00105e2c",
    0x00105E3C: "func_00105e3c",
    0x00105E9C: "engine_func_00105e9c",
    0x00105F3C: "engine_func_00105f3c",
    0x00106024: "engine_func_00106024",
    0x001062E0: "engine_func_001062e0",
    0x001065F4: "engine_func_001065f4",
    0x001066AC: "engine_func_001066ac",
    0x001069BC: "engine_func_001069bc",
    0x00106B4C: "engine_func_00106b4c",
    0x00106BCC: "engine_func_00106bcc",
    0x00106CE4: "engine_func_00106ce4",
    0x00106D88: "func_00106d88",
    0x00106DB4: "engine_func_00106db4",
    0x00106E04: "func_00106e04",
    0x00106F14: "func_00106f14",
    0x00107020: "engine_func_00107020",
    0x00107050: "engine_func_00107050",
    0x00107144: "engine_func_00107144",
    0x001071B4: "camp_func_001071b4",
    0x00107208: "engine_func_00107208",
    0x001074DC: "ui_func_001074dc",
    0x0010753C: "func_0010753c",
    0x001076A0: "func_001076a0",
    0x001076D8: "engine_func_001076d8",
    0x0010B578: "engine_func_0010b578",
    0x0010DB6C: "engine_func_0010db6c",
    0x00123858: "battle_func_00123858",
    0x002C0EE0: "func_002c0ee0",
    0x002C5624: "engine_func_002c5624",
    0x002C5644: "nn_sdk_func_002c5644",
    0x002C57A4: "func_002c57a4",
    0x002C57B4: "func_002c57b4",
    0x002C57C4: "engine_func_002c57c4",
    0x002C57FC: "func_002c57fc",
    0x002C5810: "script_vm_func_002c5810",
    0x002C5820: "func_002c5820",
    0x002C583C: "engine_func_002c583c",
    0x002C584C: "func_002c584c",
    0x002C586C: "engine_func_002c586c",
    0x002C58CC: "script_vm_func_002c58cc",
    0x002C5918: "camp_func_002c5918",
    0x002C5948: "ui_func_002c5948",
    0x002C5978: "engine_func_002c5978",
    0x002C59B8: "AsdSequence_func_002c59b8",
    0x002C5A6C: "script_vm_func_002c5a6c",
    0x002C5AB8: "engine_func_002c5ab8",
    0x002C5B04: "AsdTMTexTable_func_002c5b04",
    0x002C5D90: "AsdGxCommandList_func_002c5d90",
    0x002C5E10: "script_vm_func_002c5e10",
    0x002C5E20: "script_vm_func_002c5e20",
    0x002C5E3C: "engine_func_002c5e3c",
    0x002C5F58: "ui_func_002c5f58",
    0x002C5F7C: "ui_func_002c5f7c",
    0x002C5FA4: "battle_func_002c5fa4",
    0x002C5FBC: "engine_func_002c5fbc",
}
NAME_TO_ADDR = {name: addr for addr, name in CALLEE_NAMES.items()}

FLOAT_SCALAR_ADDRS = {
    0x00103760: FLOAT_SLOTS_ADDR + 0x00,
    0x001035D4: FLOAT_SLOTS_ADDR + 0x04,
    0x00103754: FLOAT_SLOTS_ADDR + 0x08,
    0x0010428C: FLOAT_SLOTS_ADDR + 0x0C,
    0x00105C44: FLOAT_SLOTS_ADDR + 0x10,
    0x002C5E20: FLOAT_SLOTS_ADDR + 0x14,
}


@dataclass(frozen=True)
class Scenario:
    label: str
    max_frames: int
    e4c_ret: int
    db0_nonnull: bool
    rect_nonnull: bool
    rect_flags: int
    rect_vals: tuple[float, float, float]
    ui_desc_alt_ret: bool
    tick_cal_raw: int
    overlay_flag: int
    init_timer_enabled: int
    init_timer_10: int
    init_mode_latch: int
    init_stereo_counter: int
    tick_pairs: tuple[tuple[int, int], ...]
    fps: float
    render_ready_ret: int
    stereo_ret: int
    timer_disable_on_5914: bool
    ui_74dc_ret: int
    sound_entry_nonnull: int
    shutdown_dd4_ret: int
    flags_4184_4194_5070: tuple[int, int, int]
    df4_ret: int
    mode_5194: int
    ret_541c: int
    ret_57b4: int
    ret_57a4: int


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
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
    rodata = bytearray(b"".join(rodata_chunks))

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

    def resolve_target(s_name: str, s_val: int, s_shndx: int) -> int:
        sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
        if sec_name == ".text" or s_name == ".text":
            return target_addr + s_val
        if s_shndx in rodata_map:
            return rodata_addr + rodata_map[s_shndx] + s_val
        if s_name in NAME_TO_ADDR:
            return NAME_TO_ADDR[s_name]
        if s_name in ("__aeabi_memclr", "__aeabi_memclr4", "__aeabi_memclr8"):
            return MEMCLR_ADDR
        raise ValueError(f"unresolved symbol {s_name!r} (shndx={s_shndx})")

    for sec in sections:
        if sec[1] != 9:  # SHT_REL
            continue
        target_sec_name = sh_name(sections[sec[7]][0]) if sec[7] < len(sections) else ""
        if target_sec_name == ".text":
            buf, base_addr = mutable, target_addr
        elif sec[7] in rodata_map:
            buf, base_addr = rodata, rodata_addr + rodata_map[sec[7]]
        else:
            continue

        for i in range(sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, sec[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
            sym_base = resolve_target(s_name, s_val, s_shndx)
            buf_off = (rodata_map[sec[7]] + r_off) if sec[7] in rodata_map else r_off
            if r_type == 2:  # R_ARM_ABS32
                addend = struct.unpack_from("<I", buf, buf_off)[0]
                struct.pack_into("<I", buf, buf_off, (sym_base + addend) & 0xFFFFFFFF)
            elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                word = struct.unpack_from("<I", buf, buf_off)[0]
                pc = base_addr + r_off + 8
                imm24 = ((sym_base - pc) >> 2) & 0xFFFFFF
                struct.pack_into("<I", buf, buf_off, (word & 0xFF000000) | imm24)
            else:
                raise ValueError(f"unsupported reloc type {r_type} for {s_name}")

    return bytes(mutable), bytes(rodata)


def compile_candidate(source_path: Path = SOURCE) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"compile failed:\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(
            obj, "h18_00101308_candidate", INJECT_ADDR, RODATA_ADDR
        )
        return code, rodata, {
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }


def read_cstr(uc: unicorn.Uc, addr: int, max_len: int = 128) -> str:
    if addr == 0:
        return "<NULL>"
    raw = bytes(uc.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)

    code_map_size = max(MIN_CODE_MAP_END - CODE_BASE, (len(image) + 0xFFF) & ~0xFFF)
    uc.mem_map(CODE_BASE, code_map_size)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(MEMCLR_ADDR, BX_LR_ARM)
    uc.mem_write(HOLDER_GET_STUB, BX_LR_ARM)

    for addr in CALLEE_NAMES:
        if addr == 0x002C5F58 and cand_code is None:
            uc.mem_write(addr, BX_LR_THUMB)
        else:
            uc.mem_write(addr, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    # Enable VFPv2/v3
    cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    # Initialize pinned globals
    uc.mem_write(G_CRT_MAIN_STATE, b"\x00" * 0x30)
    uc.mem_write(G_CRT_MAIN_STATE + 0x04, struct.pack("<B", scenario.init_timer_enabled))
    uc.mem_write(G_CRT_MAIN_STATE + 0x02, struct.pack("<B", scenario.init_mode_latch))
    uc.mem_write(G_CRT_MAIN_STATE + 0x10, struct.pack("<I", scenario.init_timer_10))
    uc.mem_write(G_CRT_MAIN_STATE + 0x1C, struct.pack("<I", scenario.init_stereo_counter))
    uc.mem_write(G_CRT_OVERLAY_FLAG, struct.pack("<B", scenario.overlay_flag))
    uc.mem_write(G_CRT_MODE_CONTEXT, struct.pack("<I", MODE_CTX_BUF))
    uc.mem_write(G_RENDER_REGISTER_BASE, struct.pack("<I", RENDER_REG_BUF))

    # Initialize scene holder / rect
    uc.mem_write(SCENE_OBJ_ADDR + 0x260, struct.pack("<I", HOLDER_ADDR))
    uc.mem_write(HOLDER_ADDR, struct.pack("<I", HOLDER_VTABLE_ADDR))
    uc.mem_write(HOLDER_VTABLE_ADDR + 0x10, struct.pack("<I", HOLDER_GET_STUB))
    uc.mem_write(RECT_ADDR, struct.pack("<I", scenario.rect_flags))
    uc.mem_write(RECT_ADDR + 0x0C, struct.pack("<f", scenario.rect_vals[0]))
    uc.mem_write(RECT_ADDR + 0x14, struct.pack("<f", scenario.rect_vals[1]))
    uc.mem_write(RECT_ADDR + 0x18, struct.pack("<f", scenario.rect_vals[2]))

    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)

    trace: list[tuple[Any, ...]] = []
    svc_calls: list[tuple[int, int]] = []
    state_vars = {"frame": 0, "tick_seq": 0, "gx_calls": 0}

    def hook_intr(_uc: unicorn.Uc, intno: int, _user: Any) -> None:
        if intno != 2:
            raise RuntimeError(f"unexpected interrupt {intno}")
        pc = _uc.reg_read(A.UC_ARM_REG_PC)
        insn = struct.unpack("<I", _uc.mem_read(pc - 4, 4))[0]
        svc_num = insn & 0xFFFFFF
        if svc_num != 0x28:
            raise RuntimeError(f"unexpected svc #{svc_num:#x}")
        idx = state_vars["tick_seq"] // 2
        pair = scenario.tick_pairs[idx % len(scenario.tick_pairs)]
        tick = pair[state_vars["tick_seq"] % 2]
        state_vars["tick_seq"] += 1
        svc_calls.append((svc_num, tick))
        _uc.reg_write(A.UC_ARM_REG_R0, tick & 0xFFFFFFFF)
        _uc.reg_write(A.UC_ARM_REG_R1, (tick >> 32) & 0xFFFFFFFF)

    def hook_memclr(_uc: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        dst = _uc.reg_read(A.UC_ARM_REG_R0)
        n = _uc.reg_read(A.UC_ARM_REG_R1)
        _uc.mem_write(dst, b"\x00" * n)

    def hook_holder_get(_uc: unicorn.Uc, _addr: int, _size: int, _user: Any) -> None:
        _uc.reg_write(A.UC_ARM_REG_R0, RECT_ADDR if scenario.rect_nonnull else 0)

    def hook_callee(_uc: unicorn.Uc, addr: int, _size: int, _user: Any) -> None:
        name = CALLEE_NAMES[addr]
        r0 = _uc.reg_read(A.UC_ARM_REG_R0)
        r1 = _uc.reg_read(A.UC_ARM_REG_R1)
        r2 = _uc.reg_read(A.UC_ARM_REG_R2)
        r3 = _uc.reg_read(A.UC_ARM_REG_R3)

        if addr == 0x0010B578:  # engine_func_0010b578 (top of main_loop)
            state_vars["frame"] += 1
            if state_vars["frame"] > scenario.max_frames:
                _uc.emu_stop()
                return
            trace.append((name,))
            return

        if addr == 0x002C5978:  # AsdTask_CreateCalc (23 draw tasks)
            sp = _uc.reg_read(A.UC_ARM_REG_SP)
            cb, a5, a6 = struct.unpack("<III", _uc.mem_read(sp, 12))
            trace.append((name, read_cstr(_uc, r0), r1, r2, r3, cb, a5, a6))
            return

        if addr == 0x002C5E3C:  # default shader string
            trace.append((name, read_cstr(_uc, r0), r1, r2, r3))
            return

        if addr == 0x00105080:  # tex table string
            trace.append((name, read_cstr(_uc, r0)))
            return

        if addr == 0x00105460:  # battle_func_00105460(block[11])
            words = struct.unpack("<11I", _uc.mem_read(r0, 44))
            trace.append((name, words))
            return

        if addr == 0x001051F8:  # engine_func_001051f8(desc[10])
            words = struct.unpack("<10I", _uc.mem_read(r0, 40))
            trace.append((name, words))
            return

        if addr == 0x002C5F58:  # ui_func_002c5f58(dst, table, size, count)
            _uc.mem_write(r0, b"\x00" * 0x80)
            ret = UI_DESC_ALT_ADDR if scenario.ui_desc_alt_ret else r0
            if scenario.ui_desc_alt_ret:
                _uc.mem_write(ret, b"\x00" * 0x8C)
            trace.append((name, r1, r2, r3, scenario.ui_desc_alt_ret))
            _uc.reg_write(A.UC_ARM_REG_R0, ret)
            return

        if addr == 0x001059B4:  # engine_func_001059b4(object)
            w80, h84, w88 = struct.unpack("<IHI", _uc.mem_read(r0 + 0x80, 10))
            alt = (0, 0, 0)
            if scenario.ui_desc_alt_ret:
                alt = struct.unpack("<IHI", _uc.mem_read(UI_DESC_ALT_ADDR + 0x80, 10))
            trace.append((name, w80, h84, w88, alt))
            return

        if addr in (0x00105DB4, 0x001069BC):  # VFP s0..s3
            s0 = _uc.reg_read(A.UC_ARM_REG_S0)
            s1 = _uc.reg_read(A.UC_ARM_REG_S1)
            s2 = _uc.reg_read(A.UC_ARM_REG_S2)
            s3 = _uc.reg_read(A.UC_ARM_REG_S3)
            trace.append((name, r0, s0, s1, s2, s3))
            return

        if addr in FLOAT_SCALAR_ADDRS:
            slot = FLOAT_SCALAR_ADDRS[addr]
            trace.append((name,))
            _uc.reg_write(A.UC_ARM_REG_R0, slot)
            return

        if addr == 0x002C586C:  # engine_func_002c586c(tick_out)
            _uc.mem_write(r0, struct.pack("<I", scenario.tick_cal_raw))
            trace.append((name, scenario.tick_cal_raw))
            _uc.reg_write(A.UC_ARM_REG_R0, 0xDEAD0001)  # dummy return to verify [tick_out] is used
            return

        if addr == 0x00103DE4:  # u64 argument
            trace.append((name, r0, r1))
            return

        if addr == 0x00105DA4:  # returns f32 fps in s0
            trace.append((name,))
            _uc.reg_write(A.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", scenario.fps))[0])
            return

        if addr == 0x00105914:  # optionally clears timer_enabled
            if scenario.timer_disable_on_5914:
                _uc.mem_write(G_CRT_MAIN_STATE + 0x04, b"\x00")
            trace.append((name,))
            return

        ret_map = {
            0x0010DB6C: 0x11223344,
            0x00103E4C: scenario.e4c_ret & 0xFFFFFFFF,
            0x002C5FA4: 0xAABB0001,
            0x002C5F7C: 0xAABB0002,
            0x00104DB0: 0x12340000 if scenario.db0_nonnull else 0,
            0x002C5E10: SCENE_OBJ_ADDR,
            0x002C5D90: GX_LIST_0 if state_vars["gx_calls"] == 0 else GX_LIST_1,
            0x00103744: scenario.render_ready_ret,
            0x001076A0: scenario.stereo_ret,
            0x001074DC: scenario.ui_74dc_ret,
            0x002C583C: SOUND_ENTRY_ADDR if scenario.sound_entry_nonnull else 0,
            0x00103DD4: scenario.shutdown_dd4_ret,
            0x00104184: scenario.flags_4184_4194_5070[0],
            0x00104194: scenario.flags_4184_4194_5070[1],
            0x00105070: scenario.flags_4184_4194_5070[2],
            0x00103DF4: scenario.df4_ret,
            0x00105194: scenario.mode_5194,
            0x0010541C: scenario.ret_541c,
            0x002C57B4: scenario.ret_57b4,
            0x002C57A4: scenario.ret_57a4,
        }
        if addr == 0x002C5D90:
            state_vars["gx_calls"] += 1

        if addr in (
            0x00105E2C, 0x0010376C, 0x00106DB4, 0x00105DDC, 0x00105DCC,
            0x001042C8, 0x00102E80, 0x00104DCC, 0x00103EF8, 0x00104DE8,
            0x00105DF4, 0x00105C50, 0x00104378, 0x00102DC4, 0x002C5948,
            0x002C5918, 0x002C58CC, 0x00103CBC, 0x00103FB0, 0x001074DC,
            0x00102F18, 0x00105848, 0x002C583C, 0x002C5820, 0x002C57FC,
            0x002C57C4, 0x002C5624,
        ):
            trace.append((name, r0))
        elif addr in (
            0x001076D8, 0x0010495C, 0x002C5B04, 0x002C5AB8, 0x002C584C,
            0x00105E3C, 0x002C5F7C,
        ):
            trace.append((name, r0, r1))
        elif addr in (0x002C5FA4, 0x002C59B8, 0x002C5644):
            trace.append((name, r0, r1, r2))
        elif addr == 0x00103FF8:
            trace.append((name, r0, r1, r2, r3))
        else:
            trace.append((name,))

        if addr in ret_map:
            _uc.reg_write(A.UC_ARM_REG_R0, ret_map[addr])

    uc.hook_add(unicorn.UC_HOOK_INTR, hook_intr)
    uc.hook_add(unicorn.UC_HOOK_CODE, hook_memclr, begin=MEMCLR_ADDR, end=MEMCLR_ADDR)
    uc.hook_add(unicorn.UC_HOOK_CODE, hook_holder_get, begin=HOLDER_GET_STUB, end=HOLDER_GET_STUB)
    for addr in CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_callee, begin=addr, end=addr)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, 0, timeout=10_000_000, count=200_000)

    return {
        "trace": trace,
        "svc_calls": svc_calls,
        "crt_main_state": bytes(uc.mem_read(G_CRT_MAIN_STATE, 0x30)).hex(),
        "render_regs": [
            struct.unpack("<I", uc.mem_read(RENDER_REG_BUF + off, 4))[0]
            for off in (0x136C, 0x1378, 0x1384)
        ],
        "float_slots": bytes(uc.mem_read(FLOAT_SLOTS_ADDR, 24)).hex(),
        "rect_bytes": bytes(uc.mem_read(RECT_ADDR, 0x20)).hex(),
        "overlay_flag": bytes(uc.mem_read(G_CRT_OVERLAY_FLAG, 1)).hex(),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["trace"] == b["trace"]
        and a["svc_calls"] == b["svc_calls"]
        and a["crt_main_state"] == b["crt_main_state"]
        and a["render_regs"] == b["render_regs"]
        and a["float_slots"] == b["float_slots"]
        and a["rect_bytes"] == b["rect_bytes"]
        and a["overlay_flag"] == b["overlay_flag"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(
            label="init_e4c_zero_rect_active_stereo_timer_mode1",
            max_frames=2,
            e4c_ret=0,
            db0_nonnull=True,
            rect_nonnull=True,
            rect_flags=0x40000001,
            rect_vals=(1.6, 10.0, -4.0),
            ui_desc_alt_ret=False,
            tick_cal_raw=268,
            overlay_flag=0,
            init_timer_enabled=1,
            init_timer_10=0x1E,
            init_mode_latch=0,
            init_stereo_counter=1,
            tick_pairs=((1000, 269111), (300000, 569111), (600000, 600000)),
            fps=60.0,
            render_ready_ret=1,
            stereo_ret=1,
            timer_disable_on_5914=False,
            ui_74dc_ret=1,
            sound_entry_nonnull=0,
            shutdown_dd4_ret=1,
            flags_4184_4194_5070=(1, 1, 1),
            df4_ret=2,
            mode_5194=1,
            ret_541c=1,
            ret_57b4=0,
            ret_57a4=0,
        ),
        Scenario(
            label="init_e4c_neg1_alt_desc_nonstereo_high_load_mode3_shutdown",
            max_frames=2,
            e4c_ret=-1,
            db0_nonnull=True,
            rect_nonnull=True,
            rect_flags=0x00000001,
            rect_vals=(1.2, 2.0, 3.0),
            ui_desc_alt_ret=True,
            tick_cal_raw=5000,
            overlay_flag=1,
            init_timer_enabled=0,
            init_timer_10=0,
            init_mode_latch=0,
            init_stereo_counter=2,
            tick_pairs=((10000, 268112856), (300000000, 300001000), (400000000, 400000000)),
            fps=30.0,
            render_ready_ret=0,
            stereo_ret=0,
            timer_disable_on_5914=False,
            ui_74dc_ret=0,
            sound_entry_nonnull=1,
            shutdown_dd4_ret=1,
            flags_4184_4194_5070=(1, 0, 1),
            df4_ret=2,
            mode_5194=3,
            ret_541c=1,
            ret_57b4=1,
            ret_57a4=0,
        ),
        Scenario(
            label="mode3_latched_neg_tick_delta_57a4_shutdown",
            max_frames=2,
            e4c_ret=1,
            db0_nonnull=False,
            rect_nonnull=False,
            rect_flags=0,
            rect_vals=(1.0, 0.0, 0.0),
            ui_desc_alt_ret=False,
            tick_cal_raw=1024,
            overlay_flag=1,
            init_timer_enabled=1,
            init_timer_10=5,
            init_mode_latch=1,
            init_stereo_counter=0,
            tick_pairs=((500000, 100000), (600000, 610000), (700000, 700000)),
            fps=60.0,
            render_ready_ret=1,
            stereo_ret=1,
            timer_disable_on_5914=True,
            ui_74dc_ret=0,
            sound_entry_nonnull=0,
            shutdown_dd4_ret=0,
            flags_4184_4194_5070=(0, 1, 0),
            df4_ret=0,
            mode_5194=3,
            ret_541c=1,
            ret_57b4=0,
            ret_57a4=1,
        ),
        Scenario(
            label="mode3_latch0_continue_541c_zero",
            max_frames=2,
            e4c_ret=2,
            db0_nonnull=True,
            rect_nonnull=False,
            rect_flags=0x40000000,
            rect_vals=(1.0, 0.0, 0.0),
            ui_desc_alt_ret=False,
            tick_cal_raw=0,
            overlay_flag=1,
            init_timer_enabled=0,
            init_timer_10=0,
            init_mode_latch=0,
            init_stereo_counter=0,
            tick_pairs=((100, 50000), (100000, 150000), (200000, 200000)),
            fps=60.0,
            render_ready_ret=1,
            stereo_ret=0,
            timer_disable_on_5914=False,
            ui_74dc_ret=0,
            sound_entry_nonnull=0,
            shutdown_dd4_ret=0,
            flags_4184_4194_5070=(0, 0, 0),
            df4_ret=1,
            mode_5194=3,
            ret_541c=0,
            ret_57b4=0,
            ret_57a4=0,
        ),
    ]
    for i in range(extra_cases):
        t0 = rng.randint(0, 100000)
        dt = rng.choice([-5000, 0, 1000, 268112, 50000000])
        scenarios.append(
            Scenario(
                label=f"random_{i}",
                max_frames=2,
                e4c_ret=rng.choice([-1, 0, 1]),
                db0_nonnull=rng.choice([False, True]),
                rect_nonnull=rng.choice([False, True]),
                rect_flags=rng.choice([0, 0x40000000]),
                rect_vals=(1.5, rng.uniform(-5.0, 5.0), rng.uniform(-5.0, 5.0)),
                ui_desc_alt_ret=rng.choice([False, True]),
                tick_cal_raw=rng.randint(0, 10000),
                overlay_flag=rng.randint(0, 1),
                init_timer_enabled=rng.randint(0, 1),
                init_timer_10=rng.choice([0, 0x1D, 0x1E, 0x25]),
                init_mode_latch=rng.randint(0, 1),
                init_stereo_counter=rng.randint(0, 2),
                tick_pairs=((t0, max(0, t0 + dt)), (t0 + 100000, t0 + 200000), (t0 + 300000, t0 + 300000)),
                fps=rng.choice([30.0, 60.0]),
                render_ready_ret=rng.randint(0, 1),
                stereo_ret=rng.randint(0, 1),
                timer_disable_on_5914=rng.choice([False, True]),
                ui_74dc_ret=rng.randint(0, 1),
                sound_entry_nonnull=rng.randint(0, 1),
                shutdown_dd4_ret=rng.randint(0, 1),
                flags_4184_4194_5070=(rng.randint(0, 1), rng.randint(0, 1), rng.randint(0, 1)),
                df4_ret=rng.choice([0, 1, 2]),
                mode_5194=rng.choice([0, 1, 2, 3]),
                ret_541c=rng.randint(0, 1),
                ret_57b4=rng.randint(0, 1),
                ret_57a4=rng.randint(0, 1),
            )
        )
    return scenarios


def run(
    image_path: Path = DEFAULT_IMAGE,
    output: Path = DEFAULT_OUTPUT,
    seed: int = 18,
    cases: int = 2,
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

        parity_ok = states_equal(orig, cand)
        svc_ok = len(orig["svc_calls"]) > 0 and orig["svc_calls"] == cand["svc_calls"]
        passed = parity_ok and svc_ok
        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "parity_ok": parity_ok,
                "svc_ok": svc_ok,
                "svc_count": len(orig["svc_calls"]),
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_e4c_condition",
            "if (engine_func_00103e4c() == 0) {",
            "if (engine_func_00103e4c() <= 0) {",
            scenarios[1],
        ),
        (
            "wrong_draw_task_priority",
            'CreateDrawTask("Draw1EplL", 0x75u, 0x00106130u);',
            'CreateDrawTask("Draw1EplL", 0x76u, 0x00106130u);',
            scenarios[0],
        ),
        (
            "wrong_tick_cal_scale",
            "const u64 scaled = static_cast<u64>(tick_out[0]) * 1000000ULL;",
            "const u64 scaled = static_cast<u64>(tick_out[0]) * 1000ULL;",
            scenarios[0],
        ),
        (
            "wrong_tick_ns_magic",
            "const u32 b_hi = 3u;",
            "const u32 b_hi = 2u;",
            scenarios[1],
        ),
        (
            "wrong_mode_latch_fade",
            "state.fade_14 = 0x58u;",
            "state.fade_14 = 0x50u;",
            scenarios[0],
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
            "reason": "crt_func_00101308 is [[noreturn]] called once from __start+0x1c (0x0010001C); all 128 external callees, svc #0x28, 23 AsdTask_CreateCalc registrations, and pinned .data/.bss globals are traced and compared.",
        },
        "limitations": [
            "All 128 external callees are stubbed at their code.bin VAs with deterministic memory/return effects and argument/VFP/struct tracing; svc #0x28 is handled via UC_HOOK_INTR.",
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
    parser.add_argument("--cases", type=int, default=2)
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
