"""Smoke tests for tools/h18_batch_support.py."""
from __future__ import annotations

from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.h18_batch_support import (
    SHARED_CALLEE_STUBS,
    STUB_0028DF54,
    STUB_00293C98,
    STUB_00296F60,
    STUB_002C4360,
    compile_batch_tu,
    load_pinned_image,
    run_arm_case,
)

OUT_DIR = ROOT / "build/agent-work/h18-batch-support"


def test_shared_stub_constants() -> None:
    assert STUB_00296F60 == 0x00296F60
    assert STUB_00293C98 == 0x00293C98
    assert STUB_0028DF54 == 0x0028DF54
    assert STUB_002C4360 == 0x002C4360
    assert set(SHARED_CALLEE_STUBS.keys()) == {
        STUB_00296F60,
        STUB_00293C98,
        STUB_0028DF54,
        STUB_002C4360,
    }


def test_batch_compile_relocate_and_unicorn_smoke() -> None:
    OUT_DIR.mkdir(parents=True, exist_ok=True)
    src = OUT_DIR / "smoke_batch.cpp"
    obj = OUT_DIR / "smoke_batch.o"
    src.write_text(
        """
#include <cstdint>

extern "C" std::uint32_t stub_get_ctx();

extern "C" std::uint32_t batch_add_scaled(std::uint32_t a, std::uint32_t b) {
    return a + b * 3u;
}

extern "C" std::uint32_t batch_call_stub(std::uint32_t delta) {
    return stub_get_ctx() + delta;
}
""",
        encoding="utf-8",
    )

    batch = compile_batch_tu(
        src,
        obj,
        stub_symbols={"stub_get_ctx": STUB_00293C98},
    )
    assert "batch_add_scaled" in batch.functions
    assert "batch_call_stub" in batch.functions
    assert batch.func_size("batch_add_scaled") > 0
    assert batch.func_size("batch_call_stub") > 0

    image = load_pinned_image()

    res_leaf = run_arm_case(
        image,
        batch.entry_addr("batch_add_scaled"),
        batch=batch,
        args=(10, 7),
    )
    assert res_leaf.abi_ok, res_leaf.abi_mismatches
    assert res_leaf.r0 == 31
    assert res_leaf.trace == []

    def _stub_handler(_uc, addr: int, _name: str, _entry: dict):
        if addr == STUB_00293C98:
            return 0x1000
        return None

    res_call = run_arm_case(
        image,
        batch.entry_addr("batch_call_stub"),
        batch=batch,
        args=(0x25,),
        stubs={STUB_00293C98: SHARED_CALLEE_STUBS[STUB_00293C98]},
        stub_handler=_stub_handler,
    )
    assert res_call.abi_ok, res_call.abi_mismatches
    assert res_call.r0 == 0x1025
    assert len(res_call.trace) == 1
    assert res_call.trace[0]["name"] == SHARED_CALLEE_STUBS[STUB_00293C98]
