#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_0021980c (0x0021980c)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_0021980c"
ORIG_ADDR = 0x0021980C
ORIG_HALFWORDS = [
    0x43F0, 0xE92D, 0x6000, 0xE3A0, 0x8B02, 0xED2D, 0xD06C, 0xE24D,
    0x3064, 0xE28D, 0x2060, 0xE28D, 0x105C, 0xE28D, 0x0058, 0xE28D,
    0x6000, 0xE58D, 0x0000, 0xE3A0, 0x001B, 0xE3A0, 0x99DF, 0xEB02,
    0x7354, 0xE59F, 0x8AD5, 0xED9F, 0x0000, 0xE350, 0x400C, 0xE247,
    0x0005, 0x0A00, 0x8A00, 0xED84, 0x8A01, 0xED84, 0x8A02, 0xED84,
    0x8A00, 0xED87, 0x8A01, 0xED87, 0x8A02, 0xED87, 0x0ACC, 0xED9F,
    0x1A18, 0xED9D, 0x0A01, 0xEDD7, 0x001C, 0xE3A0, 0x0A00, 0xEE41,
    0x0A01, 0xEDC7, 0x0A00, 0xEDD7, 0x1A19, 0xED9D, 0x0A40, 0xEE41,
    0x0A00, 0xEDC7, 0x9FCF, 0xEB02, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0008, 0x1A00, 0x1A16, 0xED9D, 0x0ABE, 0xED9F, 0x0A00, 0xEDD4,
    0x0A00, 0xEE41, 0x0A00, 0xEDC4, 0x0A02, 0xEDD4, 0x1A17, 0xED9D,
    0x0A40, 0xEE41, 0x0A02, 0xEDC4, 0x0017, 0xE3A0, 0x9FC1, 0xEB02,
    0x8AB5, 0xEDDF, 0x0000, 0xE350, 0x0002, 0x0A00, 0x0A01, 0xED94,
    0x0A68, 0xEE30, 0x0A01, 0xED84, 0x0012, 0xE3A0, 0x9FB9, 0xEB02,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0002, 0x0A00, 0x0A01, 0xED94,
    0x0A28, 0xEE30, 0x0A01, 0xED84, 0x52A0, 0xE59F, 0x1AA8, 0xED9F,
    0x0018, 0xE245, 0x0A00, 0xEDD5, 0x0A00, 0xED90, 0x0A60, 0xEE30,
    0x0A01, 0xED8D, 0x0A01, 0xED90, 0x0A01, 0xEDD5, 0x0A60, 0xEE30,
    0x0A02, 0xED8D, 0x0A02, 0xED90, 0x0A02, 0xEDD5, 0x0274, 0xE59F,
    0x0A60, 0xEE30, 0x0A03, 0xED8D, 0x1A02, 0xEDD7, 0x0A02, 0xEC97,
    0x0A01, 0xEE20, 0x0A81, 0xEE60, 0x1A81, 0xEE21, 0x0AC8, 0xEEB4,
    0xFA10, 0xEEF1, 0x0AC0, 0xEEB0, 0x0AC8, 0xEEF4, 0x2001, 0x33A0,
    0x2000, 0x23A0, 0x1A10, 0xEE10, 0xFA10, 0xEEF1, 0x0AE0, 0xEEF0,
    0x1AC8, 0xEEB4, 0x3001, 0x33A0, 0x3000, 0x23A0, 0xFA10, 0xEEF1,
    0x1AC1, 0xEEB0, 0x1A88, 0xEDDF, 0xC001, 0x33A0, 0xC000, 0x23A0,
    0x0000, 0xE151, 0x0003, 0xBA00, 0x0A61, 0xEE30, 0x1A10, 0xEE10,
    0x0000, 0xE151, 0xFFFB, 0xAAFF, 0x1A90, 0xEE10, 0x0000, 0xE151,
    0x0003, 0xBA00, 0x0AE1, 0xEE70, 0x1A90, 0xEE10, 0x0000, 0xE151,
    0xFFFB, 0xAAFF, 0x1A10, 0xEE11, 0x0000, 0xE151, 0x0003, 0xBA00,
    0x1A61, 0xEE31, 0x1A10, 0xEE11, 0x0000, 0xE151, 0xFFFB, 0xAAFF,
    0x1AC0, 0xEEFC, 0x0000, 0xE352, 0x2004, 0xE28D, 0x0A90, 0xEE11,
    0x1AE0, 0xEEFC, 0x0070, 0xE6FF, 0x1A90, 0xEE11, 0x1AC1, 0xEEFC,
    0x1071, 0xE6FF, 0x80FF, 0xE201, 0x7A90, 0xEE11, 0x0A90, 0xEE01,
    0x00FF, 0xE200, 0x7077, 0xE6FF, 0x90FF, 0xE207, 0x2A61, 0xEEB8,
    0x1A90, 0xEE01, 0x1184, 0xE59F, 0x2A61, 0xEEF8, 0x7A90, 0xEE01,
    0x7200, 0xE081, 0x0208, 0xE081, 0x0A42, 0xEE30, 0x3A01, 0xECB7,
    0x1209, 0xE081, 0x1A61, 0xEEF8, 0x2A00, 0xED90, 0x3A01, 0xEDD0,
    0x0AE2, 0xEE70, 0x4A03, 0xEC97, 0x0008, 0xE280, 0x2A00, 0xEDD1,
    0x5A02, 0xECD0, 0x3A24, 0xEE00, 0x1A61, 0xEE31, 0x1A01, 0xEDD1,
    0x1008, 0xE281, 0x2AA5, 0xEE00, 0x6A02, 0xECD1, 0x4A05, 0xEE00,
    0x3A86, 0xEE40, 0x0034, 0xE28D, 0x3A43, 0x1EB1, 0x2A26, 0xEE41,
    0x0000, 0xE353, 0x1A07, 0xEE41, 0x2A42, 0x1EB1, 0x0000, 0xE35C,
    0x6A42, 0xEEB1, 0x2A62, 0x1EF1, 0x1A21, 0xEE23, 0x0A21, 0xEE24,
    0x5AA3, 0xEE61, 0x4A22, 0xEE64, 0x0A22, 0xEE63, 0x2AA3, 0xEE62,
    0x3A23, 0xEE23, 0x3A23, 0xEE64, 0x5A04, 0xEDCD, 0x5A64, 0xEEB0,
    0x1A60, 0xEEF0, 0x2A08, 0xEDCD, 0x5A02, 0xEE11, 0x1A82, 0xEE14,
    0x1A02, 0xEE40, 0x0A82, 0xEE00, 0x5A05, 0xED8D, 0x1A0A, 0xED8D,
    0x1A06, 0xEDCD, 0x0A09, 0xED8D, 0x6A0C, 0xED8D, 0x3A02, 0xEC80,
    0x601C, 0xE58D, 0x602C, 0xE58D, 0x603C, 0xE58D, 0x1010, 0xE28D,
    0x0002, 0xE1A0, 0x4EEC, 0xEB02, 0x0A00, 0xED95, 0x0A00, 0xEDD4,
    0x308C, 0xE59F, 0x008C, 0xE59F, 0x0A20, 0xEE30, 0x2040, 0xE28D,
    0x104C, 0xE28D, 0x0A10, 0xED8D, 0x0A01, 0xEDD5, 0x1A01, 0xED94,
    0x0A81, 0xEE70, 0x0A11, 0xEDCD, 0x1A02, 0xED95, 0x1A02, 0xEDD4,
    0x1A21, 0xEE31, 0x1A12, 0xED8D, 0x1A01, 0xEDDD, 0x0A21, 0xEE30,
    0x0A13, 0xED8D, 0x0A02, 0xED9D, 0x0A80, 0xEE30, 0x0A14, 0xED8D,
    0x0A03, 0xED9D, 0x0A00, 0xEE31, 0x0A15, 0xED8D, 0xA146, 0xEB02,
    0xD06C, 0xE28D, 0x8B02, 0xECBD, 0x83F0, 0xE8BD, 0x9258, 0x004D,
    0x0000, 0x0000, 0xCCCD, 0x404C, 0x0000, 0x4120, 0x0000, 0x40A0,
    0x9240, 0x004D, 0x0B61, 0x3F36, 0x0000, 0x4780, 0x0000, 0x4780,
    0x7FC0, 0x0040, 0x9234, 0x004D, 0x8D20, 0x004D,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

CALLEE_ADDRS = [
    0x002AD6D8,
    0x002BFFBC,
    0x002C17D4,
    0x002C20A8,
]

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


def compile_candidate(source_text: str):
    with tempfile.TemporaryDirectory() as tmpdir:
        tmp = pathlib.Path(tmpdir)
        src_path = tmp / "cand.cpp"
        obj_path = tmp / "cand.o"
        src_path.write_text(source_text, encoding="utf-8")
        res = compile_tu_armv6k(src_path, obj_path)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj_path.read_bytes())


