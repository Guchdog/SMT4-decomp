"""Differential + negative-control test for func_0015aa90 (0x0015aa90)."""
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

FUNC_ADDR = 0x0015AA90
FUNC_SIZE = 1812
SENTINEL = 0x00500000
VFP_INIT_ADDR = 0x00501000

CTX_BASE = 0x00520000
CTX_A4_BASE = 0x00521000
LNODE_BASE = 0x00530000
NODE_BASE = 0x00532000
REL_11C_BASE = 0x00534000
TAG_MID_BASE = 0x00535000
TAG_END_BASE = 0x00536000
REL_118_BASE = 0x00537000
CMD_BUF_BASE = 0x00550000
STACK_TOP = 0x0060F000

G_472100 = 0x00472100
G_472108 = 0x00472108
G_47210C = 0x0047210C
G_4720E0 = 0x004720E0
G_4720E4 = 0x004720E4
G_4720E8 = 0x004720E8
G_4652A0 = 0x004652A0

CALLEES = {
    0x002A20A8: "ui_func_002a20a8",
    0x002A198C: "func_002a198c",
    0x0015D6FC: "func_0015d6fc",
    0x002A2570: "func_002a2570",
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
    for name, sh_type, sh_offset, sh_size, _link, _entsize in sections:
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
    func_val, func_size, _ = syms["func_0015aa90"]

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

    # Globals
    uc.mem_write(G_472100, struct.pack("<I", cfg.get("g_472100", 0x100)))
    uc.mem_write(G_472108, struct.pack("<I", cfg.get("g_472108", 0x200)))
    uc.mem_write(G_47210C, struct.pack("<I", cfg.get("g_47210c", 0x400)))
    uc.mem_write(G_4720E0, struct.pack("<I", cfg.get("g_4720e0", 0x200)))
    uc.mem_write(G_4720E4, struct.pack("<I", cfg.get("g_4720e4", 0x700)))
    uc.mem_write(G_4720E8, struct.pack("<I", cfg.get("g_4720e8", 0x700)))
    uc.mem_write(G_4652A0, struct.pack("<I", CMD_BUF_BASE))

    # Context & light_node
    uc.mem_write(CTX_BASE + 0xA4, struct.pack("<I", CTX_A4_BASE))
    uc.mem_write(LNODE_BASE + 8, struct.pack("<I", NODE_BASE))
    pos = cfg.get("pos", (1.5, -2.25, 0.0))
    dir_v = cfg.get("dir", (0.5, -3.0, 4.0))
    uc.mem_write(LNODE_BASE + 0x98, struct.pack("<f", pos[0]))
    uc.mem_write(LNODE_BASE + 0xA8, struct.pack("<f", pos[1]))
    uc.mem_write(LNODE_BASE + 0xB8, struct.pack("<f", pos[2]))
    uc.mem_write(LNODE_BASE + 0x17C, struct.pack("<3f", *dir_v))

    # Node
    uc.mem_write(NODE_BASE + 0x18, struct.pack("<I", cfg.get("node_18", 0)))
    uc.mem_write(NODE_BASE + 0xB8, struct.pack("<I", cfg.get("kind", 0)))
    uc.mem_write(NODE_BASE + 0x128, struct.pack("<II", 0xAAAA1111, 0xBBBB2222))

    if cfg.get("has_118", False):
        uc.mem_write(NODE_BASE + 0x118, struct.pack("<i", REL_118_BASE - (NODE_BASE + 0x118)))
        uc.mem_write(REL_118_BASE, struct.pack("<I", 0x40000000))
        uc.mem_write(REL_118_BASE + 0xC, struct.pack("<i", TAG_END_BASE - (REL_118_BASE + 0xC)))
    else:
        uc.mem_write(NODE_BASE + 0x118, struct.pack("<i", 0))

    if cfg.get("has_11c", False):
        uc.mem_write(NODE_BASE + 0x11C, struct.pack("<i", REL_11C_BASE - (NODE_BASE + 0x11C)))
        uc.mem_write(REL_11C_BASE, struct.pack("<II", cfg.get("r11c_0", 3), cfg.get("r11c_4", 5)))
        uc.mem_write(REL_11C_BASE + 8, struct.pack("<i", TAG_MID_BASE - (REL_11C_BASE + 8)))
        uc.mem_write(TAG_MID_BASE, struct.pack("<I", 0x40000000))
        uc.mem_write(TAG_MID_BASE + 0xC, struct.pack("<i", TAG_END_BASE - (TAG_MID_BASE + 0xC)))
    else:
        uc.mem_write(NODE_BASE + 0x11C, struct.pack("<i", 0))

    uc.mem_write(TAG_END_BASE, struct.pack("<I", cfg.get("end_tag", 0x80000000)))
    uc.mem_write(TAG_END_BASE + 8, struct.pack("<B", cfg.get("tag_byte8", 0)))

    call_log = []
    a198c_seq = list(cfg.get("a198c_seq", []))

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        if name == "ui_func_002a20a8":
            call_log.append((name, r0, r1))
        elif name == "func_002a198c":
            in_v = struct.unpack("<4f", uc_inst.mem_read(r3 := uc_inst.reg_read(UC_ARM_REG_R3), 16))
            if a198c_seq:
                out_v = a198c_seq.pop(0)
            else:
                out_v = in_v
            uc_inst.mem_write(r1, struct.pack("<4f", *out_v))
            call_log.append((name, r2 == CTX_A4_BASE + 0x148, in_v))
        elif name == "func_0015d6fc":
            vec = struct.unpack("<4f", uc_inst.mem_read(r1, 16))
            call_log.append((name, r0, vec))
        elif name == "func_002a2570":
            pkt = struct.unpack("<5I", uc_inst.mem_read(r1, 20))
            call_log.append((name, r0, pkt))
            uc_inst.reg_write(UC_ARM_REG_R0, r0 + 20)

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, CTX_BASE)
    uc.reg_write(UC_ARM_REG_R1, cfg.get("light_idx", 2))
    uc.reg_write(UC_ARM_REG_R2, LNODE_BASE)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=200000)

    cmd_ptr = struct.unpack("<I", uc.mem_read(G_4652A0, 4))[0]
    cmd_written = bytes(uc.mem_read(CMD_BUF_BASE, cmd_ptr - CMD_BUF_BASE)) if cmd_ptr > CMD_BUF_BASE else b""
    globals_state = tuple(
        struct.unpack("<I", uc.mem_read(a, 4))[0]
        for a in (G_472100, G_472108, G_47210C, G_4720E0, G_4720E4, G_4720E8, G_4652A0)
    )
    return globals_state, cmd_written, call_log


