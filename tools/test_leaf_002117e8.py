"""Unicorn differential test for func_002117e8 (0x002117e8, 60 B)."""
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

FUNC_NAME = "func_002117e8"
ORIG_ADDR = 0x002117E8
CAND_BASE = 0x002117E8
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for func_002117e8 (0x002117e8, 60 B):
#   ldr r1, [pc, #0x30]; str r4, [sp, #-4]!; mov r2, r0; mov r4, #3; ldr r1, [r1, #8];
#   mov r3, #0; mov r0, #1; strb r4, [r1, #0x7c]; str r2, [r1, #0x70]; str r2, [r1, #0x74];
#   strb r3, [r1, #0x81]; str r3, [r1, #0x64]; pop {r4}; bx lr; .word 0x0043e188
ORIG_WORDS = [
    0xE59F1030, 0xE52D4004, 0xE1A02000, 0xE3A04003, 0xE5911008,
    0xE3A03000, 0xE3A00001, 0xE5C1407C, 0xE5812070, 0xE5812074,
    0xE5C13081, 0xE5813064, 0xE49D4004, 0xE12FFF1E, 0x0043E188,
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
        r"// DECOMP_FUNC\(0x002117e8,\s*60\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_002117e8 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, a0: int) -> tuple[int, bytes]:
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
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, RET_ADDR)
    uc.reg_write(UC_ARM_REG_R0, a0)
    uc.mem_write(0x0043E188, struct.pack("<I", OBJ_ADDR + 0x100))
    uc.mem_write(0x0043E190, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(OBJ_ADDR, b"\xAA" * 0x200)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return uc.reg_read(UC_ARM_REG_R0), bytes(uc.mem_read(OBJ_ADDR, 0x200))


CASES = [0, 1, 0x12345678, 0xFFFFFFFF]

MUTANTS = [
    ("m1_f7c", "p[0x7c] = 3;", "p[0x7c] = 2;"),
    ("m2_f74", "*reinterpret_cast<uint32_t*>(p + 0x74) = a0;", "*reinterpret_cast<uint32_t*>(p + 0x74) = 0;"),
    ("m3_f81", "p[0x81] = 0;", "p[0x81] = 1;"),
    ("m4_f64", "*reinterpret_cast<uint32_t*>(p + 0x64) = 0;", "*reinterpret_cast<uint32_t*>(p + 0x64) = 1;"),
    ("m5_ret", "*reinterpret_cast<uint32_t*>(p + 0x64) = 0;\n    return 1;", "*reinterpret_cast<uint32_t*>(p + 0x64) = 0;\n    return 0;"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, a0 in enumerate(CASES):
        o = run_case(True, None, a0)
        c = run_case(False, cand, a0)
        assert o == c, f"case {i} ({a0:#x}) mismatch"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, a0) != run_case(False, m_cand, a0) for a0 in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
