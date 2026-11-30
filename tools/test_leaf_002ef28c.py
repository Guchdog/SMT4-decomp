#!/usr/bin/env python3
"""Differential Unicorn ARMv6K test for engine_func_002ef28c (0x002ef28c)."""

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

FUNC_NAME = "engine_func_002ef28c"
ORIG_ADDR = 0x002EF28C
ORIG_HALFWORDS = [
    0x47F0, 0xE92D, 0xDB05, 0xE24D, 0x68E9, 0xEBFE, 0x73BC, 0xE59F,
    0x0000, 0xE350, 0x8000, 0xE3A0, 0x0008, 0x1A00, 0x0000, 0xE3A0,
    0x5962, 0xEBFF, 0x1000, 0xE3A0, 0x0001, 0xE1A0, 0x9495, 0xEBFD,
    0x1000, 0xE3A0, 0x0001, 0xE3A0, 0x9492, 0xEBFD, 0x8000, 0xE587,
    0x0000, 0xE3A0, 0x9489, 0xEBFD, 0x000E, 0xE350, 0xF100, 0x379F,
    0x00D2, 0xEA00, 0xF318, 0x002E, 0xF3D8, 0x002E, 0xF438, 0x002E,
    0xF464, 0x002E, 0xF490, 0x002E, 0xF62C, 0x002E, 0xF62C, 0x002E,
    0xF62C, 0x002E, 0xF62C, 0x002E, 0xF62C, 0x002E, 0xF580, 0x002E,
    0xF5AC, 0x002E, 0xF5D8, 0x002E, 0xF650, 0x002E, 0x0000, 0xE3A0,
    0x9F0F, 0xEBFE, 0x9000, 0xE1A0, 0x0001, 0xE3A0, 0x9F0C, 0xEBFE,
    0xA000, 0xE1A0, 0x6000, 0xE3A0, 0x4001, 0xE3A0, 0x500D, 0xE1A0,
    0x0074, 0xE6FF, 0x8104, 0xE785, 0x2806, 0xEBFF, 0x0000, 0xE350,
    0xF000, 0xE320, 0x0008, 0x0A00, 0x10B6, 0xE1D0, 0x0001, 0xE311,
    0x0005, 0x0A00, 0x0003, 0xE5D0, 0x0000, 0xE159, 0x0002, 0xCA00,
    0x0000, 0xE15A, 0x4106, 0xA785, 0x6001, 0xA286, 0x4001, 0xE284,
    0x0C05, 0xE354, 0xFFED, 0xBAFF, 0x0000, 0xE356, 0x00B0, 0xDA00,
    0x0001, 0xE246, 0x0070, 0xE6FF, 0x460C, 0xEBFF, 0x0100, 0xE795,
    0x4070, 0xE6FF, 0xB43D, 0xEBFE, 0x2000, 0xE3A0, 0x1004, 0xE1A0,
    0xB42D, 0xEBFE, 0x1001, 0xE3A0, 0x0000, 0xE3A0, 0x9455, 0xEBFD,
    0x1004, 0xE1A0, 0x0001, 0xE3A0, 0x8000, 0xE587, 0x9451, 0xEBFD,
    0xF000, 0xE320, 0xF000, 0xE320, 0x0094, 0xEA00, 0x0001, 0xE3A0,
    0x9446, 0xEBFD, 0x2000, 0xE3A0, 0x1002, 0xE1A0, 0x8BF8, 0xEBFD,
    0x4000, 0xE1A0, 0xF000, 0xE320, 0x688B, 0xEBFE, 0x0004, 0xE1A0,
    0xF000, 0xE320, 0x6825, 0xEBFE, 0x1004, 0xE1A0, 0x0002, 0xE3A0,
    0x9440, 0xEBFD, 0x2001, 0xE3A0, 0x1000, 0xE3A0, 0x0004, 0xE1A0,
    0x6250, 0xEBFD, 0x1002, 0xE3A0, 0x0000, 0xE3A0, 0x9439, 0xEBFD,
    0x8000, 0xE587, 0xF000, 0xE320, 0x007C, 0xEA00, 0x0002, 0xE3A0,
    0x942E, 0xEBFD, 0x2000, 0xE3A0, 0x100F, 0xE3A0, 0x6245, 0xEBFD,
    0x1003, 0xE3A0, 0x0000, 0xE3A0, 0x942E, 0xEBFD, 0x8000, 0xE587,
    0xF000, 0xE320, 0x0071, 0xEA00, 0x0000, 0xE597, 0x0001, 0xE280,
    0x000F, 0xE350, 0x0000, 0xE587, 0x006C, 0xBA00, 0x1004, 0xE3A0,
    0x0000, 0xE3A0, 0x9423, 0xEBFD, 0x8000, 0xE587, 0xF000, 0xE320,
    0x0066, 0xEA00, 0x0001, 0xE3A0, 0x9418, 0xEBFD, 0x0070, 0xE6FF,
    0xF000, 0xE320, 0x27AF, 0xEBFF, 0x4008, 0xE28D, 0x1080, 0xE3A0,
    0x0004, 0xE1A0, 0x559E, 0xEBFF, 0x5088, 0xE28D, 0x1080, 0xE3A0,
    0x0005, 0xE1A0, 0x559A, 0xEBFF, 0x0001, 0xE3A0, 0xF000, 0xE320,
    0x940A, 0xEBFD, 0x0070, 0xE6FF, 0xF000, 0xE320, 0x375F, 0xEBFF,
    0x1000, 0xE1A0, 0x0004, 0xE1A0, 0x40E0, 0xEBFF, 0x0001, 0xE3A0,
    0xF000, 0xE320, 0x9401, 0xEBFD, 0x0070, 0xE6FF, 0x1001, 0xE3A0,
    0x36C7, 0xEBFF, 0x1000, 0xE1A0, 0x0005, 0xE1A0, 0x40D7, 0xEBFF,
    0x1004, 0xE1A0, 0x0008, 0xE3A0, 0x98FA, 0xEBFE, 0x1005, 0xE1A0,
    0x0009, 0xE3A0, 0x98F7, 0xEBFE, 0x001E, 0xE3A0, 0xF000, 0xE320,
    0x1529, 0xEBFF, 0x4000, 0xE1A0, 0x0014, 0xE3A0, 0x42F4, 0xEBFF,
    0x8000, 0xE58D, 0x2000, 0xE597, 0x3006, 0xE3A0, 0x1038, 0xE3A0,
    0x0004, 0xE1A0, 0x96C5, 0xEBFD, 0x1000, 0xE597, 0x0001, 0xE350,
    0x0001, 0xE281, 0x0000, 0xE587, 0x0030, 0x1A00, 0x100A, 0xE3A0,
    0x0000, 0xE3A0, 0x93E7, 0xEBFD, 0x8000, 0xE587, 0xF000, 0xE320,
    0x002A, 0xEA00, 0x0002, 0xE3A0, 0x93DC, 0xEBFD, 0x2001, 0xE3A0,
    0x100A, 0xE3A0, 0x61F3, 0xEBFD, 0x100B, 0xE3A0, 0x0000, 0xE3A0,
    0x93DC, 0xEBFD, 0x8000, 0xE587, 0xF000, 0xE320, 0x001F, 0xEA00,
    0x0000, 0xE597, 0x0001, 0xE280, 0x000A, 0xE350, 0x0000, 0xE587,
    0x001A, 0xBA00, 0x100C, 0xE3A0, 0x0000, 0xE3A0, 0x93D1, 0xEBFD,
    0x8000, 0xE587, 0xF000, 0xE320, 0x0014, 0xEA00, 0x0002, 0xE3A0,
    0x93C6, 0xEBFD, 0x4000, 0xE1A0, 0xF000, 0xE320, 0x3F8B, 0xEBFF,
    0x0000, 0xE350, 0xF000, 0xE320, 0x0008, 0x0A00, 0x0004, 0xE1A0,
    0x4531, 0xEBFF, 0x100C, 0xE590, 0x0001, 0xE351, 0x000A, 0x0A00,
    0x1001, 0xE3A0, 0x0A12, 0xED9F, 0x0A0A, 0xED80, 0x1030, 0xE5C0,
    0x100D, 0xE3A0, 0x0000, 0xE3A0, 0x93BA, 0xEBFD, 0x8000, 0xE587,
    0xDB05, 0xE28D, 0x0000, 0xE3A0, 0x87F0, 0xE8BD, 0x1000, 0xE3A0,
    0x0004, 0xE1A0, 0x53DC, 0xEBFF, 0xF000, 0xE320, 0xF000, 0xE320,
    0xFFF2, 0xEAFF, 0xDB05, 0xE28D, 0x0001, 0xE3A0, 0x87F0, 0xE8BD,
    0xCFA0, 0x0044, 0x0000, 0xBE80,
]
ORIG_BYTES = struct.pack("<" + "H" * len(ORIG_HALFWORDS), *ORIG_HALFWORDS)

