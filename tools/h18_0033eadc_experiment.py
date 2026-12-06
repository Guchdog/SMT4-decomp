#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for EnemyDraw_func_0033eadc (0x0033EADC)."""
from __future__ import annotations

import argparse
import hashlib
import json
import math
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

FUNC = 0x0033EADC
FUNC_END = 0x0033F3AC
FUNC_SIZE = FUNC_END - FUNC  # 2256 bytes
REFERENCE_SHA256 = "25c68a2de3a059994ae61f5cfbc2419bea121e1444d62ae01231864fc6890f9d"
ENTRY_BYTES = bytes.fromhex("f04f2de900a0a0e30090a0e110b39fe5")

TEXT = 0x00100000
TEXT_SIZE = 0x00420000
INJECT = 0x01000000
INJECT_SIZE = 0x00020000
RODATA = INJECT + 0x10000
RETURN_ADDR = INJECT + 0x8000

DATA = 0x02000000
DATA_SIZE = 0x00040000
STACK = 0x08000000
STACK_SIZE = 0x00004000
SP_INIT = STACK + 0x2000

WORK_ADDR = DATA + 0x00000
HEADER_ADDR = DATA + 0x00100
MODELS_ADDR = DATA + 0x00200
SIZE_RECORDS_ADDR = DATA + 0x00400
UNITS_ADDR = DATA + 0x00800
INDEX_ARRAY_ADDR = DATA + 0x01000
ENTRIES_ADDR = DATA + 0x01400
HEAP_ADDR = DATA + 0x04000

GLOBAL_ADDR = 0x00433D98
FLAGS_ADDR = 0x00476634
MATRIX_ADDR = 0x004EFD6C

