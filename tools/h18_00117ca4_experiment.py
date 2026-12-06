#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for titleDbgBg_func_00117ca4 (0x00117CA4..0x001181B0)."""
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

FUNC = 0x00117CA4
BODY_END = 0x00118050
INIT_FUNC = 0x00118070
CLEANUP_FUNC = 0x00118198
SPAN_END = 0x001181B0
SPAN_SIZE = SPAN_END - FUNC  # 1292 bytes
BODY_SIZE = BODY_END - FUNC  # 940 bytes

REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

TEXT, TEXT_SIZE = 0x00100000, 0x00400000
INJECT, INJECT_SIZE = 0x01000000, 0x00010000
INJECT_MAIN = INJECT + 0x0000
INJECT_INIT = INJECT + 0x1000
INJECT_CLEANUP = INJECT + 0x2000
RODATA_BASE = INJECT + 0x4000
CB_124C = INJECT + 0xE000
CB_12AC = INJECT + 0xE010
RETURN = INJECT + 0xF000

DATA, DATA_SIZE = 0x02000000, 0x00040000
STACK, STACK_SIZE = 0x08000000, 0x00010000
ENTRY_SP = STACK + 0x8000

FRAME_TEX_PTR_ADDR = 0x0043E278
GPU_STATE_PTR_ADDR = 0x0044EA00
TITLE_DBG_BG_WORK_PTR_ADDR = 0x0044E2E8

WORK_ADDR = DATA + 0x0100
TEX0_ADDR = DATA + 0x2000
TEX1_ADDR = DATA + 0x2100
TARGET_TEX_ADDR = DATA + 0x2200
GPU_STATE_ADDR = DATA + 0x4000
ALLOC_ARENA_BASE = DATA + 0x8000
FIELD_F10_PTR = DATA + 0xC000

CALLEE_ADDRESSES = {
    "Title_UpdateTextureSize": 0x002BFC88,
    "Camp_GetAspectScale": 0x002B9CF8,
    "UiGpu_SetViewportParams": 0x002C5F7C,
    "UiGpu_SetRenderMode": 0x002C5FA4,
    "Ui_DrawModel": 0x002C1D3C,
    "Title_DrawQuad": 0x002BA520,
    "AsdMem_AllocAlign": 0x002C4B84,
    "AsdString_Format": 0x002BE7FC,
    "AsdTask_Create": 0x002C5978,
    "AsdTask_Register": 0x002C4C00,
    "battle_func_002c45b8": 0x002C45B8,
}
ADDR_TO_CALLEE = {addr: name for name, addr in CALLEE_ADDRESSES.items()}

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00117ca4_candidate.cpp"
DEFAULT_OUTPUT_DIR = ROOT / "build/h18_00117ca4_experiment"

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


