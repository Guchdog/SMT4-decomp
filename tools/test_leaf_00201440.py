"""Unicorn differential test for script_vm_func_00201440 (0x00201440, 24 B)."""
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

FUNC_NAME = "script_vm_func_00201440"
ORIG_ADDR = 0x00201440
CAND_BASE = 0x00201440
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for script_vm_func_00201440 (0x00201440, 24 B):
#   ldr r0, [pc, #0xc]; ldr r0, [r0, #4]; ldr r0, [r0, #0x670]; sxth r0, r0; bx lr; .word 0x0043dcb0
ORIG_WORDS = [0xE59F000C, 0xE5900004, 0xE5900670, 0xE6BF0070, 0xE12FFF1E, 0x0043DCB0]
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
        r"// DECOMP_FUNC\(0x00201440,\s*24\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "script_vm_func_00201440 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, word_val: int) -> int:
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
    uc.mem_write(0x0043DCB0, struct.pack("<I", OBJ_ADDR + 0x1000))
    uc.mem_write(0x0043DCB4, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(OBJ_ADDR + 0x670, struct.pack("<I", word_val))
    uc.mem_write(OBJ_ADDR + 0x674, struct.pack("<I", 0x12345678))
    uc.emu_start(entry, RET_ADDR, count=1000)
    return uc.reg_read(UC_ARM_REG_R0)


CASES = [0, 1, 0x7FFF, 0x8000, 0xFFFF, 0x12348001]

MUTANTS = [
    ("m1_unsigned", "int16_t*>(p + 0x670)", "uint16_t*>(p + 0x670)"),
    ("m2_off", "p + 0x670", "p + 0x674"),
    ("m3_ptr", "0x0043dcb4", "0x0043dcb0"),
    ("m4_plus1", "return *reinterpret_cast<int16_t*>(p + 0x670);", "return *reinterpret_cast<int16_t*>(p + 0x670) + 1;"),
    ("m5_zero", "return *reinterpret_cast<int16_t*>(p + 0x670);", "return 0;"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, w in enumerate(CASES):
        o = run_case(True, None, w)
        c = run_case(False, cand, w)
        assert o == c, f"case {i} ({w:#x}) mismatch: {o:#x} vs {c:#x}"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, w) != run_case(False, m_cand, w) for w in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
