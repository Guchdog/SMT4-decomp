"""Differential + negative-control test for ui_func_00393a00 (0x00393a00)."""
import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_S3,
    UC_ARM_REG_S4,
    UC_ARM_REG_SP,
)

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_ADDR = 0x00393A00
FUNC_SIZE = 1984
SENTINEL = 0x00500000
VFP_INIT_ADDR = 0x00501000
STACK_TOP = 0x0060F000

R7_ADDR = 0x00520000
R4_ADDR = 0x00521000
R5_ADDR = 0x00522000
MGR_ADDR = 0x00523000

CALLEES = {
    0x002333AC: "func_002333ac",
    0x002C5F58: "ui_func_002c5f58",
    0x002107B4: "func_002107b4",
    0x002CC17C: "func_002cc17c",
    0x002EBDF0: "func_002ebdf0",
    0x002C5FA4: "battle_func_002c5fa4",
    0x002CC19C: "func_002cc19c",
    0x00233354: "func_00233354",
    0x002BF710: "ui_func_002bf710",
    0x002B217C: "ui_func_002b217c",
    0x002A8D68: "ui_func_002a8d68",
    0x002A8CFC: "func_002a8cfc",
    0x002CC18C: "func_002cc18c",
    0x002BA46C: "ui_func_002ba46c",
    0x002EBE00: "func_002ebe00",
    0x002B740C: "ui_func_002b740c",
    0x002B73A4: "ui_func_002b73a4",
    0x002C1D3C: "ui_func_002c1d3c",
    0x002B7A10: "func_002b7a10",
    0x0026E9C4: "func_0026e9c4",
}
THUMB_CALLEES = {0x002C5F58}


