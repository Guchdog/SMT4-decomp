from __future__ import annotations

from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
if str(ROOT) not in sys.path:
    sys.path.insert(0, str(ROOT))

from tools.gen_linker_symdefs import emit_symdefs_ld, resolve_symbol, scan_comment_hints


def test_resolve_symbol_priority() -> None:
    csv_map = {"RunWin_Init": 0x002027DC, "func_00112233": 0x00111111}
    hints = {"AsdMem_Alloc": 0x002C4B84, "RunWin_Init": 0x00299999}
    assert resolve_symbol("RunWin_Init", csv_map, hints) == (0x002027DC, "csv")
    assert resolve_symbol("func_00112233", csv_map, hints) == (0x00111111, "csv")
    assert resolve_symbol("battle_func_00317bd8", csv_map, hints) == (0x00317BD8, "hex_suffix")
    assert resolve_symbol("sub_2C0AC8", csv_map, hints) == (0x002C0AC8, "hex_suffix")
    assert resolve_symbol("_Z13func_0023a774Ph", csv_map, hints) == (0x0023A774, "hex_suffix")
    assert resolve_symbol("g_EffectProcessWork_00433260", csv_map, hints) == (0x00433260, "hex_suffix")
    assert resolve_symbol("AsdMem_Alloc", csv_map, hints) == (0x002C4B84, "comment_hint")
    assert resolve_symbol("AsdSave_Read", csv_map, hints) == (0x002F5348, "verified_override")
    assert resolve_symbol("_ZN2nn2os13GetSystemTickEv", csv_map, hints) == (0x0011C99C, "verified_override")
    assert resolve_symbol("smt4::battle::btlUI_DrawNumber(void*)", csv_map, hints) == (None, None)
    assert resolve_symbol("__aeabi_memclr4", csv_map, hints) == (None, None)


def test_scan_comment_hints_and_emit_ld(tmp_path: Path) -> None:
    inc = tmp_path / "include"
    inc.mkdir()
    (inc / "sample.h").write_text(
        'extern "C" void *AsdMem_Alloc(unsigned int size); // 0x002C4B84\n'
        'extern "C" void AsdSound_SetupContainer(\n'
        '    void *container, void *owner,\n'
        '    unsigned int size); // 0x0012105c\n'
        "extern unsigned char g_ComWinSpriteTable[]; // 0x004038F0\n"
        "extern void foo_no_addr();\n",
        encoding="utf-8",
    )
    hints = scan_comment_hints([inc])
    assert hints == {
        "AsdMem_Alloc": 0x002C4B84,
        "AsdSound_SetupContainer": 0x0012105C,
        "g_ComWinSpriteTable": 0x004038F0,
    }

    out_ld = tmp_path / "symdefs.ld"
    emit_symdefs_ld({"AsdMem_Alloc": 0x002C4B84, "battle_func_00317bd8": 0x00317BD8}, out_ld, include_sections=True)
    text = out_ld.read_text(encoding="utf-8")
    assert "SECTIONS" in text
    assert "PROVIDE(AsdMem_Alloc = 0x002c4b84);" in text
    assert "PROVIDE(battle_func_00317bd8 = 0x00317bd8);" in text
