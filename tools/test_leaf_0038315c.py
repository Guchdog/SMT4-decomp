#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_0038315c (0x0038315c)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "script_vm_func_0038315c"
ORIG_ADDR = 0x0038315C
ORIG_HALFWORDS = [
    0x47F0, 0xE92D, 0x4000, 0xE1A0, 0x05C4, 0xE590, 0x0000, 0xE590,
    0x6B92, 0xEBF8, 0x0002, 0xE350, 0x6000, 0xE3A0, 0x0058, 0x0A00,
    0x37F4, 0xEBFC, 0x0000, 0xE350, 0x0054, 0x0A00, 0x37EC, 0xEBFC,
    0x5000, 0xE1A0, 0x0018, 0xE5D4, 0x0000, 0xE350, 0x0330, 0x059F,
    0x0330, 0x159F, 0x1005, 0xE7D0, 0x0020, 0xE284, 0x0AC5, 0xEB00,
    0x1324, 0xE59F, 0x6FD5, 0xEBFC, 0x0001, 0xE375, 0x0047, 0x0A00,
    0x0018, 0xE5D4, 0x0000, 0xE350, 0x0005, 0x0A00, 0x0000, 0xE355,
    0x0025, 0x0A00, 0x56F4, 0xEBFD, 0x0000, 0xE350, 0x0000, 0x13A0,
    0x6740, 0x1BFC, 0x1001, 0xE3A0, 0x000A, 0xE3A0, 0xF990, 0xEBFC,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0038, 0x0A00, 0x0024, 0xE3A0,
    0xF669, 0xEBFC, 0x0000, 0xE350, 0xF000, 0xE320, 0x0033, 0x0A00,
    0x02C8, 0xE59F, 0xD7EB, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320,
    0x9B82, 0xEBFB, 0xF000, 0xE320, 0xF000, 0xE320, 0x8274, 0xEBFA,
    0xF000, 0xE320, 0xF000, 0xE320, 0x81A8, 0xEBFB, 0x6D55, 0xE5C4,
    0xF000, 0xE320, 0x37BE, 0xEBFC, 0x1018, 0xE5D4, 0x0FBC, 0xE584,
    0x0000, 0xE351, 0x001C, 0x0A00, 0x37B9, 0xEBFC, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0014, 0x0A00, 0x0017, 0xEA00, 0xF000, 0xE320,
    0x152D, 0xEBFB, 0x0000, 0xE350, 0xF000, 0xE320, 0xFFD8, 0x1AFF,
    0x1000, 0xE3A0, 0x0001, 0xE3A0, 0x6D97, 0xEBFC, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0064, 0xE3A0, 0x0000, 0xE260, 0x1000, 0xE3A0,
    0x6D87, 0xEBFC, 0x0001, 0xE3A0, 0xF000, 0xE320, 0xC909, 0xEBFA,
    0xF000, 0xE320, 0xF000, 0xE320, 0xFFC9, 0xEAFF, 0x0001, 0xE3A0,
    0x0D55, 0xE5C4, 0x0000, 0xE3A0, 0x6706, 0xEBFC, 0xF000, 0xE320,
    0xCBBC, 0xEBFD, 0x4004, 0xE284, 0x000B, 0xE3A0, 0x0041, 0xE884,
    0x87F0, 0xE8BD, 0x0018, 0xE5D4, 0x500A, 0xE3A0, 0x700F, 0xE3A0,
    0x0000, 0xE350, 0x8008, 0xE3A0, 0x9009, 0xE3A0, 0x0000, 0xE3A0,
    0x000C, 0x0A00, 0xC90F, 0xEBFA, 0xF000, 0xE320, 0xF000, 0xE320,
    0x50D8, 0xEBFC, 0x0001, 0xE280, 0x0005, 0xE350, 0xF100, 0x379F,
    0x0065, 0xEA00, 0x33EC, 0x0038, 0x3418, 0x0038, 0x3430, 0x0038,
    0x345C, 0x0038, 0x3488, 0x0038, 0xF000, 0xE320, 0xC901, 0xEBFA,
    0xF000, 0xE320, 0xF000, 0xE320, 0x50CA, 0xEBFC, 0x0001, 0xE370,
    0xF000, 0xE320, 0x0006, 0x0A00, 0x0000, 0xE350, 0x000A, 0x0A00,
    0x0001, 0xE350, 0x000D, 0x0A00, 0x0002, 0xE350, 0x0014, 0x1A00,
    0x000F, 0xEA00, 0x6008, 0xE584, 0x7004, 0xE584, 0xC873, 0xEBFA,
    0xF000, 0xE320, 0xF000, 0xE320, 0x000D, 0xEA00, 0xF000, 0xE320,
    0x8152, 0xEBFB, 0x8004, 0xE584, 0xF000, 0xE320, 0x0002, 0xEA00,
    0xF000, 0xE320, 0x814D, 0xEBFB, 0x9004, 0xE584, 0x6008, 0xE584,
    0x0003, 0xEA00, 0xF000, 0xE320, 0x8148, 0xEBFB, 0x0004, 0xE284,
    0x0060, 0xE880, 0xF000, 0xE320, 0x50AA, 0xEBFC, 0x0001, 0xE370,
    0xF000, 0xE320, 0x0003, 0x0A00, 0xF000, 0xE320, 0x50A5, 0xEBFC,
    0x0FBC, 0xE584, 0x87F0, 0xE8BD, 0x6FBC, 0xE584, 0x87F0, 0xE8BD,
    0xF000, 0xE320, 0x14CC, 0xEBFB, 0x0000, 0xE350, 0x0000, 0x13A0,
    0x66B8, 0x1BFC, 0xF000, 0xE320, 0xF000, 0xE320, 0xC84F, 0xEBFA,
    0x7004, 0xE584, 0xF000, 0xE320, 0x000E, 0xEA00, 0xF000, 0xE320,
    0x812E, 0xEBFB, 0x1004, 0xE284, 0x0007, 0xE3A0, 0x0041, 0xE881,
    0x0021, 0xEA00, 0xF000, 0xE320, 0x14BB, 0xEBFB, 0x0000, 0xE350,
    0x0000, 0x13A0, 0x66A7, 0x1BFC, 0xF000, 0xE320, 0xF000, 0xE320,
    0x8122, 0xEBFB, 0x8004, 0xE584, 0x6008, 0xE584, 0x0016, 0xEA00,
    0xF000, 0xE320, 0x14B0, 0xEBFB, 0x0000, 0xE350, 0x0000, 0x13A0,
    0x669C, 0x1BFC, 0xF000, 0xE320, 0xF000, 0xE320, 0x8117, 0xEBFB,
    0x6008, 0xE584, 0x9004, 0xE584, 0x000B, 0xEA00, 0xF000, 0xE320,
    0x14A5, 0xEBFB, 0x0000, 0xE350, 0x0000, 0x13A0, 0x6691, 0x1BFC,
    0xF000, 0xE320, 0xF000, 0xE320, 0x810C, 0xEBFB, 0x1004, 0xE284,
    0x0000, 0xE3A0, 0x0060, 0xE881, 0x668A, 0xEBFC, 0xF000, 0xE320,
    0x506C, 0xEBFC, 0x0001, 0xE370, 0xF000, 0xE320, 0xFFC5, 0x0AFF,
    0xFFC0, 0xEAFF, 0x5808, 0x0040, 0x580B, 0x0040, 0x32FF, 0x3232,
    0x016F, 0x0100,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

CALLEE_ADDRS = [
    0x0019DFBC,
    0x00223C00,
    0x0023554C,
    0x002356D4,
    0x00235744,
    0x00248728,
    0x002638DC,
    0x0026A02C,
    0x00291140,
    0x00291154,
    0x00297674,
    0x0029CEE4,
    0x0029E8C0,
    0x0029E8E8,
    0x0029F10C,
    0x002B91C4,
    0x002C0BA8,
    0x002C1830,
    0x002D8DA8,
    0x002F61C4,
    0x00385CC4,
]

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
    flag18, ret_19dfbc, seq_291154, seq_291140, ret_2d8da8, ret_2c1830, ret_2c0ba8, ret_248728, seq_297674 = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00100000, 0x00400000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    uc.mem_write(0x00405808, bytes([10, 11, 12]))
    uc.mem_write(0x0040580B, bytes([20, 21, 22]))

    self_ptr = OBJ_BASE
    sub_ptr = OBJ_BASE + 0x2000
    uc.mem_write(self_ptr, b"\xAA" * 0x1000)
    uc.mem_write(self_ptr + 0x5C4, struct.pack("<I", sub_ptr))
    uc.mem_write(sub_ptr, struct.pack("<I", 0x12345678))
    uc.mem_write(self_ptr + 0x18, bytes([flag18]))

    sp = STACK_BASE + 0x80000
    ret_sentinel = 0x004F0000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)
    uc.reg_write(UC_ARM_REG_R0, self_ptr)

    events = []
    idx_291140 = [0]
    idx_297674 = [0]
    callee_set = set(CALLEE_ADDRS)

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        if address == 0x0019DFBC:
            events.append(("19dfbc", r0))
            u.reg_write(UC_ARM_REG_R0, ret_19dfbc)
        elif address == 0x00291154:
            events.append(("291154",))
            u.reg_write(UC_ARM_REG_R0, seq_291154)
        elif address == 0x00291140:
            val = seq_291140[min(idx_291140[0], len(seq_291140) - 1)]
            idx_291140[0] += 1
            events.append(("291140",))
            u.reg_write(UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif address == 0x00385CC4:
            events.append(("385cc4", r0 - self_ptr, r1))
            u.reg_write(UC_ARM_REG_R0, 0x77)
        elif address == 0x0029F10C:
            events.append(("29f10c", r0, r1))
        elif address == 0x002D8DA8:
            events.append(("2d8da8",))
            u.reg_write(UC_ARM_REG_R0, ret_2d8da8)
        elif address == 0x002C1830:
            events.append(("2c1830", r0, r1))
            u.reg_write(UC_ARM_REG_R0, ret_2c1830)
        elif address == 0x002C0BA8:
            events.append(("2c0ba8", r0))
            u.reg_write(UC_ARM_REG_R0, ret_2c0ba8)
        elif address == 0x00248728:
            events.append(("248728",))
            u.reg_write(UC_ARM_REG_R0, ret_248728)
        elif address == 0x00297674:
            val = seq_297674[min(idx_297674[0], len(seq_297674) - 1)]
            idx_297674[0] += 1
            events.append(("297674",))
            u.reg_write(UC_ARM_REG_R0, val & 0xFFFFFFFF)
        elif address in (0x002B91C4, 0x00235744, 0x0029CEE4, 0x002356D4):
            events.append((f"{address:08x}", r0))
        elif address in (0x0029E8C0, 0x0029E8E8):
            events.append((f"{address:08x}", r0, r1))
        else:
            events.append((f"{address:08x}",))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00190000, end=0x00390000)
    uc.emu_start(entry_addr, ret_sentinel, count=50000)

    out_4 = struct.unpack("<I", uc.mem_read(self_ptr + 4, 4))[0]
    out_8 = struct.unpack("<I", uc.mem_read(self_ptr + 8, 4))[0]
    out_d55 = uc.mem_read(self_ptr + 0xD55, 1)[0]
    out_fbc = struct.unpack("<I", uc.mem_read(self_ptr + 0xFBC, 4))[0]
    return (tuple(events), out_4, out_8, out_d55, out_fbc)


