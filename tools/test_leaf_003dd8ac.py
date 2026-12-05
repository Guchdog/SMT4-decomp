#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_003dd8ac (0x003dd8ac)."""

from __future__ import annotations

import pathlib
import struct
import sys
import tempfile
import unittest

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, UC_PROT_ALL, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_003dd8ac"
ORIG_ADDR = 0x003DD8AC
ORIG_HALFWORDS = [
    0x4070, 0xE92D, 0x000E, 0xE351, 0x4002, 0xE1A0, 0x8B04, 0xED2D,
    0x5003, 0xE1A0, 0x8AB7, 0xED9F, 0x9A48, 0xEEB0, 0x8A48, 0xEEF0,
    0xF101, 0x379F, 0x00C6, 0xEA00, 0xD90C, 0x003D, 0xD92C, 0x003D,
    0xD94C, 0x003D, 0xD9B8, 0x003D, 0xD9D8, 0x003D, 0xD9F8, 0x003D,
    0xDA68, 0x003D, 0xDBF0, 0x003D, 0xDAD0, 0x003D, 0xDB3C, 0x003D,
    0xDBF0, 0x003D, 0xDBF0, 0x003D, 0xDBE8, 0x003D, 0xDBC8, 0x003D,
    0xF000, 0xE320, 0xD8E0, 0xEBFA, 0x2000, 0xE3A0, 0x1004, 0xE1A0,
    0x7D50, 0xEBF9, 0x8B40, 0xEEB0, 0x9A41, 0xEEB0, 0x00B0, 0xEA00,
    0xF000, 0xE320, 0xD8D8, 0xEBFA, 0x2000, 0xE3A0, 0x1004, 0xE1A0,
    0xBF41, 0xEBF9, 0x8B40, 0xEEB0, 0x9A41, 0xEEB0, 0x00A8, 0xEA00,
    0xF000, 0xE320, 0xD8D0, 0xEBFA, 0x1004, 0xE1A0, 0xF000, 0xE320,
    0x948C, 0xEBFA, 0x0000, 0xE350, 0xF000, 0xE320, 0x00A0, 0x0A00,
    0x1000, 0xE590, 0x0020, 0xE311, 0x002A, 0x1A00, 0x06FE, 0xE1D0,
    0x0000, 0xE350, 0x0034, 0x0A00, 0x0001, 0xE350, 0x0034, 0x0A00,
    0x0002, 0xE350, 0x0004, 0x0A00, 0x0003, 0xE350, 0x0094, 0x1A00,
    0x0003, 0xEA00, 0x8A80, 0xEDDF, 0x0091, 0xEA00, 0x8A7F, 0xED9F,
    0xFFFB, 0xEAFF, 0x8A7E, 0xED9F, 0xFFF9, 0xEAFF, 0xF000, 0xE320,
    0xD8B5, 0xEBFA, 0x2000, 0xE3A0, 0x1005, 0xE1A0, 0x7D25, 0xEBF9,
    0x8B40, 0xEEB0, 0x9A41, 0xEEB0, 0x0085, 0xEA00, 0xF000, 0xE320,
    0xD8AD, 0xEBFA, 0x2000, 0xE3A0, 0x1005, 0xE1A0, 0xBF16, 0xEBF9,
    0x8B40, 0xEEB0, 0x9A41, 0xEEB0, 0x007D, 0xEA00, 0xF000, 0xE320,
    0xD8A5, 0xEBFA, 0x1005, 0xE1A0, 0xF000, 0xE320, 0x9461, 0xEBFA,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0075, 0x0A00, 0x1000, 0xE590,
    0x0020, 0xE311, 0x0002, 0x0A00, 0x8A5E, 0xED9F, 0x8A61, 0xEDDF,
    0x006F, 0xEA00, 0x06FE, 0xE1D0, 0x0000, 0xE350, 0x0006, 0x0A00,
    0x0001, 0xE350, 0x0006, 0x0A00, 0x0002, 0xE350, 0xFFD6, 0x0AFF,
    0x0003, 0xE350, 0x0066, 0x1A00, 0xFFD5, 0xEAFF, 0x8A56, 0xED9F,
    0xFFCF, 0xEAFF, 0x8A55, 0xED9F, 0xFFCD, 0xEAFF, 0x0150, 0xE59F,
    0x0A54, 0xEDDF, 0x0000, 0xE590, 0x1B01, 0xE280, 0x3D16, 0xE280,
    0x0A66, 0xED91, 0x1008, 0xE893, 0x1B01, 0xE280, 0x0A60, 0xEE30,
    0x2588, 0xE590, 0x3A90, 0xEE00, 0xCA10, 0xEE01, 0x2A90, 0xEE01,
    0x1F5A, 0xE281, 0x0A80, 0xEE60, 0x1A00, 0xEE21, 0x0A80, 0xEE21,
    0x1A03, 0xECD1, 0x0AA1, 0xEE70, 0x1A02, 0xEE31, 0x0A22, 0xEE30,
    0x1A03, 0xECD0, 0x8AA1, 0xEE30, 0x8A02, 0xEE71, 0x9A22, 0xEE30,
    0x0047, 0xEA00, 0x00E8, 0xE59F, 0x0A3A, 0xEDDF, 0x0000, 0xE590,
    0x1B01, 0xE280, 0x2D16, 0xE280, 0x0A66, 0xED91, 0x1004, 0xE892,
    0x3588, 0xE590, 0x0A60, 0xEE30, 0x2A90, 0xEE00, 0x3A90, 0xEE01,
    0x1A80, 0xEE20, 0xCA90, 0xEE00, 0x1A80, 0xEE61, 0x0A80, 0xEE60,
    0x0A5A, 0xED91, 0x1B01, 0xE280, 0x1F5B, 0xE281, 0x0A00, 0xEE31,
    0x2A02, 0xEC91, 0x1AA2, 0xEE31, 0x0A82, 0xEE70, 0x1A03, 0xECD0,
    0x8A21, 0xEE30, 0x9A22, 0xEE31, 0x8A82, 0xEE70, 0x002C, 0xEA00,
    0x007C, 0xE59F, 0x0A1F, 0xEDDF, 0x0000, 0xE590, 0x1B01, 0xE280,
    0x3D16, 0xE280, 0x0A66, 0xED91, 0x1008, 0xE893, 0x2588, 0xE590,
    0x0A60, 0xEE30, 0x3A90, 0xEE00, 0x2A90, 0xEE01, 0x2A5A, 0xEDD1,
    0x1A80, 0xEE20, 0xCA90, 0xEE00, 0x2A80, 0xEE21, 0x1A5C, 0xEDD1,
    0x0A80, 0xEE60, 0x0A5B, 0xED91, 0x1A22, 0xEE31, 0x0A80, 0xEE30,
    0x0A21, 0xEE72, 0x1A03, 0xECD0, 0x8A21, 0xEE31, 0x8A02, 0xEE70,
    0x9AA2, 0xEE30, 0x0012, 0xEA00, 0x0000, 0x0000, 0x999A, 0x3F19,
    0x999A, 0x3F79, 0xCCCD, 0x403C, 0x0000, 0xBFC0, 0x6667, 0xC03E,
    0x0000, 0xBF80, 0x42C8, 0x0043, 0x0000, 0x4120, 0xF000, 0xE320,
    0xD831, 0xEBFA, 0x2001, 0xE3A0, 0x1005, 0xE1A0, 0x7CA1, 0xEBF9,
    0x8B40, 0xEEB0, 0x9A41, 0xEEB0, 0x0001, 0xEA00, 0x8A0E, 0xED1F,
    0x8A13, 0xED5F, 0x1A49, 0xEEB0, 0x0B48, 0xEEB0, 0x8B04, 0xECBD,
    0x8070, 0xE8BD,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "00293c98": 0x00293C98,
    "0023ce64": 0x0023CE64,
    "0024d648": 0x0024D648,
    "00282b94": 0x00282B94,
}