CALLEE_ADDRS = [
    0x00247D64,
    0x002523D0,
    0x002544FC,
    0x00254514,
    0x0025506C,
    0x0028949C,
    0x00289628,
    0x00289640,
    0x00295904,
    0x00296F60,
    0x0029C468,
    0x0029C49C,
    0x002B49D8,
    0x002B9364,
    0x002BD020,
    0x002BD25C,
    0x002BF41C,
    0x002BF86C,
    0x002C0110,
    0x002C0AC8,
    0x002C0BCC,
    0x002C45B8,
    0x002C4B30,
    0x002C583C,
]

G_44CFA0 = 0x0044CFA0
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
    ret_289640, state, init_cnt, lv_lo, lv_hi, valid_ids, ret_25506c, ret_2bf41c, obj_c = case
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)

    cpacr = uc.reg_read(UC_ARM_REG_C1_C0_2)
    uc.reg_write(UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)

    uc.mem_map(0x00240000, 0x00220000, UC_PROT_ALL)
    uc.mem_map(CAND_BASE, 0x00200000, UC_PROT_ALL)
    uc.mem_map(DATA_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(OBJ_BASE, 0x00100000, UC_PROT_ALL)
    uc.mem_map(STACK_BASE, 0x00100000, UC_PROT_ALL)

    for addr in CALLEE_ADDRS:
        uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    uc.mem_write(base_addr, code_bytes)
    for addr, data in extra_sections:
        uc.mem_write(addr, data)

    uc.mem_write(G_44CFA0, struct.pack("<I", init_cnt))
    info_base = OBJ_BASE
    for idx, (flag, lv) in valid_ids.items():
        addr = info_base + idx * 16
        uc.mem_write(addr + 3, bytes([lv]))
        uc.mem_write(addr + 6, struct.pack("<H", flag))

    obj_ptr = OBJ_BASE + 0x10000
    uc.mem_write(obj_ptr, b"\x00" * 0x40)
    uc.mem_write(obj_ptr + 0x0C, struct.pack("<I", obj_c))

    sp = STACK_BASE + 0x80000
    ret_sentinel = 0x00450000
    uc.mem_write(ret_sentinel, struct.pack("<I", 0xE1A00000))

    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, sp)
    uc.reg_write(UC_ARM_REG_LR, ret_sentinel)

    events = []
    cur_state = [state]
    callee_set = set(CALLEE_ADDRS)

    def hook_code(u, address, size, user_data):
        if address not in callee_set:
            return
        r0 = u.reg_read(UC_ARM_REG_R0)
        r1 = u.reg_read(UC_ARM_REG_R1)
        r2 = u.reg_read(UC_ARM_REG_R2)
        r3 = u.reg_read(UC_ARM_REG_R3)
        if address == 0x00289640:
            events.append(("289640",))
            u.reg_write(UC_ARM_REG_R0, ret_289640)
        elif address == 0x002544FC:
            if r0 == 0:
                u.reg_write(UC_ARM_REG_R0, cur_state[0])
            else:
                u.reg_write(UC_ARM_REG_R0, 0x123 + r0)
        elif address == 0x00254514:
            if r0 == 0:
                cur_state[0] = r1
            events.append(("254514", r0, r1))
        elif address == 0x00296F60:
            u.reg_write(UC_ARM_REG_R0, lv_lo if r0 == 0 else lv_hi)
        elif address == 0x002B9364:
            u.reg_write(UC_ARM_REG_R0, (info_base + r0 * 16) if r0 in valid_ids else 0)
        elif address == 0x002C0BCC:
            events.append(("2c0bcc", r0))
            u.reg_write(UC_ARM_REG_R0, r0 // 2 if r0 > 0 else 0)
        elif address == 0x0029C49C:
            events.append(("29c49c", r0))
            u.reg_write(UC_ARM_REG_R0, 0x555)
        elif address == 0x0029C468:
            events.append(("29c468", r0, r1, r2))
        elif address == 0x002523D0:
            events.append(("2523d0", r0, r1, r2))
            u.reg_write(UC_ARM_REG_R0, 0x777)
        elif address == 0x0028949C:
            events.append(("28949c", r0))
        elif address == 0x00247D64:
            events.append(("247d64", r0, r1, r2))
        elif address == 0x002C4B30:
            u.mem_write(r0, b"\x00" * r1)
        elif address == 0x002BD25C:
            u.reg_write(UC_ARM_REG_R0, 0x9001)
        elif address == 0x002BD020:
            u.reg_write(UC_ARM_REG_R0, 0x9002)
        elif address == 0x002BF86C:
            u.mem_write(r0, struct.pack("<I", r1))
        elif address == 0x00295904:
            val = struct.unpack("<I", u.mem_read(r1, 4))[0]
            events.append(("295904", r0, val))
        elif address == 0x002B49D8:
            events.append(("2b49d8", r0))
            u.reg_write(UC_ARM_REG_R0, 0x888)
        elif address == 0x002C0110:
            events.append(("2c0110", r0))
        elif address == 0x0025506C:
            cur_sp = u.reg_read(UC_ARM_REG_SP)
            s0 = struct.unpack("<I", u.mem_read(cur_sp, 4))[0]
            events.append(("25506c", r0, r1, r2, r3, s0))
            u.reg_write(UC_ARM_REG_R0, ret_25506c)
        elif address == 0x002BF41C:
            events.append(("2bf41c",))
            u.reg_write(UC_ARM_REG_R0, ret_2bf41c)
        elif address == 0x002C0AC8:
            events.append(("2c0ac8", r0))
            u.reg_write(UC_ARM_REG_R0, obj_ptr)
        elif address == 0x002C45B8:
            events.append(("2c45b8", r0, r1))
        elif address in (0x002C583C,):
            events.append((f"{address:08x}", r0))
        else:
            events.append((f"{address:08x}",))

    uc.hook_add(UC_HOOK_CODE, hook_code, begin=0x00240000, end=0x002D0000)
    uc.emu_start(entry_addr, ret_sentinel, count=200000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_cnt = struct.unpack("<I", uc.mem_read(G_44CFA0, 4))[0]
    out_28 = struct.unpack("<I", uc.mem_read(obj_ptr + 0x28, 4))[0]
    out_30 = uc.mem_read(obj_ptr + 0x30, 1)[0]
    return (ret, tuple(events), out_cnt, out_28, out_30)


def make_cases():
    valid = {
        10: (1, 5),
        20: (0, 10),
        30: (1, 10),
        40: (1, 25),
    }
    return [
        # (ret_289640, state, init_cnt, lv_lo, lv_hi, valid_ids, ret_25506c, ret_2bf41c, obj_c)
        (0, 0, 5, 10, 20, {}, 0, 0, 0),
        (1, 0, 5, 8, 20, valid, 0, 0, 0),
        (1, 1, 5, 0, 0, valid, 0, 0, 0),
        (1, 2, 5, 0, 0, valid, 0, 0, 0),
        (1, 3, 13, 0, 0, valid, 0, 0, 0),
        (1, 3, 14, 0, 0, valid, 0, 0, 0),
        (1, 4, 3, 0, 0, valid, 0, 0, 0),
        (1, 4, 3, 0, 0, valid, 1, 0, 0),
        (1, 10, 5, 0, 0, valid, 0, 0, 0),
        (1, 11, 8, 0, 0, valid, 0, 0, 0),
        (1, 11, 9, 0, 0, valid, 0, 0, 0),
        (1, 12, 5, 0, 0, valid, 0, 0, 0),
        (1, 12, 5, 0, 0, valid, 0, 1, 1),
        (1, 12, 5, 0, 0, valid, 0, 1, 0),
        (1, 13, 5, 0, 0, valid, 0, 0, 0),
        (1, 5, 5, 0, 0, valid, 0, 0, 0),
    ]


class TestEngineFunc002ef28c(unittest.TestCase):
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
            ("wrong_pool_limit", "for (s32 i = 1; i < 0x500; ++i)", "for (s32 i = 1; i < 30; ++i)"),
            ("wrong_case3_thresh", "if (next_c >= 0xf)", "if (next_c >= 0xe)"),
            ("wrong_case11_thresh", "if (next_c >= 0xa)", "if (next_c >= 0x9)"),
            ("wrong_neg_quarter", "*reinterpret_cast<float*>(obj + 0x28u) = -0.25f;", "*reinterpret_cast<float*>(obj + 0x28u) = -0.5f;"),
            ("wrong_case13_ret", "case 13u:\n            return 1u;", "case 13u:\n            return 0u;"),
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
