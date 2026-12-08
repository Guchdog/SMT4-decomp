#!/usr/bin/env python3
"""Offline Unicorn ARMv6K differential runner for 0x00280d30 (FrameTex_func_00280d30)."""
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

SOURCE = ROOT / "experiments/semantic_equivalence/h18_00280d30_candidate.cpp"
DEFAULT_IMAGE = ROOT / "extracted/exefs/code.bin"
DEFAULT_OUTPUT = ROOT / "build/agent-work/h18-00280d30-candidate/run-001"
REFERENCE_SHA256 = "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"
EXPECTED_CODE_SIZE = 3_633_152

CODE_BASE = 0x00100000
TEXT_MAP_SIZE = 0x00400000
FUNC_ADDR = 0x00280D30
ORIG_END = 0x00280F3C
ORIG_SIZE = ORIG_END - FUNC_ADDR  # 524 bytes

G_FRAME_TEX_ADDR = 0x0043E278
ASD_TEXTURE_CTOR = 0x002BD940
ASD_MEM_ALLOC_ALIGN = 0x002C54F0
ASD_GPU_ADDRESS = 0x002BC300

EXTERN_TARGETS = {
    "AsdTexture_func_002bd940": ASD_TEXTURE_CTOR,
    "AsdMem_AllocAlign": ASD_MEM_ALLOC_ALIGN,
    "AsdGpu_Address": ASD_GPU_ADDRESS,
}

INJECT_ADDR = 0x01000000
INJECT_SIZE = 0x00010000
RODATA_ADDR = INJECT_ADDR + 0x4000
RETURN_ADDR = INJECT_ADDR + 0xF000

STACK_ADDR = 0x08000000
STACK_SIZE = 0x00010000
SP_INIT = STACK_ADDR + 0x8000

ARENA_ADDR = 0x20000000
ARENA_SIZE = 0x00010000
SCENE_ADDR = ARENA_ADDR
SCENE_SIZE = 0xFEC
TEX_ALLOC_BASE = ARENA_ADDR + 0x2000
TEX_STRIDE = 0x100
TEX_SIZE = 0x48
DATA_ALLOC_BASE = 0x21000000
DATA_STRIDE = 0x100000

BX_LR_ARM = struct.pack("<I", 0xE12FFF1E)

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


def verify_reference(code_path: Path) -> bytes:
    """Verify code.bin SHA-256, size, and 0x00280d30 prologue."""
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
    off = FUNC_ADDR - CODE_BASE
    if image[off : off + 4] != bytes.fromhex("f84f2de9"):
        raise ValueError(
            f"Unexpected prologue at 0x{FUNC_ADDR:08x}: {image[off : off + 4].hex()}"
        )
    return image


def _extract_rodata(obj_path: Path) -> bytes:
    data = obj_path.read_bytes()
    e_shoff = struct.unpack_from("<I", data, 32)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 46)
    sections = [
        struct.unpack_from("<IIIIIIIIII", data, e_shoff + i * e_shentsize)
        for i in range(e_shnum)
    ]
    shstr = sections[e_shstrndx]
    shstrtab = data[shstr[4] : shstr[4] + shstr[5]]

    def sh_name(off: int) -> str:
        return shstrtab[off:].split(b"\x00", 1)[0].decode("ascii", errors="replace")

    chunks: list[bytes] = []
    cursor = 0
    for sec in sections:
        if sh_name(sec[0]).startswith(".rodata"):
            align = max(1, sec[8])
            pad = (-cursor) & (align - 1)
            if pad:
                chunks.append(b"\x00" * pad)
                cursor += pad
            chunks.append(data[sec[4] : sec[4] + sec[5]])
            cursor += sec[5]
    return b"".join(chunks)