CASES = [
    {"name": "kind0_v3_zero", "kind": 0, "light_idx": 3},
    {"name": "kind0_v3_nonzero", "kind": 0, "light_idx": 3, "a198c_seq": [(1.0, 2.0, 3.0, 0.5)]},
    {"name": "kind1_flag0", "kind": 1, "light_idx": 2, "node_18": 0},
    {"name": "kind1_no_118", "kind": 1, "light_idx": 2, "node_18": 4, "has_118": False},
    {"name": "kind1_with_118_v3_zero", "kind": 1, "light_idx": 2, "node_18": 4, "has_118": True, "a198c_seq": [(1.0, 2.0, 3.0, 0.0)]},
    {"name": "kind1_with_118_v3_one", "kind": 1, "light_idx": 2, "node_18": 4, "has_118": True, "end_tag": 0x80000000},
    {"name": "kind2_no_11c_no_118", "kind": 2, "light_idx": 1, "pos": (0.0, -1.5, 1e-8), "dir": (0.5, 3.0, -4.0)},
    {"name": "kind2_11c_tag0_118", "kind": 2, "light_idx": 1, "has_11c": True, "has_118": True, "tag_byte8": 0, "r11c_0": 6, "r11c_4": 2},
    {"name": "kind2_11c_tag1_flag4", "kind": 2, "light_idx": 4, "has_11c": True, "node_18": 4, "tag_byte8": 1, "end_tag": 0x80000000, "pos": (1e10, -1e-10, 65504.0), "a198c_seq": [(0.0, 0.0, 0.0, 0.0), (1e10, -1e-10, 65504.0, 0.0)]},
    {"name": "kind3_noop", "kind": 3, "light_idx": 0},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_0015aa90.o"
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
        ("neg1_kind2_cmd7", "(light_idx + 7u) & 0xFFu", "(light_idx + 8u) & 0xFFu"),
        ("neg2_f16_overflow", "return 0x7C00u;", "return 0x7E00u;"),
        ("neg3_dir13_clamp", "conv.f = 8191.0f;", "conv.f = 8190.0f;"),
        ("neg4_tag_40000000", "if (tag != 0x40000000u)", "if (tag != 0x20000000u)"),
        ("neg5_r8_reg", "0x803F0144u + (light_idx << 4)", "0x803F0148u + (light_idx << 4)"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_0015aa90_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_0015aa90_{mname}.o"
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
