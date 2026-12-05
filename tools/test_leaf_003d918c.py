import struct
import sys
from pathlib import Path

from unicorn import UC_ARCH_ARM, UC_HOOK_CODE, UC_MODE_ARM, Uc
from unicorn.arm_const import (
    UC_ARM_REG_C1_C0_2,
    UC_ARM_REG_CPSR,
    UC_ARM_REG_FPEXC,
    UC_ARM_REG_LR,
    UC_ARM_REG_R0,
    UC_ARM_REG_R1,
    UC_ARM_REG_R2,
    UC_ARM_REG_R3,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO_ROOT / "tools"))

from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch45_c.cpp"

FUNC_ADDR = 0x003D918C
FUNC_SIZE = 1736

CALLEES = {
    "AsdListBox_func_00263408": 0x00263408,
    "ui_func_00227394": 0x00227394,
    "ui_func_0022737c": 0x0022737C,
    "battle_func_00262b40": 0x00262B40,
    "AsdListBox_func_002272d0": 0x002272D0,
    "battle_func_0025c524": 0x0025C524,
    "ui_func_002bffbc": 0x002BFFBC,
    "battle_func_002564cc": 0x002564CC,
    "battle_func_002c45b8": 0x002C45B8,
    "ui_func_003d8c44": 0x003D8C44,
    "ui_func_003d8d60": 0x003D8D60,
    "ui_func_003d8b08": 0x003D8B08,
    "ui_func_003d8eb4": 0x003D8EB4,
    "engine_func_002c4b30": 0x002C4B30,
    "engine_func_00240578": 0x00240578,
    "engine_func_002bf86c": 0x002BF86C,
    "script_vm_func_0025b978": 0x0025B978,
    "script_vm_func_0025b968": 0x0025B968,
    "script_vm_func_002c5e2c": 0x002C5E2C,
    "ui_func_003d9854": 0x003D9854,
    "ui_func_0027dca0": 0x0027DCA0,
    "ui_func_0033a820": 0x0033A820,
    "battle_func_0022a4d8": 0x0022A4D8,
    "battle_func_0022a5f8": 0x0022A5F8,
}

STUB_RET = 0x00600000
STUB_BASE = 0x00600100
CAND_BASE = 0x00700000
STACK_TOP = 0x0080FFF0

SELF_ADDR = 0x00500000
MGR_ADDR = 0x00510000
UNITS_ADDR = 0x00520000
DST_ADDR = 0x00530000
BOX_ADDR = 0x00540000
RES_ADDR = 0x00541000
VAL_ADDR = 0x00542000
G_4342C8 = 0x004342C8
G_OBJ_ADDR = 0x00550000