def build_sin_lut() -> bytes:
    buf = bytearray()
    for i in range(256):
        a0 = (i / 256.0) * 2.0 * math.pi
        a1 = ((i + 1) / 256.0) * 2.0 * math.pi
        s0, c0 = math.sin(a0), math.cos(a0)
        s1, c1 = math.sin(a1), math.cos(a1)
        buf.extend(struct.pack("<4f", s0, c0, s1 - s0, c1 - c0))
    return bytes(buf)


SIN_LUT = build_sin_lut()


def run_func(code_bytes, extra_sections, entry_addr, base_addr, case):
    ret_2bffbc, stick_vals, btn1c, btn17, btn12, init_rot, init_off, init_pos, init_tgt = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00200000, 0x00300000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    uc.mem_write(0x00407FC0, SIN_LUT)
    uc.mem_write(0x004D9228, struct.pack("<3f", *init_tgt))
    uc.mem_write(0x004D9240, struct.pack("<3f", *init_pos))
    uc.mem_write(0x004D924C, struct.pack("<3f", *init_off))
    uc.mem_write(0x004D9258, struct.pack("<3f", *init_rot))

    sp = STACK_BASE + 0x80000
    uc.mem_write(STACK_BASE, b"\x00" * 0x100000)
    ret_sentinel = 0x004F0000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)

    events = []
    callee_set = set(CALLEE_ADDRS)

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        r2 = u.reg_read(UC_ARM_REG_R2)
        r3 = u.reg_read(UC_ARM_REG_R3)
        if address == 0x002BFFBC:
            u.mem_write(r1, struct.pack("<f", stick_vals[0]))
            u.mem_write(r2, struct.pack("<f", stick_vals[1]))
            u.mem_write(r3, struct.pack("<f", stick_vals[2]))
            u.reg_write(UC_ARM_REG_R0, ret_2bffbc)
        elif address == 0x002C17D4:
            if r0 == 0x1C:
                u.reg_write(UC_ARM_REG_R0, btn1c)
            elif r0 == 0x17:
                u.reg_write(UC_ARM_REG_R0, btn17)
            elif r0 == 0x12:
                u.reg_write(UC_ARM_REG_R0, btn12)
            else:
                u.reg_write(UC_ARM_REG_R0, 0)
        elif address == 0x002AD6D8:
            vec = struct.unpack("<3f", u.mem_read(r0, 12))
            mat = struct.unpack("<12f", u.mem_read(r1, 48))
            events.append(("2ad6d8", vec, mat))
            # Write rotated vector back into r0
            rx = vec[0] * mat[0] + vec[1] * mat[4] + vec[2] * mat[8]
            ry = vec[0] * mat[1] + vec[1] * mat[5] + vec[2] * mat[9]
            rz = vec[0] * mat[2] + vec[1] * mat[6] + vec[2] * mat[10]
            u.mem_write(r0, struct.pack("<3f", rx, ry, rz))
        elif address == 0x002C20A8:
            v1 = struct.unpack("<3f", u.mem_read(r1, 12))
            v2 = struct.unpack("<3f", u.mem_read(r2, 12))
            events.append(("2c20a8", r0, v1, v2, r3))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00210000, end=0x002D0000)
    uc.emu_start(entry_addr, ret_sentinel, count=50000)

    out_off = struct.unpack("<3f", uc.mem_read(0x004D924C, 12))
    out_rot = struct.unpack("<3f", uc.mem_read(0x004D9258, 12))
    return (tuple(events), out_off, out_rot)


