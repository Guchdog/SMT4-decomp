"""Differential + negative-control test for ui_func_0037cc10 (0x0037cc10)."""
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

FUNC_ADDR = 0x0037CC10
FUNC_SIZE = 1980
SENTINEL = 0x00500000
STACK_TOP = 0x0060F000

SELF_ADDR = 0x00520000
OUT_INFO_ADDR = 0x00522000
DST_BUFS_PTR_ADDR = 0x00523000
DST_BUF0 = 0x00524000
DST_BUF1 = 0x00525000
DST_BUF2 = 0x00526000
FMT_INFO_ADDR = 0x00527000
STREAM_ADDR = 0x00528000
STREAM_VTBL_ADDR = 0x00528100
STATE10_ADDR = 0x00529000

FN_READ = 0x00530000
FN_SEEK = 0x00530010
FN_TELL = 0x00530020
FN_NEXT_SEG = 0x00530030

CALLEES = {
    0x002C6C10: "ui_func_002c6c10",
    0x0037BDF4: "func_0037bdf4",
    0x0037BFC4: "func_0037bfc4",
    0x002C5FF4: "engine_func_002c5ff4",
    0x002A4DB0: "engine_func_002a4db0",
    0x0037C36C: "func_0037c36c",
    FN_READ: "stream_read",
    FN_SEEK: "stream_seek",
    FN_TELL: "stream_tell",
    FN_NEXT_SEG: "next_seg_cb",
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
    func_val, _func_size, _ = syms["ui_func_0037cc10"]
    patch_ranges = [(v, v + sz) for n, (v, sz, sh) in syms.items() if sh == text_idx and "0037cc10" in n]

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

    uc.mem_write(STREAM_ADDR, struct.pack("<I", STREAM_VTBL_ADDR))
    uc.mem_write(STREAM_VTBL_ADDR + 0x24, struct.pack("<I", FN_READ))
    uc.mem_write(STREAM_VTBL_ADDR + 0x40, struct.pack("<I", FN_SEEK))
    uc.mem_write(STREAM_VTBL_ADDR + 0x54, struct.pack("<I", FN_TELL))

    uc.mem_write(STATE10_ADDR + 0x52, struct.pack("<B", cfg.get("flag52", 0)))

    uc.mem_write(FMT_INFO_ADDR + 0x08, struct.pack("<B", cfg.get("loop_flag", 0)))
    uc.mem_write(FMT_INFO_ADDR + 0x0C, struct.pack("<I", cfg.get("loop_start", 28)))
    uc.mem_write(FMT_INFO_ADDR + 0x10, struct.pack("<I", cfg.get("total_samples", 140)))
    uc.mem_write(FMT_INFO_ADDR + 0x14, struct.pack("<I", cfg.get("frame_samples", 56)))
    uc.mem_write(FMT_INFO_ADDR + 0x18, struct.pack("<I", cfg.get("frame_bytes", 32)))
    uc.mem_write(FMT_INFO_ADDR + 0x1C, struct.pack("<I", cfg.get("tail_bytes", 16)))
    uc.mem_write(FMT_INFO_ADDR + 0x20, struct.pack("<I", cfg.get("tail_samples", 28)))

    uc.mem_write(SELF_ADDR + 0x10, struct.pack("<I", STATE10_ADDR))
    uc.mem_write(SELF_ADDR + 0x14, struct.pack("<I", STREAM_ADDR))
    uc.mem_write(SELF_ADDR + 0x18, struct.pack("<I", FMT_INFO_ADDR))
    uc.mem_write(SELF_ADDR + 0x20, struct.pack("<I", cfg.get("channels", 2)))
    uc.mem_write(SELF_ADDR + 0x34, struct.pack("<I", cfg.get("cur_frame", 0)))
    uc.mem_write(SELF_ADDR + 0x38, struct.pack("<I", cfg.get("next_frame", 5)))
    uc.mem_write(SELF_ADDR + 0x40, struct.pack("<I", 0x100))
    uc.mem_write(SELF_ADDR + 0x4D, b"\x00")
    uc.mem_write(SELF_ADDR + 0x50, struct.pack("<I", 0x77))
    uc.mem_write(SELF_ADDR + 0x54, struct.pack("<I", cfg.get("cur_sample", 0)))
    uc.mem_write(SELF_ADDR + 0x58, struct.pack("<I", 0))
    uc.mem_write(SELF_ADDR + 0x5C, struct.pack("<I", cfg.get("end_sample", 140)))
    uc.mem_write(SELF_ADDR + 0xA90, struct.pack("<B", cfg.get("mode", 3)))
    uc.mem_write(SELF_ADDR + 0xC24, struct.pack("<I", FN_NEXT_SEG if cfg.get("has_next_cb", False) else 0))
    uc.mem_write(SELF_ADDR + 0xC28, struct.pack("<I", 0xABCD))

    uc.mem_write(DST_BUFS_PTR_ADDR, struct.pack("<III", DST_BUF0, DST_BUF1, DST_BUF2))
    uc.mem_write(OUT_INFO_ADDR, b"\x00" * 0x50)
    uc.mem_write(0x004EB380, b"\x00" * 0x100)

    call_log = []

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)

        if name == "ui_func_002c6c10":
            q = r0 // r1
            rem = r0 % r1
            uc_inst.reg_write(UC_ARM_REG_R0, q)
            uc_inst.reg_write(UC_ARM_REG_R1, rem)
        elif name == "func_0037bdf4":
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            ch = struct.unpack("<I", uc_inst.mem_read(sp, 4))[0]
            call_log.append((name, r3, ch))
            if cfg.get("r_bdf4", 1) != 0:
                for k in range(ch):
                    uc_inst.mem_write(r1 + k * 2, struct.pack("<H", 0x10 + k))
                    uc_inst.mem_write(r2 + k * 2, struct.pack("<H", 0x20 + k))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_bdf4", 1))
        elif name == "func_0037bfc4":
            call_log.append((name, r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, (r0 // 14) * 8 if r1 == 3 else 0)
        elif name == "engine_func_002c5ff4":
            call_log.append((name, r0, r2))
        elif name == "engine_func_002a4db0":
            call_log.append((name, r0, r1))
        elif name == "func_0037c36c":
            call_log.append((name, r0 - SELF_ADDR, r1 - SELF_ADDR, r2, r3))
        elif name == "stream_read":
            call_log.append((name, r2))
            if cfg.get("short_read", False):
                uc_inst.reg_write(UC_ARM_REG_R0, 0)
            else:
                for b in range(r2):
                    uc_inst.mem_write(r1 + b, bytes([(b + 1) & 0xFF]))
                uc_inst.reg_write(UC_ARM_REG_R0, r2)
        elif name == "stream_seek":
            call_log.append((name, r1, r2))
        elif name == "stream_tell":
            call_log.append((name,))
            uc_inst.reg_write(UC_ARM_REG_R0, 0x333)
        elif name == "next_seg_cb":
            call_log.append((name, r1))
            uc_inst.mem_write(r0, struct.pack("<I", 0x88))
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_next_cb", 1))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_R1, OUT_INFO_ADDR)
    uc.reg_write(UC_ARM_REG_R2, DST_BUFS_PTR_ADDR)
    uc.reg_write(UC_ARM_REG_R3, 0x1234)
    sp_addr = STACK_TOP - 4
    uc.mem_write(sp_addr, struct.pack("<I", cfg.get("arg4", 0)))
    uc.reg_write(UC_ARM_REG_SP, sp_addr)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=300000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_ptrs = struct.unpack("<4I", uc.mem_read(OUT_INFO_ADDR + 0x24, 16))
    out_state = (
        ret,
        struct.unpack("<III", uc.mem_read(OUT_INFO_ADDR + 0x18, 12)),
        struct.unpack("<II", uc.mem_read(OUT_INFO_ADDR + 0x44, 8)),
        uc.mem_read(OUT_INFO_ADDR + 0x4C, 1)[0],
        out_ptrs[: cfg.get("channels", 2)],
    )
    return call_log, out_state


CASES = [
    {"name": "mode3_arg4_0_ch2", "mode": 3, "arg4": 0, "channels": 2},
    {"name": "mode3_arg4_17_ch3", "mode": 3, "arg4": 17, "channels": 3},
    {"name": "mode3_loop_wrap", "mode": 3, "arg4": 140, "loop_flag": 1, "loop_start": 28, "channels": 1},
    {"name": "mode3_loop_start_exact", "mode": 3, "arg4": 0, "cur_sample": 28, "loop_flag": 1, "loop_start": 28, "channels": 2},
    {"name": "mode3_next_cb_ok", "mode": 3, "arg4": 140, "has_next_cb": True, "r_next_cb": 1, "channels": 1},
    {"name": "mode3_next_cb_eof", "mode": 3, "arg4": 140, "has_next_cb": True, "r_next_cb": 0, "channels": 1},
    {"name": "mode3_bdf4_fail", "mode": 3, "arg4": 14, "r_bdf4": 0, "channels": 1},
    {"name": "mode3_flag52_fail", "mode": 3, "arg4": 0, "flag52": 1, "channels": 1},
    {"name": "mode3_short_read_fail", "mode": 3, "arg4": 0, "short_read": True, "channels": 1},
    {"name": "mode1_pcm_ch2_tail", "mode": 1, "arg4": 112, "cur_sample": 0, "end_sample": 140, "cur_frame": 2, "next_frame": 2, "channels": 2},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_0037cc10.o"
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
        ("neg1_arg4_div14", "arg4 = (arg4 / 14u) * 14u;", "arg4 = (arg4 / 16u) * 16u;"),
        ("neg2_ch_batch2", "u32 r8_cnt = (r4 + 2u <= channels) ? 2u : (channels - r4);", "u32 r8_cnt = 1u;"),
        ("neg3_out_ab2", "out_ptrs[i] = self + 0xAB2u + i * 44u;", "out_ptrs[i] = self + 0xAB4u + i * 44u;"),
        ("neg4_out_ab8", "out_ptrs[i] = self + 0xAB8u + i * 44u;", "out_ptrs[i] = self + 0xABAu + i * 44u;"),
        ("neg5_out_bf2", "out_ptrs[i] = self + 0xBF2u + i * 6u;", "out_ptrs[i] = self + 0xBF4u + i * 6u;"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_0037cc10_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_0037cc10_{mname}.o"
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
