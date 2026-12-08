# H18 Candidate Report: `AsdFont_func_0010a588` (`0x0010a588`)

## Target & Artifacts
- **Original function**: `AsdFont_func_0010a588(s32 count)` (`0x0010A588..0x0010A620`, 152 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0010a588_candidate.cpp` (`extern "C" void h18_0010a588_candidate(s32 count)`)
- **Compiled ARMv6K size**: 84 bytes `.text` + 5 bytes `.rodata`
- **Differential runner**: `tools/h18_0010a588_experiment.py`
- **Tests**: `tests/test_h18_0010a588_experiment.py`

## Semantics & Contract Notes
- Calls `Crt_SetEncoding(2, "SJIS")` (`0x00100238`, Thumb `blx` in the original).
- Stores `count` into `g_AsdFontManager.count` (`0x00464A70 + 0x04`).
- Calls `AsdMem_AllocAlign(0x100, 0x100, 0, static_cast<u32>(count) * 0x2Cu, 1)` (`0x002C54F0`) and stores the returned pointer into `g_AsdFontManager.entries` (`0x00464A70 + 0x00`).
- Preserves callee-saved registers `r4..r11` and `sp`.

## Validation Results
- `python tools/h18_0010a588_experiment.py --overwrite`: **passed** (`84` B `.text`, `5` B `.rodata`, `8/8` scenarios across `count_zero` (`0`), `count_one` (`1`), `count_six_caller` (`6`), `count_multi` (`16`), and 4 randomized counts with `"SJIS"`/`g_AsdFontManager` parity, ordered callee-trace parity, and `r4..r11`/`sp`/`pc` ABI parity).
- **Negative controls (4/4 detected)**:
  - `wrong_encoding_str` (`"SJIS"` changed to `"UTF8"`)
  - `wrong_encoding_mode` (`Crt_SetEncoding` mode `2` changed to `1`)
  - `wrong_entry_stride` (`0x2Cu` changed to `0x28u`)
  - `wrong_alloc_align` (`AsdMem_AllocAlign` align `0x100u` changed to `0x80u`)
- `python -m pytest -q tests/test_h18_0010a588_experiment.py`: **3 passed in 11.39s**.

## Limitations
- Both extern callees (`Crt_SetEncoding` at `0x00100238` and `AsdMem_AllocAlign` at `0x002C54F0`) are stubbed at their `code.bin` VAs with deterministic return and argument/order tracing.
