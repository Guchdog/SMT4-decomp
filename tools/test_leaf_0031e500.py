#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for ui_func_0031e500 (0x0031e500)."""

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
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "ui_func_0031e500"
ORIG_ADDR = 0x0031E500
ORIG_HALFWORDS = [
    0x03BC, 0xE59F, 0x40F0, 0xE92D, 0xD09C, 0xE24D, 0x1014, 0xE280,
    0x6008, 0xE28D, 0x103E, 0xE891, 0xE020, 0xE28D, 0x103E, 0xE886,
    0x102C, 0xE280, 0x10FE, 0xE891, 0x10FE, 0xE88E, 0x104C, 0xE280,
    0x4040, 0xE28D, 0xE050, 0xE28D, 0x100E, 0xE891, 0x100E, 0xE884,
    0x105C, 0xE280, 0x10FE, 0xE891, 0x10FE, 0xE88E, 0x107C, 0xE280,
    0x0088, 0xE590, 0x000E, 0xE891, 0x007C, 0xE58D, 0x5364, 0xE59F,
    0x0070, 0xE28D, 0x7360, 0xE59F, 0x000E, 0xE880, 0x0004, 0xE595,
    0x0088, 0xE280, 0x4007, 0xE7D0, 0x0007, 0xE3A0, 0x8C94, 0xEBFE,
    0x0000, 0xE350, 0x6000, 0xE3A0, 0x0075, 0x0A00, 0x0008, 0xE3A0,
    0x8C8F, 0xEBFE, 0x0000, 0xE350, 0x0071, 0x0A00, 0x001C, 0xE595,
    0x000C, 0xE350, 0x004E, 0xAA00, 0x2000, 0xE3A0, 0x108C, 0xE28D,
    0x0088, 0xE28D, 0x8583, 0xEBFD, 0x1088, 0xE28D, 0x0A02, 0xEC91,
    0x8EB7, 0xEBFD, 0x0AC1, 0xEDDF, 0x4AC1, 0xED9F, 0x0A20, 0xEE20,
    0x0AC4, 0xEEB4, 0xFA10, 0xEEF1, 0x3ABF, 0xED9F, 0x0002, 0xE314,
    0x0ABC, 0x3DDF, 0x1A43, 0xEEB0, 0x0A20, 0x3E30, 0x0019, 0x0A00,
    0x101C, 0xE595, 0x0050, 0xE28D, 0x0101, 0xE080, 0x2A00, 0xED90,
    0x2A01, 0xED50, 0x201C, 0xE595, 0x0AB4, 0xEDDF, 0x1008, 0xE28D,
    0x0000, 0xE352, 0x0000, 0xE3A0, 0x0018, 0xDA00, 0x3100, 0xE081,
    0x1A00, 0xEDD3, 0x3AE0, 0xEE71, 0x3AC0, 0xEEF4, 0xFA10, 0xEEF1,
    0x1AA0, 0x9E71, 0x0AE1, 0x9EB4, 0xFA10, 0x9EF1, 0x000B, 0x8A00,
    0x0100, 0xE081, 0x1A00, 0xED90, 0x1A62, 0xEEB4, 0xFA10, 0xEEF1,
    0x1A43, 0x0EB0, 0x0019, 0xEA00, 0x101C, 0xE595, 0x0020, 0xE28D,
    0x0101, 0xE080, 0x2A00, 0xED90, 0x2A01, 0xED50, 0xFFE4, 0xEAFF,
    0x0001, 0xE280, 0x0006, 0xE350, 0xFFE7, 0xBAFF, 0x000F, 0xEA00,
    0x3100, 0xE081, 0x2A00, 0xEDD3, 0x1AE0, 0xEE72, 0x1AC0, 0xEEF4,
    0xFA10, 0xEEF1, 0x0006, 0x8A00, 0x1AA0, 0xEE72, 0x1AC0, 0xEEF4,
    0xFA10, 0xEEF1, 0x0002, 0xBA00, 0x0100, 0xE081, 0x1A00, 0xED90,
    0x0002, 0xEA00, 0x0001, 0xE280, 0x0006, 0xE350, 0xFFEF, 0xBAFF,
    0x4AC1, 0xEEB4, 0xFA10, 0xEEF1, 0x007A, 0x8A00, 0x2A41, 0xEEB4,
    0xFA10, 0xEEF1, 0x0001, 0x0282, 0x001C, 0x0585, 0x0020, 0x1A00,
    0x0074, 0xEA00, 0xF000, 0xE320, 0x001F, 0x1A00, 0x000A, 0xE3A0,
    0x8631, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320, 0x0043, 0x1A00,
    0x0002, 0xE3A0, 0x6A48, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0013, 0x1A00, 0x0001, 0xE3A0, 0x6A43, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0x000E, 0x1A00, 0x0009, 0xE3A0, 0x6A3E, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0009, 0x1A00, 0x000A, 0xE3A0,
    0x6A39, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320, 0x0004, 0x1A00,
    0x0000, 0xE3A0, 0x6A34, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0047, 0x0A00, 0x601C, 0xE585, 0x0052, 0xEA00, 0x000D, 0xE350,
    0x0002, 0x0A00, 0x000E, 0xE350, 0x001F, 0x0A00, 0x0040, 0xEA00,
    0x0005, 0xE3A0, 0x860C, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0x001E, 0x1A00, 0x0002, 0xE3A0, 0x6A23, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0xFFEE, 0x1AFF, 0x0001, 0xE3A0, 0x6A1E, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0xFFE9, 0x1AFF, 0x0009, 0xE3A0,
    0x6A19, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320, 0xFFE4, 0x1AFF,
    0x000A, 0xE3A0, 0x6A14, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0xFFDF, 0x1AFF, 0x0000, 0xE3A0, 0x6A0F, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0xFFDA, 0x1AFF, 0x0021, 0xEA00, 0x0006, 0xE3A0,
    0x85ED, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320, 0x0003, 0x0A00,
    0x001C, 0xE595, 0x0001, 0xE280, 0x001C, 0xE585, 0x0018, 0xEA00,
    0x0002, 0xE3A0, 0x6A00, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0xFFCB, 0x1AFF, 0x0001, 0xE3A0, 0x69FB, 0xEBFE, 0x0000, 0xE350,
    0xF000, 0xE320, 0xFFC6, 0x1AFF, 0x0009, 0xE3A0, 0x69F6, 0xEBFE,
    0x0000, 0xE350, 0xF000, 0xE320, 0xFFC1, 0x1AFF, 0x000A, 0xE3A0,
    0x69F1, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320, 0xFFBC, 0x1AFF,
    0x0000, 0xE3A0, 0x69EC, 0xEBFE, 0x0000, 0xE350, 0xF000, 0xE320,
    0xFFB7, 0x1AFF, 0x001C, 0xE595, 0x000F, 0xE350, 0x0009, 0x1A00,
    0x0004, 0xE595, 0x0002, 0xE314, 0x0088, 0xE280, 0x1007, 0xE7F0,
    0x1002, 0x0381, 0x1002, 0x13C1, 0x1000, 0xE5C0, 0x0030, 0xE59F,
    0x844C, 0xEBFE, 0x601C, 0xE585, 0xD09C, 0xE28D, 0x0004, 0xE1A0,
    0x80F0, 0xE8BD, 0x42AC, 0x0040, 0xE2A8, 0x0043, 0x4B27, 0x0002,
    0x2EE0, 0x4265, 0x0000, 0x0000, 0x0000, 0x43B4, 0x0000, 0xBF80,
    0x0000, 0x4120, 0x0170, 0x0100,
]

