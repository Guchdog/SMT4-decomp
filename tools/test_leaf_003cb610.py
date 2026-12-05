"""Differential + negative-control test for battle_func_003cb610 (0x003cb610)."""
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

FUNC_ADDR = 0x003CB610
FUNC_SIZE = 1940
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
ITEM_ARR_ADDR = 0x00540000
U_ARR_ADDR = 0x00550000
SLOT_ARR_ADDR = 0x00560000
P48B8_ADDR = 0x00575000
R5_PTR_ADDR = 0x00576000
G434290_ADDR = 0x00577000

CALLEES = {
    0x0027E92C: ("engine_func_0027e92c", 2),
    0x00229AA8: ("ui_func_00229aa8", 3),
    0x00282B94: ("ui_func_00282b94", 2),
    0x00229A34: ("script_vm_func_00229a34", 1),
    0x0023F640: ("func_0023f640", 1),
    0x003DE984: ("battle_func_003de984", 3),
    0x0027E854: ("ui_func_0027e854", 1),
    0x00250960: ("func_00250960", 1),
    0x003CF20C: ("engine_func_003cf20c", 3),
    0x00246EA4: ("battle_func_00246ea4", 4),
    0x00246F90: ("battle_func_00246f90", 5),
    0x0022A76C: ("battle_func_0022a76c", 3),
    0x003C0810: ("script_vm_func_003c0810", 1),
    0x00229BD0: ("battle_func_00229bd0", 5),
    0x0023EC3C: ("script_vm_func_0023ec3c", 1),
    0x003D0040: ("battle_func_003d0040", 3),
    0x002465C0: ("battle_func_002465c0", 3),
    0x00249B0C: ("battle_func_00249b0c", 1),
    0x00255398: ("script_vm_func_00255398", 2),
    0x003C85DC: ("script_vm_func_003c85dc", 0),
    0x003C87F0: ("script_vm_func_003c87f0", 0),
    0x003C881C: ("script_vm_func_003c881c", 0),
    0x003C8AE0: ("script_vm_func_003c8ae0", 0),
    0x00245E2C: ("script_vm_func_00245e2c", 1),
    0x002553C0: ("script_vm_func_002553c0", 3),
    0x003D0624: ("battle_func_003d0624", 6),
    0x003C8AA8: ("script_vm_func_003c8aa8", 0),
    0x003DDF20: ("battle_func_003ddf20", 4),
    0x002298E8: ("script_vm_func_002298e8", 2),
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
    func_val, _func_size, _ = syms["battle_func_003cb610"]
    patch_ranges = [(v, v + sz) for n, (v, sz, _) in syms.items() if "003cb610" in n]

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

    uc.mem_write(0x00434290, struct.pack("<I", G434290_ADDR))
    uc.mem_write(0x00434278, struct.pack("<II", TBL_ADDR, TBL_DATA_ADDR))
    uc.mem_write(TBL_DATA_ADDR + SLOT_ID * 0x3C7 * 4 + 9, b"\x00")

    uc.mem_write(CTX_ADDR, struct.pack("<I", BASE_ADDR))
    uc.mem_write(BASE_ADDR + 0x84, struct.pack("<I", SLOT_ID))
    uc.mem_write(BASE_ADDR + 0x88, struct.pack("<I", cfg.get("b88", 0)))
    uc.mem_write(BASE_ADDR + 0x1E98, struct.pack("<I", ITEM_ARR_ADDR))
    uc.mem_write(BASE_ADDR + 0x1FC0, struct.pack("<I", SLOT_ARR_ADDR))
    uc.mem_write(BASE_ADDR + 0x48B8, struct.pack("<I", P48B8_ADDR if cfg.get("has_48b8", True) else 0))
    uc.mem_write(BASE_ADDR + 0x49E4, struct.pack("<I", 0x9999))

    uc.mem_write(ENTRY_ADDR + 0x0, struct.pack("<I", cfg.get("e0", 0)))
    uc.mem_write(ENTRY_ADDR + 0x20, struct.pack("<I", E20_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x24, struct.pack("<I", E24_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x28, struct.pack("<I", E28_ADDR))

    uc.mem_write(E20_ADDR + 0x0, struct.pack("<I", cfg.get("e20_0", 0)))
    uc.mem_write(E24_ADDR + 0x62, struct.pack("<h", cfg.get("e24_62", 0)))
    uc.mem_write(E28_ADDR + 0xEA, struct.pack("<h", cfg.get("e28_ea", 80)))
    uc.mem_write(E28_ADDR + 0xFA, struct.pack("<H", cfg.get("e28_fa", 0)))

    for k, item_cfg in cfg.get("items", {}).items():
        ia = ITEM_ARR_ADDR + k * 276
        ua = U_ARR_ADDR + k * 0x300
        uc.mem_write(ia + 0x50, struct.pack("<I", item_cfg.get("flags", 0)))
        uc.mem_write(ua + 0x0, struct.pack("<I", item_cfg.get("u0", 0)))
        uc.mem_write(ua + 0x6E, struct.pack("<h", item_cfg.get("u6e", k)))
        uc.mem_write(ua + 0xCC + 0xFA, struct.pack("<H", item_cfg.get("fa", 0)))
        uc.mem_write(ua + 0xCC + 0xFC, struct.pack("<H", item_cfg.get("fc", 0)))
        uc.mem_write(ua + 0xCC + 0xFE, struct.pack("<H", item_cfg.get("fe", 0)))

    for k, u_cfg in cfg.get("units", {}).items():
        sa = SLOT_ARR_ADDR + k * 648
        uc.mem_write(sa, struct.pack("<I", u_cfg.get("flags", 0)))
        uc.mem_write(sa + 0x1C6, struct.pack("<H", u_cfg.get("f1c6", 0)))

    uc.mem_write(R5_PTR_ADDR + 8, struct.pack("<h", cfg.get("r5_idx", 1)))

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

        if name == "engine_func_0027e92c":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_27e92c", 0) & 0xFFFFFFFF)
        elif name == "ui_func_00229aa8":
            ret = 1 if r2 in cfg.get("bad_229aa8", ()) else 0
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "ui_func_00282b94":
            uc_inst.reg_write(UC_ARM_REG_R0, U_ARR_ADDR + r1 * 0x300)
        elif name == "script_vm_func_00229a34":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_229a34", 0))
        elif name == "script_vm_func_0023ec3c":
            uc_inst.reg_write(UC_ARM_REG_R0, 7)
        elif name == "battle_func_003d0040":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3d0040", 1))
        elif name == "battle_func_00249b0c":
            uc_inst.reg_write(UC_ARM_REG_R0, R5_PTR_ADDR if cfg.get("has_r5", False) else 0)
        elif name == "script_vm_func_00255398":
            if r1 == 2:
                uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_255398_2", 0))
            else:
                uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_255398_1d", 5))
        elif name == "script_vm_func_003c85dc":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3c85dc", 0))
        elif name == "script_vm_func_003c87f0":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3c87f0", 0x42))
        elif name == "script_vm_func_003c881c":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3c881c", 0))
        elif name == "script_vm_func_003c8ae0":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3c8ae0", 3))
        elif name == "script_vm_func_00245e2c":
            uc_inst.reg_write(UC_ARM_REG_R0, 0x99)
        elif name == "script_vm_func_003c8aa8":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3c8aa8", 0x55))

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
        struct.unpack("<I", uc.mem_read(BASE_ADDR + 0x49E4, 4))[0],
        uc.mem_read(TBL_DATA_ADDR + SLOT_ID * 0x3C7 * 4 + 9, 1)[0],
    )
    return call_log, state


CASES = [
    {"name": "early_27e92c_pos", "r_27e92c": 1},
    {"name": "early_27e92c_zero_skip_ret0", "r_27e92c": 0, "items": {5: {"flags": 1, "fc": 1, "fa": 0}}, "r_229a34": 1},
    {"name": "entry_2000_set", "e0": 0x2000, "items": {2: {"flags": 3}}},
    {
        "name": "all4_sp_flags_and_fe",
        "e24_62": 1,
        "items": {
            0: {"flags": 1, "u0": 2, "u6e": 0, "fc": 1, "fa": 0},
            1: {"flags": 1, "u0": 0, "u6e": 1, "fc": 0, "fa": 0x10},
            2: {"flags": 1, "u0": 8, "u6e": 2, "fc": 1, "fa": 0},
            3: {"flags": 1, "u0": 2, "u6e": 3, "fc": 1, "fa": 0},
            4: {"flags": 1, "fe": 1, "fc": 0x10},
        },
    },
    {
        "name": "only3_sp_flags_no_3c0810",
        "e24_62": 1,
        "items": {
            0: {"flags": 1, "u0": 2, "u6e": 0, "fc": 1, "fa": 0},
            1: {"flags": 1, "u0": 0, "u6e": 1, "fc": 0, "fa": 0x10},
            2: {"flags": 1, "u0": 8, "u6e": 2, "fc": 1, "fa": 0},
            4: {"flags": 1, "fe": 1, "fc": 0x10},
        },
    },
    {"name": "units_4_cnt_sets_1e", "e0": 0x1080, "units": {0: {"flags": 1, "f1c6": 0x10}, 1: {"flags": 1, "f1c6": 0x10}, 2: {"flags": 1, "f1c6": 0x10}, 3: {"flags": 1, "f1c6": 0x10}}},
    {"name": "e28_fa20_ea_le_800", "e24_62": 5, "e28_fa": 0x20, "e28_ea": 160, "items": {1: {"flags": 1}}},
    {"name": "e28_fa20_ea_gt_800", "e24_62": 5, "e28_fa": 0x20, "e28_ea": 900, "items": {1: {"flags": 1}}},
    {"name": "unit_400_triggers", "e0": 0x1080, "units": {10: {"flags": 1, "f1c6": 0x400}}},
    {"name": "r5_branch_a", "e0": 0x1080, "has_r5": True, "r_255398_2": 3, "r_3c85dc": 1, "r_3c87f0": 0x42},
    {"name": "r5_branch_b", "e0": 0x1080, "has_r5": True, "r_255398_2": 0, "r_3c881c": 7, "r_3c8ae0": 3, "r_255398_1d": 5, "r_3c8aa8": 0x55},
    {"name": "r5_fallback_2298e8", "e0": 0x1080, "has_r5": True, "r_255398_2": 0, "r_3c881c": 0},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_003cb610.o"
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
        ("neg1_early_27e92c", "if (engine_func_0027e92c(*reinterpret_cast<void* const*>(0x00434290u), entry) > 0)", "if (engine_func_0027e92c(*reinterpret_cast<void* const*>(0x00434290u), entry) >= 0)"),
        ("neg2_entry_2000_byte", "tbl_data[slot * 0x3C7u * 4u + 9u] = 0x14u;", "tbl_data[slot * 0x3C7u * 4u + 9u] = 0x15u;"),
        ("neg3_sp_flags_check", "if (sp8 != 0u && sp_flags[0] != 0u && sp_flags[1] != 0u && sp_flags[2] != 0u && sp_flags[3] != 0u)", "if (sp8 != 0u && sp_flags[0] != 0u && sp_flags[1] != 0u && sp_flags[2] != 0u)"),
        ("neg4_ea_div8", "s32 val = ea / 8;", "s32 val = ea / 4;"),
        ("neg5_final_1e", "tbl_data[slot * 0x3C7u * 4u + 9u] = 0x1Eu;", "tbl_data[slot * 0x3C7u * 4u + 9u] = 0x1Fu;"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_003cb610_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_003cb610_{mname}.o"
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
