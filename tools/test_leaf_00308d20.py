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

FUNC_ADDR = 0x00308D20
FUNC_SIZE = 1736

CALLEES = {
    "script_vm_func_0027e108": 0x0027E108,
    "script_vm_func_00255108": 0x00255108,
    "script_vm_func_0025508c": 0x0025508C,
    "ui_func_00245e78": 0x00245E78,
    "battle_func_00246ea4": 0x00246EA4,
    "script_vm_func_00255318": 0x00255318,
    "script_vm_func_00245e2c": 0x00245E2C,
    "script_vm_func_002553c0": 0x002553C0,
    "script_vm_func_00245de4": 0x00245DE4,
    "script_vm_func_003c881c": 0x003C881C,
    "script_vm_func_0027eb98": 0x0027EB98,
    "func_003af2e4": 0x003AF2E4,
    "engine_func_002c583c": 0x002C583C,
    "camp_func_00245be8": 0x00245BE8,
    "engine_func_003ae5ec": 0x003AE5EC,
    "func_00337e54": 0x00337E54,
    "func_0033b334": 0x0033B334,
    "battle_func_003dde70": 0x003DDE70,
}

STUB_RET = 0x00600000
STUB_BASE = 0x00600100
CAND_BASE = 0x00700000
STACK_TOP = 0x0080FFF0

MGR_ADDR = 0x00500000
UNITS_ADDR = 0x00510000
ITEM_TABLE_ADDR = 0x00530000
G_PHASE_PTR = 0x00435D90
G_PHASE_OBJ = 0x00508000
G_CTX_ADDR = 0x00439CA8
G_43427C = 0x0043427C
P_OBJ_ADDR = 0x00509000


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
    uc.mem_write(0x003BF1B4, bx_lr)
    for addr in callee_addrs.values():
        uc.mem_write(addr, bx_lr)

    uc.mem_write(G_PHASE_PTR, struct.pack("<I", G_PHASE_OBJ))
    uc.mem_write(G_PHASE_OBJ + 0x68, struct.pack("<I", 0x99))
    uc.mem_write(G_CTX_ADDR, struct.pack("<I", 0x12340000))
    uc.mem_write(G_43427C, struct.pack("<I", 0xABCD))
    uc.mem_write(P_OBJ_ADDR, struct.pack("<I", case.get("p_val", 0)))

    mgr = bytearray(0x4A00)
    struct.pack_into("<i", mgr, 0x16C, case.get("m16c", 0))
    struct.pack_into("<I", mgr, 0x1E98, ITEM_TABLE_ADDR)
    struct.pack_into("<I", mgr, 0x1FC0, UNITS_ADDR)
    struct.pack_into("<I", mgr, 0x2260, case.get("m2260", 0))
    struct.pack_into("<I", mgr, 0x2314, 0x77777777)
    struct.pack_into("<I", mgr, 0x44A0, case.get("m44a0", 0))
    struct.pack_into("<I", mgr, 0x44A8, case.get("m44a8", 0))
    mgr[0x44B4] = case.get("b4", 5)
    mgr[0x44B5] = case.get("b5", 10)
    struct.pack_into("<h", mgr, 0x496C, case.get("h496c", 0))
    struct.pack_into("<h", mgr, 0x496E, case.get("h496e", 0))
    mgr[0x49C4] = case.get("f49c4", 0)
    struct.pack_into("<I", mgr, 0x49E0, 0x42)
    uc.mem_write(MGR_ADDR, bytes(mgr))

    units_buf = bytearray(0x6D * 0x288)
    for idx, (uflags, slot, c6) in case.get("units", {}).items():
        off = idx * 0x288
        struct.pack_into("<I", units_buf, off, uflags)
        struct.pack_into("<h", units_buf, off + 8, slot)
        struct.pack_into("<H", units_buf, off + 0x1C6, c6)
    uc.mem_write(UNITS_ADDR, bytes(units_buf))

    events = []
    addr_to_name = {v: k for k, v in callee_addrs.items()}

    def hook_code(uc_inst, address, size, user_data):
        name = addr_to_name.get(address)
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        if name == "script_vm_func_0027e108":
            uc_inst.reg_write(UC_ARM_REG_R0, case.get("e108", 0))
        elif name == "script_vm_func_00255108":
            events.append(("5108", r0))
        elif name == "script_vm_func_0025508c":
            events.append(("508c", r0))
        elif name == "ui_func_00245e78":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r1 in case.get("e78_bits", set()) else 0)
        elif name == "battle_func_00246ea4":
            events.append(("6ea4", r2, r3))
        elif name == "script_vm_func_00255318":
            events.append(("5318", r0, r1, r2, r3))
        elif name == "script_vm_func_00245e2c":
            uc_inst.reg_write(UC_ARM_REG_R0, r0 + 100)
        elif name == "script_vm_func_002553c0":
            events.append(("53c0", r0, r1, r2))
        elif name == "script_vm_func_00245de4":
            uc_inst.reg_write(UC_ARM_REG_R0, case.get("de4", 0))
        elif name == "script_vm_func_003c881c":
            uc_inst.reg_write(UC_ARM_REG_R0, case.get("881c", 0))
        elif name == "script_vm_func_0027eb98":
            uc_inst.reg_write(UC_ARM_REG_R0, P_OBJ_ADDR if case.get("use_p", True) else 0)
        elif name == "func_003af2e4":
            events.append(("f2e4", r0, r1))
        elif name == "engine_func_002c583c":
            uc_inst.reg_write(UC_ARM_REG_R0, case.get("583c", 0))
        elif name == "camp_func_00245be8":
            events.append(("5be8", r0, r1))
            uc_inst.reg_write(UC_ARM_REG_R0, r1 + 1)
        elif name == "engine_func_003ae5ec":
            events.append(("e5ec", r0))
        elif name == "func_00337e54":
            events.append(("7e54", r0, r1))
        elif name == "func_0033b334":
            events.append(("b334", r0, r1))
        elif name == "battle_func_003dde70":
            events.append(("de70", r0, r1))

    for stub_addr in callee_addrs.values():
        uc.hook_add(UC_HOOK_CODE, hook_code, begin=stub_addr, end=stub_addr)

    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, STUB_RET)
    uc.reg_write(UC_ARM_REG_R0, MGR_ADDR)

    uc.emu_start(entry_addr, STUB_RET, count=1000000)

    out_mgr = bytes(uc.mem_read(MGR_ADDR, 0x4A00))
    phase = struct.unpack_from("<I", uc.mem_read(G_PHASE_OBJ + 0x68, 4), 0)[0]
    return {
        "m2314": struct.unpack_from("<I", out_mgr, 0x2314)[0],
        "m44a0": struct.unpack_from("<I", out_mgr, 0x44A0)[0],
        "b4": out_mgr[0x44B4],
        "b5": out_mgr[0x44B5],
        "f49c4": out_mgr[0x49C4],
        "m49e0": struct.unpack_from("<I", out_mgr, 0x49E0)[0],
        "phase": phase,
        "events": events,
    }


