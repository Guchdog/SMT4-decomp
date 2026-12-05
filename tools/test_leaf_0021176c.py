"""Unicorn differential test for func_0021176c (0x0021176c, 32 B)."""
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

FUNC_NAME = "func_0021176c"
ORIG_ADDR = 0x0021176C
CAND_BASE = 0x0021176C
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for func_0021176c (0x0021176c, 32 B):
#   ldr r2, [pc, #0x14]; mov r3, #2; ldr r2, [r2]; str r3, [r2, #0x14];
#   strh r0, [r2, #0x18]; strb r1, [r2, #0x11]; bx lr; .word 0x0043e0f8
ORIG_WORDS = [0xE59F2014, 0xE3A03002, 0xE5922000, 0xE5823014, 0xE1C201B8, 0xE5C21011, 0xE12FFF1E, 0x0043E0F8]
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
        r"// DECOMP_FUNC\(0x0021176c,\s*32\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_0021176c not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, a0: int, a1: int) -> bytes:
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
    uc.reg_write(UC_ARM_REG_R1, a1)
    uc.mem_write(0x0043E0F8, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(0x0043E0FC, struct.pack("<I", OBJ_ADDR + 0x40))
    uc.mem_write(OBJ_ADDR, b"\xAA" * 0x80)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return bytes(uc.mem_read(OBJ_ADDR, 0x80))


CASES = [
    (0, 0),
    (0x1234, 0x56),
    (0xFFFF, 0xFF),
    (0x12345678, 0x9ABC),
]

MUTANTS = [
    ("m1_val2", "func_0021176c(uint32_t a0, uint32_t a1) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0f8);\n    *reinterpret_cast<int32_t*>(p + 0x14) = 2;", "func_0021176c(uint32_t a0, uint32_t a1) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0f8);\n    *reinterpret_cast<int32_t*>(p + 0x14) = 3;"),
    ("m2_f18", "*reinterpret_cast<uint16_t*>(p + 0x18) = static_cast<uint16_t>(a0);\n    p[0x11]", "*reinterpret_cast<uint16_t*>(p + 0x1a) = static_cast<uint16_t>(a0);\n    p[0x11]"),
    ("m3_f11", "p[0x11] = static_cast<uint8_t>(a1);", "p[0x12] = static_cast<uint8_t>(a1);"),
    ("m4_width16", "p[0x11] = static_cast<uint8_t>(a1);", "*reinterpret_cast<uint16_t*>(p + 0x11) = static_cast<uint16_t>(a1);"),
    ("m5_ptr", "func_0021176c(uint32_t a0, uint32_t a1) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0f8);", "func_0021176c(uint32_t a0, uint32_t a1) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e0fc);"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, (a0, a1) in enumerate(CASES):
        o = run_case(True, None, a0, a1)
        c = run_case(False, cand, a0, a1)
        assert o == c, f"case {i} mismatch"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, a0, a1) != run_case(False, m_cand, a0, a1) for a0, a1 in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
