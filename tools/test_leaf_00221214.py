#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for script_vm_func_00221214 (0x00221214)."""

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

FUNC_NAME = "script_vm_func_00221214"
ORIG_ADDR = 0x00221214
ORIG_HALFWORDS = [
    0x4070, 0xE92D, 0x7E2A, 0xEB02, 0x4000, 0xE1A0, 0x0020, 0xE590,
    0x630C, 0xE59F, 0x5000, 0xE3A0, 0x0001, 0xE280, 0x1000, 0xE1A0,
    0x2005, 0xE1A0, 0x2096, 0xE0E1, 0x22C1, 0xE1A0, 0x1FC1, 0xE042,
    0x1201, 0xE041, 0x1101, 0xE080, 0x1020, 0xE584, 0x0004, 0xE594,
    0x0007, 0xE350, 0xF100, 0x379F, 0x00B3, 0xEA00, 0x127C, 0x0022,
    0x1318, 0x0022, 0x13B0, 0x0022, 0x13DC, 0x0022, 0x143C, 0x0022,
    0x1468, 0x0022, 0x14F4, 0x0022, 0x01D8, 0xE1C4, 0x0001, 0xE280,
    0x1001, 0xE281, 0x0018, 0xE584, 0x0008, 0xE350, 0x101C, 0xE584,
    0x0008, 0xE594, 0x0003, 0xBA00, 0x0001, 0xE280, 0x5018, 0xE584,
    0x0008, 0xE584, 0x501C, 0xE584, 0x0005, 0xE350, 0x009E, 0x1A00,
    0x2004, 0xE284, 0x5018, 0xE584, 0x0001, 0xE3A0, 0x501C, 0xE584,
    0x0021, 0xE882, 0x1011, 0xE3A0, 0x002D, 0xE3A0, 0x78FE, 0xEB02,
    0x100C, 0xE590, 0x20B8, 0xE1D0, 0x00BA, 0xE1D0, 0x30B0, 0xE1D1,
    0x10B2, 0xE1D1, 0xC010, 0xE242, 0x0010, 0xE240, 0x1020, 0xE281,
    0x3020, 0xE283, 0x2071, 0xE6BF, 0x1070, 0xE6BF, 0x3073, 0xE6BF,
    0x007C, 0xE6BF, 0xF3F9, 0xEB01, 0x01B4, 0xE1C4, 0xF000, 0xE320,
    0x0085, 0xEA00, 0x01F4, 0xE1D4, 0xF176, 0xEB01, 0x1018, 0xE594,
    0x3005, 0xE1A0, 0x0002, 0xE350, 0x1001, 0xE281, 0x2001, 0xE1A0,
    0x3196, 0xE0E2, 0x31C2, 0xE1A0, 0x2FC2, 0xE043, 0x2202, 0xE042,
    0x1002, 0xE081, 0x1018, 0xE584, 0x101C, 0xE594, 0x2001, 0xE281,
    0x1005, 0xE1A0, 0x3002, 0xE1A0, 0x1296, 0xE0E3, 0x12C3, 0xE1A0,
    0x1FC3, 0xE041, 0x1201, 0xE041, 0x1101, 0xE082, 0x101C, 0xE584,
    0x5018, 0x0584, 0x006C, 0x0A00, 0x0006, 0xE350, 0x006A, 0x1A00,
    0x5F1F, 0xEB02, 0x5018, 0xE584, 0x501C, 0xE584, 0x4004, 0xE284,
    0x0002, 0xE3A0, 0x0021, 0xE884, 0x0198, 0xE59F, 0x5F87, 0xEB02,
    0xF000, 0xE320, 0xF000, 0xE320, 0x005F, 0xEA00, 0x0018, 0xE594,
    0x0001, 0xE280, 0x0008, 0xE350, 0x0018, 0xE584, 0x005A, 0xDA00,
    0x5018, 0xE584, 0x501C, 0xE584, 0x4004, 0xE284, 0x0003, 0xE3A0,
    0x0021, 0xE884, 0x0054, 0xEA00, 0x001C, 0xE594, 0x0001, 0xE280,
    0x0004, 0xE350, 0x001C, 0xE584, 0x0007, 0xDA00, 0x0018, 0xE594,
    0x0001, 0xE280, 0x1FC0, 0xE1A0, 0x1F21, 0xE080, 0x1003, 0xE3C1,
    0x0001, 0xE040, 0x1018, 0xE284, 0x0021, 0xE881, 0x0008, 0xE594,
    0x0001, 0xE280, 0x005A, 0xE350, 0x0008, 0xE584, 0x0042, 0xDA00,
    0x5018, 0xE584, 0x501C, 0xE584, 0x4004, 0xE284, 0x0004, 0xE3A0,
    0x0021, 0xE884, 0x003C, 0xEA00, 0x001C, 0xE594, 0x0001, 0xE280,
    0x0008, 0xE350, 0x001C, 0xE584, 0x0037, 0xDA00, 0x5018, 0xE584,
    0x501C, 0xE584, 0x4004, 0xE284, 0x0005, 0xE3A0, 0x0021, 0xE884,
    0x0031, 0xEA00, 0x0018, 0xE594, 0x0008, 0xE350, 0x0001, 0xB280,
    0x0018, 0xB584, 0x0008, 0xBA00, 0x001C, 0xE594, 0x10B8, 0xE59F,
    0x0001, 0xE280, 0x2091, 0xE0C1, 0x20C1, 0xE1A0, 0x1FC1, 0xE042,
    0x1101, 0xE041, 0x0101, 0xE080, 0x001C, 0xE584, 0x0008, 0xE594,
    0x0001, 0xE280, 0x0038, 0xE350, 0x0008, 0xE584, 0x001E, 0xDA00,
    0x5018, 0xE584, 0x501C, 0xE584, 0x4004, 0xE284, 0x0006, 0xE3A0,
    0x0021, 0xE884, 0x2000, 0xE3E0, 0x101E, 0xE3A0, 0x0000, 0xE3A0,
    0xEC61, 0xEB01, 0x2000, 0xE3E0, 0x101E, 0xE3A0, 0x0001, 0xE3A0,
    0xEC5D, 0xEB01, 0xF000, 0xE320, 0xF000, 0xE320, 0x000E, 0xEA00,
    0xF000, 0xE320, 0xA109, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0009, 0x0A00, 0x0008, 0xE594, 0x0001, 0xE280, 0x000A, 0xE350,
    0x0008, 0xE584, 0x0004, 0xDA00, 0x5018, 0xE584, 0x501C, 0xE584,
    0x4004, 0xE284, 0x0007, 0xE3A0, 0x0021, 0xE884, 0x0000, 0xE3A0,
    0x8070, 0xE8BD, 0x8889, 0x8888, 0x00CD, 0x0100, 0xAAAB, 0x2AAA,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "002c0ac8": 0x002C0AC8,
    "002bf6d0": 0x002BF6D0,
    "0029e2f4": 0x0029E2F4,
    "0029d8fc": 0x0029D8FC,
    "002b9008": 0x002B9008,
    "002b91c4": 0x002B91C4,
    "0029c660": 0x0029C660,
    "00289924": 0x00289924,
}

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

    state = 0x01900000
    uc.mem_write(state + 0x04, struct.pack("<ii", cfg["st"], cfg["sub"]))
    uc.mem_write(state + 0x14, struct.pack("<h", cfg["dlg"]))
    uc.mem_write(state + 0x18, struct.pack("<iii", cfg["a18"], cfg["a1c"], cfg["a20"]))

    rect_obj = 0x01920000
    rect_sub = 0x01921000
    uc.mem_write(rect_obj + 0x08, struct.pack("<HH", 100, 200))
    uc.mem_write(rect_obj + 0x0C, struct.pack("<I", rect_sub))
    uc.mem_write(rect_sub + 0x00, struct.pack("<HH", 300, 400))

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["002c0ac8"]:
            call_log.append(("2c0ac8",))
            uc_inst.reg_write(UC_ARM_REG_R0, state)
        elif address == STUBS["002bf6d0"]:
            call_log.append(("2bf6d0", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            uc_inst.reg_write(UC_ARM_REG_R0, rect_obj)
        elif address == STUBS["0029e2f4"]:
            call_log.append((
                "29e2f4",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
            ))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x1234)
        elif address == STUBS["0029d8fc"]:
            call_log.append(("29d8fc", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_d8fc"])
        elif address == STUBS["002b9008"]:
            call_log.append(("2b9008",))
        elif address == STUBS["002b91c4"]:
            call_log.append(("2b91c4", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["0029c660"]:
            call_log.append((
                "29c660",
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
            ))
        elif address == STUBS["00289924"]:
            call_log.append(("289924",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_9924"])

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)

    uc.emu_start(entry, halt_addr, count=20000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    out_mem = bytes(uc.mem_read(state, 0x24))
    return ret, call_log, out_mem


CASES = [
    {"st": 0, "sub": 0, "dlg": 0, "a18": 0, "a1c": 0, "a20": 59, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 0, "sub": 4, "dlg": 0, "a18": 7, "a1c": 2, "a20": 10, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 0, "sub": 5, "dlg": 0, "a18": 7, "a1c": 2, "a20": 10, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 1, "sub": 0, "dlg": 42, "a18": 14, "a1c": 59, "a20": 0, "ret_d8fc": 2, "ret_9924": 0},
    {"st": 1, "sub": 0, "dlg": 42, "a18": 3, "a1c": 5, "a20": 0, "ret_d8fc": 6, "ret_9924": 0},
    {"st": 1, "sub": 0, "dlg": 42, "a18": 3, "a1c": 5, "a20": 0, "ret_d8fc": 1, "ret_9924": 0},
    {"st": 2, "sub": 0, "dlg": 0, "a18": 7, "a1c": 0, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 2, "sub": 0, "dlg": 0, "a18": 8, "a1c": 0, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 3, "sub": 89, "dlg": 0, "a18": 3, "a1c": 4, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 3, "sub": 90, "dlg": 0, "a18": 3, "a1c": 4, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 4, "sub": 0, "dlg": 0, "a18": 0, "a1c": 7, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 4, "sub": 0, "dlg": 0, "a18": 0, "a1c": 8, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 5, "sub": 55, "dlg": 0, "a18": 7, "a1c": 11, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 5, "sub": 56, "dlg": 0, "a18": 8, "a1c": 11, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 6, "sub": 9, "dlg": 0, "a18": 0, "a1c": 0, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
    {"st": 6, "sub": 10, "dlg": 0, "a18": 0, "a1c": 0, "a20": 0, "ret_d8fc": 0, "ret_9924": 1},
    {"st": 7, "sub": 0, "dlg": 0, "a18": 0, "a1c": 0, "a20": 0, "ret_d8fc": 0, "ret_9924": 0},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestScriptVmFunc00221214(unittest.TestCase):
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
            ("wrong_mod60", "% 60;", "% 59;"),
            ("wrong_rect_off", "p0 - 0x10", "p0 - 0x12"),
            ("wrong_se_id", "0x010000cdu", "0x010000ceu"),
            ("wrong_sub90", "sub > 90", "sub > 89"),
            ("wrong_fade30", "fn_29c660(0u, 0x1eu, -1);", "fn_29c660(0u, 0x1fu, -1);"),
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
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestScriptVmFunc00221214)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
