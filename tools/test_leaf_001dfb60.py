"""Unicorn differential test for ui_func_001dfb60 (0x001dfb60, 1116 B)."""
from __future__ import annotations

import pathlib
import re
import struct
import sys
import tempfile
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_HOOK_CODE, UC_PROT_ALL
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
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

FUNC_NAME = "ui_func_001dfb60"
ORIG_ADDR = 0x001DFB60
CAND_BASE = 0x001DFB60
DATA_BASE = 0x00500000
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch46_a.cpp"

ORIG_HALFWORDS = [
    0x41F0, 0xE92D, 0x5000, 0xE1A0, 0x8B02, 0xED2D, 0x83D5, 0xEB03,
    0x4000, 0xE1A0, 0x000C, 0xE590, 0x6000, 0xE3A0, 0x0000, 0xE350,
    0x0006, 0x0A00, 0x0001, 0xE350, 0x009D, 0x0A00, 0x0002, 0xE350,
    0x00D0, 0x0A00, 0x0003, 0xE350, 0x0101, 0x1A00, 0x00F3, 0xEA00,
    0x0048, 0xE594, 0x8AB5, 0xED9F, 0x0000, 0xE350, 0x001C, 0x0A00,
    0x105C, 0xE5D4, 0x0000, 0xE351, 0x0019, 0x0A00, 0x0A16, 0xED94,
    0x0AAF, 0xEDDF, 0x1000, 0xE3A0, 0x0A20, 0xEE30, 0x0A16, 0xED84,
    0xD034, 0xEB02, 0x0A16, 0xEDD4, 0x0AE0, 0xEEB4, 0xFA10, 0xEEF1,
    0x0AC0, 0x9E30, 0x0A16, 0x9D84, 0x0A09, 0xED94, 0x0A48, 0xEEB4,
    0xFA10, 0xEEF1, 0x0060, 0x1594, 0x0000, 0x1350, 0x0008, 0x0A00,
    0x1010, 0xE594, 0x0000, 0xE351, 0x0001, 0x1080, 0x0010, 0x1584,
    0x0003, 0x0A00, 0x000A, 0xAA00, 0x0000, 0xE350, 0x000A, 0xCA00,
    0x0010, 0xE584, 0x0064, 0xE5D4, 0x7001, 0xE3A0, 0x0000, 0xE350,
    0x001E, 0x0A00, 0x0070, 0xE5D4, 0x0000, 0xE350, 0x0007, 0x1A00,
    0x0003, 0xEA00, 0x0000, 0xE350, 0xFFF4, 0xCAFF, 0x0000, 0xE3A0,
    0xFFF2, 0xEAFF, 0x022C, 0xE59F, 0x6559, 0xEB03, 0x7070, 0xE5C4,
    0x006C, 0xE594, 0x1220, 0xE59F, 0x0001, 0xE280, 0x2091, 0xE0C1,
    0x2241, 0xE1A0, 0x1FC1, 0xE042, 0x2210, 0xE59F, 0x1201, 0xE041,
    0x1101, 0xE081, 0x0081, 0xE080, 0x006C, 0xE584, 0x0068, 0xE594,
    0x0001, 0xE280, 0x1000, 0xE1A0, 0x6092, 0xE0E1, 0x2241, 0xE1A0,
    0x1FC1, 0xE042, 0x1201, 0xE041, 0x0081, 0xE080, 0x0068, 0xE584,
    0x0A07, 0xED94, 0x0A48, 0xEEB4, 0xFA10, 0xEEF1, 0x0006, 0x0A00,
    0x0A73, 0xEDDF, 0x0A20, 0xEE20, 0x0A07, 0xED84, 0x0AC0, 0xEEF0,
    0x0A90, 0xEE10, 0x05FE, 0xE350, 0x8A07, 0xBD84, 0x0A0A, 0xED94,
    0x0A48, 0xEEB4, 0xFA10, 0xEEF1, 0x0032, 0x0A00, 0x0064, 0xE5D4,
    0x0000, 0xE350, 0x000F, 0x0A00, 0x0AC8, 0xEEB4, 0xFA10, 0xEEF1,
    0x0006, 0xDA00, 0x0A09, 0xEDD4, 0x1A62, 0xED9F, 0x1A01, 0xEE20,
    0x0A80, 0xEE30, 0x0A09, 0xED84, 0x1A0A, 0xED84, 0x0009, 0xEA00,
    0x0071, 0xE5D4, 0x0000, 0xE350, 0x0002, 0x1A00, 0x0168, 0xE59F,
    0x7071, 0xE5C4, 0x6522, 0xEB03, 0x0024, 0xE284, 0x0A02, 0xEC90,
    0x0A20, 0xEE30, 0x0A09, 0xED84, 0x0AC8, 0xEEB4, 0x8A53, 0xEDDF,
    0xFA10, 0xEEF1, 0x000A, 0x2A00, 0x0030, 0xE5D4, 0x8A09, 0xED84,
    0x8A0A, 0xED84, 0x0000, 0xE350, 0x0009, 0x0A00, 0x1000, 0xE3A0,
    0x0005, 0xE1A0, 0x920F, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320,
    0x0003, 0xEA00, 0x0A10, 0xEE10, 0x05FE, 0xE350, 0x8A09, 0xCDC4,
    0x8A0A, 0xCD84, 0xF000, 0xE320, 0x8862, 0xEB03, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0003, 0x0A00, 0x62FC, 0xEB03, 0x0000, 0xE350,
    0x8A09, 0x0DC4, 0x8A0A, 0x0D84, 0x0A0B, 0xED94, 0x0A48, 0xEEB4,
    0xFA10, 0xEEF1, 0x0076, 0x0A00, 0x0A35, 0xEDDF, 0x0A60, 0xEE30,
    0x0A0B, 0xED84, 0x0AC8, 0xEEB4, 0xFA10, 0xEEF1, 0x0070, 0x8A00,
    0x1044, 0xE594, 0x8A0B, 0xED84, 0x0000, 0xE351, 0x006C, 0xBA00,
    0x003C, 0xE594, 0x3B4C, 0xEB03, 0x0000, 0xE3E0, 0x0044, 0xE584,
    0x0067, 0xEA00, 0xF000, 0xE320, 0x8846, 0xEB03, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0062, 0x1A00, 0x004C, 0xE594, 0x0000, 0xE350,
    0x0005, 0x0A00, 0x1001, 0xE3A0, 0xD141, 0xEB02, 0x1002, 0xE3A0,
    0x100C, 0xE5A4, 0x003C, 0xE584, 0x0059, 0xEA00, 0x5064, 0xE59F,
    0x103C, 0xE284, 0x3001, 0xE3A0, 0x0006, 0xE891, 0x0000, 0xE595,
    0x3B72, 0xEB03, 0x0000, 0xE350, 0xF000, 0xE320, 0x0012, 0x0A00,
    0x103C, 0xE284, 0x0000, 0xE595, 0x0006, 0xE891, 0x3801, 0xE3A0,
    0x3B40, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320, 0x000C, 0xEA00,
    0x0000, 0x0000, 0x0000, 0x4000, 0x0171, 0x0100, 0x81B5, 0x1B4E,
    0x8889, 0x8888, 0x3333, 0x3F33, 0x1EB8, 0x3F45, 0x0172, 0x0100,
    0x0000, 0x3F80, 0xFBE7, 0x3E29, 0x3158, 0x0043, 0x03DC, 0xE1C4,
    0x9700, 0xEB03, 0x0064, 0xE5D4, 0x600C, 0xE584, 0x0000, 0xE350,
    0x1000, 0x13A0, 0x0032, 0x13A0, 0x96FA, 0x1B03, 0xF000, 0xE320,
    0xF000, 0xE320, 0x0032, 0xEA00, 0x0048, 0xE594, 0xD507, 0xEB02,
    0x0000, 0xE350, 0xF000, 0xE320, 0x002D, 0x0A00, 0x2048, 0xE594,
    0x0A04, 0xED94, 0x0A2D, 0xEDDF, 0x30B8, 0xE59F, 0x0010, 0xE592,
    0x1AC0, 0xEEF8, 0x1A2A, 0xED9F, 0x11F2, 0xE1D0, 0x1A10, 0xEE00,
    0x0AC0, 0xEEB8, 0x0AC0, 0xEE30, 0x0A80, 0xEE31, 0x0AC0, 0xEEBD,
    0x0A04, 0xED84, 0x11F4, 0xE1D0, 0x0A00, 0xEDD3, 0x01F6, 0xE1D0,
    0x1A10, 0xEE00, 0x1A60, 0xEEF1, 0x0A90, 0xEE00, 0x1007, 0xE3A0,
    0x0002, 0xE1A0, 0x0AC0, 0xEEB8, 0x0AE0, 0xEEF8, 0x0AC0, 0xEE31,
    0x0A20, 0xEE30, 0x0A01, 0xEE30, 0x0AC0, 0xEEBD, 0x0A05, 0xED84,
    0xD0B5, 0xEB02, 0x0003, 0xE3A0, 0x000C, 0xE584, 0x000C, 0xEA00,
    0x0048, 0xE594, 0xD4C2, 0xEB02, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0007, 0x0A00, 0x1004, 0xE3A0, 0x0000, 0xE3A0, 0x600C, 0xE584,
    0xDC1B, 0xEB02, 0x0100, 0xE1A0, 0x0A10, 0xEE00, 0x0AC0, 0xEEB8,
    0x0A16, 0xED84, 0x0000, 0xE3A0, 0x8B02, 0xECBD, 0x81F0, 0xE8BD,
    0x0000, 0x4348, 0x0000, 0x4343, 0xF7C4, 0x003F,
]

