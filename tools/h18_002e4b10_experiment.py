#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for engine_func_002e4b10 (0x002E4B10)."""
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

FUNC = 0x002E4B10
FUNC_END = 0x002E5B24
FUNC_SIZE = FUNC_END - FUNC  # 4116 bytes
RODATA_TABLE_ADDR = 0x0047361C
REFERENCE_SHA256 = "21269e9941894f03d262f4532268377855d517e947595aefe21d66e9de690a4a"
ENTRY_BYTES = bytes.fromhex("f04f2de91c4080e20090a0e1108b2ded")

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

OWNER_ADDR = DATA + 0x0000
INSTANCES_ADDR = DATA + 0x0100
PARTS_ADDR = DATA + 0x0400
SOURCE_ADDR = DATA + 0x0800

GLOBAL_RENDER_STATE = 0x004EA81C
RENDER_STATE_SIZE = 0x180
GLOBAL_TRAIL_SCRATCH_A = 0x00472530

CALLEE_NAMES = {
    0x002A2F1C: "UiPart_GetSceneMatrix",
    0x0024BA44: "engine_func_0024ba44",
    0x0024B9D0: "func_0024b9d0",
    0x002486EC: "func_002486ec",
    0x0024B874: "ui_func_0024b874",
    0x0024AFEC: "func_0024afec",
    0x00269CB8: "ui_func_00269cb8",
    0x002B73A4: "ui_func_002b73a4",
    0x002B740C: "ui_func_002b740c",
    0x0024B990: "engine_func_0024b990",
    0x002C6C10: "ui_func_002c6c10",
    0x0024B804: "func_0024b804",
}
ALL_CALLEES = set(CALLEE_NAMES.keys())

RAND_FLOAT_SEQ = [0.25, 0.75, 0.125, 0.625, 0.375, 0.875, 0.5, 0.0625]
RAND_U32_SEQ = [0x12345679, 0x2345678A, 0x3456789B, 0x456789AC]


