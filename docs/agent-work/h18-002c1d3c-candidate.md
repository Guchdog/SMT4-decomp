# `ui_func_002c1d3c` (`0x002c1d3c`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002c1d3c..0x002c1de4` (`168` bytes: `164` B ARM code at `0x002c1d3c..0x002c1ddc` + `4` B literal pool `0x000011E8` at `0x002c1de0`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002c1d3c*` candidate/experiment existed (`config/functions.csv` lists `non_matching`, `src/engine/leaf_batch31_c.cpp`). Companion GPU state binder alongside `0x002c1abc` and `0x002c1b64`.

## ABI & Signature
```cpp
extern "C" void h18_002c1d3c_candidate(u8* gpu, const BoundObj* obj);
```
- AAPCS ARM; takes `gpu` in `r0` and `obj` in `r1`, preserves `r4..r11`, `d8..d11`, `sp`, and returns void.
- `static_assert`s enforce `BoundObj` offsets (`+0x14`, `+0x18`, `+0x30`, `+0x34`, `+0x38`, `+0x3C`, `+0x40`) and `GpuBindState` offsets (`+0x11E4 obj`, `+0x11E8 dirty`, `+0x11E9 enabled_state`).

## Semantics
1. If `gpu->dirty != 0 || gpu->obj != obj`:
   - Stores `gpu->obj = obj`.
   - If `obj != nullptr`, calls `0x00138734(obj->field_14, obj->field_18, obj->field_34, obj->field_30, obj->field_38, obj->field_3c, obj->field_40)` (4 register + 3 stack args) and sets `gpu->enabled_state = 3`.
2. Clears `gpu->dirty = 0`.
3. Computes `desired = (obj != nullptr) ? 1 : 0`. If `gpu->enabled_state != desired`, calls `0x001456D0(desired)` and stores `gpu->enabled_state = desired`.

## Validation Results
- **Candidate compiled size**: `168` bytes (`.rodata`: `0` bytes; exact size match with original `168` B including literal pool)
- **Candidate SHA-256**: `b80f8857cc1fc02cf1b3a33af84c96b6e6df1f42e897199b1a0e72cb98832dd2`
- **Differential runner**: `python tools/h18_002c1d3c_experiment.py --output build/agent-work/h18-002c1d3c/self --overwrite` -> `passed: true` (`14/14` cases: `8` targeted + `6` randomized; all `abi_ok`, `parity_ok`, full `0x1200`-byte GPU state SHA-256 & 7-arg register+stack trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002c1d3c_experiment.py` -> `3 passed in 5.38s` (`14/14` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `ignore_dirty_flag` (drops `state->dirty != 0u ||`)
2. `swap_field_34_30` (swaps `obj->field_34` and `obj->field_30`)
3. `wrong_rebind_state` (`state->enabled_state = 3u;` -> `1u;`)
4. `skip_clear_dirty` (omits `state->dirty = 0u;`)
5. `wrong_desired_invert` (inverts `desired` ternary `1u : 0u` -> `0u : 1u`)

## Limitations
- Both direct callees (`0x00138734`, `0x001456D0`) are stubbed with full register and stack-argument tracing.
- Null `gpu` pointer is unguarded matching the original binary.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
