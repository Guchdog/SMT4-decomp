# H18 Tier 1 Batch R: Final 3 uncovered `NO_SCRIPT` gaps (`leaf_batch45_{a,b}`, `leaf_batch46_a`)

## Summary

- **Batch**: `h18_tier1_batch45_46_gaps`
- **Standalone batch TU**: [`experiments/semantic_equivalence/h18_tier1_batch45_46_gaps.cpp`](../../experiments/semantic_equivalence/h18_tier1_batch45_46_gaps.cpp)
- **Differential runner**: [`tools/h18_tier1_batch45_46_gaps_experiment.py`](../../tools/h18_tier1_batch45_46_gaps_experiment.py)
- **Pytest suite**: [`tests/test_h18_tier1_batch45_46_gaps_experiment.py`](../../tests/test_h18_tier1_batch45_46_gaps_experiment.py)
- **Self-check report**: `build/agent-work/h18-tier1-batch45-46-gaps/self/report.json`

Covers the 3 previously uncovered `NO_SCRIPT` gaps (`1,796` B total). The 4th gap (`0x00286928`, `leaf_batch45_a.cpp`, `820` B) is already covered by H2 `titleConfig` evidence ([`docs/function-records/0x00286928.md`](../function-records/0x00286928.md), `tools/h2_86928_experiment.py`) and is referenced here rather than duplicated.

## Hashes and sizes

| Artifact | Value |
| --- | --- |
| Pinned `extracted/exefs/code.bin` SHA-256 | `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` |
| Batch TU SHA-256 | `ed48a0cd180b983c18924d11a1f3e1b7274c3df4f19af2ee2a336fe4f837fa6e` |
| Compiled object SHA-256 | `7b1948e542bb8d8313d2e0dd3858c869d1fd3bbb6bf9e9475699a71500cbe9ed` |
| Compiled `.text` SHA-256 | `994442e269866c2d3dea30c78192307538e5ed7f196d00544f140acc7ca8cd93` |
| Original bytes (`3` funcs) | `1,796` B |
| Compiled ARMv6K bytes (`3` funcs) | `1,552` B (`-244` B / `-13.6%`) |

## Per-function results

| Address | Function | Source file | Orig | Cand | Cases | ABI | Result |
| --- | --- | --- | ---: | ---: | ---: | --- | --- |
| `0x00254ca8` | `ui_func_00254ca8` | `src/engine/leaf_batch45_b.cpp` | `840` B | `640` B | `34` | OK | `PASS` |
| `0x002b8d24` | `battle_func_002b8d24` | `src/engine/leaf_batch46_a.cpp` | `360` B | `356` B | `46` | OK | `PASS` |
| `0x002e1b90` | `ui_func_002e1b90` | `src/engine/leaf_batch45_a.cpp` | `596` B | `556` B | `6` | OK | `PASS` |

- **Total differential cases**: `86` / `86` passed (`seed=18`, arity-aware stub tracing with stack output-pointer normalization for `script_vm_func_0027fbc8(&x, &y, 0)`)
- **Pytest**: `3 passed in 7.77s` (`python -m pytest -p no:faulthandler -q tests/test_h18_tier1_batch45_46_gaps_experiment.py`)

## Real `src/` struct bug caught

In `src/engine/leaf_batch45_a.cpp`, `UiRenderStack` declares `u32 entries[5]` (putting `callback_flag` at `+0x1C` and `callback` at `+0x20`). The pinned original `ui_func_002e1b90` (`0x002e1bc8`/`0x002e1bd8`) reads `callback_flag` at **`+0x18`** and `callback` at **`+0x1C`** (`u32 entries[4]`). Fixed strictly inside `experiments/semantic_equivalence/h18_tier1_batch45_46_gaps.cpp`; `src/engine/leaf_batch45_a.cpp` is left untouched for separate promotion.

## Negative controls (`6` / `6` detected)

| Mutant | Target | Detected |
| --- | --- | --- |
| `wrong_254ca8_or_to_and` | `ui_func_00254ca8` | `true` |
| `wrong_254ca8_selector_14` | `ui_func_00254ca8` | `true` |
| `wrong_2b8d24_sel19_to_18` | `battle_func_002b8d24` | `true` |
| `wrong_2b8d24_sel12_count` | `battle_func_002b8d24` | `true` |
| `wrong_2e1b90_mode_2_to_1` | `ui_func_002e1b90` | `true` |
| `wrong_2e1b90_val20_offset` | `ui_func_002e1b90` | `true` |

## Limitations

- Direct callees and `UiRenderStack::callback` are stubbed with deterministic `bx lr` stubs and argument tracing.
- For `ui_func_00254ca8`, `script_vm_func_0027fbc8` writes both `x`/`y` output floats in the valid domain.
- `0x00286928` (`820` B) is covered separately under H2 (`docs/function-records/0x00286928.md`).
- Standalone batch TU is semantic verification evidence only; `config/functions.csv` is unchanged.
