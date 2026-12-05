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
    UC_ARM_REG_S0,
    UC_ARM_REG_S1,
    UC_ARM_REG_S2,
    UC_ARM_REG_S3,
    UC_ARM_REG_S4,
    UC_ARM_REG_SP,
)

REPO_ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO_ROOT / "tools"))

from build_check import compile_tu_armv6k  # noqa: E402

CODE_BIN = REPO_ROOT / "extracted" / "exefs" / "code.bin"
SRC_CPP = REPO_ROOT / "src" / "engine" / "leaf_batch45_c.cpp"

FUNC_ADDR = 0x003A23D4
FUNC_SIZE = 1684

CALLEES = {
    "camp_func_002bf6c8": 0x002BF6C8,
    "ui_func_002bf710": 0x002BF710,
    "ui_func_00230f18": 0x00230F18,
    "camp_func_00231d60": 0x00231D60,
    "func_002313ec": 0x002313EC,
    "ui_func_002bef7c": 0x002BEF7C,
    "shop_func_002bef70": 0x002BEF70,
    "func_0022f34c": 0x0022F34C,
    "func_00230ec0": 0x00230EC0,
    "shop_func_00230e14": 0x00230E14,
    "func_002be744": 0x002BE744,
    "shop_func_002466dc": 0x002466DC,
    "ui_func_002be7fc": 0x002BE7FC,
    "func_00230c80": 0x00230C80,
}

STUB_RET = 0x00600000
STUB_BASE = 0x00600100
CB_STUB = 0x00600400
CAND_BASE = 0x00700000
STACK_TOP = 0x0080FFF0

SELF_ADDR = 0x00500000
G_PTR_ADDR = 0x0044EA00
G_OBJ_ADDR = 0x00520000
LAYOUTS_BASE = 0x00530000
RECT_ADDR = 0x00538000
STR_NAME_BASE = 0x00540000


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
    uc.mem_write(CB_STUB, bx_lr)
    for name, addr in callee_addrs.items():
        if load_addr == FUNC_ADDR and name == "ui_func_002be7fc":
            uc.mem_write(addr, thumb_bx_lr)
        else:
            uc.mem_write(addr, bx_lr)

    # Global object for 0x0044EA00 -> +0x130C
    uc.mem_write(G_PTR_ADDR, struct.pack("<I", G_OBJ_ADDR))
    sub = bytearray(0x20)
    struct.pack_into("<I", sub, 0x00, 1)
    struct.pack_into("<I", sub, 0x0C, case.get("g_prev", 0))
    sub[0x18] = case.get("g_flag18", 0)
    struct.pack_into("<I", sub, 0x1C, CB_STUB)
    uc.mem_write(G_OBJ_ADDR + 0x130C, bytes(sub))

    # Rect at RECT_ADDR
    uc.mem_write(RECT_ADDR, struct.pack("<2h", 120, 24))

    # Self struct
    self_buf = bytearray(0xA000)
    self_buf[0x1C] = case.get("f1c", 0)
    struct.pack_into("<i", self_buf, 0x37C, case.get("z_base", 10))
    struct.pack_into("<f", self_buf, 0x500, 0.75)
    self_buf[0x839] = case.get("f839", 0)
    row = case.get("row", 2)
    off = 0x9D00 + row * 6
    struct.pack_into("<3H", self_buf, off + 0x1C, case.get("id0", 11), case.get("id1", 22), case.get("qty", 5))
    uc.mem_write(SELF_ADDR, bytes(self_buf))

    events = []
    addr_to_name = {v: k for k, v in callee_addrs.items()}

    def read_cstr(addr):
        raw = bytes(uc.mem_read(addr, 32))
        return raw.split(b"\x00", 1)[0].decode("ascii", "replace")

    def hook_code(uc_inst, address, size, user_data):
        if address == CB_STUB:
            events.append(("cb",))
            return
        name = addr_to_name.get(address)
        r0 = uc_inst.reg_read(UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(UC_ARM_REG_R3)
        sp = uc_inst.reg_read(UC_ARM_REG_SP)
        if name == "camp_func_002bf6c8":
            l_addr = LAYOUTS_BASE + (r1 & 0x1FF) * 0x10
            l_buf = bytearray(0x10)
            struct.pack_into("<H", l_buf, 4, 0x8000 | ((r1 & 0xF) + 10))
            struct.pack_into("<2h", l_buf, 8, (r1 & 0xFF) + 1, (r1 & 0xFF) + 2)
            struct.pack_into("<I", l_buf, 12, RECT_ADDR)
            uc_inst.mem_write(l_addr, bytes(l_buf))
            uc_inst.reg_write(UC_ARM_REG_R0, l_addr)
        elif name == "ui_func_002bf710":
            s0 = struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(UC_ARM_REG_S0)))[0]
            events.append(("bf710", round(s0, 4)))
        elif name == "ui_func_00230f18":
            a4 = struct.unpack_from("<I", uc_inst.mem_read(sp, 4), 0)[0]
            events.append(("30f18", r1, r2, r3, a4))
        elif name == "camp_func_00231d60":
            a4, a5 = struct.unpack_from("<2I", uc_inst.mem_read(sp, 8), 0)
            events.append(("31d60", r1, r2, r3, a4, a5))
        elif name == "func_002313ec":
            events.append(("313ec", r0, r1, r2, r3))
        elif name == "ui_func_002bef7c":
            uc_inst.reg_write(UC_ARM_REG_R0, 50)
        elif name == "shop_func_002bef70":
            uc_inst.reg_write(UC_ARM_REG_R0, 12)
        elif name == "func_0022f34c":
            uc_inst.reg_write(UC_ARM_REG_R0, 1 if (r0 in case.get("valid_ids", {22})) else 0)
        elif name == "func_00230ec0":
            a4, a5 = struct.unpack_from("<2I", uc_inst.mem_read(sp, 8), 0)
            events.append(("30ec0", r1, r2, r3, a4, a5))
        elif name == "shop_func_00230e14":
            s_addr = STR_NAME_BASE + (r0 & 0xFF) * 16
            uc_inst.mem_write(s_addr, f"item_{r0}\x00".encode("ascii"))
            uc_inst.reg_write(UC_ARM_REG_R0, s_addr)
        elif name == "func_002be744":
            s0, s1, s2, s3, s4 = [
                round(struct.unpack("<f", struct.pack("<I", uc_inst.reg_read(reg)))[0], 4)
                for reg in (UC_ARM_REG_S0, UC_ARM_REG_S1, UC_ARM_REG_S2, UC_ARM_REG_S3, UC_ARM_REG_S4)
            ]
            events.append(("be744", r1, r2, read_cstr(r3), s0, s1, s2, s3, s4))
        elif name == "shop_func_002466dc":
            val = struct.unpack_from("<I", uc_inst.mem_read(r0, 4), 0)[0]
            events.append(("466dc", val))
            uc_inst.reg_write(UC_ARM_REG_R0, 1234)
        elif name == "ui_func_002be7fc":
            fmt = read_cstr(r1)
            if fmt == "%8d":
                uc_inst.mem_write(r0, f"{r2:8d}\x00".encode("ascii"))
            elif fmt == "%3d":
                uc_inst.mem_write(r0, f"{r2:3d}\x00".encode("ascii"))
            else:
                uc_inst.mem_write(r0, fmt.encode("ascii") + b"\x00")
        elif name == "func_00230c80":
            a4, a5, col, a7, s_ptr = struct.unpack_from("<5I", uc_inst.mem_read(sp, 20), 0)
            events.append(("30c80", r1, r2, r3, a4, a5, col, a7, read_cstr(s_ptr)))

    for stub_addr in list(callee_addrs.values()) + [CB_STUB]:
        uc.hook_add(UC_HOOK_CODE, hook_code, begin=stub_addr, end=stub_addr)

    uc.reg_write(UC_ARM_REG_SP, STACK_TOP)
    uc.reg_write(UC_ARM_REG_LR, STUB_RET)
    uc.reg_write(UC_ARM_REG_R0, SELF_ADDR)
    uc.reg_write(UC_ARM_REG_R1, case.get("slot_idx", 1))
    uc.reg_write(UC_ARM_REG_R2, case.get("selected", 0))
    uc.reg_write(UC_ARM_REG_R3, case.get("row", 2))

    uc.emu_start(entry_addr, STUB_RET, count=500000)

    g_sub = bytes(uc.mem_read(G_OBJ_ADDR + 0x130C, 0x20))
    return {"events": events, "g_flag18": g_sub[0x18]}


