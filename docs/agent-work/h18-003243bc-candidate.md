# `effPolygonFlash_func_003243bc` (`0x003243bc`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x003243bc..0x00324420` (`100` bytes, including literal `"%s\0"` at `0x0032441c`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_effect2.cpp` (`effPolygonFlash_func_003243bc_Draft`)
- **Existing candidate check**: No prior `experiments/semantic_equivalence/h18_*.cpp` or `tools/h18_*.py` covered `0x003243bc..0x00324420`.

## ABI & Signature
```cpp
extern "C" s32 h18_003243bc_candidate(EffPolygonFlash* object, char* buffer); // (r0, r1) -> r0
```
- ARMv6K AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- ARM->Thumb interworking verified via `cpsr & 0x20` when calling `Ui_Sprintf` (`0x002BE7FDu`, Thumb `0x002BE7FC`).
- Layout `static_assert`s enforce:
  - `EffPolygonFlashNames`: `+0x00 field_00` (`s32`), `+0x0C name`.
  - `EffPolygonFlash`: `+0x30 names`.

## Semantics
1. Calls `Ui_Sprintf(buffer, "%s", object->names->name)` (`0x002BE7FC`, Thumb).
2. Calls `length = Engine_Strlen(buffer)` (`0x002C3290`).
3. Scans `i` in `0..length-1`; on the first `'.'`, writes `buffer[i] = '\0'` and breaks (leaving subsequent bytes untouched).
4. Returns `object->names->field_00`.

## Validation Results
- **Candidate compiled size**: `116` bytes (`.rodata`: `3` bytes for `"%s\0"`; original `100` B)
- **Candidate SHA-256**: `2047d3375889851e25552569da18c982582351a9565fe780d7197b4bd91a27a8`
- **Differential runner**: `python tools/h18_003243bc_experiment.py --output build/agent-work/h18-003243bc/self --overwrite` -> `passed: true` (`10/10` cases: 6 targeted + 4 randomized; all `abi_ok`, `parity_ok`, `thumb_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_003243bc_experiment.py` -> `3 passed in 4.10s`.

## Negative Controls (`4/4` detected)
1. `wrong_delimiter_char` (`'.'` -> `'_'`)
2. `no_break_clears_all_dots` (removed `break;` after writing `'\0'`)
3. `skip_leading_dot` (`i = 0u` -> `i = 1u`)
4. `wrong_return_value` (`return object->names->field_00;` -> `return static_cast<s32>(length);`)

## Limitations
- Both extern callees (`0x002BE7FC` [Thumb] and `0x002C3290`) are stubbed in Unicorn at their `code.bin` VAs with deterministic string behavior and full argument tracing.
- Null `object`/`names`/`buffer` pointers are not tested because the original dereferences them unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
