"""Unicorn differential test for func_002327c4 (0x002327c4, 20 B)."""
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

FUNC_NAME = "func_002327c4"
ORIG_ADDR = 0x002327C4
CAND_BASE = 0x002327C4
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for func_002327c4 (0x002327c4, 20 B):
#   ldr r0, [pc, #8]; ldr r0, [r0]; ldr r0, [r0, #0x10]; bx lr; .word 0x0044cdf0
ORIG_WORDS = [0xE59F0008, 0xE5900000, 0xE5900010, 0xE12FFF1E, 0x0044CDF0]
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
        r"// DECOMP_FUNC\(0x002327c4,\s*20\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_002327c4 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, val: int) -> int:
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
    uc.mem_write(0x0044CDF0, struct.pack("<I", OBJ_ADDR))
    uc.mem_write(0x0044CDF4, struct.pack("<I", OBJ_ADDR + 0x40))
    uc.mem_write(OBJ_ADDR + 0x10, struct.pack("<I", val))
    uc.mem_write(OBJ_ADDR + 0x14, struct.pack("<I", 0xCAFEBABE))
    uc.emu_start(entry, RET_ADDR, count=1000)
    return uc.reg_read(UC_ARM_REG_R0)


CASES = [0, 1, 0x12345678, 0x80000000, 0xFFFFFFFF]

MUTANTS = [
    ("m1_off", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return *reinterpret_cast<uint32_t*>(p + 0x10);", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return *reinterpret_cast<uint32_t*>(p + 0x14);"),
    ("m2_ptr", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf4);"),
    ("m3_width16", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return *reinterpret_cast<uint32_t*>(p + 0x10);", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return *reinterpret_cast<uint16_t*>(p + 0x10);"),
    ("m4_plus1", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return *reinterpret_cast<uint32_t*>(p + 0x10);", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return *reinterpret_cast<uint32_t*>(p + 0x10) + 1;"),
    ("m5_zero", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return *reinterpret_cast<uint32_t*>(p + 0x10);", "func_002327c4() {\n    uint8_t* p = *reinterpret_cast<uint8_t**>(0x0044cdf0);\n    return 0;"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, v in enumerate(CASES):
        o = run_case(True, None, v)
        c = run_case(False, cand, v)
        assert o == c, f"case {i} ({v:#x}) mismatch: {o:#x} vs {c:#x}"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, v) != run_case(False, m_cand, v) for v in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
