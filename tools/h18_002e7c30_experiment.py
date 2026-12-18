#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002e7c30 (effParticle_func_002e7c30)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002e7c30_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002e7c30/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002E7C30
FUNC_END = 0x002E7E94
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 612 bytes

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
DEST_ADDR = DATA_ADDR + 0x0100
SRC_ADDR = DATA_ADDR + 0x0200
SRC_BEHAVIOR_ADDR = DATA_ADDR + 0x0300
SRC_PARTICLES_ADDR = DATA_ADDR + 0x0400
SRC_PARTS_ADDR = DATA_ADDR + 0x0500
DEST_PARTICLES_ADDR = DATA_ADDR + 0x0600
DEST_PARTS_ADDR = DATA_ADDR + 0x0700
ALLOC_BASE_ADDR = DATA_ADDR + 0x10000

UI_FREE_P2A = 0x00257390
EFF_P2A_CLONE = 0x0025722C
DESTROY_ELEM5 = 0x002C24E4
CLONE_ELEM5 = 0x0024FDA4
DESTROY_ELEM6 = 0x002C2430
CLONE_ELEM6 = 0x002490E0
ASD_MEM_FREE = 0x002C4360
ASD_MEM_ALLOC_EFFECT = 0x002C34A4
ENGINE_FREE_TLP = 0x0025733C
ENGINE_CLONE_TLP = 0x0025721C

