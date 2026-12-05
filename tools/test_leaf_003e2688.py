#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_003e2688 (0x003e2688)."""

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

FUNC_NAME = "ui_func_003e2688"
ORIG_ADDR = 0x003E2688
ORIG_HALFWORDS = [
    0x4FFF, 0xE92D, 0xD0F4, 0xE24D, 0xC010, 0xE3A0, 0x5001, 0xE3A0,
    0x7000, 0xE1A0, 0x80D0, 0xE28D, 0x90D4, 0xE28D, 0x03E8, 0xE59F,
    0x00C8, 0xE58D, 0x0FC3, 0xE085, 0x00BC, 0xE58D, 0x0102, 0xE087,
    0x00DC, 0xE58D, 0x0008, 0xE590, 0x2000, 0xE3A0, 0x41B2, 0xE1D0,
    0x0002, 0xE1A0, 0x0015, 0xE114, 0x2001, 0x1282, 0xC001, 0xE25C,
    0x0001, 0xE280, 0xFFFA, 0x1AFF, 0x0000, 0xE358, 0x20D0, 0x158D,
    0x0000, 0xE359, 0x0103, 0xE087, 0x40D4, 0x158D, 0x0000, 0xE353,
    0x00D8, 0xE58D, 0x00DC, 0xB59D, 0x2000, 0xE3A0, 0x40CC, 0xE28D,
    0x60C0, 0xE28D, 0x0008, 0xE590, 0xC010, 0xE3A0, 0x71B2, 0xE1D0,
    0x0002, 0xE1A0, 0x0015, 0xE117, 0x2001, 0x1282, 0xC001, 0xE25C,
    0x0001, 0xE280, 0xFFFA, 0x1AFF, 0x0000, 0xE354, 0x20CC, 0x158D,
    0x0000, 0xE356, 0x70C0, 0x158D, 0x0000, 0xE353, 0x00D8, 0xA59D,
    0x00DC, 0xB59D, 0x8030, 0xE28D, 0x2000, 0xE3A0, 0x90FF, 0xE3A0,
    0x6008, 0xE590, 0x0028, 0xE596, 0xB006, 0xE080, 0x032C, 0xE59F,
    0x7000, 0xE3A0, 0x0102, 0xE788, 0x002C, 0xE596, 0x0000, 0xE350,
    0x003D, 0xDA00, 0x0000, 0xE3A0, 0xC187, 0xE08B, 0x3000, 0xE1A0,
    0x0030, 0xEA00, 0x40B4, 0xE1DC, 0x0315, 0xE114, 0x002C, 0x0A00,
    0xA0B0, 0xE1DC, 0x401F, 0xE3A0, 0x0009, 0xE35A, 0xF10A, 0x379F,
    0x0021, 0xEA00, 0x27D0, 0x003E, 0x27DC, 0x003E, 0x27E4, 0x003E,
    0x27F0, 0x003E, 0x2800, 0x003E, 0x2808, 0x003E, 0x2818, 0x003E,
    0x2834, 0x003E, 0x2828, 0x003E, 0x4000, 0xE1A0, 0x0001, 0xE280,
    0x0015, 0xEA00, 0x4004, 0xE280, 0x0000, 0xEA00, 0x4008, 0xE280,
    0x0001, 0xE280, 0x0010, 0xEA00, 0x0002, 0xE350, 0x400C, 0x3280,
    0x000D, 0x2A00, 0xFFF9, 0xEAFF, 0x4010, 0xE3A0, 0x000A, 0xEA00,
    0x0002, 0xE350, 0x400E, 0x3280, 0x0007, 0x2A00, 0xFFF3, 0xEAFF,
    0x0002, 0xE350, 0x4016, 0x3280, 0x0003, 0x2A00, 0xFFEF, 0xEAFF,
    0x0003, 0xE350, 0x4012, 0x3280, 0xFFEC, 0x3AFF, 0xA183, 0xE1A0,
    0xE102, 0xE798, 0x4A14, 0xE1A0, 0xAA19, 0xE1CE, 0x400A, 0xE184,
    0x4102, 0xE788, 0x3001, 0xE283, 0x40B2, 0xE1DC, 0x0002, 0xE154,
    0x0001, 0x1A00, 0x0004, 0xE353, 0xFFC9, 0xBAFF, 0x002C, 0xE596,
    0x7001, 0xE287, 0x0007, 0xE150, 0xFFC1, 0xCAFF, 0x2001, 0xE282,
    0x0007, 0xE352, 0xFFB8, 0xBAFF, 0x00DC, 0xE59D, 0x5210, 0xE59F,
    0x10BC, 0xE59D, 0x0008, 0xE590, 0x0000, 0xE351, 0x1010, 0xE285,
    0x6020, 0xE285, 0x100E, 0xE891, 0x4008, 0xE590, 0x03C0, 0xE896,
    0x0008, 0xE28D, 0x100E, 0xE880, 0x0018, 0xE28D, 0x03C0, 0xE880,
    0x002D, 0x0A00, 0x10D0, 0xE59D, 0x104C, 0xE58D, 0x00D8, 0xE59D,
    0x0008, 0xE590, 0x2008, 0xE590, 0x20C4, 0xE58D, 0x0014, 0xE5D0,
    0x2008, 0xE59D, 0x3003, 0xE200, 0x2003, 0xE182, 0x0000, 0xE350,
    0x2008, 0xE58D, 0x0020, 0x0A00, 0x2000, 0xE285, 0x0001, 0xE350,
    0x2028, 0xE592, 0x2C01, 0xE382, 0x0002, 0x0A00, 0x0002, 0xE350,
    0x000A, 0x0A00, 0x0018, 0xEA00, 0x0102, 0xE386, 0x0018, 0xE58D,
    0x00D8, 0xE59D, 0x2020, 0xE58D, 0x1010, 0xE59D, 0x0008, 0xE590,
    0x0016, 0xE5D0, 0x0001, 0xE180, 0x0010, 0xE58D, 0x000E, 0xEA00,
    0x00D8, 0xE59D, 0x2020, 0xE58D, 0xC0FF, 0xE3E0, 0x3008, 0xE59D,
    0x0008, 0xE590, 0x620C, 0xE1A0, 0x2017, 0xE5D0, 0x0015, 0xE5D0,
    0xC402, 0xE08C, 0x2601, 0xE086, 0x100C, 0xE183, 0x1002, 0xE181,
    0x0800, 0xE181, 0x0401, 0xE380, 0x0008, 0xE58D, 0x1124, 0xE59F,
    0x2060, 0xE3A0, 0x0050, 0xE28D, 0x6974, 0xEBFB, 0x00D4, 0xE59D,
    0x147F, 0xE384, 0x18FF, 0xE381, 0x0050, 0xE58D, 0x00BC, 0xE59D,
    0x0000, 0xE350, 0x00D0, 0xE59D, 0x0001, 0xE240, 0x0058, 0xE58D,
    0x0060, 0xE58D, 0x00CC, 0xE59D, 0x2001, 0xE240, 0x0070, 0xE58D,
    0x0030, 0xE59D, 0x2068, 0xE58D, 0x0078, 0xE58D, 0x0034, 0xE59D,
    0x0080, 0xE58D, 0x0038, 0xE59D, 0x0084, 0xE58D, 0x003C, 0xE59D,
    0x0088, 0xE58D, 0x0040, 0xE59D, 0x008C, 0xE58D, 0x0044, 0xE59D,
    0x0090, 0xE58D, 0x0048, 0xE59D, 0x0094, 0xE58D, 0x00C8, 0xE59D,
    0x10A8, 0xE58D, 0x1020, 0xE3A0, 0x00A0, 0xE58D, 0x0000, 0x13A0,
    0x0002, 0x03A0, 0x0000, 0xE260, 0x2100, 0xE081, 0x00F8, 0xE59D,
    0x1008, 0xE28D, 0x0DC5, 0xEBF9, 0x00F8, 0xE59D, 0x2060, 0xE3A0,
    0x1050, 0xE28D, 0x0DC1, 0xEBF9, 0x00BC, 0xE59D, 0x0000, 0xE350,
    0x0013, 0x0A00, 0x004C, 0xE59D, 0x1094, 0xE5B5, 0x3008, 0xE5B5,
    0x2001, 0xE240, 0xC008, 0xE595, 0x00C4, 0xE59D, 0x10DC, 0xE58D,
    0x10C0, 0xE59D, 0x047F, 0xE380, 0x08FF, 0xE380, 0x2302, 0xE382,
    0xC0EC, 0xE58D, 0x30E4, 0xE58D, 0x20E0, 0xE58D, 0x00E8, 0xE58D,
    0x10D8, 0xE58D, 0x00F8, 0xE59D, 0x2018, 0xE3A0, 0x10D8, 0xE28D,
    0x0DAA, 0xEBF9, 0xDF41, 0xE28D, 0x8FF0, 0xE8BD, 0x0703, 0x0103,
    0x1F1F, 0x1F1F, 0x45F0, 0x0041, 0x4620, 0x0041,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

STUB_ADDRS = {
    0x002BCF58: "fn_002bcf58",
    0x00226138: "fn_00226138",
}

G_4145F0 = 0x004145F0
G_414620 = 0x00414620
A0_ADDR = 0x00710000
P0_ADDR = 0x00711000
P1_ADDR = 0x00712000
CMD_BUF = 0x00720000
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
    descs = [
        (0, 0, 0x3),
        (1, 0, 0xC),
        (2, 1, 0x5),
        (3, 2, 0xF),
        (4, 3, 0x1),
        (5, 4, 0x7),
        (6, 5, 0x3),
        (7, 6, 0x2),
        (8, 6, 0xE),
    ]
    return [
        {"idx0": 0, "idx1": -1, "b14": 0, "descs": descs},
        {"idx0": 0, "idx1": 1, "b14": 0, "descs": descs},
        {"idx0": 0, "idx1": 1, "b14": 1, "descs": descs},
        {"idx0": 0, "idx1": 1, "b14": 2, "descs": descs},
        {"idx0": 0, "idx1": 1, "b14": 3, "descs": []},
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> list:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00220000, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(A0_ADDR, 0x00020000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    tbl_4145f0 = [0x1000 + i for i in range(44)]
    uc.mem_write(G_4145F0, struct.pack("<44I", *tbl_4145f0))
    uc.mem_write(G_414620, bytes((i * 3 + 7) & 0xFF for i in range(0x60)))

    uc.mem_write(A0_ADDR + 8, struct.pack("<II", P0_ADDR, P1_ADDR))
    uc.mem_write(P0_ADDR + 8, struct.pack("<I", 0x00112233))
    uc.mem_write(P0_ADDR + 0x12, struct.pack("<H", 0x0F05))
    uc.mem_write(P1_ADDR + 8, struct.pack("<I", 0x00445566))
    uc.mem_write(P1_ADDR + 0x12, struct.pack("<HBBBB", 0x00AA, case["b14"], 0x12, 0x34, 0x56))

    for p_addr in (P0_ADDR, P1_ADDR):
        uc.mem_write(p_addr + 0x28, struct.pack("<Ii", 0x40, len(case["descs"])))
        for idx, (t, slot, mask) in enumerate(case["descs"]):
            uc.mem_write(p_addr + 0x40 + idx * 8, struct.pack("<HHHH", t, slot, mask, 0))

    packets: list[tuple[int, bytes]] = []

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if name == "fn_002bcf58":
            uc_inst.mem_write(r0, bytes(uc_inst.mem_read(r1, r2)))
        elif name == "fn_00226138":
            packets.append((r0, bytes(uc_inst.mem_read(r1, r2))))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, A0_ADDR)
    uc.reg_write(UC_ARM_REG_R1, CMD_BUF)
    uc.reg_write(UC_ARM_REG_R2, case["idx0"])
    uc.reg_write(UC_ARM_REG_R3, case["idx1"])
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)
    return packets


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


class TestUiFunc003e2688(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_init_attr", "attr[slot] = 0x1f1f1f1fu;", "attr[slot] = 0x1e1e1e1eu;"),
            ("wrong_case8_add", "code = static_cast<uint32_t>(r0 + 0x12);", "code = static_cast<uint32_t>(r0 + 0x13);"),
            ("wrong_b14_flag", "ab[4] |= 0x80000000u;", "ab[4] |= 0x40000000u;"),
            ("wrong_buf60_magic", "0x01030703u", "0x01030704u"),
            ("wrong_tail_flag", "(sp_4c - 1u) | 0x08000000u;", "(sp_4c - 1u) | 0x04000000u;"),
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
