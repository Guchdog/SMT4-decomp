#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for CommonBg_func_00289b4c (0x00289b4c)."""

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

FUNC_NAME = "CommonBg_func_00289b4c"
ORIG_ADDR = 0x00289B4C
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0x7000, 0xE3A0, 0xB304, 0xE59F, 0x8B06, 0xED2D,
    0xD014, 0xE24D, 0x00D0, 0xE1DB, 0x9ABE, 0xEDDF, 0x0000, 0xE350,
    0x00A5, 0xCA00, 0x0004, 0xE59B, 0x0000, 0xE350, 0x000A, 0x1A00,
    0x12E4, 0xE59F, 0x0FB9, 0xE28F, 0x0000, 0xE1A0, 0x0001, 0xE3A0,
    0x1C01, 0xE3A0, 0x0000, 0xE58D, 0x30E0, 0xE3A0, 0x2000, 0xE3A0,
    0x0001, 0xE1A0, 0xEBF7, 0xEB00, 0x0004, 0xE58B, 0x4000, 0xE1A0,
    0x10E0, 0xE3A0, 0xEBDE, 0xEB00, 0x12EC, 0xE59F, 0x02E4, 0xE59F,
    0x5004, 0xE28D, 0x1000, 0xE58D, 0x3000, 0xE3A0, 0x0081, 0xE885,
    0x2003, 0xE1A0, 0x1002, 0xE3A0, 0x0E2D, 0xE28F, 0xEF66, 0xEB00,
    0x12D4, 0xE59F, 0x0000, 0xE584, 0x3000, 0xE3A0, 0x0082, 0xE88D,
    0x000C, 0xE58D, 0x2003, 0xE1A0, 0x10E5, 0xE3A0, 0x0FAF, 0xE28F,
    0x7008, 0xE58D, 0xEBFE, 0xEB00, 0x12BC, 0xE59F, 0x0000, 0xE594,
    0x3000, 0xE3A0, 0x0082, 0xE88D, 0x000C, 0xE58D, 0x12AC, 0xE59F,
    0x2003, 0xE1A0, 0x0FAA, 0xE28F, 0x7008, 0xE58D, 0xEBF4, 0xEB00,
    0xF000, 0xE320, 0xF000, 0xE320, 0xE5C5, 0xEBFD, 0x6004, 0xE59B,
    0x82A0, 0xE59F, 0x8AA8, 0xED9F, 0x8AA8, 0xEDDF, 0x9AA8, 0xED9F,
    0x5000, 0xE3A0, 0x0008, 0xE1A0, 0xDBDC, 0xEB00, 0x0A10, 0xEE00,
    0x0105, 0xE085, 0x4100, 0xE086, 0x00E1, 0xE3A0, 0x0A40, 0xEEB8,
    0x0A06, 0xED84, 0xDBD5, 0xEB00, 0x0A10, 0xEE00, 0x0013, 0xE3A0,
    0x0A40, 0xEEB8, 0x0A07, 0xED84, 0xDBD0, 0xEB00, 0x0001, 0xE280,
    0x0A10, 0xEE00, 0x0013, 0xE3A0, 0x0A40, 0xEEF8, 0x0A68, 0xEEB0,
    0x0A88, 0xEE00, 0x0A08, 0xED84, 0xDBC8, 0xEB00, 0x0001, 0xE280,
    0x0A90, 0xEE00, 0x0A68, 0xEEB0, 0x0014, 0xE3A0, 0x0A60, 0xEEF8,
    0x0A88, 0xEE00, 0x0A09, 0xED84, 0xDBC0, 0xEB00, 0x0014, 0xE280,
    0x0A10, 0xEE00, 0x0A08, 0xEDD4, 0x5001, 0xE285, 0x0A49, 0xEEF4,
    0x0A40, 0xEEB8, 0x0A08, 0xEE20, 0xFA10, 0xEEF1, 0x0A0A, 0xED84,
    0x9A08, 0x0DC4, 0x0A09, 0xED94, 0x0A49, 0xEEB4, 0xFA10, 0xEEF1,
    0x9A09, 0x0DC4, 0x0005, 0xE355, 0xFFD1, 0xBAFF, 0x91E8, 0xE59F,
    0x80F0, 0xE3A0, 0xAA77, 0xED9F, 0xAA78, 0xEDDF, 0x5000, 0xE3A0,
    0xAD88, 0xE189, 0x00F0, 0xE3A0, 0xDBA8, 0xEB00, 0x0A10, 0xEE00,
    0x0105, 0xE085, 0x4100, 0xE086, 0x0013, 0xE3A0, 0x0A40, 0xEEB8,
    0x0A1F, 0xED84, 0xDBA1, 0xEB00, 0x0001, 0xE280, 0x0A10, 0xEE00,
    0x0014, 0xE3A0, 0x0A40, 0xEEF8, 0x0A68, 0xEEB0, 0x0A88, 0xEE00,
    0x0A20, 0xED84, 0xDB99, 0xEB00, 0x0014, 0xE280, 0x0A10, 0xEE00,
    0xAA22, 0xED84, 0x78BC, 0xE1C4, 0x88BE, 0xE1C4, 0x0002, 0xE3A0,
    0x0A40, 0xEEB8, 0x0A08, 0xEE20, 0x0A21, 0xED84, 0xDB8F, 0xEB00,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0009, 0x1A00, 0x001E, 0xE3A0,
    0xDB8A, 0xEB00, 0x18BC, 0xE1D4, 0x0000, 0xE041, 0x08BC, 0xE1C4,
    0x001E, 0xE3A0, 0xDB85, 0xEB00, 0x18BE, 0xE1D4, 0x0001, 0xE080,
    0x08BE, 0xE1C4, 0x0A20, 0xED94, 0x0A49, 0xEEB4, 0xFA10, 0xEEF1,
    0x9A20, 0x0DC4, 0x0080, 0xE594, 0x0009, 0xE150, 0x0004, 0xAA00,
    0x000A, 0xE150, 0x0002, 0x2A00, 0x0A10, 0xEE00, 0x0A2A, 0xEE20,
    0x0A20, 0xED84, 0x5001, 0xE285, 0x0005, 0xE355, 0xFFC8, 0xBAFF,
    0x9A04, 0xED86, 0x7008, 0xE586, 0x7014, 0xE586, 0x4004, 0xE59B,
    0x0000, 0xE354, 0x000C, 0x0A00, 0x0008, 0xE594, 0x0000, 0xE350,
    0x0009, 0x1A00, 0x0B01, 0xE3A0, 0xDB5F, 0xEB00, 0x0000, 0xE350,
    0x0001, 0x03A0, 0x700C, 0x1584, 0x000C, 0x0584, 0x0001, 0xE3A0,
    0x0008, 0xE584, 0x9A04, 0xEDC4, 0x7014, 0xE584, 0x0000, 0xE5DB,
    0x0001, 0xE280, 0x0000, 0xE5CB, 0xD014, 0xE28D, 0x8B06, 0xECBD,
    0x8FF0, 0xE8BD, 0xDC20, 0x0043, 0x0000, 0x3F80, 0x023A, 0x0000,
    0x3A63, 0x535C, 0x544D, 0x5C34, 0x5258, 0x3644, 0x3638, 0x735C,
    0x6464, 0x3473, 0x705C, 0x6F72, 0x7267, 0x6D61, 0x635C, 0x6D61,
    0x5C70, 0x6F43, 0x6D6D, 0x6E6F, 0x6742, 0x435C, 0x6D6F, 0x6F6D,
    0x426E, 0x2E67, 0x7063, 0x0070, 0xCC78, 0x001E, 0x090C, 0x001A,
    0x4F43, 0x424D, 0x2047, 0x4143, 0x434C, 0x0000, 0xCC7C, 0x001E,
    0x4F43, 0x424D, 0x2047, 0x4444, 0x4152, 0x0057, 0xD048, 0x001E,
    0x015F, 0x0000, 0x4F43, 0x424D, 0x2047, 0x4444, 0x4152, 0x2057,
    0x4146, 0x4544, 0x0000, 0x0000, 0x0131, 0x0000, 0xCCCD, 0x3DCC,
    0xCCCD, 0xBDCC, 0x0000, 0x0000, 0x0000, 0x42CC, 0xCCCD, 0x3DCC,
    0x0000, 0x4120,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