CALLEE_NAMES = {
    0x002B8B44: "Battle_GetDrawMode",
    0x001A0EA4: "Battle_GetEnemyCount",
    0x002B8ADC: "Battle_IsUiHidden",
    0x002B8A80: "Battle_IsCampActive",
    0x002B89FC: "Battle_IsScriptActive",
    0x002B89D4: "ScriptVm_IsTalkActive",
    0x002B89A0: "Camp_IsMenuActive",
    0x002C54F0: "AsdMem_AllocAlign",
    0x002C00D4: "Gpu_CheckDrawFlag",
    0x002C00B4: "Battle_LoadMatrix",
    0x0023E4E4: "Matrix_Translate",
    0x00292C7C: "Matrix_FromEuler",
    0x002A5078: "Matrix_Multiply",
    0x0015F6D4: "Matrix_AddTranslation",
    0x002AD6D8: "Matrix_TransformPoint",
    0x002C5FA4: "UiGpu_SetRenderMode",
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
    source = source or ROOT / "experiments/semantic_equivalence/h18_0033eadc_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_0033eadc_candidate", INJECT, RODATA)
    validate_candidate(code)
    return (code, rodata), {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def make_unit(
    *,
    x: float = 10.0,
    y: float = 20.0,
    width: float = 32.0,
    height: float = 48.0,
    uv_x: float = 4.0,
    uv_y: float = 8.0,
    uv_width: float = 16.0,
    uv_height: float = 24.0,
    field_20: int = 0,
    field_22: int = 100,
    field_23: int = 80,
    model_index: int = 0,
    flag_25: int = 0,
    mode_26: int = 0,
    flags_27: int = 0,
) -> bytes:
    return struct.pack(
        "<ffffffffHBBBBBB",
        x, y, width, height,
        uv_x, uv_y, uv_width, uv_height,
        field_20, field_22, field_23, model_index, flag_25, mode_26, flags_27,
    )


def make_case_data(
    *,
    field_08: int = 1,
    field_0c: int = 2,
    header_12: int = 10,
    header_14: int = 20,
    header_16: int = 5,
    global_04: float = 3.5,
    global_0c: float = -12.25,
    global_10: float = 0.5,
    draw_flags: int = 0,
    check_draw_flag: int = 1,
    draw_mode: int = 0,
    enemy_count: int = 4,
    ui_hidden: int = 0,
    camp_active: int = 0,
    script_active: int = 0,
    talk_active: int = 0,
    menu_active: int = 0,
    model_sizes: tuple[tuple[int, int], ...] = ((128, 64), (256, 128)),
    index_pairs: tuple[tuple[int, int], ...] = ((0, 1),),
    entries: tuple[tuple[int, int, float, float], ...] = ((0, 0x1111, 2.0, 3.0),),
    units: tuple[bytes, ...] = (),
) -> dict:
    data = bytearray(DATA_SIZE)

    work_off = WORK_ADDR - DATA
    struct.pack_into("<II", data, work_off + 0x08, field_08, field_0c)
    struct.pack_into(
        "<IIIII",
        data,
        work_off + 0x10,
        HEADER_ADDR,
        MODELS_ADDR,
        UNITS_ADDR,
        INDEX_ARRAY_ADDR,
        ENTRIES_ADDR,
    )
    struct.pack_into("<IIII", data, work_off + 0x2C, 0, 0, 0xCAFEBABE, 0xDEADBEEF)

    hdr_off = HEADER_ADDR - DATA
    struct.pack_into("<H", data, hdr_off + 0x0C, len(entries))
    struct.pack_into("<hhh", data, hdr_off + 0x12, header_12, header_14, header_16)

    for idx, (mw, mh) in enumerate(model_sizes):
        sr_addr = SIZE_RECORDS_ADDR + idx * 0x20
        sr_off = sr_addr - DATA
        struct.pack_into("<ii", data, sr_off + 0x14, mw, mh)
        m_off = MODELS_ADDR - DATA + idx * 0x20
        struct.pack_into("<I", data, m_off + 0x18, sr_addr)

    for idx, (start_u, sub_cnt) in enumerate(index_pairs):
        struct.pack_into("<HH", data, INDEX_ARRAY_ADDR - DATA + idx * 4, start_u, sub_cnt)

    for idx, (e_idx, e_f04, off_x, off_y) in enumerate(entries):
        e_off = ENTRIES_ADDR - DATA + idx * 0x18
        struct.pack_into("<IIff", data, e_off, e_idx, e_f04, off_x, off_y)

    if not units:
        units = (make_unit(),)
    for idx, u_bytes in enumerate(units):
        assert len(u_bytes) == 0x28
        u_off = UNITS_ADDR - DATA + idx * 0x28
        data[u_off : u_off + 0x28] = u_bytes

    total_records = sum(index_pairs[e[0]][1] for e in entries)
    return {
        "data": bytes(data),
        "count": len(entries),
        "total_records": total_records,
        "global_04": global_04,
        "global_0c": global_0c,
        "global_10": global_10,
        "draw_flags": draw_flags,
        "check_draw_flag": check_draw_flag,
        "draw_mode": draw_mode,
        "enemy_count": enemy_count,
        "ui_hidden": ui_hidden,
        "camp_active": camp_active,
        "script_active": script_active,
        "talk_active": talk_active,
        "menu_active": menu_active,
    }


def _f32(val: int) -> float:
    return struct.unpack("<f", struct.pack("<I", val & 0xFFFFFFFF))[0]


def _u32(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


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
            GLOBAL_ADDR,
            struct.pack(
                "<IfIff",
                0,
                case["global_04"],
                0,
                case["global_0c"],
                case["global_10"],
            ),
        )
        self.uc.mem_write(FLAGS_ADDR, struct.pack("<I", case["draw_flags"]))
        self.uc.mem_write(MATRIX_ADDR, b"\x00" * 64)

        if code_pair is not None:
            code, rodata = code_pair
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.heap_cursor = HEAP_ADDR
        self.log: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, WORK_ADDR)
        for i in range(4, 12):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), 0xA0000000 + i)
        for i in range(8, 16):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_D{i}"), 0xB000000000000000 + i)
        self.uc.reg_write(arm.UC_ARM_REG_SP, SP_INIT)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN_ADDR)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._invalid)

    def _invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _r(self, idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{idx}")) & 0xFFFFFFFF

    def _read_f32s(self, addr: int, count: int) -> list[float]:
        return list(struct.unpack(f"<{count}f", bytes(self.uc.mem_read(addr, count * 4))))

    def _write_f32s(self, addr: int, vals: list[float]) -> None:
        self.uc.mem_write(addr, struct.pack(f"<{len(vals)}f", *vals))

    def _code(self, uc, address, size, _):
        if address == RETURN_ADDR:
            self.stopped = True
            uc.emu_stop()
            return
        if address not in ALL_CALLEES:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        sp = uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF
        lr = uc.reg_read(arm.UC_ARM_REG_LR) & 0xFFFFFFFF
        entry: dict = {"fn": CALLEE_NAMES[address]}
        res: int | None = None

        if address == 0x002B8B44:
            res = self.case["draw_mode"]
        elif address == 0x001A0EA4:
            entry["args"] = [r0]
            res = self.case["enemy_count"]
        elif address == 0x002B8ADC:
            res = self.case["ui_hidden"]
        elif address == 0x002B8A80:
            res = self.case["camp_active"]
        elif address == 0x002B89FC:
            res = self.case["script_active"]
        elif address == 0x002B89D4:
            res = self.case["talk_active"]
        elif address == 0x002B89A0:
            res = self.case["menu_active"]
        elif address == 0x002C54F0:
            arg4 = struct.unpack("<I", bytes(uc.mem_read(sp, 4)))[0]
            entry["args"] = [r0, r1, r2, r3, arg4]
            align = max(16, r0, r1)
            self.heap_cursor = (self.heap_cursor + align - 1) & ~(align - 1)
            res = self.heap_cursor
            self.heap_cursor += max(16, r3)
        elif address == 0x002C00D4:
            res = self.case["check_draw_flag"]
            if res != 0:
                cur = struct.unpack("<I", bytes(uc.mem_read(r0, 4)))[0]
                uc.mem_write(r0, struct.pack("<I", cur | 1))
        elif address == 0x002C00B4:
            uc.mem_write(r0, bytes(uc.mem_read(r1, 48)))
        elif address in (0x0023E4E4, 0x0015F6D4):
            vec = self._read_f32s(r1, 3)
            mat = self._read_f32s(r2, 12)
            mat[3] = _f32(_u32(mat[3] + vec[0]))
            mat[7] = _f32(_u32(mat[7] + vec[1]))
            mat[11] = _f32(_u32(mat[11] + vec[2]))
            self._write_f32s(r0, mat)
            entry["vec"] = [_u32(v) for v in vec]
        elif address == 0x00292C7C:
            sx = _f32(uc.reg_read(arm.UC_ARM_REG_S0))
            sy = _f32(uc.reg_read(arm.UC_ARM_REG_S1))
            sz = _f32(uc.reg_read(arm.UC_ARM_REG_S2))
            entry["args"] = [r1, _u32(sx), _u32(sy), _u32(sz)]
            cx, s_x = math.cos(sx * 0.017453292), math.sin(sx * 0.017453292)
            cz, s_z = math.cos(sz * 0.017453292), math.sin(sz * 0.017453292)
            mat = [
                cz, -s_z * cx, s_z * s_x, 0.0,
                s_z, cz * cx, -cz * s_x, 0.0,
                0.0, s_x, cx, 0.0,
            ]
            self._write_f32s(r0, [_f32(_u32(v)) for v in mat])
        elif address == 0x002A5078:
            a = self._read_f32s(r1, 12)
            b = self._read_f32s(r2, 12)
            out = [0.0] * 12
            for row in range(3):
                for col in range(4):
                    acc = a[row * 4 + 3] if col == 3 else 0.0
                    for k in range(3):
                        acc = _f32(_u32(acc + _f32(_u32(a[row * 4 + k] * b[k * 4 + col]))))
                    out[row * 4 + col] = acc
            self._write_f32s(r0, out)
        elif address == 0x002AD6D8:
            mat = self._read_f32s(r1, 12)
            pt = self._read_f32s(r2, 3)
            out = []
            for row in range(3):
                acc = mat[row * 4 + 3]
                for k in range(3):
                    acc = _f32(_u32(acc + _f32(_u32(mat[row * 4 + k] * pt[k]))))
                out.append(acc)
            self._write_f32s(r0, out)
        elif address == 0x002C5FA4:
            entry["args"] = [r0, r1, r2]
            res = 0x05000000 | ((r0 & 0xFF) << 16) | ((r1 & 0xFF) << 8) | (r2 & 0xFF)

        if res is not None:
            uc.reg_write(arm.UC_ARM_REG_R0, res & 0xFFFFFFFF)
        self.log.append(entry)
        uc.reg_write(arm.UC_ARM_REG_PC, lr)

    def run(self, max_steps: int = 80000) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN_ADDR, count=max_steps)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"error": str(exc)}

        gpr_ok = (
            self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF == SP_INIT
            and all(
                (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{i}")) & 0xFFFFFFFF) == 0xA0000000 + i
                for i in range(4, 12)
            )
        )
        vfp_ok = all(
            (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_D{i}")) & 0xFFFFFFFFFFFFFFFF)
            == 0xB000000000000000 + i
            for i in range(8, 16)
        )
        abi_ok = gpr_ok and vfp_ok

        work_tail = bytes(self.uc.mem_read(WORK_ADDR + 0x2C, 16))
        records_ptr, counters_ptr, max_c8, max_c6 = struct.unpack("<IIII", work_tail)
        records_len = self.case["total_records"] * 0x58
        counters_len = self.case["count"] * 0x0C
        records_bytes = bytes(self.uc.mem_read(records_ptr, records_len)) if records_ptr and records_len else b""
        counters_bytes = bytes(self.uc.mem_read(counters_ptr, counters_len)) if counters_ptr and counters_len else b""
        g_matrix_bytes = bytes(self.uc.mem_read(MATRIX_ADDR, 48))

        pc = self.uc.reg_read(arm.UC_ARM_REG_PC) & 0xFFFFFFFF
        stopped = self.stopped or (pc == RETURN_ADDR)
        return {
            "stopped": stopped,
            "fault": self.fault,
            "abi_preserved": abi_ok,
            "records_ptr": records_ptr,
            "counters_ptr": counters_ptr,
            "max_counter_8": max_c8,
            "max_counter_6": max_c6,
            "records_bytes": records_bytes,
            "counters_bytes": counters_bytes,
            "g_matrix_hex": g_matrix_bytes.hex(),
            "log": self.log,
        }


def compare_records(orig_bytes: bytes, cand_bytes: bytes, total_records: int) -> tuple[bool, float]:
    if len(orig_bytes) != len(cand_bytes):
        return False, float("inf")
    max_abs_diff = 0.0
    for i in range(total_records):
        off = i * 0x58
        orig_floats = struct.unpack_from("<21f", orig_bytes, off)
        cand_floats = struct.unpack_from("<21f", cand_bytes, off)
        for a, b in zip(orig_floats, cand_floats):
            if math.isnan(a) or math.isnan(b):
                return False, float("inf")
            diff = abs(a - b)
            if diff > max_abs_diff:
                max_abs_diff = diff
            if not math.isclose(a, b, rel_tol=1e-6, abs_tol=1e-6):
                return False, max_abs_diff
        orig_prim = struct.unpack_from("<I", orig_bytes, off + 0x54)[0]
        cand_prim = struct.unpack_from("<I", cand_bytes, off + 0x54)[0]
        if orig_prim != cand_prim:
            return False, max_abs_diff
    return True, max_abs_diff


def build_cases() -> list[tuple[str, dict]]:
    return [
        (
            "single_enemy_default_scale_50",
            make_case_data(
                field_08=1,
                global_10=0.25,
                index_pairs=((0, 1),),
                entries=((0, 0x101, 1.5, -2.5),),
                units=(make_unit(x=10.0, y=20.0, width=32.0, height=48.0, field_23=50, mode_26=0),),
            ),
        ),
        (
            "single_enemy_count_scale_0c",
            make_case_data(
                field_08=0x0C,
                field_0c=3,
                enemy_count=5,
                global_10=0.0,
                index_pairs=((0, 1),),
                entries=((0, 0x202, -4.0, 6.0),),
                units=(make_unit(x=-5.0, y=12.0, width=40.0, height=60.0, field_23=25, mode_26=1),),
            ),
        ),
        (
            "multi_enemy_multi_unit_rot_billboard",
            make_case_data(
                field_08=2,
                global_10=2.0,
                header_12=16,
                header_14=100,
                header_16=40,
                index_pairs=((0, 2), (2, 1), (3, 3)),
                entries=(
                    (0, 0x11, 2.0, 3.0),
                    (1, 0x22, -1.0, 4.0),
                    (2, 0x33, 5.5, -2.0),
                ),
                units=(
                    make_unit(x=10.0, y=20.0, width=30.0, height=40.0, field_20=90, flag_25=1, mode_26=0),
                    make_unit(x=15.0, y=25.0, width=20.0, height=50.0, field_20=45, flag_25=0, mode_26=1),
                    make_unit(x=0.0, y=10.0, width=64.0, height=64.0, field_20=180, flag_25=1, mode_26=2),
                    make_unit(x=30.0, y=40.0, width=16.0, height=32.0, field_20=0, flag_25=1, mode_26=3),
                    make_unit(x=50.0, y=60.0, width=24.0, height=24.0, field_20=270, flag_25=1, mode_26=0),
                    make_unit(x=70.0, y=80.0, width=48.0, height=16.0, field_20=120, flag_25=0, mode_26=2),
                ),
            ),
        ),
        (
            "alpha_bias_uv_flip_and_modes",
            make_case_data(
                global_10=4.0,
                draw_mode=1,
                talk_active=0,
                menu_active=1,
                index_pairs=((0, 2), (2, 2)),
                entries=((0, 0xAA, 0.0, 0.0), (1, 0xBB, 8.0, -8.0)),
                units=(
                    make_unit(uv_x=8.0, uv_y=16.0, uv_width=32.0, uv_height=16.0, model_index=0, mode_26=0, flags_27=1),
                    make_unit(uv_x=12.0, uv_y=20.0, uv_width=64.0, uv_height=32.0, model_index=1, mode_26=1, flags_27=2),
                    make_unit(uv_x=4.0, uv_y=4.0, uv_width=16.0, uv_height=16.0, model_index=0, mode_26=2, flags_27=3),
                    make_unit(uv_x=0.0, uv_y=0.0, uv_width=8.0, uv_height=8.0, model_index=1, mode_26=4, flags_27=0),
                ),
            ),
        ),
        (
            "even_enemies_and_zero_subcount",
            make_case_data(
                global_10=1.5,
                draw_flags=1,
                index_pairs=((0, 0), (0, 2)),
                entries=((0, 0x55, 1.0, 1.0), (1, 0x66, 2.0, 2.0)),
                units=(
                    make_unit(x=1.0, y=2.0, width=10.0, height=20.0, flag_25=0, mode_26=3),
                    make_unit(x=3.0, y=4.0, width=12.0, height=24.0, flag_25=1, mode_26=2),
                ),
            ),
        ),
    ]


def run_differential(image: bytes, code_pair: tuple[bytes, bytes]) -> dict:
    cases_out = []
    first_failure = None
    for name, case in build_cases():
        orig = Harness(image, None, case).run()
        cand = Harness(image, code_pair, case).run()
        vfp_ok, max_float_diff = compare_records(
            orig["records_bytes"], cand["records_bytes"], case["total_records"]
        )
        passed = (
            orig["stopped"]
            and cand["stopped"]
            and orig["fault"] is None
            and cand["fault"] is None
            and cand["abi_preserved"]
            and orig["records_ptr"] == cand["records_ptr"]
            and orig["counters_ptr"] == cand["counters_ptr"]
            and orig["max_counter_6"] == cand["max_counter_6"]
            and orig["max_counter_8"] == cand["max_counter_8"]
            and orig["counters_bytes"] == cand["counters_bytes"]
            and orig["g_matrix_hex"] == cand["g_matrix_hex"]
            and orig["log"] == cand["log"]
            and vfp_ok
        )
        rec = {
            "name": name,
            "passed": passed,
            "abi_preserved": cand["abi_preserved"],
            "vfp_parity": vfp_ok,
            "max_float_diff": max_float_diff,
            "orig_calls": len(orig["log"]),
            "cand_calls": len(cand["log"]),
            "max_counter_6": cand["max_counter_6"],
            "max_counter_8": cand["max_counter_8"],
        }
        if not passed and first_failure is None:
            first_failure = {
                "case": name,
                "orig": {k: v for k, v in orig.items() if k not in ("log", "records_bytes", "counters_bytes")},
                "cand": {k: v for k, v in cand.items() if k not in ("log", "records_bytes", "counters_bytes")},
                "vfp_parity": vfp_ok,
                "max_float_diff": max_float_diff,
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
    m1_target = "scale = 50.0f;"
    assert m1_target in src_text
    m1 = src_text.replace(m1_target, "scale = 75.0f;", 1)

    m2_target = "EnemyDrawUnit* unit = &work->units[unit_slot];"
    assert m2_target in src_text
    m2 = src_text.replace(m2_target, "EnemyDrawUnit* unit = &work->units[entry_idx];", 1)

    m3_target = "offset[0] = -(unit->x + 0.5f * unit->width);"
    assert m3_target in src_text
    m3 = src_text.replace(m3_target, "offset[0] = 0.5f * unit->width - unit->x;", 1)

    return [
        ("mutant_wrong_scale_75", m1),
        ("mutant_fixed_unit_index", m2),
        ("mutant_wrong_vnmls_sign", m3),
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

    src_path = ROOT / "experiments/semantic_equivalence/h18_0033eadc_candidate.cpp"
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
        "symbol": "EnemyDraw_func_0033eadc",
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
        description="Offline Unicorn ARMv6K differential runner for EnemyDraw_func_0033eadc (0x0033EADC)."
    )
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument("--output", "--output-dir", dest="output_dir", type=Path, default=ROOT / "build/h18_0033eadc")
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(args.image, args.output_dir, overwrite=args.overwrite)
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
