#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for func_003b11a8 (0x003B11A8..0x003B236C)."""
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

FUNC = 0x003B11A8
SPAN_END = 0x003B236C
SPAN_SIZE = SPAN_END - FUNC  # 4,548 bytes

REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

TEXT, TEXT_SIZE = 0x00100000, 0x00400000
INJECT, INJECT_SIZE = 0x01000000, 0x00010000
INJECT_MAIN = INJECT + 0x0000
RODATA_BASE = INJECT + 0x4000
STUB_BASE = INJECT + 0x8000
RETURN = INJECT + 0xF000

DATA, DATA_SIZE = 0x02000000, 0x00080000
STACK, STACK_SIZE = 0x08000000, 0x00010000
ENTRY_SP = STACK + 0x8000

STATE_ADDR = DATA + 0x1000
CURSOR_ADDR = DATA + 0x3000
STREAM_ADDR = DATA + 0x3100
ALLOCATOR_ADDR = DATA + 0x4000
ALLOC_VTABLE_ADDR = DATA + 0x4020
TREE_ALLOC_ADDR = DATA + 0x4060
TREE_VTABLE_ADDR = DATA + 0x4080
VARIANT_VTABLE_ADDR = DATA + 0x40C0
CMD_SENTINEL_ADDR = DATA + 0x5000
HEAP_BASE = DATA + 0x10000

CALLEE_ADDRESSES = {
    "func_003b03b0": 0x003B03B0,
    "func_003b01bc": 0x003B01BC,
    "func_003af524": 0x003AF524,
    "func_00397158": 0x00397158,
    "func_00397208": 0x00397208,
    "func_00397314": 0x00397314,
    "func_00397398": 0x00397398,
    "func_003fca6c": 0x003FCA6C,
    "func_0022c198": 0x0022C198,
    "func_0022c1cc": 0x0022C1CC,
    "func_0022c6f8": 0x0022C6F8,
    "__aeabi_memclr": STUB_BASE + 0x50,
    "__aeabi_memclr4": STUB_BASE + 0x50,
    "__aeabi_memclr8": STUB_BASE + 0x50,
}
ADDR_TO_CALLEE = {addr: name for name, addr in CALLEE_ADDRESSES.items()}

STUB_ADDRESSES = {
    "alloc_vtable_alloc": STUB_BASE + 0x00,
    "alloc_vtable_free": STUB_BASE + 0x04,
    "alloc_vtable_oom": STUB_BASE + 0x08,
    "tree_vtable_free": STUB_BASE + 0x10,
    "variant_vtable_dtor": STUB_BASE + 0x20,
    "variant_vtable_slot3": STUB_BASE + 0x24,
    "variant_vtable_slot4": STUB_BASE + 0x28,
    "variant_vtable_slot5": STUB_BASE + 0x2C,
    "variant_vtable_slot6": STUB_BASE + 0x30,
    "callback_1480": STUB_BASE + 0x40,
}
ADDR_TO_STUB = {addr: name for name, addr in STUB_ADDRESSES.items()}

SOURCE = ROOT / "experiments/semantic_equivalence/h18_003b11a8_candidate.cpp"
DEFAULT_OUTPUT_DIR = ROOT / "build/h18_003b11a8_experiment"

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
    """Map .text relocation offset -> (st_shndx, text_shndx) from ELF32 .rel.text."""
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
        _, _, st_shndx = struct.unpack_from("<BBH", data, sym_off + sym_idx * 16 + 12)
        result[r_offset] = (st_shndx, text_shndx)
    return result


def _patch_function_relocs(
    raw_code: bytes,
    relocs: list,
    base_addr: int,
    internal_addrs: dict[str, int],
    rodata: bytes,
    rodata_sec_offsets: dict[int, int],
    rel_sec_map: dict[int, tuple[int, int]],
) -> bytes:
    staged = bytearray(raw_code)
    for reloc in relocs:
        if reloc.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
            target = CALLEE_ADDRESSES.get(reloc.symbol_name)
            if target is None:
                target = internal_addrs.get(reloc.symbol_name)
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
                raise ValueError(f"Unsupported R_ARM_ABS32 relocation: {reloc}")
        else:
            raise ValueError(f"Unsupported relocation type: {reloc}")
    return bytes(staged)