def parse_elf_symbols(elf_bytes: bytes):
    e_shoff = struct.unpack_from("<I", elf_bytes, 0x20)[0]
    e_shentsize = struct.unpack_from("<H", elf_bytes, 0x2E)[0]
    e_shnum = struct.unpack_from("<H", elf_bytes, 0x30)[0]
    e_shstrndx = struct.unpack_from("<H", elf_bytes, 0x32)[0]
    sh = [struct.unpack_from("<10I", elf_bytes, e_shoff + i * e_shentsize) for i in range(e_shnum)]
    shstr = elf_bytes[sh[e_shstrndx][4] : sh[e_shstrndx][4] + sh[e_shstrndx][5]]

    def sec_name(s):
        idx = s[0]
        return shstr[idx : shstr.index(0, idx)].decode("ascii", "replace")

    syms, sym_list = {}, []
    for s in sh:
        if s[1] == 2:
            strtab = elf_bytes[sh[s[6]][4] : sh[s[6]][4] + sh[s[6]][5]]
            ent_sz = s[9] or 16
            for idx in range(s[5] // ent_sz):
                st_name, st_value, st_size, st_info, _, st_shndx = struct.unpack_from(
                    "<IIIBBH", elf_bytes, s[4] + idx * ent_sz
                )
                name = strtab[st_name : strtab.index(0, st_name)].decode("ascii", "replace")
                sym_list.append((name, st_value, st_size, st_info, st_shndx))
                if name:
                    syms[name] = (st_value, st_size, st_shndx)
    return sh, sec_name, syms, sym_list


def patch_cand_elf(elf_bytes: bytes, base_addr: int, target_name: str, stub_map: dict):
    sh, sec_name, syms, sym_list = parse_elf_symbols(elf_bytes)
    func_val, func_size, func_shndx = syms[target_name]
    text_s = sh[func_shndx]
    text_name = sec_name(text_s)
    text_bytes = bytearray(elf_bytes[text_s[4] : text_s[4] + text_s[5]])

    sec_bases = {}
    pad0 = ((len(text_bytes) + 15) & ~15) - len(text_bytes)
    cursor = base_addr + len(text_bytes) + pad0
    extra_blobs = bytearray(b"\x00" * pad0)
    for i, s in enumerate(sh):
        if i == func_shndx:
            sec_bases[i] = base_addr
        elif s[1] == 1 and (s[2] & 2):
            blob = elf_bytes[s[4] : s[4] + s[5]]
            sec_bases[i] = cursor
            extra_blobs.extend(blob)
            pad = ((len(blob) + 15) & ~15) - len(blob)
            extra_blobs.extend(b"\x00" * pad)
            cursor += len(blob) + pad

    for s in sh:
        if s[1] == 9 and sec_name(s) == ".rel" + text_name:
            for off in range(0, s[5], 8):
                r_offset, r_info = struct.unpack_from("<II", elf_bytes, s[4] + off)
                if not (func_val <= r_offset < func_val + func_size):
                    continue
                r_type = r_info & 0xFF
                r_sym = r_info >> 8
                sym_name, sym_val, _, _, sym_shndx = sym_list[r_sym]
                if sym_name in stub_map:
                    target = stub_map[sym_name]
                elif sym_shndx == 0:
                    raise RuntimeError(f"Unresolved external symbol {sym_name!r} at 0x{r_offset:x}")
                else:
                    target = sec_bases[sym_shndx] + sym_val
                if r_type in (28, 29):
                    pc = base_addr + r_offset
                    insn = struct.unpack_from("<I", text_bytes, r_offset)[0]
                    imm24 = insn & 0xFFFFFF
                    if imm24 & 0x800000:
                        imm24 -= 0x1000000
                    rel = (target - pc + (imm24 << 2)) >> 2
                    struct.pack_into("<I", text_bytes, r_offset, (insn & 0xFF000000) | (rel & 0xFFFFFF))
                elif r_type == 2:
                    addend = struct.unpack_from("<i", text_bytes, r_offset)[0]
                    struct.pack_into("<I", text_bytes, r_offset, (target + addend) & 0xFFFFFFFF)
                elif r_type in (43, 44):
                    insn = struct.unpack_from("<I", text_bytes, r_offset)[0]
                    old_imm16 = ((insn >> 4) & 0xF000) | (insn & 0xFFF)
                    if old_imm16 & 0x8000:
                        old_imm16 -= 0x10000
                    val = (target + old_imm16) & 0xFFFFFFFF
                    imm16 = (val & 0xFFFF) if r_type == 43 else ((val >> 16) & 0xFFFF)
                    new_insn = (insn & 0xFFF0F000) | ((imm16 & 0xF000) << 4) | (imm16 & 0xFFF)
                    struct.pack_into("<I", text_bytes, r_offset, new_insn)
                else:
                    raise RuntimeError(f"Unsupported reloc type {r_type} at 0x{r_offset:x}")

    return bytes(text_bytes) + bytes(extra_blobs), base_addr + func_val


def run_one(code_bytes: bytes, load_addr: int, entry_addr: int, callee_addrs: dict, case: dict):
    uc = Uc(UC_ARCH_ARM, UC_MODE_ARM)
    uc.reg_write(UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(UC_ARM_REG_CPSR, 0x10)

    uc.mem_map(0x00100000, 0x00400000)
    uc.mem_map(0x00500000, 0x00100000)
    uc.mem_map(0x00600000, 0x00100000)
    uc.mem_map(0x00700000, 0x00100000)
    uc.mem_map(0x00800000, 0x00020000)

    uc.mem_write(load_addr, code_bytes)

    bx_lr = struct.pack("<I", 0xE12FFF1E)
    uc.mem_write(STUB_RET, bx_lr)
    for addr in callee_addrs.values():
        uc.mem_write(addr, bx_lr)

    uc.mem_write(G_4342C8, struct.pack("<I", G_OBJ_ADDR))
    uc.mem_write(G_OBJ_ADDR, b"\x00" * 0x40)

    self_buf = bytearray(0x20)
    struct.pack_into("<I", self_buf, 0x00, case["state"])
    struct.pack_into("<I", self_buf, 0x0C, BOX_ADDR)
    struct.pack_into("<h", self_buf, 0x10, case.get("slot", 4))
    struct.pack_into("<H", self_buf, 0x14, case.get("sub_st", 0))
    uc.mem_write(SELF_ADDR, bytes(self_buf))

    mgr_buf = bytearray(0x2000)
    struct.pack_into("<I", mgr_buf, 0x58, 0x7777)
    struct.pack_into("<I", mgr_buf, 0x1E98, UNITS_ADDR)
    uc.mem_write(MGR_ADDR, bytes(mgr_buf))

    units = bytearray(0x6D * 276)
    for i in range(0x6D):
        struct.pack_into("<I", units, i * 276 + 0x50, 0x89 if i == 4 else 0)
        struct.pack_into("<I", units, i * 276 + 0x64, 0x111)
        struct.pack_into("<I", units, i * 276 + 0x68, 0x200 + i)
    uc.mem_write(UNITS_ADDR, bytes(units))
    uc.mem_write(DST_ADDR, b"\x00" * 0x40)

    res_buf = bytearray(0x20)
    res_buf[0x0A] = case.get("res_a", 0)
    uc.mem_write(RES_ADDR, bytes(res_buf))

    events = []
    addr_to_name = {v: k for k, v in callee_addrs.items()}

    def hook_code(uc_inst, address, size, user_data):
        name = addr_to_name.get(address)
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        if name == "AsdListBox_func_00263408":
            events.append(("63408", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, BOX_ADDR + 0x100)
        elif name == "ui_func_00227394":
            events.append(("7394", r1, r2))
        elif name == "battle_func_00262b40":
            events.append(("62b40", r1))
        elif name == "AsdListBox_func_002272d0":
            events.append(("72d0", r1))
        elif name == "ui_func_002bffbc":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in case.get("btns", set()) else 0)
        elif name == "battle_func_002564cc":
            uc_inst.reg_write(UC_ARM_REG_R0, case.get("sel", 0))
        elif name == "battle_func_002c45b8":
            events.append(("45b8", r0, r1))
        elif name == "ui_func_003d8c44":
            events.append(("8c44",))
        elif name == "ui_func_003d8d60":
            events.append(("8d60", r2))
        elif name == "ui_func_003d8b08":
            events.append(("8b08",))
        elif name == "ui_func_003d8eb4":
            events.append(("8eb4", r2, r3))
        elif name == "script_vm_func_0025b978":
            uc_inst.reg_write(UC_ARM_REG_R0, 99)
        elif name == "script_vm_func_0025b968":
            events.append(("b968", r0))
        elif name == "script_vm_func_002c5e2c":
            uc_inst.reg_write(UC_ARM_REG_R0, RES_ADDR)
        elif name == "ui_func_003d9854":
            events.append(("9854", r2))
        elif name == "ui_func_0033a820":
            uc_inst.reg_write(UC_ARM_REG_R0, DST_ADDR)
        elif name == "battle_func_0022a4d8":
            uc_inst.mem_write(VAL_ADDR + r1 * 4, struct.pack("<I", 0x1000 + r1))
            uc_inst.reg_write(UC_ARM_REG_R0, VAL_ADDR + r1 * 4)
        elif name == "battle_func_0022a5f8":
            uc_inst.mem_write(VAL_ADDR, struct.pack("<I", 0xABCD))
            uc_inst.reg_write(UC_ARM_REG_R0, VAL_ADDR)

    for stub_addr in callee_addrs.values():
        uc.hook_add(UC_HOOK_CODE, hook_code, begin=stub_addr, end=stub_addr)

    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, STUB_RET)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_R1, MGR_ADDR)

    uc.emu_start(entry_addr, STUB_RET, count=500000)

    ret = uc.reg_read(UC_ARM_REG_R0)
    out_self = struct.unpack_from("<6I", uc.mem_read(SELF_ADDR, 24), 0)
    out_g = struct.unpack_from("<10I", uc.mem_read(G_OBJ_ADDR, 40), 0)
    out_dst = struct.unpack_from("<3I", uc.mem_read(DST_ADDR + 0x0C, 12), 0)
    u4_p50 = struct.unpack_from("<I", uc.mem_read(UNITS_ADDR + 4 * 276 + 0x50, 4), 0)[0]
    slot = case.get("slot", 4)
    entry_vals = struct.unpack_from("<3I", uc.mem_read(UNITS_ADDR + slot * 276 + 0x0C, 12), 0)
    return {
        "ret": ret,
        "self": out_self,
        "g": out_g,
        "dst": out_dst,
        "u4_p50": u4_p50,
        "entry_vals": entry_vals,
        "events": events,
    }


