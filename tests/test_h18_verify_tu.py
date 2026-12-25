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
