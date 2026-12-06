#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for Camp_DrawStereoViews (0x0019A3EC)."""
from __future__ import annotations

import argparse
import hashlib
import json
import shutil
import struct
import sys
from pathlib import Path

import capstone
import unicorn
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.semantic_experiment import arm_branch

FUNC = 0x0019A3EC
FUNC_END = 0x0019D62C
FUNC_SIZE = FUNC_END - FUNC  # 12864 bytes
REFERENCE_SHA256 = "b06f88272201d23ff9e0deb377f64e120f46c16c83039c4ccf5d446bc3e69525"
ENTRY_BYTES = bytes.fromhex("f04f2de90040a0e10090a0e309b0a0e1")

TEXT = 0x00100000
TEXT_SIZE = 0x00400000
INJECT = 0x01000000
INJECT_SIZE = 0x00020000
RODATA = INJECT + 0x10000
RETURN_ADDR = INJECT + 0x8000

DATA = 0x02000000
DATA_SIZE = 0x00020000
STACK = 0x08000000
STACK_SIZE = 0x00004000
SP_INIT = STACK + 0x2000

# Fixed memory regions inside DATA
OBJ_ADDR = DATA + 0x00000       # 0x6000 bytes
UI_CTX_ADDR = DATA + 0x08000    # 0x5000 bytes
VM_DATA_ADDR = DATA + 0x0D000   # 0x1000 bytes
PARTY_TABLE_ADDR = DATA + 0x0E000  # 0xA000 bytes (+0x9107..+0x910C)
DEMON_BASE = DATA + 0x18000     # 8 * 0x80 bytes
TBB_ENTRY_ADDR = DATA + 0x18800 # 0x100 bytes
SKILL_DATA_ADDR = DATA + 0x18900
ITEM_DATA_ADDR = DATA + 0x18A00

GLOBAL_435DE0 = 0x00435DE0

# All 85 ARM direct callees
CALLEE_NAMES = {
    0x001909B0: "camp_func_001909b0",
    0x00198FCC: "camp_func_00198fcc",
    0x0019931C: "camp_func_0019931c",
    0x0028CCB0: "camp_func_0028ccb0",
    0x0028CD04: "camp_func_0028cd04",
    0x0028CD5C: "StatusDown_GetField2384",
    0x0028CD78: "StatusDown_IsInactiveOrState0",
    0x0028CD9C: "camp_func_0028cd9c",
    0x0028CDE4: "camp_func_0028cde4",
    0x0028D090: "camp_func_0028d090",
    0x0028D1D4: "camp_func_0028d1d4",
    0x0028D260: "camp_func_0028d260",
    0x0028D27C: "camp_func_0028d27c",
    0x0028D498: "camp_func_0028d498",
    0x0028D4F0: "camp_func_0028d4f0",
    0x0028D58C: "camp_func_0028d58c",
    0x0028D5B4: "camp_func_0028d5b4",
    0x0028D5C4: "camp_func_0028d5c4",
    0x0028D838: "camp_func_0028d838",
    0x0028D850: "ui_func_0028d850",
    0x0028DCE4: "battle_func_0028dce4",
    0x0028DE4C: "battle_func_0028de4c",
    0x0028EC44: "battle_func_0028ec44",
    0x0028EC78: "battle_func_0028ec78",
    0x0028EC90: "battle_func_0028ec90",
    0x00292EB0: "script_vm_func_00292eb0",
    0x00293074: "battle_func_00293074",
    0x002931CC: "battle_func_002931cc",
    0x002931F0: "camp_func_002931f0",
    0x00293C98: "ui_func_00293c98",
    0x00294568: "battle_func_00294568",
    0x002958BC: "script_vm_func_002958bc",
    0x00295B9C: "script_vm_func_00295b9c",
    0x00297E30: "camp_func_00297e30",
    0x00297F40: "camp_func_00297f40",
    0x002983DC: "camp_func_002983dc",
    0x00298A74: "camp_func_00298a74",
    0x0029ABC0: "battle_func_0029abc0",
    0x0029AC70: "battle_func_0029ac70",
    0x0029C68C: "camp_func_0029c68c",
    0x0029CCF8: "script_vm_func_0029ccf8",
    0x0029CEE4: "camp_func_0029cee4",
    0x0029D8E4: "camp_func_0029d8e4",
    0x0029D8FC: "ui_func_0029d8fc",
    0x0029E3D0: "camp_func_0029e3d0",
    0x0029E41C: "camp_func_0029e41c",
    0x0029E468: "camp_func_0029e468",
    0x0029E48C: "camp_func_0029e48c",
    0x0029E5C8: "engine_func_0029e5c8",
    0x0029E63C: "SortMenu_Init",
    0x0029EB58: "camp_func_0029eb58",
    0x0029EBA8: "engine_func_0029eba8",
    0x0029EBF8: "engine_func_0029ebf8",
    0x0029EDFC: "camp_func_0029edfc",
    0x0029EE4C: "camp_func_0029ee4c",
    0x0029F10C: "camp_func_0029f10c",
    0x0029F248: "camp_func_0029f248",
    0x0029F260: "camp_func_0029f260",
    0x0029F278: "camp_func_0029f278",
    0x0029F878: "camp_func_0029f878",
    0x0029FAE8: "camp_func_0029fae8",
    0x002A89E4: "camp_func_002a89e4",
    0x002A8A08: "camp_func_002a8a08",
    0x002AE3F0: "battle_func_002ae3f0",
    0x002AF854: "battle_func_002af854",
    0x002B4854: "camp_func_002b4854",
    0x002B66EC: "script_vm_func_002b66ec",
    0x002B6E10: "battle_func_002b6e10",
    0x002B8B78: "script_vm_func_002b8b78",
    0x002B9094: "camp_func_002b9094",
    0x002B90A8: "camp_func_002b90a8",
    0x002B9220: "camp_func_002b9220",
    0x002BC200: "camp_func_002bc200",
    0x002BDAC0: "camp_func_002bdac0",
    0x002BEF70: "shop_func_002bef70",
    0x002BEF7C: "ui_func_002bef7c",
    0x002BF030: "camp_func_002bf030",
    0x002BF6D0: "camp_func_002bf6d0",
    0x002BF9E8: "script_vm_func_002bf9e8",
    0x002BF9F0: "ui_func_002bf9f0",
    0x002C0BA8: "script_vm_func_002c0ba8",
    0x002C1830: "camp_func_002c1830",
    0x002C615C: "ui_func_002c615c",
    0x00338E08: "camp_func_00338e08",
    0x00338E6C: "script_vm_func_00338e6c",
}
ALL_CALLEES = set(CALLEE_NAMES.keys())


