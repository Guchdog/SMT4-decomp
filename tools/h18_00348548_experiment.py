#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for FilterXPoly_func_00348548 (0x00348548..0x00348950)."""
from __future__ import annotations

import argparse
import hashlib
import json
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

FUNC = 0x00348548
SPAN_END = 0x00348950
SPAN_SIZE = SPAN_END - FUNC  # 1032 bytes
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

TEXT, TEXT_SIZE = 0x00100000, 0x00400000
INJECT, INJECT_SIZE = 0x01000000, 0x00010000
RODATA_BASE = INJECT + 0x4000
DATA, DATA_SIZE = 0x02000000, 0x00040000
STACK, STACK_SIZE = 0x08000000, 0x00010000
ENTRY_SP, RETURN = STACK + 0x8000, 0x0100F000

SELF_ADDR = DATA + 0x0100
SOURCE_ADDR = DATA + 0x0200
VERTEX_ARENA_BASE = DATA + 0x2000
INDEX_ARENA_BASE = DATA + 0x10000

FILTER_FLAGS_ADDR = 0x00476638
FILTER_MATRIX_ADDR = 0x004EFD9C

CALLEE_ADDRESSES = {
    "Filter_Prepare": 0x0023B5F8,
    "AsdMem_AllocAlign": 0x002C54F0,
    "AsdMemory_AllocLinear": 0x00262AC0,
    "Gpu_CheckDrawFlag": 0x002C00D4,
    "Filter_Submit": 0x002C0000,
}
ADDR_TO_CALLEE = {addr: name for name, addr in CALLEE_ADDRESSES.items()}

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00348548_candidate.cpp"
DEFAULT_OUTPUT_DIR = ROOT / "build/h18_00348548_experiment"

SENTINEL_R4_R11 = [0x44440004 + i for i in range(8)]
SENTINEL_D8_D15 = [0xD8D8000000000008 + (i << 40) + i for i in range(8)]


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
    item = extracted.get("FilterXPoly_func_00348548")
    if item is None:
        raise ValueError("FilterXPoly_func_00348548 symbol missing from compiled object")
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
    """Verify code.bin matches the pinned SHA-256, size, and FilterXPoly_func_00348548 bounds."""
    image = Path(code_path).read_bytes()
    if len(image) != EXPECTED_CODE_SIZE:
        raise ValueError(f"code.bin size mismatch: expected {EXPECTED_CODE_SIZE}, got {len(image)}")
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: expected {REFERENCE_SHA256}, got {actual_sha}")
    off = FUNC - TEXT
    span = image[off : off + SPAN_SIZE]
    if len(span) != SPAN_SIZE:
        raise ValueError("FilterXPoly_func_00348548 span truncated")
    if span[:4] != bytes.fromhex("30402de9"):
        raise ValueError(f"Unexpected prologue at 0x{FUNC:08x}: {span[:4].hex()}")
    return image


def _build_source_bytes(fx: dict) -> bytes:
    buf = bytearray(0x30)
    struct.pack_into("<i", buf, 0x00, fx["count"])
    struct.pack_into("<f", buf, 0x04, fx["uv_scale"])
    struct.pack_into("<2f", buf, 0x10, *fx["uv0"])
    struct.pack_into("<f", buf, 0x18, fx["uv_odd_u"])
    struct.pack_into("<f", buf, 0x1C, fx["uv_odd_v"])
    struct.pack_into("<2f", buf, 0x20, *fx["uv1"])
    struct.pack_into("<i", buf, 0x2C, fx["mode"])
    return bytes(buf)


