"""Pytest coverage for the generic per-TU verifier (tools/h18_verify_tu.py)."""
from __future__ import annotations

import json
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
TOOL = ROOT / "tools/h18_verify_tu.py"


def test_help() -> None:
    proc = subprocess.run(
        [sys.executable, str(TOOL), "--help"],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0
    for flag in ("--src", "--addrs", "--seed", "--cases", "--mutants", "--output", "--overwrite"):
        assert flag in proc.stdout


def test_pointer_cases_are_distinct_and_mapped() -> None:
    if str(ROOT) not in sys.path:
        sys.path.insert(0, str(ROOT))
    from tools.h18_verify_tu import WORK_BASE, WORK_SIZE, build_pointer_cases

    cases = build_pointer_cases(4, 18)
    assert len(cases) == 4
    for a0, a1, a2, a3, fb, _s0 in cases:
        for ptr in (a0, a1, a2, a3):
            assert WORK_BASE <= ptr < WORK_BASE + WORK_SIZE
        assert len({a0, a1, a2, a3}) == 4
        assert 0 <= fb <= 0xFF


def test_states_equal_checks_sp_frame_token_and_rejects_real_diff() -> None:
    if str(ROOT) not in sys.path:
        sys.path.insert(0, str(ROOT))
    from tools.h18_verify_tu import states_equal

    a = {"byte_map": [], "calls": [("foo", "<sp_frame>")], "ret": 0, "s0": 0}
    b = {"byte_map": [], "calls": [("foo", "<sp_frame>")], "ret": 0, "s0": 0}
    c = {"byte_map": [], "calls": [("foo", 0x20050000)], "ret": 0, "s0": 0}
    assert states_equal(a, b, "int") is True
    assert states_equal(a, c, "int") is False


def test_verify_battle_hud_reset_batch(tmp_path: Path) -> None:
    out_dir = tmp_path / "hud_reset"
    proc = subprocess.run(
        [
            sys.executable,
            str(TOOL),
            "--src",
            "src/ui/battle_hud_reset_batch.cpp",
            "--cases",
            "4",
            "--mutants",
            "5",
            "--output",
            str(out_dir),
            "--overwrite",
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert proc.returncode == 0, proc.stderr + proc.stdout
    report = json.loads((out_dir / "report.json").read_text(encoding="utf-8"))
    assert report["passed"] is True
    assert report["total_entries"] > 0
    assert report["verified_count"] > 0
    assert report["verified_count"] + report["deferred_count"] == report["total_entries"]
    assert len(report["negative_controls"]) == 5
    assert all(c["detected"] for c in report["negative_controls"])
    assert report["reference_sha256"] == "1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558"


def test_addr_filter_and_overwrite_guard(tmp_path: Path) -> None:
    out_dir = tmp_path / "filtered"
    first = subprocess.run(
        [
            sys.executable,
            str(TOOL),
            "--src",
            "src/engine/leaf_batch20_b.cpp",
            "--addrs",
            "0x002003f8",
            "--cases",
            "3",
            "--mutants",
            "0",
            "--output",
            str(out_dir),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert first.returncode == 0, first.stderr + first.stdout
    report = json.loads((out_dir / "report.json").read_text(encoding="utf-8"))
    assert report["total_entries"] == 1
    second = subprocess.run(
        [
            sys.executable,
            str(TOOL),
            "--src",
            "src/engine/leaf_batch20_b.cpp",
            "--addrs",
            "0x002003f8",
            "--output",
            str(out_dir),
        ],
        capture_output=True,
        text=True,
        check=False,
    )
    assert second.returncode != 0


def test_seed_state_resets_dirty_bss_pages() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM, INJECT_ADDR

    # Minimal ARM snippet at CODE_BASE:
    #   strb r1, [r0]   ; e5c01000
    #   bx lr           ; e12fff1e
    code = struct.pack("<II", 0xE5C01000, 0xE12FFF1E)
    compiled = {
        "text_bytes": b"",
        "rodata_bytes": b"",
        "data_bytes": b"",
        "stub_map": {},
    }
    vm = GenericVerifierVM(code, compiled, [], set())
    bss_addr = 0x0049FB6D
    assert vm.uc.mem_read(bss_addr, 1)[0] == 0
    vm.run_func(CODE_BASE, bss_addr, 1, 0, 0, 0x11, 0)
    assert vm.uc.mem_read(bss_addr, 1)[0] == 1
    assert (bss_addr & ~0xFFF) in vm.dirty_pages
    vm.seed_state(0x11)
    assert vm.uc.mem_read(bss_addr, 1)[0] == 0
    assert not vm.dirty_pages


def test_tls_base_and_svc_hook_logging() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM, TLS_BASE

    # ARM snippet at CODE_BASE:
    #   mrc p15, #0, r1, c13, c0, #3  ; ee1d1f70
    #   str r0, [r1, #0x80]           ; e5810080
    #   svc #0x32                     ; ef000032
    #   bx lr                         ; e12fff1e
    code = struct.pack("<IIII", 0xEE1D1F70, 0xE5810080, 0xEF000032, 0xE12FFF1E)
    compiled = {
        "text_bytes": b"",
        "rodata_bytes": b"",
        "data_bytes": b"",
        "stub_map": {},
    }
    vm = GenericVerifierVM(code, compiled, [], set())
    st = vm.run_func(CODE_BASE, 0x1234, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == 0
    assert st["calls"] == [("svc:0x32", 0x1234)]
    assert struct.unpack("<I", vm.uc.mem_read(TLS_BASE + 0x80, 4))[0] == 0x1234
    assert dict(st["byte_map"]).get(TLS_BASE + 0x80) == 0x34
    vm.seed_state(0x11)
    assert struct.unpack("<I", vm.uc.mem_read(TLS_BASE + 0x80, 4))[0] == 0


def test_icall_fetch_unmapped_hook_pointer_seeded_only() -> None:
    import struct
    import pytest
    import unicorn
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM

    # ARM snippet at CODE_BASE:
    #   push {lr}     ; e52de004
    #   blx r1        ; e12fff31
    #   pop {pc}      ; e49df004
    code = struct.pack("<III", 0xE52DE004, 0xE12FFF31, 0xE49DF004)
    compiled = {
        "text_bytes": b"",
        "rodata_bytes": b"",
        "data_bytes": b"",
        "stub_map": {},
    }
    vm = GenericVerifierVM(code, compiled, [], set())
    unmapped_target = 0x2468ACE0

    # Generic mode (icall_mode=False) MUST still raise UC_ERR_FETCH_UNMAPPED.
    with pytest.raises(unicorn.UcError):
        vm.run_func(CODE_BASE, 0x55AA, unmapped_target, 0, 0, 0x11, 0)

    # pointer_seeded / global_ptr_seeded mode logs ("icall:0x...", r0) and returns r0=0 to lr.
    vm.icall_mode = True
    st = vm.run_func(CODE_BASE, 0x55AA, unmapped_target, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == 0
    assert st["calls"] == [(f"icall:0x{unmapped_target:08x}", 0x55AA)]

    # NULL (<0x1000) and >=0xFFFF0000 fetches MUST still fault even in icall_mode.
    with pytest.raises(unicorn.UcError):
        vm.run_func(CODE_BASE, 0x55AA, 0x00000010, 0, 0, 0x11, 0)
    with pytest.raises(unicorn.UcError):
        vm.run_func(CODE_BASE, 0x55AA, 0xFFFF1000, 0, 0, 0x11, 0)


def test_fault_pages_are_zero_filled_for_linked_lists() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM

    # Exact linked-list length loop pattern (`12_a:0x246a74`):
    #   mov r1, r0; mov r0, #0; cmp r1, #0; beq done
    #   loop: ldr r1, [r1, #0xac]; add r0, r0, #1; cmp r1, #0; bne loop
    #   done: bx lr
    code = struct.pack(
        "<IIIIIIIII",
        0xE1A01000,  # mov r1, r0
        0xE3A00000,  # mov r0, #0
        0xE3510000,  # cmp r1, #0
        0x0A000003,  # beq done
        0xE59110AC,  # ldr r1, [r1, #0xac]
        0xE2800001,  # add r0, r0, #1
        0xE3510000,  # cmp r1, #0
        0x1AFFFFFB,  # bne loop
        0xE12FFF1E,  # bx lr
    )
    compiled = {
        "text_bytes": b"",
        "rodata_bytes": b"",
        "data_bytes": b"",
        "stub_map": {},
    }
    vm = GenericVerifierVM(code, compiled, [], set())
    head_ptr = 0x33445000
    st = vm.run_func(CODE_BASE, head_ptr, 0, 0, 0, 0x5A, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == 1
    assert head_ptr in vm.fault_pages
    assert bytes(vm.uc.mem_read(head_ptr, 0x1000)) == b"\x00" * 0x1000


def test_budget_exceeded_small_span_and_small_stub_ret() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM, build_pointer_cases

    # Case 0 provides a realistic small [begin, end) span (`r1 = r0 + 0x40`).
    cases = build_pointer_cases(4, 18)
    assert cases[0][1] - cases[0][0] == 0x40

    # Infinite loop hits count=10_000 budget cap and reports `budget_exceeded=True`.
    loop_code = struct.pack("<I", 0xEAFFFFFE)  # b .
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(loop_code, empty, [], set())
    st = vm.run_func(CODE_BASE, 0, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is False
    assert st["budget_exceeded"] is True

    # `small_stub_ret = 3` makes intercepted stub calls return 3 instead of WORK_BASE + 0x70000.
    stub_addr = 0x00440000
    stub_code = struct.pack("<I", 0xE12FFF1E)  # bx lr
    compiled = {
        "text_bytes": stub_code,
        "rodata_bytes": b"",
        "data_bytes": b"",
        "stub_map": {stub_addr: "Tbb_GetRowCount"},
    }
    # At CODE_BASE: ldr ip, [pc, #0]; bx ip; .word stub_addr
    code = struct.pack("<III", 0xE59FC000, 0xE12FFF1C, stub_addr)
    vm2 = GenericVerifierVM(code, compiled, [], set())
    vm2.uc.mem_write(stub_addr, stub_code)
    vm2.small_stub_ret = 3
    st2 = vm2.run_func(CODE_BASE, 0x123, 0, 0, 0, 0x11, 0)
    assert st2["abi_ok"] is True
    assert st2["budget_exceeded"] is False
    assert st2["ret"] == 3
    assert st2["calls"] == [("Tbb_GetRowCount", 0x123)]


def test_global_ptr_mode_seeds_large_struct_offsets() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM, VTABLE_BASE, WORK_BASE

    # Read *(u32*)(*(u32*)(r0 + 0x15dc) + 0x00) and return it; matches 19_c:0x00139fd8 pattern.
    #   add r1, r0, #0x1400  ; e2801b05
    #   ldr r1, [r1, #0x1dc] ; e59111dc
    #   ldr r0, [r1]         ; e5910000
    #   bx lr                ; e12fff1e
    code = struct.pack("<IIII", 0xE2801B05, 0xE59111DC, 0xE5910000, 0xE12FFF1E)
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())

    # Default mode leaves +0x15dc as pseudorandom scalar bytes (NOT a scratch pointer).
    vm.seed_state(0x11)
    raw_word = struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x50000 + 0x15DC, 4))[0]
    assert not (WORK_BASE + 0x70000 <= raw_word < WORK_BASE + 0x71000)

    # global_ptr_mode seeds +0x15dc with a valid scratch struct whose +0x00 is VTABLE_BASE,
    # while keeping VTABLE_BASE intact at each 0x1000 page's +0x00.
    vm.global_ptr_mode = True
    st = vm.run_func(CODE_BASE, WORK_BASE + 0x50000, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == VTABLE_BASE
    assert struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x50000, 4))[0] == VTABLE_BASE


def test_budget30k_fallback_completes_long_loop() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM

    # Loop r0 times (2 insns/iter): r0 = 7000 -> ~14,002 insns (exceeds 10k, fits in 30k).
    #   subs r0, r0, #1 ; e2500001
    #   bne  .-4        ; 1afffffd
    #   bx   lr         ; e12fff1e
    code = struct.pack("<III", 0xE2500001, 0x1AFFFFFD, 0xE12FFF1E)
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())
    assert vm.max_insns == 10_000
    assert vm.emu_timeout_us == 200_000

    st_10k = vm.run_func(CODE_BASE, 7000, 0, 0, 0, 0x11, 0)
    assert st_10k["abi_ok"] is False
    assert st_10k["budget_exceeded"] is True

    vm.max_insns = 30_000
    vm.emu_timeout_us = 400_000
    st_30k = vm.run_func(CODE_BASE, 7000, 0, 0, 0, 0x11, 0)
    assert st_30k["abi_ok"] is True
    assert st_30k["budget_exceeded"] is False
    assert st_30k["ret"] == 0


def test_stub_ret0_terminates_while_getnext_loop() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM

    # while (GetNext() != 0) {} -> with default WORK_BASE+0x70000 or small_stub_ret=3 loops forever;
    # with small_stub_ret=0 terminates immediately!
    stub_addr = 0x00440000
    stub_code = struct.pack("<I", 0xE12FFF1E)  # bx lr
    compiled = {
        "text_bytes": stub_code,
        "rodata_bytes": b"",
        "data_bytes": b"",
        "stub_map": {stub_addr: "GetNext"},
    }
    code = struct.pack(
        "<IIIIIIII",
        0xE92D4010,  # push {r4, lr}
        0xE59F4010,  # ldr r4, [pc, #0x10] -> stub_addr
        0xE12FFF34,  # loop: blx r4
        0xE3500000,  # cmp r0, #0
        0x1AFFFFFC,  # bne loop
        0xE8BD8010,  # pop {r4, pc}
        0xE12FFF1E,  # padding
        stub_addr,
    )
    vm = GenericVerifierVM(code, compiled, [], set())
    vm.uc.mem_write(stub_addr, stub_code)

    vm.small_stub_ret = 3
    st_3 = vm.run_func(CODE_BASE, 0, 0, 0, 0, 0x11, 0)
    assert st_3["budget_exceeded"] is True

    vm.small_stub_ret = 0
    st_0 = vm.run_func(CODE_BASE, 0, 0, 0, 0, 0x11, 0)
    assert st_0["abi_ok"] is True
    assert st_0["budget_exceeded"] is False
    assert st_0["ret"] == 0
    assert st_0["calls"] == [("GetNext", 0)]


def test_icall_generic_callback_param_logging() -> None:
    import struct
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM

    # Matches 15_c:0x15f714 callback-param call (`blx r2`) under generic fixture with `icall_mode=True`.
    code = struct.pack("<III", 0xE52DE004, 0xE12FFF32, 0xE49DF004)  # push {lr}; blx r2; pop {pc}
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())
    cb = 0x12345678
    vm.icall_mode = True
    st = vm.run_func(CODE_BASE, 0x42, 0, cb, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == 0
    assert st["calls"] == [(f"icall:0x{cb:08x}", 0x42)]


def test_key_seeded_extract_and_hit_path() -> None:
    import struct
    import pytest
    import unicorn
    from tools.h18_verify_tu import CODE_BASE, GenericVerifierVM, WORK_BASE, extract_key_seeds

    # Matches 13_a:0x00132aa0 immediate lookup macro:
    #   ldrh r1, [r0, #0x14] ; e1d011b4
    #   cmp r1, #0x2000      ; e3510a02
    #   addeq r0, r0, #0x14  ; 02800014
    #   movne r0, #0         ; 13a00000
    #   ldr r0, [r0, #8]     ; e5900008
    #   bx lr                ; e12fff1e
    imm_code = struct.pack(
        "<IIIIII", 0xE1D011B4, 0xE3510A02, 0x02800014, 0x13A00000, 0xE5900008, 0xE12FFF1E
    )
    seeds_imm = extract_key_seeds(imm_code, CODE_BASE, len(imm_code))
    assert seeds_imm == [(0x14, 0x2000)]

    # Matches 26_b:0x002a7dd8 literal-pool lookup macro:
    #   ldr r1, [pc, #0x14]  ; e59f1014  -> 0x00006801 at +0x1C
    #   ldrh r2, [r0, #0x14] ; e1d021b4
    #   cmp r2, r1           ; e1520001
    #   addeq r0, r0, #0x14  ; 02800014
    #   movne r0, #0         ; 13a00000
    #   ldr r0, [r0, #4]     ; e5900004
    #   bx lr                ; e12fff1e
    #   .word 0x00006801
    pool_code = struct.pack(
        "<IIIIIIII",
        0xE59F1014,
        0xE1D021B4,
        0xE1520001,
        0x02800014,
        0x13A00000,
        0xE5900004,
        0xE12FFF1E,
        0x00006801,
    )
    assert extract_key_seeds(pool_code, CODE_BASE, len(pool_code)) == [(0x14, 0x6801)]

    # Without key_seeds, the immediate macro misses 0x2000 and derefs NULL+8.
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(imm_code, empty, [], set())
    vm.global_ptr_mode = True
    with pytest.raises(unicorn.UcError):
        vm.run_func(CODE_BASE, WORK_BASE + 0x50000, 0, 0, 0, 0x11, 0)

    # With key_seeds, it takes the real hit path cleanly identically for orig & cand.
    vm.key_seeds = seeds_imm
    st = vm.run_func(CODE_BASE, WORK_BASE + 0x50000, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] >= WORK_BASE


def test_mutant_hits_vmov_s0_early_exit_return(tmp_path, monkeypatch) -> None:
    """Functions with an unreachable first `return r0;` and a `{ vmov s0; return r0; }`
    taken exit must still emit a detected executable negative control."""
    import struct
    import tools.h18_verify_tu as vtu
    from tools.h18_verify_tu import CODE_BASE, verify_tu

    # ARM: cmp r0, #0; bne taken; bx lr; taken: add r0, r0, #1; bx lr
    code = struct.pack("<IIIII", 0xE3500000, 0x1A000000, 0xE12FFF1E, 0xE2800001, 0xE12FFF1E)
    src = tmp_path / "tu_vmov_mut.cpp"
    src.write_text(
        """
using u32 = unsigned int;
// DECOMP_FUNC(0x00100000, 20)
extern "C" u32 __h18_lift_00100000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("__start");
extern "C" u32 __h18_lift_00100000(u32 a0, u32 a1, u32 a2, u32 a3) {
    u32 r0 = a0;
    u32 s[32] = {};
    if (r0 == 0u) { return r0; }
    r0 = r0 + 1u;
    { __asm__ volatile("vmov s0, %0" : : "r"(s[0])); return r0; }
}
""",
        encoding="utf-8",
    )
    monkeypatch.setattr(vtu, "load_pinned_image", lambda _p: code + b"\x00" * 0x1000)
    out = tmp_path / "out"
    res = verify_tu(src, out, addr_filter={CODE_BASE}, num_cases=4, num_mutants=1, overwrite=True)
    assert res["passed"] is True
    assert res["verified_count"] == 1
    assert any(c["detected"] for c in res["negative_controls"])


def test_global_ptr_mode_zeroes_level2_scratch_structs() -> None:
    """In `global_ptr_mode`, level-2 scratch structs (`WORK_BASE + 0x70000..0x78000`)
    are zero-filled before writing `VTABLE_BASE` at `+0x00`, so offset-based table reads
    resolve `base + 0` (`count = 0`) while `generic`/`pointer_seeded` remain untouched."""
    import struct
    from tools.h18_verify_tu import CODE_BASE, VTABLE_BASE, WORK_BASE, GenericVerifierVM

    # ARM:
    #   ldr r1, [r0, #0x38]  ; e5901038  (offset field: 0 in global_ptr_mode, pseudorandom otherwise)
    #   add r2, r0, r1       ; e0802001  (base + offset)
    #   ldr r0, [r2]         ; e5920000  (reads VTABLE_BASE at base + 0)
    #   bx lr                ; e12fff1e
    code = struct.pack("<IIII", 0xE5901038, 0xE0802001, 0xE5920000, 0xE12FFF1E)
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())

    # Without global_ptr_mode (generic/pointer_seeded), WORK_BASE + 0x70000 + 0x38 and
    # +0x138 retain non-zero pseudorandom fill, so `base + offset` misses `VTABLE_BASE`.
    vm.global_ptr_mode = False
    st_off = vm.run_func(CODE_BASE, WORK_BASE + 0x70000, 0, 0, 0, 0x11, 0)
    assert st_off["abi_ok"] is True
    assert struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x70000 + 0x38, 4))[0] != 0
    assert struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x70100 + 0x138, 4))[0] != 0
    assert st_off["ret"] != VTABLE_BASE

    # With global_ptr_mode, level-2 scratch structs are zero-filled before writing VTABLE_BASE
    # at +0x00: offset field at +0x38 reads 0, base + 0 reads VTABLE_BASE, and +0x138 is also 0.
    vm.global_ptr_mode = True
    st = vm.run_func(CODE_BASE, WORK_BASE + 0x70000, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == VTABLE_BASE
    assert struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x70000 + 0x38, 4))[0] == 0
    assert struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x70100 + 0x138, 4))[0] == 0


