#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential experiment for engine_func_001aba94 (0x001ABA94)."""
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

FUNC = 0x001ABA94
FUNC_END = 0x001ACCD4
FUNC_SIZE = FUNC_END - FUNC  # 4672 bytes
REFERENCE_SHA256 = "11ae50c5c0f8832db6ae068b995bb852927fe1d2688512aadf9e84e8c09886b6"
ENTRY_BYTES = bytes.fromhex("f04f2de90a8b2ded9cd04de21d5c04eb")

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

ENGINE_ADDR = DATA + 0x0000
ENGINE_SIZE = 0x0E00

GLOBAL_MAZE_GEN_WORK = 0x004BCE8C
MAZE_GEN_WORK_SIZE = 0x884
GLOBAL_MAP_RUNTIME_STATE = 0x0049F91C
MAP_RUNTIME_STATE_SIZE = 0x3E4

CALLEE_NAMES = {
    0x002C2B1C: "UiEngine_GetContext",
    0x002C0BCC: "Random_Range",
    0x002C0BA8: "Flag_CheckEventBit",
    0x002857E4: "script_vm_func_002857e4",
    0x00316E2C: "engine_func_00316e2c",
    0x00285560: "engine_func_00285560",
    0x0028550C: "script_vm_func_0028550c",
    0x002854EC: "script_vm_func_002854ec",
    0x002BE7FC: "UiText_Format",
    0x0029BDDC: "engine_func_0029bddc",
    0x002A06C8: "engine_func_002a06c8",
    0x0028549C: "engine_func_0028549c",
    0x002CE434: "engine_func_002ce434",
    0x00284C14: "engine_func_00284c14",
    0x002E0200: "engine_func_002e0200",
    0x002E294C: "engine_func_002e294c",
    0x00284AA8: "script_vm_func_00284aa8",
}
ALL_CALLEES = set(CALLEE_NAMES.keys())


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
    source = source or ROOT / "experiments/semantic_equivalence/h18_001aba94_candidate.cpp"
    obj = out / f"{name}.o"
    result = compile_tu_armv6k(source, obj, ROOT)
    if result.returncode:
        raise RuntimeError(result.stderr or "ARMv6K compilation failed")
    code, rodata = extract_rodata_and_apply_relocs(obj, "h18_001aba94_candidate", INJECT, RODATA)
    validate_candidate(code)
    return (code, rodata), {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
    }


def make_case_data(
    *,
    map_id: int = 0,
    ready_flag: int = 0,
    requested_size: int = -1,
    width: int = 7,
    height: int = 7,
    cursor_x: int = 1,
    cursor_y: int = 1,
    carved: int = 0,
    rng_seed: int = 0x13572468,
    event_bits: dict[int, int] | None = None,
    prepopulate_ready: bool = False,
) -> dict:
    engine = bytearray(ENGINE_SIZE)
    struct.pack_into("<b", engine, 0x791, requested_size)
    struct.pack_into("<b", engine, 0xDD0, width)
    struct.pack_into("<b", engine, 0xDD1, height)
    struct.pack_into("<b", engine, 0xDD2, cursor_x)
    struct.pack_into("<b", engine, 0xDD3, cursor_y)
    struct.pack_into("<b", engine, 0xDD4, carved)

    if prepopulate_ready:
        for row in range(1, height - 1):
            for col in range(1, width - 1):
                off = 0x3C + (row * 15 + col) * 8
                engine[off + 0] = 2 if (row % 2 == 1 or col % 2 == 1) else 1
                engine[off + 5] = 0x10 if (row + col) % 2 == 0 else 0x20
        engine[0xDD5] = 1
        struct.pack_into("<b", engine, 0xDD6, 3)
        struct.pack_into("<b", engine, 0xDD7, 3)
        struct.pack_into("<H", engine, 0xDB0, 0x1C3)

    return {
        "engine": bytes(engine),
        "map_id": map_id,
        "ready_flag": ready_flag,
        "rng_seed": rng_seed,
        "event_bits": dict(event_bits or {}),
    }


