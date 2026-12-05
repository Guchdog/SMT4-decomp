"""Differential + negative-control test for camp_func_00218384 (0x00218384)."""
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

FUNC_ADDR = 0x00218384
FUNC_SIZE = 1820
SENTINEL = 0x00500000

SELF_BASE = 0x00520000
PT_BASE = 0x00540000
SKILL_BASE = 0x00550000
SUB_SKILL_BASE = 0x00551000
OVR_SKILL_BASE = 0x00552000
ITEM_BASE = 0x00560000
STACK_TOP = 0x0060F000

CALLEES = {
    0x00299558: "engine_func_00299558",
    0x002983DC: "camp_func_002983dc",
    0x002B8B78: "script_vm_func_002b8b78",
    0x0028CDE4: "camp_func_0028cde4",
    0x002AE3F0: "battle_func_002ae3f0",
    0x002623EC: "battle_func_002623ec",
    0x002A8A08: "camp_func_002a8a08",
    0x0028D090: "camp_func_0028d090",
    0x0033FF9C: "battle_func_0033ff9c",
    0x00295FAC: "script_vm_func_00295fac",
    0x002B4854: "camp_func_002b4854",
    0x0025067C: "ui_func_0025067c",
    0x0028CD9C: "camp_func_0028cd9c",
    0x0029EBA8: "engine_func_0029eba8",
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
    func_val, func_size, _ = syms["camp_func_00218384"]
    patch_ranges = [(v, v + sz) for n, (v, sz, _) in syms.items() if "00218384" in n]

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


def write_skill(uc, addr, sk_23=0, sk_28=0, sk_36=0, sk_38=0):
    uc.mem_write(addr + 0x23, struct.pack("<B", sk_23))
    uc.mem_write(addr + 0x28, struct.pack("<I", sk_28))
    uc.mem_write(addr + 0x36, struct.pack("<H", sk_36))
    uc.mem_write(addr + 0x38, struct.pack("<I", sk_38))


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

    bx_lr = struct.pack("<I", 0xE12FFF1E)
    for addr in CALLEES:
        uc.mem_write(addr, bx_lr)

    uc.mem_write(SELF_BASE + 0x3048, struct.pack("<I", 0))
    uc.mem_write(SELF_BASE + 0x305C, struct.pack("<I", cfg.get("slot", 2)))
    uc.mem_write(SELF_BASE + 0x3504, struct.pack("<i", cfg.get("val_3504", -42)))

    party_slots = cfg.get("party_slots", [10, 11, 12])
    uc.mem_write(PT_BASE + 0x9108, struct.pack("<3b", *party_slots))

    write_skill(uc, SKILL_BASE, **cfg.get("skill", {}))
    write_skill(uc, SUB_SKILL_BASE, **cfg.get("sub_skill", {}))
    write_skill(uc, OVR_SKILL_BASE, **cfg.get("ovr_skill", {}))

    uc.mem_write(ITEM_BASE + 0x62, struct.pack("<H", cfg.get("item_62", 0)))
    uc.mem_write(ITEM_BASE + 0x64, struct.pack("<HH", cfg.get("item_64", 0), cfg.get("item_66", 0)))
    uc.mem_write(ITEM_BASE + 0x68, struct.pack("<BBB", cfg.get("item_68", 0), cfg.get("item_69", 0), cfg.get("item_6a", 0)))

    call_log = []
    cde4_seq = list(cfg.get("cde4_seq", [(cfg.get("kind14", 2), cfg.get("id0", 100)), (0, 101)]))

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)

        if name == "engine_func_00299558":
            call_log.append((name, r0 - SELF_BASE, r1))
        elif name == "camp_func_002983dc":
            call_log.append((name, r1, r2))
        elif name == "script_vm_func_002b8b78":
            call_log.append((name, r0))
        elif name == "camp_func_0028cde4":
            k14, id0 = cde4_seq.pop(0) if cde4_seq else (0, 0)
            uc_inst.mem_write(r1, struct.pack("<h", k14))
            uc_inst.mem_write(r2, struct.pack("<h", id0))
            call_log.append((name, k14, id0))
        elif name == "battle_func_002ae3f0":
            if r0 == 101:
                ret = SUB_SKILL_BASE
            elif r0 == cfg.get("item_62", 0) and r0 != 0:
                ret = OVR_SKILL_BASE
            else:
                ret = SKILL_BASE
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0))
        elif name == "battle_func_002623ec":
            p_s = r1 - 0x100000000 if r1 >= 0x80000000 else r1
            uc_inst.mem_write(r3, struct.pack("<i", 1000 + p_s * 10 + r2))
            call_log.append((name, r0, p_s, r2, r3 - SELF_BASE))
        elif name == "camp_func_002a8a08":
            uc_inst.reg_write(UC_ARM_REG_R0, PT_BASE)
        elif name == "camp_func_0028d090":
            call_log.append((name, r0 - SELF_BASE))
        elif name == "battle_func_0033ff9c":
            ret = 1 if r0 in cfg.get("fail_33ff9c", ()) else 0
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0, r1, ret))
        elif name == "ui_func_0025067c":
            ret = 1 if r0 in cfg.get("fail_25067c", ()) else 0
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0, r1, ret))
        elif name == "script_vm_func_00295fac":
            ret = cfg.get("ret_95fac", 1)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0, ret))
        elif name == "camp_func_002b4854":
            uc_inst.reg_write(UC_ARM_REG_R0, ITEM_BASE)
            call_log.append((name, r0))
        elif name == "camp_func_0028cd9c":
            p_s = r0 - 0x100000000 if r0 >= 0x80000000 else r0
            uc_inst.mem_write(r2, struct.pack("<i", 200 + p_s))
            uc_inst.mem_write(r3, struct.pack("<i", 300 + r1))
            call_log.append((name, p_s, r1, r2 - SELF_BASE, r3 - SELF_BASE))
        elif name == "engine_func_0029eba8":
            ret = cfg.get("ret_eba8", 0)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0 - SELF_BASE, ret))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_BASE)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=200000)

    s_3048 = struct.unpack("<I", uc.mem_read(SELF_BASE + 0x3048, 4))[0]
    s_3064 = struct.unpack("<i", uc.mem_read(SELF_BASE + 0x3064, 4))[0]
    flags_45c = bytes(uc.mem_read(SELF_BASE + 0x345C, 4))
    arr460 = struct.unpack("<4i", uc.mem_read(SELF_BASE + 0x3460, 16))
    arr470 = struct.unpack("<4i", uc.mem_read(SELF_BASE + 0x3470, 16)) if cfg.get("kind14") == 8 else ()
    return s_3048, s_3064, flags_45c, arr460, arr470, call_log


