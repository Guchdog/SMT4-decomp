"""Unicorn differential test for script_vm_func_0020146c (0x0020146c, 20 B)."""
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

FUNC_NAME = "script_vm_func_0020146c"
ORIG_ADDR = 0x0020146C
CAND_BASE = 0x0020146C
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for script_vm_func_0020146c (0x0020146c, 20 B):
#   ldr r1, [pc, #8]; ldr r1, [r1]; str r0, [r1, #0x10]; bx lr; .word 0x0043e128
ORIG_WORDS = [0xE59F1008, 0xE5911000, 0xE5810010, 0xE12FFF1E, 0x0043E128]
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
        r"// DECOMP_FUNC\(0x0020146c,\s*20\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "script_vm_func_0020146c not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, a0: int) -> bytes:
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
    uc.mem_write(0x0043E128, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(0x0043E12C, struct.pack("<I", OBJ_ADDR + 0x40))
    uc.mem_write(OBJ_ADDR, b"\xAA" * 0x80)
    uc.emu_start(entry, RET_ADDR, count=1000)
    return bytes(uc.mem_read(OBJ_ADDR, 0x80))


CASES = [0, 1, 0x12345678, 0x80000000, 0xFFFFFFFF]

MUTANTS = [
    ("m1_off", "*reinterpret_cast<uint32_t*>(p + 0x10) = a0;", "*reinterpret_cast<uint32_t*>(p + 0x14) = a0;"),
    ("m2_ptr", "script_vm_func_0020146c(uint32_t a0) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e128);", "script_vm_func_0020146c(uint32_t a0) {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0043e12c);"),
    ("m3_width16", "*reinterpret_cast<uint32_t*>(p + 0x10) = a0;", "*reinterpret_cast<uint16_t*>(p + 0x10) = static_cast<uint16_t>(a0);"),
    ("m4_plus1", "= a0;", "= a0 + 1;"),
    ("m5_zero", "= a0;", "= 0;"),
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
