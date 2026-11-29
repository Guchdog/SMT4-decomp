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

FUNC_ADDR = 0x00382A88
FUNC_SIZE = 1120

CALLEES = {
    "engine_func_002355ac": 0x002355AC,
    "engine_func_00287790": 0x00287790,
    "engine_func_0028796c": 0x0028796C,
    "engine_func_00381cd0": 0x00381CD0,
    "engine_func_00287958": 0x00287958,
    "script_vm_func_002c0ba8": 0x002C0BA8,
    "engine_func_00381b68": 0x00381B68,
    "script_vm_func_002899c4": 0x002899C4,
    "engine_func_00381bc8": 0x00381BC8,
    "engine_func_003816a0": 0x003816A0,
    "camp_func_003ea4f8": 0x003EA4F8,
    "camp_func_00235758": 0x00235758,
    "script_vm_func_002bd1b0": 0x002BD1B0,
    "AsdText_func_00296de0": 0x00296DE0,
    "camp_func_002bd13c": 0x002BD13C,
    "engine_func_002b67e0": 0x002B67E0,
    "script_vm_func_002bd3ec": 0x002BD3EC,
}

STUB_RET = 0x00600000
STUB_BASE = 0x00600100
CAND_BASE = 0x00700000
STACK_TOP = 0x0080FFF0

SELF_ADDR = 0x00500000
CTX_ADDR = 0x00510000
ARR6_ADDR = 0x00520000
ARR8_ADDR = 0x00521000
STR_D13C = 0x00530000
STR_D3EC = 0x00530100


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
    thumb_bx_lr = struct.pack("<H", 0x4770)
    uc.mem_write(STUB_RET, bx_lr)
    for name, addr in callee_addrs.items():
        if load_addr == FUNC_ADDR and name == "engine_func_002b67e0":
            uc.mem_write(addr, thumb_bx_lr)
        else:
            uc.mem_write(addr, bx_lr)

    # Copy 0x0044db62 table for orig if needed (already in code.bin! Wait: let's copy it from CODE_BIN!)
    code_bin = CODE_BIN.read_bytes()
    uc.mem_write(0x0044DB62, code_bin[0x0044DB62 - 0x00100000 : 0x0044DB62 - 0x00100000 + 32])

    self_buf = bytearray(0x2A0)
    self_buf[0x18] = case["mode"]
    struct.pack_into("<i", self_buf, 0x1C, case.get("init_sel", 99))
    struct.pack_into("<4I", self_buf, 0x28C, 0xA0, 0xA1, 0xA2, 0xA3)
    uc.mem_write(SELF_ADDR, bytes(self_buf))

    ctx_buf = bytearray(0x100)
    ctx_buf[0x0A] = 1
    struct.pack_into("<H", ctx_buf, 0x0C, 0x77)
    struct.pack_into("<3i", ctx_buf, 0x10 + 1 * 80, *case.get("row", [-2, -1, 0]))
    uc.mem_write(CTX_ADDR, bytes(ctx_buf))

    for idx in range(4):
        uc.mem_write(ARR6_ADDR + idx * 32, f"title_{idx}\x00".encode("ascii"))
    arr8_buf = bytearray(4 * 32)
    arr8_buf[0:6] = b"item0\x00"
    struct.pack_into("<H", arr8_buf, 0x16, 0)
    arr8_buf[32:38] = b"item1\x00"
    struct.pack_into("<H", arr8_buf, 32 + 0x16, 1)
    uc.mem_write(ARR8_ADDR, bytes(arr8_buf))

    uc.mem_write(STR_D13C, b"locked\x00")
    uc.mem_write(STR_D3EC, b"none\x00")

    events = []
    addr_to_name = {v: k for k, v in callee_addrs.items()}

    def read_cstr(addr):
        return bytes(uc.mem_read(addr, 32)).split(b"\x00", 1)[0]

    def hook_code(uc_inst, address, size, user_data):
        name = addr_to_name.get(address)
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        if name == "engine_func_002355ac":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if case.get("is_ac", False) else 0)
        elif name == "engine_func_00287790":
            uc_inst.mem_write(r0, struct.pack("<i", case.get("sel", 0)))
        elif name == "engine_func_0028796c":
            uc_inst.reg_write(UC_ARM_REG_R0, CTX_ADDR)
        elif name == "engine_func_00381cd0":
            events.append(("1cd0", r0))
        elif name == "engine_func_00287958":
            uc_inst.reg_write(UC_ARM_REG_R0, case.get("958", 0))
        elif name == "script_vm_func_002c0ba8":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if r0 in case.get("flags", set()) else 0)
        elif name == "engine_func_00381b68":
            events.append(("1b68", r0, r2, r3))
        elif name == "script_vm_func_002899c4":
            events.append(("99c4", r0, r1, r2))
        elif name == "engine_func_00381bc8":
            uc_inst.reg_write(UC_ARM_REG_R0, case.get("bc8", 2))
        elif name == "engine_func_003816a0":
            a4, a5 = struct.unpack_from("<2I", uc_inst.mem_read(sp, 8), 0)
            events.append(("16a0", r0, r1, r3, a4, a5))
        elif name == "camp_func_003ea4f8":
            uc_inst.reg_write(UC_ARM_REG_R0, ARR6_ADDR)
        elif name == "camp_func_00235758":
            uc_inst.reg_write(UC_ARM_REG_R0, ARR8_ADDR)
        elif name == "script_vm_func_002bd1b0":
            s = read_cstr(r0)
            events.append(("d1b0", s))
            uc_inst.reg_write(UC_ARM_REG_R0, len(s))
        elif name == "AsdText_func_00296de0":
            a4 = struct.unpack_from("<I", uc_inst.mem_read(sp, 4), 0)[0]
            events.append(("6de0", r0, r1, r2, a4))
        elif name == "camp_func_002bd13c":
            uc_inst.reg_write(UC_ARM_REG_R0, STR_D13C)
        elif name == "script_vm_func_002bd3ec":
            uc_inst.reg_write(UC_ARM_REG_R0, STR_D3EC)
        elif name == "engine_func_002b67e0":
            src = read_cstr(r1)
            cur = read_cstr(r0)
            uc_inst.mem_write(r0, cur + src + b"\x00")

    for stub_addr in callee_addrs.values():
        uc.hook_add(UC_HOOK_CODE, hook_code, begin=stub_addr, end=stub_addr)

    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, STUB_RET)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)

    uc.emu_start(entry_addr, STUB_RET, count=500000)

    ctx_c = struct.unpack_from("<H", uc.mem_read(CTX_ADDR + 0x0C, 2), 0)[0]
    sel_out = struct.unpack_from("<i", uc.mem_read(SELF_ADDR + 0x1C, 4), 0)[0]
    return {"ctx_c": ctx_c, "sel": sel_out, "events": events}