def parse_elf_symbols(elf_bytes):
    e_shoff = struct.unpack_from("<I", elf_bytes, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", elf_bytes, 46)
    shstr_off, shstr_size = struct.unpack_from("<II", elf_bytes, e_shoff + e_shstrndx * e_shentsize + 16)
    shstr = elf_bytes[shstr_off : shstr_off + shstr_size]
    sections = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        sh_name, sh_type, _flags, _addr, sh_offset, sh_size, sh_link, _info, _align, sh_entsize = struct.unpack_from(
            "<IIIIIIIIII", elf_bytes, off
        )
        name = shstr[sh_name : shstr.find(b"\x00", sh_name)].decode("ascii", "ignore")
        sections.append((name, sh_type, sh_offset, sh_size, sh_link, sh_entsize))

    syms = {}
    strtab = b""
    for name, sh_type, sh_offset, sh_size, _link, _entsize in sections:
        if name == ".strtab":
            strtab = elf_bytes[sh_offset : sh_offset + sh_size]
    for name, sh_type, sh_offset, sh_size, _link, sh_entsize in sections:
        if sh_type == 2:
            for pos in range(sh_offset, sh_offset + sh_size, sh_entsize or 16):
                st_name, st_value, st_size, st_info, _other, st_shndx = struct.unpack_from("<IIIBBH", elf_bytes, pos)
                sname = strtab[st_name : strtab.find(b"\x00", st_name)].decode("ascii", "ignore")
                syms[sname] = (st_value, st_size, st_shndx)
    return sections, syms


def patch_cand_elf(elf_bytes, base_addr=0x00700000):
    sections, syms = parse_elf_symbols(elf_bytes)
    text_sec = next(s for s in sections if s[0] == ".text")
    text_idx = sections.index(text_sec)
    text_bytes = bytearray(elf_bytes[text_sec[2] : text_sec[2] + text_sec[3]])
    func_val, _func_size, _ = syms["ui_func_00393a00"]
    patch_ranges = [(v, v + sz) for n, (v, sz, sh) in syms.items() if sh == text_idx and "00393a00" in n]

    rodata_blobs = {}
    for s in sections:
        if s[0].startswith(".rodata") and s[3] > 0:
            rodata_blobs[sections.index(s)] = elf_bytes[s[2] : s[2] + s[3]]

    while len(text_bytes) % 16 != 0:
        text_bytes.append(0)
    sec_addrs = {text_idx: base_addr}
    for sidx, blob in rodata_blobs.items():
        sec_addrs[sidx] = base_addr + len(text_bytes)
        text_bytes.extend(blob)
        while len(text_bytes) % 16 != 0:
            text_bytes.append(0)

    sym_by_idx = {}
    strtab = b""
    for name, sh_type, sh_offset, sh_size, _link, _entsize in sections:
        if name == ".strtab":
            strtab = elf_bytes[sh_offset : sh_offset + sh_size]
    for name, sh_type, sh_offset, sh_size, _link, sh_entsize in sections:
        if sh_type == 2:
            for idx, pos in enumerate(range(sh_offset, sh_offset + sh_size, sh_entsize or 16)):
                st_name, st_value, st_size, st_info, _other, st_shndx = struct.unpack_from("<IIIBBH", elf_bytes, pos)
                sname = strtab[st_name : strtab.find(b"\x00", st_name)].decode("ascii", "ignore")
                sym_by_idx[idx] = (sname, st_value, st_shndx)

    ext_addrs = {v: k for k, v in CALLEES.items()}
    for name, sh_type, sh_offset, sh_size, _link, sh_entsize in sections:
        if name == ".rel.text":
            for pos in range(sh_offset, sh_offset + sh_size, sh_entsize or 8):
                r_offset, r_info = struct.unpack_from("<II", elf_bytes, pos)
                if not any(lo <= r_offset < hi for lo, hi in patch_ranges):
                    continue
                r_type = r_info & 0xFF
                r_sym = r_info >> 8
                sname, st_value, st_shndx = sym_by_idx[r_sym]
                if sname in ext_addrs:
                    target = ext_addrs[sname]
                elif st_shndx in sec_addrs:
                    target = sec_addrs[st_shndx] + st_value
                else:
                    raise RuntimeError(f"Unresolved sym {sname} shndx={st_shndx}")

                insn = struct.unpack_from("<I", text_bytes, r_offset)[0]
                if r_type in (28, 29):
                    if st_shndx == text_idx and sname == "":
                        continue
                    pc = base_addr + r_offset
                    addend = (insn & 0x00FFFFFF) << 2
                    if addend & 0x02000000:
                        addend -= 0x04000000
                    imm24 = ((target + addend - pc) >> 2) & 0x00FFFFFF
                    struct.pack_into("<I", text_bytes, r_offset, (insn & 0xFF000000) | imm24)
                elif r_type in (43, 44):
                    addend16 = ((insn >> 4) & 0xF000) | (insn & 0x0FFF)
                    if addend16 & 0x8000:
                        addend16 -= 0x10000
                    val = (target + addend16) & 0xFFFF if r_type == 43 else ((target + addend16) >> 16) & 0xFFFF
                    new_insn = (insn & 0xFFF0F000) | ((val & 0xF000) << 4) | (val & 0x0FFF)
                    struct.pack_into("<I", text_bytes, r_offset, new_insn)
                elif r_type == 2:
                    addend = struct.unpack_from("<i", text_bytes, r_offset)[0]
                    struct.pack_into("<I", text_bytes, r_offset, (target + addend) & 0xFFFFFFFF)
                else:
                    raise RuntimeError(f"Unsupported reloc type {r_type}")

    return bytes(text_bytes), base_addr + func_val


def enable_vfp(uc):
    stub = struct.pack(
        "<6I",
        0xEE110F50,
        0xE380060F,
        0xEE010F50,
        0xE3A00101,
        0xEEE80A10,
        0xE12FFF1E,
    )
    uc.mem_write(VFP_INIT_ADDR, stub)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(VFP_INIT_ADDR, SENTINEL, count=20)


def f2u(val):
    return struct.unpack("<I", struct.pack("<f", val))[0]


def u2f(reg_val):
    return round(struct.unpack("<f", struct.pack("<I", reg_val))[0], 4)


def run_case(code_blob, entry_addr, is_orig, cfg):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    for base, size in (
        (0x00100000, 0x00400000),
        (0x00500000, 0x00100000),
        (0x00600000, 0x20000),
        (0x00700000, 0x100000),
    ):
        uc.mem_map(base, size)

    enable_vfp(uc)
    if is_orig:
        uc.mem_write(FUNC_ADDR, code_blob)
    else:
        uc.mem_write(0x00700000, code_blob)

    bx_lr_arm = struct.pack("<I", 0xE12FFF1E)
    bx_lr_thumb = struct.pack("<H", 0x4770)
    for addr in CALLEES:
        if is_orig and addr in THUMB_CALLEES:
            uc.mem_write(addr, bx_lr_thumb)
        else:
            uc.mem_write(addr, bx_lr_arm)

    uc.mem_write(0x0014144C, struct.pack("<4f", 1.0, 0.0, 0.0, 0.0))
    for i in range(4):
        uc.mem_write(0x004D4680 + 0x2C + i * 16, struct.pack("<4f", 0.5 + i * 0.1, 0.6, 0.7, 0.8))
    uc.mem_write(0x0044EA00, struct.pack("<I", MGR_ADDR))

    uc.mem_write(R7_ADDR + 0x08, struct.pack("<hh", 5, 7))
    uc.mem_write(R7_ADDR + 0x0C, struct.pack("<I", R5_ADDR if cfg.get("has_r5", True) else 0))
    uc.mem_write(R7_ADDR + 0x10, struct.pack("<BB", cfg.get("r7_10", 10), cfg.get("r7_11", 20)))

    uc.mem_write(R4_ADDR + 0x00, struct.pack("<I", cfg.get("r4_0", 0)))
    uc.mem_write(R4_ADDR + 0x04, struct.pack("<ii", 100, 200))
    uc.mem_write(R4_ADDR + 0x0C, struct.pack("<ii", cfg.get("r4_c", 0x20), cfg.get("r4_10", 0x40)))
    uc.mem_write(R4_ADDR + 0x14, struct.pack("<II", 40, 24))
    uc.mem_write(R4_ADDR + 0x30, struct.pack("<f", cfg.get("r4_30", 0.0)))
    uc.mem_write(R4_ADDR + 0x34, struct.pack("<hhhh", cfg.get("mx", 1), cfg.get("my", 2), 33, 44))

    uc.mem_write(R5_ADDR + 0x04, struct.pack("<h", cfg.get("r5_4", 0)))
    uc.mem_write(R5_ADDR + 0x08, struct.pack("<f", cfg.get("r5_8", 0.75)))
    uc.mem_write(R5_ADDR + 0x0C, struct.pack("<B", cfg.get("r5_c", 0)))
    for i in range(4):
        uc.mem_write(R5_ADDR + 0x10 + i * 16, struct.pack("<4f", 0.2 + i * 0.1, 0.3, 0.4, 0.9))

    call_log = []

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)

        if name == "func_002333ac":
            uc_inst.reg_write(UC_ARM_REG_S0, f2u(cfg.get("s16_init", 0.8)))
        elif name == "ui_func_002c5f58":
            uc_inst.mem_write(r0, b"\x00" * (r2 * r3))
        elif name == "func_002107b4":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_2107b4", 0))
        elif name == "func_002cc17c":
            uc_inst.reg_write(UC_ARM_REG_R0, 0x55)
        elif name == "func_002ebdf0":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_2ebdf0", 0))
        elif name == "battle_func_002c5fa4":
            uc_inst.reg_write(UC_ARM_REG_R0, 0x100 + r0 * 16 + r1 * 4 + r2)
        elif name == "func_002cc19c":
            call_log.append((name, r0))
        elif name == "func_00233354":
            call_log.append((name,))
        elif name == "ui_func_002bf710":
            call_log.append((name, u2f(uc_inst.reg_read(UC_ARM_REG_S0))))
        elif name == "ui_func_002b217c":
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<II", uc_inst.mem_read(sp, 8))
            rows = tuple(tuple(round(v, 4) for v in struct.unpack("<4f", uc_inst.mem_read(p, 16))) for p in (r0, r1, r2, r3))
            call_log.append((name, rows, s0, s1))
        elif name == "ui_func_002a8d68":
            call_log.append((name, r0, r1, r2))
            uc_inst.reg_write(UC_ARM_REG_R0, 77)
        elif name == "func_002a8cfc":
            call_log.append((name, u2f(uc_inst.reg_read(UC_ARM_REG_S0)), u2f(uc_inst.reg_read(UC_ARM_REG_S1)), u2f(uc_inst.reg_read(UC_ARM_REG_S2))))
        elif name == "func_002cc18c":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_2cc18c", 0))
        elif name == "ui_func_002ba46c":
            call_log.append((name, r0, u2f(uc_inst.reg_read(UC_ARM_REG_S0))))
            uc_inst.reg_write(UC_ARM_REG_S0, f2u(12.5))
        elif name == "func_002ebe00":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_2ebe00", 0))
        elif name == "ui_func_002b740c":
            uc_inst.reg_write(UC_ARM_REG_S0, f2u(0.5))
        elif name == "ui_func_002b73a4":
            uc_inst.reg_write(UC_ARM_REG_S0, f2u(0.866))
        elif name == "ui_func_002c1d3c":
            call_log.append((name, r0, r1))
        elif name == "func_002b7a10":
            s_vals = tuple(u2f(uc_inst.reg_read(reg)) for reg in (UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2, UC_ARM_REG_S3, UC_ARM_REG_S4))
            call_log.append((name, s_vals))
        elif name == "func_0026e9c4":
            call_log.append((name,))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, 0x11223344)
    uc.reg_write(UC_ARM_REG_R1, R7_ADDR)
    uc.reg_write(UC_ARM_REG_R2, R4_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=300000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    r4_state = struct.unpack("<iii", uc.mem_read(R4_ADDR + 4, 12))
    return ret, r4_state, call_log


CASES = [
    {"name": "no_r5", "has_r5": False},
    {"name": "early_zero_s17", "s16_init": 0.0, "r5_c": 2, "r5_8": 0.5},
    {"name": "case0_all_flags", "r_2107b4": 1, "r7_10": 250, "r_2ebdf0": 1, "r5_c": 0xC6, "r5_4": 0},
    {"name": "case2_unknown", "r_2ebdf0": 1, "r5_c": 0x40, "r5_4": 2},
    {"name": "case1_basic_quad_rot", "r5_4": 1, "r5_c": 6, "r4_0": 0x800012, "r4_30": 32.0, "mx": 1, "my": 2, "r_2cc18c": 1, "r_2ebe00": 1},
    {"name": "case1_mx3_my3_400000", "r5_4": 1, "r5_c": 6, "r4_0": 0x400010, "r4_30": 16.0, "mx": 3, "my": 3, "r_2cc18c": 1},
    {"name": "case1_c1_cap", "r5_4": 1, "r5_c": 6, "r4_0": 0xC00010, "r4_10": 0xF8, "r7_11": 0x20, "r_2cc18c": 1},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_00393a00.o"
    obj_path.parent.mkdir(parents=True, exist_ok=True)
    res = compile_tu_armv6k(cpp_path, obj_path)
    if res.returncode != 0:
        raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")

    cand_bytes, cand_entry = patch_cand_elf(obj_path.read_bytes())

    for cfg in CASES:
        ro = run_case(orig_bytes, FUNC_ADDR, True, cfg)
        rc = run_case(cand_bytes, cand_entry, False, cfg)
        if ro != rc:
            print(f"MISMATCH in {cfg['name']}:")
            print(f"  orig={ro}")
            print(f"  cand={rc}")
            sys.exit(1)
    print(f"PASS: {len(CASES)}/{len(CASES)} differential cases matched.")

    mutations = [
        ("neg1_r4_c_clamp", "if (v >= 0x100) {\n            v = 0xFF;\n        }", "if (v >= 0x100) {\n            v = 0xFE;\n        }"),
        ("neg2_idx_swap", "s32 idx = (i == 2) ? 3 : ((i == 3) ? 2 : i);", "s32 idx = i;"),
        ("neg3_r5_4_cmp", "if (r5_4 == 1) {", "if (r5_4 == 2) {"),
        ("neg4_mx1_half", "qx += static_cast<s32>(*reinterpret_cast<const u32*>(r4 + 0x14u) >> 1);", "qx += static_cast<s32>(*reinterpret_cast<const u32*>(r4 + 0x14u));"),
        ("neg5_c1_cap", "if (c1 > 0x100) {\n                        c1 = 0x100;\n                    }", "if (c1 > 0x100) {\n                        c1 = 0x80;\n                    }"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_00393a00_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_00393a00_{mname}.o"
        mut_cpp.write_text(src_text.replace(old_s, new_s), encoding="utf-8")
        mres = compile_tu_armv6k(mut_cpp, mut_obj)
        assert mres.returncode == 0, f"Mutation {mname} compile failed: {mres.stderr}"
        mut_bytes, mut_entry = patch_cand_elf(mut_obj.read_bytes())
        detected = False
        for cfg in CASES:
            ro = run_case(orig_bytes, FUNC_ADDR, True, cfg)
            rm = run_case(mut_bytes, mut_entry, False, cfg)
            if ro != rm:
                detected = True
                break
        if not detected:
            raise RuntimeError(f"Negative control {mname} was NOT detected!")
        print(f"NEG PASS: {mname} detected.")

    print(f"ALL PASS: {len(CASES)} cases + {len(mutations)} negative controls.")


if __name__ == "__main__":
    main()
