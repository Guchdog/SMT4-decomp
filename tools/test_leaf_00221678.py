"""Unicorn differential test for func_00221678 (0x00221678, 72 B)."""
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

FUNC_NAME = "func_00221678"
ORIG_ADDR = 0x00221678
CAND_BASE = 0x00221678
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

ORIG_WORDS = [
    0xE59F1038, 0xE59F3038, 0xE3A00000, 0xE5810060, 0xE5810064, 0xE5810068,
    0xE5931010, 0xE2832070, 0xE3811010, 0xE5831010, 0xE5921010, 0xE3811010,
    0xE5821010, 0xE583000C, 0xE582000C, 0xE12FFF1E, 0x0044EA80, 0x0044FD88,
]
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
        r"// DECOMP_FUNC\(0x00221678,\s*72\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "func_00221678 not found"
    fn_src = "#include <cstdint>\n" + m.group(1) + "\n"
    with tempfile.TemporaryDirectory() as td:
        td_p = pathlib.Path(td)
        cpp_p = td_p / "cand.cpp"
        obj_p = td_p / "cand.o"
        cpp_p.write_text(fn_src, encoding="utf-8")
        res = compile_tu_armv6k(cpp_p, obj_p)
        assert res.returncode == 0, f"compile failed: {res.stderr}"
        return load_elf_text_and_rodata(obj_p.read_bytes())


def run_case(is_orig: bool, cand_data, v10: int, v80: int) -> tuple[int, bytes, bytes]:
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
    uc.reg_write(UC_ARM_REG_R0, 0x12345678)
    uc.mem_write(0x0044EA80, b"\xAA" * 0x80)
    uc.mem_write(0x0044FD88, b"\x55" * 0xA0)
    uc.mem_write(0x0044FD88 + 0x10, struct.pack("<I", v10))
    uc.mem_write(0x0044FD88 + 0x80, struct.pack("<I", v80))
    uc.emu_start(entry, RET_ADDR, count=1000)
    return (
        uc.reg_read(UC_ARM_REG_R0),
        bytes(uc.mem_read(0x0044EA80, 0x80)),
        bytes(uc.mem_read(0x0044FD88, 0xA0)),
    )


CASES = [
    (0, 0),
    (0x01, 0x10),
    (0xFFFFFFFF, 0x0000000F),
]

MUTANTS = [
    ("m1_f68", "*reinterpret_cast<uint32_t*>(p1 + 0x68) = 0;", "*reinterpret_cast<uint32_t*>(p1 + 0x68) = 1;"),
    ("m2_or10", "*reinterpret_cast<uint32_t*>(p2 + 0x10) |= 0x10u;", "*reinterpret_cast<uint32_t*>(p2 + 0x10) |= 0x20u;"),
    ("m3_or80", "*reinterpret_cast<uint32_t*>(p2 + 0x80) |= 0x10u;", "*reinterpret_cast<uint32_t*>(p2 + 0x80) |= 0x20u;"),
    ("m4_f7c", "*reinterpret_cast<uint32_t*>(p2 + 0x7c) = 0;", "*reinterpret_cast<uint32_t*>(p2 + 0x7c) = 1;"),
    ("m5_ret1", "*reinterpret_cast<uint32_t*>(p2 + 0x7c) = 0;\n    return 0;", "*reinterpret_cast<uint32_t*>(p2 + 0x7c) = 0;\n    return 1;"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, (v10, v80) in enumerate(CASES):
        o = run_case(True, None, v10, v80)
        c = run_case(False, cand, v10, v80)
        assert o == c, f"case {i} mismatch"

    src = SRC_FILE.read_text(encoding="utf-8")
    killed = 0
    for name, old, new in MUTANTS:
        assert old in src, f"mutant target missing: {name}"
        m_cand = compile_cand(src.replace(old, new, 1))
        assert any(run_case(True, None, v10, v80) != run_case(False, m_cand, v10, v80) for v10, v80 in CASES), f"mutant survived: {name}"
        killed += 1

    print(f"PASS: {len(CASES)} cases + {killed}/{len(MUTANTS)} mutants (candidate {cand_size} B)")


if __name__ == "__main__":
    main()