G_OBJ_PTR = 0x004342C8
CAND_BASE = 0x01000000
DATA_BASE = 0x01800000
STACK_BASE = 0x02000000


def parse_elf(elf_bytes: bytes):
    shoff = struct.unpack_from("<I", elf_bytes, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", elf_bytes, 0x2E)
    secs = []
    for i in range(shnum):
        off = shoff + i * shentsize
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info, sh_addralign, sh_entsize = struct.unpack_from(
            "<IIIIIIIIII", elf_bytes, off
        )
        secs.append((sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_entsize))

    shstr_off = secs[shstrndx][4]

    def sec_name(idx):
        n = secs[idx][0]
        end = elf_bytes.index(b"\x00", shstr_off + n)
        return elf_bytes[shstr_off + n : end].decode("ascii", "replace")

    sec_map = {sec_name(i): (i, secs[i]) for i in range(shnum)}
    sym_idx, sym_sec = sec_map[".symtab"]
    str_sec = secs[sym_sec[6]]
    str_off = str_sec[4]

    def sym_name(off):
        end = elf_bytes.index(b"\x00", str_off + off)
        return elf_bytes[str_off + off : end].decode("ascii", "replace")

    syms = []
    for j in range(sym_sec[5] // 16):
        st_name, st_value, st_size, st_info, st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", elf_bytes, sym_sec[4] + j * 16
        )
        syms.append((sym_name(st_name), st_value, st_size, st_info, st_shndx))

    return secs, sec_map, syms


def load_elf_text_and_rodata(elf_bytes: bytes):
    secs, sec_map, syms = parse_elf(elf_bytes)
    text_idx, text_sec = sec_map[".text"]
    text = bytearray(elf_bytes[text_sec[4] : text_sec[4] + text_sec[5]])

    sec_addrs = {text_idx: CAND_BASE}
    sec_bufs = {text_idx: text}
    next_data = DATA_BASE
    for name, (idx, sec) in sec_map.items():
        if idx == text_idx:
            continue
        if (sec[2] & 0x2) and sec[5] > 0:
            next_data = (next_data + 15) & ~15
            sec_addrs[idx] = next_data
            if sec[1] == 8:
                sec_bufs[idx] = bytearray(sec[5])
            else:
                sec_bufs[idx] = bytearray(elf_bytes[sec[4] : sec[4] + sec[5]])
            next_data += sec[5]

    ext_addrs = dict(STUBS)
    for rname, (ridx, rsec) in sec_map.items():
        if rsec[1] != 9:
            continue
        target_idx = None
        if rname == ".rel.text":
            target_idx = text_idx
        elif rname.startswith(".rel.") and rname[4:] in sec_map:
            target_idx = sec_map[rname[4:]][0]
        if target_idx is None or target_idx not in sec_addrs:
            continue

        buf = sec_bufs[target_idx]
        for j in range(rsec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", elf_bytes, rsec[4] + j * 8)
            rtype = r_info & 0xFF
            rsym = r_info >> 8
            sname, sval, _, _, shndx = syms[rsym]
            if sname in ext_addrs:
                target = ext_addrs[sname]
            elif shndx in sec_addrs:
                target = sec_addrs[shndx] + sval
            else:
                target = 0x00100000

            place = sec_addrs[target_idx] + r_off
            if rtype in (28, 29):
                word = struct.unpack_from("<I", buf, r_off)[0]
                imm = ((target - (place + 8)) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, r_off, (word & 0xFF000000) | imm)
            elif rtype == 2:
                addend = struct.unpack_from("<i", buf, r_off)[0]
                struct.pack_into("<I", buf, r_off, (target + addend) & 0xFFFFFFFF)
            elif rtype == 43:
                word = struct.unpack_from("<I", buf, r_off)[0]
                lo = target & 0xFFFF
                imm = ((lo & 0xF000) << 4) | (lo & 0x0FFF)
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | imm)
            elif rtype == 44:
                word = struct.unpack_from("<I", buf, r_off)[0]
                hi = (target >> 16) & 0xFFFF
                imm = ((hi & 0xF000) << 4) | (hi & 0x0FFF)
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | imm)
            elif rtype == 42:
                continue
            else:
                raise RuntimeError(f"Unsupported reloc {rtype} for {sname}")

    func_sym = [s for s in syms if s[0] == FUNC_NAME][0]
    data_chunks = [(sec_addrs[idx], bytes(buf)) for idx, buf in sec_bufs.items() if idx != text_idx]
    return CAND_BASE + func_sym[1], func_sym[2], bytes(text), data_chunks