class Machine:
    """Unicorn ARMv6K harness with stubbed callees for FilterXPoly_func_00348548."""

    def __init__(self, image: bytes, code: bytes | None, rodata: bytes, fx: dict):
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        # Enable VFPv2 coprocessor (CP10/CP11) + FPEXC.EN
        self.uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0x00F00000)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_write(DATA, b"\x00" * DATA_SIZE)
        self.uc.mem_write(STACK, b"\xCC" * STACK_SIZE)

        # Initialize self (with sentinel field_18), source, flags, and matrix
        self.uc.mem_write(SELF_ADDR, b"\x5A" * 0x68)
        self.uc.mem_write(SOURCE_ADDR, _build_source_bytes(fx))
        self.uc.mem_write(FILTER_FLAGS_ADDR, struct.pack("<I", fx["initial_flags"]))
        self.uc.mem_write(FILTER_MATRIX_ADDR, b"\x77" * 0x40)

        if code is not None:
            self.uc.mem_write(INJECT, code)
            if rodata:
                self.uc.mem_write(RODATA_BASE, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT))

        self.fx = fx
        self.vertex_cursor = VERTEX_ARENA_BASE
        self.index_cursor = INDEX_ARENA_BASE
        self.calls: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, SELF_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R1, SOURCE_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R2, fx["arg"])
        self.uc.reg_write(arm.UC_ARM_REG_R3, 0x33330003)
        for i, val in enumerate(SENTINEL_R4_R11):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{4 + i}"), val)
        for i, val in enumerate(SENTINEL_D8_D15):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_D{8 + i}"), val)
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

    def _hook_code(self, uc, address, size, _):
        if address == RETURN:
            self.stopped = True
            uc.emu_stop()
            return
        name = ADDR_TO_CALLEE.get(address)
        if name is None:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        sp = self._r(13)
        lr = self._r(14)

        if name == "Filter_Prepare":
            self.calls.append({"fn": name, "self": r0, "arg": r1, "mode": r2})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "AsdMem_AllocAlign":
            stack_arg4 = self._u32(sp)
            alloc_ptr = self.vertex_cursor
            stride = max(r3, 0x20)
            stride = (stride + 0xFF) & ~0xFF
            uc.mem_write(alloc_ptr, b"\xA5" * stride)
            self.vertex_cursor += stride
            self.calls.append({
                "fn": name,
                "a0": r0,
                "a1": r1,
                "a2": r2,
                "size": r3,
                "flag": stack_arg4,
                "ret": alloc_ptr,
            })
            uc.reg_write(arm.UC_ARM_REG_R0, alloc_ptr)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "AsdMemory_AllocLinear":
            alloc_ptr = self.index_cursor
            stride = max(r0, 0x10)
            stride = (stride + 0xF) & ~0xF
            uc.mem_write(alloc_ptr, b"\xB6" * stride)
            self.index_cursor += stride
            self.calls.append({"fn": name, "size": r0, "ret": alloc_ptr})
            uc.reg_write(arm.UC_ARM_REG_R0, alloc_ptr)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "Gpu_CheckDrawFlag":
            ret_val = 1 if self.fx["check_flag_ret"] else 0
            self.calls.append({"fn": name, "flag_ptr": r0, "ret": ret_val})
            uc.reg_write(arm.UC_ARM_REG_R0, ret_val)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "Filter_Submit":
            self.calls.append({"fn": name, "block": r0, "matrix": r1})
            self.stopped = True
            uc.emu_stop()
            return

    def run(self, max_steps: int = 50_000) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN, count=max_steps)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"error": str(exc)}

        vertices_ptr = self._u32(SELF_ADDR + 0x04)
        indices_ptr = self._u32(SELF_ADDR + 0x64)
        data_ptr = self._u32(SELF_ADDR + 0x60)
        field_58, field_5c = struct.unpack("<2f", self._read(SELF_ADDR + 0x58, 8))

        count = self.fx["count"]
        num_vertices = max(count + 1, 0) if self.stopped else 0
        vertices = []
        if vertices_ptr != 0 and num_vertices > 0:
            raw_verts = self._read(vertices_ptr, num_vertices * 0x14)
            for i in range(num_vertices):
                floats = struct.unpack_from("<5f", raw_verts, i * 0x14)
                bits = struct.unpack_from("<5I", raw_verts, i * 0x14)
                vertices.append({
                    "index": i,
                    "floats": list(floats),
                    "bits": [f"0x{b:08x}" for b in bits],
                })

        matrix_raw = self._read(FILTER_MATRIX_ADDR, 0x40)
        matrix_bits = [f"0x{w:08x}" for w in struct.unpack("<16I", matrix_raw)]

        abi = {
            "sp": self._r(13),
            "r4_r11": [self._r(4 + i) for i in range(8)],
            "d8_d15": [self.uc.reg_read(getattr(arm, f"UC_ARM_REG_D{8 + i}")) for i in range(8)],
        }

        return {
            "stopped": self.stopped,
            "fault": self.fault,
            "calls": self.calls,
            "self": {
                "vertices_ptr": vertices_ptr,
                "indices_ptr": indices_ptr,
                "data_ptr": data_ptr,
                "field_58": field_58,
                "field_5C": field_5c,
            },
            "vertices": vertices,
            "matrix_bits": matrix_bits,
            "abi": abi,
        }


