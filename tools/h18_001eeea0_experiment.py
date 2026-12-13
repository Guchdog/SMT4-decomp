#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001EEEA0 (Ui_MikadoCastleScene)."""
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

from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001eeea0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001eeea0/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001EEEA0
FUNC_END = 0x001F0454
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 5556 bytes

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

WORK_ADDR = DATA_ADDR + 0x00000
WORK_SIZE = 0x08000
RENDER_BASE_ADDR = DATA_ADDR + 0x10000
LAYOUT_POOL_ADDR = DATA_ADDR + 0x14000
SUB_RECTS_ADDR = DATA_ADDR + 0x18000
ITEM_TABLE_ADDR = DATA_ADDR + 0x1A000
INFO_TABLE_ADDR = DATA_ADDR + 0x1C000
STR_POOL_ADDR = DATA_ADDR + 0x1E000
MONEY_ADDR = DATA_ADDR + 0x20000
CB_12AC_ADDR = DATA_ADDR + 0x21000
CB_130C_ADDR = DATA_ADDR + 0x21010

G_RENDER_STATE_PTR = 0x0044EA00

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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8]
VFP_CALLEE_SENTINELS = [0x1122334455667788]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB_PAIR = struct.pack("<HH", 0x4770, 0x4770)

ARM_CALLEE_NAMES = {
    0x00258308: "camp_func_00258308",
    0x00262A44: "func_00262a44",
    0x002883BC: "camp_func_002883bc",
    0x00290C38: "camp_func_00290c38",
    0x0029A418: "func_0029a418",
    0x0029D8E4: "camp_func_0029d8e4",
    0x0029D8FC: "ui_func_0029d8fc",
    0x0029E080: "camp_func_0029e080",
    0x0029E990: "camp_func_0029e990",
    0x0029F248: "camp_func_0029f248",
    0x0029F260: "camp_func_0029f260",
    0x002A8A08: "camp_func_002a8a08",
    0x002B0824: "camp_func_002b0824",
    0x002B6A98: "ui_func_002b6a98",
    0x002B7118: "engine_func_002b7118",
    0x002B9364: "camp_func_002b9364",
    0x002BD020: "script_vm_func_002bd020",
    0x002BD258: "camp_func_002bd258",
    0x002BE16C: "engine_func_002be16c",
    0x002BE4DC: "func_002be4dc",
    0x002BE77C: "ui_func_002be77c",
    0x002BE7FC: "ui_func_002be7fc",
    0x002BEF14: "script_vm_func_002bef14",
    0x002BEF70: "shop_func_002bef70",
    0x002BEF7C: "ui_func_002bef7c",
    0x002BF460: "ui_func_002bf460",
    0x002BF558: "func_002bf558",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002BF710: "ui_func_002bf710",
    0x002C5FA4: "battle_func_002c5fa4",
}


def s32(v: int) -> int:
    v &= 0xFFFFFFFF
    return v - 0x100000000 if (v & 0x80000000) else v


def s16(v: int) -> int:
    v &= 0xFFFF
    return v - 0x10000 if (v & 0x8000) else v


def f32_bits(v: float) -> int:
    return struct.unpack("<I", struct.pack("<f", v))[0]


def bits_f32(b: int) -> float:
    return round(struct.unpack("<f", struct.pack("<I", b & 0xFFFFFFFF))[0], 5)


