#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for engine_func_0018844c (0x0018844C)."""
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

FUNC = 0x0018844C
FUNC_END = 0x001893FC
FUNC_SIZE = FUNC_END - FUNC  # 4016 bytes
REFERENCE_SHA256 = "b609b1b8c516d4ac6268c64981e608632a4e48521093211abb99f252fd4bf908"
ENTRY_BYTES = bytes.fromhex("f04f2de90050a0e11cd04de2dc049fe5")

TEXT = 0x00100000
TEXT_SIZE = 0x00400000
INJECT = 0x01000000
INJECT_SIZE = 0x00020000
RODATA = INJECT + 0x10000
RETURN_ADDR = INJECT + 0x8000

DATA = 0x02000000
DATA_SIZE = 0x00010000
STACK = 0x08000000
STACK_SIZE = 0x00004000
SP_INIT = STACK + 0x2000

WORK_ADDR = DATA + 0x0000
WORK_SIZE = 0x2600
TABLE_ADDR = DATA + 0x2600
MODEL_ADDR = DATA + 0x2700
PART_ADDR = DATA + 0x2800
NODE_ADDR = DATA + 0x2900

GLOBAL_CAMP_WORK_PTR = 0x0043DA90

CALLEE_NAMES = {
    0x002B66EC: "script_vm_func_002b66ec",
    0x0029A400: "engine_func_0029a400",
    0x0029E248: "camp_func_0029e248",
    0x0029E398: "script_vm_func_0029e398",
    0x0029A3C4: "script_vm_func_0029a3c4",
    0x0029C768: "script_vm_func_0029c768",
    0x0029CCF8: "script_vm_func_0029ccf8",
    0x0029A384: "engine_func_0029a384",
    0x0029A368: "engine_func_0029a368",
    0x0029D924: "camp_func_0029d924",
    0x0029F260: "camp_func_0029f260",
    0x0029F248: "camp_func_0029f248",
    0x0029F278: "camp_func_0029f278",
    0x0029A320: "engine_func_0029a320",
    0x0029A2D0: "engine_func_0029a2d0",
    0x002AE16C: "engine_func_002ae16c",
    0x002A06C8: "engine_func_002a06c8",
    0x0029A2B0: "engine_func_0029a2b0",
    0x0029A25C: "ui_func_0029a25c",
    0x0029A03C: "engine_func_0029a03c",
    0x0029A020: "engine_func_0029a020",
    0x00299E60: "engine_func_00299e60",
    0x00299B9C: "engine_func_00299b9c",
    0x002999E8: "engine_func_002999e8",
    0x00299974: "ui_func_00299974",
    0x002BF6D0: "camp_func_002bf6d0",
    0x0029F878: "camp_func_0029f878",
    0x002C1830: "camp_func_002c1830",
    0x00299874: "engine_func_00299874",
    0x0029960C: "engine_func_0029960c",
    0x002BC200: "camp_func_002bc200",
    0x002BF9E8: "script_vm_func_002bf9e8",
    0x0029957C: "engine_func_0029957c",
    0x0029D8FC: "ui_func_0029d8fc",
    0x00299558: "engine_func_00299558",
    0x0029EBA8: "engine_func_0029eba8",
    0x0029EBF8: "engine_func_0029ebf8",
    0x002994B4: "engine_func_002994b4",
    0x002B8B78: "script_vm_func_002b8b78",
    0x0029E63C: "SortMenu_Init",
    0x0029E5C8: "engine_func_0029e5c8",
    0x0029F10C: "camp_func_0029f10c",
    0x002B8CCC: "camp_func_002b8ccc",
    0x002BDAC0: "camp_func_002bdac0",
    0x002A7AA0: "script_vm_func_002a7aa0",
    0x00299410: "engine_func_00299410",
    0x002993D4: "engine_func_002993d4",
    0x0029E8E8: "camp_func_0029e8e8",
    0x002998D8: "ui_func_002998d8",
    0x002C0BA8: "Flag_CheckEventBit",
    0x0029933C: "camp_func_0029933c",
}
ALL_CALLEES = set(CALLEE_NAMES.keys())

SLOT_OFFSETS = {
    0x11: 0x2A4,
    0x12: 0x308,
    0x13: 0x36C,
    0x14: 0x3D0,
    0x15: 0x434,
    0x16: 0x498,
    0x17: 0x4FC,
}

ID_ARRAY_OFFSETS = {
    0x11: 0x1E7C,
    0x12: 0x1F6C,
    0x13: 0x205C,
    0x14: 0x20C0,
    0x15: 0x21B0,
    0x16: 0x22A0,
    0x17: 0x2390,
}


