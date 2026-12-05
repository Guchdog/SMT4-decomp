"""Differential + negative-control test for ui_func_003bd508 (0x003bd508)."""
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

FUNC_ADDR = 0x003BD508
FUNC_SIZE = 1800
SENTINEL = 0x00500000
VFP_INIT_ADDR = 0x00501000

MGR_BASE = 0x00520000
CASTER_BASE = 0x00530000
TARGET_BASE = 0x00531000
CASTER_META = 0x00532000
TARGET_META = 0x00533000
SKILL_BASE = 0x00540000
SKILL_OVR_BASE = 0x00541000
P2_BASE = 0x00550000
DIFF_BASE = 0x00560000
ITEM_BASE = 0x00570000
STACK_TOP = 0x0060F000

CALLEES = {
    0x00293C98: "ui_func_00293c98",
    0x002AE3F0: "battle_func_002ae3f0",
    0x002B4854: "camp_func_002b4854",
    0x00282B94: "ui_func_00282b94",
    0x002475E4: "camp_func_002475e4",
    0x003BF77C: "ui_func_003bf77c",
    0x002C4B30: "engine_func_002c4b30",
    0x00246554: "func_00246554",
    0x002462A0: "ui_func_002462a0",
    0x0022AAAC: "ui_func_0022aaac",
    0x0027DCA0: "ui_func_0027dca0",
    0x0022AC9C: "func_0022ac9c",
    0x002AE394: "script_vm_func_002ae394",
    0x0028412C: "func_0028412c",
    0x00256020: "script_vm_func_00256020",
    0x0022AD74: "func_0022ad74",
    0x002840B8: "camp_func_002840b8",
    0x0023EBF0: "camp_func_0023ebf0",
    0x0023EC3C: "script_vm_func_0023ec3c",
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
    func_val, func_size, _ = syms["ui_func_003bd508"]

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
                if not (func_val <= r_offset < func_val + func_size):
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
                    pc = base_addr + r_offset + 8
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
    # mrc p15,0,r0,c1,c0,2; orr r0,r0,#0x00f00000; mcr p15,0,r0,c1,c0,2;
    # mov r0,#0x40000000; vmsr fpexc,r0; bx lr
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

    bx_lr = struct.pack("<I", 0xE12FFF1E)
    for addr in CALLEES:
        uc.mem_write(addr, bx_lr)

    # Manager setup
    uc.mem_write(MGR_BASE + 0xF4, struct.pack("<B", cfg.get("mgr_f4", 0)))
    uc.mem_write(MGR_BASE + 0xF6, struct.pack("<b", cfg.get("mgr_f6", 0)))
    uc.mem_write(MGR_BASE + 0x44A0, struct.pack("<I", cfg.get("mgr_44a0", 0)))
    uc.mem_write(MGR_BASE + 0x44A8, struct.pack("<I", cfg.get("mgr_44a8", 0)))

    # Caster / target unit flags
    uc.mem_write(CASTER_BASE, struct.pack("<I", cfg.get("caster_flags", 0)))
    uc.mem_write(TARGET_BASE, struct.pack("<I", cfg.get("target_flags", 0)))

    # Meta structs
    uc.mem_write(CASTER_META + 0xF6, struct.pack("<hh", cfg.get("c_f6", 10), cfg.get("c_f8", 10)))
    uc.mem_write(TARGET_META, struct.pack("<B", cfg.get("t_flags", 4)))
    uc.mem_write(TARGET_META + 0xF6, struct.pack("<hh", cfg.get("t_f6", 10), cfg.get("t_f8", 10)))
    uc.mem_write(TARGET_META + 0x14A, struct.pack("<B", cfg.get("t_14a", 99)))

    # Skill structs
    if cfg.get("skill_present", True):
        uc.mem_write(SKILL_BASE + 0x23, struct.pack("<B", cfg.get("sk_23", 0)))
        uc.mem_write(SKILL_BASE + 0x28, struct.pack("<I", cfg.get("sk_28", 0)))
        uc.mem_write(SKILL_BASE + 0x2F, struct.pack("<B", cfg.get("sk_2f", 1)))
        uc.mem_write(SKILL_BASE + 0x35, struct.pack("<B", cfg.get("sk_35", 0)))
        uc.mem_write(SKILL_BASE + 0x36, struct.pack("<H", cfg.get("sk_36", 0)))
        uc.mem_write(SKILL_BASE + 0x48, struct.pack("<B", cfg.get("sk_48", 0)))

    if cfg.get("p2_present", False):
        uc.mem_write(P2_BASE + 0x62, struct.pack("<H", cfg.get("p2_62", 0)))

    uc.mem_write(DIFF_BASE + 12, struct.pack("<f", cfg.get("diff_mult", 1.5)))
    uc.mem_write(ITEM_BASE + 0x2E, struct.pack("<B", cfg.get("item_2e", 10)))

    call_log = []
    ec3c_seq = list(cfg.get("ec3c_seq", [50, 50, 50, 50, 50, 50, 50, 50, 50, 50]))

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)

        if name == "ui_func_00293c98":
            uc_inst.reg_write(UC_ARM_REG_R0, MGR_BASE)
        elif name == "battle_func_002ae3f0":
            ret = SKILL_BASE if cfg.get("skill_present", True) else 0
            if r0 == cfg.get("p2_62", 0) and r0 != 0:
                ret = SKILL_OVR_BASE
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0))
        elif name == "camp_func_002b4854":
            uc_inst.reg_write(UC_ARM_REG_R0, P2_BASE if cfg.get("p2_present", False) else 0)
        elif name == "ui_func_00282b94":
            if r1 == 1:
                uc_inst.reg_write(UC_ARM_REG_R0, CASTER_BASE)
            elif r1 == 2:
                uc_inst.reg_write(UC_ARM_REG_R0, 0 if cfg.get("target_null2", False) else TARGET_BASE)
            else:
                uc_inst.reg_write(UC_ARM_REG_R0, 0)
        elif name == "camp_func_002475e4":
            buf = bytearray(0x24)
            struct.pack_into("<H", buf, 2, cfg.get("sub_elem1", 3))
            struct.pack_into("<h", buf, 4, cfg.get("fp_val", 7))
            buf[0x11] = cfg.get("elem", 2)
            buf[0x12] = cfg.get("rate", 80)
            uc_inst.mem_write(r0, bytes(buf))
        elif name == "ui_func_003bf77c":
            uc_inst.reg_write(UC_ARM_REG_R0, 0x80000000)
            call_log.append((name, r0))
        elif name == "engine_func_002c4b30":
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif name == "func_00246554":
            uc_inst.reg_write(UC_ARM_REG_R0, r0 + 10)
        elif name == "ui_func_002462a0":
            ret = cfg.get("res_2462a0", {}).get(r1, 100)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0, r1, r2, r3))
        elif name == "ui_func_0022aaac":
            ret = cfg.get("res_22aaac", {}).get(r1, 0)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "ui_func_0027dca0":
            uc_inst.reg_write(UC_ARM_REG_R0, CASTER_META if r1 == 1 else TARGET_META)
        elif name == "func_0022ac9c":
            uc_inst.mem_write(r1, struct.pack("<I", 1))
        elif name == "script_vm_func_002ae394":
            uc_inst.reg_write(UC_ARM_REG_R0, r0 + 100)
        elif name == "func_0028412c":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("bonus_28412c", 15))
            call_log.append((name, r1, r2))
        elif name == "script_vm_func_00256020":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("rand_256020", 3) & 0xFFFFFFFF)
        elif name == "func_0022ad74":
            arr = cfg.get("arr9", [0] * 9)
            uc_inst.mem_write(r1, struct.pack("<9H", *arr))
        elif name == "camp_func_002840b8":
            uc_inst.reg_write(UC_ARM_REG_R0, ITEM_BASE if r0 != 0 else 0)
        elif name == "camp_func_0023ebf0":
            uc_inst.reg_write(UC_ARM_REG_R0, DIFF_BASE)
        elif name == "script_vm_func_0023ec3c":
            ret = ec3c_seq.pop(0) if ec3c_seq else 50
            uc_inst.reg_write(UC_ARM_REG_R0, ret)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    # 5th arg target_idx = 2 on stack
    uc.mem_write(STACK_TOP, struct.pack("<I", 2))
    uc.reg_write(UC_ARM_REG_R0, 100)  # skill_id
    uc.reg_write(UC_ARM_REG_R1, 0)
    uc.reg_write(UC_ARM_REG_R2, 11)   # a2
    uc.reg_write(UC_ARM_REG_R3, 1)    # caster_idx
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=200000)

    return uc.reg_read(UC_ARM_REG_R0), call_log


