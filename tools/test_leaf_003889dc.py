"""Differential + negative-control test for engine_func_003889dc (0x003889dc)."""
import ctypes
import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_LR,
    UC_ARM_REG_PC,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
from build_check import compile_tu_armv6k  # noqa: E402

FUNC_ADDR = 0x003889DC
FUNC_SIZE = 1768
SENTINEL = 0x00500000

G_PTR_ADDR = 0x00432FC8
G_BASE = 0x00520000
STACK_INFO_BASE = 0x00530000
MGR_BASE = 0x00540000
ITEMS_BASE = 0x00550000
OUT_RES_BASE = 0x00560000
STACK_TOP = 0x0060F000

CALLEES = {
    0x002BB09C: "engine_func_002bb09c",
    0x002BAD80: "engine_func_002bad80",
    0x002AD46C: "engine_func_002ad46c",
    0x0027ED6C: "nn_sdk_func_0027ed6c",
    0x002B4D6C: "func_002b4d6c",
    0x00387D64: "engine_func_00387d64",
    0x002A17C0: "engine_func_002a17c0",
    0x002A1578: "engine_func_002a1578",
    0x0038914C: "engine_func_0038914c",
    0x002B4A50: "engine_func_002b4a50",
    0x002BCE50: "nn_sdk_func_002bce50",
    0x002C5468: "engine_func_002c5468",
    0x00234A3C: "engine_func_00234a3c",
    0x002A308C: "engine_func_002a308c",
    0x0038BA08: "engine_func_0038ba08",
    0x00234A1C: "func_00234a1c",
    0x0038B978: "engine_func_0038b978",
    0x0038BA94: "script_vm_func_0038ba94",
    0x0038BC58: "script_vm_func_0038bc58",
    0x00386184: "Engine_TextureStreamer",
    0x0015DC64: "engine_func_0015dc64",
    0x002BACA8: "engine_func_002baca8",
    0x0038B708: "engine_func_0038b708",
    0x002C583C: "engine_func_002c583c",
}
THUMB_CALLEES = {0x002B4D6C}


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
    func_val, func_size, _ = syms["engine_func_003889dc"]

    rodata_blobs = {}
    for sname in (".rodata",):
        for s in sections:
            if s[0] == sname and s[3] > 0:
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
                if r_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                    pc = base_addr + r_offset + 8
                    addend = ((insn & 0x00FFFFFF) << 2)
                    if addend & 0x02000000:
                        addend -= 0x04000000
                    imm24 = ((target + addend - pc) >> 2) & 0x00FFFFFF
                    struct.pack_into("<I", text_bytes, r_offset, (insn & 0xFF000000) | imm24)
                elif r_type in (43, 44):  # R_ARM_MOVW_ABS_NC / R_ARM_MOVT_ABS
                    addend16 = ((insn >> 4) & 0xF000) | (insn & 0x0FFF)
                    if addend16 & 0x8000:
                        addend16 -= 0x10000
                    val = (target + addend16) & 0xFFFF if r_type == 43 else ((target + addend16) >> 16) & 0xFFFF
                    new_insn = (insn & 0xFFF0F000) | ((val & 0xF000) << 4) | (val & 0x0FFF)
                    struct.pack_into("<I", text_bytes, r_offset, new_insn)
                elif r_type == 2:  # R_ARM_ABS32
                    addend = struct.unpack_from("<i", text_bytes, r_offset)[0]
                    struct.pack_into("<I", text_bytes, r_offset, (target + addend) & 0xFFFFFFFF)
                else:
                    raise RuntimeError(f"Unsupported reloc type {r_type} for {sname}")

    return bytes(text_bytes), base_addr + func_val