def f32_bits(val: float) -> int:
    return struct.unpack("<I", struct.pack("<f", val))[0]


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
    source = source or ROOT / "experiments/semantic_equivalence/h18_002e4b10_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_002e4b10_candidate", INJECT, RODATA)
    validate_candidate(code)
    return (code, rodata), {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def make_case_data(
    *,
    count: int = 1,
    limit: int = 1,
    owner_time: float = 0.0,
    field_20: int = 10,
    field_24: int = 1,
    field_28: float = 0.0,
    field_6c: float = 0.25,
    field_98: float = 0.5,
    field_9c: int = 0,
    field_b8: int = 10,
    field_bd: int = 0,
    field_c8: int = 30,
    field_cc: float = 2.0,
    field_d0: float = 0.4,
    field_d4: int = 70,
    field_d8: float = 1.5,
    field_dc: float = 0.2,
    field_e0: int = 45,
    field_e4: float = 3.0,
    field_e8: float = 0.5,
    field_ec: float = 0.2,
    field_f0: float = 12.0,
    field_f4: float = 0.25,
    field_f8: float = 0.5,
    bezier: tuple[float, float, float] = (1.0, 2.0, 3.0),
    end_pos: tuple[float, float, float] = (10.0, 20.0, 30.0),
    radius: float = 2.5,
    height: float = 1.25,
    lives: tuple[int, ...] = (2,),
    progresses: tuple[float, ...] = (0.0,),
    speed_a: float = 1.5,
    speed_b: float = 20.0,
    scale: float = 4.0,
    step_ret: int = 1,
) -> dict:
    data = bytearray(DATA_SIZE)

    owner_off = OWNER_ADDR - DATA
    struct.pack_into("<i", data, owner_off + 0x04, count)
    struct.pack_into("<i", data, owner_off + 0x10, limit)
    struct.pack_into("<f", data, owner_off + 0x14, owner_time)
    struct.pack_into("<III", data, owner_off + 0x18, INSTANCES_ADDR, PARTS_ADDR, SOURCE_ADDR)

    src_off = SOURCE_ADDR - DATA
    struct.pack_into("<4f", data, src_off + 0x10, 0.0, 0.0, 0.0, 1.0)
    struct.pack_into("<IIf", data, src_off + 0x20, field_20, field_24, field_28)
    struct.pack_into("<f", data, src_off + 0x6C, field_6C := field_6c)
    _ = field_6C
    struct.pack_into("<f", data, src_off + 0x98, field_98)
    data[src_off + 0x9C] = field_9c & 0xFF
    struct.pack_into("<i", data, src_off + 0xB8, field_b8)
    data[src_off + 0xBD] = field_bd & 0xFF
    struct.pack_into("<h", data, src_off + 0xC8, field_c8)
    struct.pack_into("<ff", data, src_off + 0xCC, field_cc, field_d0)
    struct.pack_into("<h", data, src_off + 0xD4, field_d4)
    struct.pack_into("<ff", data, src_off + 0xD8, field_d8, field_dc)
    struct.pack_into("<h", data, src_off + 0xE0, field_e0)
    struct.pack_into("<ffffff", data, src_off + 0xE4, field_e4, field_e8, field_ec, field_f0, field_f4, field_f8)
    struct.pack_into("<3f", data, src_off + 0xFC, *bezier)
    struct.pack_into("<3f", data, src_off + 0x108, *end_pos)
    struct.pack_into("<ff", data, src_off + 0x11C, radius, height)

    for i in range(count):
        inst_off = INSTANCES_ADDR - DATA + i * 0x28
        life = lives[i] if i < len(lives) else lives[0]
        struct.pack_into("<4f", data, inst_off + 0x00, 0.5 + i, 1.5 + i, 2.5 + i, 1.0)
        struct.pack_into("<i", data, inst_off + 0x10, life)
        struct.pack_into("<fff", data, inst_off + 0x14, 1.0, 2.0, 3.0)

        part_off = PARTS_ADDR - DATA + i * 0x4C
        prog = progresses[i] if i < len(progresses) else progresses[0]
        struct.pack_into("<6f", data, part_off + 0x00, 2.0, 4.0, 6.0, 8.0, 10.0, 12.0)
        struct.pack_into("<3f", data, part_off + 0x24, 0.5, -0.5, 1.0)
        struct.pack_into("<4f", data, part_off + 0x30, speed_a, speed_b, scale, prog)
        struct.pack_into("<3f", data, part_off + 0x40, 1.25, 0.5, 0.75)

    return {"data": bytes(data), "count": count, "step_ret": step_ret}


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
        self.uc.mem_write(GLOBAL_RENDER_STATE, b"\x00" * RENDER_STATE_SIZE)

        if code_pair is not None:
            code, rodata = code_pair
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.rand_f_idx = 0
        self.rand_u_idx = 0
        self.log: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, OWNER_ADDR)
        for i in range(4, 12):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), 0xA0000000 + i)
        for s_idx in range(16, 32):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_S{s_idx}"), 0x5A000000 + s_idx)
        self.uc.reg_write(arm.UC_ARM_REG_SP, SP_INIT)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN_ADDR)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._invalid)

    def _invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _r(self, idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{idx}")) & 0xFFFFFFFF

    def _s0(self) -> float:
        return bits_f32(self.uc.reg_read(arm.UC_ARM_REG_S0))

    def _set_s0(self, val: float) -> None:
        self.uc.reg_write(arm.UC_ARM_REG_S0, f32_bits(val))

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

        if address == 0x002A2F1C:  # UiPart_GetSceneMatrix
            vx, vy, vz, vw = struct.unpack("<4f", uc.mem_read(GLOBAL_RENDER_STATE + 0x100, 16))
            mat = (
                1.0, 0.1, 0.0, 0.0,
                -0.1, 1.0, 0.0, 0.0,
                0.0, 0.0, 1.0, 0.0,
                vx * 0.5, vy * 0.5, vz * 0.5, vw,
            )
            uc.mem_write(GLOBAL_RENDER_STATE + 0x140, struct.pack("<16f", *mat))
            entry["vec"] = [round(vx, 5), round(vy, 5), round(vz, 5), round(vw, 5)]
        elif address == 0x0024BA44:  # rand_float
            val = RAND_FLOAT_SEQ[self.rand_f_idx % len(RAND_FLOAT_SEQ)]
            self.rand_f_idx += 1
            self._set_s0(val)
            entry["ret"] = val
        elif address == 0x0024B9D0:  # on_expire
            entry["args"] = [hex(r0), hex(r1)]
        elif address == 0x002486EC:  # build_rot_matrix(axis, angle)
            angle = self._s0()
            ax, ay, az, aw = struct.unpack("<4f", uc.mem_read(r0, 16))
            c = math.cos(angle)
            s = math.sin(angle)
            mat = (
                c, s, 0.0, 0.0,
                -s, c, 0.0, 0.0,
                0.0, 0.0, 1.0, 0.0,
                0.0, 0.0, 0.0, 1.0,
            )
            uc.mem_write(GLOBAL_RENDER_STATE + 0x140, struct.pack("<16f", *mat))
            uc.mem_write(r0, struct.pack("<4f", ax + s * 0.25, ay + c * 0.25, az, aw))
            entry["angle"] = round(angle, 5)
        elif address == 0x0024B874:  # post_update(inst, src, life, saved)
            uc.mem_write(r0 + 0x18, struct.pack("<ff", 2.0, 3.0))
            entry["args"] = [hex(r0), hex(r1), r2]
        elif address == 0x0024AFEC:  # live_commit
            entry["args"] = [hex(r0), hex(r1)]
        elif address == 0x00269CB8:  # get_step
            uc.reg_write(arm.UC_ARM_REG_R0, self.case["step_ret"] & 0xFFFFFFFF)
        elif address == 0x002B73A4:  # sin
            arg = self._s0()
            self._set_s0(math.sin(arg))
        elif address == 0x002B740C:  # cos
            arg = self._s0()
            self._set_s0(math.cos(arg))
        elif address == 0x0024B990:  # rand_u32
            val = RAND_U32_SEQ[self.rand_u_idx % len(RAND_U32_SEQ)]
            self.rand_u_idx += 1
            uc.reg_write(arm.UC_ARM_REG_R0, val)
            entry["ret"] = val
        elif address == 0x002C6C10:  # uidivmod
            den = r1 if r1 != 0 else 1
            uc.reg_write(arm.UC_ARM_REG_R0, (r0 // den) & 0xFFFFFFFF)
            uc.reg_write(arm.UC_ARM_REG_R1, (r0 % den) & 0xFFFFFFFF)
            entry["args"] = [r0, den]
        elif address == 0x0024B804:  # spawn_commit
            entry["args"] = [hex(r0), hex(r1)]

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
        vfp_ok = all(
            (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_S{s_idx}")) & 0xFFFFFFFF)
            == 0x5A000000 + s_idx
            for s_idx in range(16, 32)
        )
        abi_ok = gp_ok and vfp_ok

        owner_time = struct.unpack_from("<f", self.uc.mem_read(OWNER_ADDR + 0x14, 4))[0]
        count = self.case["count"]
        inst_mem = bytes(self.uc.mem_read(INSTANCES_ADDR, max(1, count) * 0x28))
        part_mem = bytes(self.uc.mem_read(PARTS_ADDR, max(1, count) * 0x4C))
        rs_mem = bytes(self.uc.mem_read(GLOBAL_RENDER_STATE + 0x100, 0x80))
        pc = self.uc.reg_read(arm.UC_ARM_REG_PC) & 0xFFFFFFFF
        return {
            "stopped": self.stopped or (pc == RETURN_ADDR),
            "fault": self.fault,
            "abi_preserved": abi_ok,
            "gp_preserved": gp_ok,
            "vfp_preserved": vfp_ok,
            "owner_time": owner_time,
            "inst_mem": inst_mem,
            "part_mem": part_mem,
            "rs_mem": rs_mem,
            "log": self.log,
        }


def float_buffers_close(a: bytes, b: bytes, tol: float = 1e-4) -> tuple[bool, str | None]:
    if len(a) != len(b):
        return False, f"length mismatch {len(a)} != {len(b)}"
    for off in range(0, len(a), 4):
        wa = struct.unpack_from("<I", a, off)[0]
        wb = struct.unpack_from("<I", b, off)[0]
        if wa == wb:
            continue
        fa = struct.unpack_from("<f", a, off)[0]
        fb = struct.unpack_from("<f", b, off)[0]
        if math.isnan(fa) or math.isnan(fb) or abs(fa - fb) > tol:
            return False, f"off=0x{off:x}: orig={fa} (0x{wa:08x}) cand={fb} (0x{wb:08x})"
    return True, None


def compare_outputs(orig: dict, cand: dict, count: int) -> tuple[bool, str | None]:
    if not (orig["stopped"] and cand["stopped"]):
        return False, "execution did not stop cleanly"
    if orig["fault"] is not None or cand["fault"] is not None:
        return False, f"fault orig={orig['fault']} cand={cand['fault']}"
    if not cand["abi_preserved"]:
        return False, f"ABI not preserved gp={cand['gp_preserved']} vfp={cand['vfp_preserved']}"
    if abs(orig["owner_time"] - cand["owner_time"]) > 1e-5:
        return False, f"owner_time mismatch {orig['owner_time']} != {cand['owner_time']}"

    # Compare instances (life at +0x10 is integer; rest are floats)
    for idx in range(count):
        base = idx * 0x28
        o_life = struct.unpack_from("<i", orig["inst_mem"], base + 0x10)[0]
        c_life = struct.unpack_from("<i", cand["inst_mem"], base + 0x10)[0]
        if o_life != c_life:
            return False, f"inst[{idx}].life mismatch {o_life} != {c_life}"
        ok, msg = float_buffers_close(
            orig["inst_mem"][base : base + 0x10] + orig["inst_mem"][base + 0x14 : base + 0x28],
            cand["inst_mem"][base : base + 0x10] + cand["inst_mem"][base + 0x14 : base + 0x28],
        )
        if not ok:
            return False, f"inst[{idx}] {msg}"

    ok, msg = float_buffers_close(orig["part_mem"], cand["part_mem"])
    if not ok:
        return False, f"parts {msg}"

    # Compare render state vector/color/matrix (+0x100..+0x120, +0x140..+0x180)
    ok, msg = float_buffers_close(orig["rs_mem"][:0x20], cand["rs_mem"][:0x20])
    if not ok:
        return False, f"rs.vector/color {msg}"
    ok, msg = float_buffers_close(orig["rs_mem"][0x40:], cand["rs_mem"][0x40:])
    if not ok:
        return False, f"rs.matrix {msg}"

    if orig["log"] != cand["log"]:
        return False, f"callee log mismatch len {len(orig['log'])} != {len(cand['log'])}"
    return True, None


def build_cases() -> list[tuple[str, dict]]:
    return [
        ("early_return_field_b8_zero", make_case_data(field_b8=0)),
        ("live_no_rot_b_zero", make_case_data(lives=(2,), speed_a=0.0, field_ec=0.0)),
        ("live_with_rot_b_nonzero", make_case_data(lives=(3,), speed_a=1.5, field_ec=0.2)),
        ("live_progress_clamp", make_case_data(lives=(5,), progresses=(0.95,), speed_b=1.0, field_f8=0.1)),
        ("expire_to_dead_field20_zero", make_case_data(lives=(10,), field_b8=10, field_20=0)),
        ("dead_life_minus_two_skipped", make_case_data(lives=(-2,))),
        ("spawn_no_frame_skipped", make_case_data(lives=(-1,), field_24=0, field_28=0.0)),
        ("spawn_mode0_no_interpolate", make_case_data(lives=(-1,), field_9c=0, field_24=2)),
        ("spawn_mode1_odd_tick_negate", make_case_data(lives=(-1,), field_9c=1, field_24=8, field_28=0.3)),
        ("spawn_mode2_zero_angles", make_case_data(lives=(-1,), field_9c=2, field_24=2, field_28=0.0)),
        ("spawn_interpolate_full", make_case_data(lives=(-1,), limit=0, field_bd=1, field_28=0.0)),
        (
            "multi_instance_mixed_states",
            make_case_data(count=3, lives=(-2, -1, 2), progresses=(0.0, 0.0, 0.2), field_20=1, limit=5, field_24=2),
        ),
    ]


def run_differential(image: bytes, code_pair: tuple[bytes, bytes]) -> dict:
    cases_out = []
    first_failure = None
    for name, case in build_cases():
        orig = Harness(image, None, case).run()
        cand = Harness(image, code_pair, case).run()
        passed, reason = compare_outputs(orig, cand, case["count"])
        rec = {
            "name": name,
            "passed": passed,
            "abi_preserved": cand["abi_preserved"],
            "gp_preserved": cand["gp_preserved"],
            "vfp_preserved": cand["vfp_preserved"],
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
    m1_target = "part->angle_scale = 1.0f;"
    assert m1_target in src_text
    m1 = src_text.replace(m1_target, "part->angle_scale = 0.0f;", 1)

    m2_target = "f32 t = a * 0.001f;"
    assert m2_target in src_text
    m2 = src_text.replace(m2_target, "f32 t = a * 0.002f;", 1)

    return [
        ("mutant_wrong_mode2_angle_scale", m1),
        ("mutant_wrong_time_scale", m2),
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
    rodata_entry = struct.unpack_from("<I", image, RODATA_TABLE_ADDR - TEXT)[0]
    assert rodata_entry == FUNC, f"rodata {RODATA_TABLE_ADDR:#x} = {rodata_entry:#x} != {FUNC:#x}"

    src_path = ROOT / "experiments/semantic_equivalence/h18_002e4b10_candidate.cpp"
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
        "symbol": "engine_func_002e4b10",
        "address": hex(FUNC),
        "original_size": FUNC_SIZE,
        "rodata_table": hex(RODATA_TABLE_ADDR),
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
        description="Offline Unicorn ARMv6K differential runner for engine_func_002e4b10 (0x002E4B10)."
    )
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument(
        "--output", "--output-dir", dest="output_dir", type=Path, default=ROOT / "build/h18_002e4b10"
    )
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(args.image, args.output_dir, overwrite=args.overwrite)
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
