"""Unicorn differential test for script_vm_func_0020ce84 (0x0020ce84, 36 B)."""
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

FUNC_NAME = "script_vm_func_0020ce84"
ORIG_ADDR = 0x0020CE84
CAND_BASE = 0x0020CE84
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for script_vm_func_0020ce84 (0x0020ce84, 36 B):
#   ldr r2, [pc, #0x18]; mov r3, #0; mov ip, #1; ldr r2, [r2]; str r3, [r2, #8]; str ip, [r2, #4]; strd r0, r1, [r2, #0xc]; bx lr; .word 0x00447600
ORIG_WORDS = [0xE59F2018, 0xE3A03000, 0xE3A0C001, 0xE5922000, 0xE5823008, 0xE582C004, 0xE1C200F0 | 0x0C, 0xE12FFF1E, 0x00447600]
# Wait: strd r0, r1, [r2, #0xc] encoding: P=1,U=1,I=1,W=0,L=0 -> 0xE1C200FC
ORIG_WORDS[6] = 0xE1C200FC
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
        r"// DECOMP_FUNC\(0x0020ce84,\s*36\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "script_vm_func_0020ce84 not found"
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
    uc.mem_write(0x00447600, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(0x00447604, struct.pack("<I", OBJ_ADDR + 0x40))
    uc.mem_write(OBJ_ADDR, b"\xAA" * 0x80)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return bytes(uc.mem_read(OBJ_ADDR, 0x80))


CASES = [
    (0, 0),
    (1, 2),
    (0x12345678, 0x9ABCDEF0),
    (0xFFFFFFFF, 0x80000000),
]

MUTANTS = [
    ("m1_f8", "*reinterpret_cast<int32_t*>(p + 8) = 0;", "*reinterpret_cast<int32_t*>(p + 8) = 1;"),
    ("m2_f4", "*reinterpret_cast<int32_t*>(p + 4) = 1;", "*reinterpret_cast<int32_t*>(p + 4) = 0;"),
    ("m3_fc", "p + 0x0c", "p + 0x14"),
    ("m4_f10", "*reinterpret_cast<uint32_t*>(p + 0x10) = a1;", "*reinterpret_cast<uint32_t*>(p + 0x10) = a0;"),
    ("m5_ptr", "0x00447600", "0x00447604"),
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
