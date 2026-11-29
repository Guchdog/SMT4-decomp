#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for func_0025b98c (0x0025b98c)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "func_0025b98c"
ORIG_ADDR = 0x0025B98C
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x4320, 0xE59F, 0x002C, 0xE5D4, 0x0000, 0xE350,
    0x00C4, 0x1A00, 0xCE14, 0xEBFF, 0x0000, 0xE350, 0x001D, 0x1A00,
    0x7C02, 0xE244, 0x03A8, 0xE597, 0x0000, 0xE350, 0x0019, 0x0A00,
    0x0001, 0xE350, 0x001C, 0x0A00, 0x0002, 0xE350, 0x0032, 0x0A00,
    0x0028, 0xE5D4, 0x62F4, 0xE1D4, 0x43B8, 0xE597, 0x0000, 0xE350,
    0x5002, 0xE3A0, 0x6001, 0x13E0, 0x0001, 0xE3A0, 0xBD28, 0xEBFF,
    0x0000, 0xE597, 0x0064, 0xE350, 0x009A, 0xAA00, 0x02BC, 0xE59F,
    0x2002, 0xE286, 0x0005, 0xE352, 0x1020, 0xE3A0, 0xF102, 0x379F,
    0x008F, 0xEA00, 0xBC0C, 0x0025, 0xBBC0, 0x0025, 0xBB80, 0x0025,
    0xBB40, 0x0025, 0xBAF8, 0x0025, 0x0000, 0xE3A0, 0xBD18, 0xEBFF,
    0x41F0, 0xE8BD, 0x0000, 0xE3A0, 0xBD10, 0xEAFF, 0x0001, 0xE3A0,
    0xBD0E, 0xEBFF, 0x0FF1, 0xE287, 0x1FEE, 0xE287, 0x0009, 0xE890,
    0x23C0, 0xE597, 0x1002, 0xE891, 0x0800, 0xE1A0, 0x0403, 0xE180,
    0x1C02, 0xE181, 0x1000, 0xE181, 0x0FEB, 0xE287, 0x0000, 0xE35C,
    0x0A02, 0xEC90, 0x2001, 0x13A0, 0x03B4, 0xE597, 0x2000, 0x03A0,
    0x0AC0, 0xEEB8, 0x0AE0, 0xEEF8, 0x3001, 0xE3A0, 0x0592, 0xEBFE,
    0x41F0, 0xE8BD, 0x0000, 0xE3A0, 0xBCFD, 0xEAFF, 0x0001, 0xE3A0,
    0xBCFB, 0xEBFF, 0x0FF1, 0xE287, 0x1FEE, 0xE287, 0x1001, 0xE890,
    0x23C0, 0xE597, 0x000A, 0xE891, 0x0800, 0xE1A0, 0x040C, 0xE180,
    0x1C02, 0xE181, 0x1000, 0xE181, 0x0FEB, 0xE287, 0x0000, 0xE353,
    0x0A02, 0xEC90, 0x2001, 0x13A0, 0x03B4, 0xE597, 0x2000, 0x03A0,
    0x0AC0, 0xEEB8, 0x0AE0, 0xEEF8, 0x3001, 0xE3A0, 0x0552, 0xEBFE,
    0x41F0, 0xE8BD, 0x0000, 0xE3A0, 0xBCE0, 0xEAFF, 0x2038, 0xE590,
    0x0020, 0xE352, 0x0004, 0xAA00, 0x2002, 0xE282, 0x0020, 0xE352,
    0x2038, 0xE580, 0x0007, 0xDA00, 0x0005, 0xEA00, 0xF000, 0xE320,
    0x0004, 0xDA00, 0x2002, 0xE242, 0x0020, 0xE352, 0x2038, 0xE580,
    0x0000, 0xAA00, 0x1038, 0xE580, 0x0038, 0xE590, 0x5003, 0xE3A0,
    0x0030, 0xEA00, 0x1038, 0xE590, 0x2010, 0xE3A0, 0x0010, 0xE351,
    0x0004, 0xAA00, 0x1002, 0xE281, 0x0010, 0xE351, 0x1038, 0xE580,
    0xFFF4, 0xDAFF, 0x0014, 0xEA00, 0xF000, 0xE320, 0xFFF1, 0xDAFF,
    0x1002, 0xE241, 0x0010, 0xE351, 0x1038, 0xE580, 0xFFED, 0xAAFF,
    0x000D, 0xEA00, 0x1038, 0xE590, 0x2000, 0xE3A0, 0x0000, 0xE351,
    0x0004, 0xAA00, 0x1002, 0xE281, 0x0000, 0xE351, 0x1038, 0xE580,
    0xFFE4, 0xDAFF, 0x0004, 0xEA00, 0xF000, 0xE320, 0xFFE1, 0xDAFF,
    0x1002, 0xE251, 0x1038, 0xE580, 0xFFDE, 0x5AFF, 0x2038, 0xE580,
    0xFFDC, 0xEAFF, 0x1038, 0xE590, 0x200F, 0xE3E0, 0x0010, 0xE371,
    0x0004, 0xAA00, 0x1002, 0xE281, 0x0010, 0xE371, 0x1038, 0xE580,
    0x0007, 0xDA00, 0x0005, 0xEA00, 0xF000, 0xE320, 0x0004, 0xDA00,
    0x1002, 0xE241, 0x0010, 0xE371, 0x1038, 0xE580, 0x0000, 0xAA00,
    0x2038, 0xE580, 0x0038, 0xE590, 0x4000, 0xE084, 0x0010, 0xEA00,
    0x2038, 0xE590, 0x0020, 0xE352, 0x0004, 0xAA00, 0x2002, 0xE282,
    0x0020, 0xE352, 0x2038, 0xE580, 0x0007, 0xDA00, 0x0005, 0xEA00,
    0xF000, 0xE320, 0x0004, 0xDA00, 0x2002, 0xE242, 0x0020, 0xE352,
    0x2038, 0xE580, 0x0000, 0xAA00, 0x1038, 0xE580, 0x0038, 0xE590,
    0x4000, 0xE084, 0x0000, 0xE354, 0x4000, 0xB3A0, 0x0001, 0xBA00,
    0x00FF, 0xE354, 0x40FF, 0xC3A0, 0x0AEC, 0xEDD7, 0x1AEB, 0xED97,
    0x0D0F, 0xE287, 0x0AE0, 0xEEF8, 0x1AC1, 0xEEB8, 0x0007, 0xE890,
    0x0A0F, 0xED9F, 0x3C00, 0xE1A0, 0x1801, 0xE183, 0x1402, 0xE181,
    0x03B4, 0xE597, 0x0A80, 0xEE70, 0x0A00, 0xEE31, 0x1004, 0xE181,
    0x3005, 0xE1A0, 0x2001, 0xE3A0, 0x04E3, 0xEBFE, 0x41F0, 0xE8BD,
    0x0000, 0xE3A0, 0xBC71, 0xEAFF, 0x81F0, 0xE8BD, 0xFB1C, 0x0049,
    0x8C58, 0x0044, 0x0000, 0x4000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "0024f1f8": 0x0024F1F8,
    "0024ae90": 0x0024AE90,
    "0024ae7c": 0x0024AE7C,
    "001dd0d8": 0x001DD0D8,
    "001dd038": 0x001DD038,
}

