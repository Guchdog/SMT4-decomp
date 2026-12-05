#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_003271d0 (0x003271d0)."""

from __future__ import annotations

import math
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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_003271d0"
ORIG_ADDR = 0x003271D0
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x1008, 0xE3A0, 0x4001, 0xE3A0, 0x3E2D, 0xE28F,
    0x8B08, 0xED2D, 0x2000, 0xE3A0, 0x0001, 0xE1A0, 0x9B48, 0xEBFC,
    0x3FB5, 0xE28F, 0x2000, 0xE3A0, 0x1014, 0xE3A0, 0x0008, 0xE3A0,
    0x9B43, 0xEBFC, 0x3FB5, 0xE28F, 0x2000, 0xE3A0, 0x1020, 0xE3A0,
    0x0008, 0xE3A0, 0x9B3E, 0xEBFC, 0x0005, 0xE3A0, 0x4782, 0xEBFE,
    0x82D4, 0xE59F, 0x8AB3, 0xEDDF, 0x0000, 0xE350, 0x0004, 0x1A00,
    0x0005, 0xE3A0, 0x9B56, 0xEBFC, 0x477B, 0xEBFE, 0x0000, 0xE350,
    0x0003, 0x0A00, 0x0A01, 0xED98, 0x4003, 0xE3A0, 0x0A68, 0xEE30,
    0x000F, 0xEA00, 0x0006, 0xE3A0, 0x4773, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0007, 0x1A00, 0x0006, 0xE3A0, 0x9B48, 0xEBFC,
    0xF000, 0xE320, 0xF000, 0xE320, 0x476B, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0003, 0x0A00, 0x0A01, 0xED98, 0x4003, 0xE3A0,
    0x0A28, 0xEE30, 0x0A01, 0xED88, 0x0007, 0xE3A0, 0x4762, 0xEBFE,
    0x8A96, 0xED9F, 0x0000, 0xE350, 0x0007, 0x1A00, 0x0007, 0xE3A0,
    0x9B37, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320, 0x475A, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0002, 0x0A00, 0x4002, 0xE384,
    0x8A8B, 0xEDDF, 0x000D, 0xEA00, 0x0008, 0xE3A0, 0x4752, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0007, 0x1A00, 0x0008, 0xE3A0,
    0x9B27, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320, 0x474A, 0xEBFE,
    0x0000, 0xE350, 0x8A48, 0x0EF0, 0x0000, 0x0A00, 0x4002, 0xE384,
    0xAA48, 0xEEB0, 0x9A00, 0xED98, 0x9A02, 0xEDD8, 0x9A4A, 0xEEB4,
    0xFA10, 0xEEF1, 0x0A69, 0x0EB0, 0x0A48, 0x0EB4, 0xFA10, 0x0EF1,
    0x0096, 0x0A00, 0x71CC, 0xE59F, 0x0A4A, 0xEEB0, 0x0A4A, 0xEEF0,
    0x0F41, 0xE287, 0x9A40, 0xED87, 0xBA48, 0xEEB0, 0x0A41, 0xED87,
    0x9A42, 0xEDC7, 0x0A43, 0xEDC7, 0x0A40, 0xED97, 0x0A02, 0xECD0,
    0x0A00, 0xEE20, 0x0003, 0xE3A0, 0x0AA0, 0xEE00, 0x0A01, 0xEE01,
    0xAAC0, 0xEEF1, 0x472C, 0xEBFE, 0xBA63, 0xEDDF, 0x0000, 0xE350,
    0x0007, 0x1A00, 0x0003, 0xE3A0, 0x9B01, 0xEBFC, 0xF000, 0xE320,
    0xF000, 0xE320, 0x4724, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0004, 0x0A00, 0x0AAA, 0xEE8B, 0x0A58, 0xEDDF, 0x4002, 0xE384,
    0x8A20, 0xEE20, 0x0010, 0xEA00, 0x0004, 0xE3A0, 0x471A, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0007, 0x1A00, 0x0004, 0xE3A0,
    0x9AEF, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320, 0x4712, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0003, 0x0A00, 0x0AAA, 0xEE8B,
    0x0A47, 0xEDDF, 0x4002, 0xE384, 0x8A20, 0xEE20, 0x8A4B, 0xEEB4,
    0xFA10, 0xEEF1, 0x0043, 0x0A00, 0x0A48, 0xEEB0, 0x3EBC, 0xEB03,
    0x0A4A, 0xEEB0, 0x9A40, 0xED87, 0x0F42, 0xE287, 0x1F51, 0xE287,
    0x0A41, 0xED87, 0x9A02, 0xECC0, 0x0C01, 0xE287, 0x1A40, 0xED97,
    0x2A50, 0xEDD7, 0x7A53, 0xED97, 0x6A54, 0xEDD7, 0x2A22, 0xEE61,
    0x1A02, 0xECD1, 0x1004, 0xE280, 0x5A57, 0xED97, 0x5A56, 0xEDD7,
    0x1A21, 0xEE61, 0x2A02, 0xEE21, 0x1A07, 0xEE21, 0x0A02, 0xEC91,
    0x6A55, 0xED97, 0x4A58, 0xEDD7, 0x3A5B, 0xED97, 0x2A26, 0xEE40,
    0x3A5A, 0xEDD7, 0x4A59, 0xED97, 0x1A06, 0xEE40, 0x2A25, 0xEE00,
    0x1A05, 0xEE00, 0x2AA4, 0xEE40, 0x1A84, 0xEE40, 0x2AA3, 0xEE00,
    0x1A83, 0xEE00, 0x2A00, 0xEDC0, 0x1A03, 0xED80, 0x0004, 0xE280,
    0x1A02, 0xECC0, 0x0C01, 0xE287, 0x9A40, 0xED97, 0x9A42, 0xEDD7,
    0x001E, 0xEA00, 0x5055, 0x2020, 0x2620, 0x4420, 0x574F, 0x204E,
    0x203A, 0x4548, 0x4749, 0x5448, 0x0000, 0x0000, 0x454C, 0x5446,
    0x2620, 0x5220, 0x4749, 0x5448, 0x203A, 0x4944, 0x0052, 0x0000,
    0x3152, 0x2020, 0x2620, 0x4C20, 0x2031, 0x2020, 0x203A, 0x4152,
    0x4944, 0x5355, 0x0000, 0x0000, 0x0000, 0x4120, 0x9270, 0x004D,
    0x0000, 0x0000, 0x0000, 0xC120, 0xA81C, 0x004E, 0x0000, 0x42C8,
    0xB8C2, 0x3DB2, 0xB8C2, 0xBDB2, 0x0A4A, 0xEEB0, 0x9A40, 0xED87,
    0x1F42, 0xE287, 0x0C01, 0xE287, 0x0A41, 0xED87, 0x9A02, 0xECC1,
    0x5C01, 0xE287, 0x0A42, 0xEDD7, 0x1A02, 0xEC95, 0x0A01, 0xEE21,
    0x0AA1, 0xEE01, 0x0AA0, 0xEE00, 0x0AC0, 0xEEF1, 0x0ACB, 0xEEF4,
    0xFA10, 0xEEF1, 0x0007, 0xDA00, 0x2A61, 0xEEB0, 0x1A20, 0xEEC1,
    0x0A02, 0xED95, 0x1A00, 0xEDC5, 0x1A20, 0xEE82, 0x1A01, 0xED85,
    0x2A20, 0xEE80, 0x2A02, 0xED85, 0x100C, 0xE890, 0x1068, 0xE59F,
    0x000C, 0xE590, 0x002C, 0xE581, 0x1020, 0xE281, 0x100C, 0xE881,
    0x0058, 0xE59F, 0x0A00, 0xEDD0, 0x0A02, 0xED90, 0x0001, 0xE3A0,
    0x9AA8, 0xEE00, 0x9A28, 0xEE40, 0x9A00, 0xED88, 0x9A02, 0xEDC8,
    0x6281, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320, 0x0007, 0x1A00,
    0x0001, 0xE3A0, 0x9A72, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320,
    0x6279, 0xEBFE, 0x0000, 0xE350, 0x0602, 0x0384, 0x0000, 0x0A00,
    0x0001, 0xE3C4, 0x8B08, 0xECBD, 0x81F0, 0xE8BD, 0xFE80, 0x0044,
    0xFEA0, 0x0044,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

