#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for func_00142bf0 (0x00142BF0..0x00143B98)."""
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

FUNC = 0x00142BF0
SPAN_END = 0x00143B98
SPAN_SIZE = SPAN_END - FUNC  # 4,008 bytes

REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

TEXT, TEXT_SIZE = 0x00100000, 0x00400000
INJECT, INJECT_SIZE = 0x01000000, 0x00010000
INJECT_MAIN = INJECT + 0x0000
RODATA_BASE = INJECT + 0x4000
RETURN = INJECT + 0xF000

DATA, DATA_SIZE = 0x02000000, 0x00040000
STACK, STACK_SIZE = 0x08000000, 0x00010000
ENTRY_SP = STACK + 0x8000

LCD_GPU_STATE_PTR_ADDR = 0x004655C0
GPU_CMD_CURSOR_ADDR = 0x004652A0
GPU_CMD_END_ADDR = 0x004652A4

GPU_STATE_ADDR = DATA + 0x1000
REGS_ADDR = GPU_STATE_ADDR + 0x770
REGS_SIZE = 0x80
CFG_ADDR = DATA + 0x2000
CMD_RING_ADDR = DATA + 0x3000

CALLEE_ADDRESSES = {
    "func_00147994": 0x00147994,
    "func_002aa938": 0x002AA938,
}
ADDR_TO_CALLEE = {addr: name for name, addr in CALLEE_ADDRESSES.items()}

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00142bf0_candidate.cpp"
DEFAULT_OUTPUT_DIR = ROOT / "build/h18_00142bf0_experiment"

SENTINEL_R4_R11 = [0x44440004 + i for i in range(8)]
SENTINEL_D8_D15 = [0xD8D8000000000008 + (i << 40) + i for i in range(8)]


def _extract_rodata(obj_path: Path) -> tuple[bytes, dict[int, int]]:
    """Extract concatenated .rodata* section contents and per-section base offsets."""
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
    sec_offsets: dict[int, int] = {}
    for idx, sec in enumerate(sections):
        name_off = sec[0]
        name_end = shstrtab.find(b"\x00", name_off)
        name = shstrtab[name_off:name_end].decode("latin1")
        if name.startswith(".rodata"):
            sec_offsets[idx] = len(rodata)
            rodata.extend(data[sec[4] : sec[4] + sec[5]])
    return bytes(rodata), sec_offsets


def _reloc_section_map(obj_path: Path, text_shndx: int = 1) -> dict[int, tuple[int, int]]:
    """Map .text relocation offset -> (sym_type, st_shndx) from ELF32 .rel.text."""
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr_off, shstr_size = sections[e_shstrndx][4], sections[e_shstrndx][5]
    shstrtab = data[shstr_off : shstr_off + shstr_size]

    symtab = None
    rel_text = None
    for idx, sec in enumerate(sections):
        name_end = shstrtab.find(b"\x00", sec[0])
        name = shstrtab[sec[0] : name_end].decode("latin1")
        if sec[1] == 2:  # SHT_SYMTAB
            symtab = sec
        elif name == ".rel.text":
            rel_text = sec
        elif name == ".text":
            text_shndx = idx

    result: dict[int, tuple[int, int]] = {}
    if symtab is None or rel_text is None:
        return result
    sym_off = symtab[4]
    rel_off, rel_size, rel_entsize = rel_text[4], rel_text[5], rel_text[9] or 8
    for pos in range(0, rel_size, rel_entsize):
        r_offset, r_info = struct.unpack_from("<II", data, rel_off + pos)
        sym_idx = r_info >> 8
        st_info, _, st_shndx = struct.unpack_from("<BBH", data, sym_off + sym_idx * 16 + 12)
        result[r_offset] = (st_shndx, text_shndx)
    return result


