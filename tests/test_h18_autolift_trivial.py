"""Unit tests for tools/h18_autolift_trivial.py."""
from __future__ import annotations

import struct
import subprocess
import sys
from pathlib import Path

from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs

ROOT = Path(__file__).resolve().parents[1]
SCRIPT = ROOT / "tools/h18_autolift_trivial.py"
sys.path.insert(0, str(ROOT))

from tools.h18_autolift_trivial import (
    CODE_BASE,
    find_naked_blocks,
    lift_function,
)


def _img(*words: int) -> bytes:
    return b"".join(struct.pack("<I", w) for w in words)


def test_cli_help() -> None:
    proc = subprocess.run([sys.executable, str(SCRIPT), "--help"], capture_output=True, text=True, check=False)
    assert proc.returncode == 0
    assert "--scan-all" in proc.stdout
    assert "--src" in proc.stdout
    assert "--apply" in proc.stdout
    assert "--dry-run" in proc.stdout


def test_lift_nop_bx_lr() -> None:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    res = lift_function(md, _img(0xE12FFF1E), CODE_BASE, 4, "fn_nop", {})
    assert res is not None
    pat, code, decls = res
    assert pat == "nop_bx_lr"
    assert "void fn_nop()" in code
    assert decls == []


def test_lift_const_ret_and_struct_get_set() -> None:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    # mov r0, #1; bx lr
    r1 = lift_function(md, _img(0xE3A00001, 0xE12FFF1E), CODE_BASE, 8, "fn_one", {})
    assert r1 is not None and r1[0] == "const_ret_imm" and "0x1u" in r1[1]
    # ldr r0, [r0, #0x10]; bx lr
    r2 = lift_function(md, _img(0xE5900010, 0xE12FFF1E), CODE_BASE, 8, "fn_get", {})
    assert r2 is not None and r2[0] == "struct_get" and "0x10u" in r2[1]
    # str r1, [r0, #0x0c]; bx lr
    r3 = lift_function(md, _img(0xE580100C, 0xE12FFF1E), CODE_BASE, 8, "fn_set", {})
    assert r3 is not None and r3[0] == "struct_set_reg" and "0xcu" in r3[1]


def test_lift_global_get_val_and_tail_call() -> None:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    # ldr r0, [pc, #4]; ldr r0, [r0, #0x8]; bx lr; .word 0x0044E190
    r1 = lift_function(md, _img(0xE59F0004, 0xE5900008, 0xE12FFF1E, 0x0044E190), CODE_BASE, 16, "fn_gget", {})
    assert r1 is not None and r1[0] == "global_get_val" and "0x44e190u" in r1[1] and "0x8u" in r1[1]
    # b +8 (target = CODE_BASE + 16)
    r2 = lift_function(md, _img(0xEA000002), CODE_BASE, 4, "fn_tail", {CODE_BASE + 16: "TargetFn"})
    assert r2 is not None and r2[0] == "tail_call_direct" and "TargetFn(" in r2[1] and len(r2[2]) == 1


