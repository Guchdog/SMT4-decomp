#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002FDFB8 (Npc2d_func_002fdfb8)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import struct
import sys
import tempfile
from pathlib import Path
from typing import Any

import unicorn
from unicorn import arm_const as A

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002fdfb8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002fdfb8-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002FDFB8
FUNC_END = 0x002FE108
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 336 bytes

CAMP_BUNDLE_PTR_ADDR = 0x00433158
CAMP_BUNDLE_VALUE = 0x20008000

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00040000
TBB_TABLE_ADDR = DATA_ADDR + 0x00010000
TBB_PAYLOAD_ADDR = DATA_ADDR + 0x00011000
HEAP_ADDR = DATA_ADDR + 0x00020000
WIDGET_HANDLE_VALUE = DATA_ADDR + 0x00030000

SPRITE_SIZE = 0x98

ASD_MEM_ALLOC = 0x002C4B84
ASD_MEM_ZERO = 0x002C4B30
TBB_GET_GLOBAL_SUB_TABLE = 0x002C0EC4
TBB_GET_PAYLOAD_DATA = 0x002C0E9C
TBB_GET_ROW_COUNT = 0x002C0E4C
ASD_SCENE_LOAD_MODE = 0x002C1F28
ASD_ROW_HAS = 0x002AEC20
ASD_ROW_REQUEST = 0x002AEB78
ASD_ROW_LOAD_NOW = 0x002C5AB8
ASD_UI_CREATE = 0x002C5978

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