def _patch_function_relocs(
    raw_code: bytes,
    relocs: list,
    base_addr: int,
    rodata: bytes,
    rodata_sec_offsets: dict[int, int],
    rel_sec_map: dict[int, tuple[int, int]],
) -> bytes:
    staged = bytearray(raw_code)
    for reloc in relocs:
        if reloc.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
            target = CALLEE_ADDRESSES.get(reloc.symbol_name)
            if target is None:
                raise ValueError(f"Unexpected external call relocation: {reloc}")
            insn = struct.unpack_from("<I", staged, reloc.offset)[0]
            pc = base_addr + reloc.offset + 8
            imm24 = ((target - pc) >> 2) & 0x00FFFFFF
            struct.pack_into("<I", staged, reloc.offset, (insn & 0xFF000000) | imm24)
        elif reloc.relocation_type == 2:  # R_ARM_ABS32
            addend = struct.unpack_from("<I", staged, reloc.offset)[0]
            st_shndx, text_shndx = rel_sec_map.get(reloc.offset, (-1, -2))
            if reloc.symbol_name == "" and st_shndx == text_shndx:
                struct.pack_into("<I", staged, reloc.offset, base_addr + addend)
            elif reloc.symbol_name == "" and st_shndx in rodata_sec_offsets:
                ro_off = rodata_sec_offsets[st_shndx] + addend
                struct.pack_into("<I", staged, reloc.offset, RODATA_BASE + ro_off)
            elif reloc.symbol_name == "" and addend < len(rodata):
                struct.pack_into("<I", staged, reloc.offset, RODATA_BASE + addend)
            else:
                raise ValueError(
                    f"Unsupported R_ARM_ABS32 relocation: {reloc}, addend={addend:#x}, shndx={st_shndx}"
                )
        else:
            raise ValueError(f"Unsupported relocation type: {reloc}")
    return bytes(staged)


def compile_candidate(
    out_dir: Path, source: Path = SOURCE, name: str = "candidate"
) -> tuple[bytes, bytes, dict]:
    """Compile the C++ candidate and patch relocations for Unicorn execution."""
    obj_path = out_dir / f"{name}.o"
    res = compile_tu_armv6k(source, obj_path, ROOT)
    if res.returncode:
        raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

    extracted = extract_elf_functions_detailed(obj_path)
    rodata, rodata_sec_offsets = _extract_rodata(obj_path)
    rel_sec_map = _reloc_section_map(obj_path)
    item = extracted.get("h18_00142bf0_candidate")
    if item is None:
        raise ValueError("h18_00142bf0_candidate symbol missing from compiled object")
    raw_code, relocs = item
    code = _patch_function_relocs(
        raw_code, relocs, INJECT_MAIN, rodata, rodata_sec_offsets, rel_sec_map
    )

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
    """Verify code.bin matches the pinned SHA-256, size, and func_00142bf0 bounds."""
    image = Path(code_path).read_bytes()
    if len(image) != EXPECTED_CODE_SIZE:
        raise ValueError(
            f"code.bin size mismatch: expected {EXPECTED_CODE_SIZE}, got {len(image)}"
        )
    actual_sha = hashlib.sha256(image).hexdigest()
    if actual_sha != REFERENCE_SHA256:
        raise ValueError(
            f"code.bin SHA-256 mismatch: expected {REFERENCE_SHA256}, got {actual_sha}"
        )
    off = FUNC - TEXT
    span = image[off : off + SPAN_SIZE]
    if len(span) != SPAN_SIZE:
        raise ValueError("func_00142bf0 span truncated")
    if span[:4] != bytes.fromhex("f05f2de9"):
        raise ValueError(f"Unexpected prologue at 0x{FUNC:08x}: {span[:4].hex()}")
    return image


