"""Differential + negative-control test for camp_func_001f3870 (0x001f3870)."""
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

FUNC_ADDR = 0x001F3870
FUNC_SIZE = 1956
SENTINEL = 0x00500000
VFP_INIT_ADDR = 0x00501000
STACK_TOP = 0x0060F000

G_PTR_ADDR = 0x0043DA90
G_BASE = 0x00520000
LAYOUT_BASE = 0x00540000
NAME_STR_ADDR = 0x00550000
PT_ADDR = 0x00580000

CALLEES = {
    0x002BF558: "func_002bf558",
    0x002BF460: "ui_func_002bf460",
    0x0026ACE0: "camp_func_0026ace0",
    0x0029F260: "camp_func_0029f260",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002890D0: "camp_func_002890d0",
    0x002BCFF0: "engine_func_002bcff0",
    0x00298AE4: "camp_func_00298ae4",
    0x0028D498: "camp_func_0028d498",
    0x002A8A08: "camp_func_002a8a08",
    0x002BE77C: "ui_func_002be77c",
    0x002BE7FC: "ui_func_002be7fc",
    0x002BE16C: "engine_func_002be16c",
    0x002B6F74: "camp_func_002b6f74",
    0x0028FB14: "ui_func_0028fb14",
    0x0029F248: "camp_func_0029f248",
    0x0028F938: "ui_func_0028f938",
}
THUMB_CALLEES = {0x002BE7FC}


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
    func_val, _func_size, _ = syms["camp_func_001f3870"]
    patch_ranges = [(v, v + sz) for n, (v, sz, sh) in syms.items() if sh == text_idx and "001f3870" in n]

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


def read_cstr(uc, addr):
    raw = uc.mem_read(addr, 64)
    end = raw.find(b"\x00")
    return bytes(raw[:end] if end >= 0 else raw)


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

    uc.mem_write(G_PTR_ADDR, struct.pack("<I", G_BASE))
    uc.mem_write(NAME_STR_ADDR, b"DEMON\x00")
    uc.mem_write(PT_ADDR, struct.pack("<i", cfg.get("pt_lv", 30)))

    for i in range(16):
        item_id = cfg.get("items", [0] * 16)[i] if i < len(cfg.get("items", [])) else 0
        uc.mem_write(G_BASE + 0x1DB4 + i * 2, struct.pack("<H", item_id))
        uc.mem_write(G_BASE + 0xE0C + i * 2, struct.pack("<h", 50 + i))

    call_log = []

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)

        if name == "func_002bf558":
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<II", uc_inst.mem_read(sp, 8))
            call_log.append((name, r0, r1, r2, r3, s0, s1))
        elif name == "ui_func_002bf460":
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<II", uc_inst.mem_read(sp, 8))
            call_log.append((name, r0, r1, r2, r3, s0, s1))
        elif name == "camp_func_0026ace0":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("cap", 8))
        elif name == "camp_func_0029f260":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("base_idx", 0))
        elif name == "camp_func_0029f248":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("cur", 0))
        elif name == "camp_func_002bf6d0":
            laddr = LAYOUT_BASE + (r1 & 0xFFF) * 16
            lx = (r1 & 0x1F) + 2
            ly = (r1 & 0xF) + 3
            uc_inst.mem_write(laddr + 8, struct.pack("<hh", lx, ly))
            uc_inst.reg_write(UC_ARM_REG_R0, laddr)
        elif name == "camp_func_002890d0":
            ret = 0 if r0 in cfg.get("null_objs", ()) else (0x1200 + r0)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "engine_func_002bcff0":
            ret = 0 if (r0 & 0xFF) in cfg.get("null_names", ()) else NAME_STR_ADDR
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "camp_func_00298ae4":
            ret = 0 if (r0 & 0xFF) in cfg.get("bad_ae4", ()) else 1
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
        elif name == "camp_func_0028d498":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("lv", 20))
        elif name == "camp_func_002a8a08":
            uc_inst.reg_write(UC_ARM_REG_R0, PT_ADDR)
        elif name == "ui_func_002be77c":
            s_vals = tuple(
                round(struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(reg)))[0], 4)
                for reg in (UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2, UC_ARM_REG_S3, UC_ARM_REG_S4)
            )
            call_log.append((name, r0, r1, read_cstr(uc_inst, r2), s_vals))
        elif name == "ui_func_002be7fc":
            fmt = read_cstr(uc_inst, r1)
            if fmt == b"%d":
                out = f"{r2}".encode("ascii") + b"\x00"
            else:
                out = fmt + b"\x00"
            uc_inst.mem_write(r0, out)
        elif name == "engine_func_002be16c":
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1, s2 = struct.unpack("<III", uc_inst.mem_read(sp, 12))
            call_log.append((name, r0, r1, r2, r3, s0, s1, read_cstr(uc_inst, s2)))
        elif name == "camp_func_002b6f74":
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            s0, s1 = struct.unpack("<II", uc_inst.mem_read(sp, 8))
            r0_s16 = struct.unpack("<h", struct.pack("<H", r0 & 0xFFFF))[0]
            call_log.append((name, r0_s16, r1, r2, r3, s0, s1))
        elif name == "ui_func_0028fb14":
            call_log.append((name, r0 - G_BASE, r1, r2, r3))
        elif name == "ui_func_0028f938":
            call_log.append((name, r0, r1, r2))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, cfg.get("x", 10))
    uc.reg_write(UC_ARM_REG_R1, cfg.get("y", 20))
    uc.reg_write(UC_ARM_REG_R2, cfg.get("a1", 1))
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=300000)

    return call_log


