# H18 `AsdFont_func_002c4710` (`0x002c4710`) Candidate Report

## Summary

- **Target**: `AsdFont_func_002c4710` (`0x002c4710..0x002c4afc`, 1004 B in `extracted/exefs/code.bin`)
- **Candidate**: [`experiments/semantic_equivalence/h18_002c4710_candidate.cpp`](../../experiments/semantic_equivalence/h18_002c4710_candidate.cpp) (`extern "C" int h18_002c4710_candidate(u32 index, const void* data)`)
- **Compiled Size (ARMv6K)**: `704` bytes (`72` bytes `.rodata`, `14` relocations)
- **Differential Runner**: [`tools/h18_002c4710_experiment.py`](../../tools/h18_002c4710_experiment.py)
- **Pytest Suite**: [`tests/test_h18_002c4710_experiment.py`](../../tests/test_h18_002c4710_experiment.py)

## Implementation Notes

The candidate reuses the `smt4::engine` layout types in `include/engine/asd_text.h` (`AsdFontManager`, `AsdFontEntry`, `AsdFontHeader`, `AsdFontInfo`, `AsdFontTexture`, `g_AsdFontManager`) and declares the 8 extern callees (`AsdRef_Dec`, `AsdMem_Free`, `AsdMemory_func_002c23f8`, `AsdFont_CreateInfo`, `AsdFont_Parse`, `AsdMem_AllocAlign`, `AsdTexture_Create`, `AsdTexture_Finalize`) plus the virtual destructor call `vtable[1](entry->info)`.

Notable ABI detail verified against the `0x002c47dc..0x002c47ec` disassembly: `AsdFont_CreateInfo` (`0x00121d58`) is a constructor that receives the `0x18`-byte allocation pointer in `r0`, so the candidate declares and calls `AsdFont_CreateInfo(info)`.

## Offline Unicorn Differential Validation

Running `python tools/h18_002c4710_experiment.py --overwrite` against pinned `extracted/exefs/code.bin` (`3,633,152` bytes, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`) produced `passed: true` across:

- **23 direct differential cases**:
  - Bounds/null guards: `entries_null`, `index_equal_count`, `index_gt_count`
  - Early parse/OOM paths: `parse_zero_fresh`, `info_alloc_null_parse_zero`
  - Prior-entry teardown + reload: `reload_with_cleanup` (verifying `texture->data = nullptr`, `AsdRef_Dec`, `AsdMem_Free`, `vtable[1]`, and `entry->chunk = nullptr`)
  - Multi-chunk `"FINF"` scan & multi-glyph loop: `multi_chunk_3_glyphs`
  - All 13 `header->format` switch cases (`format_0`..`format_12`, including early-return formats `6`, `7`, `10`, `12`)
  - 3 seeded random cases (`rand_0`..`rand_2`)
- **Parity checks per case**: `r0` return parity, extern + virtual call sequence & argument parity, memory parity (`g_AsdFontManager`, `entries`, bump-allocated `textures`/`AsdFontTexture` structs, cleared pre-existing `texture->data`), and ARMv6K callee-saved ABI preservation (`r4..r11`, `sp`, `lr`).
- **3 compiled mutant negative controls** (all detected):
  - `mutant_bad_bounds_lt` (`count < index` instead of `<= index`)
  - `mutant_bad_encoding_always_1` (`encoding = 1` unconditionally)
  - `mutant_bad_format9_field1c` (`field_1c = 0x1401` instead of `0x6760` for `format == 9`)

## Pytest Verification

Executed in `C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp`:

- `python -m pytest -q tests/test_h18_002c4710_experiment.py`: `3 passed in 14.30s`
- `python -m pytest -p no:faulthandler -q tests/test_h18_002c4710_experiment.py`: `3 passed in 16.66s`
