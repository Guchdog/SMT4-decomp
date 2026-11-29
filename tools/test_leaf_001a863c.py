#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_001a863c (0x001a863c)."""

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

FUNC_NAME = "engine_func_001a863c"
ORIG_ADDR = 0x001A863C
ORIG_HALFWORDS = [
    0x0000, 0xE3A0, 0x4010, 0xE92D, 0x7E14, 0xEB03, 0xA785, 0xEBFF,
    0x9234, 0xEB01, 0x3490, 0xEB05, 0x001C, 0xE3A0, 0x71F2, 0xEB04,
    0x1003, 0xE3A0, 0x001C, 0xE3A0, 0x7513, 0xEB04, 0x1004, 0xE3A0,
    0x001C, 0xE3A0, 0x7510, 0xEB04, 0x0F55, 0xE28F, 0x75EB, 0xEB04,
    0x4164, 0xE59F, 0x0288, 0xE584, 0x0E16, 0xE28F, 0x75E7, 0xEB04,
    0x028C, 0xE584, 0x3010, 0xE3A0, 0x2001, 0xE3A0, 0x1FA5, 0xE284,
    0x0E16, 0xE28F, 0x75E5, 0xEB04, 0x0290, 0xE584, 0x3010, 0xE3A0,
    0x2001, 0xE3A0, 0x1FA7, 0xE284, 0x0F57, 0xE28F, 0x75DF, 0xEB04,
    0x0298, 0xE584, 0x3010, 0xE3A0, 0x2001, 0xE3A0, 0x1FA9, 0xE284,
    0x0F57, 0xE28F, 0x75D9, 0xEB04, 0x02A0, 0xE584, 0x3010, 0xE3A0,
    0x2001, 0xE3A0, 0x1FAB, 0xE284, 0x0F57, 0xE28F, 0x75D3, 0xEB04,
    0x02A8, 0xE584, 0x3010, 0xE3A0, 0x2001, 0xE3A0, 0x1FAD, 0xE284,
    0x0F57, 0xE28F, 0x75CD, 0xEB04, 0x02B0, 0xE584, 0x3010, 0xE3A0,
    0x2001, 0xE3A0, 0x1FAF, 0xE284, 0x0F57, 0xE28F, 0x75C7, 0xEB04,
    0x02B8, 0xE584, 0x3010, 0xE3A0, 0x2001, 0xE3A0, 0x1FB1, 0xE284,
    0x0F57, 0xE28F, 0x75C1, 0xEB04, 0x02C0, 0xE584, 0x3010, 0xE3A0,
    0x2001, 0xE3A0, 0x1FB3, 0xE284, 0x0F57, 0xE28F, 0x75BB, 0xEB04,
    0x02C8, 0xE584, 0x3010, 0xE3A0, 0x2001, 0xE3A0, 0x1FB5, 0xE284,
    0x0F57, 0xE28F, 0x75B5, 0xEB04, 0x02D0, 0xE584, 0x3010, 0xE3A0,
    0x2001, 0xE3A0, 0x1FB7, 0xE284, 0x0F56, 0xE28F, 0x75AF, 0xEB04,
    0x02D8, 0xE584, 0x3010, 0xE3A0, 0x2001, 0xE3A0, 0x1FB9, 0xE284,
    0x0F55, 0xE28F, 0x75A9, 0xEB04, 0x02E0, 0xE584, 0x3010, 0xE3A0,
    0x2001, 0xE3A0, 0x1FBB, 0xE284, 0x0F54, 0xE28F, 0x75A3, 0xEB04,
    0x02E8, 0xE584, 0x3010, 0xE3A0, 0x2001, 0xE3A0, 0x1FBD, 0xE284,
    0x0F53, 0xE28F, 0x759D, 0xEB04, 0x02F0, 0xE584, 0x4010, 0xE8BD,
    0x2D1B, 0xEA00, 0x616D, 0x2F70, 0x6C61, 0x2F6C, 0x616D, 0x7370,
    0x7379, 0x735F, 0x7263, 0x622E, 0x0066, 0x0000, 0xF91C, 0x0049,
    0x616D, 0x2F70, 0x6C61, 0x2F6C, 0x616D, 0x7370, 0x7379, 0x6D5F,
    0x7365, 0x6D2E, 0x6D62, 0x0000, 0x616D, 0x2F70, 0x6C61, 0x2F6C,
    0x6164, 0x616D, 0x6567, 0x622E, 0x6D61, 0x0000, 0x6C70, 0x7961,
    0x7265, 0x615F, 0x6D72, 0x2F73, 0x7261, 0x306D, 0x2E30, 0x6162,
    0x006D, 0x0000, 0x6C70, 0x7961, 0x7265, 0x615F, 0x6D72, 0x2F73,
    0x7261, 0x306D, 0x2E31, 0x6162, 0x006D, 0x0000, 0x6C70, 0x7961,
    0x7265, 0x615F, 0x6D72, 0x2F73, 0x7261, 0x306D, 0x2E32, 0x6162,
    0x006D, 0x0000, 0x6C70, 0x7961, 0x7265, 0x615F, 0x6D72, 0x2F73,
    0x7261, 0x306D, 0x2E33, 0x6162, 0x006D, 0x0000, 0x616D, 0x2F70,
    0x6C61, 0x2F6C, 0x6C70, 0x725F, 0x6E69, 0x5F67, 0x6E69, 0x622E,
    0x6D61, 0x0000, 0x616D, 0x2F70, 0x6C61, 0x2F6C, 0x6C70, 0x725F,
    0x6E69, 0x5F67, 0x756F, 0x2E74, 0x6162, 0x006D, 0x616D, 0x2F70,
    0x6C61, 0x2F6C, 0x7261, 0x6165, 0x6E5F, 0x7865, 0x2E74, 0x6162,
    0x006D, 0x0000, 0x616D, 0x2F70, 0x6C61, 0x2F6C, 0x7261, 0x685F,
    0x7469, 0x622E, 0x6D61, 0x0000, 0x616D, 0x2F70, 0x6E75, 0x7469,
    0x752F, 0x3030, 0x2E31, 0x6162, 0x006D, 0x0000, 0x616D, 0x2F70,
    0x6E75, 0x7469, 0x752F, 0x3030, 0x2E32, 0x6162, 0x006D, 0x0000,
    0x616D, 0x2F70, 0x6E75, 0x7469, 0x752F, 0x3030, 0x2E34, 0x6162,
    0x006D, 0x0000, 0x616D, 0x2F70, 0x6E75, 0x7469, 0x752F, 0x3030,
    0x2E35, 0x6162, 0x006D, 0x0000,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "engine_func_00287e9c": 0x00287E9C,
    "engine_func_00192464": 0x00192464,
    "engine_func_0020cf24": 0x0020CF24,
    "engine_func_002f5898": 0x002F5898,
    "AsdTMTexTable_func_002c4e28": 0x002C4E28,
    "engine_func_002c5ab8": 0x002C5AB8,
    "script_vm_func_002c5e2c": 0x002C5E2C,
    "engine_func_002c5e3c": 0x002C5E3C,
    "engine_func_001b3c40": 0x001B3C40,
}

