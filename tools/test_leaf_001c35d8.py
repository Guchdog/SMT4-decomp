"""Differential + negative-control test for script_vm_func_001c35d8 (0x001c35d8)."""
import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_SP,
)

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_ADDR = 0x001C35D8
FUNC_SIZE = 1996
SENTINEL = 0x00500000
VFP_INIT_ADDR = 0x00501000
STACK_TOP = 0x0060F000

FLAGS_ADDR = 0x00518000
SRC_ST = 0x00520000
DST_ST = 0x00550000
DEMON_DST = 0x00580000
G433158_ADDR = 0x00590000

CALLEES = {
    0x002C0BA8: ("script_vm_func_002c0ba8", 1),
    0x002931CC: ("battle_func_002931cc", 1),
    0x00276488: ("script_vm_func_00276488", 0),
    0x0026FA94: ("script_vm_func_0026fa94", 1),
    0x00287E9C: ("engine_func_00287e9c", 1),
    0x002C0B94: ("ui_func_002c0b94", 0),
    0x001ED520: ("func_001ed520", 0),
    0x002BCF58: ("ui_func_002bcf58", 3),
    0x002899C4: ("script_vm_func_002899c4", 3),
    0x0033FAA4: ("func_0033faa4", 2),
    0x0029960C: ("engine_func_0029960c", 1),
    0x00334110: ("script_vm_func_00334110", 0),
    0x003951F4: ("camp_func_003951f4", 3),
    0x0026E8A0: ("shop_func_0026e8a0", 1),
    0x0029EE4C: ("camp_func_0029ee4c", 2),
    0x0029C468: ("camp_func_0029c468", 3),
    0x002A89E4: ("camp_func_002a89e4", 1),
    0x0026E88C: ("battle_func_0026e88c", 2),
    0x0029C950: ("script_vm_func_0029c950", 1),
    0x0026E85C: ("camp_func_0026e85c", 2),
    0x0026E690: ("camp_func_0026e690", 3),
    0x0026E594: ("ui_func_0026e594", 1),
}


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
    func_val, _func_size, _ = syms["script_vm_func_001c35d8"]
    patch_ranges = [(v, v + sz) for n, (v, sz, sh) in syms.items() if sh == text_idx and "001c35d8" in n]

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

    ext_addrs = {v[0]: k for k, v in CALLEES.items()}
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
    for addr in CALLEES:
        uc.mem_write(addr, bx_lr_arm)

    uc.mem_write(0x00433158, struct.pack("<I", G433158_ADDR))
    uc.mem_write(FLAGS_ADDR, bytes(cfg["flags"]))

    uc.mem_write(SRC_ST + 0x04, struct.pack("<I", 0x11223344))
    uc.mem_write(SRC_ST + 0x38, struct.pack("<I", 0x55667788))
    uc.mem_write(SRC_ST + 0x7E, b"\x5A")
    uc.mem_write(SRC_ST + 0x1F458, struct.pack("<I", 0xAABBCCDD))
    uc.mem_write(SRC_ST + 0x24B24, struct.pack("<I", 0xDEADBEEF))
    uc.mem_write(SRC_ST + 0x97E4, struct.pack("<I", 0xCAFEBABE))
    uc.mem_write(SRC_ST + 0x94 + 2 * 0x604 + 0x46, struct.pack("<H", 0x333))
    uc.mem_write(DST_ST + 0xC100 + 5 * 52 + 0xD0, struct.pack("<H", 0x777))

    call_log = []

    def hook_code(uc_inst, address, _size, _ud):
        info = CALLEES.get(address)
        if not info:
            return
        name, arity = info
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        args = [r0, r1, r2]

        if name == "script_vm_func_002c0ba8":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in cfg.get("true_flags", ()) else 0)
        elif name == "battle_func_002931cc":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in cfg.get("true_77", ()) else 0)
        elif name == "ui_func_002c0b94":
            uc_inst.reg_write(UC_ARM_REG_R0, DST_ST)
        elif name == "func_001ed520":
            uc_inst.reg_write(UC_ARM_REG_R0, SRC_ST)
        elif name == "camp_func_0029ee4c":
            idx = (r0 - (SRC_ST + 0x94)) // 0x604
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if idx in cfg.get("demons", ()) else 0)
        elif name == "camp_func_002a89e4":
            uc_inst.reg_write(UC_ARM_REG_R0, DEMON_DST)
        elif name == "ui_func_002bcf58":
            call_log.append((name, r0, r1, r2))
        else:
            call_log.append((name, *args[:arity]))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, FLAGS_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=500000)

    state = (
        struct.unpack("<I", uc.mem_read(DST_ST + 0x04, 4))[0],
        struct.unpack("<I", uc.mem_read(DST_ST + 0x38, 4))[0],
        uc.mem_read(DST_ST + 0x7E, 1)[0],
        struct.unpack("<I", uc.mem_read(DST_ST + 0x1F458, 4))[0],
        struct.unpack("<I", uc.mem_read(DST_ST + 0x24B24, 4))[0],
        struct.unpack("<H", uc.mem_read(DST_ST + 0xC100 + 5 * 52 + 0xD0, 2))[0],
        struct.unpack("<H", uc.mem_read(DEMON_DST + 0x44, 2))[0],
        uc.mem_read(DEMON_DST + 0x4A, 1)[0],
    )
    return call_log, state


CASES = [
    {
        "name": "all_flags_on_cases_0_1_2_4_5_6",
        "flags": [1, 1, 1, 0xFE, 1, 1, 1, 0],
        "true_flags": (0x426, 0x452, 0x453, 0x454, 0x467, 0x46F, 0x551, 0x555, 0x556, 0x674, 0x464),
        "true_77": (0x77, 0x7E),
        "demons": (2,),
    },
    {
        "name": "case_7_and_3_only",
        "flags": [0, 0, 0, 1, 0, 0, 0, 1],
        "true_flags": (),
        "true_77": (),
        "demons": (),
    },
    {
        "name": "all_zero_flags",
        "flags": [0] * 8,
        "true_flags": (0x45B, 0x474, 0x557, 0x67B),
        "true_77": (0x79,),
        "demons": (),
    },
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_001c35d8.o"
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
        ("neg1_skip_452", "if (i == 0x2Cu || i == 0x2Du || i == 0x2Eu)", "if (i == 0x2Cu || i == 0x2Du)"),
        ("neg2_skip_46f", "if (i == 8u)", "if (i == 9u)"),
        ("neg3_case1_s8", "static_cast<s8>(flags[3])", "static_cast<s32>(flags[3])"),
        ("neg4_case6_551", "script_vm_func_002899c4(0x551u, 1u, 1u);", "script_vm_func_002899c4(0x552u, 1u, 1u);"),
        ("neg5_case7_zero", "*reinterpret_cast<u16*>(dst_st + 0xC100u + i * 52u + 0xD0u) = 0u;", "*reinterpret_cast<u16*>(dst_st + 0xC100u + i * 52u + 0xD0u) = 1u;"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_001c35d8_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_001c35d8_{mname}.o"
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
