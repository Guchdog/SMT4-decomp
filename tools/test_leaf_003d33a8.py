"""Differential + negative-control test for battle_func_003d33a8 (0x003d33a8)."""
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
    UC_ARM_REG_SP,
)

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_ADDR = 0x003D33A8
FUNC_SIZE = 1992
SENTINEL = 0x00500000
STACK_TOP = 0x0060F000

CTX_ADDR = 0x00520000
BASE_ADDR = 0x00521000
ENTRY_ADDR = 0x00528000
E20_ADDR = 0x00529000
E24_ADDR = 0x00529100
E28_ADDR = 0x00529200
TBL_ADDR = 0x00530000
TBL_DATA_ADDR = 0x00532000
SLOT_ID = 2
SLOT_ARR_ADDR = 0x00540000
G9CA8_ADDR = 0x00560000
G5D18_ADDR = 0x00570000
G42C8_ADDR = 0x00572000

CALLEES = {
    0x00250960: ("func_00250960", 1),
    0x00245E2C: ("script_vm_func_00245e2c", 1),
    0x003DA180: ("engine_func_003da180", 1),
    0x002934D4: ("battle_func_002934d4", 1),
    0x003AF31C: ("func_003af31c", 1),
    0x0027E5C0: ("engine_func_0027e5c0", 1),
    0x0026C120: ("battle_func_0026c120", 5),
    0x00229BB8: ("func_00229bb8", 1),
    0x00256B80: ("battle_func_00256b80", 3),
    0x00256B04: ("battle_func_00256b04", 2),
    0x0023C748: ("battle_func_0023c748", 5),
    0x00245DE4: ("script_vm_func_00245de4", 0),
    0x00245E78: ("ui_func_00245e78", 2),
    0x00246EA4: ("battle_func_00246ea4", 4),
    0x002C4B30: ("engine_func_002c4b30", 2),
    0x003CFAB0: ("func_003cfab0", 3),
    0x00229CA4: ("script_vm_func_00229ca4", 2),
    0x00256BEC: ("script_vm_func_00256bec", 2),
    0x00227C48: ("ui_func_00227c48", 2),
    0x00255318: ("script_vm_func_00255318", 4),
    0x002553C0: ("script_vm_func_002553c0", 3),
    0x003C06AC: ("battle_func_003c06ac", 3),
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
    func_val, _func_size, _ = syms["battle_func_003d33a8"]
    patch_ranges = [(v, v + sz) for n, (v, sz, sh) in syms.items() if sh == text_idx and "003d33a8" in n]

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


def run_case(code_blob, entry_addr, is_orig, cfg):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    for base, size in (
        (0x00100000, 0x00400000),
        (0x00500000, 0x00100000),
        (0x00600000, 0x20000),
        (0x00700000, 0x100000),
    ):
        uc.mem_map(base, size)

    if is_orig:
        uc.mem_write(FUNC_ADDR, code_blob)
    else:
        uc.mem_write(0x00700000, code_blob)

    bx_lr_arm = struct.pack("<I", 0xE12FFF1E)
    for addr in CALLEES:
        uc.mem_write(addr, bx_lr_arm)

    uc.mem_write(0x00435D18, struct.pack("<I", G5D18_ADDR))
    uc.mem_write(0x00439CA8, struct.pack("<I", G9CA8_ADDR))
    uc.mem_write(0x00434278, struct.pack("<II", TBL_ADDR, TBL_DATA_ADDR))
    uc.mem_write(0x004342C8, struct.pack("<I", G42C8_ADDR))

    uc.mem_write(G42C8_ADDR + 0x760, struct.pack("<i", cfg.get("g760", 0)))
    uc.mem_write(G9CA8_ADDR + 0x7E38, struct.pack("<I", 0x9999))
    uc.mem_write(G42C8_ADDR + 0x49C8, struct.pack("<I", cfg.get("g42c8_val", 0)))

    uc.mem_write(CTX_ADDR, struct.pack("<I", BASE_ADDR))
    uc.mem_write(BASE_ADDR + 0x84, struct.pack("<I", SLOT_ID))
    uc.mem_write(BASE_ADDR + 0x1FC0, struct.pack("<I", SLOT_ARR_ADDR))
    uc.mem_write(BASE_ADDR + 0x1FC8, struct.pack("<h", cfg.get("b1fc8", 1)))
    uc.mem_write(BASE_ADDR + 0x44A0, struct.pack("<II", cfg.get("f44a0", 0), 0xF))
    uc.mem_write(BASE_ADDR + 0x49C8, struct.pack("<h", cfg.get("b49c8", 2)))

    uc.mem_write(ENTRY_ADDR + 0x00, struct.pack("<I", cfg.get("e0", 0)))
    uc.mem_write(ENTRY_ADDR + 0x20, struct.pack("<I", E20_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x24, struct.pack("<I", E24_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x28, struct.pack("<I", E28_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x30, struct.pack("<I", cfg.get("e30", 0)))
    uc.mem_write(ENTRY_ADDR + 0x34, struct.pack("<I", cfg.get("e34", 1)))
    uc.mem_write(ENTRY_ADDR + 0x580, struct.pack("<I", 0xCAFE))

    uc.mem_write(E20_ADDR + 0x00, struct.pack("<I", cfg.get("e20_0", 0)))
    uc.mem_write(E24_ADDR + 0x62, struct.pack("<h", 3))
    uc.mem_write(E28_ADDR + 0xFA, struct.pack("<H", cfg.get("e28_fa", 0)))

    uc.mem_write(SLOT_ARR_ADDR + 648 + 8, struct.pack("<H", 0x777))

    call_log = []

    def hook_code(uc_inst, address, _size, _ud):
        info = CALLEES.get(address)
        if not info:
            return
        name, arity = info
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        args = [r0, r1, r2, r3]
        if arity > 4:
            args.extend(struct.unpack(f"<{arity - 4}I", uc_inst.mem_read(sp, 4 * (arity - 4))))
        call_log.append((name, *args[:arity]))

        if name == "script_vm_func_00245e2c":
            uc_inst.reg_write(UC_ARM_REG_R0, 0x30 + r0)
        elif name == "battle_func_002934d4":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_2934d4", 0))
        elif name == "func_003af31c":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3af31c", 0))
        elif name == "engine_func_0027e5c0":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_27e5c0", 1))
        elif name == "battle_func_00256b80":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_256b80", 1))
        elif name == "script_vm_func_00245de4":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_245de4", 1))
        elif name == "ui_func_00245e78":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r1 in cfg.get("ok_bits", ()) else 0)
        elif name == "func_003cfab0":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3cfab0", 1))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, CTX_ADDR)
    uc.reg_write(UC_ARM_REG_R1, ENTRY_ADDR)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=400000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    state = (
        ret,
        struct.unpack("<I", uc.mem_read(ENTRY_ADDR, 4))[0],
        struct.unpack("<I", uc.mem_read(BASE_ADDR + 0x44A0, 4))[0],
        struct.unpack("<H", uc.mem_read(BASE_ADDR + 0x225A, 2))[0],
        uc.mem_read(TBL_DATA_ADDR + SLOT_ID * 0x3C7 * 4 + 9, 1)[0],
    )
    return call_log, state


CASES = [
    {"name": "early_2934d4_fail", "f44a0": 0x40, "r_2934d4": 1, "r_3af31c": 0},
    {"name": "early_20000_fail", "f44a0": 0x20100, "r_27e5c0": 0},
    {"name": "fast_20000_ok", "f44a0": 0x20000, "r_27e5c0": 1},
    {"name": "e30_1", "e30": 1},
    {"name": "e30_4_e20_1_ok", "e30": 4, "e20_0": 7, "r_3cfab0": 1},
    {"name": "e30_4_e20_1_fail", "e30": 4, "e20_0": 1, "r_3cfab0": 0},
    {"name": "e30_4_e20_0", "e30": 4, "e20_0": 0},
    {"name": "e30_5", "e30": 5},
    {"name": "def_20_245de4_0", "e20_0": 0x20, "r_245de4": 0},
    {"name": "def_rem_1c0", "e28_fa": 0x80, "ok_bits": ()},
    {"name": "def_3c06ac_30_nz", "e28_fa": 0x88, "ok_bits": (7, 3), "e20_0": 0x10, "g42c8_val": 5},
    {"name": "def_3c06ac_else", "e28_fa": 0x140, "ok_bits": (6, 8), "e20_0": 0},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_003d33a8.o"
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
        ("neg1_e30_1_byte", "set_tbl_byte(0x0Bu);", "set_tbl_byte(0x0Cu);"),
        ("neg2_e30_4_flag", "*reinterpret_cast<u32*>(entry) |= 0x204u;", "*reinterpret_cast<u32*>(entry) |= 0x200u;"),
        ("neg3_e30_5_byte", "set_tbl_byte(0x1Cu);", "set_tbl_byte(0x1Du);"),
        ("neg4_rem_1c0", "if ((rem & 0x1C0u) != 0u || (**reinterpret_cast<const u32* const*>(entry + 0x20u) & 0x60000u) != 0u)", "if ((rem & 0x100u) != 0u || (**reinterpret_cast<const u32* const*>(entry + 0x20u) & 0x60000u) != 0u)"),
        ("neg5_g42c8_branch", "set_tbl_byte((g42c8_val == 0u) ? 2u : 3u);", "set_tbl_byte((g42c8_val == 0u) ? 2u : 4u);"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_003d33a8_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_003d33a8_{mname}.o"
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