def build_test_cases() -> list[dict]:
    """Deterministic test cases covering count=0, 1, 2, >2, negative, and matrix flag paths."""
    base = {
        "arg": 7,
        "mode": 3,
        "uv_scale": 128.0,
        "uv0": (0.25, 0.75),
        "uv_odd_u": 1.0,
        "uv_odd_v": 0.0,
        "uv_even": (0.5, 0.5),
        "initial_flags": 0,
        "check_flag_ret": 1,
    }
    cases = []
    specs = [
        ("count_0_loop_limit", {"count": 0, "uv_scale": 64.0}),
        ("count_1_two_vertices", {"count": 1, "uv_scale": 100.0}),
        ("count_2_even_vertex", {"count": 2, "uv_scale": 128.0}),
        ("count_3_odd_and_even", {"count": 3, "uv_scale": 96.0}),
        ("count_5_pentagon", {"count": 5, "uv_scale": 150.0, "initial_flags": 1, "check_flag_ret": 0}),
        ("count_8_octagon_flag_skip", {"count": 8, "uv_scale": 200.0, "initial_flags": 0, "check_flag_ret": 0}),
        ("count_16_negative_uv_scale", {"count": 16, "uv_scale": -128.0}),
    ]
    for name, overrides in specs:
        fx = dict(base)
        fx.update(overrides)
        fx["name"] = name
        fx["uv1"] = fx["uv_even"]
        cases.append(fx)
    return cases


def _compare_states(orig: dict, cand: dict, expect_return: bool) -> list[str]:
    diffs: list[str] = []
    if orig["fault"] is not None or cand["fault"] is not None:
        diffs.append(f"fault mismatch: orig={orig['fault']} cand={cand['fault']}")
    if orig["stopped"] != expect_return or cand["stopped"] != expect_return:
        diffs.append(f"stopped mismatch: orig={orig['stopped']} cand={cand['stopped']} expected={expect_return}")
    if orig["calls"] != cand["calls"]:
        diffs.append(f"calls mismatch: orig={orig['calls']} cand={cand['calls']}")
    if orig["self"] != cand["self"]:
        diffs.append(f"self mismatch: orig={orig['self']} cand={cand['self']}")
    if orig["matrix_bits"] != cand["matrix_bits"]:
        diffs.append("matrix_bits mismatch")
    if len(orig["vertices"]) != len(cand["vertices"]):
        diffs.append(f"vertex count mismatch: orig={len(orig['vertices'])} cand={len(cand['vertices'])}")
    else:
        for ov, cv in zip(orig["vertices"], cand["vertices"]):
            if ov["bits"] != cv["bits"]:
                max_diff = max(abs(a - b) for a, b in zip(ov["floats"], cv["floats"]))
                diffs.append(
                    f"vertex[{ov['index']}] VFP mismatch (max_abs_diff={max_diff}): "
                    f"orig={ov['bits']} cand={cv['bits']}"
                )
    if expect_return:
        if cand["abi"]["sp"] != ENTRY_SP:
            diffs.append(f"SP not preserved: {cand['abi']['sp']:#x} != {ENTRY_SP:#x}")
        if cand["abi"]["r4_r11"] != SENTINEL_R4_R11:
            diffs.append(f"r4..r11 clobbered: {cand['abi']['r4_r11']}")
        if cand["abi"]["d8_d15"] != SENTINEL_D8_D15:
            diffs.append(f"d8..d15 clobbered: {cand['abi']['d8_d15']}")
    return diffs