G_PTR = 0x0049F91C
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
            if rtype in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                word = struct.unpack_from("<I", buf, r_off)[0]
                imm = ((target - (place + 8)) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, r_off, (word & 0xFF000000) | imm)
            elif rtype == 2:  # R_ARM_ABS32
                addend = struct.unpack_from("<i", buf, r_off)[0]
                struct.pack_into("<I", buf, r_off, (target + addend) & 0xFFFFFFFF)
            elif rtype == 43:  # R_ARM_MOVW_ABS_NC
                word = struct.unpack_from("<I", buf, r_off)[0]
                lo = target & 0xFFFF
                imm = ((lo & 0xF000) << 4) | (lo & 0x0FFF)
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | imm)
            elif rtype == 44:  # R_ARM_MOVT_ABS
                word = struct.unpack_from("<I", buf, r_off)[0]
                hi = (target >> 16) & 0xFFFF
                imm = ((hi & 0xF000) << 4) | (hi & 0x0FFF)
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | imm)
            elif rtype == 42:  # R_ARM_PREL31
                continue
            else:
                raise RuntimeError(f"Unsupported reloc {rtype} for {sname}")

    func_sym = [s for s in syms if s[0] == FUNC_NAME][0]
    data_chunks = [(sec_addrs[idx], bytes(buf)) for idx, buf in sec_bufs.items() if idx != text_idx]
    return CAND_BASE + func_sym[1], func_sym[2], bytes(text), data_chunks


