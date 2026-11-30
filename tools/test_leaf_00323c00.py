#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_00323c00 (0x00323c00)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_00323c00"
ORIG_ADDR = 0x00323C00
ORIG_HALFWORDS = [
    0x43F0, 0xE92D, 0x4000, 0xE1A0, 0x8001, 0xE3A0, 0x6001, 0xE1A0,
    0x738C, 0xE59F, 0x5008, 0xE1A0, 0x8B08, 0xED2D, 0xD06C, 0xE24D,
    0x0010, 0xE597, 0x0002, 0xE310, 0x0009, 0x1A00, 0x0001, 0xE3A0,
    0x70E1, 0xEBFE, 0x0000, 0xE350, 0x0004, 0x1A00, 0x0001, 0xE3A0,
    0xA8D3, 0xEBFC, 0x70DC, 0xEBFE, 0x0000, 0xE350, 0x0000, 0x0A00,
    0x5000, 0xE3A0, 0x0040, 0xE284, 0x9348, 0xE59F, 0x000F, 0xE890,
    0xCE33, 0xE289, 0x000F, 0xE88C, 0x033C, 0xE59F, 0x0009, 0xE5D0,
    0x0000, 0xE350, 0x0328, 0x059F, 0xA8C9, 0x0BFC, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0000, 0xE1A0, 0x0314, 0xE59F, 0xF000, 0xE320,
    0xA8B1, 0xEBFC, 0xF000, 0xE320, 0xF000, 0xE320, 0x0000, 0xE1A0,
    0x9E33, 0xE289, 0xC040, 0xE284, 0x000F, 0xE899, 0x92FC, 0xE59F,
    0x000F, 0xE88C, 0x0010, 0xE597, 0x72F4, 0xE59F, 0x0008, 0xE310,
    0x5002, 0x1385, 0x0002, 0xE315, 0x001B, 0x0A00, 0x0068, 0xE594,
    0x0018, 0xE310, 0x0018, 0x0A00, 0x10D0, 0xE289, 0x0C01, 0xE287,
    0x100E, 0xE891, 0x0000, 0xE356, 0x100E, 0xE880, 0x0004, 0x0A00,
    0x10E0, 0xE289, 0x0E11, 0xE287, 0x100E, 0xE891, 0x100E, 0xE880,
    0x96B2, 0xEBFC, 0x0C01, 0xE287, 0xC008, 0xE28D, 0x000E, 0xE890,
    0x010C, 0xE597, 0x0014, 0xE58D, 0x000E, 0xE88C, 0x2040, 0xE28D,
    0x1008, 0xE28D, 0x0004, 0xE1A0, 0x0000, 0xE1A0, 0xC040, 0xE28D,
    0x000F, 0xE89C, 0xC040, 0xE284, 0x000F, 0xE88C, 0x0000, 0xE356,
    0x0016, 0x0A00, 0x0004, 0xE1A0, 0x96B5, 0xEBFC, 0x10E0, 0xE289,
    0x0E11, 0xE287, 0x100E, 0xE891, 0x100E, 0xE880, 0x0A40, 0xED97,
    0x0A44, 0xEDD7, 0x0A60, 0xEE30, 0x0A40, 0xED87, 0x0A41, 0xED97,
    0x0A45, 0xEDD7, 0x0A60, 0xEE30, 0x0A41, 0xED87, 0x0A42, 0xED97,
    0x0A46, 0xEDD7, 0x0A60, 0xEE30, 0x0A42, 0xED87, 0x1A47, 0xEDD7,
    0x0A43, 0xED97, 0x0A60, 0xEE30, 0x0A43, 0xED87, 0x0003, 0xEA00,
    0x4040, 0xE284, 0x0C01, 0xE287, 0x100E, 0xE894, 0x100E, 0xE880,
    0x1F42, 0xE287, 0x0F41, 0xE287, 0x8A7E, 0xED9F, 0x9A40, 0xEDD7,
    0x8A41, 0xEDD7, 0x0000, 0xE356, 0xAA02, 0xEC91, 0x10D0, 0xE289,
    0x8A41, 0xED87, 0x0A40, 0xED97, 0x100E, 0xE891, 0x0A00, 0xEE20,
    0x0A02, 0xECD0, 0x0C01, 0xE287, 0x100E, 0xE880, 0x0AA0, 0xEE00,
    0x0A01, 0xEE01, 0x9AC0, 0xEEB1, 0x0004, 0x0A00, 0x90E0, 0xE289,
    0x0E11, 0xE287, 0x100E, 0xE899, 0x100E, 0xE880, 0x966F, 0xEBFC,
    0x0F42, 0xE287, 0x0A40, 0xEDD7, 0x0A41, 0xED97, 0xBA66, 0xED9F,
    0x1A02, 0xEC90, 0x0010, 0xE28D, 0x0A02, 0xEDCD, 0x0A03, 0xED8D,
    0x0A06, 0xEDCD, 0x0A07, 0xED8D, 0x0A28, 0xEE30, 0x1A02, 0xEC80,
    0x0020, 0xE28D, 0x0A07, 0xED8D, 0x0A48, 0xEEB4, 0x1A02, 0xEC80,
    0xFA10, 0xEEF1, 0x0002, 0x1A00, 0x0A03, 0xED9D, 0x0A0B, 0xEE30,
    0x0A07, 0xED8D, 0x9AC8, 0xEEB4, 0x4150, 0xE59F, 0xFA10, 0xEEF1,
    0x0005, 0xDA00, 0x0A49, 0xEEB0, 0x3000, 0xE3A0, 0x2003, 0xE1A0,
    0x1004, 0xE1A0, 0x0018, 0xE28D, 0xD8B1, 0xEBFB, 0x6018, 0xE28D,
    0x0A68, 0xEEF0, 0x000F, 0xE896, 0x6030, 0xE28D, 0x000F, 0xE886,
    0x0A03, 0xED9D, 0x1A0B, 0xEE30, 0x0A40, 0xEEF4, 0xFA10, 0xEEF1,
    0x1A0D, 0xED8D, 0x000A, 0x0A00, 0x0A49, 0xEEB0, 0x3000, 0xE3A0,
    0x10FC, 0xE59F, 0x2003, 0xE1A0, 0x0030, 0xE28D, 0xD8A0, 0xEBFB,
    0x3000, 0xE3A0, 0x2004, 0xE1A0, 0x1018, 0xE28D, 0x0030, 0xE28D,
    0x7D2A, 0xEBFC, 0x9A40, 0xEDC7, 0x8A41, 0xEDC7, 0x1F42, 0xE287,
    0x6008, 0xE28D, 0xAA02, 0xEC81, 0x0E11, 0xE287, 0x100E, 0xE896,
    0x100E, 0xE880, 0x9631, 0xEBFC, 0x0C01, 0xE287, 0x6050, 0xE28D,
    0x000E, 0xE890, 0x010C, 0xE597, 0x005C, 0xE58D, 0x000E, 0xE886,
    0x3000, 0xE3A0, 0x2004, 0xE1A0, 0x1050, 0xE28D, 0x0018, 0xE28D,
    0x7D16, 0xEBFC, 0x3000, 0xE3A0, 0x2004, 0xE1A0, 0x1050, 0xE28D,
    0x0030, 0xE28D, 0x7D11, 0xEBFC, 0x1078, 0xE59F, 0x0078, 0xE59F,
    0x4000, 0xE3A0, 0x0000, 0xE1A0, 0x0010, 0xE3A0, 0x0101, 0xE88D,
    0x3068, 0xE3A0, 0x2000, 0xE3A0, 0x1C01, 0xE3A0, 0x0801, 0xE3A0,
    0x7D4B, 0xEBFE, 0x9050, 0xE28D, 0x1009, 0xE3A0, 0x104C, 0xE899,
    0x9004, 0xE280, 0x4018, 0xE580, 0x104E, 0xE889, 0x1000, 0xE3A0,
    0xCD15, 0xEBFC, 0xD06C, 0xE28D, 0x0005, 0xE1A0, 0x8B08, 0xECBD,
    0x83F0, 0xE8BD, 0xF900, 0x0044, 0x8F40, 0x004D, 0xEA80, 0x0044,
    0x8B40, 0x004D, 0xA81C, 0x004E, 0x0000, 0x0000, 0x0000, 0xC000,
    0xC0C0, 0xFF00, 0x8080, 0xFF80, 0x02D9, 0x0000, 0x93D8, 0x0040,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

CALLEE_ADDRS = [
    0x0021A154,
    0x00243390,
    0x002497D0,
    0x00249824,
    0x0024DF5C,
    0x0024DF94,
    0x0024DFA4,
    0x002573EC,
    0x002BFFBC,
    0x002C34A4,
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
    arg1, flags_44f910, g9, f68, vec40, d0_vec, e0_vec, seq_2bffbc = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00200000, 0x00300000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    self_ptr = OBJ_BASE
    node_ptr = OBJ_BASE + 0x1000
    uc.mem_write(self_ptr, b"\x00" * 0x100)
    uc.mem_write(self_ptr + 0x40, struct.pack("<4f", *vec40))
    uc.mem_write(self_ptr + 0x68, struct.pack("<I", f68))

    uc.mem_write(0x0044F900 + 0x10, struct.pack("<I", flags_44f910))
    uc.mem_write(0x0044EA80 + 9, bytes([g9]))
    uc.mem_write(0x004D8B40 + 0xD0, struct.pack("<4f", *d0_vec))
    uc.mem_write(0x004D8B40 + 0xE0, struct.pack("<4f", *e0_vec))
    uc.mem_write(0x004EA81C + 0x100, b"\x00" * 0x20)

    sp = STACK_BASE + 0x80000
    ret_sentinel = 0x004F0000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)
    uc.reg_write(UC_ARM_REG_R0, self_ptr)
    uc.reg_write(UC_ARM_REG_R1, arg1 & 0xFFFFFFFF)

    events = []
    idx_2bffbc = [0]
    callee_set = set(CALLEE_ADDRS)

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        r2 = u.reg_read(UC_ARM_REG_R2)
        r3 = u.reg_read(UC_ARM_REG_R3)
        s0 = u.reg_read(UC_ARM_REG_S0)
        if address == 0x002BFFBC:
            val = seq_2bffbc[min(idx_2bffbc[0], len(seq_2bffbc) - 1)]
            idx_2bffbc[0] += 1
            events.append(("2bffbc", r0))
            u.reg_write(UC_ARM_REG_R0, val)
        elif address == 0x0024DF94:
            events.append(("24df94", r0))
            u.reg_write(UC_ARM_REG_R0, 7)
        elif address in (0x0024DFA4, 0x0024DF5C):
            events.append((f"{address:08x}", r0))
        elif address in (0x002497D0, 0x00249824):
            events.append((f"{address:08x}",))
        elif address == 0x0021A154:
            v = struct.unpack("<4f", u.mem_read(r0, 16))
            events.append(("21a154", v, s0, r1, r2, r3))
            u.mem_write(r0, struct.pack("<4f", v[0] + 0.5, v[1] - 0.5, v[2], v[3]))
        elif address == 0x00243390:
            v0 = struct.unpack("<4f", u.mem_read(r0, 16))
            v1 = struct.unpack("<4f", u.mem_read(r1, 16))
            events.append(("243390", v0, v1, r2, r3))
        elif address == 0x002C34A4:
            cur_sp = u.reg_read(UC_ARM_REG_SP)
            s_args = struct.unpack("<2I", u.mem_read(cur_sp, 8))
            events.append(("2c34a4", r0, r1, r2, r3, s_args))
            u.reg_write(UC_ARM_REG_R0, node_ptr)
        elif address == 0x002573EC:
            events.append(("2573ec", r0, r1))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00210000, end=0x002D0000)
    uc.emu_start(entry_addr, ret_sentinel, count=50000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_40 = struct.unpack("<4f", uc.mem_read(self_ptr + 0x40, 16))
    out_node = struct.unpack("<2I4fI", uc.mem_read(node_ptr + 4, 28))
    return (ret, tuple(events), out_40, out_node)


def make_cases():
    return [
        # (arg1, flags_44f910, g9, f68, vec40, d0_vec, e0_vec, seq_2bffbc)
        (0, 0x0, 0, 0, (1.0, 2.0, 3.0, 4.0), (10.0, 0.0, 0.0, 1.0), (1.0, 2.0, 3.0, 4.0), [0, 0]),
        (1, 0xA, 1, 0x8, (3.0, 0.0, 4.0, 1.0), (5.0, 2.0, 1.0, 0.5), (0.5, 0.5, 0.5, 0.5), [0, 1]),
        (0, 0x2, 0, 0x10, (0.0, -2.0, 0.0, 1.0), (0.0, 2.0, 0.0, 1.0), (0.0, 0.0, 0.0, 0.0), [0, 0]),
        (1, 0x8, 1, 0x10, (0.0, 0.0, 0.0, 1.0), (0.0, 0.0, 0.0, 1.0), (0.0, 0.0, 0.0, 0.0), [1, 0]),
        (0, 0x8, 1, 0x8, (0.0, 2.0, 0.0, 1.0), (0.0, 2.0, 0.0, 1.0), (0.0, 0.0, 0.0, 0.0), [0, 1]),
    ]


class TestUiFunc00323c00(unittest.TestCase):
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
            ("wrong_44f910_mask", "if ((flags & 2u) == 0u)", "if ((flags & 4u) == 0u)"),
            ("wrong_d0_copy", "g_ea91c[1] = 0.0f;", "g_ea91c[1] = 1.0f;"),
            ("wrong_m2_offset", "cur_p1[1] = saved_p0[1] - 2.0f;", "cur_p1[1] = saved_p0[1] - 3.0f;"),
            ("wrong_color_ff00c0c0", "fn_21a154(cur_p1, len, 0xff00c0c0u, 0u, 0u);", "fn_21a154(cur_p1, len, 0xff00c0c1u, 0u, 0u);"),
            ("wrong_node_kind", "*reinterpret_cast<u32*>(node + 4u) = 9u;", "*reinterpret_cast<u32*>(node + 4u) = 10u;"),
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