def make_cases():
    return [
        {"state": 0},
        {"state": 1, "btns": {0}, "sel": 0},
        {"state": 1, "btns": {0}, "sel": 1},
        {"state": 1, "btns": {0}, "sel": 2},
        {"state": 1, "btns": {0}, "sel": 3},
        {"state": 1, "btns": {1}},
        {"state": 1, "btns": set()},
        {"state": 2, "btns": {0}, "sel": 0},
        {"state": 2, "btns": {0}, "sel": 1},
        {"state": 2, "btns": {0}, "sel": 2},
        {"state": 2, "btns": {1}},
        {"state": 3, "btns": {0}},
        {"state": 3, "btns": {1}},
        {"state": 3, "btns": set()},
        {"state": 4, "btns": {0}, "sel": 2},
        {"state": 4, "btns": {0}, "sel": 3},
        {"state": 4, "btns": {1}},
        {"state": 5},
        {"state": 6, "res_a": 1},
        {"state": 6, "res_a": 0},
        {"state": 7, "btns": {1}},
        {"state": 7, "btns": set(), "slot": 4},
        {"state": 8, "btns": {1}},
        {"state": 8, "btns": set(), "sub_st": 0},
        {"state": 8, "btns": set(), "sub_st": 1},
        {"state": 8, "btns": set(), "sub_st": 2},
        {"state": 9},
        {"state": 10},
    ]