def _patch_function_relocs(
    raw_code: bytes, relocs: list, base_addr: int, rodata: bytes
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
            if reloc.symbol_name == "" and addend < len(rodata):
                struct.pack_into("<I", staged, reloc.offset, RODATA_BASE + addend)
            else:
                raise ValueError(
                    f"Unsupported R_ARM_ABS32 relocation: {reloc}, addend={addend:#x}"
                )
        else:
            raise ValueError(f"Unsupported relocation type: {reloc}")
    return bytes(staged)


def compile_candidate(
    out_dir: Path, source: Path = SOURCE, name: str = "candidate"
) -> tuple[dict[str, bytes], bytes, dict]:
    """Compile the C++ candidate and patch relocations for Unicorn execution."""
    obj_path = out_dir / f"{name}.o"
    res = compile_tu_armv6k(source, obj_path, ROOT)
    if res.returncode:
        raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

    extracted = extract_elf_functions_detailed(obj_path)
    rodata = _extract_rodata(obj_path)

    slots = {
        "titleDbgBg_func_00117ca4": INJECT_MAIN,
        "titleDbgBg_init_00118070": INJECT_INIT,
        "titleDbgBg_cleanup_00118198": INJECT_CLEANUP,
    }
    codes: dict[str, bytes] = {}
    reloc_counts: dict[str, int] = {}
    for sym, base_addr in slots.items():
        item = extracted.get(sym)
        if item is None:
            raise ValueError(f"{sym} symbol missing from compiled object")
        raw_code, relocs = item
        codes[sym] = _patch_function_relocs(raw_code, relocs, base_addr, rodata)
        reloc_counts[sym] = len(relocs)

    main_code = codes["titleDbgBg_func_00117ca4"]
    info = {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj_path.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(main_code).hexdigest(),
        "candidate_size": len(main_code),
        "init_size": len(codes["titleDbgBg_init_00118070"]),
        "cleanup_size": len(codes["titleDbgBg_cleanup_00118198"]),
        "rodata_size": len(rodata),
        "relocation_counts": reloc_counts,
    }
    return codes, rodata, info


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin matches the pinned SHA-256, size, and titleDbgBg_func_00117ca4 bounds."""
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
        raise ValueError("titleDbgBg_func_00117ca4 span truncated")
    if span[:4] != bytes.fromhex("f0412de9"):
        raise ValueError(f"Unexpected prologue at 0x{FUNC:08x}: {span[:4].hex()}")
    return image


class Machine:
    """Unicorn ARMv6K harness with stubbed callees for titleDbgBg_func_00117ca4 and helpers."""

    def __init__(
        self,
        image: bytes,
        codes: dict[str, bytes] | None,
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

        # Globals
        self.uc.mem_write(FRAME_TEX_PTR_ADDR, struct.pack("<I", WORK_ADDR))
        self.uc.mem_write(GPU_STATE_PTR_ADDR, struct.pack("<I", GPU_STATE_ADDR))
        self.uc.mem_write(
            TITLE_DBG_BG_WORK_PTR_ADDR,
            struct.pack("<I", fx.get("initial_work_ptr", 0)),
        )

        # Populate TitleDbgBgView
        self.uc.mem_write(WORK_ADDR + 0xEE4, struct.pack("<B", fx["field_ee4"]))
        quad_floats = fx["quad_floats"]
        for i, val in enumerate(quad_floats):
            self.uc.mem_write(WORK_ADDR + 0xEE8 + i * 4, struct.pack("<f", val))
        self.uc.mem_write(WORK_ADDR + 0xF10, struct.pack("<I", FIELD_F10_PTR))
        self.uc.mem_write(WORK_ADDR + 0xF14, struct.pack("<f", fx["field_f14"]))
        self.uc.mem_write(WORK_ADDR + 0xF18, struct.pack("<i", fx["field_f18"]))
        self.uc.mem_write(WORK_ADDR + 0xF1C, struct.pack("<B", fx["field_f1c"]))
        self.uc.mem_write(WORK_ADDR + 0xF20, struct.pack("<I", TEX0_ADDR))
        self.uc.mem_write(WORK_ADDR + 0xF24, struct.pack("<I", TEX1_ADDR))
        self.uc.mem_write(WORK_ADDR + 0xFDC, struct.pack("<I", TARGET_TEX_ADDR))

        # Populate textures
        self.uc.mem_write(TEX0_ADDR + 0x14, struct.pack("<2i", 100, 100))
        self.uc.mem_write(TEX1_ADDR + 0x14, struct.pack("<2i", 120, 120))
        self.uc.mem_write(TARGET_TEX_ADDR + 0x14, struct.pack("<2i", 64, 64))
        self.uc.mem_write(TARGET_TEX_ADDR + 0x3C, struct.pack("<2I", 0xAA, 0xBB))

        # Populate GPU state lists (+0x124C and +0x12AC)
        for off, cfg, cb_addr in (
            (0x124C, fx["list_124c"], CB_124C),
            (0x12AC, fx["list_12ac"], CB_12AC),
        ):
            base = GPU_STATE_ADDR + off
            self.uc.mem_write(base + 0x00, struct.pack("<I", cfg["index"]))
            for idx, val in enumerate(cfg["table"]):
                self.uc.mem_write(base + 0x08 + idx * 4, struct.pack("<I", val))
            self.uc.mem_write(base + 0x18, struct.pack("<B", cfg["dirty"]))
            self.uc.mem_write(base + 0x1C, struct.pack("<I", cb_addr))

        if codes is not None:
            self.uc.mem_write(INJECT_MAIN, codes["titleDbgBg_func_00117ca4"])
            self.uc.mem_write(INJECT_INIT, codes["titleDbgBg_init_00118070"])
            self.uc.mem_write(INJECT_CLEANUP, codes["titleDbgBg_cleanup_00118198"])
            if rodata:
                self.uc.mem_write(RODATA_BASE, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT_MAIN))
            self.uc.mem_write(INIT_FUNC, arm_branch(INIT_FUNC, INJECT_INIT))
            self.uc.mem_write(CLEANUP_FUNC, arm_branch(CLEANUP_FUNC, INJECT_CLEANUP))

        self.fx = fx
        self.alloc_cursor = ALLOC_ARENA_BASE
        self.calls: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, fx["mode"])
        self.uc.reg_write(arm.UC_ARM_REG_R1, 0x11110001)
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

    def _s_bits(self, s_idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_S{s_idx}")) & 0xFFFFFFFF

    def _read(self, addr: int, size: int) -> bytes:
        return bytes(self.uc.mem_read(addr, size))

    def _u32(self, addr: int) -> int:
        return struct.unpack("<I", self._read(addr, 4))[0]

    def _cstr(self, addr: int) -> str:
        raw = self._read(addr, 64)
        end = raw.find(b"\x00")
        return (raw[:end] if end >= 0 else raw).decode("latin1")

    def _hook_code(self, uc, address, size, _):
        if address == RETURN:
            self.stopped = True
            uc.emu_stop()
            return

        if address in (CB_124C, CB_12AC):
            r0 = self._r(0)
            lr = self._r(14)
            cb_name = "cb_124c" if address == CB_124C else "cb_12ac"
            self.calls.append({"fn": cb_name, "arg": r0})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        name = ADDR_TO_CALLEE.get(address)
        if name is None:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        sp = self._r(13)
        lr = self._r(14)

        if name == "Title_UpdateTextureSize":
            src_w, src_h = struct.unpack("<2i", self._read(r0 + 0x14, 8))
            self.calls.append({"fn": name, "src": r0, "dst": r1, "w": src_w, "h": src_h})
            # Simulate scaling/updating dst size deterministically
            uc.mem_write(r1 + 0x14, struct.pack("<2i", src_w // 2, src_h // 2))
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "Camp_GetAspectScale":
            s0_bits, s1_bits = self._s_bits(0), self._s_bits(1)
            ret_f = self.fx["aspect_scale"]
            self.calls.append({"fn": name, "s0": f"0x{s0_bits:08x}", "s1": f"0x{s1_bits:08x}"})
            uc.reg_write(arm.UC_ARM_REG_S0, struct.unpack("<I", struct.pack("<f", ret_f))[0])
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "UiGpu_SetViewportParams":
            ret_ptr = self.fx["viewport_ret"]
            self.calls.append({"fn": name, "a0": r0, "a1": r1, "ret": ret_ptr})
            uc.reg_write(arm.UC_ARM_REG_R0, ret_ptr)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "UiGpu_SetRenderMode":
            ret_ptr = self.fx["render_mode_rets"].get((r0, r1, r2), 0x05000000 | (r0 << 8) | (r1 << 4) | r2)
            self.calls.append({"fn": name, "a0": r0, "a1": r1, "a2": r2, "ret": ret_ptr})
            uc.reg_write(arm.UC_ARM_REG_R0, ret_ptr)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "Ui_DrawModel":
            self.calls.append({"fn": name, "gpu_state": r0, "model": r1})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "Title_DrawQuad":
            s_bits = [f"0x{self._s_bits(i):08x}" for i in range(16)]
            t_bits = [f"0x{self._u32(sp + i * 4):08x}" for i in range(4)]
            self.calls.append({
                "fn": name,
                "args": [r0, r1, r2, r3],
                "s_bits": s_bits,
                "t_bits": t_bits,
            })
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "AsdMem_AllocAlign":
            flag = self._u32(sp)
            ptr = self.alloc_cursor
            self.alloc_cursor += 0x100
            uc.mem_write(ptr, b"\xA5" * r3)
            self.calls.append({"fn": name, "a0": r0, "a1": r1, "a2": r2, "size": r3, "flag": flag, "ret": ptr})
            uc.reg_write(arm.UC_ARM_REG_R0, ptr)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "AsdString_Format":
            self.calls.append({"fn": name, "dst": r0, "fmt": self._cstr(r1), "s1": r2, "s2": r3})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "AsdTask_Create":
            s0, s1, s2 = self._u32(sp), self._u32(sp + 4), self._u32(sp + 8)
            task_ptr = DATA + 0xD000
            self.calls.append({
                "fn": name,
                "name": self._cstr(r0),
                "prio": r1,
                "a2": r2,
                "a3": r3,
                "calc": s0,
                "draw": s1,
                "a6": s2,
                "ret": task_ptr,
            })
            uc.reg_write(arm.UC_ARM_REG_R0, task_ptr)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "AsdTask_Register":
            s0, s1, s2, s3 = self._u32(sp), self._u32(sp + 4), self._u32(sp + 8), self._u32(sp + 12)
            self.calls.append({
                "fn": name,
                "name": self._cstr(r0),
                "type": r1,
                "a2": r2,
                "a3": r3,
                "fn_ptr": s0,
                "a5": s1,
                "a6": s2,
                "task": s3,
            })
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "battle_func_002c45b8":
            self.calls.append({"fn": name, "task": r0, "a1": r1})
            self.stopped = True
            uc.emu_stop()
            return

    def _read_gpu_list(self, off: int) -> dict:
        base = GPU_STATE_ADDR + off
        return {
            "index": self._u32(base + 0x00),
            "table": [self._u32(base + 0x08 + i * 4) for i in range(4)],
            "dirty": self._read(base + 0x18, 1)[0],
        }

    def run(self, entry: int = FUNC, max_steps: int = 50_000) -> dict:
        try:
            self.uc.emu_start(entry, RETURN, count=max_steps)
        except unicorn.UcError as exc:
            if self.fault is None:
                self.fault = {"error": str(exc)}
        if self.fault is None and self._r(15) == RETURN:
            self.stopped = True

        tex0 = struct.unpack("<2i", self._read(TEX0_ADDR + 0x14, 8))
        tex1 = struct.unpack("<2i", self._read(TEX1_ADDR + 0x14, 8))
        target_wh = struct.unpack("<2i", self._read(TARGET_TEX_ADDR + 0x14, 8))
        target_3c40 = struct.unpack("<2I", self._read(TARGET_TEX_ADDR + 0x3C, 8))

        abi = {
            "sp": self._r(13),
            "r4_r11": [self._r(4 + i) for i in range(8)],
            "d8_d15": [self.uc.reg_read(getattr(arm, f"UC_ARM_REG_D{8 + i}")) for i in range(8)],
        }

        return {
            "stopped": self.stopped,
            "fault": self.fault,
            "calls": self.calls,
            "tex0_wh": list(tex0),
            "tex1_wh": list(tex1),
            "target_wh": list(target_wh),
            "target_3c40": list(target_3c40),
            "list_124c": self._read_gpu_list(0x124C),
            "list_12ac": self._read_gpu_list(0x12AC),
            "work_ptr": self._u32(TITLE_DBG_BG_WORK_PTR_ADDR),
            "abi": abi,
        }


def build_test_cases() -> list[dict]:
    """Deterministic test cases covering mode, ee4, f18, f1c, and GPU list dirty/clean states."""
    base = {
        "mode": 1,
        "field_ee4": 0,
        "field_f14": 0.5,
        "field_f18": 0,
        "field_f1c": 1,
        "quad_floats": [1.0, 2.0, 3.0, 4.0, 10.0, 20.0, 30.0, 40.0],
        "aspect_scale": 1.25,
        "viewport_ret": 0x04000010,
        "render_mode_rets": {
            (6, 7, 0): 0x05000067,
            (6, 1, 0): 0x05000061,
            (6, 1, 2): 0x05000612,
        },
        "list_124c": {"index": 1, "table": [0x04000000, 0x04000001, 0, 0], "dirty": 0},
        "list_12ac": {"index": 1, "table": [0x05000000, 0x05000001, 0, 0], "dirty": 0},
    }
    specs = [
        ("mode_1_ee4_0_f18_0_f1c_1", {}),
        ("mode_0_ee4_0_f18_1_f1c_0", {"mode": 0, "field_f18": 1, "field_f1c": 0}),
        (
            "mode_1_ee4_1_f18_2_dirty",
            {
                "mode": 1,
                "field_ee4": 1,
                "field_f18": 2,
                "list_124c": {"index": 0, "table": [0x04000010, 0, 0, 0], "dirty": 1},
                "list_12ac": {"index": 2, "table": [0x05000000, 0x05000001, 0x05000067, 0], "dirty": 1},
            },
        ),
        ("mode_0_f18_3_default_skip", {"mode": 0, "field_f18": 3}),
        (
            "mode_1_clean_unchanged_skip_cb",
            {
                "mode": 1,
                "field_f18": 0,
                "list_124c": {"index": 1, "table": [0x04000000, 0x04000010, 0, 0], "dirty": 0},
                "list_12ac": {"index": 1, "table": [0x05000000, 0x05000067, 0, 0], "dirty": 0},
            },
        ),
    ]
    cases = []
    for name, overrides in specs:
        fx = dict(base)
        fx.update(overrides)
        fx["name"] = name
        cases.append(fx)
    return cases


def _compare_states(orig: dict, cand: dict) -> list[str]:
    diffs: list[str] = []
    if orig["fault"] is not None or cand["fault"] is not None:
        diffs.append(f"fault mismatch: orig={orig['fault']} cand={cand['fault']}")
    if not orig["stopped"] or not cand["stopped"]:
        diffs.append(f"stopped mismatch: orig={orig['stopped']} cand={cand['stopped']}")
    for key in (
        "calls",
        "tex0_wh",
        "tex1_wh",
        "target_wh",
        "target_3c40",
        "list_124c",
        "list_12ac",
        "work_ptr",
    ):
        if orig[key] != cand[key]:
            diffs.append(f"{key} mismatch: orig={orig[key]} cand={cand[key]}")
    if cand["abi"]["sp"] != ENTRY_SP:
        diffs.append(f"SP not preserved: {cand['abi']['sp']:#x} != {ENTRY_SP:#x}")
    if cand["abi"]["r4_r11"] != SENTINEL_R4_R11:
        diffs.append(f"r4..r11 clobbered: {cand['abi']['r4_r11']}")
    if cand["abi"]["d8_d15"] != SENTINEL_D8_D15:
        diffs.append(f"d8..d15 clobbered: {cand['abi']['d8_d15']}")
    return diffs


def _run_helper_checks(image: bytes, codes: dict[str, bytes], rodata: bytes, base_fx: dict) -> list[dict]:
    """Compare split init (0x00118070) and cleanup (0x00118198) helpers against code.bin."""
    helper_results = []
    for name, entry, extra_fx in (
        ("titleDbgBg_init_00118070", INIT_FUNC, {"initial_work_ptr": 0}),
        ("titleDbgBg_cleanup_00118198", CLEANUP_FUNC, {"initial_work_ptr": DATA + 0x0500}),
    ):
        fx = dict(base_fx)
        fx.update(extra_fx)
        orig_m = Machine(image, None, b"", fx)
        cand_m = Machine(image, codes, rodata, fx)
        if entry == CLEANUP_FUNC:
            work_addr = fx["initial_work_ptr"]
            task_ptr = DATA + 0xD123
            orig_m.uc.mem_write(work_addr, struct.pack("<I", task_ptr))
            cand_m.uc.mem_write(work_addr, struct.pack("<I", task_ptr))
        orig_res = orig_m.run(entry=entry)
        cand_res = cand_m.run(entry=entry)
        diffs = _compare_states(orig_res, cand_res)
        helper_results.append({
            "name": name,
            "entry": f"0x{entry:08x}",
            "passed": len(diffs) == 0,
            "diffs": diffs,
            "call_count": len(cand_res["calls"]),
        })
    return helper_results


def _run_negative_controls(image: bytes, out_dir: Path, cases: list[dict]) -> list[dict]:
    """Compile and run >=2 mutant negative controls to prove the harness catches real bugs."""
    src_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "push_instead_of_overwrite_12ac",
            src_text.replace(
                "AsdGpuList_Overwrite(gpu_state, 0x12ACu, primitive);",
                "AsdGpuList_Push(gpu_state, 0x12ACu, primitive);",
            ),
            "mode_1_ee4_0_f18_0_f1c_1",
        ),
        (
            "wrong_width_scale_480",
            src_text.replace(
                "width_scale = 480.0f;",
                "width_scale = 240.0f;",
            ),
            "mode_1_ee4_0_f18_0_f1c_1",
        ),
        (
            "missing_post_draw_reset",
            src_text.replace(
                "if (work->field_f18 != 0) {",
                "if (false && work->field_f18 != 0) {",
            ),
            "mode_0_ee4_0_f18_1_f1c_0",
        ),
    ]

    results = []
    for mutant_name, mutant_src, target_case_name in mutants:
        if mutant_src == src_text:
            raise RuntimeError(f"Mutant {mutant_name} failed to modify source")
        mutant_cpp = out_dir / f"{mutant_name}.cpp"
        mutant_cpp.write_text(mutant_src, encoding="utf-8")
        codes, rodata, _ = compile_candidate(out_dir, source=mutant_cpp, name=mutant_name)

        fx = next(c for c in cases if c["name"] == target_case_name)
        orig_res = Machine(image, None, b"", fx).run(entry=FUNC)
        cand_res = Machine(image, codes, rodata, fx).run(entry=FUNC)
        diffs = _compare_states(orig_res, cand_res)
        results.append({
            "name": mutant_name,
            "case": target_case_name,
            "detected": len(diffs) > 0,
            "diffs": diffs,
        })
    return results


def run(code_path: Path, out_dir: Path, overwrite: bool = False) -> dict:
    if out_dir.exists():
        if not overwrite:
            raise FileExistsError(
                f"Output directory already exists: {out_dir} (pass --overwrite to replace)"
            )
        shutil.rmtree(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    image = verify_reference(code_path)
    codes, rodata, compile_info = compile_candidate(out_dir)
    cases = build_test_cases()

    case_results = []
    for fx in cases:
        orig_res = Machine(image, None, b"", fx).run(entry=FUNC)
        cand_res = Machine(image, codes, rodata, fx).run(entry=FUNC)
        diffs = _compare_states(orig_res, cand_res)
        case_results.append({
            "name": fx["name"],
            "mode": fx["mode"],
            "field_f18": fx["field_f18"],
            "passed": len(diffs) == 0,
            "diffs": diffs,
            "call_count": len(cand_res["calls"]),
        })

    helper_results = _run_helper_checks(image, codes, rodata, cases[0])
    negative_controls = _run_negative_controls(image, out_dir, cases)

    passed = (
        all(c["passed"] for c in case_results)
        and all(h["passed"] for h in helper_results)
        and all(n["detected"] for n in negative_controls)
    )
    report = {
        "symbol": "titleDbgBg_func_00117ca4",
        "address": f"0x{FUNC:08x}",
        "span_size": SPAN_SIZE,
        "body_size": BODY_SIZE,
        "reference_sha256": REFERENCE_SHA256,
        **compile_info,
        "passed": passed,
        "cases": case_results,
        "helpers": helper_results,
        "negative_controls": negative_controls,
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def parse_args(argv: list[str] | None = None) -> argparse.Namespace:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for titleDbgBg_func_00117ca4."
    )
    parser.add_argument(
        "--code-bin",
        type=Path,
        default=ROOT / "extracted/exefs/code.bin",
        help="Path to pinned code.bin (default: extracted/exefs/code.bin).",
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
        help="Overwrite existing output directory.",
    )
    return parser.parse_args(argv)


def main(argv: list[str] | None = None) -> int:
    args = parse_args(argv)
    report = run(args.code_bin, args.output_dir, overwrite=args.overwrite)
    print(
        f"titleDbgBg_func_00117ca4: passed={report['passed']} "
        f"candidate_size={report['candidate_size']}B "
        f"cases={sum(c['passed'] for c in report['cases'])}/{len(report['cases'])} "
        f"helpers={sum(h['passed'] for h in report['helpers'])}/{len(report['helpers'])} "
        f"neg_controls={sum(n['detected'] for n in report['negative_controls'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