CALLEE_ADDRS = [
    0x00203350,
    0x002C0BA8,
    0x002C0BCC,
    0x002C4B30,
    0x002C4B84,
    0x002C4C00,
    0x002C5978,
]

G_43DC20 = 0x0043DC20
CAND_BASE = 0x01000000
DATA_BASE = 0x01800000
OBJ_BASE = 0x01900000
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


def read_cstr(uc: Uc, addr: int, max_len: int = 64) -> str:
    raw = uc.mem_read(addr, max_len)
    nul = raw.find(b"\x00")
    if nul != -1:
        raw = raw[:nul]
    return raw.decode("latin1")


def run_func(code_bytes, extra_sections, entry_addr, base_addr, case):
    ref_cnt, has_obj, f8, rng_seq, ret_2c0ba8 = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00200000, 0x00250000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    obj_ptr = OBJ_BASE if has_obj else 0
    alloc_ptr = OBJ_BASE + 0x1000
    if obj_ptr:
        uc.mem_write(obj_ptr, b"\x00" * 0x100)
        uc.mem_write(obj_ptr + 8, struct.pack("<I", f8))
    uc.mem_write(alloc_ptr, b"\x00" * 0x100)

    uc.mem_write(G_43DC20, struct.pack("<b", ref_cnt))
    uc.mem_write(G_43DC20 + 4, struct.pack("<I", obj_ptr))

    sp = STACK_BASE + 0x80000
    ret_sentinel = 0x00440000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)

    events = []
    rng_idx = [0]
    callee_set = set(CALLEE_ADDRS)

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        r2 = u.reg_read(UC_ARM_REG_R2)
        r3 = u.reg_read(UC_ARM_REG_R3)
        cur_sp = u.reg_read(UC_ARM_REG_SP)
        if address == 0x002C4B84:
            s0 = struct.unpack("<I", u.mem_read(cur_sp, 4))[0]
            events.append(("2c4b84", r0, r1, r2, r3, s0))
            u.reg_write(UC_ARM_REG_R0, alloc_ptr)
        elif address == 0x002C4B30:
            events.append(("2c4b30", r0, r1))
        elif address == 0x002C5978:
            s0, s1, s2 = struct.unpack("<3I", u.mem_read(cur_sp, 12))
            events.append(("2c5978", read_cstr(u, r0), r1, r2, r3, s0, s1, s2))
            u.reg_write(UC_ARM_REG_R0, 0x01909000)
        elif address == 0x002C4C00:
            s0, s1, s2, s3 = struct.unpack("<4I", u.mem_read(cur_sp, 16))
            events.append(("2c4c00", read_cstr(u, r0), r1, r2, r3, s0, s1, s2, s3))
        elif address == 0x00203350:
            events.append(("203350",))
        elif address == 0x002C0BCC:
            val = rng_seq[rng_idx[0] % len(rng_seq)]
            rng_idx[0] += 1
            events.append(("2c0bcc", r0))
            u.reg_write(UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif address == 0x002C0BA8:
            events.append(("2c0ba8", r0))
            u.reg_write(UC_ARM_REG_R0, ret_2c0ba8)

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00200000, end=0x002D0000)
    uc.emu_start(entry_addr, ret_sentinel, count=100000)

    out_ref = struct.unpack("<b", uc.mem_read(G_43DC20, 1))[0]
    cur_obj = struct.unpack("<I", uc.mem_read(G_43DC20 + 4, 4))[0]
    out_mem = bytes(uc.mem_read(cur_obj, 0xE0)) if cur_obj else b""
    return (tuple(events), out_ref, cur_obj, out_mem)


