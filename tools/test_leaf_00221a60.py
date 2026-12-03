"""Unicorn differential test for func_00221a60 (0x00221a60, 24 B)."""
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
    UC_ARM_REG_SP,
)

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "func_00221a60"
ORIG_ADDR = 0x00221A60
CAND_BASE = 0x00221A60
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for func_00221a60 (0x00221a60, 24 B):
#   ldr r0, [pc, #0xc]; ldr r0, [r0]; add r0, r0, #0x400; vstr s0, [r0, #0x120]; bx lr; .word 0x00433260
ORIG_WORDS = [0xE59F000C, 0xE5900000, 0xE2800B01, 0xED800A48, 0xE12FFF1E, 0x00433260]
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
        r"// DECOMP_FUNC\(0x00221a60,\s*24\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_00221a60 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, fval: float) -> bytes:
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
    uc.reg_write(UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", fval))[0])
    uc.mem_write(0x00433260, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(0x00433264, struct.pack("<I", OBJ_ADDR + 0x40))
    uc.mem_write(OBJ_ADDR + 0x500, b"\xAA" * 0x40)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return bytes(uc.mem_read(OBJ_ADDR + 0x500, 0x40))


CASES = [0.0, 1.5, -2.25, 123.75]

MUTANTS = [
    ("m1_off", "p + 0x520", "p + 0x524"),
    ("m2_ptr", "func_00221a60(float s0) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433260);", "func_00221a60(float s0) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x00433264);"),
    ("m3_neg", "*reinterpret_cast<float*>(p + 0x520) = s0;", "*reinterpret_cast<float*>(p + 0x520) = -s0;"),
    ("m4_plus1", "*reinterpret_cast<float*>(p + 0x520) = s0;", "*reinterpret_cast<float*>(p + 0x520) = s0 + 1.0f;"),
    ("m5_zero", "*reinterpret_cast<float*>(p + 0x520) = s0;", "*reinterpret_cast<float*>(p + 0x520) = 0.0f;"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, f in enumerate(CASES):
        o = run_case(True, None, f)
        c = run_case(False, cand, f)
        assert o == c, f"case {i} ({f}) mismatch"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, f) != run_case(False, m_cand, f) for f in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