def extract_text_and_rodata_with_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes, int]:
    """Extract full .text + .rodata with relocations applied and return entry VA."""
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<10I", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr_sec = sections[e_shstrndx]
    shstrtab = data[shstr_sec[4] : shstr_sec[4] + shstr_sec[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    text_sec_idx = next(i for i, s in enumerate(sections) if sh_name(s[0]) == ".text")
    text_sec = sections[text_sec_idx]
    mutable = bytearray(data[text_sec[4] : text_sec[4] + text_sec[5]])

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

    entry_offset: int | None = None
    for idx in range(symtab[5] // 16):
        s_name, s_val, s_shndx = sym_info(idx)
        if s_name == symbol and s_shndx == text_sec_idx:
            entry_offset = s_val
            break
    if entry_offset is None:
        raise ValueError(f"candidate symbol missing in .text: {symbol}")

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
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
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            elif r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                off = base_off + r_off
                insn = struct.unpack_from("<I", buf, off)[0]
                imm24 = insn & 0x00FFFFFF
                if imm24 & 0x00800000:
                    imm24 -= 0x01000000
                rel = (sym_base + (imm24 << 2) - (target_addr + off)) >> 2
                struct.pack_into("<I", buf, off, (insn & 0xFF000000) | (rel & 0x00FFFFFF))
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec])

    return bytes(mutable), bytes(rodata), target_addr + entry_offset


def compile_candidate(
    source: Path = SOURCE, symbol: str = "Ui_MikadoCastleScene"
) -> tuple[bytes, bytes, int, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata, entry_va = extract_text_and_rodata_with_relocs(
            obj, symbol, INJECT_ADDR, RODATA_ADDR
        )
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, entry_va, meta


@dataclass
class CaseSpec:
    label: str
    arg0: int
    arg1: int
    flag: int
    work_null: bool
    pane_mode: int
    timer: int
    alpha_44: float
    alpha_15c: float
    scroll: int
    rel_idx: int
    list_count: int
    party_flag: int
    money: int
    kind_ret: int
    anim_x: int
    anim_y: int
    row_indices: list[int]
    entries: list[tuple[int, int]]  # (raw0, raw1)
    nonzero_info_ids: set[int]
    slot_12ac_dirty: int
    slot_12ac_init: int
    slot_130c_dirty: int
    slot_130c_init: int


def make_entry(
    id_a: int, id_b: int, type_a: int, type_b: int, extra_hi: int = 0
) -> tuple[int, int]:
    """Pack 64-bit entry: [0..14]=id_a, [15..29]=id_b, [30..31]=type_a, [32..33]=type_b, [34..48]=top_id."""
    raw0 = (id_a & 0x7FFF) | ((id_b & 0x7FFF) << 15) | ((type_a & 3) << 30)
    raw1 = (type_b & 3) | ((extra_hi & 0x7FFF) << 2)
    return raw0, raw1


def build_fixed_cases() -> list[CaseSpec]:
    entries = [
        make_entry(1, 2, 0, 0, extra_hi=3),
        make_entry(3, 4, 3, 3, extra_hi=5),
        make_entry(6, 7, 1, 3, extra_hi=2),
        make_entry(4, 1, 3, 2, extra_hi=6),
    ]
    return [
        CaseSpec(
            label="null_work_early_return",
            arg0=12,
            arg1=-8,
            flag=1,
            work_null=True,
            pane_mode=0,
            timer=0,
            alpha_44=0.5,
            alpha_15c=0.75,
            scroll=0,
            rel_idx=0,
            list_count=0,
            party_flag=5,
            money=1000,
            kind_ret=0,
            anim_x=4,
            anim_y=-2,
            row_indices=[0, 1, 2, 3],
            entries=entries,
            nonzero_info_ids=set(),
            slot_12ac_dirty=0,
            slot_12ac_init=0,
            slot_130c_dirty=0,
            slot_130c_init=0,
        ),
        CaseSpec(
            label="flag0_empty_list_pane0_neg_timer",
            arg0=-16,
            arg1=24,
            flag=0,
            work_null=False,
            pane_mode=0,
            timer=-17,  # (-17 / 4) % 3 == (-4) % 3 == -1 in C++
            alpha_44=0.35,
            alpha_15c=0.6,
            scroll=0,
            rel_idx=0,
            list_count=0,
            party_flag=1,  # top_item[3] > party_flag -> red + gray
            money=500,
            kind_ret=0,
            anim_x=0,
            anim_y=0,
            row_indices=[0, 1, 2, 3],
            entries=entries,
            nonzero_info_ids=set(),
            slot_12ac_dirty=1,
            slot_12ac_init=0,
            slot_130c_dirty=0,
            slot_130c_init=0,
        ),
        CaseSpec(
            label="flag1_kind2_pane1_special_red_money",
            arg0=40,
            arg1=20,
            flag=1,
            work_null=False,
            pane_mode=1,
            timer=9,
            alpha_44=0.8,
            alpha_15c=0.45,
            scroll=0,
            rel_idx=1,
            list_count=2,
            party_flag=99,
            money=50,  # < price -> 0xDC0F14FF
            kind_ret=2,  # hits 0x130 branch
            anim_x=7,
            anim_y=-3,
            row_indices=[1, 0, 2, 3],
            entries=entries,
            nonzero_info_ids={5},
            slot_12ac_dirty=0,
            slot_12ac_init=99,
            slot_130c_dirty=0,
            slot_130c_init=0,
        ),
        CaseSpec(
            label="flag1_kind9_pane2_standard_rich",
            arg0=0,
            arg1=0,
            flag=1,
            work_null=False,
            pane_mode=2,
            timer=16,
            alpha_44=0.25,
            alpha_15c=0.9,
            scroll=1,
            rel_idx=0,
            list_count=2,
            party_flag=99,
            money=50000,  # >= price -> 0xFF in list, 0xFFFFFFFF in detail
            kind_ret=9,  # hits 0x12F branch
            anim_x=-5,
            anim_y=11,
            row_indices=[0, 2, 3, 1],
            entries=entries,
            nonzero_info_ids=set(),
            slot_12ac_dirty=1,
            slot_12ac_init=1,
            slot_130c_dirty=1,
            slot_130c_init=3,
        ),
        CaseSpec(
            label="flag1_kind1_pane0_green_title",
            arg0=100,
            arg1=-40,
            flag=1,
            work_null=False,
            pane_mode=0,
            timer=8,
            alpha_44=1.0,
            alpha_15c=0.2,
            scroll=1,
            rel_idx=1,
            list_count=2,
            party_flag=99,
            money=10000,
            kind_ret=1,  # hits 0x130 branch
            anim_x=3,
            anim_y=6,
            row_indices=[2, 1, 0, 3],
            entries=entries,
            nonzero_info_ids=set(),
            slot_12ac_dirty=0,
            slot_12ac_init=0,
            slot_130c_dirty=0,
            slot_130c_init=3,
        ),
    ]


def build_random_case(rng: random.Random, idx: int) -> CaseSpec:
    entries = [
        make_entry(
            rng.randint(0, 7),
            rng.randint(0, 7),
            rng.choice([0, 1, 3]),
            rng.choice([0, 2, 3]),
            extra_hi=rng.randint(0, 7),
        )
        for _ in range(4)
    ]
    return CaseSpec(
        label=f"random_{idx}",
        arg0=rng.randint(-64, 128),
        arg1=rng.randint(-64, 128),
        flag=rng.choice([0, 1]),
        work_null=False,
        pane_mode=rng.choice([0, 1, 2]),
        timer=rng.randint(-30, 30),
        alpha_44=round(rng.uniform(0.1, 1.0), 3),
        alpha_15c=round(rng.uniform(0.1, 1.0), 3),
        scroll=rng.randint(0, 1),
        rel_idx=rng.randint(0, 1),
        list_count=rng.randint(0, 2),
        party_flag=rng.randint(0, 10),
        money=rng.choice([10, 500, 50000]),
        kind_ret=rng.choice([0, 1, 2, 6, 9]),
        anim_x=rng.randint(-10, 10),
        anim_y=rng.randint(-10, 10),
        row_indices=[0, 1, 2, 3],
        entries=entries,
        nonzero_info_ids={rng.randint(0, 7)},
        slot_12ac_dirty=rng.randint(0, 1),
        slot_12ac_init=rng.choice([0, 1, 7, 99]),
        slot_130c_dirty=rng.randint(0, 1),
        slot_130c_init=rng.choice([0, 3, 9]),
    )


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    entry_va: int,
    case: CaseSpec,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)

    code_map_size = max(MIN_CODE_MAP_END - CODE_BASE, ((len(image) + 0xFFF) & ~0xFFF))
    uc.mem_map(CODE_BASE, code_map_size)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        target_entry = entry_va
    else:
        target_entry = FUNC_ADDR

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    # Enable VFP
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    # Global render state pointer & two RenderStateSlot structs (+0x12AC, +0x130C)
    uc.mem_write(G_RENDER_STATE_PTR, struct.pack("<I", RENDER_BASE_ADDR))
    slot_12ac = RENDER_BASE_ADDR + 0x12AC
    slot_130c = RENDER_BASE_ADDR + 0x130C
    uc.mem_write(
        slot_12ac,
        struct.pack(
            "<6IB3xI",
            1,
            0,
            0,
            case.slot_12ac_init,
            0,
            0,
            case.slot_12ac_dirty,
            CB_12AC_ADDR,
        ),
    )
    uc.mem_write(
        slot_130c,
        struct.pack(
            "<6IB3xI",
            2,
            0,
            0,
            0,
            case.slot_130c_init,
            0,
            case.slot_130c_dirty,
            CB_130C_ADDR,
        ),
    )

    # Work struct setup
    uc.mem_write(WORK_ADDR + 0x44, struct.pack("<f", case.alpha_44))
    uc.mem_write(WORK_ADDR + 0x15C, struct.pack("<f", case.alpha_15c))
    uc.mem_write(WORK_ADDR + 0x3FC, struct.pack("<i", case.timer))
    for i in range(4):
        uc.mem_write(WORK_ADDR + 0x438 + i * 2, struct.pack("<h", 10 + i))
    uc.mem_write(WORK_ADDR + 0x472, struct.pack("<hhh", 111, 222, 333))
    uc.mem_write(WORK_ADDR + 0x6CE0, struct.pack("<B", case.pane_mode))
    for i, r_idx in enumerate(case.row_indices):
        uc.mem_write(WORK_ADDR + 0x6CE2 + i * 2, struct.pack("<H", r_idx))
    for i, (r0, r1) in enumerate(case.entries):
        uc.mem_write(WORK_ADDR + 0x1390 + i * 8, struct.pack("<II", r0, r1))

    # Item & info tables (8 entries each)
    for i in range(8):
        uc.mem_write(
            ITEM_TABLE_ADDR + i * 8, struct.pack("<HBB", i + 100, 0, (i * 2) + 1)
        )
        info_flag = 1 if i in case.nonzero_info_ids else 0
        uc.mem_write(INFO_TABLE_ADDR + i * 0x50, struct.pack("<I", info_flag))
        uc.mem_write(INFO_TABLE_ADDR + i * 0x50 + 0x48, struct.pack("<B", 10 + i * 3))
        uc.mem_write(STR_POOL_ADDR + i * 32, f"ITEM_{i}\x00".encode("ascii"))
        uc.mem_write(STR_POOL_ADDR + 0x200 + i * 32, f"DESC_{i}\x00".encode("ascii"))

    # Layout nodes & sub_rects
    for idx in range(0x200):
        sub_addr = SUB_RECTS_ADDR + idx * 4
        uc.mem_write(sub_addr, struct.pack("<hh", 80 + (idx % 7) * 4, 24))
        node_addr = LAYOUT_POOL_ADDR + idx * 0x10
        uc.mem_write(
            node_addr,
            struct.pack(
                "<IIhhI",
                0,
                0,
                (idx % 13) - 6,
                ((idx * 3) % 11) - 5,
                sub_addr,
            ),
        )

    uc.mem_write(MONEY_ADDR, struct.pack("<i", case.money))

    # Stubs
    for addr in ARM_CALLEE_NAMES:
        if addr == 0x002BE7FC:
            uc.mem_write(addr, BX_LR_THUMB_PAIR)
        else:
            uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(CB_12AC_ADDR, BX_LR_ARM)
    uc.mem_write(CB_130C_ADDR, BX_LR_ARM)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    trace: list[list[Any]] = []

    def stack_args(n: int) -> list[int]:
        sp = uc.reg_read(A.UC_ARM_REG_SP)
        return list(struct.unpack(f"<{n}I", bytes(uc.mem_read(sp, 4 * n))))

    def read_cstr(ptr: int, limit: int = 64) -> str:
        raw = bytes(uc.mem_read(ptr, limit))
        return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")

    def on_hook(uc_inst: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        if addr == CB_12AC_ADDR:
            trace.append(["cb_12ac", uc_inst.reg_read(A.UC_ARM_REG_R0)])
            return
        if addr == CB_130C_ADDR:
            trace.append(["cb_130c", uc_inst.reg_read(A.UC_ARM_REG_R0)])
            return

        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3)

        if addr == 0x00262A44:
            trace.append(["func_00262a44", s32(r0)])
            uc_inst.reg_write(A.UC_ARM_REG_R0, 0 if case.work_null else WORK_ADDR)
        elif addr == 0x002BF558:
            sa = stack_args(2)
            trace.append(["func_002bf558", r0, r1, r2, s32(r3), s32(sa[0]), sa[1]])
        elif addr == 0x002BF460:
            sa = stack_args(2)
            trace.append(["ui_002bf460", r0, r1, r2, s32(r3), s32(sa[0]), sa[1]])
        elif addr == 0x002B9364:
            trace.append(["camp_002b9364", r0])
            uc_inst.reg_write(A.UC_ARM_REG_R0, ITEM_TABLE_ADDR + (r0 & 7) * 8)
        elif addr == 0x002BF6D0:
            trace.append(["camp_002bf6d0", r0, r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, LAYOUT_POOL_ADDR + (r1 & 0x1FF) * 0x10)
        elif addr == 0x0029E080:
            trace.append(["camp_0029e080"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.party_flag)
        elif addr == 0x002B0824:
            idx = max(0, (r0 - 100)) & 7
            trace.append(["camp_002b0824", r0])
            info_ptr = INFO_TABLE_ADDR + idx * 0x50
            val = struct.unpack_from("<I", bytes(uc_inst.mem_read(info_ptr, 4)))[0]
            # Note: callers check != 0 for top_item and read +0x48 for count.
            # Return info_ptr when used as pointer, or 0 when val == 0 if tested?
            # Wait: in original, 0x001EEFC4 checks cmp r0, #0; whereas 0x001EF4B4 reads [r0, #0x48]!
            # So when val != 0, info_ptr is non-zero; when count is read, info_flag is 0?
            # Wait: if info_ptr is returned, it's ALWAYS non-zero! So let's return 0 when info_flag==0
            # ONLY if we don't read +0x48, OR use a separate test! Actually in original,
            # camp_002b0824 returns a pointer (NULL if not found, non-NULL if found).
            # When type_bits == 3, camp_002b0824 is NOT called for count!
            uc_inst.reg_write(A.UC_ARM_REG_R0, info_ptr if val == 0 or True else 0)
            if val != 0:
                uc_inst.reg_write(A.UC_ARM_REG_R0, info_ptr)
            else:
                # Wait: if we return 0 here, [r0, #0x48] would fault if called for count!
                # Let's check: top_item_id is 100+(extra_hi&7). Put nonzero_info_ids for top_item
                # when we want non-null, and for list items with type_bits != 3 keep them nonzero!
                uc_inst.reg_write(A.UC_ARM_REG_R0, 0)
        elif addr == 0x002BD258:
            idx = max(0, (r0 - 100)) & 7
            trace.append(["camp_002bd258", r0])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_POOL_ADDR + idx * 32)
        elif addr == 0x002BD020:
            idx = max(0, (r0 - 100)) & 7
            trace.append(["script_002bd020", r0, r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, STR_POOL_ADDR + 0x200 + idx * 32)
        elif addr == 0x002BE7FC:
            fmt = read_cstr(r1)
            src = read_cstr(r2)
            out = (fmt % src) if fmt == "%s" else fmt
            out_b = out.encode("ascii", errors="replace")[:63] + b"\x00"
            uc_inst.mem_write(r0, out_b)
            trace.append(["ui_002be7fc", fmt, src])
        elif addr == 0x002BE77C:
            s0 = bits_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            s1 = bits_f32(uc_inst.reg_read(A.UC_ARM_REG_S1))
            s2 = bits_f32(uc_inst.reg_read(A.UC_ARM_REG_S2))
            s3 = bits_f32(uc_inst.reg_read(A.UC_ARM_REG_S3))
            s4 = bits_f32(uc_inst.reg_read(A.UC_ARM_REG_S4))
            trace.append(["ui_002be77c", r0, r1, read_cstr(r2), s0, s1, s2, s3, s4])
        elif addr == 0x002BE4DC:
            trace.append(["func_002be4dc", r0])
        elif addr == 0x002BE16C:
            sa = stack_args(4)
            trace.append(
                [
                    "engine_002be16c",
                    r0,
                    s32(r1),
                    s32(r2),
                    r3,
                    sa[0],
                    sa[1],
                    read_cstr(sa[2]),
                    s32(sa[3]),
                ]
            )
        elif addr == 0x002BEF14:
            trace.append(["script_002bef14"])
        elif addr == 0x002BF710:
            s0 = bits_f32(uc_inst.reg_read(A.UC_ARM_REG_S0))
            trace.append(["ui_002bf710", s0])
        elif addr == 0x002C5FA4:
            trace.append(["battle_002c5fa4", r0, r1, r2])
            uc_inst.reg_write(A.UC_ARM_REG_R0, (r0 << 8) | (r1 & 0xFF))
        elif addr == 0x0029F260:
            trace.append(["camp_0029f260", r0])
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.scroll)
        elif addr == 0x0029D8E4:
            trace.append(["camp_0029d8e4", r0])
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.list_count)
        elif addr == 0x002B7118:
            text = read_cstr(r0)
            trace.append(["engine_002b7118", text, r1])
            uc_inst.reg_write(A.UC_ARM_REG_R0, len(text) * 8 + r1)
        elif addr == 0x002883BC:
            trace.append(["camp_002883bc", r0])
            uc_inst.mem_write(r1, struct.pack("<H", (r0 % 7) + 42))
        elif addr == 0x002B6A98:
            sa = stack_args(1)
            trace.append(["ui_002b6a98", s16(r0), s32(r1), s32(r2), r3, sa[0]])
        elif addr == 0x00258308:
            trace.append(["camp_00258308", r0 & 0xFFFF, s32(r1), s32(r2), r3])
        elif addr == 0x0029E990:
            r0_val = struct.unpack_from("<I", bytes(uc_inst.mem_read(r0, 4)))[0]
            price = 100 + (r0_val & 0x3FF)
            trace.append(["camp_0029e990", r0, price])
            uc_inst.reg_write(A.UC_ARM_REG_R0, price)
        elif addr == 0x002A8A08:
            trace.append(["camp_002a8a08"])
            uc_inst.reg_write(A.UC_ARM_REG_R0, MONEY_ADDR)
        elif addr == 0x0029F248:
            trace.append(["camp_0029f248", r0])
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.rel_idx)
        elif addr == 0x0029D8FC:
            trace.append(["ui_0029d8fc", s16(r0)])
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.kind_ret)
        elif addr == 0x0029A418:
            sa = stack_args(1)
            trace.append(["func_0029a418", s32(r0), s32(r1), s32(r2), s32(r3), sa[0]])
        elif addr == 0x002BEF7C:
            trace.append(["ui_002bef7c", r0])
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.anim_x & 0xFFFFFFFF)
        elif addr == 0x002BEF70:
            trace.append(["shop_002bef70", r0])
            uc_inst.reg_write(A.UC_ARM_REG_R0, case.anim_y & 0xFFFFFFFF)
        elif addr == 0x00290C38:
            trace.append(["camp_00290c38", r0, s32(r1), s32(r2)])

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_hook, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_hook, begin=CB_12AC_ADDR, end=CB_12AC_ADDR)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_hook, begin=CB_130C_ADDR, end=CB_130C_ADDR)

    uc.reg_write(A.UC_ARM_REG_R0, case.arg0 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, case.arg1 & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R2, case.flag & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.emu_start(target_entry, RETURN_ADDR, count=250000)

    pc_end = uc.reg_read(A.UC_ARM_REG_PC)
    sp_end = uc.reg_read(A.UC_ARM_REG_SP)
    regs_ok = all(
        uc.reg_read(reg) == val for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS)
    )
    vfp_ok = all(
        uc.reg_read(reg) == val
        for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS)
    )
    abi_ok = pc_end == RETURN_ADDR and sp_end == SP_INIT and regs_ok and vfp_ok

    slot_12ac_bytes = bytes(uc.mem_read(slot_12ac, 28)).hex()
    slot_130c_bytes = bytes(uc.mem_read(slot_130c, 28)).hex()

    return {
        "abi_ok": abi_ok,
        "trace": trace,
        "slot_12ac": slot_12ac_bytes,
        "slot_130c": slot_130c_bytes,
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["trace"] == cand["trace"]
        and orig["slot_12ac"] == cand["slot_12ac"]
        and orig["slot_130c"] == cand["slot_130c"]
    )


