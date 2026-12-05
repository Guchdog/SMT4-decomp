"""Unicorn differential test for camp_func_002003f8 (0x002003f8, 24 B)."""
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

FUNC_NAME = "camp_func_002003f8"
ORIG_ADDR = 0x002003F8
CAND_BASE = 0x002003F8
DATA_BASE = 0x00500000
SRC_FILE = REPO_ROOT / "src/engine/leaf_batch20_b.cpp"

# Original ARMv6K words for camp_func_002003f8 (0x002003f8, 24 B):
#   ldr r0, [pc, #0xc]; ldr r0, [r0]; cmp r0, #0; movne r0, #1; bx lr; .word 0x0043db10
ORIG_WORDS = [0xE59F000C, 0xE5900000, 0xE3500000, 0x13A00001, 0xE12FFF1E, 0x0043DB10]
ORIG_BYTES = struct.pack(f"<{len(ORIG_WORDS)}I", *ORIG_WORDS)

STACK_TOP = 0x00680000
RET_ADDR = 0x00100004


def parse_elf(elf_bytes: bytes):
    e_shoff = struct.unpack_from("<I", elf_bytes, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    secs = [struct.unpack_from("<10I", elf_bytes, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = elf_bytes[secs[e_shstrndx][4] : secs[e_shstrndx][4] + secs[e_shstrndx][5]]
    sec_map = {shstr[s[0] : shstr.index(0, s[0])].decode("ascii"): (i, s) for i, s in enumerate(secs)}
    _, sym_sec = sec_map[".symtab"]
    _, str_sec = sec_map[".strtab"]
    strtab = elf_bytes[str_sec[4] : str_sec[4] + str_sec[5]]
    syms = []
    for j in range(sym_sec[5] // 16):
        st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(
            "<IIIBBH", elf_bytes, sym_sec[4] + j * 16
        )
        syms.append((strtab[st_name : strtab.index(0, st_name)].decode("ascii", errors="replace"), st_value, st_size, st_info, st_shndx))
    return secs, sec_map, syms


def load_elf_text_and_rodata(elf_bytes: bytes):
    _, sec_map, syms = parse_elf(elf_bytes)
    text_idx, text_sec = sec_map[".text"]
    text = bytearray(elf_bytes[text_sec[4] : text_sec[4] + text_sec[5]])
    sec_addrs = {text_idx: CAND_BASE}
    sec_bufs = {text_idx: text}
    next_data = DATA_BASE
    for _, (idx, sec) in sec_map.items():
        if idx != text_idx and (sec[2] & 0x2) and sec[5] > 0:
            next_data = (next_data + 15) & ~15
            sec_addrs[idx] = next_data
            sec_bufs[idx] = bytearray(sec[5]) if sec[1] == 8 else bytearray(elf_bytes[sec[4] : sec[4] + sec[5]])
            next_data += sec[5]
    return sec_addrs, sec_bufs


def compile_cand(src_override: str | None = None):
    text = src_override if src_override is not None else SRC_FILE.read_text(encoding="utf-8")
    m = re.search(
        r"// DECOMP_FUNC\(0x002003f8,\s*24\)\s*(extern \"C\"[\s\S]*?\n\})",
        text,
    )
    assert m, "camp_func_002003f8 not found"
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
    uc.mem_write(0x0043DB10, struct.pack("<I", val))
    uc.emu_start(entry, RET_ADDR, count=1000)
    return uc.reg_read(UC_ARM_REG_R0)


CASES = [0, 1, 2, 0x7FFFFFFF, 0x80000000, 0xFFFFFFFF]

MUTANTS = [
    ("m1_invert", "!= 0 ? 1 : 0", "== 0 ? 1 : 0"),
    ("m2_ret2", "!= 0 ? 1 : 0", "!= 0 ? 2 : 0"),
    ("m3_nonzero_ret", "!= 0 ? 1 : 0", "!= 0 ? 1 : 3"),
    ("m4_wrong_addr", "0x0043db10", "0x0043db14"),
    ("m5_always_zero", "return *reinterpret_cast<uint32_t*>(0x0043db10) != 0 ? 1 : 0;", "return 0;"),
]


def main():
    cand = compile_cand()
    cand_size = len(cand[1][next(iter(cand[1]))])
    for i, v in enumerate(CASES):
        r_o = run_case(True, None, v)
        r_c = run_case(False, cand, v)
        assert r_o == r_c, f"case {i} ({v:#x}) mismatch: {r_o} vs {r_c}"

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