def make_cases():
    return [
        {"mode": 0, "is_ac": True, "sel": 0, "flags": {37, 1608}, "row": [-2, -1, 0]},
        {"mode": 1, "is_ac": True, "sel": 1, "init_sel": 1, "flags": {442}, "row": [0, 1, -2]},
        {"mode": 2, "is_ac": True, "958": 1},
        {"mode": 0, "is_ac": False, "bc8": 5},
        {"mode": 0, "is_ac": False, "bc8": 2, "flags": {0x25, 0x55, 153}},
        {"mode": 0, "is_ac": False, "bc8": 2, "flags": {0x25}},
        {"mode": 1, "is_ac": False, "bc8": 3, "flags": {0x6C}},
        {"mode": 1, "is_ac": False, "bc8": 3, "flags": {0x6C, 0x7C, 108}},
        {"mode": 2, "is_ac": False, "bc8": 1},
    ]


def build_cand_from_source(src_text: str, tag: str = "cand"):
    tmp_dir = REPO_ROOT / "build" / "test_leaf_00382a88_tmp"
    tmp_dir.mkdir(parents=True, exist_ok=True)
    src_path = tmp_dir / f"{tag}.cpp"
    obj_path = tmp_dir / f"{tag}.o"
    src_path.write_text(src_text, encoding="utf-8")
    res = compile_tu_armv6k(src_path, obj_path)
    assert res.returncode == 0, f"Compile failed ({tag}):\n{res.stderr}"
    stub_map = {name: STUB_BASE + i * 8 for i, name in enumerate(CALLEES)}
    cand_bytes, cand_entry = patch_cand_elf(obj_path.read_bytes(), CAND_BASE, "engine_func_00382a88", stub_map)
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
        ("wrong_tab_val", "{{37u, 1u}, {153u, 2u},", "{{37u, 9u}, {153u, 2u},"),
        ("wrong_99c4_id", "script_vm_func_002899c4(0x424u, 1u, 1u);", "script_vm_func_002899c4(0x425u, 1u, 1u);"),
        ("wrong_ctx_c", "+ 0x0Cu) = 8u;", "+ 0x0Cu) = 4u;"),
        ("wrong_title_off", "title += 0x20u;", "title += 0x40u;"),
        ("wrong_align", "static const u32 kAligns[3] = {4u, 3u, 2u};", "static const u32 kAligns[3] = {4u, 3u, 1u};"),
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