class Harness:
    def __init__(self, image: bytes, code_pair: tuple[bytes, bytes] | None, case: dict):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        self.uc.mem_write(ENGINE_ADDR, case["engine"])
        self.uc.mem_write(GLOBAL_MAZE_GEN_WORK, b"\x00" * MAZE_GEN_WORK_SIZE)
        self.uc.mem_write(GLOBAL_MAP_RUNTIME_STATE, b"\x00" * MAP_RUNTIME_STATE_SIZE)

        if code_pair is not None:
            code, rodata = code_pair
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.case = case
        self.rng_state = case["rng_seed"] & 0xFFFFFFFF
        self.next_model_id = 1
        self.next_clone_id = 1
        self.log: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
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

    def _s(self, idx: int) -> float:
        return bits_f32(self.uc.reg_read(getattr(arm, f"UC_ARM_REG_S{idx}")))

    def _read_cstr(self, addr: int, max_len: int = 128) -> str:
        raw = bytes(self.uc.mem_read(addr, max_len))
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

        if address == 0x002C2B1C:  # UiEngine_GetContext
            uc.reg_write(arm.UC_ARM_REG_R0, ENGINE_ADDR)
        elif address == 0x002C0BCC:  # Random_Range
            if r0 == 0:
                ret = 0
            else:
                self.rng_state = (self.rng_state * 1664525 + 1013904223) & 0xFFFFFFFF
                ret = self.rng_state % (r0 + 1)
            entry["max"] = r0
            entry["ret"] = ret
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
        elif address == 0x002C0BA8:  # Flag_CheckEventBit
            ret = int(self.case["event_bits"].get(r0, 0))
            entry["bit"] = hex(r0)
            entry["ret"] = ret
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
        elif address == 0x002857E4:  # script_vm_func_002857e4
            ret = self.case["map_id"]
            entry["ret"] = ret
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
        elif address == 0x00316E2C:  # engine_func_00316e2c
            ret = self.case["ready_flag"]
            entry["ret"] = ret
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
        elif address == 0x00285560:  # engine_func_00285560
            entry["mode"] = r0
            if r0 == 1:
                uc.mem_write(ENGINE_ADDR + 0x3C, b"\x00" * (15 * 15 * 8))
                uc.mem_write(ENGINE_ADDR + 0xDD4, b"\x00")
                w = struct.unpack_from("<b", uc.mem_read(ENGINE_ADDR + 0xDD0, 1), 0)[0]
                h = struct.unpack_from("<b", uc.mem_read(ENGINE_ADDR + 0xDD1, 1), 0)[0]
                for row in range(max(0, h)):
                    for col in range(max(0, w)):
                        if row == 0 or row == h - 1 or col == 0 or col == w - 1:
                            uc.mem_write(ENGINE_ADDR + 0x3C + (row * 15 + col) * 8, b"\x01")
        elif address == 0x0028550C:  # script_vm_func_0028550c
            sp_now = uc.reg_read(arm.UC_ARM_REG_SP)
            sp0, sp4 = struct.unpack("<II", uc.mem_read(sp_now, 8))
            entry["args"] = [r0, r1, r2, r3, sp0, sp4]
        elif address == 0x002854EC:  # script_vm_func_002854ec
            entry["ready"] = r0
        elif address == 0x002BE7FC:  # UiText_Format
            fmt = self._read_cstr(r1)
            formatted = fmt % r2
            uc.mem_write(r0, formatted.encode("ascii") + b"\x00")
            entry["text"] = formatted
        elif address == 0x0029BDDC:  # engine_func_0029bddc
            path = self._read_cstr(r0)
            handle = 0x30000000 + self.next_model_id * 0x100
            self.next_model_id += 1
            entry["path"] = path
            entry["kind"] = r1
            entry["handle"] = hex(handle)
            uc.reg_write(arm.UC_ARM_REG_R0, handle)
        elif address == 0x002A06C8:  # engine_func_002a06c8
            entry["model"] = hex(r0)
            entry["flag"] = r1
        elif address == 0x0028549C:  # engine_func_0028549c
            handle = 0x31000000 + self.next_clone_id * 0x100
            self.next_clone_id += 1
            entry["model"] = hex(r0)
            entry["flag"] = r1
            entry["clone"] = hex(handle)
            uc.reg_write(arm.UC_ARM_REG_R0, handle)
        elif address == 0x002CE434:  # engine_func_002ce434
            pass
        elif address == 0x00284C14:  # engine_func_00284c14
            entry["arg"] = r0
        elif address == 0x002E0200:  # engine_func_002e0200
            entry["id"] = r0
            entry["pos"] = [round(self._s(0), 3), round(self._s(1), 3), round(self._s(2), 3)]
        elif address == 0x002E294C:  # engine_func_002e294c
            x = round(self._s(0), 3)
            y = round(self._s(1), 3)
            angle = round(self._s(2), 3)
            entry["view"] = [x, y, angle]
            w = struct.unpack_from("<b", uc.mem_read(ENGINE_ADDR + 0xDD0, 1), 0)[0]
            h = struct.unpack_from("<b", uc.mem_read(ENGINE_ADDR + 0xDD1, 1), 0)[0]
            if w > 2 and h > 2:
                flag = 1 if int(angle) == 90 else 0
                uc.mem_write(ENGINE_ADDR + 0x3C + (1 * 15 + 1) * 8 + 6, bytes([flag]))
                uc.mem_write(ENGINE_ADDR + 0x3C + (1 * 15 + 2) * 8 + 6, bytes([flag]))
        elif address == 0x00284AA8:  # script_vm_func_00284aa8
            pass

        self.log.append(entry)
        uc.reg_write(arm.UC_ARM_REG_PC, lr)

    def run(self) -> dict:
        self.uc.emu_start(FUNC, RETURN_ADDR + 4, count=2000000)
        gp_ok = all(
            (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{i}")) & 0xFFFFFFFF) == 0xA0000000 + i
            for i in range(4, 12)
        )
        vfp_ok = all(
            (self.uc.reg_read(getattr(arm, f"UC_ARM_REG_S{i}")) & 0xFFFFFFFF) == 0x5A000000 + i
            for i in range(16, 32)
        )
        sp_ok = (self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF) == SP_INIT
        return {
            "stopped": self.stopped,
            "fault": self.fault,
            "gp_preserved": gp_ok,
            "vfp_preserved": vfp_ok,
            "sp_preserved": sp_ok,
            "abi_preserved": gp_ok and vfp_ok and sp_ok,
            "engine_mem": bytes(self.uc.mem_read(ENGINE_ADDR, ENGINE_SIZE)),
            "work_mem": bytes(self.uc.mem_read(GLOBAL_MAZE_GEN_WORK, MAZE_GEN_WORK_SIZE)),
            "map_runtime_word": struct.unpack_from(
                "<i", self.uc.mem_read(GLOBAL_MAP_RUNTIME_STATE + 8, 4), 0
            )[0],
            "log": self.log,
        }


def compare_outputs(orig: dict, cand: dict) -> tuple[bool, str | None]:
    if not (orig["stopped"] and cand["stopped"]):
        return False, "execution did not stop cleanly"
    if orig["fault"] is not None or cand["fault"] is not None:
        return False, f"fault orig={orig['fault']} cand={cand['fault']}"
    if not cand["abi_preserved"]:
        return (
            False,
            f"ABI not preserved gp={cand['gp_preserved']} vfp={cand['vfp_preserved']} sp={cand['sp_preserved']}",
        )
    if orig["engine_mem"] != cand["engine_mem"]:
        for off in range(len(orig["engine_mem"])):
            if orig["engine_mem"][off] != cand["engine_mem"][off]:
                return (
                    False,
                    f"engine_mem mismatch at +0x{off:x}: orig=0x{orig['engine_mem'][off]:02x} cand=0x{cand['engine_mem'][off]:02x}",
                )
    if orig["work_mem"] != cand["work_mem"]:
        for off in range(len(orig["work_mem"])):
            if orig["work_mem"][off] != cand["work_mem"][off]:
                return (
                    False,
                    f"g_MazeGenWork mismatch at +0x{off:x}: orig=0x{orig['work_mem'][off]:02x} cand=0x{cand['work_mem'][off]:02x}",
                )
    if orig["map_runtime_word"] != cand["map_runtime_word"]:
        return (
            False,
            f"g_MapRuntimeState+8 mismatch: orig={orig['map_runtime_word']} cand={cand['map_runtime_word']}",
        )
    orig_log = [e for e in orig["log"] if e["fn"] != "UiEngine_GetContext"]
    cand_log = [e for e in cand["log"] if e["fn"] != "UiEngine_GetContext"]
    if orig_log != cand_log:
        for idx, (o_ev, c_ev) in enumerate(zip(orig_log, cand_log)):
            if o_ev != c_ev:
                return False, f"callee log mismatch at #{idx}: orig={o_ev} cand={c_ev}"
        return False, f"callee log length mismatch: orig={len(orig_log)} cand={len(cand_log)}"
    return True, None


def build_cases() -> list[tuple[str, dict]]:
    return [
        (
            "map0_ready_skip_carve",
            make_case_data(map_id=0, ready_flag=1, width=7, height=7, prepopulate_ready=True),
        ),
        (
            "map0_random_carve_7x7_bits0",
            make_case_data(map_id=0, ready_flag=0, requested_size=7, rng_seed=0x13572468),
        ),
        (
            "map0_random_carve_9x9_bit648",
            make_case_data(
                map_id=0,
                ready_flag=0,
                requested_size=9,
                rng_seed=0x24681357,
                event_bits={0x648: 1},
            ),
        ),
        (
            "map0_random_carve_9x9_bit6d2",
            make_case_data(
                map_id=0,
                ready_flag=0,
                requested_size=9,
                rng_seed=0x9ABCDEF0,
                event_bits={0x6D2: 1},
            ),
        ),
        (
            "map1_fixed_layout_cancel_override",
            make_case_data(map_id=1, ready_flag=0, requested_size=9),
        ),
        (
            "map5_fixed_layout_optional_bytes",
            make_case_data(map_id=5, ready_flag=0),
        ),
        (
            "map8_special_even_col_markers",
            make_case_data(map_id=8, ready_flag=0, rng_seed=0x55AA3311),
        ),
        (
            "map11_fixed_layout_15x9",
            make_case_data(map_id=11, ready_flag=0),
        ),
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
            "gp_preserved": cand["gp_preserved"],
            "vfp_preserved": cand["vfp_preserved"],
            "sp_preserved": cand["sp_preserved"],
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
    m1_target = '"map/mr01/mr01_%02d.bam"'
    assert m1_target in src_text
    m1 = src_text.replace(m1_target, '"map/mr01/mr01_%03d.bam"', 1)

    m2_target = "col_start = 2;"
    assert m2_target in src_text
    m2 = src_text.replace(m2_target, "col_start = 1;", 1)

    m3_target = "work->type_count[5] = 2;"
    assert m3_target in src_text
    m3 = src_text.replace(m3_target, "work->type_count[5] = 1;", 1)

    return [
        ("mutant_wrong_mr01_path", m1),
        ("mutant_wrong_special_col_start", m2),
        ("mutant_wrong_type5_base", m3),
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

    src_path = ROOT / "experiments/semantic_equivalence/h18_001aba94_candidate.cpp"
    code_pair, meta = compile_candidate(out_dir, src_path, "candidate")
    diff = run_differential(image, code_pair)

    src_text = src_path.read_text(encoding="utf-8")
    neg_controls = []
    for m_name, m_text in make_mutants(src_text):
        m_src = out_dir / f"{m_name}.cpp"
        m_src.write_text(m_text, encoding="utf-8")
        m_code_pair, _ = compile_candidate(out_dir, m_src, m_name)
        m_diff = run_differential(image, m_code_pair)
        neg_controls.append(
            {
                "name": m_name,
                "detected": not m_diff["passed"],
                "first_failure_case": (m_diff["first_failure"] or {}).get("case"),
            }
        )

    report = {
        "symbol": "engine_func_001aba94",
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
        description="Offline Unicorn ARMv6K differential runner for engine_func_001aba94 (0x001ABA94)."
    )
    parser.add_argument("--image", type=Path, default=ROOT / "extracted/exefs/code.bin")
    parser.add_argument(
        "--output",
        "--output-dir",
        dest="output_dir",
        type=Path,
        default=ROOT / "build/h18_001aba94",
    )
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    report = run(args.image, args.output_dir, overwrite=args.overwrite)
    print(json.dumps(report, indent=2))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