def make_cases():
    return [
        {"id0": 0},
        {"selected": 0, "valid_ids": {22}, "f1c": 0},
        {"selected": 0, "valid_ids": {22}, "f1c": 1},
        {"selected": 0, "valid_ids": set(), "f1c": 1},
        {"selected": 1, "valid_ids": {22}, "f839": 0, "f1c": 1, "g_prev": 0, "g_flag18": 0},
        {"selected": 1, "valid_ids": {22}, "f839": 1, "f1c": 0, "g_prev": 1, "g_flag18": 0},
        {"selected": 1, "valid_ids": set(), "f839": 0, "f1c": 1, "g_prev": 0, "g_flag18": 1},
    ]


def build_cand_from_source(src_text: str, tag: str = "cand"):
    tmp_dir = REPO_ROOT / "build" / "test_leaf_003a23d4_tmp"
    tmp_dir.mkdir(parents=True, exist_ok=True)
    src_path = tmp_dir / f"{tag}.cpp"
    obj_path = tmp_dir / f"{tag}.o"
    src_path.write_text(src_text, encoding="utf-8")
    res = compile_tu_armv6k(src_path, obj_path)
    assert res.returncode == 0, f"Compile failed ({tag}):\n{res.stderr}"
    stub_map = {name: STUB_BASE + i * 8 for i, name in enumerate(CALLEES)}
    cand_bytes, cand_entry = patch_cand_elf(obj_path.read_bytes(), CAND_BASE, "ui_func_003a23d4", stub_map)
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
        ("wrong_id0_ret", "if (id0 == 0u) {\n        return;\n    }", "if (id0 != 0u) {\n        return;\n    }"),
        ("wrong_z_inc", "if (selected != 0u) {\n        z_base += 1;\n    }", "if (selected != 0u) {\n        z_base += 2;\n    }"),
        ("wrong_frame_id", "u32 frame_id = (static_cast<s8>(self[0x839u]) != 0) ? 0x4Cu : 0x4Bu;", "u32 frame_id = (static_cast<s8>(self[0x839u]) != 0) ? 0x4Bu : 0x4Cu;"),
        ("wrong_pr_color", "u32 pr_color = (selected != 0u) ? 0xFFFFFFFFu : 0x5A5A5AFFu;", "u32 pr_color = (selected != 0u) ? 0xFFFFFFFFu : 0x323232FFu;"),
        ("wrong_badge_id", "badge_id = (selected != 0u) ? 0xE2u : 0xD0u;", "badge_id = (selected != 0u) ? 0xE1u : 0xCFu;"),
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
