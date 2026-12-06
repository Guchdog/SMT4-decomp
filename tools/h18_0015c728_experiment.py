#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for aocFileLoad_func_0015c728 (0x0015C728..0x0015CFD4)."""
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

FUNC = 0x0015C728
SPAN_END = 0x0015CFD4
SPAN_SIZE = SPAN_END - FUNC  # 2220 bytes
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

TEXT, TEXT_SIZE = 0x00100000, 0x00400000
INJECT, INJECT_SIZE = 0x01000000, 0x00010000
RODATA_BASE = INJECT + 0x8000
DATA, DATA_SIZE = 0x02000000, 0x00040000
STACK, STACK_SIZE = 0x08000000, 0x00010000
ENTRY_SP, RETURN = STACK + 0x8000, 0x0100F000

G_AOC_APPLET_STATE_SLOT = 0x00432FC8
G_CAMP_MESSAGE_BUNDLE_SLOT = 0x00433158

CTX_ADDR = DATA + 0x00100
JOB_ADDR = DATA + 0x05000
APPLET_ADDR = DATA + 0x06000
BUNDLE_ADDR = DATA + 0x07000
OUT_ADDR = DATA + 0x07200
NOTIFY_ADDR = DATA + 0x07300
PREALLOC_BUF_ADDR = DATA + 0x08000
CALLBACK_ADDR = DATA + 0x0F000
HEAP_START = DATA + 0x10000
SYNC_BUF_ADDR = DATA + 0x30000

THUMB_CALLEES = {
    "MbsInit": 0x002B9426,
    "MbrLen": 0x002B9408,
    "MbrToWc": 0x002C6388,
}

ARM_CALLEES = {
    "AsdWork_Alloc2": 0x002BF798,
    "AsdMem_Free": 0x002C4360,
    "Result_Construct": 0x002BAD80,
    "Result_Value": 0x002A1578,
    "Result_IsReady": 0x002A17C0,
    "Result_IsClassA": 0x002A14A0,
    "Result_IsClassB": 0x002A140C,
    "AocApplet_IsFlag10000": 0x002A17D4,
    "AocApplet_Check98": 0x002AD46C,
    "AocPath_Build": 0x0015DB38,
    "AocPath_BuildLocal": 0x002A150C,
    "AocPath_Dispatch": 0x0015DC64,
    "AocPath_Commit": 0x002BACA8,
    "AsdFile_Pair_Init": 0x002BB09C,
    "AsdFile_Open": 0x002BB8E4,
    "AsdFile_GetSize": 0x002BB88C,
    "AsdFile_Read": 0x002BB804,
    "AsdFile_ReleaseHandle": 0x002B93F0,
    "AsdFile_NotifyClose": 0x002BCE48,
    "AsdLoadFile_func_002ae6c8": 0x002AE6C8,
    "AsdLoadFile_Immediate": 0x002A14E8,
    "AsdFile_LoadSync": 0x002C5E3C,
    "AsdSound_GetTableEntry": 0x002C583C,
}

CALLEE_ADDRESSES = {**ARM_CALLEES, **THUMB_CALLEES}
ADDR_TO_CALLEE = {addr: name for name, addr in CALLEE_ADDRESSES.items()}

GLOBAL_SLOTS = {
    "g_AocAppletState": G_AOC_APPLET_STATE_SLOT,
    "g_CampMessageBundle": G_CAMP_MESSAGE_BUNDLE_SLOT,
}

SOURCE = ROOT / "experiments/semantic_equivalence/h18_0015c728_candidate.cpp"
DEFAULT_OUTPUT_DIR = ROOT / "build/h18_0015c728_experiment"