def test_global_ptr_seeds_incoming_stack_args_and_global_ptr3() -> None:
    """`global_ptr_mode` seeds incoming stack args `a4..a11` (`[SP_INIT + 0..28]`) with
    writable `WORK_BASE` scratch pointers, and `global_ptr3_mode` fills level-2 scratch
    structs with rotating valid level-3 pointers (`WORK_BASE + 0x78000..0x78800`)."""
    import struct
    from tools.h18_verify_tu import CODE_BASE, SP_INIT, VTABLE_BASE, WORK_BASE, GenericVerifierVM

    # ARM:
    #   ldr r1, [r0, #0x1e98 & ...] -> use r1=[r0, #0x138], ldr r0, [r1] (3-level deref)
    #   ldr r2, [sp, #0]            -> incoming stack arg a4
    #   str r0, [r2, #0]            -> write to seeded out-pointer
    #   bx lr
    code = struct.pack("<IIII", 0xE5901138, 0xE5910000, 0xE59D2000, 0xE5820000) + struct.pack("<I", 0xE12FFF1E)
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())

    vm.global_ptr_mode = True
    vm.global_ptr3_mode = True
    st = vm.run_func(CODE_BASE, WORK_BASE + 0x70000, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == VTABLE_BASE
    for i in range(8):
        p = struct.unpack("<I", vm.uc.mem_read(SP_INIT + i * 4, 4))[0]
        assert p == WORK_BASE + 0x60000 + i * 0x1000
    lvl3_ptr = struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x70000 + 0x138, 4))[0]
    assert WORK_BASE + 0x78000 <= lvl3_ptr < WORK_BASE + 0x78800
    assert struct.unpack("<I", vm.uc.mem_read(lvl3_ptr, 4))[0] == VTABLE_BASE