def bits_f32(bits: int) -> float:
    return struct.unpack("<f", struct.pack("<I", bits & 0xFFFFFFFF))[0]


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
            ins.mnemonic == "bx" and ins.op_str in ("lr", "ip", "r12")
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
                raise ValueError(
                    f"unresolved relocation at 0x{r_off:x}: sym={s_name!r} sec={sec_name!r}"
                )
            if r_type in (2, 38):  # R_ARM_ABS32 / R_ARM_TARGET1
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")
    return bytes(mutable), rodata


def compile_candidate(out: Path, source: Path | None = None, name: str = "candidate"):
    source = source or ROOT / "experiments/semantic_equivalence/h18_0018844c_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_0018844c_candidate", INJECT, RODATA)
    validate_candidate(code)
    return (code, rodata), {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def make_case_data(
    *,
    command: int = 0x11,
    state: int = 0,
    field_018: int = 0x10,
    field_020: int = 0,
    field_024: int = 0,
    field_032: int = 0,
    field_033: int = 1,
    field_098: int = 3,
    slot_60: int = 0,
    slot_61: int = 0,
    touch_a: int = -1,
    touch_b: int = -1,
    part_0c: int = 0,
    table_vals: tuple[int, ...] = (101, 102, 103, 104, 105, 106, 107),
    selected_id: int = 222,
    camp_busy: int = 0,
    vm_ready: int = 1,
    model_ready: int = 1,
    ui_ready: int = 1,
    f9878_ret: int = 0,
    f9878_flag: int = 0,
    f9278_ret: int = 0,
    buttons: dict[tuple[int, int], int] | None = None,
    validate_id: int = 1,
    touch_rets: dict[int, int] | None = None,
    event_bit: int = 1,
    list_row: int = 1,
    list_count: int = 3,
    sub_counts: dict[int, int] | None = None,
    sub_counts_alt: dict[int, int] | None = None,
    new_cmd: int = 0x12,
) -> dict:
    data = bytearray(DATA_SIZE)

    # Work struct at WORK_ADDR
    struct.pack_into("<I", data, 0x018, field_018)
    struct.pack_into("<i", data, 0x01C, state)
    struct.pack_into("<i", data, 0x020, field_020)
    struct.pack_into("<i", data, 0x024, field_024)
    data[0x032] = field_032 & 0xFF
    data[0x033] = field_033 & 0xFF
    struct.pack_into("<b", data, 0x098, field_098)
    struct.pack_into("<hhh", data, 0xE02, 10, 20, 30)
    struct.pack_into("<b", data, 0xE08, touch_a)
    struct.pack_into("<b", data, 0xE0A, touch_b)
    struct.pack_into("<I", data, 0x25C0, MODEL_ADDR)

    if command in SLOT_OFFSETS:
        slot_off = SLOT_OFFSETS[command]
        data[slot_off + 0x60] = slot_60 & 0xFF
        data[slot_off + 0x61] = slot_61 & 0xFF
        id_off = ID_ARRAY_OFFSETS[command]
        for idx in range(6):
            struct.pack_into("<H", data, id_off + idx * 2, selected_id)

    # Table at TABLE_ADDR
    t_off = TABLE_ADDR - DATA
    for i, val in enumerate(table_vals):
        struct.pack_into("<H", data, t_off + i * 2, val)

    # Model & part
    struct.pack_into("<I", data, MODEL_ADDR - DATA + 0x08, PART_ADDR)
    struct.pack_into("<i", data, PART_ADDR - DATA + 0x0C, part_0c)

    return {
        "data": bytes(data),
        "command": command,
        "camp_busy": camp_busy,
        "vm_ready": vm_ready,
        "model_ready": model_ready,
        "ui_ready": ui_ready,
        "f9878_ret": f9878_ret,
        "f9878_flag": f9878_flag,
        "f9278_ret": f9278_ret,
        "buttons": buttons or {},
        "validate_id": validate_id,
        "touch_rets": touch_rets or {},
        "event_bit": event_bit,
        "list_row": list_row,
        "list_count": list_count,
        "sub_counts": sub_counts or {0: 1, 1: 1, 2: 1},
        "sub_counts_alt": sub_counts_alt or {0: 0, 1: 1, 2: 0},
        "new_cmd": new_cmd,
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
        self.uc.mem_write(GLOBAL_CAMP_WORK_PTR, struct.pack("<I", WORK_ADDR))

        if code_pair is not None:
            code, rodata = code_pair
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.list_row = case["list_row"]
        self.log: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, case["command"] & 0xFFFFFFFF)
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
        val &= 0xFFFFFFFF
        return val - 0x100000000 if (val & 0x80000000) else val

    def _stack_arg(self, idx: int) -> int:
        sp = self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF
        return struct.unpack("<I", self.uc.mem_read(sp + idx * 4, 4))[0]

    def _read_cstr(self, addr: int) -> str:
        raw = bytes(self.uc.mem_read(addr, 64))
        return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")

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

        if address == 0x002B66EC:  # script_vm_func_002b66ec() -> u16*
            uc.reg_write(arm.UC_ARM_REG_R0, TABLE_ADDR)
        elif address == 0x0029A400:  # engine_func_0029a400(s32)
            entry["args"] = [self._s32(r0)]
        elif address == 0x0029E248:  # camp_func_0029e248() -> s32
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["camp_busy"])
        elif address == 0x0029E398:  # script_vm_func_0029e398() -> s32
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["vm_ready"])
        elif address in (0x0029A3C4, 0x0029C768, 0x0029D924, 0x0029A03C, 0x0029A020,
                         0x00299B9C, 0x002999E8, 0x00299974, 0x0029960C, 0x002BC200,
                         0x002BF9E8, 0x0029957C, 0x002B8B78, 0x0029E5C8):
            entry["args"] = [r0]
        elif address in (0x0029A384, 0x0029A368, 0x002A7AA0):
            entry["args"] = [hex(r0)]
        elif address == 0x0029F260:  # camp_func_0029f260(slot) -> 1
            entry["args"] = [hex(r0)]
            uc.reg_write(arm.UC_ARM_REG_R0, 1)
        elif address == 0x0029F248:  # camp_func_0029f248(slot) -> 2
            entry["args"] = [hex(r0)]
            uc.reg_write(arm.UC_ARM_REG_R0, 2)
        elif address == 0x0029F278:  # camp_func_0029f278(slot, arg)
            entry["args"] = [hex(r0), r1]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["f9278_ret"])
        elif address in (0x0029A320, 0x002998D8):  # (idx, id)
            entry["args"] = [r0, r1]
        elif address == 0x0029A2D0:  # (path, 7) -> model
            entry["args"] = [self._read_cstr(r0), r1]
            uc.reg_write(arm.UC_ARM_REG_R0, MODEL_ADDR)
        elif address == 0x002AE16C:  # (model) -> ready
            entry["args"] = [hex(r0)]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["model_ready"])
        elif address in (0x002A06C8, 0x00299E60, 0x00299410):  # (ptr, arg)
            entry["args"] = [hex(r0), r1]
        elif address == 0x0029A2B0:  # (part, 0, x, y, z)
            s0 = round(bits_f32(uc.reg_read(arm.UC_ARM_REG_S0)), 3)
            s1 = round(bits_f32(uc.reg_read(arm.UC_ARM_REG_S1)), 3)
            s2 = round(bits_f32(uc.reg_read(arm.UC_ARM_REG_S2)), 3)
            entry["args"] = [hex(r0), r1, s0, s1, s2]
        elif address == 0x0029A25C:  # ui_func_0029a25c()
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["ui_ready"])
        elif address == 0x002BF6D0:  # camp_func_002bf6d0(0x1D, 0x572) -> node
            entry["args"] = [r0, r1]
            uc.reg_write(arm.UC_ARM_REG_R0, NODE_ADDR)
        elif address == 0x0029F878:  # (slot, node, buf, a3, a4, a5, &flag14, a7, a8)
            a4 = self._stack_arg(0)
            a5 = self._stack_arg(1)
            flag_ptr = self._stack_arg(2)
            a7 = self._stack_arg(3)
            a8 = self._stack_arg(4)
            uc.mem_write(flag_ptr, bytes([self.case["f9878_flag"] & 0xFF]))
            entry["args"] = [hex(r0), hex(r1), hex(r2), r3, a4, a5, a7, a8]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["f9878_ret"])
        elif address == 0x002C1830:  # (btn, mode)
            entry["args"] = [r0, r1]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["buttons"].get((r0, r1), 0))
        elif address == 0x00299874:  # validate_id(id)
            entry["args"] = [r0]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["validate_id"])
        elif address == 0x0029D8FC:  # ui_func_0029d8fc(touch)
            s = self._s32(r0)
            entry["args"] = [s]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["touch_rets"].get(s, 0))
        elif address == 0x00299558:  # set_list_row(list, row)
            self.list_row = r1
            entry["args"] = [hex(r0), r1]
        elif address == 0x0029EBA8:  # get_list_row(list)
            entry["args"] = [hex(r0)]
            uc.reg_write(arm.UC_ARM_REG_R0, self.list_row)
        elif address == 0x0029EBF8:  # get_count(ptr)
            entry["args"] = [hex(r0)]
            if r0 == WORK_ADDR + 0x34:
                uc.reg_write(arm.UC_ARM_REG_R0, self.case["list_count"])
            elif (r0 - (WORK_ADDR + 0x2A4)) % 0x64 == 0:
                idx = (r0 - (WORK_ADDR + 0x2A4)) // 0x64
                uc.reg_write(arm.UC_ARM_REG_R0, self.case["sub_counts"].get(idx, 0))
            elif (r0 - (WORK_ADDR + 0x36C)) % 0x64 == 0:
                idx = (r0 - (WORK_ADDR + 0x36C)) // 0x64
                uc.reg_write(arm.UC_ARM_REG_R0, self.case["sub_counts_alt"].get(idx, 0))
            else:
                uc.reg_write(arm.UC_ARM_REG_R0, 0)
        elif address == 0x002994B4:  # (field98, current) -> new_cmd
            entry["args"] = [self._s32(r0), r1]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["new_cmd"])
        elif address in (0x0029E63C, 0x0029F10C, 0x0029E8E8):
            entry["args"] = [r0, r1]
        elif address == 0x002B8CCC:
            uc.reg_write(arm.UC_ARM_REG_R0, 0x5A)
        elif address == 0x002BDAC0:
            entry["args"] = [hex(r0), r1, r2]
        elif address == 0x002C0BA8:  # Flag_CheckEventBit(bit)
            entry["args"] = [r0]
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["event_bit"])
        elif address == 0x0029933C:  # tail call
            entry["tail"] = True

        self.log.append(entry)
        uc.reg_write(arm.UC_ARM_REG_PC, lr)

    def run(self) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN_ADDR, timeout=2_000_000, count=200_000)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"error": str(exc), "pc": hex(self.uc.reg_read(arm.UC_ARM_REG_PC))}

        gp_ok = (
            (self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF) == SP_INIT
            and all(
                (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{i}")) & 0xFFFFFFFF) == 0xA0000000 + i
                for i in range(4, 12)
            )
        )
        work_mem = bytes(self.uc.mem_read(WORK_ADDR, WORK_SIZE))
        table_mem = bytes(self.uc.mem_read(TABLE_ADDR, 16))
        pc = self.uc.reg_read(arm.UC_ARM_REG_PC) & 0xFFFFFFFF
        return {
            "stopped": self.stopped or (pc == RETURN_ADDR),
            "fault": self.fault,
            "abi_preserved": gp_ok,
            "work_mem": work_mem,
            "table_mem": table_mem,
            "log": self.log,
        }


def compare_outputs(orig: dict, cand: dict) -> tuple[bool, str | None]:
    if not (orig["stopped"] and cand["stopped"]):
        return False, "execution did not stop cleanly"
    if orig["fault"] is not None or cand["fault"] is not None:
        return False, f"fault orig={orig['fault']} cand={cand['fault']}"
    if not cand["abi_preserved"]:
        return False, "ABI (r4..r11, sp) not preserved"
    if orig["work_mem"] != cand["work_mem"]:
        for off in range(0, len(orig["work_mem"]), 4):
            if orig["work_mem"][off : off + 4] != cand["work_mem"][off : off + 4]:
                return (
                    False,
                    f"work_mem mismatch at +0x{off:x}: {orig['work_mem'][off:off+4].hex()} != {cand['work_mem'][off:off+4].hex()}",
                )
    if orig["table_mem"] != cand["table_mem"]:
        return False, f"table_mem mismatch {orig['table_mem'].hex()} != {cand['table_mem'].hex()}"
    if orig["log"] != cand["log"]:
        for idx, (o_e, c_e) in enumerate(zip(orig["log"], cand["log"])):
            if o_e != c_e:
                return False, f"callee log[{idx}] mismatch: {o_e} != {c_e}"
        return False, f"callee log length mismatch {len(orig['log'])} != {len(cand['log'])}"
    return True, None


def build_cases() -> list[tuple[str, dict]]:
    return [
        ("state0_early_camp_busy", make_case_data(command=0x11, state=0, camp_busy=1)),
        ("state0_early_vm_zero", make_case_data(command=0x11, state=0, camp_busy=0, vm_ready=0)),
        ("state0_cmd_0x14_init", make_case_data(command=0x14, state=0, selected_id=333)),
        ("state0_cmd_0x15_init", make_case_data(command=0x15, state=0, selected_id=444)),
        ("state1_model_hide_wait", make_case_data(command=0x14, state=1, model_ready=1, part_0c=-1, ui_ready=0)),
        ("state1_advance_uses_slot", make_case_data(command=0x14, state=1, model_ready=1, part_0c=0, ui_ready=1)),
        ("state2_cmd_0x16", make_case_data(command=0x16, state=2)),
        ("state2_cmd_0x11_no_slot", make_case_data(command=0x11, state=2)),
        (
            "state3_field24_commit_and_confirm_changed",
            make_case_data(
                command=0x14,
                state=3,
                field_024=0x29,
                selected_id=555,
                buttons={(0, 1): 1},
                validate_id=1,
            ),
        ),
        (
            "state3_confirm_invalid_id",
            make_case_data(command=0x12, state=3, buttons={(0, 1): 1}, validate_id=0),
        ),
        (
            "state3_cancel_b",
            make_case_data(command=0x13, state=3, buttons={(1, 1): 1}),
        ),
        (
            "state3_scan_down_event_bit_off",
            make_case_data(
                command=0x16,
                state=3,
                buttons={(8, 0): 1},
                event_bit=0,
                list_row=2,
                list_count=3,
                sub_counts_alt={0: 0, 1: 1, 2: 0},
                new_cmd=0x14,
            ),
        ),
        (
            "state3_scan_up_cmd_0x16_diff",
            make_case_data(
                command=0x16,
                state=3,
                buttons={(7, 0): 1},
                event_bit=1,
                list_row=0,
                list_count=3,
                sub_counts={0: 0, 1: 1, 2: 0},
                selected_id=777,
                new_cmd=0x12,
            ),
        ),
        (
            "state3_sort_menu_0x14",
            make_case_data(command=0x14, state=3, buttons={(9, 1): 1}),
        ),
        ("state4_exit_tail_call", make_case_data(command=0x14, state=4, ui_ready=1)),
        ("state_default_noop", make_case_data(command=0x11, state=5)),
    ]


def run_differential(image: bytes, code_pair: tuple[bytes, bytes]) -> dict:
    cases_out = []
    first_failure = None
    for name, case in build_cases():
        orig = Harness(image, None, case).run()
        cand = Harness(image, code_pair, case).run()
        passed, reason = compare_outputs(orig, cand)
        rec = {
            "name": name,
            "passed": passed,
            "abi_preserved": cand["abi_preserved"],
            "orig_calls": len(orig["log"]),
            "cand_calls": len(cand["log"]),
        }
        if not passed and first_failure is None:
            first_failure = {
                "case": name,
                "reason": reason,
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
    m1_target = "command = engine_002994b4(work->field_098, current);"
    assert m1_target in src_text
    m1 = src_text.replace(m1_target, "engine_002994b4(work->field_098, current);", 1)

    m2_target = "work->field_020 = 6;"
    assert m2_target in src_text
    m2 = src_text.replace(m2_target, "work->field_020 = 5;", 1)

    m3_target = "engine_0029a2b0(part, 0, 0.0f, -10000.0f, 0.0f);"
    assert m3_target in src_text
    m3 = src_text.replace(m3_target, "engine_0029a2b0(part, 0, 0.0f, -5000.0f, 0.0f);", 1)

    return [
        ("mutant_ignore_94b4_return", m1),
        ("mutant_wrong_state4_field20", m2),
        ("mutant_wrong_hide_y", m3),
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

    src_path = ROOT / "experiments/semantic_equivalence/h18_0018844c_candidate.cpp"
    code_pair, meta = compile_candidate(out_dir, src_path, "candidate")
    diff = run_differential(image, code_pair)

    src_text = src_path.read_text(encoding="utf-8")
    neg_controls = []
    for m_name, m_text in make_mutants(src_text):
        m_src = out_dir / f"{m_name}.cpp"
        m_src.write_text(m_text, encoding="utf-8")
        m_code_pair, _ = compile_candidate(out_dir, m_src, m_name)
        m_diff = run_differential(image, m_code_pair)
        neg_controls.append({
            "name": m_name,
            "detected": not m_diff["passed"],
            "first_failure_case": (m_diff["first_failure"] or {}).get("case"),
        })

    report = {
        "symbol": "engine_func_0018844c",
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
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for engine_func_0018844c (0x0018844C)."
    )
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument(
        "--output", "--output-dir", dest="output_dir", type=Path, default=ROOT / "build/h18_0018844c"
    )
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(args.image, args.output_dir, overwrite=args.overwrite)
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
