# `AsdModel_func_0014ec68` (`0x0014ec68`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0014ec68..0x0014ece0` (`120` bytes; ends with `pop {r4-r8, lr}; mov r0, r0` and falls through directly into `AsdModel_ReloadEffectParts` at `0x0014ece0`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_model.cpp` (`AsdModel_func_0014ec68`, `#if 0` draft at line 638)
- **Existing candidate check**: No prior `h18_*` candidate covered `0x0014ec68..0x0014ece0`.

## ABI & Signature
```cpp
extern "C" void h18_0014ec68_candidate(AsdModelWork* model, s32 filter);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `EffectPartSlot`: `+0x00 flags`, `+0x04 key`, `+0x08 part`, size `0x0C`.
  - `AsdModelSource`: `+0x0C atbc`.
  - `AsdModelWork`: `+0x04 source`, `+0xA0 effect_part_count`, `+0xA4 effect_parts`.

## Semantics
1. For `i = 0; i < model->effect_part_count; ++i` (re-reading `effect_part_count` and `effect_parts` each iteration):
   - Calls `AsdMem_FreeSmall(model->effect_parts[i].part)` (`0x002C2430`).
   - Clears `model->effect_parts[i].part = nullptr`.
2. If `model->effect_parts != nullptr`:
   - Calls `AsdMem_Free(model->effect_parts)` (`0x002C4360`).
   - Sets `model->effect_parts = nullptr`.
3. Sets `model->effect_part_count = 0`.
4. Dispatches `AsdModel_ReloadEffectParts(model, model->source->atbc, filter)` (`0x0014ECE0`, fall-through in original).

## Validation Results
- **Candidate compiled size**: `152` bytes (`.rodata`: `0` bytes; original `120` B)
- **Candidate SHA-256**: `3cbda7659651e1ef3bc341fc7a8a2be6f0df78464500ef82e382de21d99e9fa3`
- **Differential runner**: `python tools/h18_0014ec68_experiment.py --output build/agent-work/h18-0014ec68/self --overwrite` -> `passed: true` (`9/9` cases: 5 targeted + 4 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0014ec68_experiment.py` -> `3 passed in 4.48s` (`9/9` differential cases with `--seed 29 --cases 4`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `skip_free_small` (omit `AsdMem_FreeSmall(slot->part);`)
2. `skip_null_slot_part` (omit `slot->part = nullptr;`)
3. `skip_free_array` (`if (model->effect_parts != nullptr)` -> `if (false && ...)`)
4. `skip_reset_count` (omit `model->effect_part_count = 0;`)
5. `wrong_slot_stride` (`EffectPartSlot` stride `12` -> `8`)

## Limitations
- All 3 targets (`AsdMem_FreeSmall` at `0x002C2430`, `AsdMem_Free` at `0x002C4360`, and fall-through `AsdModel_ReloadEffectParts` at `0x0014ECE0`) are stubbed with `bx lr` at their `code.bin` VAs and full argument tracing.
- Null `model`/`source` pointers are not tested because the original dereferences `model+0xA0/+0xA4/+0x04` and `source+0x0C` unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