STUB_ADDRS = {
    0x0024DF14: "fn_0024df14",
    0x0024DF94: "fn_0024df94",
    0x002B902C: "fn_002b902c",
    0x002BFFBC: "fn_002bffbc",
    0x003F6F04: "fn_003f6f04",
}

G_4D9270 = 0x004D9270
G_4EA81C = 0x004EA81C
G_44FE80 = 0x0044FE80
G_44FEA0 = 0x0044FEA0
STACK_TOP = 0x08001000
SENTINEL = 0x00008000


def parse_elf(elf_bytes: bytes):
    e_shoff, = struct.unpack_from("<I", elf_bytes, 32)
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        secs.append(struct.unpack_from("<10I", elf_bytes, off))

    shstr = secs[e_shstrndx]
    shstr_off = shstr[4]

    def sec_name(idx_off: int) -> str:
        end = elf_bytes.index(b"\x00", shstr_off + idx_off)
        return elf_bytes[shstr_off + idx_off : end].decode("ascii", "replace")

    sec_map = {sec_name(s[0]): (i, s) for i, s in enumerate(secs)}
    _, sym_sec = sec_map[".symtab"]
    _, str_sec = sec_map[".strtab"]
    str_off = str_sec[4]

    def sym_name(off: int) -> str:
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
            if rtype == 42:
                continue
            sname, sval, _, _, shndx = syms[rsym]
            if shndx in sec_addrs:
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
            else:
                raise RuntimeError(f"Unhandled relocation type {rtype} for {sname}")

    func_off = None
    func_size = 0
    for sname, sval, ssize, _, shndx in syms:
        if sname == FUNC_NAME and shndx == text_idx:
            func_off = sval
            func_size = ssize
            break
    if func_off is None:
        raise RuntimeError(f"{FUNC_NAME} not found in ELF")

    extra_sections = [(sec_addrs[idx], bytes(buf)) for idx, buf in sec_bufs.items() if idx != text_idx]
    return bytes(text), extra_sections, CAND_BASE + func_off, func_size