def f32_bits(uc: Uc, reg: int) -> float:
    return struct.unpack("<f", struct.pack("<I", uc.reg_read(reg)))[0]


def write_f32(uc: Uc, reg: int, val: float) -> None:
    uc.reg_write(reg, struct.unpack("<I", struct.pack("<f", val))[0])


def run_case(entry: int, code_base: int, code_bytes: bytes, data_chunks, cfg: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00100000, 0x00500000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    uc.mem_write(code_base, code_bytes)
    for daddr, dbytes in data_chunks:
        uc.mem_write(daddr, dbytes)

    cam = 0x01900000
    uc.mem_write(G_OBJ_PTR, struct.pack("<I", cam))
    uc.mem_write(cam + 0x000, struct.pack("<fff", 1.0, 2.0, 3.0))
    uc.mem_write(cam + 0x568, struct.pack("<fff", 4.0, 5.0, 6.0))
    uc.mem_write(cam + 0x580, struct.pack("<fff", 0.5, -0.5, 1.5))
    uc.mem_write(cam + 0x598, struct.pack("<f", 12.0))

    unit_ptr = 0x01920000
    uc.mem_write(unit_ptr + 0x00, struct.pack("<I", cfg["u_flags"]))
    uc.mem_write(unit_ptr + 0x6E, struct.pack("<h", cfg["u_slot"]))

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["00293c98"]:
            call_log.append(("293c98",))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x12340000)
        elif address == STUBS["0023ce64"]:
            call_log.append(("23ce64", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2)))
            write_f32(uc_inst, UC_ARM_REG_S0, 1.25)
            write_f32(uc_inst, UC_ARM_REG_S1, 2.5)
            write_f32(uc_inst, UC_ARM_REG_S2, 3.75)
        elif address == STUBS["0024d648"]:
            call_log.append(("24d648", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1), uc_inst.reg_read(UC_ARM_REG_R2)))
            write_f32(uc_inst, UC_ARM_REG_S0, -1.25)
            write_f32(uc_inst, UC_ARM_REG_S1, -2.5)
            write_f32(uc_inst, UC_ARM_REG_S2, -3.75)
        elif address == STUBS["00282b94"]:
            call_log.append(("282b94", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, unit_ptr if cfg["u_nonnull"] else 0)

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    uc.reg_write(UC_ARM_REG_R0, 0x99)
    uc.reg_write(UC_ARM_REG_R1, cfg["mode"])
    uc.reg_write(UC_ARM_REG_R2, cfg["arg2"])
    uc.reg_write(UC_ARM_REG_R3, cfg["arg3"])

    uc.emu_start(entry, halt_addr, count=20000)
    return (
        round(f32_bits(uc, UC_ARM_REG_S0), 5),
        round(f32_bits(uc, UC_ARM_REG_S1), 5),
        round(f32_bits(uc, UC_ARM_REG_S2), 5),
        call_log,
    )


CASES = [
    {"mode": 0, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 1, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 2, "arg2": 11, "arg3": 22, "u_nonnull": False, "u_flags": 0, "u_slot": 0},
    {"mode": 2, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0x20, "u_slot": 0},
    {"mode": 2, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 2, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 1},
    {"mode": 2, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 2},
    {"mode": 2, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 3},
    {"mode": 2, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 4},
    {"mode": 3, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 4, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 5, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0x20, "u_slot": 0},
    {"mode": 5, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 2},
    {"mode": 6, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 7, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 8, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 9, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 12, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 13, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
    {"mode": 14, "arg2": 11, "arg3": 22, "u_nonnull": True, "u_flags": 0, "u_slot": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestUiFunc003dd8ac(unittest.TestCase):
    def test_differential(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        entry, _, text, data_chunks = compile_candidate(src)
        for i, cfg in enumerate(CASES):
            with self.subTest(case=i):
                orig_out = run_case(ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg)
                cand_out = run_case(entry, CAND_BASE, text, data_chunks, cfg)
                self.assertEqual(cand_out, orig_out)

    def test_negative_controls(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        base_src = src.read_text(encoding="utf-8")
        orig_all = [run_case(ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg) for cfg in CASES]

        mutants = [
            ("wrong_10f", "- 10.0f;", "- 9.0f;"),
            ("wrong_neg15", "-1.5f", "-2.5f"),
            ("wrong_295", "2.95f", "3.95f"),
            ("wrong_slot_0", "-2.975f", "-3.975f"),
            ("wrong_mode13", "fn_23ce64(fn_293c98(), arg3, 1u);", "fn_23ce64(fn_293c98(), arg3, 0u);"),
        ]
        with tempfile.TemporaryDirectory() as td:
            for name, old, new in mutants:
                self.assertIn(old, base_src, f"Missing mutant target {name}")
                mut_path = pathlib.Path(td) / f"{name}.cpp"
                mut_path.write_text(base_src.replace(old, new, 1), encoding="utf-8")
                entry, _, text, data_chunks = compile_candidate(mut_path)
                cand_all = [run_case(entry, CAND_BASE, text, data_chunks, cfg) for cfg in CASES]
                self.assertNotEqual(cand_all, orig_all, f"Mutant {name} was not caught!")


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestUiFunc003dd8ac)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