def build_cand_from_source(src_text: str, tag: str = "cand"):
    tmp_dir = REPO_ROOT / "build" / "test_leaf_003d918c_tmp"
    tmp_dir.mkdir(parents=True, exist_ok=True)
    src_path = tmp_dir / f"{tag}.cpp"
    obj_path = tmp_dir / f"{tag}.o"
    src_path.write_text(src_text, encoding="utf-8")
    res = compile_tu_armv6k(src_path, obj_path)
    assert res.returncode == 0, f"Compile failed ({tag}):\n{res.stderr}"
    stub_map = {name: STUB_BASE + i * 8 for i, name in enumerate(CALLEES)}
    cand_bytes, cand_entry = patch_cand_elf(obj_path.read_bytes(), CAND_BASE, "ui_func_003d918c", stub_map)
    return cand_bytes, cand_entry, stub_map


def main():
    code_bin = CODE_BIN.read_bytes()
    orig_off = FUNC_ADDR - 0x00100000
    orig_bytes = code_bin[orig_off : orig_off + FUNC_SIZE]
    orig_callees = {name: addr for name, addr in CALLEES.items()}

    src_text = SRC_CPP.read_text(encoding="utf-8")
    cand_bytes, cand_entry, cand_callees = build_cand_from_source(src_text, "cand")

    cases = make_cases()
    for i, c in enumerate(cases):
        r_orig = run_one(orig_bytes, FUNC_ADDR, FUNC_ADDR, orig_callees, c)
        r_cand = run_one(cand_bytes, CAND_BASE, cand_entry, cand_callees, c)
        assert r_orig == r_cand, f"Case {i} ({c}) mismatch:\n  orig={r_orig}\n  cand={r_cand}"

    mutations = [
        ("wrong_p50_bic", "*p50 &= ~8u;", "*p50 &= ~4u;"),
        ("wrong_sel2_state", "if (sel == 2u) {\n                    *reinterpret_cast<u32*>(self) = 6u;", "if (sel == 2u) {\n                    *reinterpret_cast<u32*>(self) = 5u;"),
        ("wrong_state6_check", "if (res[0x0Au] == 1u)", "if (res[0x0Au] == 2u)"),
        ("wrong_state7_stride", "u8* entry = table + slot * 276;", "u8* entry = table + slot * 272;"),
        ("wrong_state9_ret", "case 9u:\n            return -1;", "case 9u:\n            return 0;"),
    ]
    for name, old_s, new_s in mutations:
        assert old_s in src_text, f"Mutation target not found: {name}"
        m_bytes, m_entry, m_callees = build_cand_from_source(src_text.replace(old_s, new_s, 1), name)
        caught = any(
            run_one(orig_bytes, FUNC_ADDR, FUNC_ADDR, orig_callees, c)
            != run_one(m_bytes, CAND_BASE, m_entry, m_callees, c)
            for c in cases
        )
        assert caught, f"Mutation control not caught: {name}"
        print(f"NEG_CTRL PASS (caught): {name}")

    print(f"ALL PASS: {len(cases)} cases + {len(mutations)} negative controls")


if __name__ == "__main__":
    main()
