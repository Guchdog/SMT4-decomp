"""Unicorn differential test for func_00228b14 (0x00228b14, 28 B)."""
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
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_S0,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "func_00228b14"
ORIG_ADDR = 0x00228B14
CAND_BASE = 0x00228B14
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for func_00228b14 (0x00228b14, 28 B):
#   cmp r1, #0; vldrne s1, [pc, #8]; vldreq s1, [pc, #8]; vmul.f32 s0, s0, s1; bx lr; .word 0x3fc00000; .word 0x3f2aaaab
ORIG_WORDS = [0xE3510000, 0x1D9F0A02, 0x0D9F0A02, 0xEE200A20, 0xE12FFF1E, 0x3FC00000, 0x3F2AAAAB]
# Wait: vldrne s1 is 0x1DDF0A02 (D=1 -> s1), vldreq s1 is 0x0DDF0A02 (D=1 -> s1)
ORIG_WORDS[1] = 0x1DDF0A02
ORIG_WORDS[2] = 0x0DDF0A02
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
        r"// DECOMP_FUNC\(0x00228b14,\s*28\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_00228b14 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, fval: float, r0: int, r1: int) -> int:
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
    uc.reg_write(UC_ARM_REG_R0, r0)
    uc.reg_write(UC_ARM_REG_R1, r1)
    uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", fval))[0])
    uc.emu_start(entry, RET_ADDR, count=1000)
    return uc.reg_read(UC_ARM_REG_S0)


CASES = [
    (6.0, 0, 0),
    (6.0, 1, 0),
    (6.0, 0, 1),
    (-3.5, 0, 2),
    (0.0, 0, 1),
]

MUTANTS = [
    ("m1_cond", "a1 != 0", "a1 == 0"),
    ("m2_15", "1.5f", "2.0f"),
    ("m3_066", "0x3f2aaaabU", "0x3f000000U"),
    ("m4_arg", "a1 != 0", "a0 != 0"),
    ("m5_div", "s0 * scale", "s0 / scale"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, (f, r0, r1) in enumerate(CASES):
        o = run_case(True, None, f, r0, r1)
        c = run_case(False, cand, f, r0, r1)
        assert o == c, f"case {i} mismatch: {o:#x} vs {c:#x}"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, f, r0, r1) != run_case(False, m_cand, f, r0, r1) for f, r0, r1 in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
