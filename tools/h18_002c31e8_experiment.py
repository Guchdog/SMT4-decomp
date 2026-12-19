#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x002c31e8 (engine_func_002c31e8)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_002c31e8_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-002c31e8/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"

CODE_BASE = 0x00100000
MIN_CODE_MAP_END = 0x00500000
FUNC_ADDR = 0x002C31E8
FUNC_END = 0x002C3290
ORIG_SIZE = FUNC_END - FUNC_ADDR  # 168 bytes

RODATA_ADDR = 0x03000000
RODATA_SIZE = 0x00010000
INJECT_ADDR = 0x04000000
INJECT_SIZE = 0x00010000
STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000
RETURN_ADDR = INJECT_ADDR + 0xF000

DATA_ADDR = 0x20000000
DATA_SIZE = 0x00010000
TREE_ADDR = DATA_ADDR + 0x0000
HDR_ADDR = DATA_ADDR + 0x0100
KEY_ADDR = DATA_ADDR + 0x0800

ARM_CALLEE_NAMES = {
    0x002AA7F4: "strcmp_002aa7f4",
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
class NodeSpec:
    bit_index: int
    left_idx: int
    right_idx: int
    name: str | None


@dataclass(frozen=True)
class Scenario:
    label: str
    root_ref: int
    root_idx: int
    nodes: tuple[NodeSpec, ...]
    key: str
    key_len: int


def build_trie_blob(root_ref: int, root_idx: int, nodes: tuple[NodeSpec, ...]) -> bytes:
    buf = bytearray(0x500)
    struct.pack_into("<I", buf, 0x0C, root_ref & 0xFFFFFFFF)
    struct.pack_into("<H", buf, 0x10, root_idx & 0xFFFF)
    str_cursor = 0x200
    for i, node in enumerate(nodes):
        node_off = 0x0C + i * 0x10
        if node.name is not None:
            encoded = node.name.encode("ascii") + b"\x00"
            buf[str_cursor : str_cursor + len(encoded)] = encoded
            rel_off = str_cursor - (node_off + 0x08)
            str_cursor += len(encoded)
        else:
            rel_off = 0
        struct.pack_into(
            "<IHHII",
            buf,
            node_off,
            node.bit_index & 0xFFFFFFFF,
            node.left_idx & 0xFFFF,
            node.right_idx & 0xFFFF,
            rel_off & 0xFFFFFFFF,
            0x1000 + i,
        )
    return bytes(buf)


def read_cstr(uc: unicorn.Uc, addr: int, limit: int = 128) -> bytes:
    raw = bytes(uc.mem_read(addr, limit))
    nul = raw.find(b"\x00")
    return raw if nul == -1 else raw[:nul]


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
            if r_type in (2, 38):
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
    source: Path = SOURCE, symbol: str = "h18_002c31e8_candidate"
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
    image: bytes, cand_code: bytes | None, rodata: bytes, scenario: Scenario
) -> dict[str, Any]:
    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    cpacr = uc.reg_read(A.UC_ARM_REG_C1_C0_2)
    uc.reg_write(A.UC_ARM_REG_C1_C0_2, cpacr | (0xF << 20))
    uc.reg_write(A.UC_ARM_REG_FPEXC, 0x40000000)

    map_end = max(MIN_CODE_MAP_END, CODE_BASE + ((len(image) + 0xFFF) & ~0xFFF))
    uc.mem_map(CODE_BASE, map_end - CODE_BASE)
    uc.mem_write(CODE_BASE, image)

    uc.mem_map(RODATA_ADDR, RODATA_SIZE)
    if rodata:
        uc.mem_write(RODATA_ADDR, rodata)

    uc.mem_map(INJECT_ADDR, INJECT_SIZE)
    uc.mem_write(RETURN_ADDR, BX_LR_ARM)
    for addr in ARM_CALLEE_NAMES:
        uc.mem_write(addr, BX_LR_ARM)

    uc.mem_map(STACK_ADDR, STACK_SIZE)
    uc.mem_map(DATA_ADDR, DATA_SIZE)

    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        entry = INJECT_ADDR
    else:
        entry = FUNC_ADDR

    uc.mem_write(TREE_ADDR, struct.pack("<I", HDR_ADDR))
    uc.mem_write(HDR_ADDR, build_trie_blob(scenario.root_ref, scenario.root_idx, scenario.nodes))
    uc.mem_write(KEY_ADDR, scenario.key.encode("ascii") + b"\x00")

    trace: list[dict[str, Any]] = []

    def on_code(u: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        name = ARM_CALLEE_NAMES.get(addr)
        if name is None:
            return
        a = read_cstr(u, u.reg_read(A.UC_ARM_REG_R0))
        b = read_cstr(u, u.reg_read(A.UC_ARM_REG_R1))
        res = 0 if a == b else (-1 if a < b else 1)
        trace.append({"fn": name, "a": a.decode("ascii", "replace"), "b": b.decode("ascii", "replace"), "res": res})
        u.reg_write(A.UC_ARM_REG_R0, res & 0xFFFFFFFF)

    hook = uc.hook_add(unicorn.UC_HOOK_CODE, on_code)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    for reg, val in zip(VFP_CALLEE_REGS, VFP_CALLEE_SENTINELS):
        uc.reg_write(reg, val)
    uc.reg_write(A.UC_ARM_REG_R0, TREE_ADDR)
    uc.reg_write(A.UC_ARM_REG_R1, KEY_ADDR)
    uc.reg_write(A.UC_ARM_REG_R2, scenario.key_len & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)

    try:
        uc.emu_start(entry, RETURN_ADDR, count=10000)
    finally:
        uc.hook_del(hook)

    abi_ok = (
        uc.reg_read(A.UC_ARM_REG_SP) == SP_INIT
        and [uc.reg_read(r) for r in CALLEE_REGS] == CALLEE_SENTINELS
        and [uc.reg_read(r) for r in VFP_CALLEE_REGS] == VFP_CALLEE_SENTINELS
    )

    return {
        "ret": uc.reg_read(A.UC_ARM_REG_R0),
        "abi_ok": abi_ok,
        "trace": trace,
    }


def states_equal(a: dict[str, Any], b: dict[str, Any]) -> bool:
    return a["ret"] == b["ret"] and a["trace"] == b["trace"]


def sample_trie() -> tuple[NodeSpec, ...]:
    # Node 0 is the header sentinel at +0x0C (bit_index == root_ref = 16).
    # Real root is node 1 (root_idx = 1).
    return (
        NodeSpec(bit_index=16, left_idx=1, right_idx=1, name="sentinel"),
        NodeSpec(bit_index=8, left_idx=2, right_idx=3, name="root"),
        NodeSpec(bit_index=0, left_idx=4, right_idx=5, name="b0"),
        NodeSpec(bit_index=1, left_idx=6, right_idx=7, name="b1"),
        NodeSpec(bit_index=0, left_idx=4, right_idx=4, name="ba"),  # byte0 bit0 = 0 ('b' = 0x62)
        NodeSpec(bit_index=0, left_idx=5, right_idx=5, name="aa"),  # byte0 bit0 = 1 ('a' = 0x61)
        NodeSpec(bit_index=1, left_idx=6, right_idx=6, name="ac"),  # byte1 bit0 = 1 ('c' = 0x63)
        NodeSpec(bit_index=1, left_idx=7, right_idx=7, name=None),  # empty name_rel_off
    )


def build_scenarios(seed: int, random_cases: int) -> list[Scenario]:
    nodes = sample_trie()
    scenarios = [
        Scenario("empty_loop_skip_match", root_ref=16, root_idx=0, nodes=nodes, key="sentinel", key_len=8),
        Scenario("empty_loop_skip_mismatch", root_ref=16, root_idx=0, nodes=nodes, key="miss", key_len=4),
        Scenario("left_left_hit_ba", root_ref=16, root_idx=1, nodes=nodes, key="ba", key_len=2),
        Scenario("left_right_hit_aa", root_ref=16, root_idx=1, nodes=nodes, key="aa", key_len=2),
        Scenario("right_left_hit_ac", root_ref=16, root_idx=1, nodes=nodes, key="ac", key_len=2),
        Scenario("right_right_null_name", root_ref=16, root_idx=1, nodes=nodes, key="cc", key_len=2),
        Scenario("short_key_takes_left", root_ref=16, root_idx=1, nodes=nodes, key="ac", key_len=1),
        Scenario(
            "high_bit_pos_5_branch",
            root_ref=16,
            root_idx=1,
            nodes=(
                NodeSpec(bit_index=16, left_idx=1, right_idx=1, name="sentinel"),
                NodeSpec(bit_index=5, left_idx=2, right_idx=3, name="root"),
                NodeSpec(bit_index=5, left_idx=2, right_idx=2, name="left5"),
                NodeSpec(bit_index=5, left_idx=3, right_idx=3, name="right5"),
            ),
            key="`",  # 0x60: bit 5 is 1, bit 1 is 0
            key_len=1,
        ),
    ]
    rng = random.Random(seed)
    for i in range(random_cases):
        key = rng.choice(["a", "b", "aa", "ab", "ac", "ba", "bb", "ca", "cc", "xyz"])
        root_idx = rng.choice([0, 1])
        scenarios.append(
            Scenario(
                label=f"rand_{i:02d}",
                root_ref=16,
                root_idx=root_idx,
                nodes=nodes,
                key=key,
                key_len=len(key),
            )
        )
    return scenarios


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 6,
    overwrite: bool = False,
) -> dict[str, Any]:
    if not image_path.is_file():
        raise FileNotFoundError(f"missing image: {image_path}")
    image = image_path.read_bytes()
    sha = hashlib.sha256(image).hexdigest()
    if sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {sha} != {REFERENCE_SHA256}")

    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(f"output already exists: {report_path}")
    output_dir.mkdir(parents=True, exist_ok=True)

    cand_code, rodata, meta = compile_candidate(SOURCE)
    scenarios = build_scenarios(seed, cases)

    direct_results: list[dict[str, Any]] = []
    for s in scenarios:
        orig_res = execute_case(image, None, b"", s)
        cand_res = execute_case(image, cand_code, rodata, s)
        parity_ok = states_equal(orig_res, cand_res)
        abi_ok = orig_res["abi_ok"] and cand_res["abi_ok"]
        entry: dict[str, Any] = {
            "label": s.label,
            "passed": parity_ok and abi_ok,
            "abi_ok": abi_ok,
            "parity_ok": parity_ok,
            "calls": len(orig_res["trace"]),
        }
        if not entry["passed"]:
            entry["orig"] = orig_res
            entry["cand"] = cand_res
        direct_results.append(entry)

    source_text = SOURCE.read_text(encoding="utf-8")
    by_label = {s.label: s for s in scenarios}
    mutants = [
        (
            "wrong_loop_ge",
            "while (prev_bit > node->bit_index) {",
            "while (prev_bit >= node->bit_index) {",
            by_label["empty_loop_skip_match"],
        ),
        (
            "swap_left_right",
            "const u16 next_idx = go_right ? node->right_idx : node->left_idx;",
            "const u16 next_idx = go_right ? node->left_idx : node->right_idx;",
            by_label["left_right_hit_aa"],
        ),
        (
            "ignore_key_len_check",
            "(byte_idx < key_len) && ",
            "",
            by_label["short_key_takes_left"],
        ),
        (
            "wrong_bit_mask_3",
            "const u32 bit_pos = prev_bit & 7u;",
            "const u32 bit_pos = prev_bit & 3u;",
            by_label["high_bit_pos_5_branch"],
        ),
        (
            "return_null_on_match",
            "return node;",
            "return nullptr;",
            by_label["right_left_hit_ac"],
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
            try:
                m_res = execute_case(image, m_code, m_rodata, ctrl_scenario)
                detected = not states_equal(orig_ref, m_res)
            except unicorn.UcError:
                detected = True
            controls.append({"name": name, "detected": detected})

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
            "reason": "Direct differential harness covers empty loop, all 4 leaf paths, null name_rel_off, short-key boundary, and randomized lookups.",
        },
        "limitations": [
            "Direct callee 0x002AA7F4 (strcmp) is stubbed with deterministic ASCII comparison and tracing.",
            "Null tree/header/key pointers are unguarded matching the original binary.",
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
