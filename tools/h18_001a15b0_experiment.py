#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x001A15B0 (Result_DrawUp)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
from dataclasses import dataclass
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_001a15b0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-001a15b0/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x001A15B0
FUNC_END = 0x001A1954
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 932 bytes

G_RESULT_MANAGER_ADDR = 0x0044DC20
G_ASD_GPU_STATE_PTR_ADDR = 0x0044EA00

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
SLOT_124C_CB_ADDR = INJECT_ADDR + 0x8000
SLOT_12AC_CB_ADDR = INJECT_ADDR + 0x8010
RETURN_ADDR = INJECT_ADDR + 0xF000

STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000
WORK_ADDR = DATA_ADDR + 0x00000000
WORK_SIZE = 0x4000
GPU_STATE_ADDR = DATA_ADDR + 0x00010000
GPU_STATE_SIZE = 0x2000
SLOT_124C_OFFSET = 0x124C
SLOT_12AC_OFFSET = 0x12AC
SLOT_STRUCT_SIZE = 0x20

SCRIPT_VM_00296CBC = 0x00296CBC
UI_002C3BA8 = 0x002C3BA8
UI_002C5F7C = 0x002C5F7C
BATTLE_002C5FA4 = 0x002C5FA4
UI_002BF460 = 0x002BF460
UI_002BF710 = 0x002BF710
UI_002BEF7C = 0x002BEF7C
SHOP_002BEF70 = 0x002BEF70
UI_SHOP_INVENTORY_CATALOG = 0x003B35A8
UI_002C1B64 = 0x002C1B64
UI_002C1ABC = 0x002C1ABC

ARM_CALLEE_NAMES = {
    SCRIPT_VM_00296CBC: "script_vm_func_00296cbc",
    UI_002C3BA8: "ui_func_002c3ba8",
    UI_002C5F7C: "ui_func_002c5f7c",
    BATTLE_002C5FA4: "battle_func_002c5fa4",
    UI_002BF460: "ui_func_002bf460",
    UI_002BF710: "ui_func_002bf710",
    UI_002BEF7C: "ui_func_002bef7c",
    SHOP_002BEF70: "shop_func_002bef70",
    UI_SHOP_INVENTORY_CATALOG: "Ui_ShopInventoryCatalog",
    UI_002C1B64: "ui_func_002c1b64",
    UI_002C1ABC: "ui_func_002c1abc",
    SLOT_124C_CB_ADDR: "slot_124c_cb",
    SLOT_12AC_CB_ADDR: "slot_12ac_cb",
}