def run_case(code_blob, entry_addr, is_orig, case_cfg):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    for base, size in (
        (0x00100000, 0x00400000),
        (SENTINEL & ~0xFFF, 0x10000),
        (G_BASE, 0x10000),
        (STACK_INFO_BASE, 0x10000),
        (MGR_BASE, 0x10000),
        (ITEMS_BASE, 0x10000),
        (OUT_RES_BASE, 0x10000),
        (0x00600000, 0x20000),
        (0x00700000, 0x100000),
    ):
        uc.mem_map(base, size)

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
    uc.mem_write(G_BASE + 0x94, struct.pack("<I", STACK_INFO_BASE))
    uc.mem_write(STACK_INFO_BASE + 8, struct.pack("<II", 0x00800000, 0x2000))
    uc.mem_write(G_BASE + 0x754, struct.pack("<I", case_cfg.get("g_flags", 0)))

    uc.mem_write(MGR_BASE + 0x310, struct.pack("<I", case_cfg.get("n_items", 0)))
    uc.mem_write(MGR_BASE + 0x314, struct.pack("<I", case_cfg.get("mgr_314", 7)))
    uc.mem_write(MGR_BASE + 0x318, struct.pack("<I", ITEMS_BASE if case_cfg.get("has_items", False) else 0))
    uc.mem_write(MGR_BASE + 0x344, struct.pack("<I", case_cfg.get("state", 0)))
    uc.mem_write(MGR_BASE + 0x350, struct.pack("<I", case_cfg.get("retries", 0)))
    uc.mem_write(MGR_BASE + 0x354, struct.pack("<I", case_cfg.get("idx", 0)))
    uc.mem_write(MGR_BASE + 0x358, struct.pack("<I", case_cfg.get("sub", 0)))
    uc.mem_write(MGR_BASE + 0x448, struct.pack("<I", case_cfg.get("limit", 0)))
    uc.mem_write(MGR_BASE + 0x44C, struct.pack("<I", case_cfg.get("cur", 0)))

    if "mgr_31c" in case_cfg:
        uc.mem_write(MGR_BASE + 0x31C, case_cfg["mgr_31c"])

    for i, item_cfg in enumerate(case_cfg.get("items", [])):
        base = ITEMS_BASE + i * 80
        uc.mem_write(base, struct.pack("<II", item_cfg.get("ready", 1), item_cfg.get("done", 1)))
        uc.mem_write(base + 8, struct.pack("<I", item_cfg.get("active", 1)))

    call_log = []
    ad46c_seq = list(case_cfg.get("ad46c_seq", [0, 0]))
    a1578_seq = list(case_cfg.get("a1578_seq", []))

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)

        if name == "engine_func_002bb09c":
            uc_inst.mem_write(r0, struct.pack("<Q", 0x1122334455667788))
            call_log.append((name,))
        elif name == "engine_func_002bad80":
            uc_inst.mem_write(r0, struct.pack("<Q", 0xAAAABBBB00000000 | r1))
            call_log.append((name, r1))
        elif name == "engine_func_002ad46c":
            ret = ad46c_seq.pop(0) if ad46c_seq else 0
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0 - G_BASE, ret))
        elif name == "nn_sdk_func_0027ed6c":
            ret = case_cfg.get("ed6c_ret", 1)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, ret))
        elif name == "func_002b4d6c":
            call_log.append((name, r0, r1))
        elif name == "engine_func_00387d64":
            buf = case_cfg.get("buf_7d64", b"\x00" * 20)
            uc_inst.mem_write(r0, buf)
            call_log.append((name, r1 - MGR_BASE))
        elif name == "engine_func_0038914c":
            buf = case_cfg.get("buf_914c", b"\x00" * 20)
            uc_inst.mem_write(r0, buf)
            call_log.append((name, r1 - MGR_BASE))
        elif name == "engine_func_002a17c0":
            head = uc_inst.mem_read(r0, 1)[0]
            ret = 1 if head >= 2 else 0
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, head, ret))
        elif name == "engine_func_002a1578":
            val = a1578_seq.pop(0) if a1578_seq else struct.unpack("<I", uc_inst.mem_read(r0, 4))[0]
            uc_inst.reg_write(UC_ARM_REG_R0, val & 0xFFFFFFFF)
            call_log.append((name, val & 0xFFFFFFFF))
        elif name == "nn_sdk_func_002bce50":
            attr = struct.unpack("<IIII", uc_inst.mem_read(r1, 16))
            arg_ptr = struct.unpack("<I", uc_inst.mem_read(r3, 4))[0]
            sp = uc_inst.reg_read(UC_ARM_REG_SP)
            stack_args = struct.unpack("<IIII", uc_inst.mem_read(sp, 16))
            ret = case_cfg.get("thread_rc", 0)
            uc_inst.reg_write(UC_ARM_REG_R0, ret & 0xFFFFFFFF)
            call_log.append((name, r0 - G_BASE, attr, r2, arg_ptr, stack_args, ret))
        elif name == "engine_func_002c5468":
            call_log.append((name, r0, r1))
        elif name == "engine_func_00234a3c":
            ret = case_cfg.get("thread_done", 1)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0 - G_BASE, ret))
        elif name == "engine_func_002a308c":
            val = struct.unpack("<I", uc_inst.mem_read(r0, 4))[0]
            uc_inst.reg_write(UC_ARM_REG_R0, val)
            call_log.append((name, r0 - ITEMS_BASE, val))
        elif name == "func_00234a1c":
            val = struct.unpack("<I", uc_inst.mem_read(r0, 4))[0]
            uc_inst.reg_write(UC_ARM_REG_R0, val)
            call_log.append((name, r0 - ITEMS_BASE, val))
        elif name in ("engine_func_0038ba08", "engine_func_0038b978", "script_vm_func_0038ba94"):
            call_log.append((name, r0 - ITEMS_BASE))
        elif name == "script_vm_func_0038bc58":
            val = struct.unpack("<I", uc_inst.mem_read(r0 + 4, 4))[0]
            uc_inst.reg_write(UC_ARM_REG_R0, val)
            call_log.append((name, r0 - ITEMS_BASE, val))
        elif name in ("Engine_TextureStreamer", "engine_func_002b4a50"):
            call_log.append((name, r0 - MGR_BASE))
        elif name == "engine_func_002c583c":
            call_log.append((name, r0))
        elif name == "engine_func_0015dc64":
            sp_code = r2 | (r3 << 32)
            res_head = uc_inst.mem_read(r1, 1)[0]
            ret = case_cfg.get("dc64_ret", 0)
            uc_inst.reg_write(UC_ARM_REG_R0, ret)
            call_log.append((name, r0 - G_BASE, res_head, sp_code, ret))
        elif name == "engine_func_002baca8":
            res_head = uc_inst.mem_read(r1, 1)[0]
            call_log.append((name, r0 - G_BASE, res_head, r2, r3))
        elif name == "engine_func_0038b708":
            res_head = uc_inst.mem_read(r1, 1)[0]
            call_log.append((name, r0 - G_BASE, res_head, r2))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, OUT_RES_BASE)
    uc.reg_write(UC_ARM_REG_R1, MGR_BASE)
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=200000)

    out_res = bytes(uc.mem_read(OUT_RES_BASE, 20))
    mgr_state = struct.unpack("<IIII", uc.mem_read(MGR_BASE + 0x344, 16))
    mgr_310 = struct.unpack("<III", uc.mem_read(MGR_BASE + 0x310, 12))
    mgr_44c = struct.unpack("<I", uc.mem_read(MGR_BASE + 0x44C, 4))[0]
    g_flags = struct.unpack("<I", uc.mem_read(G_BASE + 0x754, 4))[0]
    return {
        "out_res": out_res,
        "mgr_state": mgr_state,
        "mgr_310": mgr_310,
        "mgr_44c": mgr_44c,
        "g_flags": g_flags,
        "calls": call_log,
    }