CASES = [
    {"name": "elem0_sk35_bit5", "elem": 0, "sk_35": 0x20},
    {"name": "elem0_sk2f_zero", "elem": 0, "sk_2f": 0},
    {"name": "elem0_skill_null", "elem": 0, "skill_present": False},
    {"name": "elem1_sub_hit", "elem": 1, "sub_elem1": 3, "rate": 90, "t_14a": 60, "ec3c_seq": [40, 20]},
    {"name": "elem1_sub_miss_14a", "elem": 1, "sub_elem1": 3, "rate": 90, "t_14a": 30, "ec3c_seq": [40, 20]},
    {"name": "elem1_sub_miss_14a_eq", "elem": 1, "sub_elem1": 3, "rate": 90, "t_14a": 40, "ec3c_seq": [40, 20]},
    {"name": "elem1_sub_6_skip_14a", "elem": 1, "sub_elem1": 6, "rate": 90, "t_14a": 10, "ec3c_seq": [20]},
    {"name": "elem13_multi", "elem": 0x13, "rate": 75, "ec3c_seq": [10, 99, 10, 99, 10]},
    {"name": "elem16_multi_sk36", "elem": 0x16, "sk_36": 0x2000, "rate": 80, "ec3c_seq": [10, 10, 10, 10, 10, 10]},
    {"name": "p2_override_sk48", "p2_present": True, "p2_62": 222, "elem": 2, "sk_48": 1},
    {"name": "block_170000", "elem": 2, "res_22aaac": {12: 0x10000}},
    {"name": "target_flag_20", "elem": 2, "target_flags": 0x20},
    {"name": "rate_255_bypass", "elem": 2, "rate": 255},
    {"name": "mgr44a8_block", "elem": 2, "mgr_44a8": 0x04000000},
    {"name": "mgr44a8_80_bypass", "elem": 2, "mgr_44a8": 0x80},
    {"name": "mgr44a0_40000_elem10", "elem": 10, "mgr_44a0": 0x40000, "caster_flags": 2},
    {"name": "caster_bonus_items", "elem": 3, "caster_flags": 2, "arr9": [1, 2, 0, 0, 0, 0, 0, 0, 0], "t_flags": 0},
    {"name": "skill_b23_extract", "elem": 2, "sk_23": 1, "sk_28": (19 << 12), "mgr_f4": 2, "mgr_f6": -5, "t_flags": 4},
    {"name": "mgr_f4_adj_flag4", "elem": 5, "mgr_f4": 5, "mgr_f6": 25, "t_flags": 4, "ec3c_seq": [95]},
    {"name": "mgr_f4_adj_noflag4", "elem": 3, "mgr_f4": 3, "mgr_f6": 25, "t_flags": 0, "ec3c_seq": [95]},
    {"name": "clamp_lower_half", "elem": 2, "rate": 80, "c_f6": 0, "t_f6": 200, "ec3c_seq": [35]},
    {"name": "elem10_items_no_penalty", "elem": 10, "rate": 80, "arr9": [1, 2, 3, 0, 0, 0, 0, 0, 0], "item_2e": 20, "ec3c_seq": [75]},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_003bd508.o"
    obj_path.parent.mkdir(parents=True, exist_ok=True)
    res = compile_tu_armv6k(cpp_path, obj_path)
    if res.returncode != 0:
        raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")

    cand_bytes, cand_entry = patch_cand_elf(obj_path.read_bytes())

    for cfg in CASES:
        ro = run_case(orig_bytes, FUNC_ADDR, True, cfg)
        rc = run_case(cand_bytes, cand_entry, False, cfg)
        if ro != rc:
            print(f"MISMATCH in {cfg['name']}: orig={ro} cand={rc}")
            sys.exit(1)
    print(f"PASS: {len(CASES)}/{len(CASES)} differential cases matched.")

    mutations = [
        ("neg1_elem16_mask", "mask = 0x3E8u;", "mask = 0x3E0u;"),
        ("neg2_b23_shift", "(*reinterpret_cast<const u32*>(skill + 0x28u) << 15) >> 27;", "(*reinterpret_cast<const u32*>(skill + 0x28u) << 14) >> 27;"),
        ("neg3_clamp_half", "const f32 c_half = 0.5f;", "const f32 c_half = 0.25f;"),
        ("neg4_skip_item_k", "k_u16 != 0xAu", "k_u16 != 0x9u"),
        ("neg5_t_meta_14a", "if (static_cast<s32>(t_meta[0x14Au]) <= static_cast<s32>(r99))", "if (static_cast<s32>(t_meta[0x14Au]) < static_cast<s32>(r99))"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_003bd508_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_003bd508_{mname}.o"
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