def make_cases():
    return [
        # (flag18, ret_19dfbc, ret_291154, seq_291140, ret_2d8da8, ret_2c1830, ret_2c0ba8, ret_248728, seq_297674)
        (0, 0, 0, [0], 0, 1, 1, 0, [0]),
        (0, 0, 1, [-1], 0, 1, 1, 0, [0]),
        (0, 1, 1, [1, 2], 0, 0, 1, 0, [0]),
        (0, 1, 1, [1, 2], 0, 1, 0, 0, [0]),
        (0, 1, 1, [1, 2], 0, 1, 1, 0, [0]),
        (1, 1, 1, [1, 2, 0], 1, 1, 1, 0, [0]),
        (1, 1, 1, [1, 2, 1], 0, 1, 1, 0, [0]),
        (1, 1, 1, [0, 2, 1], 0, 1, 1, 0, [0]),
        (1, 1, 1, [0, 2, 1], 0, 1, 1, 1, [0]),
        # Branch B: ret_19dfbc == 2, flag18 == 0
        (0, 2, 0, [0], 0, 0, 0, 0, [-1, -1]),
        (0, 2, 0, [0], 0, 0, 0, 0, [0, 5, 6]),
        (0, 2, 0, [0], 0, 0, 0, 0, [1, -1]),
        (0, 2, 0, [0], 0, 0, 0, 0, [2, 3, 4]),
        (0, 2, 0, [0], 0, 0, 0, 0, [3, -1]),
        # Branch B: ret_19dfbc == 2, flag18 == 1
        (1, 2, 0, [0], 0, 0, 0, 1, [-1, -1]),
        (1, 2, 0, [0], 0, 0, 0, 0, [0, 9, 10]),
        (1, 2, 0, [0], 0, 0, 0, 1, [1, -1]),
        (1, 2, 0, [0], 0, 0, 0, 1, [2, 11, 12]),
        (1, 2, 0, [0], 0, 0, 0, 1, [3, -1]),
        (1, 2, 0, [0], 0, 0, 0, 0, [4, 7, 8]),
    ]


class TestScriptVmFunc0038315c(unittest.TestCase):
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
            ("wrong_table_addr", "0x00405808u : 0x0040580bu", "0x0040580bu : 0x00405808u"),
            ("wrong_const_323232ff", "fn_29f10c(tok, 0x323232ffu);", "fn_29f10c(tok, 0x323232feu);"),
            ("wrong_neg100", "fn_29e8c0(-100, 0);", "fn_29e8c0(-99, 0);"),
            ("wrong_mode2_state", "*reinterpret_cast<u32*>(self + 4u) = 0xbu;", "*reinterpret_cast<u32*>(self + 4u) = 0xcu;"),
            ("wrong_branchb_case0", "case 0:\n                    fn_2638dc();\n                    *reinterpret_cast<u32*>(self + 4u) = 7u;", "case 0:\n                    fn_2638dc();\n                    *reinterpret_cast<u32*>(self + 4u) = 8u;"),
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
