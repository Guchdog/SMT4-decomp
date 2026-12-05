#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_002be16c (0x002be16c)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "engine_func_002be16c"
ORIG_ADDR = 0x002BE16C
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0x5000, 0xE1A0, 0x6001, 0xE1A0, 0x7002, 0xE1A0,
    0x8003, 0xE1A0, 0x1020, 0xE3A0, 0x8B02, 0xED2D, 0xD04C, 0xE24D,
    0x3084, 0xE28D, 0x4078, 0xE59D, 0x2080, 0xE59D, 0x8A1F, 0xED9D,
    0x0008, 0xE28D, 0xD0F3, 0xFAFF, 0x2008, 0xE28D, 0x3004, 0xE28D,
    0x1020, 0xE3A0, 0x0028, 0xE28D, 0x2000, 0xE58D, 0xD0ED, 0xFAFF,
    0x0007, 0xE355, 0xF105, 0x379F, 0x000E, 0xEA00, 0xE1E4, 0x002B,
    0xE1EC, 0x002B, 0xE1EC, 0x002B, 0xE1EC, 0x002B, 0xE1F4, 0x002B,
    0xE1F4, 0x002B, 0xE1FC, 0x002B, 0x1007, 0xE3A0, 0x0006, 0xEA00,
    0x1004, 0xE3A0, 0x0004, 0xEA00, 0x100D, 0xE3A0, 0x0002, 0xEA00,
    0x1008, 0xE3A0, 0x0000, 0xEA00, 0x1000, 0xE3A0, 0x0007, 0xE355,
    0x0091, 0xE000, 0xF105, 0x379F, 0x000E, 0xEA00, 0xE234, 0x002B,
    0xE23C, 0x002B, 0xE23C, 0x002B, 0xE23C, 0x002B, 0xE244, 0x002B,
    0xE244, 0x002B, 0xE24C, 0x002B, 0x1007, 0xE3A0, 0x0006, 0xEA00,
    0x1004, 0xE3A0, 0x0004, 0xEA00, 0x100D, 0xE3A0, 0x0002, 0xEA00,
    0x1008, 0xE3A0, 0x0000, 0xEA00, 0x1000, 0xE3A0, 0x0000, 0xE358,
    0x0491, 0xE001, 0x0008, 0x0A00, 0x0001, 0xE358, 0x0000, 0x0041,
    0x6000, 0x0086, 0x0004, 0x0A00, 0x0002, 0xE358, 0x0002, 0x1A00,
    0x0000, 0xE041, 0x0FA0, 0xE080, 0x60C0, 0xE086, 0x0007, 0xE355,
    0x4008, 0xE28D, 0xF105, 0x379F, 0x000E, 0xEA00, 0xE2B4, 0x002B,
    0xE2BC, 0x002B, 0xE2BC, 0x002B, 0xE2BC, 0x002B, 0xE2C4, 0x002B,
    0xE2C4, 0x002B, 0xE2CC, 0x002B, 0x8007, 0xE3A0, 0x0006, 0xEA00,
    0x8004, 0xE3A0, 0x0004, 0xEA00, 0x800D, 0xE3A0, 0x0002, 0xEA00,
    0x8008, 0xE3A0, 0x0000, 0xEA00, 0x8000, 0xE3A0, 0x0008, 0xE5DD,
    0x0000, 0xE350, 0x0060, 0x0A00, 0xA1C8, 0xE59F, 0xB00C, 0xE28A,
    0x901A, 0xE28A, 0x00D0, 0xE1D4, 0x0020, 0xE350, 0x0056, 0x0A00,
    0x002D, 0xE350, 0x0026, 0x0A00, 0x0008, 0xAA00, 0x0025, 0xE350,
    0x0036, 0x0A00, 0x002A, 0xE350, 0x0038, 0x0A00, 0x002B, 0xE350,
    0x0012, 0x0A00, 0x002C, 0xE350, 0x0006, 0x1A00, 0x0023, 0xEA00,
    0x002F, 0xE350, 0x0029, 0x0A00, 0x003A, 0xE350, 0x003C, 0x0A00,
    0x003F, 0xE350, 0x0021, 0x0A00, 0x0007, 0xE355, 0xF105, 0x379F,
    0x0054, 0xEA00, 0xE4A4, 0x002B, 0xE474, 0x002B, 0xE47C, 0x002B,
    0xE484, 0x002B, 0xE48C, 0x002B, 0xE494, 0x002B, 0xE49C, 0x002B,
    0x0000, 0xE355, 0x200A, 0x03A0, 0x0031, 0x0A00, 0x0001, 0xE355,
    0x200A, 0x01A0, 0x002E, 0x0A00, 0x0002, 0xE355, 0x200B, 0x01A0,
    0x002B, 0x0A00, 0x0003, 0xE355, 0x211C, 0x059F, 0x0028, 0x0A00,
    0x0026, 0xEA00, 0x0000, 0xE355, 0x200B, 0x03A0, 0x0024, 0x0A00,
    0x0002, 0xE355, 0x2009, 0x01A0, 0x0021, 0x0A00, 0x001F, 0xEA00,
    0x0000, 0xE355, 0x200C, 0x03A0, 0x001C, 0x1A00, 0x001C, 0xEA00,
    0x0000, 0xE355, 0x200E, 0x03A0, 0x0018, 0x1A00, 0x0018, 0xEA00,
    0x0000, 0xE355, 0x200F, 0x03A0, 0x0014, 0x1A00, 0x0014, 0xEA00,
    0x0000, 0xE355, 0x2010, 0x03A0, 0x0010, 0x1A00, 0x0010, 0xEA00,
    0x0000, 0xE355, 0x200D, 0x03A0, 0x000D, 0x0A00, 0x0001, 0xE355,
    0x20A8, 0x059F, 0x000A, 0x0A00, 0x0002, 0xE355, 0x20A0, 0x059F,
    0x0007, 0x0A00, 0x0003, 0xE355, 0x2098, 0x059F, 0x0004, 0x0A00,
    0x0002, 0xEA00, 0x0000, 0xE355, 0x2011, 0x03A0, 0x0000, 0x0A00,
    0x2000, 0xE3A0, 0x7000, 0xE58D, 0x8A01, 0xED8D, 0x3006, 0xE1A0,
    0x100D, 0xE3A0, 0x0002, 0xE3A0, 0x0401, 0xEB00, 0x0001, 0xE5F4,
    0x6008, 0xE086, 0x0000, 0xE350, 0xFFA1, 0x1AFF, 0xD04C, 0xE28D,
    0x8B02, 0xECBD, 0x8FF0, 0xE8BD, 0x104C, 0xE59F, 0x000A, 0xEA00,
    0x1048, 0xE59F, 0x0008, 0xEA00, 0x1044, 0xE59F, 0x0006, 0xEA00,
    0x1E7D, 0xE3A0, 0x0004, 0xEA00, 0x1038, 0xE59F, 0x0002, 0xEA00,
    0x1034, 0xE59F, 0x0000, 0xEA00, 0x1000, 0xE3A0, 0x0001, 0xE080,
    0x2030, 0xE240, 0xFFE2, 0xEAFF, 0x0417, 0x0000, 0x042F, 0x0000,
    0x0416, 0x0000, 0x0422, 0x0000, 0x042E, 0x0000, 0x040C, 0x0000,
    0x0418, 0x0000, 0x0424, 0x0000, 0x07DA, 0x0000, 0x0BB8, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