class Machine:
    """Unicorn ARMv6K harness with stubbed callees for func_00142bf0."""

    def __init__(
        self,
        image: bytes,
        cand_code: bytes | None,
        rodata: bytes,
        fx: dict,
    ):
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

        # Pinned globals
        self.uc.mem_write(LCD_GPU_STATE_PTR_ADDR, struct.pack("<I", GPU_STATE_ADDR))
        cmd_cursor = CMD_RING_ADDR + fx.get("cmd_cursor_off", 0)
        cmd_end = CMD_RING_ADDR + fx.get("cmd_end_off", 0x40)
        self.uc.mem_write(GPU_CMD_CURSOR_ADDR, struct.pack("<I", cmd_cursor))
        self.uc.mem_write(GPU_CMD_END_ADDR, struct.pack("<I", cmd_end))

        # Populate GPU state
        self.uc.mem_write(GPU_STATE_ADDR + 0xF8, struct.pack("<I", fx.get("mode_flag", 0)))
        screen = fx["screen"]
        self.uc.mem_write(GPU_STATE_ADDR + 0x104 + screen, struct.pack("<B", fx["present"]))

        # Seed LcdRegisterBlock with sentinel/initial patterns to verify bitmasking
        init_regs = bytearray(REGS_SIZE)
        for off in range(0, REGS_SIZE, 4):
            struct.pack_into("<I", init_regs, off, 0xA5000000 | off)
        struct.pack_into("<I", init_regs, 0x00, fx.get("init_flags", 0x07))
        struct.pack_into("<I", init_regs, 0x14, 0xC0000123)
        struct.pack_into("<I", init_regs, 0x54, 0x80000456)
        struct.pack_into("<I", init_regs, 0x74, 0x40000789)
        self.uc.mem_write(REGS_ADDR, bytes(init_regs))

        # Populate LcdRenderConfig (0x6C bytes)
        cfg = bytearray(0x6C)
        struct.pack_into("<I", cfg, 0x00, fx.get("mode_00", 0x2600))
        struct.pack_into("<I", cfg, 0x04, fx.get("mode_04", 0x2600))
        struct.pack_into("<I", cfg, 0x08, fx.get("format_08", 0x2901))
        struct.pack_into("<I", cfg, 0x0C, fx.get("format_0c", 0x812D))
        struct.pack_into("<i", cfg, 0x14, fx.get("field_14", 3))
        for idx, color_val in enumerate(fx.get("colors", [0.25, 0.5, 0.75, 1.0])):
            struct.pack_into("<f", cfg, 0x18 + idx * 4, color_val)
        alpha_bits = fx.get("alpha_bits")
        if alpha_bits is not None:
            struct.pack_into("<I", cfg, 0x28, alpha_bits)
        else:
            struct.pack_into("<f", cfg, 0x28, fx.get("alpha_28", 0.5))
        struct.pack_into("<I", cfg, 0x34, fx.get("address_34", 0x18000000))
        struct.pack_into("<I", cfg, 0x40, fx.get("field_40", 400))
        struct.pack_into("<I", cfg, 0x44, fx.get("field_44", 240))
        struct.pack_into("<I", cfg, 0x48, fx.get("mode_48", 0x1906))
        struct.pack_into("<I", cfg, 0x50, fx.get("field_50", 0xAB))
        struct.pack_into("<I", cfg, 0x68, fx.get("count_68", 4))
        self.uc.mem_write(CFG_ADDR, bytes(cfg))

        if cand_code is not None:
            self.uc.mem_write(INJECT_MAIN, cand_code)
            if rodata:
                self.uc.mem_write(RODATA_BASE, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT_MAIN))

        self.calls: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, CFG_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R1, screen)
        self.uc.reg_write(arm.UC_ARM_REG_R2, 0x22220002)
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

        r0, r1, r2 = self._r(0), self._r(1), self._r(2)
        lr = self._r(14)

        if name == "func_00147994":
            phys = (r0 & 0x0FFFFFFF) | 0x20000000
            self.calls.append({"fn": name, "addr": r0, "ret": phys})
            uc.reg_write(arm.UC_ARM_REG_R0, phys)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_002aa938":
            payload = self._read(r2, r1 * 4).hex() if r2 != 0 and r1 <= 16 else None
            self.calls.append(
                {"fn": name, "reg": r0, "count": r1, "data_ptr": r2, "payload": payload}
            )
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

    def execute(self) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN, count=200_000)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"uc_error": str(exc)}

        r4_r11 = [self._r(4 + i) for i in range(8)]
        d8_d15 = [self.uc.reg_read(getattr(arm, f"UC_ARM_REG_D{8 + i}")) for i in range(8)]
        abi_ok = (
            r4_r11 == SENTINEL_R4_R11
            and d8_d15 == SENTINEL_D8_D15
            and self._r(13) == ENTRY_SP
        )
        return {
            "stopped": self.stopped,
            "fault": self.fault,
            "r0": self._r(0),
            "abi_ok": abi_ok,
            "regs_hex": self._read(REGS_ADDR, REGS_SIZE).hex(),
            "cmd_cursor": self._u32(GPU_CMD_CURSOR_ADDR),
            "cmd_ring_hex": self._read(CMD_RING_ADDR, 0x40).hex(),
            "calls": self.calls,
        }