ARM_CALLEE_NAMES = {
    ASD_MEM_ALLOC: "AsdMem_Alloc",
    ASD_MEM_ZERO: "AsdMem_Zero",
    TBB_GET_GLOBAL_SUB_TABLE: "Tbb_GetGlobalSubTable",
    TBB_GET_PAYLOAD_DATA: "Tbb_GetPayloadData",
    TBB_GET_ROW_COUNT: "Tbb_GetRowCount",
    ASD_SCENE_LOAD_MODE: "AsdScene_LoadMode",
    ASD_ROW_HAS: "AsdRow_Has",
    ASD_ROW_REQUEST: "AsdRow_Request",
    ASD_ROW_LOAD_NOW: "AsdRow_LoadNow",
    ASD_UI_CREATE: "AsdUi_Create",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)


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

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        for i in range(rel_text[5] // 8):
            r_off, r_info = struct.unpack_from("<II", data, rel_text[4] + i * 8)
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
                orig = struct.unpack_from("<I", mutable, r_off)[0]
                struct.pack_into("<I", mutable, r_off, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    return bytes(mutable), rodata


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_002fdfb8_candidate"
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


def read_cstr(uc_inst: unicorn.Uc, addr: int, max_len: int = 64) -> str:
    raw = bytes(uc_inst.mem_read(addr, max_len))
    return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    cand_rodata: bytes,
    row_index: int,
    payload_s16: list[int],
    load_mode: int,
    row_has: int,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    if hasattr(A, "UC_ARM_REG_FPEXC"):
        uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    min_end = max(len(image), (CAMP_BUNDLE_PTR_ADDR + 4) - CODE_BASE)
    code_size = ((min_end + 0xFFF) // 0x1000) * 0x1000
    uc.mem_map(CODE_BASE, code_size, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)
    uc.mem_write(CAMP_BUNDLE_PTR_ADDR, struct.pack("<I", CAMP_BUNDLE_VALUE))

    uc.mem_map(RODATA_ADDR, RODATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    if cand_rodata:
        uc.mem_write(RODATA_ADDR, cand_rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_ALL)

    payload_bytes = b"".join(struct.pack("<h", v) for v in payload_s16)
    if payload_bytes:
        uc.mem_write(TBB_PAYLOAD_ADDR, payload_bytes)

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    heap_cursor = HEAP_ADDR
    allocs: list[tuple[int, int]] = []
    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        nonlocal heap_cursor
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sp = uc_inst.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF

        event: dict[str, Any] = {"name": name}
        if name == "AsdMem_Alloc":
            s0 = struct.unpack("<I", bytes(uc_inst.mem_read(sp, 4)))[0]
            event["args"] = [r0, r1, r2, r3, s0]
            ptr = heap_cursor
            total_size = r3 * s0
            uc_inst.mem_write(ptr, b"\xA5" * total_size)
            heap_cursor += max(4, (total_size + 15) & ~15)
            allocs.append((ptr, total_size))
            uc_inst.reg_write(A.UC_ARM_REG_R0, ptr)
        elif name == "AsdMem_Zero":
            event["args"] = [r0, r1]
            uc_inst.mem_write(r0, b"\x00" * r1)
        elif name == "Tbb_GetGlobalSubTable":
            event["args"] = [r0, r1]
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_TABLE_ADDR)
        elif name == "Tbb_GetPayloadData":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, TBB_PAYLOAD_ADDR)
        elif name == "Tbb_GetRowCount":
            event["args"] = [r0]
            uc_inst.reg_write(A.UC_ARM_REG_R0, len(payload_s16))
        elif name == "AsdScene_LoadMode":
            event["args"] = []
            uc_inst.reg_write(A.UC_ARM_REG_R0, load_mode)
        elif name == "AsdRow_Has":
            event["args"] = [r0, r1, r2, r3]
            uc_inst.reg_write(A.UC_ARM_REG_R0, row_has)
        elif name == "AsdRow_Request":
            event["args"] = [r0, r1, r2, r3]
        elif name == "AsdRow_LoadNow":
            event["args"] = [r0, r1]
        elif name == "AsdUi_Create":
            s0, s1, s2 = struct.unpack("<III", bytes(uc_inst.mem_read(sp, 12)))
            label_str = read_cstr(uc_inst, r0)
            event["args"] = [label_str, r1, r2, r3, s0, s1, s2]
            uc_inst.reg_write(A.UC_ARM_REG_R0, WIDGET_HANDLE_VALUE)

        trace.append(event)

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, row_index)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r0_end = uc.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF

    sprite_bytes = b""
    fields: dict[str, Any] = {}
    if allocs:
        ptr, sz = allocs[0]
        sprite_bytes = bytes(uc.mem_read(ptr, sz))
        fields = {
            "field_00": struct.unpack_from("<I", sprite_bytes, 0x00)[0],
            "field_04": struct.unpack_from("<I", sprite_bytes, 0x04)[0],
            "field_0c": struct.unpack_from("<I", sprite_bytes, 0x0C)[0],
            "field_10": struct.unpack_from("<i", sprite_bytes, 0x10)[0],
            "field_14": struct.unpack_from("<i", sprite_bytes, 0x14)[0],
            "field_18_hex": f"0x{struct.unpack_from('<I', sprite_bytes, 0x18)[0]:08x}",
            "field_20_hex": f"0x{struct.unpack_from('<I', sprite_bytes, 0x20)[0]:08x}",
            "field_24_hex": f"0x{struct.unpack_from('<I', sprite_bytes, 0x24)[0]:08x}",
            "field_28_hex": f"0x{struct.unpack_from('<I', sprite_bytes, 0x28)[0]:08x}",
            "field_3c": struct.unpack_from("<I", sprite_bytes, 0x3C)[0],
            "field_40": struct.unpack_from("<I", sprite_bytes, 0x40)[0],
        }

    return {
        "r0": r0_end,
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "sprite_sha256": hashlib.sha256(sprite_bytes).hexdigest(),
        "sprite_bytes": sprite_bytes,
        "fields": fields,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r0"] == b["r0"]
        and a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["sprite_bytes"] == b["sprite_bytes"]
    )


def build_test_scenarios(
    rng: random.Random, extra_cases: int
) -> list[tuple[str, int, list[int], int, int]]:
    scenarios: list[tuple[str, int, list[int], int, int]] = [
        ("load_mode_nonzero", 1, [120, -42, -32768, 32767], 1, 0),
        ("load_mode_zero_row_has_true", 2, [120, -42, -32768, 32767], 0, 1),
        ("load_mode_zero_row_has_false", 3, [120, -42, -32768, 32767], 0, 0),
        ("boundary_max_s16", 4, [120, -42, -32768, 32767], 2, 1),
    ]
    for idx in range(extra_cases):
        n_rows = rng.randint(1, 16)
        payload = [rng.randint(-32768, 32767) for _ in range(n_rows)]
        row_index = rng.randint(1, n_rows)
        load_mode = rng.choice([0, 0, 1, 2])
        row_has = rng.choice([0, 1])
        scenarios.append((f"random_{idx}", row_index, payload, load_mode, row_has))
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
    direct_results: list[dict[str, Any]] = []

    for i, (label, row_index, payload_s16, load_mode, row_has) in enumerate(scenarios):
        orig = execute_case(image, None, b"", row_index, payload_s16, load_mode, row_has)
        cand = execute_case(image, cand_code, cand_rodata, row_index, payload_s16, load_mode, row_has)

        abi_ok = (
            orig["r0"] == WIDGET_HANDLE_VALUE
            and cand["r0"] == WIDGET_HANDLE_VALUE
            and orig["r4_r11"] == CALLEE_SENTINELS
            and cand["r4_r11"] == CALLEE_SENTINELS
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
                "label": label,
                "row_index": row_index,
                "load_mode": load_mode,
                "row_has": row_has,
                "r0_parity": orig["r0"] == cand["r0"] == WIDGET_HANDLE_VALUE,
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "callee_count": len(orig["trace"]),
                "fields": cand["fields"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_field_18_one_third",
            "sprite->field_18 = 0.33f;",
            "sprite->field_18 = 1.0f / 3.0f;",
        ),
        (
            "wrong_row_key_unsigned",
            "sprite->field_40 = static_cast<u32>(static_cast<s32>(*row));",
            "sprite->field_40 = static_cast<u32>(static_cast<u16>(*row));",
        ),
        (
            "wrong_load_mode_branch",
            "if (AsdScene_LoadMode() != 0u) {",
            "if (AsdScene_LoadMode() == 0u) {",
        ),
        (
            "wrong_widget_cb0",
            "constexpr u32 kWidgetCb0Addr = 0x001DFB60u;",
            "constexpr u32 kWidgetCb0Addr = 0x001DFB64u;",
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        _, ctrl_row_idx, ctrl_payload, ctrl_load_mode, ctrl_row_has = scenarios[1]
        orig_ref = execute_case(
            image, None, b"", ctrl_row_idx, ctrl_payload, ctrl_load_mode, ctrl_row_has
        )
        for name, before, after in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(
                image, m_code, m_rodata, ctrl_row_idx, ctrl_payload, ctrl_load_mode, ctrl_row_has
            )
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
            "reason": "Callers at 0x001A0F28 and 0x003A197C consume r0 (AsdUi_Create handle); r0 return parity and widget/sprite arguments are verified directly.",
        },
        "limitations": [
            "Extern callees (AsdMem_Alloc, AsdMem_Zero, Tbb_GetGlobalSubTable, Tbb_GetPayloadData, Tbb_GetRowCount, AsdScene_LoadMode, AsdRow_Has, AsdRow_Request, AsdRow_LoadNow, AsdUi_Create) are stubbed at their code.bin VAs with deterministic behavior.",
            "g_CampMessageBundle (0x00433158) is pinned in a synthetic globals page holding CAMP_BUNDLE_VALUE.",
        ],
    }
    report_path.write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--image", type=Path, default=DEFAULT_IMAGE)
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, default=DEFAULT_OUTPUT)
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