G1 = 0x0049FB1C
G2 = 0x00448C58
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

    r7 = G1 - 0x200
    uc.mem_write(G1 + 0x24, struct.pack("<h", cfg["g1_24"]))
    uc.mem_write(G1 + 0x28, bytes([cfg["g1_28"]]))
    uc.mem_write(G1 + 0x2C, bytes([cfg["g1_2c"]]))
    uc.mem_write(r7 + 0x000, struct.pack("<i", cfg["r7_0"]))
    uc.mem_write(r7 + 0x3A8, struct.pack("<I", cfg["mode"]))
    uc.mem_write(r7 + 0x3AC, struct.pack("<ii", cfg["x"], cfg["y"]))
    uc.mem_write(r7 + 0x3B4, struct.pack("<I", 0x12345678))
    uc.mem_write(r7 + 0x3B8, struct.pack("<iI", cfg["alpha"], cfg["flag3bc"]))
    uc.mem_write(r7 + 0x3C0, struct.pack("<III", 0x11, 0x22, 0x33))
    uc.mem_write(G2 + 0x38, struct.pack("<i", cfg["g2_38"]))

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["0024f1f8"]:
            call_log.append(("24f1f8",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_1f8"])
        elif address == STUBS["0024ae90"]:
            call_log.append(("24ae90", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["0024ae7c"]:
            call_log.append(("24ae7c", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["001dd0d8"]:
            s0 = uc_inst.reg_read(UC_ARM_REG_S0)
            s1 = uc_inst.reg_read(UC_ARM_REG_S1)
            call_log.append((
                "1dd0d8",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
                s0,
                s1,
            ))
        elif address == STUBS["001dd038"]:
            s0 = uc_inst.reg_read(UC_ARM_REG_S0)
            s1 = uc_inst.reg_read(UC_ARM_REG_S1)
            call_log.append((
                "1dd038",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
                s0,
                s1,
            ))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)

    uc.emu_start(entry, halt_addr, count=20000)
    out_g2 = struct.unpack("<i", uc.mem_read(G2 + 0x38, 4))[0]
    return call_log, out_g2


CASES = [
    {"g1_2c": 1, "ret_1f8": 0, "mode": 0, "g1_28": 0, "g1_24": 0, "r7_0": 0, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 1, "mode": 0, "g1_28": 0, "g1_24": 0, "r7_0": 0, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 0, "g1_28": 0, "g1_24": 0, "r7_0": 0, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 1, "g1_28": 0, "g1_24": 0, "r7_0": 0, "x": 10, "y": 20, "alpha": 100, "flag3bc": 1, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 1, "g1_28": 0, "g1_24": 0, "r7_0": 0, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 2, "g1_28": 0, "g1_24": 0, "r7_0": 0, "x": 10, "y": 20, "alpha": 100, "flag3bc": 1, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 2, "g1_28": 0, "g1_24": 0, "r7_0": 0, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 3, "g1_28": 0, "g1_24": 0, "r7_0": 100, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 0},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 3, "g1_28": 1, "g1_24": 0, "r7_0": 50, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 31},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 3, "g1_28": 0, "g1_24": -1, "r7_0": 50, "x": 10, "y": 20, "alpha": 0, "flag3bc": 0, "g2_38": -15},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 3, "g1_28": 0, "g1_24": 0, "r7_0": 50, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": -3},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 3, "g1_28": 0, "g1_24": 1, "r7_0": 50, "x": 10, "y": 20, "alpha": 250, "flag3bc": 0, "g2_38": 15},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 3, "g1_28": 0, "g1_24": 2, "r7_0": 50, "x": 10, "y": 20, "alpha": 100, "flag3bc": 0, "g2_38": 33},
    {"g1_2c": 0, "ret_1f8": 0, "mode": 3, "g1_28": 0, "g1_24": 5, "r7_0": 50, "x": 10, "y": 20, "alpha": 300, "flag3bc": 0, "g2_38": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestFunc0025b98c(unittest.TestCase):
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
            ("wrong_bias2f", "+ 2.0f", "+ 3.0f"),
            ("wrong_limit100", "*reinterpret_cast<const s32*>(r7) < 100", "*reinterpret_cast<const s32*>(r7) < 101"),
            ("wrong_target_neg16", "target = -16;", "target = -15;"),
            ("wrong_clamp255", "alpha = 255;", "alpha = 254;"),
            ("wrong_mode1", "if (mode == 1u || mode == 2u)", "if (mode == 4u || mode == 2u)"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestFunc0025b98c)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
