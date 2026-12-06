#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00386184 Engine_TextureStreamer."""
from __future__ import annotations

import argparse
from dataclasses import dataclass
import hashlib
import json
from pathlib import Path
import random
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed
from tools.build_check import compile_tu_armv6k
from tools.semantic_experiment import TEXT, require_unicorn
from tools.semantic_experiment_support import load_pinned_reference

CODE_PATH = ROOT / "extracted/exefs/code.bin"
GAME_INFO_PATH = ROOT / "config/game_info.json"
LEDGER_PATH = ROOT / "config/functions.csv"
CANDIDATE_SRC = ROOT / "experiments/semantic_equivalence/h18_00386184_candidate.cpp"

ORIG_ADDR = 0x00386184
ORIG_SIZE = 5948
CAND_BASE = 0x00600000
STUB_BASE = 0x00680000
HEAP_BASE = 0x04000000
HEAP_SIZE = 0x00400000
STACK_BASE = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_BASE + 0x8000
RETURN_ADDR = 0x00100004
MGR_SIZE = 0x450

CALLEE_ADDRS = {
    "engine_func_00141080": 0x00141080,
    "camp_func_002010e8": 0x002010E8,
    "aocTexCtrl_func_00234ca8": 0x00234CA8,
    "AsdMemory_func_00262ac0": 0x00262AC0,
    "Tbb_GetSubTable": 0x002AC2F4,
    "engine_func_002ac350": 0x002AC350,
    "engine_func_002ac384": 0x002AC384,
    "engine_func_002ac3b8": 0x002AC3B8,
    "ui_func_002acd38": 0x002ACD38,
    "engine_func_002b4a50": 0x002B4A50,
    "camp_func_002b7f08": 0x002B7F0A,  # Thumb entry
    "Tbb_GetRowCount": 0x002C0E4C,
    "Tbb_GetPayloadData": 0x002C0E9C,
    "engine_func_0038e4c4": 0x0038E4C4,
    "aocTexCtrl_func_00393838": 0x00393838,
    "engine_func_003941c0": 0x003941C0,
}

COMPARATOR_ADDRS = {
    "cmp_00385d84": 0x00385D84,
    "Engine_TextureStreamer_Compare": 0x003878C0,
    "cmp_00385d74": 0x00385D74,
    "cmp_00387e78": 0x00387E78,
    "cmp_00140dec": 0x00140DEC,
    "cmp_00151a8c": 0x00151A8C,
    "cmp_00151a7c": 0x00151A7C,
}

ALL_ALLOC_SLOTS = (
    (0x35C, 0x360, 0x94),
    (0x364, 0x368, 0xA8),
    (0x36C, 0x370, 0x04),
    (0x374, 0x378, 0x28),
    (0x37C, 0x380, 0x22),
    (0x384, 0x388, 0x1B4),
    (0x38C, 0x390, 0x54),
    (0x394, 0x398, 0x10),
    (0x39C, 0x3A0, 0x58),
    (0x39C, 0x3A4, 0x02),
    (0x3A8, 0x3AC, 0x80),
    (0x3A8, 0x3B0, 0x02),
    (0x3B4, 0x3B8, 0xA8),
    (0x3B4, 0x3BC, 0x02),
    (0x3C0, 0x3C4, 0x3C),
    (0x3C0, 0x3C8, 0x02),
    (0x3CC, 0x3D0, 0x30),
    (0x3CC, 0x3D4, 0x02),
    (0x3D8, 0x3DC, 0x2C),
    (0x3D8, 0x3E0, 0x02),
    (0x3E4, 0x3E8, 0x20),
    (0x3EC, 0x3F0, 0x0C),
    (0x3F4, 0x3F8, 0x20),
    (0x3FC, 0x400, 0x14),
    (0x404, 0x408, 0x1C),
    (0x40C, 0x410, 0x2C),
    (0x414, 0x418, 0x0C),
    (0x41C, 0x420, 0x0C),
    (0x424, 0x428, 0x18),
    (0x42C, 0x430, 0x18),
    (0x434, 0x438, 0x68),
    (0x43C, 0x440, 0x3C),
)