def build_test_cases() -> list[dict]:
    return [
        {
            "name": "screen0_active_3d_6e00_cmd_ring",
            "screen": 0,
            "present": 1,
            "address_34": 0x18100000,
            "mode_48": 0x1906,
            "mode_flag": 0x6E00,
            "mode_00": 0x2601,
            "mode_04": 0x2702,
            "format_08": 0x2901,
            "format_0c": 0x8370,
            "alpha_28": 0.5,
            "field_14": 5,
            "count_68": 3,
            "field_50": 0x5A,
        },
        {
            "name": "screen0_mode_6040",
            "screen": 0,
            "present": 1,
            "address_34": 0x18200000,
            "mode_48": 0x6040,
            "alpha_28": 1.0,
            "field_50": 0x0C,
        },
        {
            "name": "screen0_mode_6050",
            "screen": 0,
            "present": 1,
            "address_34": 0x18300000,
            "mode_48": 0x6050,
            "alpha_28": 0.25,
            "field_50": 0x07,
        },
        {
            "name": "screen0_invalid_mode_updates_extra",
            "screen": 0,
            "present": 1,
            "address_34": 0x18400000,
            "mode_48": 0x9999,
            "field_50": 0x0B,
        },
        {
            "name": "screen0_cmd_ring_full",
            "screen": 0,
            "present": 1,
            "address_34": 0x18500000,
            "mode_48": 0x6700,
            "cmd_cursor_off": 0x40,
            "cmd_end_off": 0x40,
        },
        {
            "name": "screen1_active_675a",
            "screen": 1,
            "present": 1,
            "address_34": 0x18600000,
            "mode_48": 0x675A,
            "mode_flag": 0x0000,
            "mode_00": 0x2600,
            "mode_04": 0x2700,
            "format_08": 0x812D,
            "format_0c": 0x812F,
            "alpha_28": 0.0,
            "field_14": -1,
            "field_50": 0x0E,
        },
        {
            "name": "screen1_invalid_mode_preserves_extra",
            "screen": 1,
            "present": 1,
            "address_34": 0x18700000,
            "mode_48": 0x6040,
            "field_50": 0x09,
        },
        {
            "name": "screen1_mode_6050",
            "screen": 1,
            "present": 1,
            "address_34": 0x18800000,
            "mode_48": 0x6050,
            "field_50": 0x03,
        },
        {
            "name": "screen2_active_675b_negative_alpha",
            "screen": 2,
            "present": 1,
            "address_34": 0x18900000,
            "mode_48": 0x675B,
            "mode_04": 0x2601,
            "alpha_28": -20.0,
            "field_50": 0x0D,
        },
        {
            "name": "screen2_invalid_mode_preserves_extra",
            "screen": 2,
            "present": 1,
            "address_34": 0x18A00000,
            "mode_48": 0xDEAD,
            "field_50": 0x04,
        },
        {
            "name": "screen2_disabled_present_0",
            "screen": 2,
            "present": 0,
            "address_34": 0x18B00000,
        },
        {
            "name": "screen1_present_zero_address",
            "screen": 1,
            "present": 1,
            "address_34": 0,
        },
        {
            "name": "screen3_disabled_returns_501",
            "screen": 3,
            "present": 0,
            "address_34": 0x18C00000,
        },
        {
            "name": "screen3_active_returns_0",
            "screen": 3,
            "present": 1,
            "address_34": 0x18D00000,
        },
        {
            "name": "screen0_alpha_clamp_and_nan",
            "screen": 0,
            "present": 1,
            "address_34": 0x18E00000,
            "mode_48": 0x190A,
            "mode_04": 0x2703,
            "alpha_bits": 0x7FC00000,
        },
    ]