def compile_candidate(
    source: Path, out_dir: Path | None = None, name: str = "candidate"
) -> tuple[bytes, bytes, dict[str, Any]]:
    """Compile h18_00280d30_candidate for ARMv6K and resolve relocations."""
    with tempfile.TemporaryDirectory() as tmp:
        obj_dir = out_dir if out_dir is not None else Path(tmp)
        obj_dir.mkdir(parents=True, exist_ok=True)
        obj_path = obj_dir / f"{name}.o"
        res = compile_tu_armv6k(source, obj_path, ROOT)
        if res.returncode != 0:
            raise RuntimeError(res.stderr or f"ARMv6K compilation failed for {source}")

        extracted = extract_elf_functions_detailed(obj_path)
        item = extracted.get("h18_00280d30_candidate")
        if item is None:
            raise ValueError("h18_00280d30_candidate symbol missing from compiled object")
        raw_code, relocs = item
        rodata = _extract_rodata(obj_path)

        staged = bytearray(raw_code)
        for reloc in relocs:
            if reloc.relocation_type in (28, 29):  # R_ARM_CALL / R_ARM_JUMP24
                target = EXTERN_TARGETS.get(reloc.symbol_name)
                if target is None:
                    raise ValueError(f"Unexpected external call relocation: {reloc}")
                insn = struct.unpack_from("<I", staged, reloc.offset)[0]
                pc = INJECT_ADDR + reloc.offset + 8
                imm24 = ((target - pc) >> 2) & 0x00FFFFFF
                struct.pack_into("<I", staged, reloc.offset, (insn & 0xFF000000) | imm24)
            elif reloc.relocation_type == 2:  # R_ARM_ABS32
                addend = struct.unpack_from("<I", staged, reloc.offset)[0]
                if reloc.symbol_name == "" and addend < len(rodata):
                    struct.pack_into("<I", staged, reloc.offset, RODATA_ADDR + addend)
                else:
                    raise ValueError(f"Unsupported R_ARM_ABS32 relocation: {reloc}")
            else:
                raise ValueError(f"Unsupported relocation type: {reloc}")

        code = bytes(staged)
        meta = {
            "source_sha256": hashlib.sha256(source.read_bytes()).hexdigest(),
            "object_sha256": hashlib.sha256(obj_path.read_bytes()).hexdigest(),
            "candidate_sha256": hashlib.sha256(code).hexdigest(),
            "candidate_size_bytes": len(code),
            "rodata_size_bytes": len(rodata),
            "relocation_count": len(relocs),
        }
        return code, rodata, meta