VSNPRINTF_THUMB_ADDR = 0x002B2574
DRAW_GLYPH_ADDR = 0x002BF460
CAND_BASE = 0x01000000
DATA_BASE = 0x01800000
FMT_BASE = 0x01900000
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


def read_cstr(uc: Uc, addr: int, max_len: int = 128) -> str:
    raw = uc.mem_read(addr, max_len)
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.decode("latin1")


def mini_vsnprintf(uc: Uc, fmt: str, ap_ptr: int) -> str:
    out = []
    i = 0
    arg_off = 0
    while i < len(fmt):
        if fmt[i] == "%" and i + 1 < len(fmt):
            spec = fmt[i + 1]
            if spec == "%":
                out.append("%")
                i += 2
                continue
            val = struct.unpack_from("<I", uc.mem_read(ap_ptr + arg_off, 4))[0]
            arg_off += 4
            if spec == "d":
                sval = struct.unpack("<i", struct.pack("<I", val))[0]
                out.append(str(sval))
            elif spec == "u":
                out.append(str(val))
            elif spec == "x":
                out.append(f"{val:x}")
            elif spec == "c":
                out.append(chr(val & 0xFF))
            elif spec == "s":
                out.append(read_cstr(uc, val))
            else:
                out.append(fmt[i : i + 2])
            i += 2
        else:
            out.append(fmt[i])
            i += 1
    return "".join(out)


