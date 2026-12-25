"""Unit tests for tools/gen_exefs_linker_script.py."""

from __future__ import annotations

import json
from pathlib import Path

import pytest

from tools.gen_exefs_linker_script import (
    BSS_BASE,
    DATA_BASE,
    RODATA_BASE,
    TEXT_BASE,
    TEXT_ORIG_ALIGNED,
    TEXT_ORIG_SIZE,
    compute_exefs_layout,
    main,
    render_linker_script,
)


def test_stock_layout_pinned_bases() -> None:
    layout = compute_exefs_layout()
    assert layout["fits_stock"] is True
    assert layout["expansion_bytes"] == 0
    assert layout["expansion_pages"] == 0
    seg = layout["segments"]
    assert seg["text"]["base"] == TEXT_BASE
    assert seg["text"]["size"] == TEXT_ORIG_SIZE
    assert seg["text"]["aligned"] == TEXT_ORIG_ALIGNED
    assert seg["rodata"]["base"] == RODATA_BASE
    assert seg["data"]["base"] == DATA_BASE
    assert seg["bss"]["base"] == BSS_BASE


def test_oz_text_size_expansion_calculation() -> None:
    # -Oz .text measured at 0x336c20 (3,370,016 B) in #577
    layout = compute_exefs_layout(0x336C20)
    assert layout["fits_stock"] is False
    assert layout["text_aligned"] == 0x337000
    assert layout["expansion_bytes"] == 0x38000
    assert layout["expansion_pages"] == 0x38
    seg = layout["segments"]
    assert seg["text"]["base"] == 0x00100000
    assert seg["rodata"]["base"] == 0x00437000
    assert seg["data"]["base"] == 0x00463000
    assert seg["bss"]["base"] == 0x004AF000


def test_render_linker_script_contains_asserts_and_sections() -> None:
    layout = compute_exefs_layout(0x336C20)
    script = render_linker_script(layout, entry="_start")
    assert "ENTRY(_start)" in script
    assert ".text 0x00100000" in script
    assert ".rodata 0x00437000" in script
    assert ".data 0x00463000" in script
    assert ".bss 0x004af000 (NOLOAD)" in script
    assert 'ASSERT((__text_end - __text_start) <= 0x337000' in script


def test_invalid_text_size_raises() -> None:
    with pytest.raises(ValueError):
        compute_exefs_layout(0)
    with pytest.raises(ValueError):
        compute_exefs_layout(-4)


def test_cli_writes_ld_file_and_prints_json(tmp_path: Path, capsys: pytest.CaptureFixture[str]) -> None:
    out = tmp_path / "smt4_oz.ld"
    rc = main(["--text-size", "0x336c20", "--output", str(out)])
    assert rc == 0
    assert out.is_file()
    data = json.loads(capsys.readouterr().out)
    assert data["expansion_hex"] == "0x38000"
    assert data["fits_stock"] is False
    assert "0x00437000" in out.read_text(encoding="utf-8")
