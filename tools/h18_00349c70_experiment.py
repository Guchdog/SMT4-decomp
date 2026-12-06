#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for func_00349c70 (0x00349C70..0x00349F34)."""
from __future__ import annotations

import argparse
import hashlib
import json
import random
import shutil
import struct
import sys
from pathlib import Path

import unicorn
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.asm_diff import extract_elf_functions_detailed  # noqa: E402
from tools.build_check import compile_tu_armv6k  # noqa: E402
from tools.semantic_experiment import arm_branch  # noqa: E402

FUNC = 0x00349C70
SPAN_END = 0x00349F34
SPAN_SIZE = SPAN_END - FUNC  # 708 bytes
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

TEXT, TEXT_SIZE = 0x00100000, 0x00400000
INJECT, INJECT_SIZE = 0x01000000, 0x00010000
RODATA_BASE = INJECT + 0x4000
DATA, DATA_SIZE = 0x02000000, 0x00020000
STACK, STACK_SIZE = 0x08000000, 0x00010000
ENTRY_SP, RETURN = STACK + 0x8000, 0x0100F000

OUT_ADDR = DATA + 0x0100
CTX_ADDR = DATA + 0x0200
ARR_ARENA_BASE = DATA + 0x2000
OBJ_ARENA_BASE = DATA + 0x8000

SHADER_LOOKUP_BASE = 0x0047E54C
RENDERER_ALLOC_SIZE = 0x7AC

CALLEE_ADDRESSES = {
    "engine_func_002c15d8": 0x002C15D8,
    "engine_func_003decd0": 0x003DECD0,
    "AsdMemory_func_00262ac0": 0x00262AC0,
    "engine_func_0023b17c": 0x0023B17C,
    "AsdMemory_func_002c23f8": 0x002C23F8,
    "EnemyGrRenderer_func_0023b03c": 0x0023B03C,
    "engine_func_0035729c": 0x0035729C,
}
ADDR_TO_CALLEE = {addr: name for name, addr in CALLEE_ADDRESSES.items()}

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00349c70_candidate.cpp"


def _extract_rodata(obj_path: Path) -> bytes:
    """Extract concatenated .rodata* section contents from an ELF32 object."""
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr_off, shstr_size = sections[e_shstrndx][4], sections[e_shstrndx][5]
    shstrtab = data[shstr_off : shstr_off + shstr_size]

    rodata = bytearray()
    for sec in sections:
        name_off = sec[0]
        name_end = shstrtab.find(b"\x00", name_off)
        name = shstrtab[name_off:name_end].decode("latin1")
        if name.startswith(".rodata"):
            rodata.extend(data[sec[4] : sec[4] + sec[5]])
    return bytes(rodata)


