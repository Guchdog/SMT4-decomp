#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_001edc04 (0x001edc04)."""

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

FUNC_NAME = "script_vm_func_001edc04"
ORIG_ADDR = 0x001EDC04
ORIG_HALFWORDS = [
    0x03A0, 0xE59F, 0x4030, 0xE92D, 0xD014, 0xE24D, 0x4004, 0xE590,
    0x0050, 0xE594, 0x0000, 0xE350, 0x1054, 0x1594, 0x0000, 0x1351,
    0x00DA, 0x0A00, 0x2058, 0xE594, 0x0000, 0xE352, 0x0003, 0x1A00,
    0xA5AF, 0xEB02, 0x1002, 0xE3A0, 0x0058, 0xE584, 0x1108, 0xE580,
    0x000C, 0xE594, 0x000D, 0xE350, 0xF100, 0x379F, 0x00CF, 0xEA00,
    0xDC88, 0x001E, 0xDF94, 0x001E, 0xDF94, 0x001E, 0xDF94, 0x001E,
    0xDD34, 0x001E, 0xDDD4, 0x001E, 0xDE00, 0x001E, 0xDF80, 0x001E,
    0xDFA0, 0x001E, 0xDF44, 0x001E, 0xDF94, 0x001E, 0xDF94, 0x001E,
    0xDF38, 0x001E, 0x2000, 0xE3A0, 0x1002, 0xE1A0, 0x0006, 0xE3A0,
    0x8977, 0xEB00, 0x0000, 0xE350, 0xF000, 0xE320, 0x0008, 0x0A00,
    0x0003, 0xE350, 0x000F, 0x0A00, 0x0004, 0xE350, 0x0016, 0x0A00,
    0x22F0, 0xE59F, 0x1001, 0xE3A0, 0x0008, 0xE3A0, 0x1000, 0xE5C2,
    0x0006, 0xEA00, 0x12DC, 0xE59F, 0x0000, 0xE3A0, 0x0000, 0xE5C1,
    0x0058, 0xE594, 0x1004, 0xE3A0, 0xA540, 0xEB02, 0x0009, 0xE3A0,
    0x000C, 0xE584, 0x00A9, 0xEA00, 0x12B8, 0xE59F, 0x0001, 0xE3A0,
    0x0000, 0xE5C1, 0x0058, 0xE594, 0x1000, 0xE3A0, 0xA537, 0xEB02,
    0x0004, 0xE3A0, 0xF000, 0xE320, 0xFFF4, 0xEAFF, 0x1294, 0xE59F,
    0x0001, 0xE3A0, 0x0000, 0xE5C1, 0x0058, 0xE594, 0x1003, 0xE3A0,
    0xA52E, 0xEB02, 0x0004, 0xE3A0, 0xF000, 0xE320, 0xFFEB, 0xEAFF,
    0x0001, 0xE3A0, 0x5F02, 0xEB03, 0x0001, 0xE3A0, 0xF000, 0xE320,
    0x5EF3, 0xEB03, 0x0001, 0xE3A0, 0xF000, 0xE320, 0x5EDD, 0xEB03,
    0x00E6, 0xE3A0, 0xF000, 0xE320, 0x2B85, 0xEB03, 0x5244, 0xE59F,
    0x0003, 0xE5D5, 0x0000, 0xE350, 0x0005, 0x1A00, 0x6F75, 0xEB02,
    0xF000, 0xE320, 0xF000, 0xE320, 0x6F59, 0xEB02, 0x0001, 0xE3A0,
    0x0003, 0xE5C5, 0x0058, 0xE594, 0xC08A, 0xEBFE, 0x0002, 0xE350,
    0xF000, 0xE320, 0x007D, 0x1A00, 0x0001, 0xE3A0, 0xF691, 0xEB01,
    0x0001, 0xE3A0, 0xF000, 0xE320, 0xADC6, 0xEB01, 0x0001, 0xE3A0,
    0xF000, 0xE320, 0xADBB, 0xEB01, 0x0058, 0xE594, 0x1001, 0xE3A0,
    0xA506, 0xEB02, 0x0005, 0xE3A0, 0xF000, 0xE320, 0xFFC3, 0xEAFF,
    0x00E7, 0xE3A0, 0x2B66, 0xEB03, 0x0058, 0xE594, 0xF000, 0xE320,
    0xC074, 0xEBFE, 0x1001, 0xE3A0, 0x0004, 0xE1A0, 0xD66A, 0xEB00,
    0x0006, 0xE3A0, 0xF000, 0xE320, 0xFFB8, 0xEAFF, 0x0058, 0xE594,
    0xC06C, 0xEBFE, 0xF000, 0xE320, 0xF000, 0xE320, 0xC4AD, 0xEB02,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0002, 0x0A00, 0x1184, 0xE59F,
    0x0001, 0xE3A0, 0x0002, 0xE5C1, 0x2044, 0xE594, 0x0000, 0xE352,
    0x0010, 0x0A00, 0x0000, 0xE3A0, 0x1000, 0xE1A0, 0x0007, 0xE88D,
    0x3000, 0xE1A0, 0x2001, 0xE3A0, 0x1008, 0xE28D, 0x000C, 0xE28D,
    0x5928, 0xEB03, 0x1FA0, 0xE1B0, 0x5000, 0xE1A0, 0x5D80, 0x1B03,
    0x0144, 0xE59F, 0x0B05, 0xE150, 0x0001, 0x13A0, 0x0000, 0x03A0,
    0x0001, 0xE330, 0x0045, 0x1A00, 0x0004, 0xE1A0, 0xD406, 0xEB03,
    0x00E6, 0xE3A0, 0xF000, 0xE320, 0x2B39, 0xEB03, 0x5114, 0xE59F,
    0x0001, 0xE5D5, 0x0000, 0xE350, 0x0001, 0xE3A0, 0x0011, 0x0A00,
    0x5EA7, 0xEB03, 0x0001, 0xE3A0, 0xF000, 0xE320, 0x5E98, 0xEB03,
    0x0001, 0xE3A0, 0xF000, 0xE320, 0x5E82, 0xEB03, 0xF000, 0xE320,
    0xF000, 0xE320, 0xA496, 0xEB02, 0x0000, 0xE3A0, 0x0002, 0xE5C5,
    0x0058, 0xE594, 0x1002, 0xE3A0, 0xA4C0, 0xEB02, 0x0007, 0xE3A0,
    0xF000, 0xE320, 0xFF7D, 0xEAFF, 0xF000, 0xE320, 0x5E94, 0xEB03,
    0x0001, 0xE3A0, 0xF000, 0xE320, 0x5E85, 0xEB03, 0x0001, 0xE3A0,
    0xF000, 0xE320, 0x5E6F, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320,
    0xA483, 0xEB02, 0x0000, 0xE3A0, 0x0002, 0xE5C5, 0x0058, 0xE594,
    0x1005, 0xE3A0, 0xA4AD, 0xEB02, 0x0009, 0xE3A0, 0xF000, 0xE320,
    0xFF6A, 0xEAFF, 0x0006, 0xE3A0, 0x000C, 0xE584, 0x0013, 0xEA00,
    0x0001, 0xE3A0, 0x5E7E, 0xEB03, 0x0001, 0xE3A0, 0xF000, 0xE320,
    0x5E6F, 0xEB03, 0x0001, 0xE3A0, 0xF000, 0xE320, 0x5E59, 0xEB03,
    0x0058, 0xE594, 0xF000, 0xE320, 0xC012, 0xEBFE, 0x0002, 0xE350,
    0xF000, 0xE320, 0x0008, 0x0A00, 0x0004, 0xEA00, 0x0058, 0xE594,
    0xC00C, 0xEBFE, 0x0002, 0xE350, 0xF000, 0xE320, 0x0002, 0x0A00,
    0xD014, 0xE28D, 0x0000, 0xE3A0, 0x8030, 0xE8BD, 0xD014, 0xE28D,
    0x0001, 0xE3A0, 0x8030, 0xE8BD, 0xE310, 0x0043, 0x0000, 0xFF80,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

CALLEE_ADDRS = [
    0x0019DFBC,
    0x00210278,
    0x002237A0,
    0x002594AC,
    0x002594CC,
    0x0026B7EC,
    0x00289AE8,
    0x00289B4C,
    0x00297128,
    0x002971E4,
    0x002972F8,
    0x0029F0CC,
    0x002B8B78,
    0x002C42FC,
    0x002C5468,
    0x002C58CC,
    0x002C5918,
    0x002C5948,
    0x002E2EA0,
]

G_43E310 = 0x0043E310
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


def run_func(code_bytes, extra_sections, entry_addr, base_addr, case):
    f50, f54, f58, state, f44, g1, g2, g3, ret_210278, ret_19dfbc, ret_29f0cc, ret_2c42fc = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00180000, 0x00300000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    ctx_ptr = OBJ_BASE
    uc.mem_write(ctx_ptr, b"\x00" * 0x200)
    uc.mem_write(ctx_ptr + 0x0C, struct.pack("<I", state))
    uc.mem_write(ctx_ptr + 0x44, struct.pack("<I", f44))
    uc.mem_write(ctx_ptr + 0x50, struct.pack("<I", f50))
    uc.mem_write(ctx_ptr + 0x54, struct.pack("<I", f54))
    uc.mem_write(ctx_ptr + 0x58, struct.pack("<I", f58))

    uc.mem_write(G_43E310, bytes([0xAA, g1, g2, g3]))
    uc.mem_write(G_43E310 + 4, struct.pack("<I", ctx_ptr))

    new_obj = OBJ_BASE + 0x1000
    uc.mem_write(new_obj, b"\x00" * 0x200)

    sp = STACK_BASE + 0x80000
    ret_sentinel = 0x00470000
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
        if address == 0x002972F8:
            events.append(("2972f8",))
            u.reg_write(UC_ARM_REG_R0, new_obj)
        elif address == 0x00210278:
            events.append(("210278", r0, r1, r2))
            u.reg_write(UC_ARM_REG_R0, ret_210278)
        elif address == 0x0019DFBC:
            events.append(("19dfbc", r0))
            u.reg_write(UC_ARM_REG_R0, ret_19dfbc)
        elif address == 0x0029F0CC:
            events.append(("29f0cc", r0))
            u.reg_write(UC_ARM_REG_R0, ret_29f0cc)
        elif address == 0x002C42FC:
            cur_sp = u.reg_read(UC_ARM_REG_SP)
            s0, s1, s2 = struct.unpack("<3I", u.mem_read(cur_sp, 12))
            events.append(("2c42fc", r2, r3, s0, s1, s2))
            u.reg_write(UC_ARM_REG_R0, ret_2c42fc & 0xFFFFFFFF)
        elif address in (0x002971E4, 0x002237A0):
            events.append((f"{address:08x}", r0, r1))
        elif address in (0x002C5948, 0x002C5918, 0x002C58CC, 0x002B8B78, 0x0026B7EC, 0x002594CC, 0x002594AC, 0x002E2EA0, 0x002C5468):
            events.append((f"{address:08x}", r0))
        else:
            events.append((f"{address:08x}",))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00180000, end=0x00300000)
    uc.emu_start(entry_addr, ret_sentinel, count=50000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_state = struct.unpack("<I", uc.mem_read(ctx_ptr + 0x0C, 4))[0]
    out_58 = struct.unpack("<I", uc.mem_read(ctx_ptr + 0x58, 4))[0]
    out_new_108 = struct.unpack("<I", uc.mem_read(new_obj + 0x108, 4))[0]
    out_g = tuple(uc.mem_read(G_43E310, 4))
    return (ret, tuple(events), out_state, out_58, out_new_108, out_g)


def make_cases():
    h = 0x01902000
    return [
        # (f50, f54, f58, state, f44, g1, g2, g3, ret_210278, ret_19dfbc, ret_29f0cc, ret_2c42fc)
        (0, 1, h, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (1, 0, h, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (1, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0),
        (1, 1, h, 0, 0, 0, 0, 0, 3, 0, 0, 0),
        (1, 1, h, 0, 0, 0, 0, 0, 4, 0, 0, 0),
        (1, 1, h, 0, 0, 0, 0, 0, 5, 0, 0, 0),
        (1, 1, h, 4, 0, 0, 0, 0, 0, 2, 0, 0),
        (1, 1, h, 4, 0, 0, 0, 1, 0, 1, 0, 0),
        (1, 1, h, 5, 0, 0, 0, 0, 0, 2, 0, 0),
        (1, 1, h, 6, 0, 0, 0, 0, 0, 0, 1, 0),
        (1, 1, h, 6, 0x123, 0, 0, 0, 0, 0, 0, -2),
        (1, 1, h, 6, 0x123, 1, 0, 0, 0, 0, 0, 0x3FE),
        (1, 1, h, 6, 0x123, 0, 0, 0, 0, 0, 0, 0x3FE),
        (1, 1, h, 7, 0, 0, 0, 0, 0, 2, 0, 0),
        (1, 1, h, 8, 0, 0, 0, 0, 0, 2, 0, 0),
        (1, 1, h, 9, 0, 0, 0, 0, 0, 2, 0, 0),
        (1, 1, h, 12, 0, 0, 0, 0, 0, 0, 0, 0),
        (1, 1, h, 13, 0, 0, 0, 0, 0, 0, 0, 0),
    ]


class TestScriptVmFunc001edc04(unittest.TestCase):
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
            ("wrong_new_108", "*reinterpret_cast<u32*>(sub + 0x108u) = 2u;", "*reinterpret_cast<u32*>(sub + 0x108u) = 3u;"),
            ("wrong_case0_sel3", "fn_2971e4(*reinterpret_cast<u32*>(ctx + 0x58u), 0u);", "fn_2971e4(*reinterpret_cast<u32*>(ctx + 0x58u), 1u);"),
            ("wrong_case4_cmp2", "if (fn_19dfbc(*reinterpret_cast<u32*>(ctx + 0x58u)) == 2) {", "if (fn_19dfbc(*reinterpret_cast<u32*>(ctx + 0x58u)) == 3) {"),
            ("wrong_case6_mask", "if ((static_cast<u32>(res) << 22) == 0xff800000u)", "if ((static_cast<u32>(res) << 22) == 0xff400000u)"),
            ("wrong_case12_state", "*reinterpret_cast<u32*>(ctx + 0xcu) = 6u;", "*reinterpret_cast<u32*>(ctx + 0xcu) = 7u;"),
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