ORIG_BYTES = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
TU_PATH = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
CAND_BASE = 0x00500000
DATA_BASE = 0x00600000

STUB_ADDRS = {
    0x002C17D4: "fn_002c17d4",
    0x0027FBC8: "fn_0027fbc8",
    0x002820A4: "fn_002820a4",
    0x002BFFBC: "fn_002bffbc",
    0x002B902C: "fn_002b902c",
    0x002BF9E8: "fn_002bf9e8",
}

G_TABLE = 0x004042AC
G_STATE = 0x0043E2A8
SAVE_BUF = 0x00710000
FLAG_OFF = 0x88 + 0x24B27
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
        "flag_byte": 0x01, "step": 0, "hold7": 1, "hold8": 1,
        "atan_rad": 0.0, "press": set(), "down": set(),
    }
    return [
        dict(base, hold7=0, step=5),
        dict(base, hold8=0, step=5),
        dict(base, step=0, atan_rad=0.08726646),    # 5 deg -> within +/-10 of a[0]=0
        dict(base, step=0, atan_rad=1.5707963),     # 90 deg -> mismatch
        dict(base, step=0, atan_rad=-1.5707963),    # -90 -> 270 deg -> no bucket
        dict(base, step=1, atan_rad=0.0),           # repeat of b[0] -> ignored (-1.0)
        dict(base, step=1, flag_byte=0x03, atan_rad=3.14159265),  # 180 deg -> matches c[1]
        dict(base, step=12, press={10}),
        dict(base, step=12, down={2}),
        dict(base, step=13, press={5}),
        dict(base, step=13, down={9}),
        dict(base, step=14, press={6}),
        dict(base, step=14, down={0}),
        dict(base, step=15, flag_byte=0x01),
        dict(base, step=15, flag_byte=0x03),
    ]


