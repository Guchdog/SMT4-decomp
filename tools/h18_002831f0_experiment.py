#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002831F0 (camp_func_002831f0)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002831f0_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002831f0-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
FUNC_ADDR = 0x002831F0
FUNC_END = 0x002840B8
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 3784 bytes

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
CAMP_ROOT_ADDR = DATA_ADDR + 0x00000000
CAMP_ROOT_SIZE = 0x00020000
STREAM_ADDR = DATA_ADDR + 0x00030000
STREAM_SIZE = 0x20

PINNED_CAMP_ROOT_PTR = 0x0043DA90
CAMP_GET_LAYOUT_STREAM = 0x002A0FAC
CAMP_GET_SLOT_COUNT = 0x0029F0F4
QSORT_THUMB = 0x002B7F0A
QSORT_OVER10_TARGET = 0x002B7D0C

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
    CAMP_GET_LAYOUT_STREAM: "camp_func_002a0fac",
    CAMP_GET_SLOT_COUNT: "camp_func_0029f0f4",
}

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)
BX_LR_THUMB = struct.pack("<H", 0x4770)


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
    rodata_name_to_sec: dict[str, int] = {}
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
            rodata_name_to_sec[name] = sec_idx
            rodata_chunks.append(data[s[4] : s[4] + s[5]])
            cursor += s[5]
    mutable_rodata = bytearray(b"".join(rodata_chunks))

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

    def apply_rel_section(rel_sec: tuple[int, ...], buf: bytearray, base_off: int) -> None:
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
                pos = base_off + r_off
                orig = struct.unpack_from("<I", buf, pos)[0]
                struct.pack_into("<I", buf, pos, (sym_base + orig) & 0xFFFFFFFF)
            else:
                raise ValueError(f"unsupported relocation type {r_type} at 0x{r_off:x}")

    rel_text = next((s for s in sections if sh_name(s[0]) == ".rel.text"), None)
    if rel_text is not None:
        apply_rel_section(rel_text, mutable, 0)

    for s in sections:
        rname = sh_name(s[0])
        if rname.startswith(".rel.rodata"):
            target_sec_name = rname[len(".rel"):]
            sec_idx = rodata_name_to_sec[target_sec_name]
            apply_rel_section(s, mutable_rodata, rodata_map[sec_idx])

    return bytes(mutable), bytes(mutable_rodata)


