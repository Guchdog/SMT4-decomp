"""Differential + negative-control test for battle_func_003d236c (0x003d236c)."""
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

FUNC_ADDR = 0x003D236C
FUNC_SIZE = 1936
SENTINEL = 0x00500000
STACK_TOP = 0x0060F000

MGR_ADDR = 0x00520000
BASE_ADDR = 0x00521000
TBL_ADDR = 0x00530000
TBL_DATA_ADDR = 0x00532000
SLOT_ID = 2
ENTRY_ADDR = TBL_DATA_ADDR + SLOT_ID * 0x3C7 * 4 + 4
E28_ADDR = 0x00540000
E24_ADDR = 0x00541000
E20_ADDR = 0x00542000
SLOT_ARR_ADDR = 0x00550000
E1E98_ADDR = 0x00568000
PT_ADDR = 0x00580000
P_BASE = 0x00590000
SC_ADDR = 0x00591000
G_ADDR = 0x00592000
ARG_439CA8 = 0x00596000
ARG_435D18 = 0x00596100

CALLEES = {
    0x00227CA8: "func_00227ca8",
    0x00229DF0: "func_00229df0",
    0x0019DA44: "func_0019da44",
    0x002C4B30: "engine_func_002c4b30",
    0x0022922C: "func_0022922c",
    0x002B8CCC: "camp_func_002b8ccc",
    0x002934D4: "battle_func_002934d4",
    0x002B8B78: "script_vm_func_002b8b78",
    0x00293074: "battle_func_00293074",
    0x003CA8F0: "battle_func_003ca8f0",
    0x003AEB0C: "battle_func_003aeb0c",
    0x002A8A08: "camp_func_002a8a08",
    0x0025452C: "script_vm_func_0025452c",
    0x0023ECD8: "camp_func_0023ecd8",
    0x002465C0: "battle_func_002465c0",
    0x003D3B70: "engine_func_003d3b70",
    0x0024511C: "func_0024511c",
    0x0033A9B4: "nn_sdk_func_0033a9b4",
    0x003D66A8: "func_003d66a8",
    0x00256AD8: "battle_func_00256ad8",
    0x003D3DD4: "Btl_CameraCalc",
    0x001D2610: "btlTalk_Init",
    0x003CFB78: "ui_func_003cfb78",
    0x0026C120: "battle_func_0026c120",
    0x003C8A78: "script_vm_func_003c8a78",
    0x003DDF20: "battle_func_003ddf20",
    0x00229888: "func_00229888",
    0x003CA6DC: "battle_func_003ca6dc",
    0x0027E628: "script_vm_func_0027e628",
    0x0027E668: "script_vm_func_0027e668",
    0x0027E5FC: "engine_func_0027e5fc",
    0x00256BEC: "script_vm_func_00256bec",
    0x00227C48: "ui_func_00227c48",
    0x003DBD6C: "engine_func_003dbd6c",
    0x003CA558: "battle_func_003ca558",
    0x003AF3E4: "engine_func_003af3e4",
    0x003DA2E8: "func_003da2e8",
    0x0022788C: "engine_func_0022788c",
    0x0022A498: "func_0022a498",
    0x0027E094: "script_vm_func_0027e094",
    0x0027E00C: "script_vm_func_0027e00c",
    0x002273AC: "nn_sdk_func_002273ac",
    0x00394DA8: "sub_00394da8",
}