CASES = [
    {"name": "no_a1_cap3_mixed", "a1": 0, "cap": 3, "items": [0, 10, 20], "null_objs": (20,)},
    {"name": "with_a1_cur_valid_ok", "a1": 1, "cap": 4, "cur": 1, "items": [0, 11, 12, 13], "lv": 20, "pt_lv": 30},
    {"name": "with_a1_cur_grey_lv", "a1": 1, "cap": 4, "cur": 1, "items": [0, 11, 12, 13], "lv": 40, "pt_lv": 30},
    {"name": "with_a1_cur_bad_ae4", "a1": 1, "cap": 4, "cur": 1, "items": [0, 11, 12, 13], "bad_ae4": (11,)},
    {"name": "with_a1_cur_null_obj", "a1": 1, "cap": 4, "cur": 0, "items": [0, 11, 12, 13]},
    {"name": "with_a1_null_name", "a1": 1, "cap": 2, "cur": 0, "items": [11, 12], "null_names": (11,)},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_001f3870.o"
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
            for idx, (a, b) in enumerate(zip(ro, rc)):
                if a != b:
                    print(f"  call[{idx}] orig={a}\n           cand={b}")
                    break
            if len(ro) != len(rc):
                print(f"  len orig={len(ro)} cand={len(rc)}")
            sys.exit(1)
    print(f"PASS: {len(CASES)}/{len(CASES)} differential cases matched.")

    mutations = [
        ("neg1_cap8_spr", "0x5A8u + static_cast<u32>(k)", "0x5A9u + static_cast<u32>(k)"),
        (
            "neg2_ae4_loop",
            "camp_func_0028d498(obj) <= *reinterpret_cast<const s32*>(camp_func_002a8a08()))\n                            ? 0xFFu",
            "camp_func_0028d498(obj) <= *reinterpret_cast<const s32*>(camp_func_002a8a08()))\n                            ? 0xFEu",
        ),
        ("neg3_cur_layout", "0x42Eu + static_cast<u32>(cur)", "0x42Fu + static_cast<u32>(cur)"),
        (
            "neg4_cur_color",
            "camp_func_0028d498(obj2) <= *reinterpret_cast<const s32*>(camp_func_002a8a08()))\n                             ? 0xFFFFFFFFu",
            "camp_func_0028d498(obj2) <= *reinterpret_cast<const s32*>(camp_func_002a8a08()))\n                             ? 0xFFFFFFFEu",
        ),
        ("neg5_cur_obj2", "static_cast<s16>(static_cast<u16>(reinterpret_cast<uintptr_t>(obj2))),", "static_cast<s16>(static_cast<u16>(reinterpret_cast<uintptr_t>(obj2)) + 1),"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_001f3870_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_001f3870_{mname}.o"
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
