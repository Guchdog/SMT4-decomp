"""Unit tests for the deterministic ARM32 -> C++ CFG lifter (tools/h18_autolift_cfg.py)."""
from __future__ import annotations

import struct
import sys
from pathlib import Path

from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_autolift_cfg import CODE_BASE, lift_function_cfg


def _make_md() -> Cs:
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    return md


def _pad_image(words: list[int], addr: int = 0x00100000) -> bytes:
    buf = bytearray(max(0x2000, (addr - CODE_BASE) + len(words) * 4 + 0x100))
    struct.pack_into(f"<{len(words)}I", buf, addr - CODE_BASE, *words)
    return bytes(buf)


def test_lift_backward_loop() -> None:
    # mov r1, #0; L: adds r1, r1, #1; cmp r1, r0; bne L; mov r0, r1; bx lr
    words = [
        0xE3A01000,  # mov r1, #0
        0xE2911001,  # adds r1, r1, #1
        0xE1510000,  # cmp r1, r0
        0x1AFFFFFC,  # bne -8 (0x100004)
        0xE1A00001,  # mov r0, r1
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "L_00100004:;" in res["c_code"]
    assert "goto L_00100004;" in res["c_code"]
    assert "return r0;" in res["c_code"]


def test_lift_if_else_and_flags() -> None:
    # cmp r0, #0; beq +4 (skip mov); mov r0, #1; b +0 (end); mov r0, #2; bx lr
    words = [
        0xE3500000,  # cmp r0, #0
        0x0A000001,  # beq 0x100010
        0xE3A00001,  # mov r0, #1
        0xEA000000,  # b 0x100014
        0xE3A00002,  # mov r0, #2
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "if (Z) { goto L_00100010; }" in res["c_code"]
    assert "goto L_00100014;" in res["c_code"]


def test_lift_indirect_blx_and_literal_pool() -> None:
    # ldr r12, [pc, #4]; blx r12; bx lr; .word 0x00441234
    words = [
        0xE59FC004,  # ldr r12, [pc, #4] -> 0x10000c
        0xE12FFF3C,  # blx r12
        0xE12FFF1E,  # bx lr
        0x00441234,  # literal pool word
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "0x441234u" in res["c_code"]
    assert "reinterpret_cast<u32(*)(u32,u32,u32,u32)>(r12)(r0, r1, r2, r3);" in res["c_code"]


def test_lift_ldrd_strd() -> None:
    # ldrd r2, r3, [r0]; strd r2, r3, [r1]; bx lr
    words = [
        0xE1C020D0,  # ldrd r2, r3, [r0]
        0xE1C120F0,  # strd r2, r3, [r1]
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "r2 = _cfg_rd32(_a); r3 = _cfg_rd32(_a + 4u);" in res["c_code"]
    assert "_cfg_wr32(_a, r2); _cfg_wr32(_a + 4u, r3);" in res["c_code"]


def test_skip_svc_cleanly() -> None:
    # ARMv6K DSB `mcr p15, #0, r0, c7, c10, #4` now lowers to `__sync_synchronize();`.
    dsb_words = [0xEE070F9A, 0xE12FFF1E]
    dsb_res, dsb_reason = lift_function_cfg(0x00100000, len(dsb_words) * 4, _pad_image(dsb_words), _make_md(), {})
    assert dsb_res is not None, dsb_reason
    assert "__sync_synchronize();" in dsb_res["c_code"]
    # Non-barrier coproc instruction `mcr p15, #0, r0, c7, c10, #1` (cache clean by MVA) is skipped cleanly.
    words = [0xEE070F3A, 0xE12FFF1E]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is None
    assert reason.startswith("unsupported_sys:mcr")


def test_lift_2op_shift_and_has_loops() -> None:
    # lsr r0, r0, #2 (alias encoded with 3 ops or 2); lsl r0, #1; bx lr
    # Using classic ARM encodings: lsr r0, r0, #2; bx lr
    words = [
        0xE1A00120,  # lsr r0, r0, #2 (Capstone emits 3 ops: r0, r0, #2)
        0xE1A00080,  # lsl r0, r0, #1
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert res["has_loops"] is False
    assert ">>" in res["c_code"]
    assert "<<" in res["c_code"]


def test_lift_vldmia_vstmia_vcvt() -> None:
    # vldmia r0, {s0, s1}; vcvt.f32.s32 s2, s0; vstmia r1, {s2}; bx lr
    words = [
        0xEC900A02,  # vldmia r0, {s0, s1}
        0xEEB81AC0,  # vcvt.f32.s32 s2, s0
        0xEC811A01,  # vstmia r1, {s2}
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert res["uses_vfp"] is True
    assert "s[0] = _cfg_rd32(_b + 0u);" in res["c_code"]
    assert "static_cast<float>(static_cast<s32>(s[0]))" in res["c_code"]
    assert "_cfg_wr32(_b + 0u, s[2]);" in res["c_code"]


def test_lift_vmla_vmls_and_conditional_vfp() -> None:
    # vmla.f32 s0, s1, s2; vmls.f32 s0, s1, s2; vmovgt.f32 s0, s1; vmov.f64 d0, d1; bx lr
    words = [
        0xEE000A81,  # vmla.f32 s0, s1, s2
        0xEE000AC1,  # vmls.f32 s0, s1, s2
        0xCEB00A60,  # vmovgt.f32 s0, s1
        0xEEB00B41,  # vmov.f64 d0, d1
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert res["uses_vfp"] is True
    assert "+ (_cfg_f32(s[1]) * _cfg_f32(s[2]))" in res["c_code"]
    assert "- (_cfg_f32(s[1]) * _cfg_f32(s[2]))" in res["c_code"]
    assert "if (!Z && (N == V)) { s[0] = s[1]; }" in res["c_code"]
    assert "s[0] = s[2]; s[1] = s[3];" in res["c_code"]


def test_lift_ldr_pc_switch_table() -> None:
    # 0x100000: cmp r0, #2
    # 0x100004: ldrlo pc, [pc, r0, lsl #2]  -> table at 0x10000c
    # 0x100008: b 0x10001c (default)
    # 0x10000c: .word 0x100014 (case 0)
    # 0x100010: .word 0x100018 (case 1)
    # 0x100014: mov r0, #10; bx lr
    # 0x100018: mov r0, #20; bx lr
    # 0x10001c: mov r0, #99; bx lr
    words = [
        0xE3500002,  # cmp r0, #2
        0x379FF100,  # ldrlo pc, [pc, r0, lsl #2]
        0xEA000003,  # b 0x10001c
        0x00100014,  # case 0
        0x00100018,  # case 1
        0xE3A0000A,  # mov r0, #10
        0xE3A00014,  # mov r0, #20
        0xE3A00063,  # mov r0, #99
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "switch (r0)" in res["c_code"]
    assert "case 0u: goto L_00100014;" in res["c_code"]
    assert "case 1u: goto L_00100018;" in res["c_code"]
    assert "L_00100014:;" in res["c_code"]
    assert "L_00100018:;" in res["c_code"]


def test_lift_ldrex_strex() -> None:
    # ldrex r2, [r0]; strex r3, r1, [r0]; bx lr
    words = [
        0xE1902F9F,  # ldrex r2, [r0]
        0xE1803F91,  # strex r3, r1, [r0]
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "r2 = _cfg_rd32(r0);" in res["c_code"]
    assert "_cfg_wr32(r0, r1); r3 = 0u;" in res["c_code"]


def test_lift_vsqrt_and_tls_mrc() -> None:
    # vsqrt.f32 s0, s1; mrc p15, #0, r0, c13, c0, #3; bx lr
    words = [
        0xEEB10AC0,  # vsqrt.f32 s0, s1
        0xEE1D0F70,  # mrc p15, #0, r0, c13, c0, #3
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "_cfg_sqrtf(" in res["c_code"]
    assert "r0 = _cfg_get_tls();" in res["c_code"]


def test_lift_fallthrough_stub() -> None:
    # 0x100000: cmp r0, #0; bxeq lr (falls through into 0x100008!)
    words = [
        0xE3500000,  # cmp r0, #0
        0x012FFF1E,  # bxeq lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "return __h18_call_00100008(r0, r1, r2, r3);" in res["c_code"]
    assert any("__h18_call_00100008" in d for d in res["extern_decls"])


def test_lift_stops_before_inline_ascii_pool() -> None:
    # 0x100000: add r0, pc, #0 (points to 0x100008 "MT4\\"); bx lr; .ascii "MT4\\"
    words = [
        0xE28F0000,  # add r0, pc, #0 -> 0x100008
        0xE12FFF1E,  # bx lr
        0x5C34544D,  # "MT4\\" (would decode as ldcpl without pool_min guard)
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "return r0;" in res["c_code"]


def test_lift_svc_ipc_wrapper() -> None:
    # mrc p15, #0, r1, c13, c0, #3; str r0, [r1, #0x80]; svc #0x32; bx lr
    words = [
        0xEE1D1F70,  # mrc p15, #0, r1, c13, c0, #3
        0xE5810080,  # str r0, [r1, #0x80]
        0xEF000032,  # svc #0x32
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "_cfg_get_tls()" in res["c_code"]
    assert 'asm volatile("svc #0x32"' in res["c_code"]


def test_lift_thumb_blx_imm_uses_interworking_ptr() -> None:
    # 0x100000: blx #0x10000a (Thumb target with bit 1 set)
    words = [
        0xFA000001,  # blx #0x10000c
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x0010000du)" in res["c_code"]


def test_lift_skip_mrseq_byte_table_word() -> None:
    # 0x100000: mov r0, #1; bx lr; .word 0x01010101 (decodes as `mrseq r0, apsr`)
    words = [
        0xE3A00001,  # mov r0, #1
        0xE12FFF1E,  # bx lr
        0x01010101,  # inline byte-table filler word
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "return r0;" in res["c_code"]
    assert "mrseq" not in res["c_code"]


def test_lift_mlas_sets_nz_flags() -> None:
    # mlas r0, r1, r2, r3; bx lr
    words = [
        0xE0303291,  # mlas r0, r1, r2, r3
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "r0 = r3 + (r1 * r2); _cfg_logic_f(r0, N, Z);" in res["c_code"]


def test_lift_uhadd8_uqsub8_uxtab_rrx() -> None:
    # uhadd8 r0, r1, r2; uqsub8 r3, r0, r2; uxtab r0, r3, r1; rrx r0, r0; bx lr
    words = [
        0xE6710F92,  # uhadd8 r0, r1, r2
        0xE6603FF2,  # uqsub8 r3, r0, r2
        0xE6E30071,  # uxtab r0, r3, r1
        0xE1A00060,  # rrx r0, r0
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "r0 = _cfg_uhadd8(r1, r2);" in res["c_code"]
    assert "r3 = _cfg_uqsub8(r0, r2);" in res["c_code"]
    assert "r0 = (r3) + ((r1) & 0xFFu);" in res["c_code"]
    assert "r0 = (C ? 0x80000000u : 0u) | ((r0) >> 1u);" in res["c_code"]


def test_lift_mcr_dmb_barrier() -> None:
    # mcr p15, #0, r1, c7, c10, #5 (ARMv6K DMB); bx lr
    words = [
        0xEE071FBA,  # mcr p15, #0, r1, c7, c10, #5
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "__sync_synchronize();" in res["c_code"]


def test_lift_uqadd8_and_uadd8() -> None:
    # uqadd8 r0, r1, r2; uadd8 r3, r0, r2; bx lr
    words = [
        0xE6610F92,  # uqadd8 r0, r1, r2
        0xE6513F92,  # uadd8 r3, r1, r2
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "r0 = _cfg_uqadd8(r1, r2);" in res["c_code"]
    assert "r3 = _cfg_uadd8(r1, r2);" in res["c_code"]


def test_lift_add_pc_branch_table() -> None:
    # 0x100000: add pc, pc, ip, lsl #2
    # 0x100004: mov r0, r0 (nop)
    # 0x100008: b 0x100010 (case 0)
    # 0x10000c: b 0x100014 (case 1)
    # 0x100010: mov r0, #1; bx lr
    # 0x100014: mov r0, #2; bx lr
    words = [
        0xE08FF10C,  # add pc, pc, ip, lsl #2
        0xE1A00000,  # mov r0, r0
        0xEA000000,  # b 0x100010
        0xEA000000,  # b 0x100014
        0xE3A00001,  # mov r0, #1
        0xE3A00002,  # mov r0, #2
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "switch (r12)" in res["c_code"]
    assert "case 0u: goto L_00100010;" in res["c_code"]
    assert "case 1u: goto L_00100014;" in res["c_code"]


def test_skip_thumb_push_lr_func() -> None:
    # Thumb `push {r4, lr}` (0xB510) at entry
    buf = bytearray(0x2000)
    struct.pack_into("<HH", buf, 0, 0xB510, 0xBD10)
    res, reason = lift_function_cfg(0x00100000, 4, bytes(buf), _make_md(), {})
    assert res is None
    assert reason == "thumb_func"


def test_lift_vfp_preserves_s0_arg_and_return() -> None:
    # Matches 10_a:0x00147288: `vstr s0, [r0, #0x64]; bx lr`
    words = [
        0xED800A19,  # vstr s0, [r0, #0x64]
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert '__asm__ volatile("vmov %0, s0" : "=r"(s[0]));' in code
    assert code.index('vmov %0, s0') < code.index("_cfg_wr32((r0 + 0x64u), s[0]);")
    assert '__asm__ volatile("vmov s0, %0" : : "r"(s[0]));' in code


def test_lift_vfp_preserves_s0_through_s7_args() -> None:
    # Matches 10_c:0x0027f170: `vsub.f32 s0, s0, s4; vsub.f32 s1, s2, s6; vadd.f32 s3, s3, s7; bx lr`
    words = [
        0xEE300A42,  # vsub.f32 s0, s0, s4
        0xEE710A43,  # vsub.f32 s1, s2, s6
        0xEE711AA3,  # vadd.f32 s3, s3, s7
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    for sk in (0, 1, 2, 3, 4, 6, 7):
        assert f'__asm__ volatile("vmov %0, s{sk}" : "=r"(s[{sk}]));' in code
    # Unreferenced high arg register s8 must NOT be emitted.
    assert "vmov %0, s8" not in code


def test_lift_lsrs_3op_shifted_alias_bug() -> None:
    # Matches 17_c:0x003537f4: `lsrs r1, r0, #0x1f; moveq r0, #0; bx lr`
    words = [
        0xE1B01FA0,  # lsrs r1, r0, #0x1f
        0x03A00000,  # moveq r0, #0
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "r1 = (r0 >> 31u); _cfg_logic_f(r1, N, Z);" in code
    assert "((r1) >>" not in code


def test_lift_vpush_d8_sp_offset() -> None:
    # Matches 44_a:0x003065a0 prologue: `push {r0, lr}; vpush {d8}; sub sp, #0x10; ldr r0, [sp, #0x18]; add sp, #0x10; vpop {d8}; pop {r0, pc}`
    words = [
        0xE92D4001,  # push {r0, lr}
        0xED2D8B02,  # vpush {d8}
        0xE24DD010,  # sub sp, sp, #0x10
        0xE59D0018,  # ldr r0, [sp, #0x18]
        0xE28DD010,  # add sp, sp, #0x10
        0xECBD8B02,  # vpop {d8}
        0xE8BD8001,  # pop {r0, pc}
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "sp -= 8u;" in code
    assert "sp += 8u;" in code
    assert "r0 = _cfg_rd32((sp + 0x18u));" in code


def test_lift_unaligned_thumb_add_pc_table_and_fallthrough() -> None:
    # Verify unaligned Thumb interworking emits `reinterpret_cast<...>(addr | 1u)(...)`
    # and never emits a direct `__h18_call_*` declaration that triggers R_ARM_CALL errors.
    words = [
        0xFA000001,  # blx #0x10000c
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    assert "reinterpret_cast<u32(*)(u32,u32,u32,u32)>(0x0010000du)" in res["c_code"]
    assert "__h18_call_0010000c" not in res["c_code"]


def test_lift_ldr_preindex_writeback_dst_equals_index() -> None:
    # Matches 22_c:0x0031cd78: `ldr r1, [r0, r1, lsl #3]!` (dst `r1` == index `r1`)
    # Must capture `_a` and `_wb` BEFORE writing `r1`, otherwise `r0` gets updated with the loaded value!
    words = [
        0xE7B01181,  # ldr r1, [r0, r1, lsl #3]!
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "{ u32 _a = (r0 + (r1 << 3u)); u32 _wb = (r0 + (r1 << 3u)); r1 = _cfg_rd32(_a); r0 = _wb; }" in code


def test_lift_reg_shift_masks_to_byte() -> None:
    # Matches 24_b:0x002f14fc: `bic r1, r2, r1, lsl r4`
    # Real ARM32 masks register shift counts to bits [7:0], so r4 = 0x20070000 shifts by 0 (not >=32!).
    words = [
        0xE1C21411,  # bic r1, r2, r1, lsl r4
        0xE1A00450,  # asr r0, r0, r4
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "(((r4 & 0xFFu) >= 32u) ? 0u : (r1 << (r4 & 31u)))" in code
    assert "((r4) & 0xFFu) >= 32u ? 31u : ((r4) & 0xFFu)" in code


def test_lift_incoming_stack_args_sp_headroom() -> None:
    # Matches 10_b:0x00396298: `vldmia sp, {s0, s1, s2}; ...; bx lr`
    # Must widen signature to 8 args (a4..a7 = caller [sp+0..12]), add +16B headroom above `sp`,
    # and seed [sp+0..12] so reading caller stack args is never out-of-bounds!
    words = [
        0xEC9D0A03,  # vldmia sp, {s0, s1, s2}
        0xE12FFF1E,  # bx lr
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11" in code
    assert "alignas(8) u8 sp_buf[288];" in code
    assert (
        "_cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); "
        "_cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);"
        in code
    )


def test_lift_incoming_stack_args_after_push() -> None:
    # Matches 26_c:0x003593f0: `push {r4, r5, r6, lr}; ldr ip, [sp, #0x10]; ...; pop {r4, r5, r6, pc}`
    # `stack_depth=16`, `[sp, #0x10]` accesses caller `a4` -> must widen signature to 8 args!
    words = [
        0xE92D4070,  # push {r4, r5, r6, lr}
        0xE59DC010,  # ldr ip, [sp, #0x10]
        0xE1A0000C,  # mov r0, ip
        0xE8BD8070,  # pop {r4, r5, r6, pc}
    ]
    res, reason = lift_function_cfg(0x00100000, len(words) * 4, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10, u32 a11" in code
    assert (
        "_cfg_wr32(sp + 0u, a4); _cfg_wr32(sp + 4u, a5); _cfg_wr32(sp + 8u, a6); _cfg_wr32(sp + 12u, a7); "
        "_cfg_wr32(sp + 16u, a8); _cfg_wr32(sp + 20u, a9); _cfg_wr32(sp + 24u, a10); _cfg_wr32(sp + 28u, a11);"
        in code
    )


def test_lift_extends_truncated_conditional_tail() -> None:
    # Matches 39_b:0x0016e438: declared size=8 ends at conditional `movge pc, lr`;
    # reload tail follows immediately at +8..+12 and returns via `mov pc, lr`.
    words = [
        0xE3500000,  # 0x100000: cmp r0, #0
        0xAA000000,  # 0x100004: bge 0x10000c
        0xE3A00002,  # 0x100008: mov r0, #2
        0xE1A0F00E,  # 0x10000c: mov pc, lr
    ]
    res, reason = lift_function_cfg(0x00100000, 8, _pad_image(words), _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "// DECOMP_FUNC(0x00100000, 8)" in code
    assert "L_0010000c:;" in code
    assert "r0 = 0x2u;" in code


def test_lift_resumes_disasm_past_inline_switch_table() -> None:
    # Real SMT4 regression: `0x27154c` (8,316 B) has an inline switch table at `0x271570`
    # whose entry [4] stops Capstone disasm early; must resume past table data and emit real cases.
    from tools.h18_autolift_cfg import DEFAULT_IMAGE
    import re

    if not DEFAULT_IMAGE.exists():
        return
    img = DEFAULT_IMAGE.read_bytes()
    res, reason = lift_function_cfg(0x0027154C, 8316, img, _make_md(), {})
    assert res is not None, reason
    code = res["c_code"]
    assert "switch (r0) {  default: break; }" not in code
    assert len(re.findall(r"\bcase \d+u:", code)) >= 35

    res2, reason2 = lift_function_cfg(0x001FC644, 4876, img, _make_md(), {})
    assert res2 is not None, reason2
    code2 = res2["c_code"]
    assert "switch (r1) {  default: break; }" not in code2
    assert len(re.findall(r"\bcase \d+u:", code2)) >= 25


def test_lift_branch_triggered_multi_pool_skipping() -> None:
    # Real SMT4 regression (v6.7): non-switch giant functions with mid-function literal pools
    # must trigger the CFG worklist via `b`/`b<cc>` targeting `[pool_min, eff_end)`.
    from tools.h18_autolift_cfg import DEFAULT_IMAGE

    if not DEFAULT_IMAGE.exists():
        return
    img = DEFAULT_IMAGE.read_bytes()
    for addr, size, min_lines in (
        (0x001A310C, 15148, 3000),  # ui/status.cpp
        (0x00133568, 14908, 3000),  # engine/block_133568.cpp
        (0x0025F8F0, 11004, 2500),  # ui/minimap.cpp
        (0x003CCCD8, 9192, 2000),   # battle/btl_main.cpp
    ):
        res, reason = lift_function_cfg(addr, size, img, _make_md(), {})
        assert res is not None, f"{hex(addr)}: {reason}"
        assert len(res["c_code"].splitlines()) >= min_lines, hex(addr)


def test_lift_4op_rotated_imm_add_pc_and_ands() -> None:
    """Capstone emits 4-operand rotated immediates like `add r0, pc, #156, #30`
    (`ror32(156, 30) == 0x270`) and `ands r1, r0, #24, #6` (`ror32(24, 6) == 0x60000000`)."""
    import struct
    from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs
    from tools.h18_autolift_cfg import lift_function_cfg

    # ARM:
    #   add  r0, pc, #156, #30  ; e28f0f9c  (rot=15*2=30, imm8=0x9c=156 -> ror32(156,30)=0x270)
    #   ands r1, r0, #24, #6    ; e2101318  (rot=3*2=6,   imm8=0x18=24  -> ror32(24,6)=0x60000000)
    #   bx   lr                 ; e12fff1e
    raw = struct.pack("<III", 0xE28F0F9C, 0xE2101318, 0xE12FFF1E)
    image = b"\x00" * 0x1000 + raw
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    res, why = lift_function_cfg(0x101000, len(raw), image, md, {})
    assert res is not None, why
    code = res["c_code"]
    assert "0x270u" in code
    assert "0x60000000u" in code
    assert "_cfg_logic_f(r1, N, Z);" in code


def test_lift_v75_ssub8_uqsub16_pkhbt_adcs() -> None:
    """`v7.5` emits exact-semantics helpers for `ssub8`, `uqsub16`, `pkhbt`, and `adcs`."""
    import struct
    from capstone import CS_ARCH_ARM, CS_MODE_ARM, Cs
    from tools.h18_autolift_cfg import lift_function_cfg

    # Real ARMv6K words from code.bin:
    #   ssub8     r1, r1, sb   ; e6111ff9
    #   uqsub16mi r4, sb, fp   ; 4669447b
    #   pkhbt     r1, r2, r1   ; e6821011
    #   adcs      r8, r8, r0   ; e0b88000
    #   bx        lr           ; e12fff1e
    raw = struct.pack("<IIIII", 0xE6111FF9, 0x4669447B, 0xE6821011, 0xE0B88000, 0xE12FFF1E)
    image = b"\x00" * 0x1000 + raw
    md = Cs(CS_ARCH_ARM, CS_MODE_ARM)
    md.detail = True
    res, why = lift_function_cfg(0x101000, len(raw), image, md, {})
    assert res is not None, why
    code = res["c_code"]
    assert "_cfg_ssub8(" in code
    assert "_cfg_uqsub16(" in code
    assert "0xFFFF0000u" in code
    assert "_aw >> 32" in code