CALLEE_REGS = [
    A.UC_ARM_REG_R4,
    A.UC_ARM_REG_R5,
    A.UC_ARM_REG_R6,
    A.UC_ARM_REG_R7,
    A.UC_ARM_REG_R8,
    A.UC_ARM_REG_R9,
    A.UC_ARM_REG_R10,
    A.UC_ARM_REG_R11,
]
CALLEE_SENTINELS = [0x44440004 + i * 0x01010101 for i in range(8)]
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9]
VFP_CALLEE_SENTINELS = [0x1122334455667788, 0x99AABBCCDDEEFF00]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    arg0: int
    work_valid: bool
    vm_ready: int
    state: int
    sub_mode: int
    flag_7c6: int
    step_counter: int
    alpha_75c: float
    slot_124c_init_val: int
    slot_124c_dirty: int
    slot_12ac_init_val: int
    slot_12ac_dirty: int
    mode_1_ret: int
    mode_6_1_ret: int
    mode_6_7_ret: int
    slot_20_a: int
    slot_20_b: int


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
    rodata = bytearray(b"".join(rodata_chunks))

    symtab = next(s for s in sections if s[1] == 2)
    strtab = sections[symtab[6]]
    str_data = data[strtab[4] : strtab[4] + strtab[5]]

    def sym_info(sym_idx: int) -> tuple[str, int, int]:
        off = symtab[4] + sym_idx * 16
        st_name, st_value, _st_size, _st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, off
        )
        end = str_data.find(b"\x00", st_name)
        return str_data[st_name:end].decode("ascii", errors="replace"), st_value, st_shndx

    symbols = extract_elf_functions_detailed(obj_path)
    if symbol not in symbols:
        raise ValueError(f"candidate symbol missing: {symbol}")
    code_bytes, _ = symbols[symbol]
    mutable = bytearray(code_bytes)

    def apply_relocs(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
        for i in range(rel_sec[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_sec[4] + i * 8)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            s_name, s_val, s_shndx = sym_info(r_sym)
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
                off = base_off + r_off
                orig = struct.unpack_from("<I", buf, off)[0]
                struct.pack_into("<I", buf, off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_relocs(rel_text, mutable, 0)

    for s in sections:
        name = sh_name(s[0])
        if name.startswith(".rel.rodata"):
            target_sec = s[7]
            if target_sec in rodata_map:
                apply_relocs(s, rodata, rodata_map[target_sec])

    return bytes(mutable), bytes(rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_001a15b0_candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp) / "candidate.o"
        res = compile_tu_armv6k(source, obj, repo_root=ROOT)
        if res.returncode != 0:
            raise RuntimeError(f"ARMv6K compilation failed:\n{res.stdout}\n{res.stderr}")
        code, rodata = extract_rodata_and_apply_relocs(obj, symbol, INJECT_ADDR, RODATA_ADDR)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
        }
        return code, rodata, meta


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    scenario: Scenario,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_end = max(CODE_BASE + len(image), MIN_CODE_MAP_END)
    code_size = ((code_end - CODE_BASE + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(SLOT_124C_CB_ADDR, BX_LR_ARM)
    uc.mem_write(SLOT_12AC_CB_ADDR, BX_LR_ARM)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    work_ptr = WORK_ADDR if scenario.work_valid else 0
    uc.mem_write(G_RESULT_MANAGER_ADDR, struct.pack("<I", work_ptr))
    uc.mem_write(G_ASD_GPU_STATE_PTR_ADDR, struct.pack("<I", GPU_STATE_ADDR))

    if scenario.work_valid:
        uc.mem_write(WORK_ADDR + 0x75C, struct.pack("<f", scenario.alpha_75c))
        uc.mem_write(WORK_ADDR + 0x7C6, struct.pack("<b", scenario.flag_7c6))
        uc.mem_write(WORK_ADDR + 0x352C, struct.pack("<i", scenario.state))
        uc.mem_write(WORK_ADDR + 0x3534, struct.pack("<i", scenario.sub_mode))
        uc.mem_write(WORK_ADDR + 0x3544, struct.pack("<i", scenario.step_counter))

    slot_124c_addr = GPU_STATE_ADDR + SLOT_124C_OFFSET
    uc.mem_write(
        slot_124c_addr,
        struct.pack(
            "<IIIIIIBBBB I",
            0,
            0,
            scenario.slot_124c_init_val & 0xFFFFFFFF,
            0,
            0,
            0,
            scenario.slot_124c_dirty & 0xFF,
            0,
            0,
            0,
            SLOT_124C_CB_ADDR,
        ),
    )

    slot_12ac_addr = GPU_STATE_ADDR + SLOT_12AC_OFFSET
    uc.mem_write(
        slot_12ac_addr,
        struct.pack(
            "<IIIIIIBBBB I",
            0,
            0,
            scenario.slot_12ac_init_val & 0xFFFFFFFF,
            0,
            0,
            0,
            scenario.slot_12ac_dirty & 0xFF,
            0,
            0,
            0,
            SLOT_12AC_CB_ADDR,
        ),
    )

    for addr in ARM_CALLEE_NAMES:
        if addr < INJECT_ADDR:
            uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        if address == SCRIPT_VM_00296CBC:
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.vm_ready & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": scenario.vm_ready & 0xFFFFFFFF})
        elif address in (UI_002C3BA8, UI_002C1B64, UI_002C1ABC):
            trace.append({"name": name, "args": [r0]})
        elif address == UI_002C5F7C:
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.mode_1_ret & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0, r1], "ret": scenario.mode_1_ret & 0xFFFFFFFF})
        elif address == BATTLE_002C5FA4:
            ret = scenario.mode_6_1_ret if r1 == 1 else scenario.mode_6_7_ret
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0, r1, r2], "ret": ret & 0xFFFFFFFF})
        elif address == UI_002BF460:
            s0, s1 = struct.unpack("<iI", bytes(uc_inst.mem_read(sp, 8)))
            trace.append({"name": name, "args": [r0, r1, r2, r3, s0, s1]})
        elif address == UI_002BF710:
            s0_bits = uc_inst.reg_read(A.UC_ARM_REG_S0) & 0xFFFFFFFF
            trace.append({"name": name, "s0_hex": f"0x{s0_bits:08x}"})
        elif address == UI_002BEF7C:
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.slot_20_a & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": scenario.slot_20_a & 0xFFFFFFFF})
        elif address == SHOP_002BEF70:
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.slot_20_b & 0xFFFFFFFF)
            trace.append({"name": name, "args": [r0], "ret": scenario.slot_20_b & 0xFFFFFFFF})
        elif address == UI_SHOP_INVENTORY_CATALOG:
            trace.append({"name": name, "args": [r0, r1, r2]})
        elif address in (SLOT_124C_CB_ADDR, SLOT_12AC_CB_ADDR):
            trace.append({"name": name, "args": [r0]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, scenario.arg0 & 0xFFFFFFFF)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    r0_ret = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    d8_d9 = [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    slot_124c_bytes = bytes(uc.mem_read(slot_124c_addr, SLOT_STRUCT_SIZE))
    slot_12ac_bytes = bytes(uc.mem_read(slot_12ac_addr, SLOT_STRUCT_SIZE))

    return {
        "r0": r0_ret,
        "r4_r11": r4_r11,
        "d8_d9": d8_d9,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "slot_124c_bytes": slot_124c_bytes,
        "slot_12ac_bytes": slot_12ac_bytes,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d9"] == b["d8_d9"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["slot_124c_bytes"] == b["slot_124c_bytes"]
        and a["slot_12ac_bytes"] == b["slot_12ac_bytes"]
    )


def _make_scenario(
    label: str,
    *,
    arg0: int = 0xDEADBEEF,
    work_valid: bool = True,
    vm_ready: int = 1,
    state: int = 0,
    sub_mode: int = 0,
    flag_7c6: int = 0,
    step_counter: int = 0,
    alpha_75c: float = 0.5,
    slot_124c_init_val: int = 0x100,
    slot_124c_dirty: int = 0,
    slot_12ac_init_val: int = 0x200,
    slot_12ac_dirty: int = 0,
    mode_1_ret: int = 0x101,
    mode_6_1_ret: int = 0x201,
    mode_6_7_ret: int = 0x207,
    slot_20_a: int = 0x11112222,
    slot_20_b: int = 0x33334444,
) -> Scenario:
    return Scenario(
        label=label,
        arg0=arg0,
        work_valid=work_valid,
        vm_ready=vm_ready,
        state=state,
        sub_mode=sub_mode,
        flag_7c6=flag_7c6,
        step_counter=step_counter,
        alpha_75c=alpha_75c,
        slot_124c_init_val=slot_124c_init_val,
        slot_124c_dirty=slot_124c_dirty,
        slot_12ac_init_val=slot_12ac_init_val,
        slot_12ac_dirty=slot_12ac_dirty,
        mode_1_ret=mode_1_ret,
        mode_6_1_ret=mode_6_1_ret,
        mode_6_7_ret=mode_6_7_ret,
        slot_20_a=slot_20_a,
        slot_20_b=slot_20_b,
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        _make_scenario("work_null", work_valid=False),
        _make_scenario("vm_not_ready", vm_ready=0),
        _make_scenario("state_0_idle", state=0),
        _make_scenario("state_5_catalog", state=5),
        _make_scenario("state_9_early_ret", state=9),
        _make_scenario(
            "state_12_sub5_step0_slide",
            state=0x0C,
            sub_mode=5,
            flag_7c6=0,
            step_counter=0,
        ),
        _make_scenario(
            "state_12_sub5_step8_clamped",
            state=0x0C,
            sub_mode=5,
            flag_7c6=0,
            step_counter=8,
        ),
        _make_scenario(
            "state_12_sub5_step9_fade",
            state=0x0C,
            sub_mode=5,
            flag_7c6=0,
            step_counter=9,
            alpha_75c=0.375,
        ),
        _make_scenario(
            "state_12_sub5_step16_alpha_only",
            state=0x0C,
            sub_mode=5,
            flag_7c6=0,
            step_counter=16,
            alpha_75c=0.75,
        ),
        _make_scenario(
            "state_12_sub5_flag_nz",
            state=0x0C,
            sub_mode=5,
            flag_7c6=-1,
            step_counter=9,
        ),
        _make_scenario(
            "state_12_sub4_skip",
            state=0x0C,
            sub_mode=4,
            flag_7c6=0,
            step_counter=9,
        ),
        _make_scenario(
            "dirty_slot_same_val",
            state=5,
            slot_124c_init_val=0x101,
            slot_124c_dirty=1,
            slot_12ac_init_val=0x207,
            slot_12ac_dirty=1,
            mode_1_ret=0x101,
            mode_6_7_ret=0x207,
        ),
    ]
    for idx in range(extra_cases):
        scenarios.append(
            _make_scenario(
                f"random_{idx}",
                arg0=rng.randint(0, 0xFFFFFFFF),
                work_valid=True,
                vm_ready=1,
                state=rng.choice([0, 1, 5, 8, 9, 0x0C]),
                sub_mode=rng.choice([4, 5]),
                flag_7c6=rng.choice([0, 0, -1, 1]),
                step_counter=rng.randint(0, 20),
                alpha_75c=rng.uniform(0.0, 1.0),
                slot_124c_dirty=rng.randint(0, 1),
                slot_12ac_dirty=rng.randint(0, 1),
                mode_1_ret=rng.randint(0, 0xFFF),
                mode_6_1_ret=rng.randint(0, 0xFFF),
                mode_6_7_ret=rng.randint(0, 0xFFF),
                slot_20_a=rng.randint(0, 0xFFFFFFFF),
                slot_20_b=rng.randint(0, 0xFFFFFFFF),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 4,
    overwrite: bool = False,
) -> dict[str, Any]:
    report_path = output / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"Output already exists (use --overwrite): {report_path}")
    output.mkdir(parents=True, exist_ok=True)

    image = image_path.read_bytes()
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(f"pinned image hash mismatch: {actual_sha} != {REFERENCE_SHA256}")

    cand_code, cand_rodata, meta = compile_candidate()
    rng = random.Random(seed)
    scenarios = build_test_scenarios(rng, cases)
    by_label = {s.label: s for s in scenarios}
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r0"] == 0
            and cand["r0"] == 0
            and orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d9"] == VFP_CALLEE_SENTINELS
            and cand["d8_d9"] == VFP_CALLEE_SENTINELS
            and orig["sp"] == SP_INIT
            and cand["sp"] == SP_INIT
            and orig["pc"] == RETURN_ADDR
            and cand["pc"] == RETURN_ADDR
        )
        parity_ok = states_equal(orig, cand)
        passed = abi_ok and parity_ok

        direct_results.append(
            {
                "case": i,
                "label": scenario.label,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_sub_mode_check",
            "work->sub_mode == 5",
            "work->sub_mode == 4",
            by_label["state_12_sub5_step0_slide"],
        ),
        (
            "wrong_step_limit",
            "work->step_counter < 0x10",
            "work->step_counter < 0x08",
            by_label["state_12_sub5_step9_fade"],
        ),
        (
            "wrong_y_clamp",
            "if (y < -240) {\n                y = -240;\n            }",
            "if (y < -210) {\n                y = -210;\n            }",
            by_label["state_12_sub5_step9_fade"],
        ),
        (
            "wrong_alpha_threshold",
            "if (work->step_counter > 8)",
            "if (work->step_counter > 9)",
            by_label["state_12_sub5_step9_fade"],
        ),
        (
            "wrong_state_exit",
            "if (state >= 9)",
            "if (state >= 10)",
            by_label["state_9_early_ret"],
        ),
        (
            "skip_final_flush",
            "call_ui_002c1abc(get_gpu_state());",
            "(void)get_gpu_state();",
            by_label["state_0_idle"],
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_scenario in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_scenario)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
            controls.append({"name": name, "detected": not states_equal(orig_ref, m_res)})

    all_passed = all(x["passed"] for x in direct_results) and all(
        x["detected"] for x in controls
    )
    report = {
        "schema": 1,
        "address": hex(FUNC_ADDR),
        "orig_size_bytes": ORIG_SIZE,
        "seed": seed,
        "reference_sha256": REFERENCE_SHA256,
        **meta,
        "passed": all_passed,
        "direct": {
            "passed": all(x["passed"] for x in direct_results),
            "cases": len(direct_results),
            "results": direct_results,
        },
        "negative_controls": controls,
        "caller": {
            "status": "not_run",
            "reason": "Registered as task callback for Result DrawUpLeft (tag 0x80) and Result DrawUpRight (tag 0xDE) in Result_Init (0x0029BD8C); task_ctx in r0 is ignored and r0=0 is returned on all exit paths.",
        },
        "limitations": [
            "All 11 direct callees and both RenderStateSlot indirect callbacks (offsets +0x124C and +0x12AC on g_AsdGpuState) are stubbed with deterministic return values and full argument/VFP tracing.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument(
        "--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT
    )
    parser.add_argument("--seed", type=int, default=18)
    parser.add_argument("--cases", type=int, default=4)
    parser.add_argument("--overwrite", action="store_true")
    args = parser.parse_args()

    result = run(
        args.image,
        args.output,
        seed=args.seed,
        cases=args.cases,
        overwrite=args.overwrite,
    )
    print(
        json.dumps(
            {
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "report": str(args.output / "report.json"),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