def make_cases():
    return [
        # (ret_2bffbc, stick_vals, btn1c, btn17, btn12, init_rot, init_off, init_pos, init_tgt)
        (0, (0.5, -0.25, 0.75), 0, 0, 0, (10.0, 20.0, 30.0), (1.0, 2.0, 3.0), (100.0, 50.0, 200.0), (110.0, 55.0, 210.0)),
        (1, (0.2, 0.4, -0.6), 1, 1, 0, (-400.0, 720.0, -50.0), (5.0, 6.0, 7.0), (0.0, 10.0, 0.0), (1.0, 2.0, 3.0)),
        (0, (-0.3, 0.8, 0.1), 1, 0, 1, (45.0, -90.0, 180.0), (0.0, 0.0, 0.0), (10.0, 20.0, 30.0), (10.0, 25.0, 40.0)),
        (0, (1.0, -1.0, 0.5), 0, 1, 1, (400.0, -400.0, 500.0), (-2.0, 3.0, -4.0), (-10.0, 0.0, 10.0), (0.0, 0.0, 0.0)),
    ]


class TestUiFunc0021980c(unittest.TestCase):
    def test_equivalence_and_mutants(self):
        src_text = (REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp").read_text(encoding="utf-8")
        cand_text, cand_extra, cand_entry, cand_size = compile_candidate(src_text)
        cases = make_cases()

        for idx, case in enumerate(cases):
            with self.subTest(case=idx):
                orig_res = run_func(ORIG_BYTES, [], ORIG_ADDR, ORIG_ADDR, case)
                cand_res = run_func(cand_text, cand_extra, cand_entry, CAND_BASE, case)
                self.assertEqual(cand_res, orig_res)

        mutants = [
            ("wrong_rot_scale", "rot[1] += stick[2] * 3.2f;", "rot[1] += stick[2] * 3.3f;"),
            ("wrong_off_scale", "off[2] -= stick[1] * 10.0f;", "off[2] -= stick[1] * 11.0f;"),
            ("wrong_y_step", "if (fn_2c17d4(0x17u) != 0) {\n        off[1] -= 5.0f;\n    }", "if (fn_2c17d4(0x17u) != 0) {\n        off[1] -= 6.0f;\n    }"),
            ("wrong_lut_scale", "const float kDegToLut = 256.0f / 360.0f;", "const float kDegToLut = 256.0f / 361.0f;"),
            ("wrong_mat_sign", "mat[2][0] = -sy;", "mat[2][0] = sy;"),
        ]
        killed = 0
        for mname, old, new in mutants:
            self.assertIn(old, src_text, f"Mutant target missing: {mname}")
            mut_src = src_text.replace(old, new, 1)
            m_text, m_extra, m_entry, _ = compile_candidate(mut_src)
            differs = False
            for case in cases:
                orig_res = run_func(ORIG_BYTES, [], ORIG_ADDR, ORIG_ADDR, case)
                mut_res = run_func(m_text, m_extra, m_entry, CAND_BASE, case)
                if mut_res != orig_res:
                    differs = True
                    break
            self.assertTrue(differs, f"Mutant survived: {mname}")
            killed += 1

        print(f"PASS: {len(cases)} cases + {killed}/{len(mutants)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    unittest.main()