SENTINEL_R4_R11 = [0x44440004 + i for i in range(8)]
SENTINEL_D8_D15 = [0xD8D8000000000008 + (i << 40) + i for i in range(8)]


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin matches the pinned SHA-256 and size."""
    image = code_path.read_bytes()
    if len(image) != EXPECTED_CODE_SIZE:
        raise ValueError(f"Unexpected code.bin size: {len(image)} != {EXPECTED_CODE_SIZE}")
    actual = hashlib.sha256(image).hexdigest()
    if actual != REFERENCE_SHA256:
        raise ValueError(f"code.bin SHA-256 mismatch: {actual} != {REFERENCE_SHA256}")
    return image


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


def _encode_branch(src_addr: int, target_addr: int, insn: int, is_thumb_target: bool) -> int:
    if is_thumb_target:
        # ARM blx <label> (1111 101H imm24)
        offset = target_addr - (src_addr + 8)
        h_bit = 1 if (target_addr & 2) else 0
        imm24 = (offset >> 2) & 0x00FFFFFF
        return (0xFA000000 | (h_bit << 24)) | imm24
    offset = target_addr - (src_addr + 8)
    imm24 = (offset >> 2) & 0x00FFFFFF
    return (insn & 0xFF000000) | imm24


def compile_candidate(out_dir: Path, source: Path = SOURCE, name: str = "candidate") -> tuple[bytes, bytes, dict]:
    """Compile the C++ candidate (and any local helpers) and patch relocations."""
    obj_path = out_dir / f"{name}.o"
    res = compile_tu_armv6k(source, obj_path, ROOT)
    if res.returncode:
        raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

    extracted = extract_elf_functions_detailed(obj_path)
    if "h18_0015c728_candidate" not in extracted:
        raise ValueError("h18_0015c728_candidate symbol missing from compiled object")
    rodata = _extract_rodata(obj_path)

    # Place h18_0015c728_candidate at INJECT, followed by any local helper symbols.
    ordered = ["h18_0015c728_candidate"] + [
        sym for sym in extracted if sym != "h18_0015c728_candidate"
    ]
    sym_addrs: dict[str, int] = {}
    staged = bytearray()
    for sym in ordered:
        raw_code, _ = extracted[sym]
        sym_addrs[sym] = INJECT + len(staged)
        staged.extend(raw_code)
        while len(staged) % 4 != 0:
            staged.append(0)

    cand_size = len(extracted["h18_0015c728_candidate"][0])

    for sym in ordered:
        base_off = sym_addrs[sym] - INJECT
        _, relocs = extracted[sym]
        for reloc in relocs:
            off = base_off + reloc.offset
            if reloc.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                if reloc.symbol_name in sym_addrs:
                    target = sym_addrs[reloc.symbol_name]
                    is_thumb = False
                elif reloc.symbol_name in CALLEE_ADDRESSES:
                    target = CALLEE_ADDRESSES[reloc.symbol_name]
                    is_thumb = reloc.symbol_name in THUMB_CALLEES
                else:
                    raise ValueError(f"Unexpected external call relocation: {reloc}")
                insn = struct.unpack_from("<I", staged, off)[0]
                patched = _encode_branch(INJECT + off, target, insn, is_thumb)
                struct.pack_into("<I", staged, off, patched)
            elif reloc.relocation_type == 2:  # R_ARM_ABS32
                addend = struct.unpack_from("<I", staged, off)[0]
                if reloc.symbol_name in GLOBAL_SLOTS:
                    struct.pack_into("<I", staged, off, GLOBAL_SLOTS[reloc.symbol_name])
                elif reloc.symbol_name == "" and addend < len(rodata):
                    struct.pack_into("<I", staged, off, RODATA_BASE + addend)
                else:
                    raise ValueError(f"Unsupported R_ARM_ABS32 relocation: {reloc}, addend={addend:#x}")
            else:
                raise ValueError(f"Unsupported relocation type: {reloc}")

    code = bytes(staged)
    info = {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj_path.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": cand_size,
        "staged_size": len(code),
        "rodata_size": len(rodata),
    }
    return code, rodata, info


class Machine:
    """Unicorn ARMv6K execution harness for original and candidate aocFileLoad."""

    def __init__(self, image: bytes, candidate_code: bytes | None, rodata: bytes, fx: dict):
        self.image = image
        self.candidate_code = candidate_code
        self.rodata = rodata
        self.fx = fx
        self.heap = HEAP_START
        self.calls: list[dict] = []
        self.check98_idx = 0

        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0x00F00000)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)

        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        if candidate_code is not None:
            self.uc.mem_write(INJECT, candidate_code)
            if rodata:
                self.uc.mem_write(RODATA_BASE, rodata)

        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        self._init_memory()
        self._install_stubs()

    def _init_memory(self) -> None:
        fx = self.fx
        # Globals
        self.uc.mem_write(G_AOC_APPLET_STATE_SLOT, struct.pack("<I", APPLET_ADDR))
        self.uc.mem_write(G_CAMP_MESSAGE_BUNDLE_SLOT, struct.pack("<I", BUNDLE_ADDR))

        # Applet state
        self.uc.mem_write(APPLET_ADDR + 0x754, struct.pack("<I", fx.get("flags_754", 0)))

        # Context
        self.uc.mem_write(CTX_ADDR + 0x450C, struct.pack("<B", fx.get("ctx_initialized", 1)))

        # Job struct (0xB8 bytes)
        job = bytearray(0xB8)
        struct.pack_into("<I", job, 0x04, fx.get("job_flags", 0))
        job[0x08] = fx.get("job_state", 0)
        buf_ptr = PREALLOC_BUF_ADDR if fx.get("prealloc_buf", False) else 0
        out_ptr = OUT_ADDR if fx.get("has_out", True) else 0
        cb_ptr = CALLBACK_ADDR if fx.get("has_callback", False) else 0
        notify_ptr = NOTIFY_ADDR if fx.get("has_notify", True) else 0
        struct.pack_into("<I", job, 0x14, buf_ptr)
        struct.pack_into("<I", job, 0x18, out_ptr)
        struct.pack_into("<I", job, 0x1C, cb_ptr)
        struct.pack_into("<I", job, 0x20, fx.get("callback_arg0", 0xCAFEBABE))
        struct.pack_into("<I", job, 0x24, fx.get("initial_size", 0))
        struct.pack_into("<I", job, 0x28, fx.get("mode", 1))
        struct.pack_into("<I", job, 0x2C, fx.get("user", 0x12345678))
        path_bytes = fx.get("path", "rom:/test.bin").encode("ascii")[:0x3F]
        job[0x30 : 0x30 + len(path_bytes)] = path_bytes
        name_bytes = fx.get("name", "test_name").encode("ascii")[:0x3F]
        job[0x70 : 0x70 + len(name_bytes)] = name_bytes
        struct.pack_into("<I", job, 0xB4, notify_ptr)
        self.uc.mem_write(JOB_ADDR, bytes(job))

        # Initial out & notify sentinel
        self.uc.mem_write(OUT_ADDR, struct.pack("<I", 0xDEADBEEF))
        self.uc.mem_write(NOTIFY_ADDR + 0x08, struct.pack("<I", 0xBEEF0001))
        self.uc.mem_write(NOTIFY_ADDR + 0x0D, struct.pack("<B", 0))

    def _install_stubs(self) -> None:
        bx_lr_arm = struct.pack("<I", 0xE12FFF1E)
        bx_lr_thumb = struct.pack("<H", 0x4770)
        for name, addr in ARM_CALLEES.items():
            self.uc.mem_write(addr, bx_lr_arm)
            self.uc.hook_add(unicorn.UC_HOOK_CODE, self._on_callee, user_data=name, begin=addr, end=addr)
        for name, addr in THUMB_CALLEES.items():
            self.uc.mem_write(addr, bx_lr_thumb)
            self.uc.hook_add(unicorn.UC_HOOK_CODE, self._on_callee, user_data=name, begin=addr, end=addr)
        self.uc.mem_write(CALLBACK_ADDR, bx_lr_arm)
        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._on_callback, begin=CALLBACK_ADDR, end=CALLBACK_ADDR)

    def _read_u32(self, addr: int) -> int:
        return struct.unpack("<I", self.uc.mem_read(addr, 4))[0]

    def _read_cstr(self, addr: int, limit: int = 64) -> str:
        raw = bytes(self.uc.mem_read(addr, limit))
        return raw.split(b"\x00", 1)[0].decode("ascii", errors="replace")

    def _read_wstr(self, addr: int, limit: int = 64) -> str:
        raw = bytes(self.uc.mem_read(addr, limit * 2))
        chars = []
        for i in range(0, len(raw), 2):
            val = struct.unpack_from("<H", raw, i)[0]
            if val == 0:
                break
            chars.append(chr(val))
        return "".join(chars)

    def _on_callback(self, uc, address, size, user_data) -> None:
        r0 = uc.reg_read(arm.UC_ARM_REG_R0)
        r1 = uc.reg_read(arm.UC_ARM_REG_R1)
        r2 = uc.reg_read(arm.UC_ARM_REG_R2)
        self.calls.append({"name": "job_callback", "buffer": r0, "arg0": r1, "size": r2})

    def _on_callee(self, uc, address, size, name: str) -> None:
        r0 = uc.reg_read(arm.UC_ARM_REG_R0)
        r1 = uc.reg_read(arm.UC_ARM_REG_R1)
        r2 = uc.reg_read(arm.UC_ARM_REG_R2)
        r3 = uc.reg_read(arm.UC_ARM_REG_R3)
        sp = uc.reg_read(arm.UC_ARM_REG_SP)
        fx = self.fx

        if name == "AsdFile_Pair_Init":
            self.calls.append({"name": name})
            return

        if name == "Result_Construct":
            uc.mem_write(r0, struct.pack("<II", r1, (r1 ^ 0xA5A50000) & 0xFFFFFFFF))
            uc.reg_write(arm.UC_ARM_REG_R0, r0)
            self.calls.append({"name": name, "code": r1})
            return

        if name == "Result_Value":
            val = self._read_u32(r0)
            uc.reg_write(arm.UC_ARM_REG_R0, val)
            self.calls.append({"name": name, "val": val})
            return

        if name == "Result_IsReady":
            status = uc.mem_read(r0, 1)[0]
            ret = 1 if status >= 0x64 else 0
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "status": status, "ret": ret})
            return

        if name == "Result_IsClassA":
            val = self._read_u32(r0)
            ret = 1 if (fx.get("class_a", False) and val == fx.get("expected_err_code", val)) else 0
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "val": val, "ret": ret})
            return

        if name == "Result_IsClassB":
            val = self._read_u32(r0)
            ret = 1 if (fx.get("class_b", False) and val == fx.get("expected_err_code", val)) else 0
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "val": val, "ret": ret})
            return

        if name == "AocApplet_IsFlag10000":
            flags = self._read_u32(r0 + 0x754)
            ret = 1 if (flags & 0x10000) != 0 else 0
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "ret": ret})
            return

        if name == "AocApplet_Check98":
            seq = fx.get("check98_seq", [0, 0])
            ret = seq[self.check98_idx] if self.check98_idx < len(seq) else seq[-1]
            self.check98_idx += 1
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "ret": ret})
            return

        if name == "AocPath_Build":
            path_str = self._read_cstr(r2)
            obj = bytearray(20)
            obj[0] = fx.get("build_status", 0)
            struct.pack_into("<II", obj, 4, fx.get("build_res0", 0), fx.get("build_res1", 0))
            uc.mem_write(r0, bytes(obj))
            uc.reg_write(arm.UC_ARM_REG_R0, r0)
            self.calls.append({"name": name, "bundle": r1, "path": path_str})
            return

        if name == "AocPath_BuildLocal":
            obj = bytearray(20)
            obj[0] = fx.get("local_status", 0)
            struct.pack_into("<II", obj, 4, fx.get("local_res0", 0), fx.get("local_res1", 0))
            uc.mem_write(r0, bytes(obj))
            self.calls.append({"name": name, "bundle": r1})
            return

        if name == "AocPath_Dispatch":
            status = uc.mem_read(r1, 1)[0]
            ret = fx.get("dispatch_ret", 0)
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "applet": r0, "status": status, "w0": r2, "w1": r3, "ret": ret})
            return

        if name == "AocPath_Commit":
            status = uc.mem_read(r1, 1)[0]
            self.calls.append({"name": name, "applet": r0, "status": status, "code": r2, "zero": r3})
            return

        if name == "MbsInit":
            uc.mem_write(r0, b"\x00" * 8)
            uc.reg_write(arm.UC_ARM_REG_R0, 0)
            self.calls.append({"name": name})
            return

        if name == "MbrLen":
            ch = uc.mem_read(r0, 1)[0]
            ret = 0 if ch == 0 else 1
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "ch": ch, "ret": ret})
            return

        if name == "MbrToWc":
            ch = uc.mem_read(r1, 1)[0]
            uc.mem_write(r0, struct.pack("<H", ch))
            ret = 0 if ch == 0 else 1
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            self.calls.append({"name": name, "ch": ch, "ret": ret})
            return

        if name == "AsdFile_Open":
            wpath = self._read_wstr(r1)
            open_ret = fx.get("open_ret", 0)
            if open_ret >= 0:
                uc.mem_write(r0, struct.pack("<I", fx.get("open_handle", 0x12340000)))
            uc.reg_write(arm.UC_ARM_REG_R0, open_ret & 0xFFFFFFFF)
            self.calls.append({"name": name, "wpath": wpath, "mode": r2, "ret": open_ret})
            return

        if name == "AsdFile_GetSize":
            size_ret = fx.get("getsize_ret", 0)
            uc.mem_write(r1, struct.pack("<Q", fx.get("file_size", 0x400)))
            uc.reg_write(arm.UC_ARM_REG_R0, size_ret & 0xFFFFFFFF)
            self.calls.append({"name": name, "handle": self._read_u32(r0), "ret": size_ret})
            return

        if name == "AsdWork_Alloc2":
            sp0 = self._read_u32(sp)
            sp4 = self._read_u32(sp + 4)
            ptr = self.heap
            self.heap += ((r3 + 0xFF) & ~0xFF) or 0x100
            uc.reg_write(arm.UC_ARM_REG_R0, ptr)
            self.calls.append({
                "name": name, "a0": r0, "a1": r1, "a2": r2,
                "size": r3, "user": sp0, "flag": sp4, "ret": ptr,
            })
            return

        if name == "AsdFile_Read":
            read_ret = fx.get("read_ret", 0)
            read_count = fx.get("read_count", r3)
            uc.mem_write(r1, struct.pack("<I", read_count))
            if read_count > 0:
                payload = bytes((i & 0xFF) for i in range(min(read_count, 64)))
                uc.mem_write(r2, payload)
            uc.reg_write(arm.UC_ARM_REG_R0, read_ret & 0xFFFFFFFF)
            self.calls.append({"name": name, "handle": self._read_u32(r0), "size": r3, "read_count": read_count, "ret": read_ret})
            return

        if name == "AsdFile_ReleaseHandle":
            self.calls.append({"name": name, "handle": r0})
            return

        if name == "AsdFile_NotifyClose":
            self.calls.append({"name": name})
            return

        if name == "AsdMem_Free":
            self.calls.append({"name": name, "ptr": r0})
            return

        if name == "AsdSound_GetTableEntry":
            uc.reg_write(arm.UC_ARM_REG_R0, 0)
            self.calls.append({"name": name, "idx": r0})
            return

        if name == "AsdFile_LoadSync":
            name_str = self._read_cstr(r0)
            uc.mem_write(r1, struct.pack("<I", 0x555))
            uc.reg_write(arm.UC_ARM_REG_R0, SYNC_BUF_ADDR)
            self.calls.append({"name": name, "file": name_str, "mode": r2, "user": r3})
            return

        if name == "AsdLoadFile_func_002ae6c8":
            name_str = self._read_cstr(r0)
            sp0 = self._read_u32(sp)
            sp4 = self._read_u32(sp + 4)
            uc.reg_write(arm.UC_ARM_REG_R0, 0)
            self.calls.append({
                "name": name, "file": name_str, "out": r1, "mode": r2,
                "cb": r3, "arg0": sp0, "user": sp4,
            })
            return

        if name == "AsdLoadFile_Immediate":
            name_str = self._read_cstr(r0)
            uc.reg_write(arm.UC_ARM_REG_R0, 0)
            self.calls.append({"name": name, "file": name_str, "out": r1, "mode": r2, "user": r3})
            return

    def run(self) -> dict:
        entry = FUNC if self.candidate_code is None else INJECT
        self.uc.reg_write(arm.UC_ARM_REG_R0, CTX_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R1, JOB_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_SP, ENTRY_SP)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN)
        for idx, reg in enumerate(range(arm.UC_ARM_REG_R4, arm.UC_ARM_REG_R11 + 1)):
            self.uc.reg_write(reg, SENTINEL_R4_R11[idx])
        for idx, reg in enumerate(range(arm.UC_ARM_REG_D8, arm.UC_ARM_REG_D15 + 1)):
            self.uc.reg_write(reg, SENTINEL_D8_D15[idx])

        self.uc.emu_start(entry, RETURN, timeout=2_000_000, count=50_000)

        r4_r11 = [self.uc.reg_read(reg) for reg in range(arm.UC_ARM_REG_R4, arm.UC_ARM_REG_R11 + 1)]
        d8_d15 = [self.uc.reg_read(reg) for reg in range(arm.UC_ARM_REG_D8, arm.UC_ARM_REG_D15 + 1)]
        sp_out = self.uc.reg_read(arm.UC_ARM_REG_SP)

        return {
            "abi_ok": (sp_out == ENTRY_SP and r4_r11 == SENTINEL_R4_R11 and d8_d15 == SENTINEL_D8_D15),
            "job_state": self.uc.mem_read(JOB_ADDR + 0x08, 1)[0],
            "job_buffer": self._read_u32(JOB_ADDR + 0x14),
            "job_size": self._read_u32(JOB_ADDR + 0x24),
            "flags_754": self._read_u32(APPLET_ADDR + 0x754),
            "out_val": self._read_u32(OUT_ADDR),
            "notify_size": self._read_u32(NOTIFY_ADDR + 0x08),
            "notify_ready": self.uc.mem_read(NOTIFY_ADDR + 0x0D, 1)[0],
            "calls": self.calls,
        }


def _compare_states(orig: dict, cand: dict) -> list[str]:
    diffs = []
    if not orig["abi_ok"]:
        diffs.append("original ABI preservation failed")
    if not cand["abi_ok"]:
        diffs.append("candidate ABI preservation failed")
    for key in ("job_state", "job_buffer", "job_size", "flags_754", "out_val", "notify_size", "notify_ready"):
        if orig[key] != cand[key]:
            diffs.append(f"{key}: orig={orig[key]:#x} cand={cand[key]:#x}")
    if orig["calls"] != cand["calls"]:
        diffs.append(f"calls differ (orig={len(orig['calls'])}, cand={len(cand['calls'])})")
    return diffs


def build_test_cases() -> list[dict]:
    return [
        {"name": "state_2_cancel", "job_state": 2},
        {"name": "state_3_noop", "job_state": 3},
        {"name": "state_1_no_flag2", "job_state": 1, "job_flags": 0},
        {"name": "state_1_sync_load", "job_state": 1, "job_flags": 2, "mode": 1, "user": 0xAA},
        {
            "name": "state_1_async_callback",
            "job_state": 1, "job_flags": 3, "has_callback": True, "mode": 0x10, "user": 0xBB,
        },
        {
            "name": "state_1_async_immediate",
            "job_state": 1, "job_flags": 3, "has_callback": False, "mode": 0x11, "user": 0xCC,
        },
        {"name": "state_0_idle_no_flag2", "job_state": 0, "flags_754": 0, "job_flags": 0},
        {"name": "state_0_idle_with_flag2", "job_state": 0, "flags_754": 0, "job_flags": 2},
        {
            "name": "state_0_success_callback_mode1",
            "job_state": 0, "flags_754": 0x10000, "job_flags": 3, "mode": 1,
            "has_callback": True, "ctx_initialized": 1, "file_size": 0x400,
        },
        {
            "name": "state_0_success_nocallback_mode10_prealloc",
            "job_state": 0, "flags_754": 0x10000, "job_flags": 1, "mode": 0x10,
            "prealloc_buf": True, "has_callback": False, "ctx_initialized": 0, "local_status": 0,
            "file_size": 0x200,
        },
        {
            "name": "state_0_error_class_a_minus4",
            "job_state": 0, "flags_754": 0x10000, "job_flags": 3, "mode": 1,
            "open_ret": 0xE0000001, "expected_err_code": 0xE0000001, "class_a": True,
        },
        {
            "name": "state_0_error_class_b_minus5_empty_read",
            "job_state": 0, "flags_754": 0x10000, "job_flags": 3, "mode": 0x11,
            "file_size": 0x100, "read_count": 0, "expected_err_code": 0xD9004586, "class_b": True,
        },
        {
            "name": "state_0_error_non_retryable_0xc9413891",
            "job_state": 0, "flags_754": 0x10000, "job_flags": 3, "mode": 1,
            "open_ret": 0xC9413891,
        },
        {
            "name": "state_0_error_check98_reinit",
            "job_state": 0, "flags_754": 0x10100, "job_flags": 3, "mode": 1,
            "check98_seq": [1, 1], "expected_err_code": 0,
        },
    ]


def _run_negative_controls(image: bytes, out_dir: Path, cases: list[dict]) -> list[dict]:
    src_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_result_ptr_file_handle",
            src_text.replace(
                "if (Result_IsClassA(&path_object.result) != 0 ||\n        Result_IsClassB(&path_object.result) != 0)",
                "if (Result_IsClassA(&file.handle) != 0 ||\n        Result_IsClassB(&file.handle) != 0)",
            ),
            "state_0_error_class_a_minus4",
        ),
        (
            "skip_callback",
            src_text.replace(
                "job->callback(job->buffer, job->callback_arg0, job->size);",
                "// MUTANT: skip callback",
            ),
            "state_0_success_callback_mode1",
        ),
        (
            "wrong_alloc_flag_mode1",
            src_text.replace(
                "job->buffer = AsdWork_Alloc2(0x10000, 0x100, 0, job->size, job->user, 1);",
                "job->buffer = AsdWork_Alloc2(0x10000, 0x100, 0, job->size, job->user, 0);",
            ),
            "state_0_success_callback_mode1",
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
        diffs = _compare_states(orig, mut)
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
        orig = Machine(image, None, b"", fx).run()
        cand = Machine(image, code, rodata, fx).run()
        diffs = _compare_states(orig, cand)
        passed = len(diffs) == 0
        if not passed:
            all_passed = False
        case_reports.append({
            "name": fx["name"],
            "passed": passed,
            "abi_ok": cand["abi_ok"],
            "call_count": len(cand["calls"]),
            "diffs": diffs,
        })

    negative_controls = _run_negative_controls(image, out_dir, cases)
    if not all(nc["detected"] for nc in negative_controls):
        all_passed = False

    report = {
        "function": "aocFileLoad_func_0015c728",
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
        f"aocFileLoad_func_0015c728: passed={report['passed']} "
        f"candidate_size={report['candidate_size']}B (orig={report['span_size']}B) "
        f"cases={sum(c['passed'] for c in report['cases'])}/{len(report['cases'])} "
        f"mutants={sum(m['detected'] for m in report['negative_controls'])}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