def run_case(code_bytes: bytes, base_addr: int, case: dict, extra_sections: list[tuple[int, bytes]] | None = None) -> dict:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00000000, 0x00010000, UC_PROT_ALL)
    uc.mem_map(0x00270000, 0x000B0000, UC_PROT_ALL)
    uc.mem_map(0x00400000, 0x00050000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(SAVE_BUF, 0x00040000, UC_PROT_ALL)
    uc.mem_map(0x07FF0000, 0x00020000, UC_PROT_ALL)
    if base_addr >= 0x00440000:
        uc.mem_map(CAND_BASE, ((len(code_bytes) + 0xFFFF) & ~0xFFFF), UC_PROT_ALL)

    uc.mem_write(CAND_BASE if base_addr >= 0x00440000 else base_addr, code_bytes)
    if extra_sections:
        for addr, data in extra_sections:
            uc.mem_write(addr, data)

    for addr in STUB_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    a_tbl = [0.0, 45.0, 90.0, 135.0, 180.0, 225.0]
    b_tbl = [0.0, 45.0, 90.0, 135.0, 180.0, 225.0, 0.0, 45.0, 90.0, 135.0, 180.0, 225.0]
    c_tbl = [90.0, 180.0, 0.0, 45.0, 135.0, 225.0, 90.0, 180.0, 0.0, 45.0, 135.0, 225.0]
    uc.mem_write(G_TABLE + 0x14, struct.pack("<6f", *a_tbl))
    uc.mem_write(G_TABLE + 0x2C, struct.pack("<12f", *b_tbl))
    uc.mem_write(G_TABLE + 0x5C, struct.pack("<12f", *c_tbl))

    uc.mem_write(G_STATE + 0x04, struct.pack("<I", SAVE_BUF))
    uc.mem_write(G_STATE + 0x1C, struct.pack("<i", case["step"]))
    uc.mem_write(SAVE_BUF + FLAG_OFF, struct.pack("<B", case["flag_byte"]))

    log: list[tuple] = []

    def hook(uc_inst, address, size, user_data):
        name = STUB_ADDRS.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        if name == "fn_002c17d4":
            ret = case["hold7"] if r0 == 7 else (case["hold8"] if r0 == 8 else 0)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "fn_0027fbc8":
            uc_inst.mem_write(r0, struct.pack("<f", 1.0))
            uc_inst.mem_write(uc_inst.reg_read(UC_ARM_REG_R1), struct.pack("<f", 0.0))
        elif name == "fn_002820a4":
            uc_inst.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", case["atan_rad"]))[0])
        elif name == "fn_002bffbc":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in case["press"] else 0)
        elif name == "fn_002b902c":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in case["down"] else 0)
        elif name == "fn_002bf9e8":
            log.append((name, r0))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(base_addr, SENTINEL, count=500000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_step, = struct.unpack("<i", uc.mem_read(G_STATE + 0x1C, 4))
    out_flag = uc.mem_read(SAVE_BUF + FLAG_OFF, 1)[0]
    return {"ret": ret, "step": out_step, "flag": out_flag, "log": log}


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


class TestUiFunc0031e500(unittest.TestCase):
    def test_differential_and_mutants(self) -> None:
        cases = make_test_cases()
        orig_res = [run_case(ORIG_BYTES, ORIG_ADDR, c) for c in cases]

        cand_bytes, cand_extra, cand_addr, cand_size = build_candidate()
        cand_res = [run_case(cand_bytes, cand_addr, c, cand_extra) for c in cases]
        for idx, (c, o, r) in enumerate(zip(cases, orig_res, cand_res)):
            self.assertEqual(o, r, f"Mismatch on case {idx}: {c}")

        src = TU_PATH.read_text(encoding="utf-8")
        mutants = [
            ("wrong_rad_deg", "57.2957763671875f", "50.0f"),
            ("wrong_tol", "if (a[i] - 10.0f <= angle && a[i] + 10.0f >= angle)", "if (a[i] - 0.1f <= angle && a[i] + 0.1f >= angle)"),
            ("wrong_step12_btn", "0x002bffbc)(10u)", "0x002bffbc)(11u)"),
            ("wrong_toggle_bit", "flag_byte ^ 2u", "flag_byte ^ 4u"),
            ("wrong_snd_id", "0x002bf9e8)(0x01000170u);", "0x002bf9e8)(0x01000171u);"),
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
