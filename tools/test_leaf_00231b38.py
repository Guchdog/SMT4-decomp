"""Unicorn differential test for func_00231b38 (0x00231b38, 28 B)."""
from __future__ import annotations

import pathlib
import re
import struct
import sys
import tempfile
from unicorn import Uc, UC_ARCH_ARM, UC_MODE_ARM, UC_PROT_ALL
from unicorn.arm_const import UC_ARM_REG_CPSR, UC_ARM_REG_LR, UC_ARM_REG_R0, UC_ARM_REG_R1, UC_ARM_REG_SP

REPO_ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(REPO_ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_NAME = "func_00231b38"
ORIG_ADDR = 0x00231B38
CAND_BASE = 0x00231B38
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for func_00231b38 (0x00231b38, 28 B):
#   ldr r0, [pc, #0x10]; ldm r1, {r1, r2}; ldr r0, [r0]; str r1, [r0, #0x38]; str r2, [r0, #0x3c]; bx lr; .word 0x0044cdf0
ORIG_WORDS = [0xE59F0010, 0xE8910006, 0xE5900000, 0xE5801038, 0xE580203C, 0xE12FFF1E, 0x0044CDF0]
ORIG_BYTES = struct.pack(f"<{len(ORIG_WORDS)}I", *ORIG_WORDS)

ARG_ADDR = 0x00600000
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
        r"// DECOMP_FUNC\(0x00231b38,\s*28\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_00231b38 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, vals: tuple[int, int]) -> bytes:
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
    uc.reg_write(UC_ARM_REG_R0, 0x11223344)
    uc.reg_write(UC_ARM_REG_R1, ARG_ADDR)
    uc.mem_write(ARG_ADDR, struct.pack("<2I", *vals))
    uc.mem_write(0x0044CDF0, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(0x0044CDF4, struct.pack("<I", OBJ_ADDR + 0x40))
    uc.mem_write(OBJ_ADDR, b"\xAA" * 0x80)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return bytes(uc.mem_read(OBJ_ADDR, 0x80))


CASES = [
    (0, 0),
    (0x11111111, 0x22222222),
    (0xAABBCCDD, 0xEEFF0011),
]

MUTANTS = [
    ("m1_f38", "*reinterpret_cast<uint32_t*>(p + 0x38) = a1[0];", "*reinterpret_cast<uint32_t*>(p + 0x38) = a1[1];"),
    ("m2_f3c", "*reinterpret_cast<uint32_t*>(p + 0x3c) = a1[1];", "*reinterpret_cast<uint32_t*>(p + 0x3c) = a1[0];"),
    ("m3_off", "p + 0x38", "p + 0x34"),
    ("m4_off2", "p + 0x3c", "p + 0x40"),
    ("m5_ptr", "0x0044cdf0", "0x0044cdf4"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, vals in enumerate(CASES):
        o = run_case(True, None, vals)
        c = run_case(False, cand, vals)
        assert o == c, f"case {i} mismatch"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, vals) != run_case(False, m_cand, vals) for vals in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
