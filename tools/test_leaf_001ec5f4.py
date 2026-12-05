#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for camp_func_001ec5f4 (0x001ec5f4)."""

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

FUNC_NAME = "camp_func_001ec5f4"
ORIG_ADDR = 0x001EC5F4
ORIG_HALFWORDS = [
    0x4FF0, 0xE92D, 0x4000, 0xE1A0, 0x7B03, 0xE280, 0x8B03, 0xE280,
    0x5C0D, 0xE280, 0x924C, 0xE59F, 0xD054, 0xE24D, 0x0B03, 0xE280,
    0x00F8, 0xE280, 0x6B03, 0xE284, 0xA00D, 0xE1A0, 0xB002, 0xE3A0,
    0x70EC, 0xE287, 0x80F4, 0xE288, 0x6F5A, 0xE286, 0x004C, 0xE58D,
    0x0065, 0xE5D5, 0x0000, 0xE350, 0x0084, 0x1A00, 0x0D68, 0xE594,
    0x0000, 0xE350, 0x0002, 0x0A00, 0x0001, 0xE350, 0x0079, 0x1A00,
    0x006D, 0xEA00, 0xF000, 0xE320, 0xD01C, 0xEBFE, 0x0025, 0xE3A0,
    0xF000, 0xE320, 0xAC0F, 0xEB02, 0xF000, 0xE320, 0xF000, 0xE320,
    0xA4D2, 0xEB02, 0x2000, 0xE3A0, 0x1007, 0xE1A0, 0x0F76, 0xE28F,
    0xAC1E, 0xEB02, 0x2000, 0xE3A0, 0x1ECF, 0xE284, 0x0E1E, 0xE28F,
    0xAC1A, 0xEB02, 0x2000, 0xE3A0, 0x1008, 0xE1A0, 0x0F7A, 0xE28F,
    0xAC16, 0xEB02, 0x104C, 0xE59D, 0x2000, 0xE3A0, 0x0F7B, 0xE28F,
    0xAC12, 0xEB02, 0x0039, 0xE3A0, 0xF000, 0xE320, 0x61D8, 0xEB03,
    0x1000, 0xE3A0, 0x0039, 0xE3A0, 0xE6D0, 0xEB02, 0xF000, 0xE320,
    0xF000, 0xE320, 0xB4D6, 0xEB01, 0x0004, 0xE58D, 0xF000, 0xE320,
    0xB4CB, 0xEB01, 0x0000, 0xE58D, 0xF000, 0xE320, 0xDAAB, 0xEB01,
    0x1000, 0xE1A0, 0x0000, 0xE599, 0x20D0, 0xE1CD, 0x0048, 0xE280,
    0x4366, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320, 0xDAA3, 0xEB01,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0003, 0x1A00, 0x0000, 0xE599,
    0x1014, 0xE3A0, 0x0080, 0xE280, 0x5D04, 0xEB03, 0xF000, 0xE320,
    0xB42E, 0xEB01, 0x0000, 0xE350, 0x0D60, 0xE5C4, 0x0016, 0x0A00,
    0x0020, 0xE3A0, 0xB41F, 0xEB01, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0011, 0x0A00, 0x000D, 0xE1A0, 0x4F36, 0xEB00, 0x0000, 0xE599,
    0x2014, 0xE3A0, 0x1080, 0xE280, 0x0038, 0xE28A, 0x54B4, 0xFA03,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0007, 0x0A00, 0x0000, 0xE599,
    0x09B0, 0xE1D0, 0x0000, 0xE350, 0x0007, 0x0A00, 0xB498, 0xEB01,
    0x0000, 0xE599, 0x0048, 0xE280, 0xB486, 0xEB01, 0x0D68, 0xE594,
    0x0001, 0xE280, 0x0000, 0xE586, 0x0022, 0xEA00, 0xF000, 0xE320,
    0xB49F, 0xEB01, 0x0050, 0xE58D, 0xF000, 0xE320, 0xB494, 0xEB01,
    0x2000, 0xE1A0, 0x0000, 0xE599, 0x3050, 0xE59D, 0x1000, 0xE3A0,
    0x0048, 0xE280, 0x4331, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320,
    0xB483, 0xEB01, 0x0000, 0xE599, 0x0048, 0xE280, 0xB471, 0xEB01,
    0x0000, 0xE599, 0x1014, 0xE3A0, 0x0080, 0xE280, 0x5CCF, 0xEB03,
    0xF000, 0xE320, 0xF000, 0xE320, 0xFFE3, 0xEAFF, 0x0CEC, 0xE594,
    0x0000, 0xE350, 0x0007, 0x0A00, 0x0CF0, 0xE594, 0x0000, 0xE350,
    0x0CF4, 0x1594, 0x0000, 0x1350, 0x0002, 0x0A00, 0x0CF8, 0xE594,
    0x0000, 0xE350, 0xB000, 0x1586, 0x0078, 0xE59F, 0x1000, 0xE3A0,
    0x3B11, 0xEB03, 0xF000, 0xE320, 0xF000, 0xE320, 0xFF77, 0xEAFF,
    0xD054, 0xE28D, 0x8FF0, 0xE8BD, 0xDAA8, 0x0043, 0x6163, 0x706D,
    0x432F, 0x6365, 0x7449, 0x6D65, 0x6154, 0x6C62, 0x2E65, 0x6274,
    0x006C, 0x0000, 0x6163, 0x706D, 0x432F, 0x6365, 0x6E55, 0x6F69,
    0x546E, 0x6261, 0x656C, 0x742E, 0x6C62, 0x0000, 0x6163, 0x706D,
    0x432F, 0x6365, 0x614D, 0x6E69, 0x735F, 0x7263, 0x622E, 0x0066,
    0x6163, 0x706D, 0x432F, 0x6365, 0x614D, 0x6E69, 0x6D5F, 0x6773,
    0x6D2E, 0x6D62, 0x0000, 0x0000, 0x9680, 0x0098,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

STUBS = {
    "001a06d4": 0x001A06D4,
    "002976ac": 0x002976AC,
    "002959c4": 0x002959C4,
    "00297704": 0x00297704,
    "AsdTMTexTable_func_002c4e28": 0x002C4E28,
    "002a6214": 0x002A6214,
    "00259a38": 0x00259A38,
    "00259a18": 0x00259A18,
    "002631a4": 0x002631A4,
    "002bd4a4": 0x002BD4A4,
    "002c3b44": 0x002C3B44,
    "002597f4": 0x002597F4,
    "002597cc": 0x002597CC,
    "0020043c": 0x0020043C,
    "002c1a48": 0x002C1A48,
    "002599f8": 0x002599F8,
    "002599bc": 0x002599BC,
    "002bb490": 0x002BB490,
}

G_PTR = 0x0043DAA8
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


def read_cstr(uc: Uc, addr: int) -> str:
    raw = uc.mem_read(addr, 64)
    end = raw.find(b"\x00")
    return bytes(raw[:end] if end >= 0 else raw).decode("ascii", "replace")


def run_case(is_orig: bool, entry: int, code_base: int, code_bytes: bytes, data_chunks, cfg: dict):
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

    state_base = 0x01900000
    g_obj = 0x01920000
    uc.mem_write(G_PTR, struct.pack("<I", g_obj))
    uc.mem_write(state_base + 0xD65, bytes([cfg["init_done"]]))
    uc.mem_write(state_base + 0xD68, struct.pack("<I", cfg["init_state"]))
    for idx, val in enumerate(cfg["ptrs"]):
        uc.mem_write(state_base + 0xCEC + idx * 4, struct.pack("<I", val))
    uc.mem_write(g_obj + 0x90, struct.pack("<H", cfg["g_flag90"]))

    for name, saddr in STUBS.items():
        if name == "002c1a48" and is_orig:
            uc.mem_write(saddr, struct.pack("<HH", 0x4770, 0x4770))
        else:
            uc.mem_write(saddr, struct.pack("<I", 0xE12FFF1E))

    call_log = []
    sleep_count = [0]
    m_seq = list(cfg["m_seq"])

    def hook_code(uc_inst, address, size, user_data):
        if address == STUBS["001a06d4"]:
            call_log.append(("1a06d4",))
        elif address == STUBS["002976ac"]:
            call_log.append(("2976ac", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["002959c4"]:
            call_log.append(("2959c4",))
        elif address == STUBS["00297704"]:
            path = read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R0))
            dst = uc_inst.reg_read(UC_ARM_REG_R1) - state_base
            arg2 = uc_inst.reg_read(UC_ARM_REG_R2)
            call_log.append(("297704", path, dst, arg2))
        elif address == STUBS["AsdTMTexTable_func_002c4e28"]:
            call_log.append(("2c4e28", uc_inst.reg_read(UC_ARM_REG_R0)))
        elif address == STUBS["002a6214"]:
            call_log.append(("2a6214", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
        elif address == STUBS["00259a38"]:
            call_log.append(("259a38",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_a38"])
        elif address == STUBS["00259a18"]:
            call_log.append(("259a18",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_a18"])
        elif address == STUBS["002631a4"]:
            v = m_seq.pop(0) if m_seq else 0
            call_log.append(("2631a4", v))
            uc_inst.reg_write(UC_ARM_REG_R0, v)
        elif address == STUBS["002bd4a4"]:
            call_log.append((
                "2bd4a4",
                uc_inst.reg_read(UC_ARM_REG_R0) - g_obj,
                uc_inst.reg_read(UC_ARM_REG_R1),
                uc_inst.reg_read(UC_ARM_REG_R2),
                uc_inst.reg_read(UC_ARM_REG_R3),
            ))
        elif address == STUBS["002c3b44"]:
            call_log.append((
                "2c3b44",
                uc_inst.reg_read(UC_ARM_REG_R0) - g_obj,
                uc_inst.reg_read(UC_ARM_REG_R1),
            ))
        elif address == STUBS["002597f4"]:
            call_log.append(("2597f4",))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_7f4"])
        elif address == STUBS["002597cc"]:
            call_log.append(("2597cc", uc_inst.reg_read(UC_ARM_REG_R0)))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_7cc"])
        elif address == STUBS["0020043c"]:
            buf = uc_inst.reg_read(UC_ARM_REG_R0)
            uc_inst.mem_write(buf + 0x38, b"SAVE_TAG_0123456789\x00")
            call_log.append(("20043c",))
        elif address == STUBS["002c1a48"]:
            s0 = read_cstr(uc_inst, uc_inst.reg_read(UC_ARM_REG_R0))
            r1 = uc_inst.reg_read(UC_ARM_REG_R1) - g_obj
            r2 = uc_inst.reg_read(UC_ARM_REG_R2)
            call_log.append(("2c1a48", s0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg["ret_a48"])
        elif address == STUBS["002599f8"]:
            call_log.append(("2599f8",))
        elif address == STUBS["002599bc"]:
            call_log.append(("2599bc", uc_inst.reg_read(UC_ARM_REG_R0) - g_obj))
        elif address == STUBS["002bb490"]:
            call_log.append(("2bb490", uc_inst.reg_read(UC_ARM_REG_R0), uc_inst.reg_read(UC_ARM_REG_R1)))
            sleep_count[0] += 1
            if sleep_count[0] >= cfg["max_sleeps"]:
                uc_inst.mem_write(state_base + 0xD65, b"\x01")

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00100000, end=0x00500000)

    halt_addr = 0x00100000
    uc.mem_write(halt_addr, struct.pack("<I", 0xEAFFFFFE))
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_BASE + 0x00080000)
    uc.reg_write(UC_ARM_REG_LR, halt_addr)
    uc.reg_write(UC_ARM_REG_R0, state_base)

    uc.emu_start(entry, halt_addr, count=20000)
    out_state = struct.unpack("<I", uc.mem_read(state_base + 0xD68, 4))[0]
    out_flag = uc.mem_read(state_base + 0xD60, 1)[0]
    return call_log, out_state, out_flag


CASES = [
    # Already done
    {"init_done": 1, "init_state": 0, "ptrs": [0, 0, 0, 0], "g_flag90": 0, "m_seq": [0, 0], "ret_a38": 0x11, "ret_a18": 0x22, "ret_7f4": 0, "ret_7cc": 0, "ret_a48": 0, "max_sleeps": 2},
    # State 0 -> 1, m=0, ret_7f4=0
    {"init_done": 0, "init_state": 0, "ptrs": [0, 0, 0, 0], "g_flag90": 0, "m_seq": [0, 0], "ret_a38": 0x11, "ret_a18": 0x22, "ret_7f4": 0, "ret_7cc": 0, "ret_a48": 0, "max_sleeps": 2},
    # State 0, m!=0, ret_7f4=1, ret_7cc=0
    {"init_done": 0, "init_state": 0, "ptrs": [0, 0, 0, 0], "g_flag90": 0, "m_seq": [3, 1], "ret_a38": 0x11, "ret_a18": 0x22, "ret_7f4": 1, "ret_7cc": 0, "ret_a48": 0, "max_sleeps": 2},
    # State 0, ret_7f4=1, ret_7cc=1, ret_a48=0
    {"init_done": 0, "init_state": 0, "ptrs": [0, 0, 0, 0], "g_flag90": 0, "m_seq": [1, 1], "ret_a38": 0x11, "ret_a18": 0x22, "ret_7f4": 1, "ret_7cc": 1, "ret_a48": 0, "max_sleeps": 2},
    # State 0, ret_7f4=1, ret_7cc=1, ret_a48=1, g_flag90!=0
    {"init_done": 0, "init_state": 0, "ptrs": [0, 0, 0, 0], "g_flag90": 1, "m_seq": [1, 1], "ret_a38": 0x11, "ret_a18": 0x22, "ret_7f4": 1, "ret_7cc": 1, "ret_a48": 1, "max_sleeps": 2},
    # State 0, ret_7f4=1, ret_7cc=1, ret_a48=1, g_flag90==0
    {"init_done": 0, "init_state": 0, "ptrs": [0, 0, 0, 0], "g_flag90": 0, "m_seq": [1, 1], "ret_a38": 0x11, "ret_a18": 0x22, "ret_7f4": 1, "ret_7cc": 1, "ret_a48": 1, "max_sleeps": 2},
    # State 1, partial ptrs -> stays 1
    {"init_done": 0, "init_state": 1, "ptrs": [1, 2, 3, 0], "g_flag90": 0, "m_seq": [0, 0], "ret_a38": 0, "ret_a18": 0, "ret_7f4": 0, "ret_7cc": 0, "ret_a48": 0, "max_sleeps": 2},
    # State 1, all ptrs non-zero -> becomes 2
    {"init_done": 0, "init_state": 1, "ptrs": [1, 2, 3, 4], "g_flag90": 0, "m_seq": [0, 0], "ret_a38": 0, "ret_a18": 0, "ret_7f4": 0, "ret_7cc": 0, "ret_a48": 0, "max_sleeps": 2},
    # State 2 -> sleeps until done
    {"init_done": 0, "init_state": 2, "ptrs": [1, 2, 3, 4], "g_flag90": 0, "m_seq": [0, 0], "ret_a38": 0, "ret_a18": 0, "ret_7f4": 0, "ret_7cc": 0, "ret_a48": 0, "max_sleeps": 2},
]


def compile_candidate(src_path: pathlib.Path):
    with tempfile.TemporaryDirectory() as td:
        obj = pathlib.Path(td) / "cand.o"
        res = compile_tu_armv6k(src_path, obj)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")
        return load_elf_text_and_rodata(obj.read_bytes())


class TestCampFunc001ec5f4(unittest.TestCase):
    def test_differential(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        entry, _, text, data_chunks = compile_candidate(src)
        for i, cfg in enumerate(CASES):
            with self.subTest(case=i):
                orig_out = run_case(True, ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg)
                cand_out = run_case(False, entry, CAND_BASE, text, data_chunks, cfg)
                self.assertEqual(cand_out, orig_out)

    def test_negative_controls(self):
        src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
        base_src = src.read_text(encoding="utf-8")
        orig_all = [run_case(True, ORIG_ADDR, ORIG_ADDR, ORIG_BYTES, [], cfg) for cfg in CASES]

        mutants = [
            ("wrong_sleep", "0x00989680u", "0x00989681u"),
            ("wrong_tex", "AsdTMTexTable_func_002c4e28(0x39u);", "AsdTMTexTable_func_002c4e28(0x3au);"),
            ("wrong_table_path", '"camp/CecItemTable.tbl"', '"camp/CecItemTable.tb2"'),
            ("wrong_cmp_len", "fn_2c3b44(*g_ptr + 0x80u, 0x14u);", "fn_2c3b44(*g_ptr + 0x80u, 0x15u);"),
            ("wrong_state2", "*reinterpret_cast<u32*>(state + 0xd68u) = 2u;", "*reinterpret_cast<u32*>(state + 0xd68u) = 3u;"),
        ]
        with tempfile.TemporaryDirectory() as td:
            for name, old, new in mutants:
                self.assertIn(old, base_src, f"Missing mutant target {name}")
                mut_path = pathlib.Path(td) / f"{name}.cpp"
                mut_path.write_text(base_src.replace(old, new, 1), encoding="utf-8")
                entry, _, text, data_chunks = compile_candidate(mut_path)
                cand_all = [run_case(False, entry, CAND_BASE, text, data_chunks, cfg) for cfg in CASES]
                self.assertNotEqual(cand_all, orig_all, f"Mutant {name} was not caught!")


if __name__ == "__main__":
    suite = unittest.defaultTestLoader.loadTestsFromTestCase(TestCampFunc001ec5f4)
    runner = unittest.TextTestRunner(verbosity=2)
    result = runner.run(suite)
    if not result.wasSuccessful():
        sys.exit(1)
    src = REPO_ROOT / "src" / "engine" / "leaf_batch46_a.cpp"
    _, cand_size, _, _ = compile_candidate(src)
    print(f"PASS: {len(CASES)} cases + 5/5 mutants (candidate {cand_size} B)")