STUBS = {
    0x002C0AC8: ("get_ctx", 0),
    0x00293CA8: ("step_delta", 2),
    0x002B91C4: ("play_se", 1),
    0x002C45B8: ("on_close", 2),
    0x002C1F28: ("is_blocked", 0),
    0x002B89A0: ("is_ready", 0),
    0x002AEB2C: ("stop_snd", 1),
    0x00294334: ("load_res", 2),
    0x002AEC20: ("check_snd", 4),
    0x002AEB78: ("fade_snd", 4),
    0x002C5AB8: ("start_snd", 2),
    0x00295300: ("is_res_loaded", 1),
    0x0029423C: ("set_res_mode", 2),
    0x00295284: ("is_res_done", 1),
    0x00297004: ("rand_range", 2),
}

CTX_ADDR = 0x00610000
ARG_ADDR = 0x00611000
RES_ADDR = 0x00612000
RES_SUB_ADDR = 0x00612100
STACK_TOP = 0x00680000
RET_ADDR = 0x00100004


def parse_elf(elf_bytes: bytes):
    e_shoff = struct.unpack_from("<I", elf_bytes, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    secs = []
    for i in range(e_shnum):
        secs.append(struct.unpack_from("<10I", elf_bytes, e_shoff + i * e_shentsize))
    shstr_off = secs[e_shstrndx][4]
    shstr_size = secs[e_shstrndx][5]
    shstr = elf_bytes[shstr_off : shstr_off + shstr_size]

    def sec_name(off: int) -> str:
        end = shstr.index(0, off)
        return shstr[off:end].decode("ascii")

    sec_map = {sec_name(s[0]): (i, s) for i, s in enumerate(secs)}
    _, sym_sec = sec_map[".symtab"]
    _, str_sec = sec_map[".strtab"]
    strtab = elf_bytes[str_sec[4] : str_sec[4] + str_sec[5]]

    def sym_name(off: int) -> str:
        end = strtab.index(0, off)
        return strtab[off:end].decode("ascii", errors="replace")

    syms = []
    for j in range(sym_sec[5] // 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(
            "<IIIBBH", elf_bytes, sym_sec[4] + j * 16
        )
        syms.append((sym_name(st_name), st_value, st_size, st_info, st_shndx))
    return secs, sec_map, syms


def load_elf_text_and_rodata(elf_bytes: bytes):
    _, sec_map, syms = parse_elf(elf_bytes)
    text_idx, text_sec = sec_map[".text"]
    text = bytearray(elf_bytes[text_sec[4] : text_sec[4] + text_sec[5]])
    sec_addrs = {text_idx: CAND_BASE}
    sec_bufs = {text_idx: text}
    next_data = DATA_BASE
    for _, (idx, sec) in sec_map.items():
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

    for rname, (_, rsec) in sec_map.items():
        if rsec[1] != 9:
            continue
        target_idx = text_idx if rname == ".rel.text" else (
            sec_map[rname[4:]][0] if rname.startswith(".rel.") and rname[4:] in sec_map else None
        )
        if target_idx is None or target_idx not in sec_addrs:
            continue
        buf = sec_bufs[target_idx]
        for j in range(rsec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", elf_bytes, rsec[4] + j * 8)
            rtype = r_info & 0xFF
            rsym = r_info >> 8
            if rtype == 42:
                continue
            _, sval, _, _, shndx = syms[rsym]
            target = (sec_addrs[shndx] + sval) if shndx in sec_addrs else 0x00100000
            place = sec_addrs[target_idx] + r_off
            if rtype in (28, 29):
                word = struct.unpack_from("<I", buf, r_off)[0]
                imm = ((target - (place + 8)) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", buf, r_off, (word & 0xFF000000) | imm)
            elif rtype == 2:
                word = struct.unpack_from("<I", buf, r_off)[0]
                struct.pack_into("<I", buf, r_off, (word + target) & 0xFFFFFFFF)
            elif rtype == 43:
                word = struct.unpack_from("<I", buf, r_off)[0]
                imm16 = (target + (((word >> 4) & 0xF000) | (word & 0xFFF))) & 0xFFFF
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | ((imm16 & 0xF000) << 4) | (imm16 & 0xFFF))
            elif rtype == 44:
                word = struct.unpack_from("<I", buf, r_off)[0]
                imm16 = ((target + (((word >> 4) & 0xF000) | (word & 0xFFF))) >> 16) & 0xFFFF
                struct.pack_into("<I", buf, r_off, (word & 0xFFF0F000) | ((imm16 & 0xF000) << 4) | (imm16 & 0xFFF))
    return sec_addrs, sec_bufs


def compile_cand(src_override: str | None = None):
    text = src_override if src_override is not None else SRC_FILE.read_text(encoding="utf-8")
    m = re.search(
        r"// DECOMP_FUNC\(0x001dfb60,\s*1116\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "ui_func_001dfb60 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, case: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00380000, UC_PROT_ALL)
    uc.mem_map(0x00500000, 0x00200000, UC_PROT_ALL)

    if is_orig:
        orig_bytes = struct.pack(f"<{len(ORIG_HALFWORDS)}H", *ORIG_HALFWORDS)
        uc.mem_write(ORIG_ADDR, orig_bytes)
        entry = ORIG_ADDR
    else:
        sec_addrs, sec_bufs = cand_data
        for idx, buf in sec_bufs.items():
            uc.mem_write(sec_addrs[idx], bytes(buf))
        entry = CAND_BASE

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_C1_C0_2, uc.reg_read(UC_ARM_REG_C1_C0_2) | 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, ARG_ADDR)

    uc.mem_write(0x00433158, struct.pack("<I", case.get("g433158", 0xCAFE0001)))
    uc.mem_write(0x003FF7C4, struct.pack("<f", case.get("g3ff7c4", 12.5)))

    ctx = bytearray(0x80)
    struct.pack_into("<i", ctx, 0x0C, case["state"])
    struct.pack_into("<i", ctx, 0x10, case.get("x10", 100))
    struct.pack_into("<i", ctx, 0x14, case.get("y14", 0))
    struct.pack_into("<f", ctx, 0x1C, case.get("f1c", 0.0))
    struct.pack_into("<f", ctx, 0x24, case.get("f24", 0.0))
    struct.pack_into("<f", ctx, 0x28, case.get("f28", 0.0))
    struct.pack_into("<f", ctx, 0x2C, case.get("f2c", 0.0))
    ctx[0x30] = case.get("b30", 0)
    struct.pack_into("<I", ctx, 0x3C, case.get("u3c", 0x1111))
    struct.pack_into("<I", ctx, 0x40, case.get("u40", 0x2222))
    struct.pack_into("<i", ctx, 0x44, case.get("i44", 0))
    struct.pack_into("<I", ctx, 0x48, case.get("h48", 0))
    struct.pack_into("<I", ctx, 0x4C, case.get("v4c", 0))
    struct.pack_into("<f", ctx, 0x58, case.get("f58", 0.0))
    ctx[0x5C] = case.get("b5c", 0)
    struct.pack_into("<i", ctx, 0x60, case.get("i60", 0))
    ctx[0x64] = case.get("b64", 0)
    struct.pack_into("<i", ctx, 0x68, case.get("i68", 0))
    struct.pack_into("<i", ctx, 0x6C, case.get("i6c", 0))
    ctx[0x70] = case.get("b70", 0)
    ctx[0x71] = case.get("b71", 0)
    uc.mem_write(CTX_ADDR, bytes(ctx))

    res = bytearray(0x20)
    struct.pack_into("<I", res, 0x10, RES_SUB_ADDR)
    uc.mem_write(RES_ADDR, bytes(res))
    sub = bytearray(0x20)
    struct.pack_into("<hhh", sub, 0x12, case.get("dx", 20), case.get("dy1", 5), case.get("dy2", 15))
    uc.mem_write(RES_SUB_ADDR, bytes(sub))

    calls = []

    def hook(uc_inst, addr, size, _):
        if addr in STUBS:
            name, nargs = STUBS[addr]
            regs = [
                uc_inst.reg_read(UC_ARM_REG_R0),
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
            ]
            calls.append((name, tuple(regs[:nargs])))
            if name == "get_ctx":
                uc_inst.reg_write(UC_ARM_REG_R0, CTX_ADDR)
            elif name == "step_delta":
                uc_inst.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", case.get("delta", 1.5)))[0])
            elif name == "is_blocked":
                uc_inst.reg_write(UC_ARM_REG_R0, case.get("blocked", 0))
            elif name == "is_ready":
                uc_inst.reg_write(UC_ARM_REG_R0, case.get("ready", 0))
            elif name == "load_res":
                uc_inst.reg_write(UC_ARM_REG_R0, RES_ADDR)
            elif name == "check_snd":
                uc_inst.reg_write(UC_ARM_REG_R0, case.get("check_snd", 0))
            elif name == "is_res_loaded":
                uc_inst.reg_write(UC_ARM_REG_R0, case.get("res_loaded", 0))
            elif name == "is_res_done":
                uc_inst.reg_write(UC_ARM_REG_R0, case.get("res_done", 0))
            elif name == "rand_range":
                uc_inst.reg_write(UC_ARM_REG_R0, case.get("rand_val", 3))
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.emu_start(entry, RET_ADDR, count=50000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    out_ctx = bytes(uc.mem_read(CTX_ADDR, 0x80))
    return ret, out_ctx, calls


CASES = [
    {"state": 0, "h48": RES_ADDR, "b5c": 1, "f58": 3.0, "delta": 1.5, "f24": 0.5, "i60": -30, "x10": 10, "b64": 1, "b70": 0, "i6c": 148, "i68": 28, "f1c": -1.2, "f28": 0.2, "f2c": 0.1, "i44": 2},
    {"state": 0, "h48": RES_ADDR, "b5c": 1, "f58": 1.0, "delta": 5.0, "f24": 0.5, "i60": 30, "x10": -10, "b64": 1, "b70": 1, "b71": 0, "f1c": 2.0, "f28": -0.6, "b30": 1, "blocked": 1, "ready": 0},
    {"state": 0, "h48": 0, "b64": 0, "f24": 0.8, "f28": 0.5, "f2c": 0.5, "i44": -1},
    {"state": 1, "blocked": 1},
    {"state": 1, "blocked": 0, "v4c": 0x1234},
    {"state": 1, "blocked": 0, "v4c": 0, "check_snd": 1, "b64": 1},
    {"state": 1, "blocked": 0, "v4c": 0, "check_snd": 0, "b64": 0},
    {"state": 2, "h48": RES_ADDR, "res_loaded": 1, "x10": 10, "dx": 50, "dy1": 10, "dy2": 25},
    {"state": 2, "h48": RES_ADDR, "res_loaded": 0},
    {"state": 3, "h48": RES_ADDR, "res_done": 1, "rand_val": 5},
    {"state": 4},
]

MUTANTS = [
    ("m1_mod150", "*p6c = (*p6c + 1) % 150;", "*p6c = (*p6c + 1) % 15;"),
    ("m2_mod30", "*p68 = (*p68 + 1) % 30;", "*p68 = (*p68 + 1) % 15;"),
    ("m3_state2_200", "200.0f - static_cast<float>(dx)", "100.0f - static_cast<float>(dx)"),
    ("m4_f28_077", "*f28 *= 0.77f;", "*f28 *= 0.5f;"),
    ("m5_state3_shl", "fn_00297004(0, 4) << 2", "fn_00297004(0, 4) << 1"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, c in enumerate(CASES):
        r_o, ctx_o, calls_o = run_case(True, None, c)
        r_c, ctx_c, calls_c = run_case(False, cand, c)
        assert r_o == r_c, f"case {i} ret mismatch: {r_o} vs {r_c}"
        assert ctx_o == ctx_c, f"case {i} ctx mismatch"
        assert calls_o == calls_c, f"case {i} calls mismatch: {calls_o} vs {calls_c}"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        diff = False
        for c in CASES:
            if run_case(True, None, c) != run_case(False, m_cand, c):
                diff = True
                break
        assert diff, f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