CALLEE_NAMES = {
    UI_FREE_P2A: "Ui_FreeP2A",
    EFF_P2A_CLONE: "EffP2A_Clone",
    DESTROY_ELEM5: "EffParticle_DestroyElem5",
    CLONE_ELEM5: "EffParts_CloneElem5",
    DESTROY_ELEM6: "EffParticle_DestroyElem6",
    CLONE_ELEM6: "EffParts_CloneElem6",
    ASD_MEM_FREE: "AsdMem_Free",
    ASD_MEM_ALLOC_EFFECT: "AsdMem_AllocEffect",
    ENGINE_FREE_TLP: "Engine_FreeTlp",
    ENGINE_CLONE_TLP: "Engine_CloneTlp",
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
PARTICLE_SIZE = 0x5C


@dataclass(frozen=True)
class Scenario:
    label: str
    src_type: int
    dest_type: int = 0x000A
    src_width: int = 0x12345678
    src_height: int = 0x9ABCDEF0
    dest_width: int = 0x11111111
    dest_height: int = 0x22222222
    src_p2a: int = 0x30001000
    dest_p2a: int = 0
    src_tlp: int = 0x30002000
    dest_tlp: int = 0
    element_count: int = 0
    dest_has_particles: bool = False
    dest_has_parts: bool = False
    dest_particle_elems: tuple[int, ...] = ()
    dest_part_elems: tuple[int, ...] = ()
    src_particle_elems: tuple[int, ...] = (0x31000000, 0x31000010, 0x31000020)
    src_part_elems: tuple[int, ...] = (0x32000000, 0x32000010, 0x32000020)
    # Optional distinct sentinel pattern for untouched bytes
    dest_fill: int = 0xA5
    src_fill: int = 0x5A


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
    source: Path = SOURCE, symbol: str = "h18_002e7c30_candidate"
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
    uc.mem_map(DATA_ADDR, DATA_SIZE, unicorn.UC_PROT_READ | unicorn.UC_PROT_WRITE)

    # Initialize dest & source structs with fill patterns to detect unintended writes.
    dest_buf = bytearray([scenario.dest_fill] * PARTICLE_SIZE)
    struct.pack_into("<H", dest_buf, 0x0C, scenario.dest_type)
    dest_particles_ptr = DEST_PARTICLES_ADDR if scenario.dest_has_particles else 0
    dest_parts_ptr = DEST_PARTS_ADDR if scenario.dest_has_parts else 0
    struct.pack_into("<I", dest_buf, 0x34, dest_particles_ptr)
    struct.pack_into("<I", dest_buf, 0x38, dest_particles_ptr)
    struct.pack_into("<I", dest_buf, 0x3C, dest_parts_ptr)
    struct.pack_into("<I", dest_buf, 0x40, dest_parts_ptr)
    struct.pack_into("<I", dest_buf, 0x44, scenario.dest_p2a)
    struct.pack_into("<I", dest_buf, 0x48, scenario.dest_tlp)
    struct.pack_into("<I", dest_buf, 0x54, scenario.dest_width)
    struct.pack_into("<I", dest_buf, 0x58, scenario.dest_height)
    uc.mem_write(DEST_ADDR, bytes(dest_buf))

    src_buf = bytearray([scenario.src_fill] * PARTICLE_SIZE)
    struct.pack_into("<H", src_buf, 0x0C, scenario.src_type)
    struct.pack_into("<I", src_buf, 0x34, SRC_PARTICLES_ADDR)
    struct.pack_into("<I", src_buf, 0x38, SRC_PARTICLES_ADDR)
    struct.pack_into("<I", src_buf, 0x3C, SRC_PARTS_ADDR)
    struct.pack_into("<I", src_buf, 0x40, SRC_PARTS_ADDR)
    struct.pack_into("<I", src_buf, 0x44, scenario.src_p2a)
    struct.pack_into("<I", src_buf, 0x48, scenario.src_tlp)
    struct.pack_into("<I", src_buf, 0x4C, SRC_BEHAVIOR_ADDR)
    struct.pack_into("<I", src_buf, 0x54, scenario.src_width)
    struct.pack_into("<I", src_buf, 0x58, scenario.src_height)
    uc.mem_write(SRC_ADDR, bytes(src_buf))

    # Behavior struct at SRC_BEHAVIOR_ADDR: +0x08 element_count
    beh_buf = bytearray(0x10)
    struct.pack_into("<I", beh_buf, 0x08, scenario.element_count)
    uc.mem_write(SRC_BEHAVIOR_ADDR, bytes(beh_buf))

    if scenario.src_particle_elems:
        uc.mem_write(
            SRC_PARTICLES_ADDR,
            struct.pack(f"<{len(scenario.src_particle_elems)}I", *scenario.src_particle_elems),
        )
    if scenario.src_part_elems:
        uc.mem_write(
            SRC_PARTS_ADDR,
            struct.pack(f"<{len(scenario.src_part_elems)}I", *scenario.src_part_elems),
        )
    if scenario.dest_particle_elems:
        uc.mem_write(
            DEST_PARTICLES_ADDR,
            struct.pack(f"<{len(scenario.dest_particle_elems)}I", *scenario.dest_particle_elems),
        )
    if scenario.dest_part_elems:
        uc.mem_write(
            DEST_PARTS_ADDR,
            struct.pack(f"<{len(scenario.dest_part_elems)}I", *scenario.dest_part_elems),
        )

    trace: list[dict[str, Any]] = []
    alloc_cursor = [ALLOC_BASE_ADDR]
    clone_seq = [0]

    for addr in CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    def hook_code(u: unicorn.Uc, address: int, _size: int, _user_data: Any) -> None:
        name = CALLEE_NAMES.get(address)
        if name is None:
            return
        r0 = u.reg_read(A.UC_ARM_REG_R0)
        r1 = u.reg_read(A.UC_ARM_REG_R1)
        r2 = u.reg_read(A.UC_ARM_REG_R2)
        r3 = u.reg_read(A.UC_ARM_REG_R3)
        if address == ASD_MEM_ALLOC_EFFECT:
            sp = u.reg_read(A.UC_ARM_REG_SP)
            align, flag = struct.unpack("<II", u.mem_read(sp, 8))
            ptr = alloc_cursor[0]
            alloc_cursor[0] += ((r3 + 0xF) // 0x10) * 0x10
            if alloc_cursor[0] == ptr:
                alloc_cursor[0] += 0x10
            trace.append(
                {
                    "callee": name,
                    "args": [r0, r1, r2, r3, align, flag],
                    "ret": ptr,
                }
            )
            u.reg_write(A.UC_ARM_REG_R0, ptr)
        elif address in (EFF_P2A_CLONE, CLONE_ELEM5, CLONE_ELEM6, ENGINE_CLONE_TLP):
            clone_seq[0] += 1
            ret = 0x50000000 | (address & 0xFFFF0) | clone_seq[0]
            trace.append({"callee": name, "args": [r0], "ret": ret})
            u.reg_write(A.UC_ARM_REG_R0, ret)
        else:
            trace.append({"callee": name, "args": [r0], "ret": None})

    uc.hook_add(unicorn.UC_HOOK_CODE, hook_code)

    uc.reg_write(A.UC_ARM_REG_R0, DEST_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, SRC_ADDR)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    entry = FUNC_ADDR if cand_code is None else INJECT_ADDR
    uc.emu_start(entry, RETURN_ADDR, count=20000)

    dest_after = bytes(uc.mem_read(DEST_ADDR, PARTICLE_SIZE))
    src_after = bytes(uc.mem_read(SRC_ADDR, PARTICLE_SIZE))
    alloc_size = alloc_cursor[0] - ALLOC_BASE_ADDR
    alloc_bytes = bytes(uc.mem_read(ALLOC_BASE_ADDR, alloc_size)) if alloc_size > 0 else b""

    return {
        "dest_after": dest_after.hex(),
        "src_after": src_after.hex(),
        "alloc_bytes": alloc_bytes.hex(),
        "trace": trace,
        "r4_r11": [uc.reg_read(r) for r in CALLEE_REGS],
        "d8_d11": [uc.reg_read(r) for r in VFP_CALLEE_REGS],
        "sp": uc.reg_read(A.UC_ARM_REG_SP),
        "pc": uc.reg_read(A.UC_ARM_REG_PC),
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return (
        a["dest_after"] == b["dest_after"]
        and a["src_after"] == b["src_after"]
        and a["alloc_bytes"] == b["alloc_bytes"]
        and a["trace"] == b["trace"]
    )


def build_test_scenarios(rng: random.Random, random_cases: int) -> list[Scenario]:
    scenarios = [
        Scenario(label="type_0_noop", src_type=0, dest_type=99),
        Scenario(label="type_1_dims", src_type=1, dest_type=0, src_width=640, src_height=480),
        Scenario(label="type_4_dims", src_type=4, dest_type=2, src_width=128, src_height=256),
        Scenario(label="type_9_dims", src_type=9, dest_type=7, src_width=0xDEADBEEF, src_height=0xCAFEBABE),
        Scenario(label="type_2_p2a_null_dest", src_type=2, dest_type=0, dest_p2a=0, src_p2a=0x30001111),
        Scenario(label="type_2_p2a_replace_dest", src_type=2, dest_type=2, dest_p2a=0x40001234, src_p2a=0x30002222),
        Scenario(label="type_3_noop", src_type=3, dest_type=1),
        Scenario(label="type_5_count_zero_early_return", src_type=5, dest_type=0x1234, element_count=0, dest_has_particles=True, dest_particle_elems=(0x41000001,)),
        Scenario(
            label="type_5_alloc_fresh",
            src_type=5,
            dest_type=0,
            element_count=3,
            dest_has_particles=False,
            src_particle_elems=(0x31000100, 0x31000200, 0x31000300),
        ),
        Scenario(
            label="type_5_free_and_realloc",
            src_type=5,
            dest_type=5,
            element_count=3,
            dest_has_particles=True,
            dest_particle_elems=(0x41000001, 0x41000002, 0x41000003),
            src_particle_elems=(0x31000AAA, 0x31000BBB, 0x31000CCC),
        ),
        Scenario(label="type_6_count_zero_early_return", src_type=6, dest_type=0x5678, element_count=0, dest_has_parts=True, dest_part_elems=(0x42000001,)),
        Scenario(
            label="type_6_alloc_fresh",
            src_type=6,
            dest_type=0,
            element_count=2,
            dest_has_parts=False,
            src_part_elems=(0x32000100, 0x32000200),
        ),
        Scenario(
            label="type_6_free_and_realloc",
            src_type=6,
            dest_type=6,
            element_count=4,
            dest_has_parts=True,
            dest_part_elems=(0x42000001, 0x42000002, 0x42000003, 0x42000004),
            src_part_elems=(0x32000AAA, 0x32000BBB, 0x32000CCC, 0x32000DDD),
        ),
        Scenario(label="type_7_tlp_null_dest", src_type=7, dest_type=0, dest_tlp=0, src_tlp=0x30003333),
        Scenario(label="type_7_tlp_replace_dest", src_type=7, dest_type=7, dest_tlp=0x40005678, src_tlp=0x30004444),
        Scenario(label="type_8_noop", src_type=8, dest_type=5),
        Scenario(label="type_10_default", src_type=10, dest_type=6),
        Scenario(label="type_ffff_default", src_type=0xFFFF, dest_type=4),
    ]
    for idx in range(random_cases):
        t = rng.choice([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 42])
        cnt = rng.randint(1, 5)
        scenarios.append(
            Scenario(
                label=f"random_{idx}_type_{t}",
                src_type=t,
                dest_type=rng.randint(0, 12),
                src_width=rng.getrandbits(32),
                src_height=rng.getrandbits(32),
                dest_width=rng.getrandbits(32),
                dest_height=rng.getrandbits(32),
                src_p2a=rng.getrandbits(32),
                dest_p2a=rng.choice([0, rng.getrandbits(32)]),
                src_tlp=rng.getrandbits(32),
                dest_tlp=rng.choice([0, rng.getrandbits(32)]),
                element_count=cnt,
                dest_has_particles=rng.choice([False, True]),
                dest_has_parts=rng.choice([False, True]),
                dest_particle_elems=tuple(0x43000000 + i for i in range(cnt)),
                dest_part_elems=tuple(0x44000000 + i for i in range(cnt)),
                src_particle_elems=tuple(0x33000000 + rng.randint(1, 999) for _ in range(cnt)),
                src_part_elems=tuple(0x34000000 + rng.randint(1, 999) for _ in range(cnt)),
                dest_fill=rng.randint(0, 255),
                src_fill=rng.randint(0, 255),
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
            "wrong_elem_alloc_align",
            "AsdMem_AllocEffect(0x10000u, 0x100u, 0u, bytes, 0x10u, 1u));\n        dest->particle_alloc = array;",
            "AsdMem_AllocEffect(0x10000u, 0x100u, 0u, bytes, 0x08u, 1u));\n        dest->particle_alloc = array;",
            by_label["type_5_alloc_fresh"],
        ),
        (
            "wrong_case5_clone_source_index",
            "dest->particles[i] = EffParts_CloneElem5(source->particles[0]);",
            "dest->particles[i] = EffParts_CloneElem5(source->particles[i]);",
            by_label["type_5_alloc_fresh"],
        ),
        (
            "skip_case2_free",
            "if (dest->p2a != nullptr) {\n            Ui_FreeP2A(dest->p2a);",
            "if (false && dest->p2a != nullptr) {\n            Ui_FreeP2A(dest->p2a);",
            by_label["type_2_p2a_replace_dest"],
        ),
        (
            "omit_type_store",
            "dest->type = source->type;",
            "/* omitted dest->type store */",
            by_label["type_1_dims"],
        ),
        (
            "wrong_case6_free_fn",
            "EffParticle_DestroyElem6(dest->parts[i]);",
            "EffParticle_DestroyElem5(dest->parts[i]);",
            by_label["type_6_free_and_realloc"],
        ),
        (
            "wrong_case5_zero_count_no_return",
            "if (element_count == 0u) {\n            return;\n        }\n        if (dest->particle_alloc != nullptr)",
            "if (element_count == 0u) {\n            break;\n        }\n        if (dest->particle_alloc != nullptr)",
            by_label["type_5_count_zero_early_return"],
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
            "reason": "Direct differential harness covers every switch case (0..10 and 0xFFFF), early returns on element_count == 0, free-and-realloc vs fresh alloc, element[0] cloning semantics, untouched field preservation, and all 10 callee traces.",
        },
        "limitations": [
            "All 10 extern callees (0x00257390, 0x0025722C, 0x002C24E4, 0x0024FDA4, 0x002C2430, 0x002490E0, 0x002C4360, 0x002C34A4, 0x0025733C, 0x0025721C) are stubbed at their code.bin VAs with deterministic outputs and full argument tracing.",
            "Null dest/source/behavior pointers are not tested because the original dereferences them unconditionally.",
            "The 32-bit overflow guard (element_count * 4 == 0, e.g. 0x40000000) is verified by source inspection to return early matching 0x002E7D04..0x002E7D08 and 0x002E7DC4..0x002E7DC8, but is not executed with a 4GB loop in Unicorn.",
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