def compile_candidate(
    out_dir: Path,
    source: Path = SOURCE,
    name: str = "candidate",
    extra_defines: list[str] | None = None,
) -> tuple[bytes, bytes, dict]:
    """Compile the C++ candidate (and any internal helpers) for Unicorn execution."""
    obj_path = out_dir / f"{name}.o"
    compile_src = source
    if extra_defines:
        wrapper = out_dir / f"{name}_wrapper.cpp"
        lines = [f"#define {d} 1" for d in extra_defines]
        lines.append(f'#include "{source.as_posix()}"')
        wrapper.write_text("\n".join(lines) + "\n", encoding="utf-8")
        compile_src = wrapper
    res = compile_tu_armv6k(compile_src, obj_path, ROOT)
    if res.returncode:
        raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

    extracted = extract_elf_functions_detailed(obj_path)
    rodata, rodata_sec_offsets = _extract_rodata(obj_path)
    rel_sec_map = _reloc_section_map(obj_path)
    if "h18_003b11a8_candidate" not in extracted:
        raise ValueError("h18_003b11a8_candidate symbol missing from compiled object")

    ordered_names = ["h18_003b11a8_candidate"] + [
        sym for sym in extracted if sym != "h18_003b11a8_candidate"
    ]
    internal_addrs: dict[str, int] = {}
    cursor_addr = INJECT_MAIN
    for sym in ordered_names:
        raw_fn, _ = extracted[sym]
        internal_addrs[sym] = cursor_addr
        cursor_addr = (cursor_addr + len(raw_fn) + 3) & ~3

    bundled = bytearray()
    total_relocs = 0
    for sym in ordered_names:
        raw_fn, relocs = extracted[sym]
        fn_addr = internal_addrs[sym]
        if len(bundled) < fn_addr - INJECT_MAIN:
            bundled.extend(b"\x00" * ((fn_addr - INJECT_MAIN) - len(bundled)))
        patched = _patch_function_relocs(
            raw_fn,
            relocs,
            fn_addr,
            internal_addrs,
            rodata,
            rodata_sec_offsets,
            rel_sec_map,
        )
        bundled.extend(patched)
        total_relocs += len(relocs)

    code = bytes(bundled)
    info = {
        "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
        "object_sha256": hashlib.sha256(obj_path.read_bytes()).hexdigest(),
        "candidate_sha256": hashlib.sha256(code).hexdigest(),
        "candidate_size": len(code),
        "entry_size": len(extracted["h18_003b11a8_candidate"][0]),
        "helper_count": len(ordered_names) - 1,
        "rodata_size": len(rodata),
        "relocation_count": total_relocs,
    }
    return code, rodata, info


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin matches the pinned SHA-256, size, and func_003b11a8 bounds."""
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
        raise ValueError("func_003b11a8 span truncated")
    if span[:4] != bytes.fromhex("ff4f2de9"):
        raise ValueError(f"Unexpected prologue at 0x{FUNC:08x}: {span[:4].hex()}")
    return image


class Machine:
    """Unicorn ARMv6K harness with stubbed callees & vtables for func_003b11a8."""

    def __init__(self, image: bytes, cand_code: bytes | None, rodata: bytes, fx: dict):
        self.fx = fx
        self.uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
        self.uc.ctl_set_cpu_model(arm.UC_CPU_ARM_11MPCORE)
        self.uc.mem_map(TEXT, TEXT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_write(TEXT, image)
        self.uc.mem_map(INJECT, INJECT_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(DATA, DATA_SIZE, unicorn.UC_PROT_ALL)
        self.uc.mem_map(STACK, STACK_SIZE, unicorn.UC_PROT_ALL)

        self.uc.reg_write(arm.UC_ARM_REG_C1_C0_2, 0x00F00000)
        self.uc.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)

        self.uc.mem_write(DATA, b"\x00" * DATA_SIZE)
        self.uc.mem_write(STACK, b"\xCC" * STACK_SIZE)

        # Populate allocator, tree, and variant vtables with synthetic stub PCs
        self._w32(ALLOC_VTABLE_ADDR + 0x00, STUB_ADDRESSES["alloc_vtable_alloc"])
        self._w32(ALLOC_VTABLE_ADDR + 0x04, STUB_ADDRESSES["alloc_vtable_free"])
        self._w32(ALLOC_VTABLE_ADDR + 0x08, STUB_ADDRESSES["alloc_vtable_oom"])
        self._w32(ALLOCATOR_ADDR + 0x00, ALLOC_VTABLE_ADDR)
        self._w32(TREE_ALLOC_ADDR + 0x00, ALLOC_VTABLE_ADDR)

        self._w32(TREE_VTABLE_ADDR + 0x00, STUB_ADDRESSES["tree_vtable_free"])

        self._w32(VARIANT_VTABLE_ADDR + 0x00, STUB_ADDRESSES["variant_vtable_dtor"])
        self._w32(VARIANT_VTABLE_ADDR + 0x0C, STUB_ADDRESSES["variant_vtable_slot3"])
        self._w32(VARIANT_VTABLE_ADDR + 0x10, STUB_ADDRESSES["variant_vtable_slot4"])
        self._w32(VARIANT_VTABLE_ADDR + 0x14, STUB_ADDRESSES["variant_vtable_slot5"])
        self._w32(VARIANT_VTABLE_ADDR + 0x18, STUB_ADDRESSES["variant_vtable_slot6"])

        self.heap_cursor = HEAP_BASE
        self.alloc_count = 0
        self.fail_alloc_sizes = set(fx.get("fail_alloc_sizes", []))

        # Cursor + stream
        stream_bytes = fx.get("stream", b"\x01\x04\x00\x00")
        self.uc.mem_write(STREAM_ADDR, stream_bytes)
        self.cursor_init = STREAM_ADDR + fx.get("cursor_offset", 0)
        self._w32(CURSOR_ADDR, self.cursor_init)
        self.end_addr = STREAM_ADDR + fx.get("end_offset", len(stream_bytes))
        self.index_arg = fx.get("index", 0)

        # Seed ScriptRuntimeState (0x148C bytes)
        self._w32(STATE_ADDR + 0x00, 0x11111111)
        self._w32(STATE_ADDR + 0x04, 0x22222222)
        self._w32(STATE_ADDR + 0x08, 0x33333333)
        self._w32(STATE_ADDR + 0x0C, 0x44444444)
        self._w32(STATE_ADDR + 0x146C, ALLOCATOR_ADDR)
        self._w32(STATE_ADDR + 0x1478, 0x99)
        self._w32(STATE_ADDR + 0x147C, 0x88)
        self._w32(STATE_ADDR + 0x1480, STUB_ADDRESSES["callback_1480"] if fx.get("has_cb1480", True) else 0)
        self.uc.mem_write(STATE_ADDR + 0x1487, b"\x01")
        self.uc.mem_write(STATE_ADDR + 0x1489, b"\x01")

        # Seed nodes vector at state+0x1434
        vec_cap = fx.get("vec_capacity", 4)
        vec_size = fx.get("vec_size", 0)
        vec_begin = self._alloc(max(vec_cap, 1) * 0x10) if vec_cap > 0 else 0
        for i in range(vec_size):
            elem = vec_begin + i * 0x10
            self._w32(elem + 0x00, ALLOCATOR_ADDR)
            self._w32(elem + 0x04, 0)
            self._w32(elem + 0x08, elem)
            self._w32(elem + 0x0C, elem)
        self._w32(STATE_ADDR + 0x1434 + 0x00, ALLOCATOR_ADDR)
        self._w32(STATE_ADDR + 0x1434 + 0x04, vec_begin)
        self._w32(STATE_ADDR + 0x1434 + 0x08, vec_cap)
        self._w32(STATE_ADDR + 0x1434 + 0x0C, vec_size)

        # Seed key_tree at state+0x1444
        self.key_tree_addr = STATE_ADDR + 0x1444
        self.key_tree_header = self.key_tree_addr + 0x08
        self._w32(self.key_tree_addr + 0x00, TREE_VTABLE_ADDR)
        self._w32(self.key_tree_addr + 0x04, self.key_tree_header)
        self._w32(self.key_tree_addr + 0x08, self.key_tree_header)
        self._w32(self.key_tree_addr + 0x0C, self.key_tree_header)
        self._w32(self.key_tree_addr + 0x10, self.key_tree_header)
        self._w32(self.key_tree_addr + 0x18, self.key_tree_header)
        self._w32(self.key_tree_addr + 0x1C, self.key_tree_header)
        self._w32(self.key_tree_addr + 0x20, 0)
        self._w32(self.key_tree_addr + 0x24, TREE_ALLOC_ADDR)

        self.seeded_nodes: dict[int, int] = {}
        self._seed_key_tree(fx.get("key_tree_spec"))

        # Seed command_tree at state+0x1414
        self.cmd_tree_addr = STATE_ADDR + 0x1414
        self._w32(self.cmd_tree_addr + 0x14, CMD_SENTINEL_ADDR)
        self._seed_command_tree(fx.get("cmd_tree_spec", []))

        # Default variant created by func_003b01bc when key is absent
        self.default_variant_addr = self._alloc_variant(
            field_04=fx.get("new_var_field_04", 0x11),
            field_08=fx.get("new_var_field_08", 4),
            field_14=fx.get("new_var_field_14", 0x20),
        )

        if cand_code is not None:
            self.uc.mem_write(INJECT_MAIN, cand_code)
            if rodata:
                self.uc.mem_write(RODATA_BASE, rodata)
            self.uc.mem_write(FUNC, arm_branch(FUNC, INJECT_MAIN))

        self.calls: list[dict] = []
        self.fault: dict | None = None
        self.stopped = False

        self.uc.reg_write(arm.UC_ARM_REG_CPSR, 0x10)
        self.uc.reg_write(arm.UC_ARM_REG_R0, STATE_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R1, self.index_arg)
        self.uc.reg_write(arm.UC_ARM_REG_R2, CURSOR_ADDR)
        self.uc.reg_write(arm.UC_ARM_REG_R3, self.end_addr)
        for i, val in enumerate(SENTINEL_R4_R11):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_R{4 + i}"), val)
        for i, val in enumerate(SENTINEL_D8_D15):
            self.uc.reg_write(getattr(arm, f"UC_ARM_REG_D{8 + i}"), val)
        self.uc.reg_write(arm.UC_ARM_REG_SP, ENTRY_SP)
        self.uc.reg_write(arm.UC_ARM_REG_LR, RETURN)

        self.uc.hook_add(unicorn.UC_HOOK_CODE, self._hook_code)
        self.uc.hook_add(unicorn.UC_HOOK_MEM_INVALID, self._hook_invalid)

    def _alloc(self, size: int) -> int:
        addr = self.heap_cursor
        self.heap_cursor += (size + 15) & ~15
        return addr

    def _w8(self, addr: int, val: int) -> None:
        self.uc.mem_write(addr, struct.pack("<B", val & 0xFF))

    def _w32(self, addr: int, val: int) -> None:
        self.uc.mem_write(addr, struct.pack("<I", val & 0xFFFFFFFF))

    def _u8(self, addr: int) -> int:
        return struct.unpack("<B", self.uc.mem_read(addr, 1))[0]

    def _u32(self, addr: int) -> int:
        return struct.unpack("<I", self.uc.mem_read(addr, 4))[0]

    def _r(self, idx: int) -> int:
        return self.uc.reg_read(getattr(arm, f"UC_ARM_REG_R{idx}")) & 0xFFFFFFFF

    def _read_cstr(self, addr: int, max_len: int = 128) -> str:
        if addr == 0:
            return ""
        raw = bytes(self.uc.mem_read(addr, max_len))
        end = raw.find(b"\x00")
        if end >= 0:
            raw = raw[:end]
        return raw.decode("latin1", errors="replace")

    def _alloc_variant(self, field_04: int, field_08: int, field_14: int) -> int:
        addr = self._alloc(0x30)
        self._w32(addr + 0x00, VARIANT_VTABLE_ADDR)
        self._w32(addr + 0x04, field_04)
        self._w32(addr + 0x08, field_08)
        self._w32(addr + 0x10, 0)
        self._w32(addr + 0x14, field_14)
        return addr

    def _seed_key_tree(self, spec: dict | None) -> None:
        if not spec:
            return
        nodes_spec = spec["nodes"]
        addr_map: dict[int, int] = {}
        for key, nspec in nodes_spec.items():
            node_addr = self._alloc(0x24)
            var_addr = self._alloc_variant(
                field_04=nspec.get("field_04", 0x11),
                field_08=nspec.get("field_08", 4),
                field_14=nspec.get("field_14", 0x20),
            )
            addr_map[key] = node_addr
            self.seeded_nodes[key] = node_addr
            self._w32(node_addr + 0x10, key)
            self._w32(node_addr + 0x14, ALLOCATOR_ADDR)
            self._w32(node_addr + 0x18, var_addr)
            if nspec.get("self_link", True):
                self._w32(node_addr + 0x1C, node_addr + 0x14)
                self._w32(node_addr + 0x20, node_addr + 0x14)
            else:
                # Standalone / already-detached intrusive link
                self._w32(node_addr + 0x1C, 0)
                self._w32(node_addr + 0x20, 0)
            self._w8(node_addr + 0x0C, nspec.get("color", 0))

        # Optional shared doubly-linked pair between two keys (for Case B swap tests)
        for key_a, key_b in spec.get("link_pairs", []):
            a_link = addr_map[key_a] + 0x14
            b_link = addr_map[key_b] + 0x14
            self._w32(a_link + 0x08, b_link)
            self._w32(a_link + 0x0C, b_link)
            self._w32(b_link + 0x08, a_link)
            self._w32(b_link + 0x0C, a_link)

        hdr = self.key_tree_header
        for key, nspec in nodes_spec.items():
            na = addr_map[key]
            left = addr_map[nspec["left"]] if nspec.get("left") is not None else hdr
            right = addr_map[nspec["right"]] if nspec.get("right") is not None else hdr
            parent = addr_map[nspec["parent"]] if nspec.get("parent") is not None else hdr
            self._w32(na + 0x00, left)
            self._w32(na + 0x04, right)
            self._w32(na + 0x08, parent)

        root_addr = addr_map[spec["root"]]
        leftmost_addr = addr_map[spec["leftmost"]]
        rightmost_addr = addr_map[spec["rightmost"]]
        self._w32(self.key_tree_addr + 0x04, root_addr)
        self._w32(self.key_tree_addr + 0x10, root_addr)
        self._w32(self.key_tree_addr + 0x18, leftmost_addr)
        self._w32(self.key_tree_addr + 0x1C, rightmost_addr)
        self._w32(self.key_tree_addr + 0x20, len(nodes_spec))

    def _seed_command_tree(self, entries: list[dict]) -> None:
        if not entries:
            self._w32(CMD_SENTINEL_ADDR + 0x04, 0)
            return
        # Build balanced BST by index
        node_addrs = []
        for entry in entries:
            na = self._alloc(0x20)
            child = self._alloc(0x74)
            self._w8(child + 0x70, entry.get("child_enabled", 0))
            payload = self._alloc(0x20)
            self._w32(payload + 0x00, VARIANT_VTABLE_ADDR)
            self._w32(payload + 0x04, entry.get("payload_04", 0x11))
            self._w32(payload + 0x10, child)
            self._w32(na + 0x10, entry["key"])
            self._w32(na + 0x18, payload)
            node_addrs.append(na)

        def link_bst(lo: int, hi: int, parent: int) -> int:
            if lo > hi:
                return 0
            mid = (lo + hi) // 2
            na = node_addrs[mid]
            self._w32(na + 0x04, parent)
            self._w32(na + 0x08, link_bst(lo, mid - 1, na))
            self._w32(na + 0x0C, link_bst(mid + 1, hi, na))
            return na

        root = link_bst(0, len(node_addrs) - 1, CMD_SENTINEL_ADDR)
        self._w32(CMD_SENTINEL_ADDR + 0x04, root)

    def _tree_successor(self, node: int) -> int:
        hdr = self.key_tree_header
        right = self._u32(node + 0x04)
        if right != hdr:
            cur = right
            while self._u32(cur + 0x00) != hdr:
                cur = self._u32(cur + 0x00)
            return cur
        parent = self._u32(node + 0x08)
        cur = node
        while parent != hdr and cur == self._u32(parent + 0x04):
            cur = parent
            parent = self._u32(parent + 0x08)
        return parent

    def _tree_predecessor(self, node: int) -> int:
        hdr = self.key_tree_header
        left = self._u32(node + 0x00)
        if left != hdr:
            cur = left
            while self._u32(cur + 0x04) != hdr:
                cur = self._u32(cur + 0x04)
            return cur
        parent = self._u32(node + 0x08)
        cur = node
        while parent != hdr and cur == self._u32(parent + 0x00):
            cur = parent
            parent = self._u32(parent + 0x08)
        return parent

    def _hook_invalid(self, uc, access, address, size, value, _):
        self.fault = {"access": int(access), "address": hex(address), "size": size}
        return False

    def _hook_code(self, uc, address, size, _):
        if address == RETURN:
            self.stopped = True
            uc.emu_stop()
            return

        stub_name = ADDR_TO_STUB.get(address)
        if stub_name is not None:
            r0, r1, r2 = self._r(0), self._r(1), self._r(2)
            lr = self._r(14)
            if stub_name == "alloc_vtable_alloc":
                if r1 in self.fail_alloc_sizes:
                    ptr = 0
                else:
                    ptr = self._alloc(r1)
                self.calls.append({"fn": stub_name, "size": r1, "ret": ptr})
                uc.reg_write(arm.UC_ARM_REG_R0, ptr)
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "alloc_vtable_free":
                self.calls.append({"fn": stub_name, "ptr": r1})
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "alloc_vtable_oom":
                self.calls.append({"fn": stub_name, "msg": self._read_cstr(r1), "size": r2})
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "tree_vtable_free":
                self.calls.append({"fn": stub_name, "node": r1})
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "variant_vtable_dtor":
                self.calls.append({"fn": stub_name, "self": r0})
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "variant_vtable_slot3":
                ret = self.fx.get("slot3_ret", 1)
                self.calls.append({"fn": stub_name, "arg": r1, "ret": ret})
                uc.reg_write(arm.UC_ARM_REG_R0, ret)
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "variant_vtable_slot4":
                is_child = r0 >= self.default_variant_addr + 0x30
                ret = self.fx.get("child_slot4_ret", 1) if is_child else self.fx.get("slot4_ret", 0)
                self.calls.append({"fn": stub_name, "is_child": is_child, "ret": ret})
                uc.reg_write(arm.UC_ARM_REG_R0, ret)
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "variant_vtable_slot5":
                matched = r0 if self.fx.get("slot5_match", False) else 0
                self.calls.append({"fn": stub_name, "matched": matched != 0})
                uc.reg_write(arm.UC_ARM_REG_R0, matched)
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "variant_vtable_slot6":
                self.calls.append({"fn": stub_name, "parent": r1})
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return
            if stub_name == "callback_1480":
                self.calls.append({"fn": stub_name, "a0": r0, "a1": r1})
                uc.reg_write(arm.UC_ARM_REG_PC, lr)
                return

        name = ADDR_TO_CALLEE.get(address)
        if name is None:
            return

        r0, r1, r2, r3 = self._r(0), self._r(1), self._r(2), self._r(3)
        lr = self._r(14)

        if name == "func_003b03b0":
            # Read unsigned LEB128 from cursor->position + index (passed as r0)
            pos = self._u32(r2)
            idx = r0 - pos
            val = 0
            shift = 0
            ok = 1
            while True:
                if pos + idx >= r3:
                    ok = 0
                    break
                b = self._u8(pos + idx)
                pos += 1
                val |= (b & 0x7F) << shift
                if (b & 0x80) == 0:
                    break
                shift += 7
            self._w32(r2, pos)
            if ok:
                self._w32(r1, val)
            self.calls.append({"fn": name, "ok": ok, "val": val if ok else None, "pos": pos})
            uc.reg_write(arm.UC_ARM_REG_R0, ok)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_003b01bc":
            if self.fx.get("fail_003b01bc", False):
                ret = 0
            elif r2 != 0:
                ret = self._alloc_variant(
                    field_04=self.fx.get("new_var_field_04", 0x11),
                    field_08=self.fx.get("new_var_field_08", 4),
                    field_14=self.fx.get("new_var_field_14", 0x20),
                )
            else:
                ret = self.default_variant_addr
            self.calls.append({"fn": name, "key": r1, "has_rec": r2 != 0, "ret": ret})
            uc.reg_write(arm.UC_ARM_REG_R0, ret)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_003af524":
            self.calls.append({"fn": name, "key": r1, "table_off": r2 - STATE_ADDR})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_00397158":
            # Minimal tree insert finish: increment size and set root/leftmost/rightmost if empty
            sz = self._u32(r0 + 0x20) + 1
            self._w32(r0 + 0x20, sz)
            if sz == 1:
                self._w32(r0 + 0x04, r1)
                self._w32(r0 + 0x10, r1)
                self._w32(r0 + 0x18, r1)
                self._w32(r0 + 0x1C, r1)
            self.calls.append({"fn": name, "key": self._u32(r1 + 0x10)})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_00397208":
            self.calls.append({"fn": name, "slot": r0})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_00397314":
            succ = self._tree_successor(r0)
            self.calls.append({"fn": name, "node": r0, "ret": succ})
            uc.reg_write(arm.UC_ARM_REG_R0, succ)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_00397398":
            pred = self._tree_predecessor(r0)
            self.calls.append({"fn": name, "node": r0, "ret": pred})
            uc.reg_write(arm.UC_ARM_REG_R0, pred)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_003fca6c":
            entry_key = self._u32(r2 + 0x00)
            entry_alloc = self._u32(r2 + 0x04)
            entry_var = self._u32(r2 + 0x08)
            entry_next = self._u32(r2 + 0x0C)
            entry_prev = self._u32(r2 + 0x10)
            self.calls.append({
                "fn": name,
                "cmd_tree": r1,
                "entry_key": entry_key,
                "has_alloc": entry_alloc != 0,
                "has_var": entry_var != 0,
                "linked": entry_next != 0 and entry_prev != 0,
            })
            uc.reg_write(arm.UC_ARM_REG_R0, r0)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_0022c198":
            new_cap = max(r1, r0 * 2 if r0 > 0 else 2)
            self.calls.append({"fn": name, "cur": r0, "req": r1, "ret": new_cap})
            uc.reg_write(arm.UC_ARM_REG_R0, new_cap)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_0022c1cc":
            alloc = self._u32(r0 + 0x00)
            var = self._u32(r0 + 0x04)
            self.calls.append({"fn": name, "has_alloc": alloc != 0, "has_var": var != 0})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name == "func_0022c6f8":
            self.calls.append({"fn": name, "first": r1, "last": r2})
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

        if name.startswith("__aeabi_memclr"):
            if r1 > 0:
                uc.mem_write(r0, b"\x00" * r1)
            uc.reg_write(arm.UC_ARM_REG_PC, lr)
            return

    def execute(self) -> dict:
        try:
            self.uc.emu_start(FUNC, RETURN, timeout=5_000_000, count=200_000)
        except unicorn.UcError as exc:
            self.fault = self.fault or {"uc_error": str(exc), "pc": hex(self._r(15))}

        if self._r(15) == RETURN:
            self.stopped = True

        abi_r4_r11 = [self._r(4 + i) for i in range(8)]
        abi_d8_d15 = [
            self.uc.reg_read(getattr(arm, f"UC_ARM_REG_D{8 + i}")) for i in range(8)
        ]
        sp_out = self._r(13)
        abi_ok = (
            abi_r4_r11 == SENTINEL_R4_R11
            and abi_d8_d15 == SENTINEL_D8_D15
            and sp_out == ENTRY_SP
        )

        # Snapshot key_tree state
        kt = self.key_tree_addr
        tree_state = {
            "root": self._u32(kt + 0x04),
            "cached_root": self._u32(kt + 0x10),
            "leftmost": self._u32(kt + 0x18),
            "rightmost": self._u32(kt + 0x1C),
            "size": self._u32(kt + 0x20),
            "nodes": {
                k: {
                    "left": self._u32(na + 0x00),
                    "right": self._u32(na + 0x04),
                    "parent": self._u32(na + 0x08),
                    "key": self._u32(na + 0x10),
                    "variant": self._u32(na + 0x18),
                }
                for k, na in self.seeded_nodes.items()
            },
        }

        # Snapshot vector state
        vec_begin = self._u32(STATE_ADDR + 0x1434 + 0x04)
        vec_cap = self._u32(STATE_ADDR + 0x1434 + 0x08)
        vec_size = self._u32(STATE_ADDR + 0x1434 + 0x0C)
        vec_items = [
            [self._u32(vec_begin + i * 0x10 + j * 4) for j in range(4)]
            for i in range(vec_size)
        ]

        return {
            "stopped": self.stopped,
            "fault": self.fault,
            "r0": self._r(0),
            "abi_ok": abi_ok,
            "cursor_pos": self._u32(CURSOR_ADDR),
            "output_words": [self._u32(STATE_ADDR + i * 4) for i in range(4)],
            "output_1478": self._u32(STATE_ADDR + 0x1478),
            "output_147c": self._u32(STATE_ADDR + 0x147C),
            "output_1487": self._u8(STATE_ADDR + 0x1487),
            "output_1489": self._u8(STATE_ADDR + 0x1489),
            "vec_capacity": vec_cap,
            "vec_size": vec_size,
            "vec_items": vec_items,
            "tree_state": tree_state,
            "calls": self.calls,
        }


def build_cases() -> list[dict]:
    # 1. key == 0 fast-forward
    # 2. LEB128 fail 1st read
    # 3. LEB128 fail 2nd read
    # 4. cursor > end on finish -> 0x43
    # 5. func_003b01bc fail -> 0x44
    # 6. key_tree node alloc fail -> 0x44 + OOM log
    # 7. variant->field_08 != value -> 0x45
    # 8. variant->vtable[3] == 0 -> 0x45
    # 9. Slot4 == 0, AppendNode no-grow + RB-tree erase Case A (single node, leftmost & rightmost)
    # 10. Slot4 == 0, AppendNode with vector growth + RB-tree erase Case A (right child of root)
    # 11. Slot4 == 0, AppendNode vector growth alloc fail -> 0x44
    # 12. Slot4 == 0, AppendNode + RB-tree erase Case B (two children, node->left->right == header)
    # 13. Slot4 == 0, AppendNode + RB-tree erase Case B (two children, node->left->right != header)
    # 14. Slot4 != 0, command_tree empty -> CreateChildRecord
    # 15. Slot4 != 0, command_tree pending child enabled -> 0x53 + callback_1480
    # 16. Slot4 != 0, command_tree matching payload vtable[5] != null -> 0
    # 17. Slot4 != 0, command_tree no match -> CreateChildRecord
    # 18. Slot4 != 0, CreateChildRecord 0x74 alloc fail -> 0x44
    return [
        {
            "name": "key_zero_fast_forward",
            "stream": b"\x00\x05\xAA\xBB\xCC\xDD\xEE",
            "end_offset": 7,
        },
        {
            "name": "leb128_fail_first",
            "stream": b"\x80",
            "end_offset": 1,
        },
        {
            "name": "leb128_fail_second",
            "stream": b"\x01\x80",
            "end_offset": 2,
        },
        {
            "name": "cursor_past_end_0x43",
            "stream": b"\x01\x10\x00\x00",
            "end_offset": 4,
            "slot4_ret": 0,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 0x10}},
            },
        },
        {
            "name": "func_003b01bc_fail_0x44",
            "stream": b"\x02\x04\x00\x00",
            "fail_003b01bc": True,
        },
        {
            "name": "key_tree_node_alloc_fail_0x44",
            "stream": b"\x02\x04\x00\x00",
            "fail_alloc_sizes": [0x24],
        },
        {
            "name": "value_mismatch_0x45",
            "stream": b"\x01\x09\x00\x00",
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 4}},
            },
        },
        {
            "name": "vtable_slot3_zero_0x45",
            "stream": b"\x01\x04\x00\x00",
            "slot3_ret": 0,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 4}},
            },
        },
        {
            "name": "erase_case_a_single_node",
            "stream": b"\x01\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 0,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 1}},
            },
        },
        {
            "name": "append_grow_erase_case_a_rightmost",
            "stream": b"\x02\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 0,
            "vec_capacity": 1,
            "vec_size": 1,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 2,
                "nodes": {
                    1: {"left": None, "right": 2, "parent": None, "field_08": 1},
                    2: {"left": None, "right": None, "parent": 1, "field_08": 1},
                },
            },
        },
        {
            "name": "append_grow_alloc_fail_0x44",
            "stream": b"\x01\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 0,
            "vec_capacity": 1,
            "vec_size": 1,
            "fail_alloc_sizes": [0x20],
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 1}},
            },
        },
        {
            "name": "erase_case_b_left_right_is_header",
            "stream": b"\x05\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 0,
            "key_tree_spec": {
                "root": 5,
                "leftmost": 3,
                "rightmost": 8,
                "nodes": {
                    5: {"left": 3, "right": 8, "parent": None, "field_08": 1},
                    3: {"left": None, "right": None, "parent": 5, "field_08": 1},
                    8: {"left": None, "right": None, "parent": 5, "field_08": 1},
                },
            },
        },
        {
            "name": "erase_case_b_multi_level_pred_with_dtor",
            "stream": b"\x05\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 0,
            "key_tree_spec": {
                "root": 5,
                "leftmost": 2,
                "rightmost": 8,
                "link_pairs": [(5, 3)],
                "nodes": {
                    5: {"left": 2, "right": 8, "parent": None, "field_08": 1},
                    2: {"left": None, "right": 4, "parent": 5, "field_08": 1},
                    4: {"left": None, "right": None, "parent": 2, "field_08": 1},
                    8: {"left": None, "right": None, "parent": 5, "field_08": 1},
                    3: {"left": None, "right": None, "parent": None, "field_08": 1},
                },
            },
        },
        {
            "name": "create_child_record_empty_cmd_tree",
            "stream": b"\x01\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 1,
            "child_slot4_ret": 1,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 1, "field_14": 0x33}},
            },
        },
        {
            "name": "cmd_tree_pending_enabled_0x53",
            "stream": b"\x01\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 1,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 1, "field_14": 0x33}},
            },
            "cmd_tree_spec": [{"key": 0x33, "child_enabled": 1}],
        },
        {
            "name": "cmd_tree_slot5_match",
            "stream": b"\x01\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 1,
            "slot5_match": True,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 1, "field_04": 0x11, "field_14": 0x33}},
            },
            "cmd_tree_spec": [{"key": 0x33, "child_enabled": 0, "payload_04": 0x11}],
        },
        {
            "name": "cmd_tree_no_match_create_child",
            "stream": b"\x01\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 1,
            "slot5_match": False,
            "child_slot4_ret": 0,
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 1, "field_04": 0x11, "field_14": 0x33}},
            },
            "cmd_tree_spec": [{"key": 0x33, "child_enabled": 0, "payload_04": 0x22}],
        },
        {
            "name": "create_child_record_alloc_fail_0x44",
            "stream": b"\x01\x01\x00\x00",
            "end_offset": 4,
            "slot4_ret": 1,
            "fail_alloc_sizes": [0x74],
            "key_tree_spec": {
                "root": 1,
                "leftmost": 1,
                "rightmost": 1,
                "nodes": {1: {"left": None, "right": None, "parent": None, "field_08": 1, "field_14": 0x33}},
            },
        },
    ]


def _diff_results(orig: dict, cand: dict) -> list[str]:
    diffs: list[str] = []
    for key in (
        "stopped",
        "fault",
        "r0",
        "abi_ok",
        "cursor_pos",
        "output_words",
        "output_1478",
        "output_147c",
        "output_1487",
        "output_1489",
        "vec_capacity",
        "vec_size",
        "vec_items",
        "tree_state",
        "calls",
    ):
        if orig[key] != cand[key]:
            diffs.append(key)
    return diffs


def run_negative_controls(image: bytes, out_dir: Path, cases: list[dict]) -> list[dict]:
    mutants = [
        ("zero_temp_create_child", ["MUTANT_ZERO_TEMP_CREATE_CHILD"]),
        ("skip_rbtree_erase", ["MUTANT_SKIP_RBTREE_ERASE"]),
        ("wrong_error_code", ["MUTANT_WRONG_ERROR_CODE"]),
    ]
    results: list[dict] = []
    for name, defines in mutants:
        cand_code, rodata, _ = compile_candidate(
            out_dir, SOURCE, name=f"mutant_{name}", extra_defines=defines
        )
        mismatches: list[str] = []
        for fx in cases:
            orig = Machine(image, None, b"", fx).execute()
            mut = Machine(image, cand_code, rodata, fx).execute()
            if _diff_results(orig, mut):
                mismatches.append(fx["name"])
        results.append(
            {
                "name": name,
                "defines": defines,
                "detected": len(mismatches) > 0,
                "mismatched_cases": mismatches,
            }
        )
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
    cand_code, rodata, compile_info = compile_candidate(out_dir, SOURCE, name="candidate")
    cases = build_cases()

    case_reports: list[dict] = []
    for fx in cases:
        orig = Machine(image, None, b"", fx).execute()
        cand = Machine(image, cand_code, rodata, fx).execute()
        diffs = _diff_results(orig, cand)
        passed = (
            orig["stopped"]
            and cand["stopped"]
            and orig["fault"] is None
            and cand["fault"] is None
            and cand["abi_ok"]
            and not diffs
        )
        case_reports.append(
            {
                "name": fx["name"],
                "passed": passed,
                "abi_ok": cand["abi_ok"],
                "r0": hex(cand["r0"]),
                "diffs": diffs,
            }
        )

    neg_controls = run_negative_controls(image, out_dir, cases)
    all_passed = all(c["passed"] for c in case_reports) and all(
        nc["detected"] for nc in neg_controls
    )
    report = {
        "target": "func_003b11a8",
        "span_start": hex(FUNC),
        "span_end": hex(SPAN_END),
        "span_size": SPAN_SIZE,
        **compile_info,
        "passed": all_passed,
        "cases": case_reports,
        "negative_controls": neg_controls,
    }
    (out_dir / "report.json").write_text(json.dumps(report, indent=2), encoding="utf-8")
    return report


def main() -> int:
    parser = argparse.ArgumentParser(
        description="Offline Unicorn ARMv6K differential runner for func_003b11a8."
    )
    parser.add_argument(
        "--code-bin",
        type=Path,
        default=ROOT / "extracted/exefs/code.bin",
        help="Path to pinned code.bin",
    )
    parser.add_argument(
        "--output-dir",
        "--output",
        dest="output_dir",
        type=Path,
        default=DEFAULT_OUTPUT_DIR,
        help="Directory for compiled objects and report.json",
    )
    parser.add_argument(
        "--overwrite",
        action="store_true",
        help="Overwrite existing output directory",
    )
    args = parser.parse_args()
    try:
        report = run(args.code_bin, args.output_dir, overwrite=args.overwrite)
    except Exception as exc:
        print(f"error: {exc}", file=sys.stderr)
        return 1

    passed_count = sum(1 for c in report["cases"] if c["passed"])
    nc_count = sum(1 for nc in report["negative_controls"] if nc["detected"])
    print(
        f"func_003b11a8: passed={report['passed']} "
        f"size={report['candidate_size']} B (entry={report['entry_size']} B) "
        f"cases={passed_count}/{len(report['cases'])} "
        f"mutants={nc_count}/{len(report['negative_controls'])}"
    )
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    raise SystemExit(main())