def make_test_cases() -> list[dict]:
    return [
        {"pos": (0.0, 50.0, 0.0), "down": set(), "alt": set(), "press": set()},
        {"pos": (100.0, 50.0, 0.0), "down": {5, 7, 3}, "alt": set(), "press": {1}},
        {"pos": (60.0, 50.0, 80.0), "down": set(), "alt": {6, 8, 4}, "press": set()},
        {"pos": (30.0, 10.0, -40.0), "down": set(), "alt": set(), "press": {1}},
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00240000, 0x001D0000, UC_PROT_ALL)
    uc.mem_map(0x00440000, 0x000B0000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(G_4D9270, struct.pack("<3f", *case["pos"]))
    uc.mem_write(G_44FEA0, struct.pack("<3f", 0.5, 0.0, -0.25))

    log: list[tuple] = []

    def read_cstr(addr: int) -> bytes:
        return bytes(uc.mem_read(addr, 32)).split(b"\x00", 1)[0]

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        if name == "fn_0024df14":
            log.append((name, r0, r1, r2, read_cstr(r3)))
        elif name == "fn_0024df94":
            uc_inst.reg_write(UC_ARM_REG_R0, 100 + r0)
        elif name == "fn_002b902c":
            ret = 1 if (r0 in case["down"] or (r0 >= 100 and (r0 - 100) in case["alt"])) else 0
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "fn_002bffbc":
            ret = 1 if (r0 in case["press"] or (r0 >= 100 and (r0 - 100) in case["alt"])) else 0
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "fn_003f6f04":
            s0, = struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_S0)))
            c, s = math.cos(s0), math.sin(s0)
            mat = [
                c, 0.0, -s, 0.0,
                0.0, 1.0, 0.0, 0.0,
                s, 0.0, c, 0.0,
                0.0, 0.0, 0.0, 1.0,
            ]
            uc_inst.mem_write(G_4EA81C + 0x140, struct.pack("<16f", *mat))
            log.append((name, uc_inst.reg_read(UC_ARM_REG_S0)))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    pos_out = struct.unpack("<3I", uc.mem_read(G_4D9270, 12))
    fe80_out = struct.unpack("<4I", uc.mem_read(G_44FE80 + 0x20, 16))
    return {"ret": ret, "pos": pos_out, "fe80": fe80_out, "log": log}


def build_candidate(source_text: str | None = None):
    with tempfile.TemporaryDirectory() as td:
        td_path = pathlib.Path(td)
        tu = td_path / "cand.cpp"
        if source_text is None:
            source_text = TU_PATH.read_text(encoding="utf-8")
        tu.write_text(source_text, encoding="utf-8")
        obj = td_path / "cand.o"
        res = compile_tu_armv6k(tu, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestUiFunc003271d0(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_help_str", '"R1   & L1   : RADIUS"', '"R1   & L1   : DIST"'),
            ("wrong_height_step", "pos[1] -= 10.0f;", "pos[1] -= 20.0f;"),
            ("wrong_rot_const", "0.0872664600610733f", "0.1745329201221466f"),
            ("wrong_exit_flag", "flags | 0x200000u", "flags | 0x400000u"),
            ("wrong_clear_bit", "flags & ~1u", "flags & ~2u"),
        ]
        killed = 0
        for mname, old, new in mutants:
            self.assertIn(old, src, f"Mutant target missing: {old}")
            msrc = src.replace(old, new, 1)
            mbytes, mextra, maddr, _ = build_candidate(msrc)
            mres = [run_case(mbytes, maddr, c, mextra) for c in cases]
            if any(o != r for o, r in zip(orig_res, mres)):
                killed += 1
        self.assertEqual(killed, len(mutants), f"Only killed {killed}/{len(mutants)} mutants")
        print(f"PASS: {len(cases)} cases + {killed}/{len(mutants)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    unittest.main()