CALLEE_ARITY = {
    "func_00227ca8": 4,
    "func_00229df0": 3,
    "func_0019da44": 1,
    "engine_func_002c4b30": 2,
    "func_0022922c": 1,
    "camp_func_002b8ccc": 0,
    "battle_func_002934d4": 1,
    "script_vm_func_002b8b78": 1,
    "battle_func_00293074": 1,
    "battle_func_003ca8f0": 2,
    "battle_func_003aeb0c": 1,
    "camp_func_002a8a08": 0,
    "script_vm_func_0025452c": 1,
    "camp_func_0023ecd8": 0,
    "battle_func_002465c0": 3,
    "engine_func_003d3b70": 2,
    "func_0024511c": 5,
    "nn_sdk_func_0033a9b4": 1,
    "func_003d66a8": 1,
    "battle_func_00256ad8": 2,
    "Btl_CameraCalc": 2,
    "btlTalk_Init": 4,
    "ui_func_003cfb78": 2,
    "battle_func_0026c120": 5,
    "script_vm_func_003c8a78": 0,
    "battle_func_003ddf20": 4,
    "func_00229888": 6,
    "battle_func_003ca6dc": 2,
    "script_vm_func_0027e628": 1,
    "script_vm_func_0027e668": 4,
    "engine_func_0027e5fc": 1,
    "script_vm_func_00256bec": 2,
    "ui_func_00227c48": 2,
    "engine_func_003dbd6c": 1,
    "battle_func_003ca558": 2,
    "engine_func_003af3e4": 1,
    "func_003da2e8": 1,
    "engine_func_0022788c": 1,
    "func_0022a498": 0,
    "script_vm_func_0027e094": 1,
    "script_vm_func_0027e00c": 1,
    "nn_sdk_func_002273ac": 0,
    "sub_00394da8": 0,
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
    func_val, _func_size, _ = syms["battle_func_003d236c"]
    patch_ranges = [(v, v + sz) for n, (v, sz, _) in syms.items() if "003d236c" in n]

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

    uc.mem_write(0x00434278, struct.pack("<II", TBL_ADDR, TBL_DATA_ADDR))
    uc.mem_write(0x00439CA8, struct.pack("<I", ARG_439CA8))
    uc.mem_write(0x00435D48, struct.pack("<I", SC_ADDR))
    uc.mem_write(0x004342C8, struct.pack("<I", G_ADDR))
    uc.mem_write(0x00435D18, struct.pack("<I", ARG_435D18))

    uc.mem_write(MGR_ADDR, struct.pack("<I", BASE_ADDR))
    uc.mem_write(BASE_ADDR + 0x84, struct.pack("<I", SLOT_ID))
    uc.mem_write(BASE_ADDR + 0x44A0, struct.pack("<I", cfg.get("f44a0", 0)))
    uc.mem_write(BASE_ADDR + 0x1FC0, struct.pack("<I", SLOT_ARR_ADDR))
    uc.mem_write(BASE_ADDR + 0x1FC4, struct.pack("<h", cfg.get("b1fc4", 0)))
    uc.mem_write(BASE_ADDR + 0x1E98, struct.pack("<I", E1E98_ADDR))

    uc.mem_write(G_ADDR + 0x634, struct.pack("<I", 0xFFFF))
    uc.mem_write(ARG_435D18 + 0x3028, struct.pack("<I", 0xFFFF))

    uc.mem_write(ENTRY_ADDR + 0x0, struct.pack("<I", cfg.get("e0", 0)))
    uc.mem_write(ENTRY_ADDR + 0xC, struct.pack("<I", 0x1234))
    uc.mem_write(ENTRY_ADDR + 0x20, struct.pack("<I", E20_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x24, struct.pack("<I", E24_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x28, struct.pack("<I", E28_ADDR))
    uc.mem_write(ENTRY_ADDR + 0x2C, struct.pack("<H", 0x3344))

    uc.mem_write(E28_ADDR + 0x14C, struct.pack("<hh", cfg.get("st", 6), 0x5566))
    uc.mem_write(E24_ADDR + 0x62, struct.pack("<h", 0x123))
    uc.mem_write(E20_ADDR + 0x0, struct.pack("<I", cfg.get("u0", 0)))
    uc.mem_write(E20_ADDR + 0x6E, struct.pack("<h", 0x456))

    for k in range(4):
        u_addr = SLOT_ARR_ADDR + k * 648
        uc.mem_write(u_addr, struct.pack("<I", cfg.get("unit_flags", [0, 0, 0, 0])[k]))
        uc.mem_write(u_addr + 0xCE, struct.pack("<H", cfg.get("unit_ce", [10, 20, 30, 40])[k]))

    for j in range(3):
        uc.mem_write(PT_ADDR + 0x9108 + j, struct.pack("<b", cfg.get("pt_slots", [-1, -1, -1])[j]))
        uc.mem_write(P_BASE + j * 0x100 + 0x46, struct.pack("<H", cfg.get("party_id", [100, 200, 300])[j]))

    if "unit15_idx" in cfg:
        k = cfg["unit15_idx"]
        u_addr = SLOT_ARR_ADDR + k * 648
        uc.mem_write(u_addr, struct.pack("<I", 0x11))
        uc.mem_write(u_addr + 8, struct.pack("<h", 0x2A))

    if "e1e98_idx" in cfg:
        k = cfg["e1e98_idx"]
        e_addr = E1E98_ADDR + k * 276
        uc.mem_write(e_addr + 0x60, struct.pack("<hh", 5, 0x3B))
        uc.mem_write(ENTRY_ADDR + 0x38 + 5, b"\x01")
    else:
        for k in range(0x6D):
            uc.mem_write(E1E98_ADDR + k * 276 + 0x60, struct.pack("<hh", -1, 0))

    call_log = []

    def hook_code(uc_inst, address, _size, _ud):
        name = CALLEES.get(address)
        if not name:
            return
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)

        arity = CALLEE_ARITY[name]
        args = [r0, r1, r2, r3]
        if arity > 4:
            extra = struct.unpack(f"<{arity - 4}I", uc_inst.mem_read(sp, 4 * (arity - 4)))
            args.extend(extra)
        call_log.append((name, *args[:arity]))

        if name == "camp_func_002b8ccc":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("snd", 0x3D))
        elif name == "battle_func_002934d4":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("is_2934d4", 1))
        elif name == "camp_func_002a8a08":
            uc_inst.reg_write(UC_ARM_REG_R0, PT_ADDR)
        elif name == "script_vm_func_0025452c":
            uc_inst.reg_write(UC_ARM_REG_R0, P_BASE + r0 * 0x100)
        elif name == "camp_func_0023ecd8":
            uc_inst.reg_write(UC_ARM_REG_R0, 0x7788)
        elif name == "script_vm_func_003c8a78":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_3c8a78", 0) & 0xFFFFFFFF)
        elif name == "script_vm_func_0027e628":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_27e628", 0))
        elif name == "script_vm_func_0027e668":
            uc_inst.reg_write(UC_ARM_REG_R0, cfg.get("r_27e668", 1))

    uc.hook_add(UC_HOOK_CODE, hook_code)
    uc.reg_write(UC_ARM_REG_R0, MGR_ADDR)
    uc.reg_write(UC_ARM_REG_R1, cfg["cmd"])
    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, SENTINEL)
    uc.emu_start(entry_addr, SENTINEL, count=200000)

    mem_state = (
        struct.unpack("<II", uc.mem_read(ENTRY_ADDR, 8))[0],
        struct.unpack("<I", uc.mem_read(ENTRY_ADDR + 0xC, 4))[0],
        struct.unpack("<HH", uc.mem_read(E28_ADDR + 0x14C, 4)),
        struct.unpack("<I", uc.mem_read(ARG_435D18 + 0x3028, 4))[0],
        struct.unpack("<I", uc.mem_read(G_ADDR + 0x634, 4))[0],
        tuple(
            (
                struct.unpack("<H", uc.mem_read(SLOT_ARR_ADDR + k * 648 + 0xD4, 2))[0],
                struct.unpack("<I", uc.mem_read(SLOT_ARR_ADDR + k * 648 + 0x27C, 4))[0],
            )
            for k in range(4)
        ),
    )
    return call_log, mem_state