def execute_case(
    image: bytes,
    cand_code: bytes | None,
    rodata: bytes,
    alternate: int,
    initial_scene: bytes,
) -> dict[str, Any]:
    """Execute either original code.bin (cand_code=None) or compiled candidate."""
    if len(initial_scene) != SCENE_SIZE:
        raise ValueError(f"initial_scene must be {SCENE_SIZE} bytes, got {len(initial_scene)}")

    uc = unicorn.Uc(unicorn.UC_ARCH_ARM, unicorn.UC_MODE_ARM)
    uc.ctl_set_cpu_model(A.UC_CPU_ARM_11MPCORE)
    uc.mem_map(CODE_BASE, TEXT_MAP_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(CODE_BASE, image)
    uc.mem_map(INJECT_ADDR, INJECT_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_map(STACK_ADDR, STACK_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(STACK_ADDR, b"\xCC" * STACK_SIZE)
    uc.mem_map(ARENA_ADDR, ARENA_SIZE, unicorn.UC_PROT_ALL)
    uc.mem_write(ARENA_ADDR, b"\x55" * ARENA_SIZE)

    uc.mem_write(G_FRAME_TEX_ADDR, struct.pack("<I", SCENE_ADDR))
    uc.mem_write(SCENE_ADDR, initial_scene)

    if cand_code is not None:
        uc.mem_write(INJECT_ADDR, cand_code)
        if rodata:
            uc.mem_write(RODATA_ADDR, rodata)
        entry = INJECT_ADDR
    else:
        entry = FUNC_ADDR

    for addr in EXTERN_TARGETS.values():
        uc.mem_write(addr, BX_LR_ARM)

    calls: list[dict[str, Any]] = []
    tex_addrs: list[int] = []
    data_idx = 0

    def on_tex_ctor(emu: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        if addr != ASD_TEXTURE_CTOR:
            return
        arg = emu.reg_read(A.UC_ARM_REG_R0)
        tex_ptr = TEX_ALLOC_BASE + len(tex_addrs) * TEX_STRIDE
        tex_addrs.append(tex_ptr)
        emu.mem_write(tex_ptr, b"\x00" * TEX_SIZE)
        calls.append({"callee": "AsdTexture_func_002bd940", "arg": arg, "ret": tex_ptr})
        emu.reg_write(A.UC_ARM_REG_R0, tex_ptr)

    def on_alloc_align(emu: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        nonlocal data_idx
        if addr != ASD_MEM_ALLOC_ALIGN:
            return
        sp = emu.reg_read(A.UC_ARM_REG_SP)
        flag = struct.unpack("<I", emu.mem_read(sp, 4))[0]
        ptr = DATA_ALLOC_BASE + data_idx * DATA_STRIDE
        data_idx += 1
        calls.append(
            {
                "callee": "AsdMem_AllocAlign",
                "pool": emu.reg_read(A.UC_ARM_REG_R0),
                "align": emu.reg_read(A.UC_ARM_REG_R1),
                "a2": emu.reg_read(A.UC_ARM_REG_R2),
                "size": emu.reg_read(A.UC_ARM_REG_R3),
                "flag": flag,
                "ret": ptr,
            }
        )
        emu.reg_write(A.UC_ARM_REG_R0, ptr)

    def on_gpu_addr(emu: unicorn.Uc, addr: int, _size: int, _ud: Any) -> None:
        if addr != ASD_GPU_ADDRESS:
            return
        data_ptr = emu.reg_read(A.UC_ARM_REG_R0)
        gpu_addr = (data_ptr + 0x50000000) & 0xFFFFFFFF
        calls.append({"callee": "AsdGpu_Address", "data": data_ptr, "ret": gpu_addr})
        emu.reg_write(A.UC_ARM_REG_R0, gpu_addr)

    uc.hook_add(unicorn.UC_HOOK_CODE, on_tex_ctor, begin=ASD_TEXTURE_CTOR, end=ASD_TEXTURE_CTOR + 4)
    uc.hook_add(
        unicorn.UC_HOOK_CODE,
        on_alloc_align,
        begin=ASD_MEM_ALLOC_ALIGN,
        end=ASD_MEM_ALLOC_ALIGN + 4,
    )
    uc.hook_add(unicorn.UC_HOOK_CODE, on_gpu_addr, begin=ASD_GPU_ADDRESS, end=ASD_GPU_ADDRESS + 4)

    uc.reg_write(A.UC_ARM_REG_R0, alternate & 0xFFFFFFFF)
    uc.reg_write(A.UC_ARM_REG_R1, 0x11111111)
    uc.reg_write(A.UC_ARM_REG_R2, 0x22222222)
    uc.reg_write(A.UC_ARM_REG_R3, 0x33333333)
    uc.reg_write(A.UC_ARM_REG_SP, SP_INIT)
    uc.reg_write(A.UC_ARM_REG_LR, RETURN_ADDR)
    for reg, val in zip(CALLEE_REGS, CALLEE_SENTINELS):
        uc.reg_write(reg, val)

    uc.emu_start(entry, RETURN_ADDR, timeout=1_000_000, count=20_000)

    sp_after = uc.reg_read(A.UC_ARM_REG_SP)
    pc_after = uc.reg_read(A.UC_ARM_REG_PC)
    callee_after = [uc.reg_read(reg) for reg in CALLEE_REGS]
    abi_ok = (
        callee_after == CALLEE_SENTINELS
        and sp_after == SP_INIT
        and pc_after == RETURN_ADDR
    )

    scene_after = bytes(uc.mem_read(SCENE_ADDR, SCENE_SIZE))
    textures_after = [bytes(uc.mem_read(ptr, TEX_SIZE)) for ptr in tex_addrs]
    return {
        "calls": calls,
        "scene_after": scene_after,
        "textures_after": textures_after,
        "abi_ok": abi_ok,
        "sp_after": sp_after,
        "pc_after": pc_after,
    }


def states_equal(orig: dict[str, Any], cand: dict[str, Any]) -> bool:
    return (
        orig["calls"] == cand["calls"]
        and orig["scene_after"] == cand["scene_after"]
        and orig["textures_after"] == cand["textures_after"]
        and orig["abi_ok"]
        and cand["abi_ok"]
    )


def make_scene(fill: int = 0xAA, field_fdc: int = 0) -> bytes:
    buf = bytearray([fill & 0xFF] * SCENE_SIZE)
    struct.pack_into("<I", buf, 0xFDC, field_fdc & 0xFFFFFFFF)
    return bytes(buf)


def build_cases(seed: int, random_cases: int) -> list[tuple[str, int, bytes]]:
    cases: list[tuple[str, int, bytes]] = [
        ("alternate_0_fresh", 0, make_scene(fill=0xAA, field_fdc=0)),
        ("alternate_1_fresh", 1, make_scene(fill=0xAA, field_fdc=0)),
        ("alternate_max_u32_fresh", 0xFFFFFFFF, make_scene(fill=0x5A, field_fdc=0)),
        ("alternate_0_already_init", 0, make_scene(fill=0x77, field_fdc=0x20009000)),
        ("alternate_1_already_init", 1, make_scene(fill=0x77, field_fdc=0x20009000)),
    ]
    rng = random.Random(seed)
    for idx in range(random_cases):
        alt = rng.choice([0, 1, rng.randrange(2, 0x10000)])
        fdc = 0 if idx % 3 != 2 else 0x20000000 + rng.randrange(0x1000, 0x8000, 4)
        scene = bytearray(rng.randbytes(SCENE_SIZE))
        struct.pack_into("<I", scene, 0xFDC, fdc)
        cases.append((f"rand_{idx}", alt, bytes(scene)))
    return cases


def run(
    image_path: Path,
    output_dir: Path,
    *,
    seed: int = 18,
    cases: int = 4,
    overwrite: bool = False,
) -> dict[str, Any]:
    output_dir.mkdir(parents=True, exist_ok=True)
    report_path = output_dir / "report.json"
    if report_path.exists() and not overwrite:
        raise FileExistsError(
            f"Report already exists at {report_path}; pass --overwrite to replace."
        )

    image = verify_reference(image_path)
    cand_code, rodata, meta = compile_candidate(SOURCE, out_dir=output_dir)

    direct_results: list[dict[str, Any]] = []
    for label, alt, init_scene in build_cases(seed, cases):
        orig = execute_case(image, None, b"", alt, init_scene)
        cand = execute_case(image, cand_code, rodata, alt, init_scene)
        call_parity = orig["calls"] == cand["calls"]
        scene_parity = orig["scene_after"] == cand["scene_after"]
        texture_parity = orig["textures_after"] == cand["textures_after"]
        abi_ok = orig["abi_ok"] and cand["abi_ok"]
        passed = call_parity and scene_parity and texture_parity and abi_ok
        direct_results.append(
            {
                "label": label,
                "alternate": hex(alt),
                "initial_fdc": hex(struct.unpack_from("<I", init_scene, 0xFDC)[0]),
                "call_count": len(orig["calls"]),
                "call_parity": call_parity,
                "scene_parity": scene_parity,
                "texture_parity": texture_parity,
                "abi_ok": abi_ok,
                "passed": passed,
            }
        )

    source_text = SOURCE.read_text(encoding="utf-8")
    mutants = [
        (
            "wrong_early_return_skip_ctor",
            "    AsdTexture* texture = AsdTexture_func_002bd940(0u);\n    if (scene->field_fdc != nullptr) {\n        return;\n    }",
            "    if (scene->field_fdc != nullptr) {\n        return;\n    }\n    AsdTexture* texture = AsdTexture_func_002bd940(0u);",
            0,
            make_scene(fill=0x77, field_fdc=0x20009000),
        ),
        (
            "wrong_alternate_pool",
            "InitFrameTexture(texture, 0x200u, 0x190u, 0x64000u, 0x30000u);",
            "InitFrameTexture(texture, 0x200u, 0x190u, 0x64000u, 0x20000u);",
            1,
            make_scene(fill=0xAA, field_fdc=0),
        ),
        (
            "wrong_fe0_flag",
            "        scene->field_fe0 = 1u;",
            "        scene->field_fe0 = 0u;",
            0,
            make_scene(fill=0xAA, field_fdc=0),
        ),
        (
            "wrong_missing_clear_fd8",
            "    scene->field_fd8 = 0u;",
            "    // omitted: scene->field_fd8 = 0u;",
            1,
            make_scene(fill=0xAA, field_fdc=0),
        ),
    ]
    controls: list[dict[str, Any]] = []
    with tempfile.TemporaryDirectory() as tmp:
        tmp_dir = Path(tmp)
        for name, before, after, ctrl_alt, ctrl_scene in mutants:
            if before not in source_text:
                raise ValueError(f"mutant anchor not found: {before}")
            orig_ref = execute_case(image, None, b"", ctrl_alt, ctrl_scene)
            mutant_src = tmp_dir / f"{name}.cpp"
            mutant_src.write_text(source_text.replace(before, after, 1), encoding="utf-8")
            m_code, m_rodata, _ = compile_candidate(mutant_src)
            m_res = execute_case(image, m_code, m_rodata, ctrl_alt, ctrl_scene)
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
            "reason": (
                "6 direct ARM BL callers (0x001B4458, 0x001BB690, 0x001D2B5C, "
                "0x001D5BEC, 0x002EEDA0, 0x003C8444) ignore return value (void); "
                "callee trace, FrameTexScene/AsdTexture memory, and ABI parity are verified directly."
            ),
        },
        "limitations": [
            "Extern callees AsdTexture_func_002bd940 (0x002BD940), AsdMem_AllocAlign (0x002C54F0), and AsdGpu_Address (0x002BC300) are stubbed at their code.bin VAs.",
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