def run_func(code_bytes, extra_sections, entry_addr, base_addr, case):
    style, x, y, align, field_width, scale_bits, fmt_str, varargs = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x002B0000, 0x20000, UC_PROT_ALL)
    if base_addr == ORIG_ADDR:
        ret_sentinel = 0x002CF000
    else:
        code_map_base = base_addr & ~0xFFF
        code_map_size = ((base_addr - code_map_base + len(code_bytes) + 0xFFF) & ~0xFFF) + 0x2000
        uc.mem_map(code_map_base, code_map_size, UC_PROT_ALL)
        ret_sentinel = code_map_base + code_map_size - 0x100
    uc.mem_write(base_addr, code_bytes)

    uc.mem_write(VSNPRINTF_THUMB_ADDR, struct.pack("<H", 0x4770))
    uc.mem_write(DRAW_GLYPH_ADDR, struct.pack("<I", 0xE12FFF1E))

    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    uc.mem_map(FMT_BASE, 0x1000, UC_PROT_ALL)
    uc.mem_write(FMT_BASE, fmt_str.encode("latin1") + b"\x00")

    uc.mem_map(STACK_BASE, 0x10000, UC_PROT_ALL)
    sp = STACK_BASE + 0x8000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    stack_args = [field_width & 0xFFFFFFFF, scale_bits & 0xFFFFFFFF, FMT_BASE] + [v & 0xFFFFFFFF for v in varargs]
    for idx, val in enumerate(stack_args):
        uc.mem_write(sp + idx * 4, struct.pack("<I", val))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)
    uc.reg_write(UC_ARM_REG_R0, style & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R1, x & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R2, y & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R3, align & 0xFFFFFFFF)

    events = []

    def hook_code(u, address, size, user_data):
        if address == VSNPRINTF_THUMB_ADDR:
            dst = u.reg_read(UC_ARM_REG_R0)
            max_sz = u.reg_read(UC_ARM_REG_R1)
            faddr = u.reg_read(UC_ARM_REG_R2)
            ap = u.reg_read(UC_ARM_REG_R3)
            fstr = read_cstr(u, faddr)
            formatted = mini_vsnprintf(u, fstr, ap)
            encoded = formatted.encode("latin1")[: max(0, max_sz - 1)]
            u.mem_write(dst, encoded + b"\x00")
            u.reg_write(UC_ARM_REG_R0, len(encoded))
        elif address == DRAW_GLYPH_ADDR:
            r0 = u.reg_read(UC_ARM_REG_R0)
            r1 = u.reg_read(UC_ARM_REG_R1)
            r2 = struct.unpack("<i", struct.pack("<I", u.reg_read(UC_ARM_REG_R2)))[0]
            r3 = struct.unpack("<i", struct.pack("<I", u.reg_read(UC_ARM_REG_R3)))[0]
            cur_sp = u.reg_read(UC_ARM_REG_SP)
            arg4 = struct.unpack("<i", u.mem_read(cur_sp, 4))[0]
            arg5 = struct.unpack("<I", u.mem_read(cur_sp + 4, 4))[0]
            events.append((r0, r1, r2, r3, arg4, arg5))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=VSNPRINTF_THUMB_ADDR, end=VSNPRINTF_THUMB_ADDR)
    uc.hook_add(UC_HOOK_CODE, hook_code, begin=DRAW_GLYPH_ADDR, end=DRAW_GLYPH_ADDR)

    uc.emu_start(entry_addr, ret_sentinel, count=50000)
    return tuple(events)


def make_cases():
    scale_1 = struct.unpack("<I", struct.pack("<f", 1.0))[0]
    scale_half = struct.unpack("<I", struct.pack("<f", 0.5))[0]
    cases = [
        # (style, x, y, align, field_width, scale_bits, fmt, varargs)
        (0, 100, 50, 0, 5, scale_1, "%d", [123]),
        (0, 100, 50, 1, 5, scale_1, "%d", [123]),
        (0, 100, 50, 2, 5, scale_1, "%d", [123]),
        (0, 100, 50, 2, 4, scale_1, "%d", [123]),
        (0, 10, 20, 0, 8, scale_half, "+-%d,?/*:", [-45]),
        (0, 10, 20, 0, 8, scale_1, "%d%%", [75]),
        (0, 10, 20, 0, 8, scale_1, "1 2 3", []),
        (1, 200, 40, 1, 4, scale_1, "+%d*", [9]),
        (2, 200, 40, 2, 6, scale_1, "+-%d*", [42]),
        (3, 50, 60, 0, 3, scale_half, "+%d*", [7]),
        (4, 10, 30, 1, 3, scale_1, "%d", [89]),
        (5, 10, 30, 2, 3, scale_1, "%d", [89]),
        (6, 10, 30, 1, 3, scale_1, "%d", [89]),
        (7, 10, 30, 1, 3, scale_1, "+-%d", [89]),
        (0, 0, 0, 0, 0, scale_1, "", []),
    ]
    return cases


class TestEngineFunc002be16c(unittest.TestCase):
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
            ("wrong_style0_step", "case 0:\n                return 7;", "case 0:\n                return 8;"),
            ("wrong_align_center", "x += (field_w - str_w) / 2;", "x += (field_w - str_w) / 3;"),
            ("wrong_plus_style2", "else if (style == 2) glyph = 0x423;", "else if (style == 2) glyph = 0x424;"),
            ("wrong_style4_base", "case 4: base = 2000; break;", "case 4: base = 2001; break;"),
            ("draw_space", "if (ch == ' ') {\n            continue;\n        }", "if (ch == ' ') {\n            draw_glyph(2u, 0xdu, 0, x, y, scale_bits);\n            continue;\n        }"),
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