CASES = [
    {"name": "cmd_oob_0x24", "cmd": 0x24},
    {"name": "cmd_default_0", "cmd": 0},
    {"name": "cmd1_44a0_40_800", "cmd": 1, "f44a0": 0x40, "e0": 0x800, "st": 0x123},
    {"name": "cmd1_44a0_100_no800", "cmd": 1, "f44a0": 0x100, "e0": 0},
    {"name": "cmd1_neither", "cmd": 1, "f44a0": 0, "e0": 0},
    {"name": "cmd2_a_diff", "cmd": 2, "is_2934d4": 1, "snd": 0x10},
    {"name": "cmd2_a_eq", "cmd": 2, "is_2934d4": 1, "snd": 0x3D},
    {"name": "cmd2_b_call", "cmd": 2, "is_2934d4": 0, "snd": 0x10},
    {"name": "cmd2_b_skip_b3", "cmd": 2, "is_2934d4": 0, "snd": 0xB3},
    {"name": "cmd2_b_skip_b4", "cmd": 2, "is_2934d4": 0, "snd": 0xB4},
    {"name": "cmd3", "cmd": 3},
    {"name": "cmd17", "cmd": 17},
    {"name": "cmd5", "cmd": 5},
    {"name": "cmd7", "cmd": 7},
    {
        "name": "cmd8_mix",
        "cmd": 8,
        "unit_flags": [9, 9, 1, 0],
        "unit_ce": [200, 999, 100, 300],
        "pt_slots": [-1, 1, 2],
        "party_id": [100, 200, 300],
    },
    {"name": "cmd11", "cmd": 11},
    {"name": "cmd12", "cmd": 12},
    {"name": "cmd13", "cmd": 13},
    {"name": "cmd14", "cmd": 14},
    {"name": "cmd15_200_found", "cmd": 15, "f44a0": 0x200, "unit15_idx": 3},
    {"name": "cmd15_200_none", "cmd": 15, "f44a0": 0x200},
    {"name": "cmd15_no200_found", "cmd": 15, "f44a0": 0, "e1e98_idx": 4},
    {"name": "cmd15_no200_none", "cmd": 15, "f44a0": 0},
    {"name": "cmd16", "cmd": 16},
    {"name": "cmd18_nonzero", "cmd": 18, "e0": 0, "r_3c8a78": 0x123},
    {"name": "cmd18_zero_flag", "cmd": 18, "e0": 0x1000, "r_3c8a78": 0},
    {"name": "cmd19_st6", "cmd": 19, "st": 6, "e0": 0},
    {"name": "cmd19_st15", "cmd": 19, "st": 0xF, "e0": 0x80},
    {"name": "cmd19_other", "cmd": 19, "st": 7},
    {"name": "cmd20", "cmd": 20},
    {"name": "cmd24_early", "cmd": 24, "r_27e628": 1},
    {"name": "cmd24_st11", "cmd": 24, "r_27e628": 0, "st": 0xB, "r_27e668": 1},
    {"name": "cmd24_st_other", "cmd": 24, "r_27e628": 0, "st": 3, "r_27e668": 0},
    {"name": "cmd28_call", "cmd": 28, "r_27e628": 0},
    {"name": "cmd28_skip", "cmd": 28, "r_27e628": 1},
    {"name": "cmd31", "cmd": 31},
    {"name": "cmd32", "cmd": 32},
    {"name": "cmd33_10000_pos", "cmd": 33, "e0": 0x10000, "b1fc4": 2, "r_27e628": 0, "r_27e668": 1},
    {"name": "cmd33_10000_zero", "cmd": 33, "e0": 0x10000, "b1fc4": 0, "r_27e628": 0, "r_27e668": 1},
    {"name": "cmd33_u0_ok", "cmd": 33, "e0": 0, "u0": 1, "r_27e628": 0, "r_27e668": 1},
    {"name": "cmd33_u0_bad", "cmd": 33, "e0": 0, "u0": 0x41, "r_27e628": 0, "r_27e668": 1},
    {"name": "cmd35_call", "cmd": 35, "u0": 0},
    {"name": "cmd35_skip", "cmd": 35, "u0": 0x10},
]