def test_self_list_and_negative_offset_vtable_seed() -> None:
    """`self_list_mode` seeds sentinel self-loop pointers (`[base+0/+4]=base`,
    `[base+8/+12]=base+8`), and `icall_mode`/`global_ptr_mode` seed negative-offset
    MI vcall adjuster slots (`WORK_BASE + 0x4FC00..0x50000`) with `VTABLE_BASE`."""
    import struct
    from tools.h18_verify_tu import CODE_BASE, VTABLE_BASE, WORK_BASE, GenericVerifierVM

    # ARM:
    #   ldr r1, [r0, #4]   ; reads self (base)
    #   ldr r2, [r0, #8]   ; reads self (base + 8)
    #   ldr r3, [r0, #-0x44] ; reads VTABLE_BASE from WORK_BASE + 0x4FFBC
    #   add r0, r1, r2
    #   eor r0, r0, r3
    #   bx lr
    code = struct.pack(
        "<IIIIII",
        0xE5901004,
        0xE5902008,
        0xE5103044,
        0xE0810002,
        0xE0200003,
        0xE12FFF1E,
    )
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())
    vm.icall_mode = True
    vm.self_list_mode = True
    base = WORK_BASE + 0x50000
    st = vm.run_func(CODE_BASE, base, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == (((base + (base + 8)) & 0xFFFFFFFF) ^ VTABLE_BASE)
    assert struct.unpack("<I", vm.uc.mem_read(base - 0x44, 4))[0] == VTABLE_BASE


def test_zero_struct_mode_zeroes_counts_and_preserves_vtables() -> None:
    """In `zero_struct_mode` (`v7.1`), `WORK_BASE + 0x50000..0x78000` are zero-filled
    so count/index fields (`[r0, #0x34]`, `[r0, #0x04]`) read `0`, while `VTABLE_BASE`
    stays seeded at `+0x00` and negative offsets (`[r0, #-0x44]`) and incoming stack args
    `[SP_INIT + 0..28]` remain valid writable pointers."""
    import struct
    from tools.h18_verify_tu import CODE_BASE, SP_INIT, VTABLE_BASE, WORK_BASE, GenericVerifierVM

    # ARM:
    #   ldr r1, [r0, #0x34]   ; e5901034  (count/index field -> 0 in zero_struct_mode)
    #   ldr r2, [r0, #0x00]   ; e5902000  (vtable ptr -> VTABLE_BASE)
    #   ldr r3, [r0, #-0x44]  ; e5103044  (negative-offset MI vcall ptr -> VTABLE_BASE)
    #   eor r0, r1, r2        ; e0210002
    #   eor r0, r0, r3        ; e0200003
    #   bx lr                 ; e12fff1e
    code = struct.pack("<IIIIII", 0xE5901034, 0xE5902000, 0xE5103044, 0xE0210002, 0xE0200003, 0xE12FFF1E)
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())
    base = WORK_BASE + 0x50000

    # Without zero_struct_mode, [base + 0x34] retains non-zero pseudorandom fill.
    vm.zero_struct_mode = False
    st_off = vm.run_func(CODE_BASE, base, 0, 0, 0, 0x11, 0)
    assert st_off["abi_ok"] is True
    assert struct.unpack("<I", vm.uc.mem_read(base + 0x34, 4))[0] != 0

    # With zero_struct_mode, [base + 0x34] is 0, [base + 0] and [base - 0x44] are VTABLE_BASE,
    # and incoming stack args [SP_INIT + 0..28] are writable WORK_BASE scratch pointers.
    vm.zero_struct_mode = True
    st = vm.run_func(CODE_BASE, base, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == 0
    assert struct.unpack("<I", vm.uc.mem_read(base + 0x34, 4))[0] == 0
    assert struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x70100 + 0x38, 4))[0] == 0
    assert struct.unpack("<I", vm.uc.mem_read(base, 4))[0] == VTABLE_BASE
    assert struct.unpack("<I", vm.uc.mem_read(base - 0x44, 4))[0] == VTABLE_BASE
    assert struct.unpack("<I", vm.uc.mem_read(SP_INIT, 4))[0] == WORK_BASE + 0x60000