def _run_negative_controls(image: bytes, out_dir: Path, cases: list[dict]) -> list[dict]:
    """Compile and run >=2 mutant negative controls to prove the harness catches real bugs."""
    src_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "non_loop_carried_xyz",
            src_text.replace(
                "            cur_x = new_x;\n            cur_y = new_y;\n            cur_z = new_z;",
                "            // MUTANT: omit loop-carried state update",
            ),
            "count_5_pentagon",
        ),
        (
            "wrong_submit_arg",
            src_text.replace(
                "Filter_Submit(self->field_18, reinterpret_cast<const void*>(kFilterXPolyMatrixAddr));",
                "Filter_Submit(*reinterpret_cast<void**>(self->field_18), reinterpret_cast<const void*>(kFilterXPolyMatrixAddr));",
            ),
            "count_1_two_vertices",
        ),
        (
            "wrong_uv_parity",
            src_text.replace("if ((i & 1) != 0)", "if ((i & 1) == 0)"),
            "count_3_odd_and_even",
        ),
    ]

    mutant_dir = out_dir / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    case_by_name = {c["name"]: c for c in cases}

    results = []
    for name, mutated_cpp, target_case_name in mutants:
        if mutated_cpp == src_text:
            raise RuntimeError(f"Mutant replacement failed for {name}")
        mut_src = mutant_dir / f"{name}.cpp"
        mut_src.write_text(mutated_cpp, encoding="utf-8")
        mut_code, mut_rodata, _ = compile_candidate(mutant_dir, source=mut_src, name=name)

        fx = case_by_name[target_case_name]
        orig = Machine(image, None, b"", fx).run()
        mut = Machine(image, mut_code, mut_rodata, fx).run()
        diffs = _compare_states(orig, mut, expect_return=True)
        results.append({
            "name": name,
            "case": target_case_name,
            "detected": len(diffs) > 0,
            "diff_count": len(diffs),
            "sample_diff": diffs[0] if diffs else None,
        })
    return results


def run(code_path: Path, out_dir: Path, overwrite: bool = False) -> dict:
    """Run compilation, differential comparison, ABI checks, and negative controls."""
    image = verify_reference(code_path)

    if out_dir.exists():
        if not overwrite:
            raise FileExistsError(f"Output directory already exists: {out_dir} (pass --overwrite)")
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    code, rodata, compile_info = compile_candidate(out_dir)
    cases = build_test_cases()

    case_reports = []
    all_passed = True
    for fx in cases:
        expect_return = fx["count"] != 0
        orig = Machine(image, None, b"", fx).run()
        cand = Machine(image, code, rodata, fx).run()
        diffs = _compare_states(orig, cand, expect_return=expect_return)
        passed = len(diffs) == 0
        if not passed:
            all_passed = False
        case_reports.append({
            "name": fx["name"],
            "count": fx["count"],
            "expect_return": expect_return,
            "passed": passed,
            "vertex_count": len(cand["vertices"]),
            "call_count": len(cand["calls"]),
            "diffs": diffs,
        })

    negative_controls = _run_negative_controls(image, out_dir, cases)
    if not all(nc["detected"] for nc in negative_controls):
        all_passed = False

    report = {
        "function": "FilterXPoly_func_00348548",
        "address": f"0x{FUNC:08x}",
        "span_size": SPAN_SIZE,
        "candidate_size": compile_info["candidate_size"],
        "compile_info": compile_info,
        "passed": all_passed,
        "cases": case_reports,
        "negative_controls": negative_controls,
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--code-bin",
        type=Path,
        default=ROOT / "extracted/exefs/code.bin",
        help="Path to pinned extracted/exefs/code.bin",
    )
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT_DIR,
        help="Output directory for compiled objects and report.json",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite existing output directory",
    )
    args = parser.parse_args(argv)

    report = run(args.code_bin, args.output_dir, overwrite=args.overwrite)
    print(
        f"FilterXPoly_func_00348548: passed={report['passed']} "
        f"candidate_size={report['candidate_size']}B (orig={report['span_size']}B) "
        f"cases={sum(c['passed'] for c in report['cases'])}/{len(report['cases'])} "
        f"mutants={sum(m['detected'] for m in report['negative_controls'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
