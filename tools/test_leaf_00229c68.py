"""Unicorn differential test for func_00229c68 (0x00229c68, 60 B)."""
from __future__ import annotations

import pathlib
import re
import struct
import sys
import tempfile
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_PROT_ALL
from unicorn.arm_const import UC_ARM_REG_CPSR, UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_SP

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "func_00229c68"
ORIG_ADDR = 0x00229C68
CAND_BASE = 0x00229C68
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

ORIG_WORDS = [
    0xE5901000, 0xE59FC02C, 0xE59F2024, 0xE5910084, 0xE591307C,
    0xE5921004, 0xE0000C90, 0xE3130001, 0xE0810100, 0x13A0100A,
    0x03A0100B, 0xE5C01009, 0xE12FFF1E, 0x00434278, 0x000003C7,
]
ORIG_BYTES = struct.pack(f"<{len(ORIG_WORDS)}I", *ORIG_WORDS)

ARG_ADDR = 0x00600000
IN_OBJ = 0x00601000
BASE_ADDR = 0x00610000
STACK_TOP = 0x00680000
RET_ADDR = 0x00100004


def parse_elf(elf_bytes: bytes):
    e_shoff = struct.unpack_from("<I", elf_bytes, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    secs = [struct.unpack_from("<10I", elf_bytes, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = elf_bytes[secs[e_shstrndx][4] : secs[e_shstrndx][4] + secs[e_shstrndx][5]]
    sec_map = {shstr[s[0] : shstr.index(0, s[0])].decode("ascii"): (i, s) for i, s in enumerate(secs)}
    return secs, sec_map


def load_elf_text_and_rodata(elf_bytes: bytes):
    _, sec_map = parse_elf(elf_bytes)
    text_idx, text_sec = sec_map[".text"]
    text = bytearray(elf_bytes[text_sec[4] : text_sec[4] + text_sec[5]])
    return {text_idx: CAND_BASE}, {text_idx: text}


def compile_cand(src_override: str | None = None):
    text = src_override if src_override is not None else SRC_FILE.read_text(encoding="utf-8")
    m = re.search(
        r"// DECOMP_FUNC\(0x00229c68,\s*60\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_00229c68 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, idx: int, flags: int) -> bytes:
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.mem_map(0x00100000, 0x00380000, UC_PROT_ALL)
    uc.mem_map(0x00500000, 0x00200000, UC_PROT_ALL)
    if is_orig:
        uc.mem_write(ORIG_ADDR, ORIG_BYTES)
        entry = ORIG_ADDR
    else:
        sec_addrs, sec_bufs = cand_data
        for sidx, buf in sec_bufs.items():
            uc.mem_write(sec_addrs[sidx], bytes(buf))
        entry = CAND_BASE
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, ARG_ADDR)
    uc.mem_write(ARG_ADDR, struct.pack("<I", IN_OBJ))
    uc.mem_write(IN_OBJ + 0x7C, struct.pack("<I", flags))
    uc.mem_write(IN_OBJ + 0x84, struct.pack("<I", idx))
    uc.mem_write(0x0043427C, struct.pack("<I", BASE_ADDR))
    uc.mem_write(0x00434278, struct.pack("<I", BASE_ADDR + 0x4000))
    uc.mem_write(BASE_ADDR, b"\x55" * 0x4000)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return bytes(uc.mem_read(BASE_ADDR, 0x4000))


CASES = [
    (0, 0),
    (0, 1),
    (1, 2),
    (2, 3),
    (3, 0),
]

MUTANTS = [
    ("m1_stride", "idx * 0xf1c", "idx * 0xf18"),
    ("m2_off9", "+ 9]", "+ 8]"),
    ("m3_vals", "? 0x0a : 0x0b;", "? 0x0b : 0x0a;"),
    ("m4_mask", "flags & 1u", "flags & 2u"),
    ("m5_ptr", "0x0043427c", "0x00434278"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, (idx, flags) in enumerate(CASES):
        o = run_case(True, None, idx, flags)
        c = run_case(False, cand, idx, flags)
        assert o == c, f"case {i} ({idx}, {flags}) mismatch"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, idx, flags) != run_case(False, m_cand, idx, flags) for idx, flags in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