def test_empty_range_mode_seeds_plus4_self_loops() -> None:
    """In `empty_range_mode` (`v7.2`), `[base + off] == base + off` for `off = 0,4,8,12`
    so intrusive tree/list walks like `cmp [r0, #4], r0 + 4` terminate identically."""
    import struct
    from tools.h18_verify_tu import CODE_BASE, WORK_BASE, GenericVerifierVM

    # ARM:
    #   add r1, r0, #4       ; e2801004
    #   ldr r2, [r0, #4]     ; e5902004
    #   sub r0, r2, r1       ; e0420001  (0 when [r0,#4] == r0+4)
    #   bx lr                ; e12fff1e
    code = struct.pack("<IIII", 0xE2801004, 0xE5902004, 0xE0420001, 0xE12FFF1E)
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code, empty, [], set())
    base = WORK_BASE + 0x50000

    vm.empty_range_mode = False
    st_off = vm.run_func(CODE_BASE, base, 0, 0, 0, 0x11, 0)
    assert st_off["abi_ok"] is True
    assert st_off["ret"] != 0

    vm.empty_range_mode = True
    st = vm.run_func(CODE_BASE, base, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == 0
    assert struct.unpack("<I", vm.uc.mem_read(base + 4, 4))[0] == base + 4
    assert struct.unpack("<I", vm.uc.mem_read(WORK_BASE + 0x70100 + 4, 4))[0] == WORK_BASE + 0x70104


def test_v76_global_ptr_plus_zero_struct_coexist() -> None:
    """In `v7.6`, `global_ptr_mode=True` + `zero_struct_mode=True` keeps `.bss` global
    pointers seeded while zeroing scratch struct fields (`WORK_BASE + 0x50000..0x78000`)."""
    import struct
    from tools.h18_verify_tu import CODE_BASE, WORK_BASE, GenericVerifierVM

    # ARM:
    #   ldr r0, [r0, #0x34]  ; e5900034  (reads 0 from zeroed scratch struct)
    #   bx  lr               ; e12fff1e
    code = struct.pack("<II", 0xE5900034, 0xE12FFF1E)
    ga = CODE_BASE + 0x200
    empty = {"text_bytes": b"", "rodata_bytes": b"", "data_bytes": b"", "stub_map": {}}
    vm = GenericVerifierVM(code + b"\x00" * 0x400, empty, [ga], set())
    vm.global_ptr_mode = True
    vm.zero_struct_mode = True
    vm.small_stub_ret = WORK_BASE + 0x60000
    vm.icall_mode = True
    st = vm.run_func(CODE_BASE, WORK_BASE + 0x50000, 0, 0, 0, 0x11, 0)
    assert st["abi_ok"] is True
    assert st["ret"] == 0
    # `.bss` global stays seeded to a valid WORK_BASE pointer.
    assert struct.unpack("<I", vm.uc.mem_read(ga, 4))[0] >= WORK_BASE


def test_extra_global_addrs_seeds_callee_bss(tmp_path, monkeypatch) -> None:
    """`extra_global_addrs` (`--seed-globals`) seeds external-callee `.bss` singletons
    to writable `WORK_BASE` structs identically for orig, cand, and mutants."""
    import struct
    import tools.h18_verify_tu as vtu
    from tools.h18_verify_tu import CODE_BASE, verify_tu

    # ARM:
    #   ldr r1, [pc, #0x08]  ; e59f1008 -> 0x100200
    #   ldr r0, [r1]         ; e5910000
    #   ldr r0, [r0, #0x04]  ; e5900004
    #   bx  lr               ; e12fff1e
    #   .word 0x00100200
    code = struct.pack("<IIIII", 0xE59F1008, 0xE5910000, 0xE5900004, 0xE12FFF1E, CODE_BASE + 0x200)
    src = tmp_path / "tu_seed_g.cpp"
    src.write_text(
        """
using u32 = unsigned int;
// DECOMP_FUNC(0x00100000, 20)
extern "C" u32 __h18_lift_00100000(u32 a0, u32 a1, u32 a2, u32 a3) __asm__("__start");
extern "C" u32 __h18_lift_00100000(u32 a0, u32 a1, u32 a2, u32 a3) {
    (void)a0; (void)a1; (void)a2; (void)a3;
    u32 p = *reinterpret_cast<volatile const u32*>(0x00100200u);
    return *reinterpret_cast<volatile const u32*>(p + 4u);
}
""",
        encoding="utf-8",
    )
    monkeypatch.setattr(vtu, "load_pinned_image", lambda _p: code + b"\x00" * 0x1000)
    out = tmp_path / "out"
    res = verify_tu(
        src,
        out,
        addr_filter={CODE_BASE},
        extra_global_addrs=[CODE_BASE + 0x200],
        num_cases=4,
        num_mutants=1,
        overwrite=True,
    )
    assert res["passed"] is True
    assert res["verified_count"] == 1
    assert any(c["detected"] for c in res["negative_controls"])


def test_parse_comment_externs_ignores_body_call_sites() -> None:
    from tools import h18_verify_tu as vtu

    src = """
extern "C" void RealDecl(int a); // 0x002C3290
u8* PtrDecl(void); // 0x0028D974
void Sample(char* buf) {
    engine_func_002c3290(buf); // 0x003243E0
    camp::ButtonHelp_Init(); // 0x00291D44
    return RealDecl(0); // 0x00111111
}
"""
    got = vtu.parse_comment_externs(src)
    assert got == {"RealDecl": 0x002C3290, "PtrDecl": 0x0028D974}