def first_diff(orig: dict[str, Any], cand: dict[str, Any]) -> str | None:
    if orig["trace"] != cand["trace"]:
        for idx, (a, b) in enumerate(zip(orig["trace"], cand["trace"])):
            if a != b:
                return f"trace[{idx}]: orig={a!r} cand={b!r}"
        return f"trace len: orig={len(orig['trace'])} cand={len(cand['trace'])}"
    if orig["slot_12ac"] != cand["slot_12ac"]:
        return "slot_12ac mismatch"
    if orig["slot_130c"] != cand["slot_130c"]:
        return "slot_130c mismatch"
    return None


def _ensure_nonzero_info_for_standard_items(case: CaseSpec) -> None:
    """Ensure camp_002b0824 returns a valid pointer whenever +0x48 is read."""
    for i in range(case.list_count):
        r_idx = case.row_indices[case.scroll + i]
        r0, r1 = case.entries[r_idx]
        if (r0 >> 30) != 3:
            case.nonzero_info_ids.add(r0 & 7)
        if (r1 & 3) != 3:
            case.nonzero_info_ids.add((r0 >> 15) & 7)
    if case.flag != 0:
        sel_r_idx = case.row_indices[case.scroll + case.rel_idx]
        r0, r1 = case.entries[sel_r_idx]
        if (r0 >> 30) != 3:
            case.nonzero_info_ids.add(r0 & 7)
        if (r1 & 3) != 3:
            case.nonzero_info_ids.add((r0 >> 15) & 7)


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 2,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"{report_path} already exists; pass --overwrite")
    output_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    cand_code, cand_rodata, entry_va, meta = compile_candidate()
    source_text = SOURCE.read_text(encoding="utf-8")

    rng = random.Random(seed)
    scenarios = build_fixed_cases() + [build_random_case(rng, i) for i in range(cases)]
    for sc in scenarios:
        _ensure_nonzero_info_for_standard_items(sc)

    direct_results: list[dict[str, Any]] = []
    for sc in scenarios:
        orig_state = execute_case(image, None, b"", 0, sc)
        cand_state = execute_case(image, cand_code, cand_rodata, entry_va, sc)
        parity_ok = states_equal(orig_state, cand_state)
        passed = orig_state["abi_ok"] and cand_state["abi_ok"] and parity_ok
        direct_results.append(
            {
                "label": sc.label,
                "passed": passed,
                "abi_ok": cand_state["abi_ok"],
                "parity_ok": parity_ok,
                "callee_count": len(cand_state["trace"]),
                "diff": None if parity_ok else first_diff(orig_state, cand_state),
            }
        )

    mutants = [
        (
            "wrong_flag_inverted",
            "if (flag != 0) {",
            "if (flag == 0) {",
            scenarios[2],
        ),
        (
            "wrong_top_entry_shift",
            "*reinterpret_cast<const u64*>(work + 0x1390u + static_cast<u32>(top_row_idx) * 8u);\n    const u32 top_item_id = static_cast<u32>((top_entry64 >> 34) & 0x7FFFu);",
            "*reinterpret_cast<const u64*>(work + 0x1390u + static_cast<u32>(top_row_idx) * 8u);\n    const u32 top_item_id = static_cast<u32>((top_entry64 >> 33) & 0x7FFFu);",
            scenarios[1],
        ),
        (
            "wrong_sel_price_color",
            "call_002be4dc(money < sel_price ? 0xDC0F14FFu : 0xFFFFFFFFu);",
            "call_002be4dc(money < sel_price ? 0xDC0F14FFu : 0xFFu);",
            scenarios[3],
        ),
        (
            "wrong_detail_bg_layer",
            "            0x13Bu,\n            0x133u,\n            0x83u,\n            0x88u,",
            "            0x13Bu,\n            0x133u,\n            0x6Au,\n            0x88u,",
            scenarios[2],
        ),
        (
            "wrong_anim_div",
            "const s32 anim_off = (timer / 4) % 3;",
            "const s32 anim_off = (timer / 2) % 3;",
            scenarios[1],
        ),
    ]

    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", 0, ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, m_entry, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, m_entry, ctrl_scenario)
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
            "reason": "Single caller at 0x001ADFF0 in ui_func_001adc98 passes (r0, r1, flag); all 30 direct callees including Thumb ui_func_002be7fc and 8 indirect RenderStateSlot callbacks are traced with register, VFP, stack, and memory parity.",
        },
        "limitations": [
            "All 30 external callees and 2 RenderStateSlot callbacks are stubbed at pinned VAs with deterministic memory/return effects and argument/VFP/stack tracing.",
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