def _compare_results(orig: dict, cand: dict) -> list[str]:
    diffs: list[str] = []
    for key in ("stopped", "fault", "r0", "regs_hex", "cmd_cursor", "cmd_ring_hex", "calls"):
        if orig[key] != cand[key]:
            diffs.append(f"{key} mismatch")
    if not orig["abi_ok"]:
        diffs.append("original abi_ok=False")
    if not cand["abi_ok"]:
        diffs.append("candidate abi_ok=False")
    return diffs


def run_negative_controls(
    image: bytes, cases: list[dict], out_dir: Path
) -> list[dict]:
    mutants = [
        ("null_submit_data", "H18_MUTANT_NULL_SUBMIT_DATA"),
        ("extra_before_mode_check", "H18_MUTANT_EXTRA_BEFORE_MODE"),
        ("wrong_screen_return", "H18_MUTANT_WRONG_SCREEN_RETURN"),
    ]
    mutant_dir = out_dir / "mutants"
    mutant_dir.mkdir(parents=True, exist_ok=True)
    source_abs = str(SOURCE.resolve()).replace("\\", "/")

    results: list[dict] = []
    for name, macro in mutants:
        mutant_src = mutant_dir / f"{name}.cpp"
        mutant_src.write_text(
            f"#define {macro} 1\n#include \"{source_abs}\"\n",
            encoding="utf-8",
        )
        m_code, m_rodata, _ = compile_candidate(mutant_dir, mutant_src, name=name)
        detected_in: list[str] = []
        for fx in cases:
            orig = Machine(image, None, b"", fx).execute()
            cand = Machine(image, m_code, m_rodata, fx).execute()
            if _compare_results(orig, cand):
                detected_in.append(fx["name"])
        results.append(
            {
                "name": name,
                "macro": macro,
                "detected": len(detected_in) > 0,
                "detected_cases": detected_in,
            }
        )
    return results


def run(code_path: Path, out_dir: Path, overwrite: bool = False) -> dict:
    if out_dir.exists():
        if not overwrite:
            raise FileExistsError(
                f"Output directory already exists: {out_dir} (pass --overwrite)"
            )
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    image = verify_reference(code_path)
    cand_code, rodata, cand_info = compile_candidate(out_dir)
    cases = build_test_cases()

    case_reports: list[dict] = []
    all_passed = True
    for fx in cases:
        orig = Machine(image, None, b"", fx).execute()
        cand = Machine(image, cand_code, rodata, fx).execute()
        diffs = _compare_results(orig, cand)
        passed = len(diffs) == 0
        if not passed:
            all_passed = False
        case_reports.append(
            {
                "name": fx["name"],
                "screen": fx["screen"],
                "passed": passed,
                "diffs": diffs,
                "r0": cand["r0"],
                "call_count": len(cand["calls"]),
                "abi_ok": cand["abi_ok"],
            }
        )

    neg_controls = run_negative_controls(image, cases, out_dir)
    if not all(item["detected"] for item in neg_controls):
        all_passed = False

    report = {
        "function": "func_00142bf0",
        "address_range": f"0x{FUNC:08X}..0x{SPAN_END:08X}",
        "span_size": SPAN_SIZE,
        **cand_info,
        "passed": all_passed,
        "cases": case_reports,
        "negative_controls": neg_controls,
    }
    (out_dir / "report.json").write_text(
        json.dumps(report, indent=2) + "\n", encoding="utf-8"
    )
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for func_00142bf0."
    )
    parser.add_argument(
        "--code-bin",
        type=Path,
        default=ROOT / "extracted/exefs/code.bin",
        help="Path to pinned code.bin reference image.",
    )
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT_DIR,
        help="Directory to write compiled objects and report.json.",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite output directory if it already exists.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    try:
        report = run(args.code_bin, args.output_dir, overwrite=args.overwrite)
    except Exception as exc:
        print(f"ERROR: {exc}", file=sys.stderr)
        return 1
    print(
        f"func_00142bf0 differential: passed={report['passed']}, "
        f"candidate_size={report['candidate_size']} B, "
        f"cases={sum(c['passed'] for c in report['cases'])}/{len(report['cases'])}, "
        f"mutants={sum(m['detected'] for m in report['negative_controls'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
