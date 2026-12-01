"""Unicorn differential test for engine_func_001a090c (0x001a090c, 1136 B)."""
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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "engine_func_001a090c"
ORIG_ADDR = 0x001A090C
CAND_BASE = 0x001A090C
DATA_BASE = 0x00500000
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch46_a.cpp"

STUB_RAND = 0x002C0BCC
G_PTR_ADDR = 0x0043DC20
ROOT_OBJ = 0x00600000
CTX_ADDR = 0x00610000
STACK_TOP = 0x00680000
RET_ADDR = 0x00100004


ORIG_HALFWORDS = [
    0x47F0, 0xE92D, 0x03EC, 0xE59F, 0x8B08, 0xED2D, 0x5004, 0xE590,
    0x0000, 0xE355, 0x0000, 0x03A0, 0x0112, 0x0A00, 0x1008, 0xE595,
    0x1AF5, 0xED9F, 0x0AF5, 0xED9F, 0x8AF5, 0xEDDF, 0x0006, 0xE351,
    0x0001, 0xE3A0, 0x7000, 0xE3A0, 0xF101, 0x379F, 0x0030, 0xEA00,
    0x0A10, 0x001A, 0x0964, 0x001A, 0x098C, 0x001A, 0x0A10, 0x001A,
    0x09B4, 0x001A, 0x09E4, 0x001A, 0x0A05, 0xEDD5, 0x0A90, 0xEE10,
    0x0AE0, 0xEEF8, 0x0008, 0xE350, 0x0003, 0xA3A0, 0x0AC1, 0xEE00,
    0x0A04, 0xED85, 0x8A04, 0xADC5, 0x0021, 0xBA00, 0x001F, 0xEA00,
    0x0A05, 0xEDD5, 0x0A90, 0xEE10, 0x0AE0, 0xEEF8, 0x0008, 0xE350,
    0x0A81, 0xEE60, 0x0A04, 0xEDC5, 0x0A04, 0xAD85, 0x7008, 0xA585,
    0x0017, 0xBA00, 0x0009, 0xEA00, 0x0A05, 0xEDD5, 0x1A90, 0xEE10,
    0x0AE0, 0xEEF8, 0x0008, 0xE351, 0x0A81, 0xEE60, 0x0A04, 0xEDC5,
    0x000F, 0xBA00, 0x1008, 0xE285, 0x0081, 0xE881, 0x0A04, 0xED85,
    0x7014, 0xE585, 0x000A, 0xEA00, 0x0A05, 0xEDD5, 0x1A90, 0xEE10,
    0x0AE0, 0xEEF8, 0x0008, 0xE351, 0x0A81, 0xEE60, 0x0A04, 0xEDC5,
    0x0003, 0xBA00, 0x000C, 0xE585, 0x0A04, 0xED85, 0x7014, 0xE585,
    0x0008, 0xE585, 0x82FC, 0xE59F, 0x8ABF, 0xED9F, 0x9ABF, 0xEDDF,
    0x9ABF, 0xED9F, 0x6000, 0xE3A0, 0x99DE, 0xE248, 0x0106, 0xE086,
    0x4100, 0xE085, 0x0A06, 0xED94, 0x0A08, 0xEDD4, 0x1A0A, 0xED94,
    0x1A07, 0xEDD4, 0x2A09, 0xED94, 0x0A81, 0xEE00, 0x1A01, 0xEE42,
    0x0A06, 0xED84, 0x0AE8, 0xEEB4, 0x1A07, 0xEDC4, 0xFA10, 0xEEF1,
    0x0009, 0x8A00, 0x0A60, 0xEEB1, 0x8A06, 0xEDC4, 0x0014, 0xE3A0,
    0x0A08, 0xED84, 0x8055, 0xEB04, 0x0014, 0xE280, 0x0A10, 0xEE00,
    0x0A40, 0xEEB8, 0x0A09, 0xEE20, 0x0A0A, 0xED84, 0x0018, 0xE594,
    0x0008, 0xE150, 0x000A, 0xBA00, 0x0A08, 0xED94, 0x8A06, 0xED84,
    0x0014, 0xE3A0, 0x0A40, 0xEEB1, 0x0A08, 0xED84, 0x8047, 0xEB04,
    0x0014, 0xE280, 0x0A10, 0xEE00, 0x0A40, 0xEEB8, 0x0A09, 0xEE20,
    0x0A0A, 0xED84, 0x0A07, 0xED94, 0x0AE8, 0xEEB4, 0xFA10, 0xEEF1,
    0x000A, 0x8A00, 0x0A09, 0xED94, 0x8A07, 0xEDC4, 0x0014, 0xE3A0,
    0x0A40, 0xEEB1, 0x0A09, 0xED84, 0x8038, 0xEB04, 0x0014, 0xE280,
    0x0A10, 0xEE00, 0x0A40, 0xEEB8, 0x0A09, 0xEE20, 0x0A0A, 0xED84,
    0x001C, 0xE594, 0x0009, 0xE150, 0x000A, 0xBA00, 0x0A09, 0xED94,
    0x9A07, 0xEDC4, 0x0014, 0xE3A0, 0x0A40, 0xEEB1, 0x0A09, 0xED84,
    0x802A, 0xEB04, 0x0014, 0xE280, 0x0A10, 0xEE00, 0x0A40, 0xEEB8,
    0x0A09, 0xEE20, 0x0A0A, 0xED84, 0x6001, 0xE286, 0x0005, 0xE356,
    0xFFB9, 0xBAFF, 0x91DC, 0xE59F, 0xA1E8, 0xE59F, 0xAA76, 0xEDDF,
    0xBA76, 0xED9F, 0x9A76, 0xEDDF, 0xAA77, 0xED9F, 0x6000, 0xE3A0,
    0x80F0, 0xE3A0, 0x0106, 0xE086, 0x4100, 0xE085, 0x007C, 0xE284,
    0x0A03, 0xEC90, 0x08FC, 0xE1D4, 0x0A81, 0xEE00, 0x0A10, 0xEE01,
    0x1AC1, 0xEEB8, 0x0A1F, 0xED84, 0x0AC1, 0xEEB4, 0xFA10, 0xEEF1,
    0x001C, 0x8A00, 0x0A10, 0xEE00, 0x0A60, 0xEEF1, 0x107C, 0xE284,
    0x0014, 0xE3A0, 0x0AC0, 0xEEB8, 0x0A02, 0xEC81, 0x8007, 0xEB04,
    0x0014, 0xE280, 0x0A10, 0xEE00, 0x78BC, 0xE1C4, 0x88BE, 0xE1C4,
    0x0002, 0xE3A0, 0x0A40, 0xEEB8, 0x0A09, 0xEE20, 0x0A21, 0xED84,
    0x7FFE, 0xEB04, 0x0000, 0xE350, 0xF000, 0xE320, 0x0009, 0x1A00,
    0x001E, 0xE3A0, 0x7FF9, 0xEB04, 0x18BC, 0xE1D4, 0x0000, 0xE041,
    0x08BC, 0xE1C4, 0x001E, 0xE3A0, 0x7FF4, 0xEB04, 0x18BE, 0xE1D4,
    0x0001, 0xE080, 0x08BE, 0xE1C4, 0x08FE, 0xE1D4, 0x0A1F, 0xEDD4,
    0x0A10, 0xEE00, 0x0AC0, 0xEEB8, 0x0AE0, 0xEEB4, 0xFA10, 0xEEF1,
    0x001D, 0x8A00, 0x0A10, 0xEE00, 0x0A20, 0xEDD4, 0x107C, 0xE284,
    0x0014, 0xE3A0, 0x0A60, 0xEEF1, 0x0AC0, 0xEEB8, 0x0A02, 0xEC81,
    0x7FE2, 0xEB04, 0x0014, 0xE280, 0x0A10, 0xEE00, 0x78BC, 0xE1C4,
    0x88BE, 0xE1C4, 0x0002, 0xE3A0, 0x0A40, 0xEEB8, 0x0A09, 0xEE20,
    0x0A21, 0xED84, 0x7FD9, 0xEB04, 0x0000, 0xE350, 0xF000, 0xE320,
    0x0009, 0x1A00, 0x001E, 0xE3A0, 0x7FD4, 0xEB04, 0x18BC, 0xE1D4,
    0x0000, 0xE041, 0x08BC, 0xE1C4, 0x001E, 0xE3A0, 0x7FCF, 0xEB04,
    0x18BE, 0xE1D4, 0x0001, 0xE080, 0x08BE, 0xE1C4, 0x0000, 0xE356,
    0x0001, 0x1356, 0x0029, 0x1A00, 0x0004, 0xE595, 0x1007, 0xE1A0,
    0x0A22, 0xED94, 0x2000, 0xE1A0, 0x1099, 0xE0E2, 0x13C2, 0xE1A0,
    0x1FC2, 0xE041, 0x1201, 0xE041, 0x1181, 0xE081, 0x0001, 0xE080,
    0x002D, 0xE350, 0x8A6A, 0xBE30, 0x0005, 0xBA00, 0x004B, 0xE350,
    0x8A0B, 0xBE30, 0x0002, 0xBA00, 0x0073, 0xE350, 0x8A29, 0xBE30,
    0x8A69, 0xAE30, 0x8AE8, 0xEEB4, 0xFA10, 0xEEF1, 0x8A68, 0x3EB0,
    0x0011, 0x3A00, 0x000D, 0xEA00, 0xDC20, 0x0043, 0x0000, 0x3E00,
    0x0000, 0x3F80, 0x0000, 0x0000, 0x8000, 0x4398, 0x8000, 0x4398,
    0x0000, 0x4361, 0xCCCD, 0x3DCC, 0xD649, 0xF2B9, 0xA3D7, 0x4010,
    0x999A, 0x3FD9, 0x3333, 0x4023, 0x0000, 0x437F, 0x0000, 0x437F,
    0x0A10, 0xEE18, 0x000A, 0xE150, 0x8A4A, 0xCEB0, 0x8A22, 0xED84,
    0x6001, 0xE286, 0x0005, 0xE356, 0xFF81, 0xBAFF, 0x0004, 0xE595,
    0x1014, 0xE595, 0x0001, 0xE280, 0x0004, 0xE5A5, 0x1001, 0xE281,
    0x0000, 0xE3A0, 0x1010, 0xE585, 0x8B08, 0xECBD, 0x87F0, 0xE8BD,
]
ORIG_BYTES = struct.pack(f'<{len(ORIG_HALFWORDS)}H', *ORIG_HALFWORDS)


