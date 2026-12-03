"""Unicorn differential test for func_00225704 (0x00225704, 76 B)."""
from __future__ import annotations

import pathlib
import re
import struct
import sys
import tempfile
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_PROT_ALL
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_S3,
    UC_ARM_REG_S4,
    UC_ARM_REG_S5,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "func_00225704"
ORIG_ADDR = 0x00225704
CAND_BASE = 0x00225704
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

ORIG_WORDS = [
    0xEE823A22, 0xED9F5A0D, 0xEDDF3A0D, 0xEDDF4A0D,
    0xEE304A41, 0xEE533A05, 0xEE331A64, 0xEE631A21,
    0xEE632A03, 0xEE243A23, 0xEE610A20, 0xEE221A01,
    0xEE030A22, 0xEE700AA1, 0xEE010A20, 0xE12FFF1E,
    0x40000000, 0x40400000, 0x3F800000,
]
ORIG_BYTES = struct.pack(f"<{len(ORIG_WORDS)}I", *ORIG_WORDS)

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
        r"// DECOMP_FUNC\(0x00225704,\s*76\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_00225704 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, args: tuple[float, ...]) -> float:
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
    for reg, val in zip([UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2, UC_ARM_REG_S3, UC_ARM_REG_S4, UC_ARM_REG_S5], args):
        uc.reg_write(reg, struct.unpack("<I", struct.pack("<f", val))[0])
    uc.emu_start(entry, RET_ADDR, count=1000)
    return struct.unpack("<f", struct.pack("<I", uc.reg_read(UC_ARM_REG_S0)))[0]


CASES = [
    (10.0, 2.0, 20.0, 4.0, 0.0, 2.0),
    (10.0, 2.0, 20.0, 4.0, 1.0, 2.0),
    (10.0, 2.0, 20.0, 4.0, 2.0, 2.0),
    (1.5, -0.5, 3.25, 1.25, 0.75, 1.5),
]

MUTANTS = [
    ("m1_t2", "2.0f * t - 3.0f", "2.0f * t - 2.0f"),
    ("m2_tm1", "float tm1 = t - 1.0f;", "float tm1 = t + 1.0f;"),
    ("m3_t2", "t * t", "t * 2.0f"),
    ("m4_s4", "s4 * tm1", "s5 * tm1"),
    ("m5_zero", "return s0 +", "return 0.0f +"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, args in enumerate(CASES):
        o = run_case(True, None, args)
        c = run_case(False, cand, args)
        assert abs(o - c) <= 1e-5, f"case {i} mismatch: {o} vs {c}"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(abs(run_case(True, None, args) - run_case(False, m_cand, args)) > 1e-5 for args in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
