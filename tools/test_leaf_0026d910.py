#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_0026d910 (0x0026d910)."""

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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "camp_func_0026d910"
ORIG_ADDR = 0x0026D910
ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x6000, 0xE1A0, 0x5000, 0xE3A0, 0x0420, 0xE59F,
    0x1001, 0xE3A0, 0x4000, 0xE590, 0x000A, 0xE3A0, 0x4FBF, 0xEB01,
    0x7410, 0xE59F, 0x0000, 0xE350, 0x00CD, 0x0A00, 0x04D2, 0xE1D4,
    0x2000, 0xE3A0, 0x0001, 0xE230, 0x0042, 0xE5C4, 0x0004, 0x0A00,
    0x0B01, 0xE284, 0x1006, 0xE3A0, 0x00C8, 0xE280, 0x4057, 0xEB01,
    0x0003, 0xEA00, 0x0B01, 0xE284, 0x1004, 0xE3A0, 0x00C8, 0xE280,
    0x4052, 0xEB01, 0x0007, 0xE1A0, 0x3A20, 0xEB01, 0x001C, 0xE594,
    0x7000, 0xE3A0, 0x8001, 0xE3A0, 0x0006, 0xE350, 0x0002, 0x0A00,
    0x0008, 0xE350, 0x0094, 0x1A00, 0x0041, 0xEA00, 0x0042, 0xE5D4,
    0x0000, 0xE350, 0x000E, 0x0A00, 0x0D25, 0xE284, 0xC47D, 0xEB00,
    0x1000, 0xE1A0, 0x0B02, 0xE284, 0x0F69, 0xE280, 0x5000, 0xE1A0,
    0xC464, 0xEB00, 0x0D25, 0xE284, 0xF000, 0xE320, 0xC61D, 0xEB00,
    0x102C, 0xE594, 0x1081, 0xE081, 0x1000, 0xE081, 0x0005, 0xE1A0,
    0x004D, 0xEA00, 0x0B02, 0xE284, 0x0F69, 0xE280, 0x5000, 0xE1A0,
    0xC614, 0xEB00, 0x0003, 0xE350, 0x0030, 0xA594, 0x0001, 0xA350,
    0x702C, 0xD584, 0x802C, 0xC584, 0x981D, 0xEB00, 0x0005, 0xE1A0,
    0xF000, 0xE320, 0xC463, 0xEB00, 0x1000, 0xE1A0, 0x0D25, 0xE284,
    0xC44C, 0xEB00, 0x0005, 0xE1A0, 0xF000, 0xE320, 0xC605, 0xEB00,
    0x0003, 0xE350, 0xF000, 0xE320, 0x0012, 0xBA00, 0x0030, 0xE594,
    0x0001, 0xE350, 0x0009, 0xDA00, 0x0005, 0xE1A0, 0xC5FD, 0xEB00,
    0x102C, 0xE594, 0x1101, 0xE041, 0x1000, 0xE081, 0x0D25, 0xE284,
    0xC4E5, 0xEB00, 0xF000, 0xE320, 0xF000, 0xE320, 0x000A, 0xEA00,
    0x1002, 0xE3A0, 0x0D25, 0xE284, 0xC4DF, 0xEB00, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0004, 0xEA00, 0x0005, 0xE1A0, 0xC5ED, 0xEB00,
    0x1000, 0xE1A0, 0x0D25, 0xE284, 0xC4D7, 0xEB00, 0x0D25, 0xE284,
    0x0050, 0xEA00, 0x0042, 0xE5D4, 0x0000, 0xE350, 0x001C, 0x0A00,
    0x0B02, 0xE284, 0x0F82, 0xE280, 0x5000, 0xE1A0, 0xC439, 0xEB00,
    0x1000, 0xE1A0, 0x0B02, 0xE284, 0x0F9B, 0xE280, 0x6000, 0xE1A0,
    0xC420, 0xEB00, 0x0005, 0xE1A0, 0xF000, 0xE320, 0xC5D9, 0xEB00,
    0x0001, 0xE350, 0xF000, 0xE320, 0x0005, 0xAA00, 0x1000, 0xE3A0,
    0x0006, 0xE1A0, 0xC4C0, 0xEB00, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0039, 0xEA00, 0x0005, 0xE1A0, 0xC5CE, 0xEB00, 0x102C, 0xE594,
    0x1081, 0xE081, 0x1000, 0xE081, 0x0006, 0xE1A0, 0xC4B6, 0xEB00,
    0x0031, 0xEA00, 0x0B02, 0xE284, 0x0F9B, 0xE280, 0x6000, 0xE1A0,
    0xC5C4, 0xEB00, 0x0004, 0xE350, 0x0030, 0xA594, 0x0001, 0xA350,
    0x702C, 0xD584, 0x802C, 0xC584, 0x97CD, 0xEB00, 0x0006, 0xE1A0,
    0xF000, 0xE320, 0xC413, 0xEB00, 0x1000, 0xE1A0, 0x0B02, 0xE284,
    0x0F82, 0xE280, 0x5000, 0xE1A0, 0xC3FA, 0xEB00, 0x0006, 0xE1A0,
    0xF000, 0xE320, 0xC5B3, 0xEB00, 0x0004, 0xE350, 0xF000, 0xE320,
    0x0012, 0xBA00, 0x0030, 0xE594, 0x0001, 0xE350, 0x0009, 0xDA00,
    0x0006, 0xE1A0, 0xC5AB, 0xEB00, 0x102C, 0xE594, 0x1101, 0xE041,
    0x1000, 0xE081, 0x0005, 0xE1A0, 0xC493, 0xEB00, 0xF000, 0xE320,
    0xF000, 0xE320, 0x000A, 0xEA00, 0x1003, 0xE3A0, 0x0005, 0xE1A0,
    0xC48D, 0xEB00, 0xF000, 0xE320, 0xF000, 0xE320, 0x0004, 0xEA00,
    0x0006, 0xE1A0, 0xC59B, 0xEB00, 0x1000, 0xE1A0, 0x0005, 0xE1A0,
    0xC485, 0xEB00, 0x0005, 0xE1A0, 0x97A1, 0xEB00, 0x5000, 0xE3A0,
    0x102C, 0xE594, 0x6105, 0xE084, 0x06C8, 0xE596, 0x978B, 0xEB00,
    0x0042, 0xE5D4, 0x0001, 0xE350, 0x06C8, 0xE596, 0x1001, 0x03A0,
    0x1000, 0x13A0, 0x9762, 0xEB00, 0x5001, 0xE285, 0x0004, 0xE355,
    0xFFF2, 0xBAFF, 0x5000, 0xE3A0, 0x102C, 0xE594, 0x6105, 0xE084,
    0x06D8, 0xE596, 0x977D, 0xEB00, 0x0042, 0xE5D4, 0x0001, 0xE350,
    0x06D8, 0xE596, 0x1001, 0x03A0, 0x1000, 0x13A0, 0x9754, 0xEB00,
    0x5001, 0xE285, 0x0018, 0xE355, 0xFFF2, 0xBAFF, 0x001C, 0xE594,
    0x0001, 0xE350, 0x96D6, 0x1B00, 0x5001, 0xE3A0, 0xF000, 0xE320,
    0x0031, 0xEA00, 0x0000, 0xE356, 0x002F, 0x0A00, 0x00C8, 0xE59F,
    0x0004, 0xE7D0, 0x0000, 0xE350, 0x002B, 0x1A00, 0xC18E, 0xEB00,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0027, 0x1A00, 0x1001, 0xE3A0,
    0x0009, 0xE3A0, 0x4EE1, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0021, 0x0A00, 0x1000, 0xE3A0, 0x0001, 0xE1A0, 0xC25E, 0xEB00,
    0x0002, 0xE3A0, 0xF000, 0xE320, 0xC23E, 0xEB00, 0x0001, 0xE3A0,
    0xF000, 0xE320, 0xC23B, 0xEB00, 0x0004, 0xE3A0, 0xF000, 0xE320,
    0xC238, 0xEB00, 0x0005, 0xE3A0, 0xF000, 0xE320, 0xC235, 0xEB00,
    0x001F, 0xE3A0, 0xF000, 0xE320, 0xC232, 0xEB00, 0x0003, 0xE3A0,
    0xF000, 0xE320, 0xC22F, 0xEB00, 0xF000, 0xE320, 0xF000, 0xE320,
    0xC1DD, 0xEB00, 0x1001, 0xE3A0, 0x000F, 0xE3A0, 0x9632, 0xEB00,
    0x0001, 0xE3A0, 0xF000, 0xE320, 0xCC8E, 0xEB00, 0x0007, 0xE1A0,
    0xF000, 0xE320, 0x3931, 0xEB01, 0x5001, 0xE3A0, 0x0005, 0xE1A0,
    0x81F0, 0xE8BD, 0xDCF0, 0x0043, 0x016D, 0x0100, 0x17F0, 0x0000,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