def parse_elf(elf_bytes: bytes):
    e_shoff = struct.unpack_from("<I", elf_bytes, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    secs = [struct.unpack_from("<10I", elf_bytes, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = elf_bytes[secs[e_shstrndx][4] : secs[e_shstrndx][4] + secs[e_shstrndx][5]]

    def sec_name(off: int) -> str:
        return shstr[off : shstr.index(0, off)].decode("ascii")

    sec_map = {sec_name(s[0]): (i, s) for i, s in enumerate(secs)}
    _, sym_sec = sec_map[".symtab"]
    _, str_sec = sec_map[".strtab"]
    strtab = elf_bytes[str_sec[4] : str_sec[4] + str_sec[5]]
    syms = []
    for j in range(sym_sec[5] // 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(
            "<IIIBBH", elf_bytes, sym_sec[4] + j * 16
        )
        end = strtab.index(0, st_name)
        syms.append((strtab[st_name:end].decode("ascii", errors="replace"), st_value, st_size, st_info, st_shndx))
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
            sec_bufs[idx] = bytearray(sec[5]) if sec[1] == 8 else bytearray(elf_bytes[sec[4] : sec[4] + sec[5]])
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
        r"// DECOMP_FUNC\(0x001a090c,\s*1136\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "engine_func_001a090c not found"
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
        uc.mem_write(ORIG_ADDR, ORIG_BYTES)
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

    uc.mem_write(G_PTR_ADDR + 4, struct.pack("<I", 0 if case.get("null_s") else CTX_ADDR))

    ctx = bytearray(0x100)
    struct.pack_into("<i", ctx, 0x04, case.get("tick4", 0))
    struct.pack_into("<i", ctx, 0x08, case.get("state", 0))
    struct.pack_into("<i", ctx, 0x0C, case.get("mode", 0))
    struct.pack_into("<f", ctx, 0x10, case.get("f10", 0.5))
    struct.pack_into("<i", ctx, 0x14, case.get("timer", 0))
    for i in range(5):
        off1 = 0x18 + i * 0x14
        x, y, vx, vy, sp = case.get("p1", [(100.0, 100.0, 2.0, -3.0, 1.0)] * 5)[i]
        struct.pack_into("<fffff", ctx, off1, x, y, vx, vy, sp)
        off2 = 0x7C + i * 0x14
        z, vz, sz, al = case.get("p2", [(50.0, 2.0, 1.0, 100.0)] * 5)[i]
        lo, hi = case.get("bounds", [(0, 240)] * 5)[i]
        struct.pack_into("<ffffhh", ctx, off2, z, vz, sz, al, lo, hi)
    uc.mem_write(CTX_ADDR, bytes(ctx))

    rng_seq = list(case.get("rng", [7, 0, 5, 11, 1, 3, 0, 2, 4]))
    rng_idx = [0]
    calls = []

    def hook(uc_inst, addr, size, _):
        if addr == STUB_RAND:
            arg = uc_inst.reg_read(UC_ARM_REG_R0)
            calls.append(arg)
            val = rng_seq[rng_idx[0] % len(rng_seq)] % max(arg, 1)
            rng_idx[0] += 1
            uc_inst.reg_write(UC_ARM_REG_R0, val)
            uc_inst.reg_write(UC_ARM_REG_PC, uc_inst.reg_read(UC_ARM_REG_LR))

    uc.hook_add(UC_HOOK_CODE, hook)
    uc.emu_start(entry, RET_ADDR, count=50000)
    ret = uc.reg_read(UC_ARM_REG_R0)
    out_ctx = bytes(uc.mem_read(CTX_ADDR, 0x100))
    return ret, out_ctx, calls


CASES = [
    {"null_s": True},
    {"state": 1, "timer": 4, "tick4": 10},
    {"state": 1, "timer": 8, "tick4": 50, "p2": [(50.0, 2.0, 1.0, 254.5)] * 5},
    {"state": 2, "timer": 8, "tick4": 80},
    {"state": 4, "timer": 8, "tick4": 120},
    {"state": 5, "timer": 8, "tick4": 134},
    {
        "state": 0,
        "tick4": 44,
        "p1": [
            (-5.0, -5.0, -2.0, -2.0, 1.0),
            (310.0, 230.0, 5.0, 5.0, 1.0),
            (10.0, 10.0, 1.0, 1.0, 1.0),
            (20.0, 20.0, 1.0, 1.0, 1.0),
            (30.0, 30.0, 1.0, 1.0, 1.0),
        ],
        "p2": [
            (-1.0, -2.0, 1.0, 1.0),
            (250.0, 2.0, 1.0, 254.0),
            (50.0, 1.0, 1.0, 100.0),
            (50.0, 1.0, 1.0, 100.0),
            (50.0, 1.0, 1.0, 100.0),
        ],
        "rng": [0, 5, 9, 0, 3, 7],
    },
]

MUTANTS = [
    ("m1_case1_rate", "1.0f - static_cast<float>(t) * 0.125f", "1.0f - static_cast<float>(t) * 0.25f"),
    ("m2_bound_x", "*reinterpret_cast<int32_t*>(p) >= 0x43988000", "*reinterpret_cast<int32_t*>(p) >= 0x43b00000"),
    ("m3_bound_y", "*reinterpret_cast<int32_t*>(p + 4) >= 0x43610000", "*reinterpret_cast<int32_t*>(p + 4) >= 0x43900000"),
    ("m4_mod135", "int32_t m = *reinterpret_cast<int32_t*>(s + 4) % 135;", "int32_t m = *reinterpret_cast<int32_t*>(s + 4) % 100;"),
    ("m5_alpha_255", "alpha = 255.0f;", "alpha = 200.0f;"),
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
