#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00215990 (StatusDown_SetPartyPrompt)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00215990_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00215990/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x00215990
FUNC_END = 0x00215A44
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 180 bytes (includes 4-byte literal pool)

GLOBAL_WORK_PTR_ADDR = 0x0044E190

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00020000
WORK_ADDR = DATA_ADDR + 0x1000
WORK_SIZE = 0x0600
PROMPT_ADDR = DATA_ADDR + 0x2000

STATUS_GET_MAIN_MENU_ID = 0x0029AF30
SOUND_PLAY_SE = 0x002B8B78
UI_LIST_CURSOR_SETUP = 0x0029FAE8

ARM_CALLEE_NAMES = {
    STATUS_GET_MAIN_MENU_ID: "Status_GetMainMenuId",
    SOUND_PLAY_SE: "Sound_PlaySE",
    UI_LIST_CURSOR_SETUP: "UiListCursor_Setup",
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
VFP_CALLEE_REGS = [A.UC_ARM_REG_D8, A.UC_ARM_REG_D9, A.UC_ARM_REG_D10, A.UC_ARM_REG_D11]
VFP_CALLEE_SENTINELS = [
    0x1122334455667788,
    0x99AABBCCDDEEFF00,
    0x0F1E2D3C4B5A6978,
    0x87654321FEDCBA98,
]

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


@dataclass(frozen=True)
class Scenario:
    label: str
    active_sound_id: int
    active_mode: int
    needs_refresh_init: int
    menu_id: int
    field0: int
    field1: int
    field2: int
    field3: int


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
    source: Path = SOURCE, symbol: str = "h18_00215990_candidate"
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
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    uc.mem_write(GLOBAL_WORK_PTR_ADDR, struct.pack("<I", WORK_ADDR))
    uc.mem_write(WORK_ADDR, b"\x5A" * WORK_SIZE)
    uc.mem_write(WORK_ADDR + 0x3FC, struct.pack("<B", scenario.active_mode & 0xFF))
    uc.mem_write(WORK_ADDR + 0x410, struct.pack("<B", scenario.needs_refresh_init & 0xFF))
    uc.mem_write(WORK_ADDR + 0x47E, struct.pack("<h", scenario.active_sound_id))

    uc.mem_write(
        PROMPT_ADDR,
        struct.pack(
            "<IIIHH",
            scenario.field0 & 0xFFFFFFFF,
            scenario.field1 & 0xFFFFFFFF,
            scenario.field2 & 0xFFFFFFFF,
            scenario.field3 & 0xFFFF,
            0xDEAD,
        ),
    )

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        if name == "Status_GetMainMenuId":
            trace.append({"name": name, "args": [], "ret": scenario.menu_id & 0xFFFFFFFF})
            uc_inst.reg_write(A.UC_ARM_REG_R0, scenario.menu_id & 0xFFFFFFFF)
        elif name == "Sound_PlaySE":
            r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
            trace.append({"name": name, "args": [r0]})
        elif name == "UiListCursor_Setup":
            sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
            r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
            r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
            r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
            r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
            arg4, arg5 = struct.unpack("<II", bytes(uc_inst.mem_read(sp, 8)))
            trace.append({"name": name, "args": [r0, r1, r2, r3, arg4, arg5]})

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)
    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    uc.reg_write(A.UC_ARM_REG_R0, PROMPT_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=10000)

    work_after = bytes(uc.mem_read(WORK_ADDR, WORK_SIZE))
    active_sound_after = struct.unpack_from("<h", work_after, 0x47E)[0]
    needs_refresh_after = work_after[0x410]
    prompt_bytes_after = work_after[0x554:0x564]

    return {
        "work_after_sha256": hashlib.sha256(work_after).hexdigest(),
        "active_sound_after": active_sound_after,
        "needs_refresh_after": needs_refresh_after,
        "prompt_bytes_after": prompt_bytes_after.hex(),
        "trace": trace,
        "r4_r11": [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS],
        "d8_d11": [uc.reg_read(reg) & 0xFFFFFFFFFFFFFFFF for reg in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF,
        "pc": uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["work_after_sha256"] == b["work_after_sha256"]
        and a["active_sound_after"] == b["active_sound_after"]
        and a["needs_refresh_after"] == b["needs_refresh_after"]
        and a["prompt_bytes_after"] == b["prompt_bytes_after"]
        and a["trace"] == b["trace"]
        and a["r4_r11"] == b["r4_r11"]
        and a["d8_d11"] == b["d8_d11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
    )


def build_test_scenarios(rng: random.Random, extra_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario("sound_neg_skips_se", -1, 1, 0, 0x0D, 0x11223344, 0x55667788, 0x99AABBCC, 0x1234),
        Scenario("sound_zero_mode_not_1", 0, 0, 0, 0x06, 0x01020304, 0x05060708, 0x090A0B0C, 0x5678),
        Scenario("sound_zero_mode_2", 5, 2, 0, 0x0D, 0xDEADBEEF, 0xCAFEBABE, 0xFEEDFACE, 0x0001),
        Scenario("active_menu_0d_plays_2f", 0, 1, 0, 0x0D, 0x10203040, 0x50607080, 0x90A0B0C0, 0x00FF),
        Scenario("active_menu_06_plays_2f", 42, 1, 0, 0x06, 0xAABBCCDD, 0xEEFF0011, 0x22334455, 0xFFFF),
        Scenario("active_menu_other_plays_1f", 3, 1, 0, 0x01, 0x00000001, 0x00000002, 0x00000003, 0x0004),
    ]
    for i in range(extra_cases):
        scenarios.append(
            Scenario(
                label=f"random_{i}",
                active_sound_id=rng.choice([-100, -1, 0, 1, 7, 123]),
                active_mode=rng.choice([0, 1, 2, 3]),
                needs_refresh_init=rng.choice([0, 1]),
                menu_id=rng.choice([0, 1, 5, 6, 7, 0x0C, 0x0D, 0x0E]),
                field0=rng.getrandbits(32),
                field1=rng.getrandbits(32),
                field2=rng.getrandbits(32),
                field3=rng.getrandbits(16),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output: Path,
    seed: int = 18,
    cases: int = 6,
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
    direct_results: list[dict[str, Any]] = []

    for i, scenario in enumerate(scenarios):
        orig = execute_case(image, None, b"", scenario)
        cand = execute_case(image, cand_code, cand_rodata, scenario)

        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
            and orig["d8_d11"] == VFP_CALLEE_SENTINELS
            and cand["d8_d11"] == VFP_CALLEE_SENTINELS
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
            "wrong_active_mode_check",
            "work->active_sound_id >= 0 && work->active_mode == 1",
            "work->active_sound_id >= 0 && work->active_mode == 2",
            scenarios[3],
        ),
        (
            "wrong_sound_id_alt",
            "Sound_PlaySE(0x2Fu);",
            "Sound_PlaySE(0x1Fu);",
            scenarios[4],
        ),
        (
            "wrong_sound_id_default",
            "Sound_PlaySE(0x1Fu);",
            "Sound_PlaySE(0x2Fu);",
            scenarios[5],
        ),
        (
            "skip_reset_active_sound_id",
            "work->active_sound_id = -1;",
            "/* omitted */",
            scenarios[3],
        ),
        (
            "skip_prompt_field3_copy",
            "work->prompt.field3 = prompt->field3;",
            "/* omitted */",
            scenarios[3],
        ),
        (
            "wrong_cursor_stack_arg5",
            "UiListCursor_Setup(&work->list_cursor_prompt, 7, 7, 1, 0, 1);",
            "UiListCursor_Setup(&work->list_cursor_prompt, 7, 7, 1, 0, 0);",
            scenarios[0],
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
            "reason": "Direct differential harness covers sound guard branches (active_sound_id < 0, active_mode != 1, menu_id == 0x0D/0x06 vs default), active_sound_id reset, 14-byte prompt copy (preserving padding at +0x562), UiListCursor_Setup register and stack arguments, and needs_refresh write.",
        },
        "limitations": [
            "All 3 callees (Status_GetMainMenuId at 0x0029AF30, Sound_PlaySE at 0x002B8B78, and UiListCursor_Setup at 0x0029FAE8) are stubbed with bx lr at their code.bin VAs with argument/stack tracing and controlled return value for Status_GetMainMenuId.",
            "Null g_StatusDownWork (*0x0044E190) and null prompt pointers are not tested because the original dereferences them unconditionally.",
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
    parser.add_argument("--cases", type=int, default=6)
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
                "address": result["address"],
                "passed": result["passed"],
                "candidate_size_bytes": result["candidate_size_bytes"],
                "rodata_size_bytes": result["rodata_size_bytes"],
                "direct_cases": result["direct"]["cases"],
                "controls_detected": sum(1 for x in result["negative_controls"] if x["detected"]),
                "controls_total": len(result["negative_controls"]),
            }
        )
    )
    return 0 if result["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
