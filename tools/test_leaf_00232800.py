"""Unicorn differential test for unite_func_00232800 (0x00232800, 44 B)."""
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
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "unite_func_00232800"
ORIG_ADDR = 0x00232800
CAND_BASE = 0x00232800
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for unite_func_00232800 (0x00232800, 44 B):
#   vmov s2, r2; vmov s1, r1; vldr s0, [pc, #0x18]; str r3, [r0, #0x10]; vstr s0, [r0, #8];
#   vstr s0, [r0, #0xc]; vcvt.f32.s32 s2, s2; vcvt.f32.s32 s1, s1; vstmia r0, {s1, s2}; bx lr; .word 0x00000000
ORIG_WORDS = [
    0xEE012A10, 0xEE001A90, 0xED9F0A06, 0xE5803010, 0xED800A02,
    0xED800A03, 0xEEB81AC1, 0xEEF80AE0, 0xECC00A02, 0xE12FFF1E, 0x00000000,
]
ORIG_BYTES = struct.pack(f"<{len(ORIG_WORDS)}I", *ORIG_WORDS)

OBJ_ADDR = 0x00610000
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
        r"// DECOMP_FUNC\(0x00232800,\s*44\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "unite_func_00232800 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, a1: int, a2: int, a3: int) -> bytes:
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
    uc.reg_write(UC_ARM_REG_R0, OBJ_ADDR)
    uc.reg_write(UC_ARM_REG_R1, a1 & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R2, a2 & 0xFFFFFFFF)
    uc.reg_write(UC_ARM_REG_R3, a3 & 0xFFFFFFFF)
    uc.mem_write(OBJ_ADDR, b"\xAA" * 0x20)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return bytes(uc.mem_read(OBJ_ADDR, 0x20))


CASES = [
    (0, 0, 0),
    (12, -34, 7),
    (-100, 255, -1),
]

MUTANTS = [
    ("m1_f0", "f[0] = static_cast<float>(a1);", "f[0] = static_cast<float>(a2);"),
    ("m2_f1", "f[1] = static_cast<float>(a2);", "f[1] = static_cast<float>(a1);"),
    ("m3_f2", "f[2] = 0.0f;\n    f[3] = 0.0f;\n    *reinterpret_cast<int32_t*>(a0 + 0x10) = a3;", "f[2] = 1.0f;\n    f[3] = 0.0f;\n    *reinterpret_cast<int32_t*>(a0 + 0x10) = a3;"),
    ("m4_f3", "f[3] = 0.0f;\n    *reinterpret_cast<int32_t*>(a0 + 0x10) = a3;", "f[3] = 1.0f;\n    *reinterpret_cast<int32_t*>(a0 + 0x10) = a3;"),
    ("m5_a3", "*reinterpret_cast<int32_t*>(a0 + 0x10) = a3;", "*reinterpret_cast<int32_t*>(a0 + 0x10) = 0;"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, (a1, a2, a3) in enumerate(CASES):
        o = run_case(True, None, a1, a2, a3)
        c = run_case(False, cand, a1, a2, a3)
        assert o == c, f"case {i} ({a1}, {a2}, {a3}) mismatch"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, a1, a2, a3) != run_case(False, m_cand, a1, a2, a3) for a1, a2, a3 in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