STUB_ADDRS = {
    0x002935EC: "fn_002935ec",
    0x002937C4: "fn_002937c4",
    0x002939A4: "fn_002939a4",
    0x00293A30: "fn_00293a30",
    0x00293A74: "fn_00293a74",
    0x00293A84: "fn_00293a84",
    0x0029E2CC: "fn_0029e2cc",
    0x0029E48C: "fn_0029e48c",
    0x0029E5C8: "fn_0029e5c8",
    0x0029E63C: "fn_0029e63c",
    0x0029EB58: "fn_0029eb58",
    0x0029EBA8: "fn_0029eba8",
    0x0029EDFC: "fn_0029edfc",
    0x0029F248: "fn_0029f248",
    0x002A0F68: "fn_002a0f68",
    0x002BC200: "fn_002bc200",
    0x002BDAC0: "fn_002bdac0",
    0x002C1830: "fn_002c1830",
}

G_CAMP_PTR = 0x0043DCF0
CAMP_ADDR = 0x00710000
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
    base = {
        "a0": 1, "btn_a": 1, "btn_9": 0, "state": 1, "s2c": 1, "s30": 2,
        "b42": 0, "b17f0": 0, "ret_29e2cc": 0, "ret_f248": 4,
    }
    return [
        dict(base, state=1, b42=0),
        dict(base, state=6, b42=0),
        dict(base, state=6, b42=1, ret_f248=2),
        dict(base, state=6, b42=1, ret_f248=3, s30=1),
        dict(base, state=6, b42=1, ret_f248=5, s30=2),
        dict(base, state=8, b42=0, ret_f248=0),
        dict(base, state=8, b42=0, ret_f248=2),
        dict(base, state=8, b42=1, ret_f248=3),
        dict(base, state=8, b42=1, ret_f248=4, s30=1),
        dict(base, state=8, b42=1, ret_f248=6, s30=2),
        dict(base, btn_a=0, a0=0),
        dict(base, btn_a=0, a0=1, b17f0=1),
        dict(base, btn_a=0, a0=1, ret_29e2cc=1),
        dict(base, btn_a=0, a0=1, btn_9=1),
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00260000, 0x00080000, UC_PROT_ALL)
    uc.mem_map(0x00430000, 0x00020000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(CAMP_ADDR, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(G_CAMP_PTR, struct.pack("<I", CAMP_ADDR))
    uc.mem_write(CAMP_ADDR + 0x1C, struct.pack("<i", case["state"]))
    uc.mem_write(CAMP_ADDR + 0x2C, struct.pack("<ii", case["s2c"], case["s30"]))
    uc.mem_write(CAMP_ADDR + 0x42, struct.pack("<B", case["b42"]))
    uc.mem_write(CAMP_ADDR + 0x17F0, struct.pack("<B", case["b17f0"]))
    for i in range(4):
        uc.mem_write(CAMP_ADDR + 0x6C8 + i * 4, struct.pack("<I", 0x100 + i))
    for i in range(24):
        uc.mem_write(CAMP_ADDR + 0x6D8 + i * 4, struct.pack("<I", 0x200 + i))

    log: list[tuple] = []

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if name == "fn_002c1830":
            ret = case["btn_a"] if r0 == 0xA else (case["btn_9"] if r0 == 9 else 0)
            log.append((name, r0, r1, ret))
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "fn_0029eba8":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, 77)
        elif name == "fn_0029f248":
            log.append((name, r0))
            uc_inst.reg_write(UC_ARM_REG_R0, case["ret_f248"])
        elif name == "fn_0029e2cc":
            log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, case["ret_29e2cc"])
        elif name in ("fn_002bdac0",):
            log.append((name, r0, r1, r2))
        elif name in ("fn_0029eb58", "fn_0029edfc", "fn_00293a30", "fn_002939a4", "fn_0029e63c", "fn_002935ec"):
            log.append((name, r0, r1))
        elif name in ("fn_00293a84", "fn_002937c4", "fn_0029e48c"):
            log.append((name,))
        else:
            log.append((name, r0))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_R0, case["a0"])
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_2c, = struct.unpack("<i", uc.mem_read(CAMP_ADDR + 0x2C, 4))
    out_42 = uc.mem_read(CAMP_ADDR + 0x42, 1)[0]
    return {"ret": ret, "s2c": out_2c, "b42": out_42, "log": log}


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


class TestCampFunc0026d910(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_toggle_snd", "0x002bc200)(0x0100016du);", "0x002bc200)(0x0100016eu);"),
            ("wrong_state6_mul", "*reinterpret_cast<const int32_t*>(g_camp + 0x2c) * 3 + c2", "*reinterpret_cast<const int32_t*>(g_camp + 0x2c) * 4 + c2"),
            ("wrong_state8_thr", "transfer_pair(0xa08u, 0xa6cu, 4, true);", "transfer_pair(0xa08u, 0xa6cu, 5, true);"),
            ("wrong_loop_24", "update_slots(0x6d8u, 24);", "update_slots(0x6d8u, 23);"),
            ("wrong_close_state", "0x002935ec)(0xfu, 1u);", "0x002935ec)(0x10u, 1u);"),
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