def read_cstr(uc: Uc, addr: int) -> str:
    raw = uc.mem_read(addr, 64)
    end = raw.find(b"\x00")
    return bytes(raw[:end] if end >= 0 else raw).decode("ascii", "replace")


def run_func(is_orig: bool, entry: int, code_base: int, code_bytes: bytes, data_chunks):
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

    obj_base = G_PTR

    for saddr in STUBS.values():
        uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))  # bx lr

    call_log = []
    next_handle = [0x80001000]

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["engine_func_00287e9c"]:
            call_log.append(("287e9c", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["engine_func_00192464"]:
            call_log.append(("192464",))
        elif address == STUBS["engine_func_0020cf24"]:
            call_log.append(("20cf24",))
        elif address == STUBS["engine_func_002f5898"]:
            call_log.append(("2f5898",))
        elif address == STUBS["AsdTMTexTable_func_002c4e28"]:
            call_log.append(("2c4e28", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["engine_func_002c5ab8"]:
            call_log.append(("2c5ab8", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["script_vm_func_002c5e2c"]:
            path = read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R0))
            h = next_handle[0]
            next_handle[0] += 0x100
            call_log.append(("2c5e2c", path, h))
            uc_inst.reg_write(UC_ARM_REG_R0, h)
        elif address == STUBS["engine_func_002c5e3c"]:
            path = read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R0))
            out_sz = uc_inst.reg_read(UC_ARM_REG_R1)
            flags = uc_inst.reg_read(UC_ARM_REG_R2)
            user = uc_inst.reg_read(UC_ARM_REG_R3)
            h = next_handle[0]
            sz = 0x1000 + len(call_log)
            next_handle[0] += 0x100
            uc_inst.mem_write(out_sz, struct.pack("<I", sz))
            call_log.append(("2c5e3c", path, out_sz - obj_base, flags, user, h, sz))
            uc_inst.reg_write(UC_ARM_REG_R0, h)
        elif address == STUBS["engine_func_001b3c40"]:
            call_log.append(("1b3c40",))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)

    uc.emu_start(entry, halt_addr, count=10000)
    mem_slice = bytes(uc.mem_read(obj_base + 0x288, 0x70))
    return call_log, mem_slice


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestEngineFunc001a863c(unittest.TestCase):
    def test_differential(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        entry, _, text, data_chunks = compile_candidate(src)
        orig_out = run_func(True, ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [])
        cand_out = run_func(False, entry, CAND_BASE, text, data_chunks)
        self.assertEqual(cand_out, orig_out)

    def test_negative_controls(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        base_src = src.read_text(encoding="utf-8")
        orig_out = run_func(True, ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [])

        mutants = [
            ("wrong_tex_group", "AsdTMTexTable_func_002c4e28(0x1cu);", "AsdTMTexTable_func_002c4e28(0x1du);"),
            ("wrong_row_sub", "engine_func_002c5ab8(0x1cu, 4u);", "engine_func_002c5ab8(0x1cu, 5u);"),
            ("wrong_bf_path", '"map/all/mapsys_scr.bf"', '"map/all/mapsys_scr.b2"'),
            ("wrong_offset", "base + 0x288u", "base + 0x284u"),
            ("wrong_user_arg", "1u, 0x10u", "1u, 0x20u"),
        ]
        with tempfile.TemporaryDirectory() as td:
            for name, old, new in mutants:
                self.assertIn(old, base_src, f"Missing mutant target {name}")
                mut_path = pathlib.Path(td) / f"{name}.cpp"
                mut_path.write_text(base_src.replace(old, new, 1), encoding="utf-8")
                entry, _, text, data_chunks = compile_candidate(mut_path)
                cand_out = run_func(False, entry, CAND_BASE, text, data_chunks)
                self.assertNotEqual(cand_out, orig_out, f"Mutant {name} was not caught!")


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestEngineFunc001a863c)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: 1 case + 5/5 mutants (candidate {cand_size} B)")