# Thumb-1 insertion sort calling ARM comparator r3(a, b) via blx r3:
# void thumb_qsort(u8* base, u32 count, u32 elem_size, s32 (*cmp)(const void*, const void*))
# Registers: r0=base, r1=count, r2=elem_size, r3=cmp
THUMB_QSORT_HALF_WORDS = (
    0xB5F0,  # push {r4, r5, r6, r7, lr}
    0x469C,  # mov ip, r3  (cmp)
    0x4688,  # mov r8, r1  (count)
    0x0004,  # movs r4, r0 (base)
    0x0015,  # movs r5, r2 (elem_size)
    0x2901,  # cmp r1, #1
    0xDD27,  # ble done (0x5e)
    0x2601,  # movs r6, #1 (i = 1)
    # outer_loop:
    0x0037,  # movs r7, r6 (j = i)
    # inner_loop:
    0x2F00,  # cmp r7, #0
    0xDD1F,  # ble next_i
    0x1E78,  # subs r0, r7, #1
    0x4368,  # muls r0, r5
    0x1900,  # adds r0, r0, r4 (ptr_a = base + (j-1)*elem_size)
    0x0039,  # movs r1, r7
    0x4369,  # muls r1, r5
    0x1909,  # adds r1, r1, r4 (ptr_b = base + j*elem_size)
    0xB403,  # push {r0, r1}
    0x4663,  # mov r3, ip
    0x4798,  # blx r3
    0xBC0C,  # pop {r2, r3} (r2=ptr_a, r3=ptr_b)
    0x2800,  # cmp r0, #0
    0xDD13,  # ble next_i
    # swap r5 bytes between r2 and r3:
    0x2000,  # movs r0, #0 (k = 0)
    # swap_loop:
    0x42A8,  # cmp r0, r5
    0xDA08,  # bge after_swap
    0x5C11,  # ldrb r1, [r2, r0]
    0x5C1B,  # ldrb r3, [r3, r0] -> wait: r3 is clobbered! Need temp!
)


