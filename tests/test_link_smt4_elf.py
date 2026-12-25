from __future__ import annotations

from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.link_smt4_elf import AEABI_STUBS_CPP, CPP_RUNTIME_STUBS_CPP, parse_llvm_size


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
    for sym in ("__aeabi_memclr4", "__aeabi_memclr8", "__aeabi_uidiv", "__aeabi_idivmod", "__aeabi_vec_ctor_nocookie_nodtor"):
        assert sym in AEABI_STUBS_CPP
    for op in ("operator new(", "operator new[](", "operator delete(", "operator delete[]("):
        assert op in CPP_RUNTIME_STUBS_CPP