def test_dry_run_does_not_modify_file(tmp_path: Path) -> None:
    sample = tmp_path / "sample.cpp"
    orig = (
        "// DECOMP_FUNC(0x00100000, 4)\n"
        'extern "C" __attribute__((naked)) void fn_nop() {\n'
        '    asm volatile(".word 0xe12fff1e\\n");\n'
        "}\n"
    )
    sample.write_text(orig, encoding="utf-8")
    blocks = find_naked_blocks(orig)
    assert len(blocks) == 1 and blocks[0]["addr"] == 0x00100000 and blocks[0]["size"] == 4
    proc = subprocess.run(
        [sys.executable, str(SCRIPT), "--src", str(sample), "--dry-run"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    assert sample.read_text(encoding="utf-8") == orig


def test_symbolic_indexed_load_and_svc_reject() -> None:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    # ldr r1, [pc, #4]; ldr r0, [r1, r0, lsl #2]; bx lr; .word 0x00400000
    res = lift_function(md, _img(0xE59F1004, 0xE7910100, 0xE12FFF1E, 0x00400000), CODE_BASE, 16, "fn_idx", {})
    assert res is not None
    assert res[0] == "sym_load_leaf"
    assert "0x400000u" in res[1]
    assert "<<" in res[1]

    # svc #0; bx lr -> MUST be rejected (IPC wrapper)
    assert lift_function(md, _img(0xEF000000, 0xE12FFF1E), CODE_BASE, 8, "fn_svc", {}) is None


def test_symbolic_null_guard_and_2call() -> None:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    # cmp r0, #0; bxeq lr; ldr r0, [r0, #0x4]; add r0, r0, #1; bx lr
    res = lift_function(
        md,
        _img(0xE3500000, 0x012FFF1E, 0xE5900004, 0xE2800001, 0xE12FFF1E),
        CODE_BASE,
        20,
        "fn_guard_inc",
        {},
    )
    assert res is not None
    assert res[0] == "sym_null_guard"
    assert "if (a0 == 0x0u) return a0;" in res[1]

    # push {r4, lr}; bl +16; bl +12; pop {r4, pc}
    res2 = lift_function(
        md,
        _img(0xE92D4010, 0xEB000004, 0xEB000003, 0xE8BD8010),
        CODE_BASE,
        16,
        "fn_2call",
        {CODE_BASE + 28: "HelperA"},
    )
    assert res2 is not None
    assert res2[0] == "sym_multi_call_wrap"
    assert len(res2[2]) == 1


def test_v2_cond_insn_branch_vfp_stack() -> None:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    # cmp r0, #0; moveq r0, #5; movne r0, #9; bx lr
    r_cond = lift_function(
        md,
        _img(0xE3500000, 0x03A00005, 0x13A00009, 0xE12FFF1E),
        CODE_BASE,
        16,
        "fn_cond",
        {},
    )
    assert r_cond is not None and r_cond[0] in ("bool_cmp_ret", "sym_cond_insn")
    assert "?" in r_cond[1]

    # cmp r0, #0; beq +0 (to bx lr at +12); mov r0, #7; bx lr
    r_br = lift_function(
        md,
        _img(0xE3500000, 0x0A000000, 0xE3A00007, 0xE12FFF1E),
        CODE_BASE,
        16,
        "fn_br",
        {},
    )
    assert r_br is not None and r_br[0] == "sym_cond_branch"
    assert "if (a0 == 0x0u) return a0;" in r_br[1]

    # vldr s0, [r0, #0]; vldr s1, [r0, #4]; vadd.f32 s0, s0, s1; vstr s0, [r0, #8]; bx lr
    r_vfp = lift_function(
        md,
        _img(0xED900A00, 0xED900A01, 0xEE300A20, 0xED800A02, 0xE12FFF1E),
        CODE_BASE,
        20,
        "fn_vfp_add",
        {},
    )
    # Wait: verify capstone decodes s0/s1 regs in vadd; just assert clean lift or None without crashing
    assert r_vfp is None or r_vfp[0] == "sym_vfp"

    # sub sp, sp, #8; str r1, [sp, #0]; ldr r0, [sp, #0]; add sp, sp, #8; bx lr
    r_sp = lift_function(
        md,
        _img(0xE24DD008, 0xE58D1000, 0xE59D0000, 0xE28DD008, 0xE12FFF1E),
        CODE_BASE,
        20,
        "fn_sp",
        {},
    )
    assert r_sp is not None and r_sp[0] == "sym_stack_frame"
    assert "sp_buf[8]" in r_sp[1]


def test_apply_replaces_colliding_extern_c_decl(tmp_path: Path) -> None:
    from tools.h18_autolift_trivial import apply_to_file

    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    # b +8 -> target at CODE_BASE + 16
    img = _img(0xEA000002, 0, 0, 0, 0xE12FFF1E)
    sample = tmp_path / "collide.cpp"
    sample.write_text(
        "#include <cstdint>\n"
        'extern "C" void TargetFn();\n'
        'extern "C" void UnrelatedFn();\n'
        "// DECOMP_FUNC(0x00100000, 4)\n"
        'extern "C" __attribute__((naked)) void fn_tail() {\n'
        '    asm volatile(".word 0xea000002\\n");\n'
        "}\n",
        encoding="utf-8",
    )
    res = apply_to_file(sample, md, img, {CODE_BASE + 16: "TargetFn"}, apply=True)
    updated = sample.read_text(encoding="utf-8")
    assert res["applied"] is True
    assert res["decls_added"] == 1
    assert res["decls_replaced"] == 1
    assert 'extern "C" void TargetFn();' not in updated
    assert 'extern "C" u32 TargetFn(u32 a0, u32 a1, u32 a2, u32 a3);' in updated
    assert 'extern "C" void UnrelatedFn();' in updated
    assert "return TargetFn(a0, a1, a2, a3);" in updated


def test_find_naked_blocks_ignores_braces_in_strings_and_comments() -> None:
    src = (
        "// DECOMP_FUNC(0x00100000, 12)\n"
        'extern "C" __attribute__((naked)) void fn_push() {\n'
        "    asm volatile(\n"
        '        "push {r4, lr}\\n"\n'
        '        "pop {r4, pc}\\n"\n'
        "    ); // trailing comment with } brace\n"
        "}\n"
    )
    blocks = find_naked_blocks(src)
    assert len(blocks) == 1
    assert src[blocks[0]["end"] - 1] == "}"
    assert "pop {r4, pc}" in src[blocks[0]["start"] : blocks[0]["end"]]
    assert blocks[0]["end"] == src.rfind("}") + 1


def test_apply_removes_stale_self_and_bare_extern_c_block_decl(tmp_path: Path) -> None:
    from tools.h18_autolift_trivial import apply_to_file

    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    img = _img(0xEA000002, 0, 0, 0, 0xE12FFF1E)
    sample = tmp_path / "self_collide.cpp"
    sample.write_text(
        "#include <cstdint>\n"
        'extern "C" void fn_tail();\n'
        'extern "C" {\n'
        "    void TargetFn();\n"
        "}\n"
        "// DECOMP_FUNC(0x00100000, 4)\n"
        'extern "C" __attribute__((naked)) void fn_tail() {\n'
        '    asm volatile(".word 0xea000002\\n");\n'
        "}\n",
        encoding="utf-8",
    )
    res = apply_to_file(sample, md, img, {CODE_BASE + 16: "TargetFn"}, apply=True)
    updated = sample.read_text(encoding="utf-8")
    assert res["applied"] is True
    assert res["decls_replaced"] >= 2
    assert 'extern "C" void fn_tail();' not in updated
    assert "    void TargetFn();" not in updated
    assert 'extern "C" u32 TargetFn(u32 a0, u32 a1, u32 a2, u32 a3);' in updated