def make_res(head, code32, arg0=0x1111, arg1=0x2222):
    return struct.pack("<B3xQII", head, 0x5566000000000000 | (code32 & 0xFFFFFFFF), arg0, arg1)


CASES = [
    {"name": "abort_g98", "ad46c_seq": [1, 1], "g_flags": 0x10100, "has_items": True},
    {"name": "state0_ed6c_zero", "state": 0, "ed6c_ret": 0},
    {"name": "state0_7d64_cancel1", "state": 0, "has_items": True, "buf_7d64": make_res(2, 0xC8813894)},
    {"name": "state0_7d64_cancel2", "state": 0, "buf_7d64": make_res(2, 0xC8813887)},
    {"name": "state0_7d64_err_retry", "state": 0, "buf_7d64": make_res(3, 0x12345678)},
    {"name": "state0_914c_ok", "state": 0, "buf_7d64": make_res(0, 0), "buf_914c": make_res(0, 0)},
    {"name": "state0_914c_err_69", "state": 0, "buf_7d64": make_res(0, 0), "buf_914c": make_res(0x69, 0x1234, arg0=0x77)},
    {"name": "state1_wait", "state": 1, "limit": 5, "cur": 2},
    {"name": "state1_spawn_ok", "state": 1, "limit": 2, "cur": 2, "thread_rc": 0},
    {"name": "state1_spawn_err_log", "state": 1, "limit": 2, "cur": 2, "thread_rc": 0x80000001},
    {"name": "state1_spawn_err_skip", "state": 1, "limit": 2, "cur": 2, "thread_rc": 0x80600001},
    {"name": "state2_thread_busy", "state": 2, "thread_done": 0},
    {"name": "state2_mgr31c_err_6a", "state": 2, "thread_done": 1, "mgr_31c": make_res(0x6A, 0x1234, arg1=0x88)},
    {
        "name": "state2_items",
        "state": 2,
        "thread_done": 1,
        "n_items": 3,
        "has_items": True,
        "items": [{"active": 1}, {"active": 0}, {"active": 1}],
    },
    {
        "name": "state3_busy",
        "state": 3,
        "n_items": 2,
        "has_items": True,
        "items": [{"active": 1, "ready": 1}, {"active": 1, "ready": 0}],
    },
    {
        "name": "state3_ready",
        "state": 3,
        "n_items": 3,
        "has_items": True,
        "items": [{"active": 1, "ready": 1}, {"active": 0, "ready": 0}, {"active": 1, "ready": 1}],
    },
    {"name": "state4_empty", "state": 4, "n_items": 0},
    {
        "name": "state4_sub0_start",
        "state": 4,
        "n_items": 3,
        "idx": 0,
        "sub": 0,
        "has_items": True,
        "items": [{"active": 0, "ready": 1}, {"active": 1, "ready": 1}, {"active": 1, "ready": 1}],
    },
    {
        "name": "state4_sub1_done",
        "state": 4,
        "n_items": 2,
        "idx": 0,
        "sub": 1,
        "has_items": True,
        "items": [{"active": 1, "ready": 1, "done": 1}, {"active": 1, "ready": 1, "done": 0}],
    },
    {
        "name": "state4_sub1_finish_all",
        "state": 4,
        "n_items": 1,
        "idx": 0,
        "sub": 1,
        "has_items": True,
        "items": [{"active": 1, "ready": 1, "done": 1}],
    },
    {"name": "state5_streamer", "state": 5},
    {"name": "state6_noop", "state": 6},
    {"name": "finalize_flag10_skip", "state": 0, "g_flags": 0x10, "buf_7d64": make_res(2, 0x1234)},
    {"name": "finalize_c9413891", "state": 0, "buf_7d64": make_res(2, 0xC9413891)},
    {"name": "finalize_c8_flag100", "state": 0, "g_flags": 0x100, "buf_7d64": make_res(0xC8, 0x1234)},
    {"name": "finalize_dc64_handled", "state": 0, "dc64_ret": 1, "buf_7d64": make_res(2, 0x1234)},
    {"name": "finalize_shift_neg4", "state": 0, "g_flags": 0x100, "buf_7d64": make_res(2, 0xE0000000)},
    {"name": "finalize_shift_neg5", "state": 0, "g_flags": 0x0, "buf_7d64": make_res(2, 0xD8000000)},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_003889dc.o"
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
            for k in ro:
                if ro[k] != rc[k]:
                    print(f"  {k}: orig={ro[k]} cand={rc[k]}")
            sys.exit(1)
    print(f"PASS: {len(CASES)}/{len(CASES)} differential cases matched.")

    mutations = [
        ("neg1_cancel_code", "0xC8813894u", "0xC8813895u"),
        ("neg2_thread_prio", "stack_top, 0x11u, -2, 0u", "stack_top, 0x12u, -2, 0u"),
        ("neg3_thread_entry", "0x0038A258u, &arg", "0x0038A25Cu, &arg"),
        ("neg4_shift27_msg", "? 0x32u : 0x96u", "? 0x33u : 0x96u"),
        ("neg5_case4_sub1", "*reinterpret_cast<s32*>(mgr + 0x354) = idx + 1;", "*reinterpret_cast<s32*>(mgr + 0x354) = idx + 2;"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_003889dc_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_003889dc_{mname}.o"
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