def main():
    code_bin = (ROOT / "extracted" / "exefs" / "code.bin").read_bytes()
    orig_bytes = code_bin[FUNC_ADDR - 0x00100000 : FUNC_ADDR - 0x00100000 + FUNC_SIZE]

    cpp_path = ROOT / "src" / "engine" / "leaf_batch45_c.cpp"
    obj_path = ROOT / "build" / "test_leaf_003d236c.o"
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
        ("neg1_cmd_bound", "if (cmd >= 0x24u)", "if (cmd >= 0x23u)"),
        ("neg2_case1_800", "*reinterpret_cast<u32*>(entry) &= ~0x800u;", "*reinterpret_cast<u32*>(entry) &= ~0x400u;"),
        ("neg3_case15_idx", "s16 idx = *reinterpret_cast<const s16*>(e + 0x60u);", "s16 idx = *reinterpret_cast<const s16*>(e + 0x62u);"),
        ("neg4_case24_cmd", "u32 cmd_id = (st == 0xBu) ? 7u : 3u;", "u32 cmd_id = (st == 0xBu) ? 7u : 4u;"),
        ("neg5_case35_mask", "*reinterpret_cast<u32*>(g2 + 0x634u) &= ~0x4000u;", "*reinterpret_cast<u32*>(g2 + 0x634u) &= ~0x2000u;"),
    ]

    src_text = cpp_path.read_text(encoding="utf-8")
    for mname, old_s, new_s in mutations:
        assert src_text.count(old_s) == 1, f"{mname}: expected 1 match for {old_s!r}, got {src_text.count(old_s)}"
        mut_cpp = ROOT / "build" / f"mut_003d236c_{mname}.cpp"
        mut_obj = ROOT / "build" / f"mut_003d236c_{mname}.o"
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