def _assemble_thumb_qsort() -> bytes:
    """Build a small Thumb-1 sort stub at 0x002B7F0A that invokes ARM comparator via blx."""
    # Let's use r0..r7 + r8..r11 cleanly:
    # r8 = count, r9 = base, r10 = elem_size, r11 = cmp
    # r4 = i, r5 = j, r6 = ptr_a, r7 = ptr_b
    # swap loop uses r0 (k), r1 (byte_a), r2 (byte_b)
    insns = [
        0xB5F0,  # 0x00: push {r4, r5, r6, r7, lr}
        0x4644,  # 0x02: mov r4, r8
        0x464D,  # 0x04: mov r5, r9
        0x4656,  # 0x06: mov r6, r10
        0x465F,  # 0x08: mov r7, r11
        0xB4F0,  # 0x0A: push {r4, r5, r6, r7}
        0x4688,  # 0x0C: mov r8, r1   (count)
        0x4681,  # 0x0E: mov r9, r0   (base)
        0x4692,  # 0x10: mov r10, r2  (elem_size)
        0x469B,  # 0x12: mov r11, r3  (cmp)
        0x2901,  # 0x14: cmp r1, #1
        0xDD23,  # 0x16: ble done (to 0x60: (0x60 - 0x1A)/2 = 0x23)
        0x2401,  # 0x18: movs r4, #1  (i = 1)
        # outer_loop (0x1A):
        0x0025,  # 0x1A: movs r5, r4  (j = i)
        # inner_loop (0x1C):
        0x2D00,  # 0x1C: cmp r5, #0
        0xDD1A,  # 0x1E: ble next_i (to 0x56: (0x56 - 0x22)/2 = 0x1A)
        0x1E6E,  # 0x20: subs r6, r5, #1
        0x4650,  # 0x22: mov r0, r10
        0x4346,  # 0x24: muls r6, r0
        0x444E,  # 0x26: add r6, r9   (ptr_a)
        0x002F,  # 0x28: movs r7, r5
        0x4347,  # 0x2A: muls r7, r0
        0x444F,  # 0x2C: add r7, r9   (ptr_b)
        0x0030,  # 0x2E: movs r0, r6
        0x0031,  # 0x30: movs r1, r7
        0x465B,  # 0x32: mov r3, r11
        0x4798,  # 0x34: blx r3
        0x2800,  # 0x36: cmp r0, #0
        0xDD0E,  # 0x38: ble next_i (to 0x56: (0x56 - 0x3C)/2 = 0x0D? Wait: 0x3C+0x1C=0x58, so 0x0D!)
        0x2000,  # 0x3A: movs r0, #0  (k = 0)
        # swap_loop (0x3C):
        0x4550,  # 0x3C: cmp r0, r10
        0xDA06,  # 0x3E: bge after_swap (to 0x4E: (0x4E - 0x42)/2 = 6)
        0x5C31,  # 0x40: ldrb r1, [r6, r0]
        0x5C3A,  # 0x42: ldrb r2, [r7, r0]
        0x5432,  # 0x44: strb r2, [r6, r0]
        0x5439,  # 0x46: strb r1, [r7, r0]
        0x3001,  # 0x48: adds r0, #1
        0xE7F7,  # 0x4A: b swap_loop (to 0x3C: (0x3C - 0x4E)/2 = -9 = 0x7F7)
        0xBF00,  # 0x4C: nop (padding)
        # after_swap (0x4E):
        0x3D01,  # 0x4E: subs r5, #1
        0xE7E4,  # 0x50: b inner_loop (to 0x1C: (0x1C - 0x54)/2 = -28 = 0x7E4)
        0xBF00,  # 0x52: nop
        0xBF00,  # 0x54: nop
        # next_i (0x56):
        0x3401,  # 0x56: adds r4, #1
        0x4544,  # 0x58: cmp r4, r8
        0xDBDE,  # 0x5A: blt outer_loop (to 0x1A: (0x1A - 0x5E)/2 = -34 = -0x22 -> 0xDE)
        0xBF00,  # 0x5C: nop
        0xBF00,  # 0x5E: nop
        # done (0x60):
        0xBCF0,  # 0x60: pop {r4, r5, r6, r7}
        0x46A0,  # 0x62: mov r8, r4
        0x46A9,  # 0x64: mov r9, r5
        0x46B2,  # 0x66: mov r10, r6
        0x46BB,  # 0x68: mov r11, r7
        0xBDF0,  # 0x6A: pop {r4, r5, r6, r7, pc}
    ]
    # Fix branch at 0x38: target 0x56, pc = 0x38+4 = 0x3C, diff = 0x1A, imm8 = 0x0D
    insns[0x38 // 2] = 0xDD0D
    return b"".join(struct.pack("<H", w) for w in insns)


THUMB_QSORT_STUB = _assemble_thumb_qsort()


@dataclass(frozen=True)
class CompiledArtifacts:
    text: bytes
    func_offsets: dict[str, int]
    func_sizes: dict[str, int]
    rodata: bytes
    rodata_addr: int


def verify_reference(image: bytes, code_sha: str, ledger_rows: list[dict[str, str]]) -> dict:
    row = next((item for item in ledger_rows if int(item["address"], 16) == ORIG_ADDR), None)
    if row is None or int(row["size"]) != ORIG_SIZE or row["status"] != "matching":
        raise ValueError("matching ledger entry missing/changed at 0x00386184")
    code = image[ORIG_ADDR - TEXT:ORIG_ADDR - TEXT + ORIG_SIZE]
    return {
        "code_sha256": code_sha,
        "address": hex(ORIG_ADDR),
        "size": ORIG_SIZE,
        "bytes_sha256": hashlib.sha256(code).hexdigest(),
    }


def _arm_branch_word(src: int, tgt: int, is_bl: bool, thumb: bool = False) -> int:
    offset = tgt - (src + 8)
    if thumb and is_bl:
        h_bit = ((offset >> 1) & 1) << 24
        return 0xFA000000 | h_bit | ((offset >> 2) & 0x00FFFFFF)
    opcode = 0xEB000000 if is_bl else 0xEA000000
    return opcode | ((offset >> 2) & 0x00FFFFFF)


def compile_and_relocate(out_dir: Path) -> CompiledArtifacts:
    out_dir.mkdir(parents=True, exist_ok=True)
    obj_path = out_dir / "h18_00386184_candidate.o"
    res = compile_tu_armv6k(CANDIDATE_SRC, obj_path, ROOT)
    if res.returncode != 0:
        raise RuntimeError(f"Compilation failed:\n{res.stderr}")

    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    shstr_off, shstr_size = struct.unpack_from(
        "<II", data, e_shoff + e_shstrndx * e_shentsize + 16
    )
    shstr = data[shstr_off:shstr_off + shstr_size]

    sections = []
    sec_by_name: dict[str, int] = {}
    for idx in range(e_shnum):
        off = e_shoff + idx * e_shentsize
        sh_name, sh_type, sh_flags, sh_addr, sh_offset, sh_size, sh_link, sh_info = (
            struct.unpack_from("<8I", data, off)
        )
        end = shstr.find(b"\x00", sh_name)
        name = shstr[sh_name:end].decode("ascii", errors="replace")
        sections.append((name, sh_type, sh_offset, sh_size, sh_link, sh_info))
        sec_by_name[name] = idx

    text_idx = sec_by_name[".text"]
    _, _, text_off, text_size, _, _ = sections[text_idx]
    text_blob = bytearray(data[text_off:text_off + text_size])

    rodata_chunks = bytearray()
    rodata_sec_offsets: dict[int, int] = {}
    for idx, (name, sh_type, sh_offset, sh_size, _, _) in enumerate(sections):
        if name.startswith(".rodata") and sh_type != 8 and sh_size > 0:
            rodata_sec_offsets[idx] = len(rodata_chunks)
            rodata_chunks.extend(data[sh_offset:sh_offset + sh_size])
            while len(rodata_chunks) % 4 != 0:
                rodata_chunks.append(0)

    symtab_idx = sec_by_name[".symtab"]
    _, _, sym_off, sym_size, strtab_idx, _ = sections[symtab_idx]
    _, _, str_off, str_size, _, _ = sections[strtab_idx]
    strtab = data[str_off:str_off + str_size]

    symbols = []
    func_offsets: dict[str, int] = {}
    func_sizes: dict[str, int] = {}
    for s_off in range(sym_off, sym_off + sym_size, 16):
        st_name, st_value, st_size, st_info, _st_other, st_shndx = struct.unpack_from(
            "<IIIBBH", data, s_off
        )
        end = strtab.find(b"\x00", st_name)
        sname = strtab[st_name:end].decode("ascii", errors="replace")
        symbols.append((sname, st_value, st_size, st_info & 0xF, st_shndx))
        if sname in (
            "h18_00386184_candidate",
            "h18_00386184_mutant_skip_sort",
            "h18_00386184_mutant_skip_case_2c",
        ) and st_shndx == text_idx:
            func_offsets[sname] = st_value
            func_sizes[sname] = st_size

    rodata_addr = CAND_BASE + 0x10000
    sym_map = dict(CALLEE_ADDRS)
    sym_map.update(COMPARATOR_ADDRS)
    sym_map["__aeabi_memclr8"] = STUB_BASE

    rel_idx = sec_by_name.get(".rel.text")
    if rel_idx is not None:
        _, _, rel_off, rel_size, _, _ = sections[rel_idx]
        for r_off in range(rel_off, rel_off + rel_size, 8):
            r_offset, r_info = struct.unpack_from("<II", data, r_off)
            r_type = r_info & 0xFF
            r_sym = r_info >> 8
            sname, _sval, _ssize, st_type, st_shndx = symbols[r_sym]

            if st_type == 3:  # STT_SECTION
                if r_type != 2:
                    raise ValueError(f"Unexpected section reloc type {r_type}")
                existing = struct.unpack_from("<I", text_blob, r_offset)[0]
                if st_shndx == text_idx:
                    struct.pack_into("<I", text_blob, r_offset, CAND_BASE + existing)
                elif st_shndx in rodata_sec_offsets:
                    struct.pack_into(
                        "<I",
                        text_blob,
                        r_offset,
                        rodata_addr + rodata_sec_offsets[st_shndx] + existing,
                    )
                else:
                    raise ValueError(f"Unsupported section reloc target shndx={st_shndx}")
                continue

            if sname not in sym_map:
                raise ValueError(f"Unresolved symbol in .text: {sname}")
            tgt = sym_map[sname]
            is_thumb = sname == "camp_func_002b7f08"
            if r_type == 2:
                struct.pack_into("<I", text_blob, r_offset, tgt)
            elif r_type in (28, 29):
                w = _arm_branch_word(
                    CAND_BASE + r_offset,
                    tgt,
                    is_bl=(r_type == 28),
                    thumb=is_thumb,
                )
                struct.pack_into("<I", text_blob, r_offset, w)
            else:
                raise ValueError(f"Unsupported relocation type {r_type}")

    return CompiledArtifacts(
        text=bytes(text_blob),
        func_offsets=func_offsets,
        func_sizes=func_sizes,
        rodata=bytes(rodata_chunks),
        rodata_addr=rodata_addr,
    )


def build_test_case(name: str, seed: int) -> dict:
    """Construct synthetic mgr, items, sub_entries, and TBB subtables."""
    rng = random.Random(seed)
    mgr_buf = bytearray(MGR_SIZE)

    # Pre-seed mgr + 0x35c..0x444 with non-zero garbage so reset (0x002b4a50) is tested.
    for off in range(0x35C, 0x444, 4):
        struct.pack_into("<I", mgr_buf, off, 0xDEAD0000 | off)

    if name == "zero_items":
        items_spec = []
    elif name == "single_row":
        items_spec = [
            {
                "active": 1,
                "sub_entries": [
                    {"type": 0x00, "key": 1, "subtables": [
                        [(0x0042, b"row0_a")],
                        [(0x0017, b"row0_b")],
                    ]},
                ],
            }
        ]
    else:
        # Multi-item, multi-TBB covering all switch cases including 0x2C, inactive item,
        # paired 0x18->0x17 and 0x19->0x1A, and unsorted u16 keys.
        def mk_rows(count: int, elem_size: int, key_off: int = 0) -> list[tuple[int, bytes]]:
            out = []
            keys = [rng.randint(1, 500) for _ in range(count)]
            for k in keys:
                buf = bytearray(rng.randbytes(elem_size))
                struct.pack_into("<H", buf, key_off, k)
                out.append((k, bytes(buf)))
            return out

        items_spec = [
            {
                "active": 1,
                "sub_entries": [
                    {"type": 0x00, "key": 10, "subtables": [mk_rows(3, 0x94), mk_rows(2, 0xA8)]},
                    {"type": 0x01, "key": 11, "subtables": [mk_rows(2, 0x22), mk_rows(4, 0x28), mk_rows(2, 0x04)]},
                    {"type": 0x02, "key": 12, "subtables": [mk_rows(3, 0x1B4), mk_rows(2, 0x54), mk_rows(1, 0x10)]},
                    {"type": 0x04, "key": 13, "subtables": [
                        mk_rows(2, 0x58), mk_rows(3, 0x80), mk_rows(1, 0xA8),
                        mk_rows(2, 0x3C), mk_rows(1, 0x30), mk_rows(2, 0x2C),
                    ]},
                    {"type": 0x0B, "key": 14, "subtables": []},
                    {"type": 0x13, "key": 15, "subtables": []},
                    {"type": 0x17, "key": 0x1234, "subtables": []},
                    {"type": 0x18, "key": 0x1234, "subtables": []},
                    {"type": 0x19, "key": 0x5678, "subtables": []},
                    {"type": 0x1A, "key": 0x5678, "subtables": []},
                    {"type": 0x15, "key": 16, "subtables": []},
                ],
            },
            {
                "active": 0,  # Inactive item must be skipped in Pass 1 & 3, still cleaned in Pass 5
                "sub_entries": [
                    {"type": 0x00, "key": 99, "subtables": [mk_rows(2, 0x94), mk_rows(2, 0xA8)]},
                ],
            },
            {
                "active": 1,
                "sub_entries": [
                    {"type": 0x00, "key": 20, "subtables": [mk_rows(2, 0x94), mk_rows(2, 0xA8)]},
                    {"type": 0x04, "key": 21, "subtables": [
                        mk_rows(1, 0x58), mk_rows(0, 0x80), mk_rows(2, 0xA8),
                        mk_rows(1, 0x3C), mk_rows(2, 0x30), mk_rows(1, 0x2C),
                    ]},
                    {"type": 0x12, "key": 22, "subtables": [
                        mk_rows(2, 0x20), mk_rows(1, 0x0C), mk_rows(2, 0x20),
                        mk_rows(1, 0x14), mk_rows(2, 0x1C), mk_rows(1, 0x2C),
                        mk_rows(2, 0x0C), mk_rows(1, 0x0C), mk_rows(2, 0x18),
                    ]},
                    {"type": 0x2B, "key": 23, "subtables": [
                        mk_rows(3, 0x68, key_off=0x20),
                        mk_rows(4, 0x3C, key_off=0x20),
                    ]},
                    {"type": 0x2C, "key": 24, "subtables": [mk_rows(3, 0x18)]},
                    {"type": 0x7F, "key": 25, "subtables": []},  # Unknown type
                ],
            },
        ]

    return {"name": name, "mgr_init": bytes(mgr_buf), "items": items_spec}


def run_case(
    image: bytes,
    artifacts: CompiledArtifacts,
    entry_addr: int,
    case: dict,
) -> dict:
    require_unicorn()
    import unicorn
    from unicorn import arm_const as arm

    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)

    # Map code.bin, candidate space, stub space, heap, stack.
    code_map_size = (len(image) + 0xFFF) & ~0xFFF
    uc.mem_map(TEXT, code_map_size, unicorn.UC_PROT_ALL)
    uc.mem_write(TEXT, image)

    uc.mem_map(CAND_BASE, 0x20000, unicorn.UC_PROT_ALL)
    uc.mem_write(CAND_BASE, artifacts.text)
    if artifacts.rodata:
        uc.mem_write(artifacts.rodata_addr, artifacts.rodata)

    uc.mem_map(STUB_BASE, 0x2000, unicorn.UC_PROT_ALL)
    # __aeabi_memclr8 stub: bx lr (implemented in Python hook)
    uc.mem_write(STUB_BASE, struct.pack("<I", 0xE12FFF1E))

    uc.mem_map(HEAP_BASE, HEAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_BASE, STACK_SIZE, unicorn.UC_PROT_ALL)

    uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0x00F00000)
    uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

    # Layout synthetic objects on heap:
    # 0x04000000: mgr
    # 0x04001000..: items, sub_entries, tbb_slots, tbb headers, subtable headers, payloads
    # 0x04100000..: bump allocator for AsdMemory_func_00262ac0
    mgr_addr = HEAP_BASE
    uc.mem_write(mgr_addr, case["mgr_init"])

    cursor = HEAP_BASE + 0x1000

    def alloc_static(data: bytes) -> int:
        nonlocal cursor
        addr = cursor
        uc.mem_write(addr, data)
        cursor += (len(data) + 15) & ~15
        return addr

    items_spec = case["items"]
    items_addr = 0
    item_meta: dict[int, tuple[int, int, int]] = {}  # item_addr -> (active, sub_entries_addr, sub_count)
    subtable_meta: dict[int, tuple[int, int]] = {}  # subtable_addr -> (row_count, payload_addr)

    if items_spec:
        items_buf = bytearray(len(items_spec) * 0x50)
        items_addr = alloc_static(bytes(items_buf))
        for idx, item in enumerate(items_spec):
            item_addr = items_addr + idx * 0x50
            sub_entries = item["sub_entries"]
            sub_cnt = len(sub_entries)
            se_buf = bytearray(max(1, sub_cnt) * 0x40)
            slots_buf = bytearray(max(1, sub_cnt) * 0x10)
            for j, se in enumerate(sub_entries):
                se_buf[j * 0x40] = se["type"] & 0xFF
                struct.pack_into("<I", se_buf, j * 0x40 + 0x3C, se["key"])

                tbb_sub_addrs = []
                for rows in se["subtables"]:
                    if rows:
                        # Pad/concatenate payloads
                        payload_bytes = b"".join(r[1] for r in rows)
                        payload_addr = alloc_static(payload_bytes)
                    else:
                        payload_addr = 0
                    sub_addr = alloc_static(struct.pack("<II", len(rows), payload_addr))
                    subtable_meta[sub_addr] = (len(rows), payload_addr)
                    tbb_sub_addrs.append(sub_addr)

                # TBB object stores up to 16 subtable pointers
                tbb_data = b"".join(struct.pack("<I", a) for a in tbb_sub_addrs)
                tbb_addr = alloc_static(tbb_data if tbb_data else b"\x00" * 16)
                struct.pack_into("<II", slots_buf, j * 0x10, tbb_addr, 0)

            se_addr = alloc_static(bytes(se_buf))
            slots_addr = alloc_static(bytes(slots_buf))
            uc.mem_write(item_addr + 0x4C, struct.pack("<I", slots_addr))
            item_meta[item_addr] = (item["active"], se_addr, sub_cnt)

    uc.mem_write(mgr_addr + 0x310, struct.pack("<i", len(items_spec)))
    uc.mem_write(mgr_addr + 0x318, struct.pack("<I", items_addr))

    # Write bx lr at all ARM stubbed callees, and Thumb qsort stub at 0x002B7F0A
    for name, addr in CALLEE_ADDRS.items():
        if name == "camp_func_002b7f08":
            uc.mem_write(addr, THUMB_QSORT_STUB)
        else:
            uc.mem_write(addr, struct.pack("<I", 0xE12FFF1E))

    bump_ptr = [HEAP_BASE + 0x00100000]
    callee_trace: list[tuple] = []
    qsort_trace: list[tuple] = []

    def hook_callee(uc_inst, address, size, user_data):
        r0 = uc_inst.reg_read(arm.UC_ARM_REG_R0)
        r1 = uc_inst.reg_read(arm.UC_ARM_REG_R1)
        r2 = uc_inst.reg_read(arm.UC_ARM_REG_R2)
        r3 = uc_inst.reg_read(arm.UC_ARM_REG_R3)

        if address == STUB_BASE:  # __aeabi_memclr8
            uc_inst.mem_write(r0, b"\x00" * r1)
            return
        if address == CALLEE_ADDRS["engine_func_002b4a50"]:
            uc_inst.mem_write(r0 + 0x35C, b"\x00" * (0x444 - 0x35C))
            callee_trace.append(("reset", r0))
        elif address == CALLEE_ADDRS["engine_func_002ac3b8"]:
            uc_inst.reg_write(arm.UC_ARM_REG_R0, item_meta[r0][0])
        elif address == CALLEE_ADDRS["engine_func_002ac384"]:
            uc_inst.reg_write(arm.UC_ARM_REG_R0, item_meta[r0][1])
        elif address == CALLEE_ADDRS["engine_func_002ac350"]:
            uc_inst.reg_write(arm.UC_ARM_REG_R0, item_meta[r0][2])
        elif address == CALLEE_ADDRS["aocTexCtrl_func_00234ca8"]:
            # Populate slot+4 with a deterministic non-zero token derived from slot+0
            tbb_val = struct.unpack("<I", uc_inst.mem_read(r0, 4))[0]
            uc_inst.mem_write(r0 + 4, struct.pack("<I", tbb_val ^ 0x10000000))
            callee_trace.append(("00234ca8", r0))
        elif address == CALLEE_ADDRS["aocTexCtrl_func_00393838"]:
            callee_trace.append(("00393838", r0, r1))
        elif address == CALLEE_ADDRS["engine_func_003941c0"]:
            callee_trace.append(("003941c0", r0, r1))
        elif address == CALLEE_ADDRS["camp_func_002010e8"]:
            callee_trace.append(("002010e8", r0))
        elif address == CALLEE_ADDRS["engine_func_0038e4c4"]:
            callee_trace.append(("0038e4c4", r0))
        elif address == CALLEE_ADDRS["Tbb_GetSubTable"]:
            sub_ptr = struct.unpack("<I", uc_inst.mem_read(r0 + r1 * 4, 4))[0]
            uc_inst.reg_write(arm.UC_ARM_REG_R0, sub_ptr)
        elif address == CALLEE_ADDRS["Tbb_GetRowCount"]:
            uc_inst.reg_write(arm.UC_ARM_REG_R0, subtable_meta[r0][0])
        elif address == CALLEE_ADDRS["Tbb_GetPayloadData"]:
            uc_inst.reg_write(arm.UC_ARM_REG_R0, subtable_meta[r0][1])
        elif address == CALLEE_ADDRS["AsdMemory_func_00262ac0"]:
            alloc_addr = bump_ptr[0]
            uc_inst.mem_write(alloc_addr, b"\x00" * r0)
            bump_ptr[0] += (r0 + 15) & ~15
            uc_inst.reg_write(arm.UC_ARM_REG_R0, alloc_addr)
            callee_trace.append(("alloc", r0, alloc_addr))
        elif address == CALLEE_ADDRS["ui_func_002acd38"]:
            data = bytes(uc_inst.mem_read(r1, r2))
            uc_inst.mem_write(r0, data)
        elif address == CALLEE_ADDRS["camp_func_002b7f08"]:
            qsort_trace.append((r0, r1, r2, r3))
        elif address == CALLEE_ADDRS["engine_func_00141080"]:
            callee_trace.append(("00141080", r0, r1))

    for addr in set(CALLEE_ADDRS.values()) | {STUB_BASE}:
        uc.hook_add(unicorn.UC_HOOK_CODE, hook_callee, begin=addr, end=addr)

    preserved_regs = (
        arm.UC_ARM_REG_R4,
        arm.UC_ARM_REG_R5,
        arm.UC_ARM_REG_R6,
        arm.UC_ARM_REG_R7,
        arm.UC_ARM_REG_R8,
        arm.UC_ARM_REG_R9,
        arm.UC_ARM_REG_R10,
        arm.UC_ARM_REG_R11,
    )
    init_preserved = [0xA4A40000 + i for i in range(8)]
    for reg, val in zip(preserved_regs, init_preserved):
        uc.reg_write(reg, val)

    uc.reg_write(arm.UC_ARM_REG_R0, mgr_addr)
    uc.reg_write(arm.UC_ARM_REG_R1, 0x11111111)
    uc.reg_write(arm.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(arm.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(arm.UC_ARM_REG_LR, RETURN_ADDR)

    fault = None
    try:
        uc.emu_start(entry_addr, RETURN_ADDR, timeout=2_000_000, count=200_000)
    except unicorn.UcError as exc:
        fault = str(exc)

    final_preserved = [uc.reg_read(reg) for reg in preserved_regs]
    final_sp = uc.reg_read(arm.UC_ARM_REG_SP)
    final_pc = uc.reg_read(arm.UC_ARM_REG_PC)

    mgr_out = bytes(uc.mem_read(mgr_addr, MGR_SIZE))
    arrays: dict[str, str] = {}
    for count_off, ptr_off, elem_size in ALL_ALLOC_SLOTS:
        cnt = struct.unpack_from("<I", mgr_out, count_off)[0]
        ptr = struct.unpack_from("<I", mgr_out, ptr_off)[0]
        if cnt != 0 and ptr != 0:
            raw = bytes(uc.mem_read(ptr, cnt * elem_size))
            arrays[f"0x{ptr_off:03x}"] = hashlib.sha256(raw).hexdigest()

    return {
        "stopped": fault is None and final_pc == RETURN_ADDR,
        "fault": fault,
        "abi_preserved": (final_preserved == init_preserved) and (final_sp == SP_INIT),
        "mgr_sha256": hashlib.sha256(mgr_out).hexdigest(),
        "mgr_counts": {
            f"0x{c_off:03x}": struct.unpack_from("<I", mgr_out, c_off)[0]
            for c_off, _, _ in ALL_ALLOC_SLOTS
        },
        "arrays": arrays,
        "qsort_trace": qsort_trace,
        "callee_trace": callee_trace,
    }


def run(
    code_path: Path = CODE_PATH,
    out_dir: Path = ROOT / "build/h18_00386184_experiment",
    seed: int = 20261206,
) -> dict:
    pinned = load_pinned_reference(code_path, GAME_INFO_PATH, LEDGER_PATH)
    ref_info = verify_reference(pinned.image, pinned.game_info["code_sha256"], pinned.ledger)
    artifacts = compile_and_relocate(out_dir)

    cand_addr = CAND_BASE + artifacts.func_offsets["h18_00386184_candidate"]
    mut_skip_sort_addr = CAND_BASE + artifacts.func_offsets["h18_00386184_mutant_skip_sort"]
    mut_skip_2c_addr = CAND_BASE + artifacts.func_offsets["h18_00386184_mutant_skip_case_2c"]

    cases = [
        build_test_case("zero_items", seed),
        build_test_case("single_row", seed + 1),
        build_test_case("multi_tbb", seed + 2),
    ]

    case_results = []
    all_passed = True
    for case in cases:
        orig_res = run_case(pinned.image, artifacts, ORIG_ADDR, case)
        cand_res = run_case(pinned.image, artifacts, cand_addr, case)
        matched = (
            orig_res["stopped"]
            and cand_res["stopped"]
            and orig_res["abi_preserved"]
            and cand_res["abi_preserved"]
            and orig_res["mgr_sha256"] == cand_res["mgr_sha256"]
            and orig_res["arrays"] == cand_res["arrays"]
            and orig_res["qsort_trace"] == cand_res["qsort_trace"]
            and orig_res["callee_trace"] == cand_res["callee_trace"]
        )
        all_passed = all_passed and matched
        case_results.append({
            "name": case["name"],
            "matched": matched,
            "orig": orig_res,
            "cand": cand_res,
        })

    multi_orig = case_results[-1]["orig"]
    mut_sort_res = run_case(pinned.image, artifacts, mut_skip_sort_addr, cases[-1])
    mut_2c_res = run_case(pinned.image, artifacts, mut_skip_2c_addr, cases[-1])

    detects_skip_sort = (
        mut_sort_res["arrays"] != multi_orig["arrays"]
        or mut_sort_res["qsort_trace"] != multi_orig["qsort_trace"]
    )
    detects_skip_case_2c = (
        mut_2c_res["mgr_sha256"] != multi_orig["mgr_sha256"]
        or mut_2c_res["arrays"] != multi_orig["arrays"]
        or mut_2c_res["qsort_trace"] != multi_orig["qsort_trace"]
    )
    all_passed = all_passed and detects_skip_sort and detects_skip_case_2c

    return {
        "passed": all_passed,
        "reference": ref_info,
        "candidate_size": artifacts.func_sizes["h18_00386184_candidate"],
        "cases": case_results,
        "negative_controls": {
            "detects_skip_sort": detects_skip_sort,
            "detects_skip_case_2c": detects_skip_case_2c,
        },
    }


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(
        description="Offline ARMv6K differential validation for 0x00386184 Engine_TextureStreamer."
    )
    parser.add_argument(
        "--output-dir",
        type=Path,
        default=ROOT / "build/h18_00386184_experiment",
        help="Directory for compiled objects and default report.json.",
    )
    parser.add_argument(
        "--output",
        type=Path,
        default=None,
        help="Optional explicit path for the JSON report.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite an existing output report file.",
    )
    parser.add_argument(
        "--seed",
        type=int,
        default=20261206,
        help="Deterministic seed for synthetic TBB test cases.",
    )
    args = parser.parse_args(argv)

    out_path = args.output if args.output is not None else args.output_dir / "report.json"
    if out_path.exists() and not args.overwrite:
        raise FileExistsError(f"Output file already exists (pass --overwrite): {out_path}")

    report = run(CODE_PATH, args.output_dir, args.seed)
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text(json.dumps(report, indent=2), encoding="utf-8")
    print(
        f"passed={report['passed']} cand_size={report['candidate_size']} "
        f"cases={len(report['cases'])} report={out_path}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