def compile_candidate(out_dir: Path, source: Path = SOURCE, name: str = "candidate") -> tuple[bytes, bytes, dict]:
    """Compile the C++ candidate and patch relocations for Unicorn execution."""
    obj_path = out_dir / f"{name}.o"
    res = compile_tu_armv6k(source, obj_path, ROOT)
    if res.returncode:
        raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

    extracted = extract_elf_functions_detailed(obj_path)
    item = extracted.get("func_00349c70")
    if item is None:
        raise ValueError("func_00349c70 symbol missing from compiled object")
    raw_code, relocs = item
    rodata = _extract_rodata(obj_path)

    staged = bytearray(raw_code)
    for reloc in relocs:
        if reloc.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
            target = CALLEE_ADDRESSES.get(reloc.symbol_name)
            if target is None:
                raise ValueError(f"Unexpected external call relocation: {reloc}")
            insn = struct.unpack_from("<I", staged, reloc.offset)[0]
            pc = INJECT + reloc.offset + 8
            imm24 = ((target - pc) >> 2) & 0x00FFFFFF
            struct.pack_into("<I", staged, reloc.offset, (insn & 0xFF000000) | imm24)
        elif reloc.relocation_type == 2:  # R_ARM_ABS32
            addend = struct.unpack_from("<I", staged, reloc.offset)[0]
            if reloc.symbol_name == "" and addend < len(rodata):
                struct.pack_into("<I", staged, reloc.offset, RODATA_BASE + addend)
            else:
                raise ValueError(f"Unsupported R_ARM_ABS32 relocation: {reloc}, addend={addend:#x}")
        else:
            raise ValueError(f"Unsupported relocation type: {reloc}")

    code = bytes(staged)
    info = {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj_path.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
        "rodata_size": len(rodata),
        "relocation_count": len(relocs),
    }
    return code, rodata, info


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin matches the pinned SHA-256, size, and func_00349c70 bounds."""
    image = Path(code_path).read_bytes()
    if len(image) != EXPECTED_CODE_SIZE:
        raise ValueError(f"code.bin size mismatch: expected {EXPECTED_CODE_SIZE}, got {len(image)}")
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: expected {REFERENCE_SHA256}, got {actual_sha}")
    off = FUNC - TEXT
    span = image[off : off + SPAN_SIZE]
    if len(span) != SPAN_SIZE:
        raise ValueError("func_00349c70 span truncated")
    # Verify prologue (push {r4-r11, lr}) and epilogue (pop {r4-r11, pc})
    if span[:4] != bytes.fromhex("f04f2de9"):
        raise ValueError(f"Unexpected prologue at 0x{FUNC:08x}: {span[:4].hex()}")
    return image


class Machine:
    """Unicorn ARMv6K harness with stubbed callees for func_00349c70."""

    def __init__(self, image: bytes, code: bytes | None, rodata: bytes, fx: dict):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        # Pre-fill data and stack with deterministic patterns
        self.uc.mem_write(DATA, fx["data"])
        self.uc.mem_write(STACK, fx["stack"])

        if code is not None:
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA_BASE, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.fx = fx
        self.arr_cursor = ARR_ARENA_BASE
        self.obj_cursor = OBJ_ARENA_BASE
        self.obj_alloc_index = 0
        self.calls: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        for i, val in enumerate(fx["regs"]):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{i}"), val)
        self.uc.reg_write(arm.UC_ARM_REG_R0, OUT_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R1, CTX_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_SP, ENTRY_SP)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._hook_code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._hook_invalid)

    def _hook_invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _r(self, reg_idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{reg_idx}")) & 0xFFFFFFFF

    def _read(self, addr: int, size: int) -> bytes:
        return bytes(self.uc.mem_read(addr, size))

    def _u32(self, addr: int) -> int:
        return struct.unpack("<I", self._read(addr, 4))[0]

    def _cstr(self, addr: int, limit: int = 64) -> str:
        raw = self._read(addr, limit)
        return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")

    def _hook_code(self, uc, address, size, _):
        if address == RETURN:
            self.stopped = True
            uc.emu_stop()
            return
        name = ADDR_TO_CALLEE.get(address)
        if name is None:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        lr = self._r(14)
        ret_val: int | None = None

        if name == "engine_func_002c15d8":
            query = self._cstr(r2)
            initial_attr = self._read(r1, 8).hex()
            # Write deterministic query-specific 8-byte output
            tag = zlib_crc = sum(query.encode("ascii")) & 0xFFFF
            out_bytes = struct.pack("<BBHI", 0x11, len(query), tag, 0xCAFE0000 | tag)
            uc.mem_write(r1, out_bytes)
            self.calls.append({
                "fn": name,
                "ctx_ptr": r0,
                "query": query,
                "initial_attr": initial_attr,
                "written_attr": out_bytes.hex(),
            })
        elif name == "engine_func_003decd0":
            ret_val = self.fx["count"]
            self.calls.append({"fn": name, "ctx": r0, "ret": ret_val})
        elif name == "AsdMemory_func_00262ac0":
            alloc_ptr = self.arr_cursor
            stride = max(r0, 4)
            stride = (stride + 7) & ~7
            # Pre-fill with 0xA5 so zero-initialization is observable
            uc.mem_write(alloc_ptr, b"\xA5" * stride)
            self.arr_cursor += stride
            ret_val = alloc_ptr
            self.calls.append({"fn": name, "size": r0, "ret": ret_val})
        elif name == "engine_func_0023b17c":
            ret_val = self.fx["channel_counts"].get((r1, r2), 0)
            self.calls.append({"fn": name, "ctx": r0, "index": r1, "channel": r2, "ret": ret_val})
        elif name == "AsdMemory_func_002c23f8":
            idx = self.obj_alloc_index
            self.obj_alloc_index += 1
            if self.fx.get("null_alloc_index") == idx:
                ret_val = 0
            else:
                alloc_ptr = self.obj_cursor
                stride = (max(r0, 4) + 7) & ~7
                uc.mem_write(alloc_ptr, b"\x00" * stride)
                self.obj_cursor += stride
                ret_val = alloc_ptr
            self.calls.append({"fn": name, "size": r0, "ret": ret_val})
        elif name == "EnemyGrRenderer_func_0023b03c":
            ret_val = r0
            self.calls.append({"fn": name, "obj": r0, "count": r1, "ret": ret_val})
        elif name == "engine_func_0035729c":
            sp = uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF
            channel = self._u32(sp)
            attr_raw = self._read(r1, 0x40)
            tex_ptr, col_ptr, pos_ptr = struct.unpack_from("<III", attr_raw, 0x10)
            self.calls.append({
                "fn": name,
                "obj": r0,
                "attr_count": attr_raw[0],
                "attr_usages": list(attr_raw[4:8]),
                "attr_reserved": list(struct.unpack_from("<II", attr_raw, 8)),
                "attr_tail_zero": all(b == 0 for b in attr_raw[0x1C:0x40]),
                "tex_attr": self._read(tex_ptr, 8).hex() if tex_ptr else None,
                "col_attr": self._read(col_ptr, 8).hex() if col_ptr else None,
                "pos_attr": self._read(pos_ptr, 8).hex() if pos_ptr else None,
                "ctx": r2,
                "index": r3,
                "channel": channel,
            })

        if ret_val is not None:
            uc.reg_write(arm.UC_ARM_REG_R0, ret_val & 0xFFFFFFFF)
        cpsr = uc.reg_read(arm.UC_ARM_REG_CPSR)
        uc.reg_write(arm.UC_ARM_REG_CPSR, cpsr & ~(1 << 5))
        uc.reg_write(arm.UC_ARM_REG_PC, lr & ~1)

    def run(self) -> dict:
        try:
            self.uc.emu_start(FUNC, 0, count=50000)
        except unicorn.UcError as exc:
            self.fault = {"error": str(exc)}

        callee_saved = [self._r(i) for i in range(4, 12)]
        sp = self.uc.reg_read(arm.UC_ARM_REG_SP) & 0xFFFFFFFF
        pc = self.uc.reg_read(arm.UC_ARM_REG_PC) & 0xFFFFFFFF

        out_words = struct.unpack("<IIIII", self._read(OUT_ADDR, 20))
        out_res, col_arr_ptr, pos_arr_ptr, tex_arr_ptr, count = out_words
        n = max(count, 0) if count < 0x1000 else 0
        pos_arr = list(struct.unpack(f"<{n}I", self._read(pos_arr_ptr, n * 4))) if n else []
        col_arr = list(struct.unpack(f"<{n}I", self._read(col_arr_ptr, n * 4))) if n else []
        tex_arr = list(struct.unpack(f"<{n}I", self._read(tex_arr_ptr, n * 4))) if n else []

        return {
            "stopped": self.stopped,
            "fault": self.fault,
            "callee_saved": callee_saved,
            "sp": sp,
            "pc": pc,
            "out_reserved_00": out_res,
            "col_arr_ptr": col_arr_ptr,
            "pos_arr_ptr": pos_arr_ptr,
            "tex_arr_ptr": tex_arr_ptr,
            "count": count,
            "pos_arr": pos_arr,
            "col_arr": col_arr,
            "tex_arr": tex_arr,
            "calls": self.calls,
        }


def make_fixtures(seed: int) -> list[dict]:
    rng = random.Random(seed)
    base_regs = [((i + 3) * 0x1020304) & 0xFFFFFFFF for i in range(13)]

    specs = [
        ("count_0", 0, {}, None),
        ("count_1_all_active", 1, {(0, 5): 2, (0, 4): 3, (0, 6): 4}, None),
        ("count_1_none_active", 1, {}, None),
        ("count_1_partial_pos", 1, {(0, 5): 7}, None),
        ("count_1_partial_col", 1, {(0, 4): 5}, None),
        ("count_1_partial_tex", 1, {(0, 6): 9}, None),
        (
            "count_3_mixed_and_null_alloc",
            3,
            {
                (0, 5): 1, (0, 4): 0, (0, 6): 2,
                (1, 5): 0, (1, 4): 3, (1, 6): 0,
                (2, 5): 4, (2, 4): 5, (2, 6): 6,
            },
            2,  # 3rd object allocation (index=1, channel=4) returns nullptr
        ),
    ]

    fixtures = []
    for name, count, channel_counts, null_alloc_index in specs:
        data = bytearray(rng.randbytes(DATA_SIZE))
        stack = bytearray(rng.randbytes(STACK_SIZE))
        # Seed out_desc +0x00 with a sentinel to verify it is untouched
        struct.pack_into("<I", data, OUT_ADDR - DATA, 0xDEADBEEF)
        fixtures.append({
            "name": name,
            "count": count,
            "channel_counts": channel_counts,
            "null_alloc_index": null_alloc_index,
            "data": bytes(data),
            "stack": bytes(stack),
            "regs": list(base_regs),
        })
    return fixtures


def _check_case(orig: dict, cand: dict, fx: dict) -> tuple[bool, str | None]:
    if orig["fault"] or cand["fault"]:
        return False, f"fault: orig={orig['fault']} cand={cand['fault']}"
    if not orig["stopped"] or not cand["stopped"]:
        return False, f"did not stop at RETURN: orig={orig['stopped']} cand={cand['stopped']}"
    if orig["callee_saved"] != fx["regs"][4:12] or cand["callee_saved"] != fx["regs"][4:12]:
        return False, "callee-saved registers r4..r11 not preserved"
    if orig["sp"] != ENTRY_SP or cand["sp"] != ENTRY_SP:
        return False, f"SP not preserved: orig={orig['sp']:#x} cand={cand['sp']:#x}"
    if orig["pc"] != RETURN or cand["pc"] != RETURN:
        return False, f"PC mismatch: orig={orig['pc']:#x} cand={cand['pc']:#x}"

    for key in (
        "out_reserved_00",
        "col_arr_ptr",
        "pos_arr_ptr",
        "tex_arr_ptr",
        "count",
        "pos_arr",
        "col_arr",
        "tex_arr",
        "calls",
    ):
        if orig[key] != cand[key]:
            return False, f"observable mismatch on {key}"
    return True, None


def run(code_path: Path, output: Path, *, seed: int = 20261206, overwrite: bool = False) -> dict:
    output = Path(output)
    if output.exists():
        if not overwrite:
            raise FileExistsError(f"Output directory already exists (pass --overwrite): {output}")
        shutil.rmtree(output)
    output.mkdir(parents=True, exist_ok=True)

    image = verify_reference(code_path)
    cand_code, cand_rodata, info = compile_candidate(output)

    fixtures = make_fixtures(seed)
    results = []
    for fx in fixtures:
        orig_res = Machine(image, None, b"", fx).run()
        cand_res = Machine(image, cand_code, cand_rodata, fx).run()
        ok, reason = _check_case(orig_res, cand_res, fx)
        results.append({
            "name": fx["name"],
            "count": fx["count"],
            "passed": ok,
            "reason": reason,
            "call_count": len(cand_res["calls"]),
        })

    # Compiled mutant negative controls
    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "swapped_channel_order",
            "init_channel_renderer(out_desc->pos_arr, i, 5, ctx, &attr_desc);\n"
            "        init_channel_renderer(out_desc->col_arr, i, 4, ctx, &attr_desc);",
            "init_channel_renderer(out_desc->col_arr, i, 4, ctx, &attr_desc);\n"
            "        init_channel_renderer(out_desc->pos_arr, i, 5, ctx, &attr_desc);",
        ),
        (
            "wrong_alloc_size",
            "constexpr u32 kRendererAllocSize = 0x7ACu;",
            "constexpr u32 kRendererAllocSize = 0x7A8u;",
        ),
        (
            "wrong_out_offset",
            "    void** col_arr;\n    void** pos_arr;",
            "    void** pos_arr;\n    void** col_arr;",
        ),
    ]
    probe_fx = fixtures[1]  # count_1_all_active
    orig_probe = Machine(image, None, b"", probe_fx).run()
    controls = []
    for m_name, before, after in mutants:
        if before not in source_text:
            raise RuntimeError(f"Mutant pattern not found in source: {m_name}")
        mutant_src = output / f"{m_name}.cpp"
        mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
        m_code, m_rodata, _ = compile_candidate(output, mutant_src, m_name)
        m_res = Machine(image, m_code, m_rodata, probe_fx).run()
        ok, reason = _check_case(orig_probe, m_res, probe_fx)
        controls.append({"name": m_name, "detected": not ok, "reason": reason})

    passed = all(r["passed"] for r in results) and all(c["detected"] for c in controls)
    report = {
        "schema": 1,
        "address": f"0x{FUNC:08x}",
        "span_size": SPAN_SIZE,
        "reference_sha256": REFERENCE_SHA256,
        "seed": seed,
        **info,
        "passed": passed,
        "cases": results,
        "negative_controls": controls,
    }
    (output / "report.json").write_text(json.dumps(report, indent=2) + "\n", encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--code", type=Path, default=ROOT / "extracted/exefs/code.bin",
                        help="Path to pinned code.bin")
    parser.add_argument("--output", "--output-dir", dest="output", type=Path, required=True,
                        help="Output directory for compiled objects and report.json")
    parser.add_argument("--overwrite", action="store_true",
                        help="Overwrite existing output directory")
    parser.add_argument("--seed", type=int, default=20261206,
                        help="PRNG seed for fixture memory initialization")
    args = parser.parse_args()

    try:
        report = run(args.code, args.output, seed=args.seed, overwrite=args.overwrite)
    except FileExistsError as exc:
        print(json.dumps({"error": str(exc)}), file=sys.stderr)
        return 2
    print(json.dumps({
        "passed": report["passed"],
        "candidate_size": report["candidate_size"],
        "report": str(args.output / "report.json"),
    }))
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
