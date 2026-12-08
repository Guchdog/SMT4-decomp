# H18 `AsdText_func_00286c5c` (`0x00286c5c`) Candidate Report

## Summary

- **Target**: `AsdText_func_00286c5c` (`0x00286c5c..0x00287298`, 1596 B in `extracted/exefs/code.bin`)
- **Candidate**: [`experiments/semantic_equivalence/h18_00286c5c_candidate.cpp`](../../experiments/semantic_equivalence/h18_00286c5c_candidate.cpp) (`extern "C" void h18_00286c5c_candidate(void* text, s32 a, s32 b, s32 c, s32 d, const char* s)`)
- **Compiled Size (ARMv6K)**: `1912` bytes (`0` bytes `.rodata`, `19` relocations)
- **Differential Runner**: [`tools/h18_00286c5c_experiment.py`](../../tools/h18_00286c5c_experiment.py)
- **Pytest Suite**: [`tests/test_h18_00286c5c_experiment.py`](../../tests/test_h18_00286c5c_experiment.py)

## Implementation Notes

The candidate reuses the `smt4::engine` layout types in `include/engine/asd_text.h` (`AsdText`, `AsdTextGlyph`, `AsdFontEntry`, `AsdFontInfo`, `AsdTextCodes`, `g_AsdTextCodes`), declares the 5 global decode/control buffers (`g_AsdTextDecodeBuffer`, `g_AsdTextCodeBuffer`, `g_AsdTextCodeTable`, `g_AsdTextCodeChars`, `g_AsdTextCodeCounts`), and declares the 9 extern callees (`AsdFont_GetEntry`, `AsdMem_Free`, `AsdText_Utf8ToCodes`, `AsdText_SerializeCodes`, `AsdMem_Alloc`, `AsdText_IsControlCode`, `AsdFont_GetGlyph`, `AsdText_UpdateLayout`, `AsdText_ClearGlobalState`) plus the `AsdFontInfoVtable` virtual slots `+0x40` (`store`) and `+0x44` (`has_glyph`).

All control-flow paths from `0x00286c5c..0x00287298` are preserved:
- `AsdText` field initialization, `font`/`font2`/`font3` resolution (`-1 -> nullptr`), and prior `glyphs` teardown.
- Empty-string fast path (`s[0] == 0`), two-pass UTF-8 -> intermediate -> `rev16` code conversion, and `count * 0x20` `AsdTextGlyph` allocation.
- `0xFFFF` terminator break, `in_escape` (`0xF812` / `0x0000`) and `state` (`0xF816`/`0xF817`/`0xF818`) font routing, `0x0000 -> 0x8260` primary substitution, `has_glyph` fallback to `g_AsdTextCodes.default_code`, and `g_AsdTextCodes.special_code -> 0x8140` primary remap.
- Control-code handling (`0xF802` line count, `0xF804`/`0xF819`/`0xF81A` 1-code copy, `0xF813` 4-code copy, `0xF814` 2-code copy, and the 8-entry `g_AsdTextCodeTable`/`g_AsdTextCodeChars`/`g_AsdTextCodeCounts` expansion).
- `mode == -1` layout-polling loop (`AsdText_UpdateLayout`) and `AsdText_ClearGlobalState` tail call.

## Offline Unicorn Differential Validation

Running `python tools/h18_00286c5c_experiment.py --overwrite` against pinned `extracted/exefs/code.bin` (`3,633,152` bytes, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`) produced `passed: true` across:

- **17 direct differential cases**:
  - `empty_string_no_free`, `empty_string_free_and_layout_loop` (`b == -1` with 3 layout polls and prior `glyphs` free)
  - `primary_basic_glyphs`, `zero_code_primary_subst`, `missing_glyph_and_special_code`, `terminator_ffff_stops_loop`
  - `escape_secondary_and_reset`, `escape_secondary_null_font2`
  - `state_tertiary_and_reset`, `state_tertiary_null_font3`
  - `control_newline_and_copy1`, `control_copy4_and_copy2`, `control_table_lookup`, `zero_count_after_nonempty`
  - 3 seeded random cases (`random_0`..`random_2`)
- **Parity checks per case**: extern + virtual call sequence and argument parity, `AsdText` memory parity (`0xB4` bytes), bump-allocated `AsdTextGlyph` array parity, decode/code buffer parity, and ARMv6K callee-saved ABI preservation (`r4..r11`, `sp`, `lr`).
- **3 compiled mutant negative controls** (all detected):
  - `mutant_skip_special_code`
  - `mutant_wrong_newline_count`
  - `mutant_skip_layout_wait`

## Pytest Verification

Executed in `C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp`:

- `python -m pytest -p no:faulthandler -v tests/test_h18_00286c5c_experiment.py`: `3 passed`