def make_cases():
    return [
        {"e108": 1},
        {"m16c": 1},
        {"h496c": 1, "m44a0": 0x01000080},
        {"h496e": 1, "m44a8": 0x00, "m44a0": 0x0},
        # Side 0 with units + saturation + f49c4 cleared
        {
            "m44a0": 0x1000,
            "b5": 255,
            "f49c4": 1,
            "units": {0: (0x01, 2, 0x1C8), 1: (0x11, 3, 0x40), 2: (0x41, 4, 0x80), 3: (0x01, 5, 0x80)},
            "e78_bits": {7, 8},
        },
        # Side 1 with units + saturation
        {
            "m44a0": 0x1004,
            "b4": 254,
            "b5": 255,
            "units": {0: (0x11, 1, 0x88), 1: (0x01, 2, 0x40)},
            "e78_bits": {3, 7},
        },
        # f49c4 == 1 + unit 0x21 + m2260 == 4
        {"f49c4": 1, "m2260": 4, "units": {0: (0x21, -1, 0)}},
        # f49c4 == 1 + unit 0x21 + de4=1 + 583c=0 -> 5be8 + phase 0x0E
        {"f49c4": 1, "de4": 1, "583c": 0, "p_val": 0, "units": {0: (0x21, -1, 0)}},
        # f49c4 == 1 + unit 0x21 + 881c=1 + p_val=0x80 -> f2e4(..., 0)
        {"f49c4": 1, "de4": 0, "881c": 1, "p_val": 0x80, "units": {0: (0x21, -1, 0)}},
    ]


def build_cand_from_source(src_text: str, tag: str = "cand"):
    tmp_dir = REPO_ROOT / "build" / "test_leaf_00308d20_tmp"
    tmp_dir.mkdir(parents=True, exist_ok=True)
    src_path = tmp_dir / f"{tag}.cpp"
    obj_path = tmp_dir / f"{tag}.o"
    src_path.write_text(src_text, encoding="utf-8")
    res = compile_tu_armv6k(src_path, obj_path)
    assert res.returncode == 0, f"Compile failed ({tag}):\n{res.stderr}"
    stub_map = {name: STUB_BASE + i * 8 for i, name in enumerate(CALLEES)}
    cand_bytes, cand_entry = patch_cand_elf(obj_path.read_bytes(), CAND_BASE, "script_vm_func_00308d20", stub_map)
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
        ("wrong_e108_phase", "set_global_phase(0x0Cu);", "set_global_phase(0x0Du);"),
        ("wrong_item_stride", "battle_func_00246ea4(0u, 0u, item_table + static_cast<u32>(slot) * 276u, mask);", "battle_func_00246ea4(0u, 0u, item_table + static_cast<u32>(slot) * 272u, mask);"),
        ("wrong_unit_stride", "u8* unit = units + static_cast<u32>(i) * 0x288u;\n        u32 uflags =", "u8* unit = units + static_cast<u32>(i) * 0x280u;\n        u32 uflags ="),
        ("invert_f2e4_arg", "has_bit ? 0u : 1u", "has_bit ? 1u : 0u"),
        ("wrong_sat_inc", "*p = (v >= 0xFFu) ? 0xFFu : v;", "*p = static_cast<u8>(v + 1u);"),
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