def make_cases():
    return [
        # (ref_cnt, has_obj, f8, rng_seq, ret_2c0ba8)
        (0, 0, 0, [0, 1, 2, 3, 4, 5, 10], 0),
        (0, 0, 0, [10, 0, 10, 10, 5, 1, 0, 7], 1),
        (-1, 1, 0, [1, 2, 0, 0, 3, 4, 1, 2], 0),
        (1, 1, 0, [0], 0),
        (1, 1, 0, [0], 1),
        (1, 1, 1, [0], 0),
        (1, 0, 0, [0], 0),
    ]


class TestCommonBgFunc00289b4c(unittest.TestCase):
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
            ("wrong_alloc_size", "obj = fn_2c4b84(0x100u, 0x100u, 0u, 0xe0u, 1u);", "obj = fn_2c4b84(0x100u, 0x100u, 0u, 0xe4u, 1u);"),
            ("wrong_loop1_cnt", "for (s32 i = 0; i < 5; ++i) {\n            u8* item = base + i * 20;", "for (s32 i = 0; i < 4; ++i) {\n            u8* item = base + i * 20;"),
            ("wrong_zero_fix", "*reinterpret_cast<float*>(item + 0x20u) = 1.0f;", "*reinterpret_cast<float*>(item + 0x20u) = 2.0f;"),
            ("wrong_small_scale", "if (*reinterpret_cast<const float*>(item + 0x80u) > -0.1f && *reinterpret_cast<const float*>(item + 0x80u) < 0.1f)", "if (*reinterpret_cast<const float*>(item + 0x80u) > -0.2f && *reinterpret_cast<const float*>(item + 0x80u) < 0.2f)"),
            ("wrong_ref_inc", "g[0] = static_cast<u8>(static_cast<s8>(g[0]) + 1);", "g[0] = static_cast<u8>(static_cast<s8>(g[0]) + 2);"),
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