def validate_candidate(code: bytes) -> None:
    if len(code) < 4 or len(code) % 4 != 0:
        raise ValueError("candidate size must be a non-empty multiple of 4 bytes")
    cs = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_ARM)
    cs.detail = True
    has_ret = False
    for off in range(0, len(code), 4):
        insns = list(cs.disasm(code[off : off + 4], INJECT + off))
        if not insns:
            continue
        ins = insns[0]
        if (ins.mnemonic == "pop" and "pc" in ins.op_str) or (
            ins.mnemonic == "bx" and ins.op_str == "lr"
        ):
            has_ret = True
            break
    if not has_ret:
        raise ValueError("candidate lacks a return instruction")


def extract_rodata_and_apply_relocs(
    obj_path: Path, symbol: str, target_addr: int, rodata_addr: int
) -> tuple[bytes, bytes]:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize = struct.unpack_from("<H", data, 46)[0]
    e_shnum = struct.unpack_from("<H", data, 48)[0]
    e_shstrndx = struct.unpack_from("<H", data, 50)[0]
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    rodata_chunks: list[bytes] = []
    rodata_map: dict[int, int] = {}
    cursor = 0
    for sec_idx, s in enumerate(sections):
        name = sh_name(s[0])
        if name.startswith(".rodata"):
            align = max(1, s[8])
            pad = (-cursor) & (align - 1)
            if pad:
                rodata_chunks.append(b"\x00" * pad)
                cursor += pad
            rodata_map[sec_idx] = cursor
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    rodata = b"".join(rodata_chunks)

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_name_by_idx(sym_idx: int) -> tuple[str, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, _st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        return str_data[st_name:end].decode("ascii", errors="replace"), st_value, st_shndx

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol {symbol} missing")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_name_by_idx(r_sym)
            sec_name = sh_name(sections[s_shndx][0]) if s_shndx < len(sections) else ""
            if sec_name == ".text" or s_name == ".text":
                sym_base = target_addr + s_val
            elif s_shndx in rodata_map:
                sym_base = rodata_addr + rodata_map[s_shndx] + s_val
            else:
                raise ValueError(f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}")
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")
    return bytes(mutable), rodata


def compile_candidate(out: Path, source: Path | None = None, name: str = "candidate"):
    source = source or ROOT / "experiments/semantic_equivalence/h18_0019a3ec_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_0019a3ec_candidate", INJECT, RODATA)
    validate_candidate(code)
    return (code, rodata), {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def make_case_data(
    *,
    state: int = 0x00,
    frame_cnt: int = 2,
    slot: int = 0,
    next_state: int = 0x01,
    stored_state: int = 0x11,
    ui_flags: int = 0x40,
    g435_0: int = 0,
    g435_1: int = 0,
    g435_8: int = 3,
    vm_410: int = 1,
    vm_h2: int = 10,
    vm_h4: int = 20,
    vm_72: int = 0x06,
    party_ids: tuple[int, ...] = (0, 1, -1, 2, -1),
    demon_flags: tuple[int, ...] = (0x04, 0x0E, 0x00, 0x00),
    input_mask: int = 0,
    substate: int = 1,
    list_cursor: int = 1,
    list_moved: int = 0,
    list_check: int = 0,
    panel_active: int = 1,
    sub_slot_states: tuple[int, ...] = (0, 0, 0, 0, 0),
    anim_timers: tuple[int, ...] = (0, 0, 0, 0, 0),
    guard_7c: int = 0,
    guard_7d: int = 0,
    guard_7e: int = 1,
    guard_7f: int = 0,
    guard_80: int = 0,
    guard_81: int = 0,
    guard_82: int = 0,
) -> dict:
    data = bytearray(DATA_SIZE)

    # Object fields
    obj = OBJ_ADDR - DATA
    struct.pack_into("<I", data, obj + 0x3040, 1)
    struct.pack_into("<i", data, obj + 0x3044, frame_cnt)
    struct.pack_into("<I", data, obj + 0x3048, state)
    struct.pack_into("<I", data, obj + 0x304C, next_state)
    struct.pack_into("<I", data, obj + 0x3054, stored_state)
    struct.pack_into("<I", data, obj + 0x305C, slot)
    data[obj + 0x307C] = guard_7c & 0xFF
    data[obj + 0x307D] = guard_7d & 0xFF
    data[obj + 0x307E] = guard_7e & 0xFF
    data[obj + 0x307F] = guard_7f & 0xFF
    data[obj + 0x3080] = guard_80 & 0xFF
    data[obj + 0x3081] = guard_81 & 0xFF
    data[obj + 0x3082] = guard_82 & 0xFF

    # Skip the 0x38CC auto-disable check by default unless overridden
    for i in range(5):
        data[obj + 0x38D1 + i] = 1
        struct.pack_into("<H", data, obj + 0x5950 + i * 2, sub_slot_states[i])
        struct.pack_into("<i", data, obj + 0x3508 + i * 4, anim_timers[i])
        struct.pack_into("<f", data, obj + 0x1628 + i * 0x8C, 0.25)
        struct.pack_into("<f", data, obj + 0x162C + i * 0x8C, 0.5)
        struct.pack_into("<h", data, obj + 0x597E + i * 2, 10)
        struct.pack_into("<h", data, obj + 0x5988 + i * 2, 20)
        struct.pack_into("<h", data, obj + 0x5992 + i * 2, 100)
        struct.pack_into("<h", data, obj + 0x599C + i * 2, 120)
        data[obj + 0x1830 + i * 0x8C + 0x8A] = 1
        data[obj + 0x13D0 + i * 0x8C + 0x8A] = 1
        data[obj + 0x1600 + i * 0x8C + 0x8A] = 1

    # Some non-zero skill slots in 0x341C
    struct.pack_into("<HHH", data, obj + 0x341C, 101, 102, 103)
    struct.pack_into("<I", data, obj + 0x59BC, 1)
    struct.pack_into("<I", data, obj + 0x340C, 55)
    for i in range(5):
        data[obj + 0x345C + i] = 1

    # UI context
    ui = UI_CTX_ADDR - DATA
    struct.pack_into("<I", data, ui + 0x44A8, ui_flags)
    struct.pack_into("<h", data, ui + 0x1FC4, 4)

    # VM data
    vm = VM_DATA_ADDR - DATA
    struct.pack_into("<HH", data, vm + 2, vm_h2, vm_h4)
    struct.pack_into("<H", data, vm + 0x72, vm_72)

    # Party table (+0x9107..+0x910B)
    pt = PARTY_TABLE_ADDR - DATA
    struct.pack_into("<I", data, pt + 0, 100)
    for i, pid in enumerate(party_ids):
        data[pt + 0x9107 + i] = pid & 0xFF

    # Demons
    for i in range(4):
        d_off = DEMON_BASE - DATA + i * 0x80
        fl = demon_flags[i] if i < len(demon_flags) else 0
        struct.pack_into("<H", data, d_off + 0x2A, 30 + i)
        struct.pack_into("<H", data, d_off + 0x2C, 20 + i)
        struct.pack_into("<H", data, d_off + 0x44, fl)
        struct.pack_into("<H", data, d_off + 0x46, 200 + i)
        data[d_off + 0x48] = 10 + i

    # TBB entry
    tbb = TBB_ENTRY_ADDR - DATA
    struct.pack_into("<HH", data, tbb + 4, 64, 32)

    # Skill data
    sk = SKILL_DATA_ADDR - DATA
    struct.pack_into("<H", data, sk + 0x20, 10)
    struct.pack_into("<I", data, sk + 0x28, 0)
    struct.pack_into("<I", data, sk + 0x38, 0)

    # Item data
    it = ITEM_DATA_ADDR - DATA
    struct.pack_into("<H", data, it + 0x62, 0)
    data[it + 0x6A] = 0

    return {
        "data": bytes(data),
        "g435_0": g435_0,
        "g435_1": g435_1,
        "g435_8": g435_8,
        "vm_410": vm_410,
        "input_mask": input_mask,
        "substate": substate,
        "list_cursor": list_cursor,
        "list_moved": list_moved,
        "list_check": list_check,
        "panel_active": panel_active,
    }


class Harness:
    def __init__(self, image: bytes, code_pair: tuple[bytes, bytes] | None, case: dict):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0xF << 20)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        self.uc.mem_write(DATA, case["data"])
        self.uc.mem_write(
            GLOBAL_435DE0,
            struct.pack("<BBHI", case["g435_0"], case["g435_1"], 0, case["g435_8"]),
        )

        if code_pair is not None:
            code, rodata = code_pair
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.log: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, OBJ_ADDR)
        for i in range(4, 12):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), 0xA0000000 + i)
        self.uc.reg_write(arm.UC_ARM_REG_SP, SP_INIT)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN_ADDR)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._invalid)

    def _invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _r(self, idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{idx}")) & 0xFFFFFFFF

    def _s32(self, val: int) -> int:
        return val - 0x100000000 if val & 0x80000000 else val

    def _code(self, uc, address, size, _):
        if address == RETURN_ADDR:
            self.stopped = True
            uc.emu_stop()
            return
        if address not in ALL_CALLEES:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        lr = uc.reg_read(arm.UC_ARM_REG_LR) & 0xFFFFFFFF
        entry: dict = {"fn": CALLEE_NAMES[address]}
        if address in (0x002983DC, 0x002AF854, 0x002BDAC0):
            entry["args"] = [r1, r2]
        elif address in (0x002BC200, 0x002B8B78, 0x0029F10C):
            entry["args"] = [r0, r1] if address == 0x0029F10C else [r0]
        elif address in (0x002BF030, 0x0029EDFC):
            entry["args"] = [self._s32(r1)]
        elif address == 0x0029FAE8:
            entry["args"] = [r1, r2, r3]
        res: int | None = None
        res_r1: int | None = None

        if address == 0x00293C98:
            res = UI_CTX_ADDR
        elif address == 0x002B66EC:
            res = VM_DATA_ADDR
        elif address == 0x002C0BA8:
            res = self.case["vm_410"] if r0 == 0x410 else 0
        elif address == 0x002A8A08:
            res = PARTY_TABLE_ADDR
        elif address == 0x002A89E4:
            idx = self._s32(r0)
            res = (DEMON_BASE + idx * 0x80) if 0 <= idx < 4 else 0
        elif address == 0x002BF9F0:
            res = self.case["panel_active"]
        elif address == 0x0029EBA8:
            res = self.case["list_cursor"]
        elif address == 0x0029EBF8:
            res = 2
        elif address == 0x0029F878:
            res = self.case["list_moved"]
        elif address == 0x0029F278:
            res = self.case["list_check"]
        elif address == 0x0029F260:
            res = self.case["list_cursor"]
        elif address == 0x0029F248:
            res = 0
        elif address == 0x002C1830:
            res = 1 if (self.case["input_mask"] & (1 << r0)) else 0
        elif address == 0x00297F40:
            res = self.case["substate"]
        elif address == 0x002931CC:
            res = 1 if r0 in (0x2E, 0x2F, 0x7F) else 0
        elif address == 0x0028D838:
            res = 1
        elif address == 0x002BF6D0:
            res = TBB_ENTRY_ADDR
        elif address == 0x002AE3F0:
            res = SKILL_DATA_ADDR
        elif address == 0x002B4854:
            res = ITEM_DATA_ADDR
        elif address == 0x0028CD78:
            res = 1
        elif address == 0x0028CD5C:
            res = 7
        elif address == 0x002958BC:
            res = 1
        elif address == 0x0029C68C:
            res = 1
        elif address == 0x0029E468:
            res = 1
        elif address == 0x002B90A8:
            res = 0x7FFF
        elif address == 0x002B9220:
            res = 1
        elif address == 0x00298A74:
            res = 1
        elif address == 0x0028D5C4:
            res = 0
        elif address == 0x0029AC70:
            res = 5
        elif address == 0x0029ABC0:
            res = 4
        elif address == 0x002BEF7C:
            res = 12
        elif address == 0x002BEF70:
            res = 24
        elif address == 0x0029EE4C:
            res = 1
        elif address == 0x002C615C:
            a = self._s32(r0)
            b = self._s32(r1)
            q, rem = divmod(a, b) if b != 0 else (0, 0)
            res = q & 0xFFFFFFFF
            res_r1 = rem & 0xFFFFFFFF
        else:
            res = 0

        if res is not None:
            uc.reg_write(arm.UC_ARM_REG_R0, res & 0xFFFFFFFF)
        if res_r1 is not None:
            uc.reg_write(arm.UC_ARM_REG_R1, res_r1 & 0xFFFFFFFF)
        self.log.append(entry)
        uc.reg_write(arm.UC_ARM_REG_PC, lr)

    def run(self, max_steps: int = 80000) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN_ADDR, count=max_steps)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"error": str(exc)}

        abi_ok = (
            self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF == SP_INIT
            and all(
                (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{i}")) & 0xFFFFFFFF) == 0xA0000000 + i
                for i in range(4, 12)
            )
        )
        obj_mem = bytes(self.uc.mem_read(OBJ_ADDR, 0x6000))
        g435 = bytes(self.uc.mem_read(GLOBAL_435DE0, 12))
        pc = self.uc.reg_read(arm.UC_ARM_REG_PC) & 0xFFFFFFFF
        stopped = self.stopped or (pc == RETURN_ADDR)
        return {
            "stopped": stopped,
            "fault": self.fault,
            "abi_preserved": abi_ok,
            "obj_sha256": hashlib.sha256(obj_mem).hexdigest(),
            "g435_hex": g435.hex(),
            "frame_cnt": struct.unpack_from("<i", obj_mem, 0x3044)[0],
            "state": struct.unpack_from("<I", obj_mem, 0x3048)[0],
            "log": self.log,
        }


def build_cases() -> list[tuple[str, dict]]:
    return [
        ("state_00_idle_preamble_on", make_case_data(state=0x00, ui_flags=0x40, g435_0=0, g435_1=0)),
        ("state_00_preamble_off", make_case_data(state=0x00, ui_flags=0x00, g435_0=1, g435_1=1)),
        ("state_01_cancel_btn", make_case_data(state=0x01, input_mask=1 << 1, guard_82=1)),
        ("state_03_sort_init", make_case_data(state=0x03)),
        ("state_05_subpanel", make_case_data(state=0x05)),
        ("state_08_skill_confirm", make_case_data(state=0x08, input_mask=1 << 0, substate=1, slot=1)),
        ("state_22_sort_cursor", make_case_data(state=0x22, input_mask=1 << 0, substate=2)),
        ("state_2a_reset_panels", make_case_data(state=0x2A)),
        ("state_2b_statusdown", make_case_data(state=0x2B)),
        ("state_2c_exit", make_case_data(state=0x2C)),
        ("state_2d_select_slot", make_case_data(state=0x2D, input_mask=1 << 0, list_cursor=1)),
        ("post_loop_vfp_and_divmod", make_case_data(state=0x00, sub_slot_states=(4, 0, 0, 0, 0), anim_timers=(0x17, 0x17, 0, 0, 0))),
    ]


def run_differential(image: bytes, code: bytes) -> dict:
    cases_out = []
    first_failure = None
    for name, case in build_cases():
        orig = Harness(image, None, case).run()
        cand = Harness(image, code, case).run()
        passed = (
            orig["stopped"]
            and cand["stopped"]
            and orig["fault"] is None
            and cand["fault"] is None
            and cand["abi_preserved"]
            and orig["obj_sha256"] == cand["obj_sha256"]
            and orig["g435_hex"] == cand["g435_hex"]
            and orig["frame_cnt"] == cand["frame_cnt"]
            and orig["log"] == cand["log"]
        )
        rec = {
            "name": name,
            "passed": passed,
            "abi_preserved": cand["abi_preserved"],
            "orig_calls": len(orig["log"]),
            "cand_calls": len(cand["log"]),
            "orig_frame_cnt": orig["frame_cnt"],
            "cand_frame_cnt": cand["frame_cnt"],
        }
        if not passed and first_failure is None:
            first_failure = {
                "case": name,
                "orig": {k: v for k, v in orig.items() if k != "log"},
                "cand": {k: v for k, v in cand.items() if k != "log"},
                "orig_calls": len(orig["log"]),
                "cand_calls": len(cand["log"]),
            }
        cases_out.append(rec)
    return {
        "passed": all(c["passed"] for c in cases_out),
        "cases": cases_out,
        "first_failure": first_failure,
    }


def make_mutants(src_text: str) -> list[tuple[str, str]]:
    m1_target = "camp_set_state(obj, 0x2C, 1u);"
    assert m1_target in src_text
    m1 = src_text.replace(m1_target, "camp_set_state(obj, 0x2D, 1u);", 1)

    m2_target = "write_mem<s32>(base_3000, 0x44, read_mem<s32>(base_3000, 0x44) + 1);"
    assert m2_target in src_text
    m2 = src_text.replace(m2_target, "write_mem<s32>(base_3000, 0x44, read_mem<s32>(base_3000, 0x44) + 2);", 1)

    return [
        ("mutant_wrong_2b_next_state", m1),
        ("mutant_wrong_frame_increment", m2),
    ]


def run(image_path: Path, out_dir: Path, overwrite: bool = False) -> dict:
    if out_dir.exists():
        if not overwrite:
            raise FileExistsError(f"{out_dir} exists; pass --overwrite")
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    ref_bytes = image[FUNC - TEXT : FUNC_END - TEXT]
    assert hashlib.sha256(ref_bytes).hexdigest() == REFERENCE_SHA256
    assert ref_bytes[:16] == ENTRY_BYTES

    src_path = ROOT / "experiments/semantic_equivalence/h18_0019a3ec_candidate.cpp"
    code, meta = compile_candidate(out_dir, src_path, "candidate")
    diff = run_differential(image, code)

    src_text = src_path.read_text(encoding="utf-8")
    neg_controls = []
    for m_name, m_text in make_mutants(src_text):
        m_src = out_dir / f"{m_name}.cpp"
        m_src.write_text(m_text, encoding="utf-8")
        m_code, _ = compile_candidate(out_dir, m_src, m_name)
        m_diff = run_differential(image, m_code)
        neg_controls.append({
            "name": m_name,
            "detected": not m_diff["passed"],
            "first_failure_case": (m_diff["first_failure"] or {}).get("case"),
        })

    report = {
        "symbol": "Camp_DrawStereoViews",
        "address": hex(FUNC),
        "original_size": FUNC_SIZE,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": diff["passed"] and all(c["detected"] for c in neg_controls),
        "cases": diff["cases"],
        "first_failure": diff["first_failure"],
        "negative_controls": neg_controls,
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description="Offline Unicorn ARMv6K differential runner for Camp_DrawStereoViews (0x0019A3EC).")
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument("--output", "--output-dir", dest="output_dir", type=Path, default=ROOT / "build/h18_0019a3ec")
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(args.image, args.output_dir, overwrite=args.overwrite)
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