def compile_candidate(
    source: Path = SOURCE, symbol: str = "h18_002831f0_candidate"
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
    layout_opcode: int,
    stream_bytes: bytes,
    slot_counts: dict[int, int],
    case10_words: list[int] | None = None,
    dest_seed: int = 0x1234,
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)

    code_size = ((len(image) + 0xFFF) // 0x1000) * 0x1000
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

    uc.mem_write(PINNED_CAMP_ROOT_PTR, struct.pack("<I", CAMP_ROOT_ADDR))
    uc.mem_write(STREAM_ADDR, stream_bytes.ljust(STREAM_SIZE, b"\x00"))

    # Seed destination arrays deterministically so qsort has non-trivial work.
    rng = random.Random(dest_seed)
    root_buf = bytearray(CAMP_ROOT_SIZE)
    for off in (0x0E3C, 0x147C, 0x1CC4, 0x1E7C, 0x1F6C, 0x205C, 0x20C0, 0x21B0, 0x22A0, 0x2390):
        for idx in range(32):
            val = rng.randint(1, 0xFFFF)
            struct.pack_into("<H", root_buf, off + idx * 2, val)
    if case10_words is not None:
        for idx, val in enumerate(case10_words):
            struct.pack_into("<H", root_buf, 0x1DB4 + idx * 2, val & 0xFFFF)
    uc.mem_write(CAMP_ROOT_ADDR, bytes(root_buf))

    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)
    uc.mem_write(QSORT_THUMB, BX_LR_THUMB)

    trace: list[dict[str, Any]] = []

    def on_arm_callee(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = ARM_CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        if name == "camp_func_002a0fac":
            trace.append({"name": name})
            uc_inst.reg_write(A.UC_ARM_REG_R0, STREAM_ADDR)
        elif name == "camp_func_0029f0f4":
            slot_off = r0 - CAMP_ROOT_ADDR
            ret = slot_counts.get(slot_off, 0)
            trace.append({"name": name, "slot_off": hex(slot_off), "ret": ret})
            uc_inst.reg_write(A.UC_ARM_REG_R0, ret & 0xFFFFFFFF)

    def on_qsort_thumb(uc_inst: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        if address != QSORT_THUMB:
            return
        r0 = uc_inst.reg_read(A.UC_ARM_REG_R0) & 0xFFFFFFFF
        r1 = uc_inst.reg_read(A.UC_ARM_REG_R1) & 0xFFFFFFFF
        r2 = uc_inst.reg_read(A.UC_ARM_REG_R2) & 0xFFFFFFFF
        r3 = uc_inst.reg_read(A.UC_ARM_REG_R3) & 0xFFFFFFFF
        sort_mode = "over10_0x002b7d0c" if r1 > 10 else "insertion_le10"
        trace.append(
            {
                "name": "qsort_thumb",
                "dest_off": hex(r0 - CAMP_ROOT_ADDR),
                "count": r1,
                "size": r2,
                "comparator": hex(r3),
                "sort_mode": sort_mode,
            }
        )
        if r1 > 1 and r2 in (2, 8):
            raw = bytes(uc_inst.mem_read(r0, r1 * r2))
            if r2 == 2:
                elems = [struct.unpack_from("<H", raw, i * 2)[0] for i in range(r1)]
                elems.sort(reverse=bool(r3 & 1))
                uc_inst.mem_write(r0, b"".join(struct.pack("<H", x) for x in elems))
            else:
                elems8 = [struct.unpack_from("<Q", raw, i * 8)[0] for i in range(r1)]
                elems8.sort(reverse=bool(r3 & 1))
                uc_inst.mem_write(r0, b"".join(struct.pack("<Q", x) for x in elems8))

    for addr in ARM_CALLEE_NAMES:
        uc.hook_add(unicorn.UC_HOOK_CODE, on_arm_callee, begin=addr, end=addr)
    uc.hook_add(unicorn.UC_HOOK_CODE, on_qsort_thumb, begin=QSORT_THUMB, end=QSORT_THUMB)

    uc.reg_write(A.UC_ARM_REG_CPSR, 0x10)
    uc.reg_write(A.UC_ARM_REG_R0, layout_opcode & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=50000)

    r4_r11 = [uc.reg_read(reg) & 0xFFFFFFFF for reg in CALLEE_REGS]
    sp_end = uc.reg_read(A.UC_ARM_REG_SP) & 0xFFFFFFFF
    pc_end = uc.reg_read(A.UC_ARM_REG_PC) & 0xFFFFFFFF
    root_after = bytes(uc.mem_read(CAMP_ROOT_ADDR, CAMP_ROOT_SIZE))

    return {
        "r4_r11": r4_r11,
        "sp": sp_end,
        "pc": pc_end,
        "trace": trace,
        "root_sha256": hashlib.sha256(root_after).hexdigest(),
        "root_bytes": root_after,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["r4_r11"] == b["r4_r11"]
        and a["sp"] == b["sp"]
        and a["pc"] == b["pc"]
        and a["trace"] == b["trace"]
        and a["root_bytes"] == b["root_bytes"]
    )


def build_scenarios(rng: random.Random, extra_cases: int) -> list[dict[str, Any]]:
    scenarios: list[dict[str, Any]] = [
        # Out-of-range and no-op opcodes
        {"label": "oor_0", "opcode": 0, "stream": bytes(16), "slots": {}},
        {"label": "oor_8", "opcode": 8, "stream": bytes(16), "slots": {}},
        {"label": "noop_12", "opcode": 12, "stream": bytes(16), "slots": {}},
        {"label": "noop_14", "opcode": 14, "stream": bytes(16), "slots": {}},
        {"label": "noop_15", "opcode": 15, "stream": bytes(16), "slots": {}},
        {"label": "noop_16", "opcode": 16, "stream": bytes(16), "slots": {}},
        {"label": "oor_24", "opcode": 24, "stream": bytes(16), "slots": {}},
        # Opcode 9 (elem size 8, stream[1]): count <= 10 and count > 10, bit7=0 and bit7=1
        {"label": "op9_0x0b_le10", "opcode": 9, "stream": bytes([0, 0x0B]), "slots": {0x1DC: 5}},
        {"label": "op9_0x83_gt10", "opcode": 9, "stream": bytes([0, 0x83]), "slots": {0x1DC: 14}},
        {"label": "op9_unmatched", "opcode": 9, "stream": bytes([0, 0x7F]), "slots": {0x1DC: 7}},
        # Opcode 10 (nonzero loop, stream[2]): count == 0, <= 10, > 10
        {
            "label": "op10_0x0e_le10",
            "opcode": 10,
            "stream": bytes([0, 0, 0x0E]),
            "slots": {0x240: 6},
            "case10_words": [10, 0, 5, 0, 2, 1],
        },
        {
            "label": "op10_0x83_gt10",
            "opcode": 10,
            "stream": bytes([0, 0, 0x83]),
            "slots": {0x240: 15},
            "case10_words": [9, 8, 7, 0, 6, 5, 4, 3, 2, 1, 11, 12, 0, 13, 14],
        },
        # Opcode 11 (stream[3])
        {"label": "op11_0x10_bit0", "opcode": 11, "stream": bytes([0, 0, 0, 0x10]), "slots": {0x0B0: 10}},
        {"label": "op11_0x83_gt10", "opcode": 11, "stream": bytes([0, 0, 0, 0x83]), "slots": {0x0B0: 12}},
        # Opcode 13 (stream[4])
        {"label": "op13_0xa1_bit7", "opcode": 13, "stream": bytes([0, 0, 0, 0, 0xA1]), "slots": {0x178: 4}},
        # Opcodes 17 & 18 (stream[5], stream[6])
        {"label": "op17_0x06_bit0", "opcode": 17, "stream": bytes([0] * 5 + [0x06]), "slots": {0x2A4: 11}},
        {"label": "op18_0x92_bit7", "opcode": 18, "stream": bytes([0] * 6 + [0x92]), "slots": {0x308: 3}},
        # Opcode 19 (stream[7])
        {"label": "op19_0x1f_bit0", "opcode": 19, "stream": bytes([0] * 7 + [0x1F]), "slots": {0x36C: 8}},
        {"label": "op19_0x83_bit7", "opcode": 19, "stream": bytes([0] * 7 + [0x83]), "slots": {0x36C: 13}},
        # Opcodes 20, 21, 22 (stream[8..10])
        {"label": "op20_0x24_bit0", "opcode": 20, "stream": bytes([0] * 8 + [0x24]), "slots": {0x3D0: 9}},
        {"label": "op21_0xa8_bit7", "opcode": 21, "stream": bytes([0] * 9 + [0xA8]), "slots": {0x434: 12}},
        {"label": "op22_0xb2_bit7", "opcode": 22, "stream": bytes([0] * 10 + [0xB2]), "slots": {0x498: 6}},
        # Opcode 23 (stream[11])
        {"label": "op23_0x33_bit0", "opcode": 23, "stream": bytes([0] * 11 + [0x33]), "slots": {0x4FC: 11}},
        {"label": "op23_0x83_bit7", "opcode": 23, "stream": bytes([0] * 11 + [0x83]), "slots": {0x4FC: 2}},
    ]

    valid_stream_ops = {
        9: (1, [0x0B, 0x20, 0x0D, 0x0F, 0x11, 0x03], 0x1DC),
        11: (3, [0x0C, 0x10, 0x03], 0x0B0),
        13: (4, [0x21, 0x10, 0x03], 0x178),
        17: (5, [0x06, 0x11, 0x12, 0x03], 0x2A4),
        18: (6, [0x06, 0x11, 0x12, 0x03], 0x308),
        19: (7, [0x06, 0x1F, 0x13, 0x03], 0x36C),
        20: (8, [0x04, 0x24, 0x25, 0x26, 0x27, 0x28, 0x03, 0x32], 0x3D0),
        21: (9, [0x04, 0x24, 0x25, 0x26, 0x27, 0x28, 0x03, 0x32], 0x434),
        22: (10, [0x04, 0x24, 0x25, 0x26, 0x27, 0x28, 0x03, 0x32], 0x498),
        23: (11, [0x33, 0x03], 0x4FC),
    }
    op_keys = sorted(valid_stream_ops.keys())
    for idx in range(extra_cases):
        op = op_keys[idx % len(op_keys)]
        off, choices, slot_off = valid_stream_ops[op]
        sub = rng.choice(choices) | (0x80 if rng.randint(0, 1) else 0)
        buf = bytearray(16)
        buf[off] = sub
        cnt = rng.randint(0, 18)
        scenarios.append(
            {
                "label": f"random_{idx}_op{op}",
                "opcode": op,
                "stream": bytes(buf),
                "slots": {slot_off: cnt},
            }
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
    scenarios = build_scenarios(rng, cases)
    direct_results: list[dict[str, Any]] = []

    for i, sc in enumerate(scenarios):
        orig = execute_case(
            image,
            None,
            b"",
            sc["opcode"],
            sc["stream"],
            sc["slots"],
            case10_words=sc.get("case10_words"),
            dest_seed=seed + i,
        )
        cand = execute_case(
            image,
            cand_code,
            cand_rodata,
            sc["opcode"],
            sc["stream"],
            sc["slots"],
            case10_words=sc.get("case10_words"),
            dest_seed=seed + i,
        )
        abi_ok = (
            orig["r4_r11"] == CALLEE_SENTINELS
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
                "label": sc["label"],
                "opcode": sc["opcode"],
                "abi_ok": abi_ok,
                "parity_ok": parity_ok,
                "trace_len": len(orig["trace"]),
                "qsort_calls": [t for t in cand["trace"] if t["name"] == "qsort_thumb"],
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_root_ptr_addr",
            "constexpr u32 kCampLayoutRootPtrAddr = 0x0043DA90u;",
            "constexpr u32 kCampLayoutRootPtrAddr = 0x0043DA94u;",
            scenarios[7],  # op9_0x0b_le10
        ),
        (
            "wrong_bit7_variant_select",
            "const u32 comparator = (raw & 0x80u) ? rules[i].variant1 : rules[i].variant0;",
            "const u32 comparator = rules[i].variant0;",
            scenarios[8],  # op9_0x83_gt10
        ),
        (
            "wrong_case10_nonzero_check",
            "if (value != 0u) {",
            "if (value == 0u) {",
            scenarios[10],  # op10_0x0e_le10
        ),
        (
            "wrong_case9_elem_size",
            "DispatchRuleFromSource(kRules, stream + 1, gpu + 0x0E3Cu, gpu + 0x1DCu, 8u);",
            "DispatchRuleFromSource(kRules, stream + 1, gpu + 0x0E3Cu, gpu + 0x1DCu, 2u);",
            scenarios[7],  # op9_0x0b_le10
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_sc in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            orig_ref = execute_case(
                image,
                None,
                b"",
                ctrl_sc["opcode"],
                ctrl_sc["stream"],
                ctrl_sc["slots"],
                case10_words=ctrl_sc.get("case10_words"),
                dest_seed=seed,
            )
            m_res = execute_case(
                image,
                m_code,
                m_rodata,
                ctrl_sc["opcode"],
                ctrl_sc["stream"],
                ctrl_sc["slots"],
                case10_words=ctrl_sc.get("case10_words"),
                dest_seed=seed,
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
        "limitations": [
            "Extern callees (camp_func_002a0fac at 0x002A0FAC, camp_func_0029f0f4 at 0x0029F0F4) and Thumb qsort (0x002B7F0A) are stubbed at their code.bin VAs with deterministic behavior.",
            "The Thumb qsort stub at 0x002B7F0A records count <= 10 (insertion_le10) vs count > 10 (over10_0x002b7d0c) and sorts 2-byte / 8-byte arrays deterministically without executing the individual comparator callbacks.",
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