CASES = [
    {"name": "kind1_noop", "kind14": 1},
    {"name": "kind2_sktype3_sub600", "kind14": 2, "slot": 2, "skill": {"sk_28": 3 << 5}, "sub_skill": {"sk_38": 0x200}},
    {"name": "kind3_sktype4", "kind14": 3, "slot": 1, "skill": {"sk_28": 4 << 5, "sk_38": 0x200}},
    {
        "name": "kind2_sktype2_pick_second",
        "kind14": 2,
        "skill": {"sk_23": 3, "sk_28": 2 << 5, "sk_36": 0x0800, "sk_38": 0x0},
        "fail_33ff9c": (-1, 0),
        "party_slots": [10, 11, -1],
    },
    {"name": "kind8_ovr_skill", "kind14": 8, "item_62": 200, "ovr_skill": {"sk_28": 4 << 5}, "fail_25067c": (1,)},
    {"name": "kind8_ovr_sktype2_early_ret", "kind14": 8, "item_62": 200, "ovr_skill": {"sk_23": 3, "sk_28": 2 << 5, "sk_36": 0x0800}},
    {"name": "kind8_item_all_bit80", "kind14": 8, "item_6a": 0x80, "party_slots": [5, -1, 7]},
    {"name": "kind8_item_idx0", "kind14": 8, "item_6a": 0x0, "ret_eba8": 0, "item_64": 1},
    {"name": "kind8_item_idx2_neg_slot", "kind14": 8, "item_6a": 0x0, "ret_eba8": 2, "party_slots": [5, -1, 7], "item_68": 1},
    {"name": "kind8_item_skip_95fac_type1", "kind14": 8, "item_6a": 0x1, "ret_eba8": 0, "item_69": 1},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_00218384.o"
    obj_path.parent.mkdir(parents=True, exist_ok=True)
    res = compile_tu_armv6k(cpp_path, obj_path)
    if res.returncode != 0:
        raise RuntimeError(f"Compile failed:\n{res.stderr}\n{res.stdout}")

    cand_bytes, cand_entry = patch_cand_elf(obj_path.read_bytes())

    for cfg in CASES:
        ro = run_case(orig_bytes, FUNC_ADDR, True, cfg)
        rc = run_case(cand_bytes, cand_entry, False, cfg)
        if ro != rc:
            print(f"MISMATCH in {cfg['name']}:\n  orig={ro}\n  cand={rc}")
            sys.exit(1)
    print(f"PASS: {len(CASES)}/{len(CASES)} differential cases matched.")

    mutations = [
        ("neg1_kind8_arr470", "if (static_cast<u16>(kind14) != 8u)", "if (static_cast<u16>(kind14) != 9u)"),
        ("neg2_sktype4_val", "*reinterpret_cast<u32*>(self + 0x3048u) = 0x24u;", "*reinterpret_cast<u32*>(self + 0x3048u) = 0x25u;"),
        ("neg3_sub600_mask", "(*reinterpret_cast<const u32*>(sub_skill + 0x38u) & 0x600u)", "(*reinterpret_cast<const u32*>(sub_skill + 0x38u) & 0x400u)"),
        ("neg4_sk_36_shift", "(*reinterpret_cast<const u16*>(skill + 0x36u) << 20) != 0u", "(*reinterpret_cast<const u16*>(skill + 0x36u) << 21) != 0u"),
        ("neg5_it7_mask7f", "(it7[0x6Au] & 0x7Fu) != 1u", "(it7[0x6Au] & 0x7Fu) != 2u"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_00218384_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_00218384_{mname}.o"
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
