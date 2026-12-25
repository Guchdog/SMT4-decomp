from __future__ import annotations

from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.link_smt4_elf import (
    AEABI_STUBS_CPP,
    CPP_RUNTIME_STUBS_CPP,
    STOCK_TEXT_ALIGNED_BYTES,
    STOCK_TEXT_BYTES,
    compute_size_report,
    parse_llvm_size,
)


def test_parse_llvm_size() -> None:
    sample = (
        "   text\t   data\t    bss\t    dec\t    hex\tfilename\n"
        "4071044\t   4632\t  16636\t4092312\t 3e7198\tbuild/smt4.elf\n"
    )
    assert parse_llvm_size(sample) == {
        "text_bytes": 4071044,
        "data_bytes": 4632,
        "bss_bytes": 16636,
    }


def test_stubs_cover_required_freestanding_helpers() -> None:
    assert "sqrtf" not in AEABI_STUBS_CPP
    assert "vsqrt.f32" in CPP_RUNTIME_STUBS_CPP
    for sym in (
        "__aeabi_memclr4",
        "__aeabi_memclr8",
        "__aeabi_uidiv",
        "__aeabi_idivmod",
        "__aeabi_vec_ctor_nocookie_nodtor",
        "__aeabi_memcpy",
        "__aeabi_uldivmod",
        "__aeabi_uidivmod",
        "__aeabi_idiv",
        "__aeabi_lasr",
        "__aeabi_llsl",
        "__aeabi_uread4",
        "__aeabi_uread8",
        "__aeabi_uwrite4",
    ):
        assert sym in AEABI_STUBS_CPP
    for op in ("operator new(", "operator new[](", "operator delete(", "operator delete[]("):
        assert op in CPP_RUNTIME_STUBS_CPP


def test_compute_size_report() -> None:
    rep = compute_size_report({"opt_flag": "-Oz", "text_bytes": 0x336C20, "data_bytes": 4632, "bss_bytes": 16636, "elf_bytes": 4123688})
    assert rep["opt_flag"] == "-Oz"
    assert rep["text_hex"] == "0x336c20"
    assert rep["delta_vs_stock_text"] == 0x336C20 - STOCK_TEXT_BYTES
    assert rep["delta_vs_stock_aligned"] == 0x336C20 - STOCK_TEXT_ALIGNED_BYTES
    assert rep["fits_stock_text_aligned"] is False
