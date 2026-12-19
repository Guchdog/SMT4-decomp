# `ui_func_002c1abc` (`0x002c1abc`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002c1abc..0x002c1b64` (`168` bytes: `160` B ARM code at `0x002c1abc..0x002c1b58` + `8` B literal pool at `0x002c1b5c..0x002c1b60`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002c1abc*` candidate/experiment existed; `0x002c1abc` is a direct callee of `0x0032b0b4` (`ui_func_0032b0b4`).

## ABI & Signature
```cpp
extern "C" void h18_002c1abc_candidate(u8* gpu);
```
- ARMv6K hard-float AAPCS; takes `gpu` pointer in `r0`, preserves `r4..r11`, `d8..d11`, `sp`, and returns void.
- `static_assert`s enforce `GpuColorState` offsets (`+0x052C handle_052c`, `+0x11CC rgba[4]`, `+0x11DC dirty`).

## Semantics
1. If `gpu->dirty != 0` or any channel of `gpu->rgba[0..3]` is not equal to `1.0f` (including NaN, via IEEE-754 `!=`), writes `{1.0f, 1.0f, 1.0f, 1.0f}` to `gpu->rgba[0..3]` and calls `0x002B668C(gpu->handle_052c, gpu->rgba)`.
2. Unconditionally clears `gpu->dirty = 0`.

## Validation Results
- **Candidate compiled size**: `148` bytes (`.rodata`: `0` bytes; smaller than original `168` B including literal pool)
- **Candidate SHA-256**: `aa2304d497e01cf48966e0ee810712eeb039acb6612da8bd1dbfbf06994b057e`
- **Differential runner**: `python tools/h18_002c1abc_experiment.py --output build/agent-work/h18-002c1abc/self --overwrite` -> `passed: true` (`12/12` cases: `7` targeted + `5` randomized; all `abi_ok`, `parity_ok`, full `0x1200`-byte GPU state SHA-256 & callee trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002c1abc_experiment.py` -> `3 passed in 5.39s` (`12/12` differential cases with `--seed 29 --cases 5`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `ignore_dirty_flag` (`state->dirty != 0u || state->rgba[0] != one` -> `false || state->rgba[0] != one`)
2. `ignore_channel_a` (removes `|| state->rgba[3] != one`)
3. `skip_clear_dirty` (omits `state->dirty = 0u;`)
4. `wrong_reset_value` (`const f32 one = 1.0f;` -> `const f32 one = 0.0f;`)
5. `skip_write_channel_2` (omits `state->rgba[2] = one;`)

## Limitations
- Direct callee `0x002B668C` is stubbed with handle and RGBA buffer pointer/content tracing.
- Null `gpu` pointer is unguarded matching the original binary.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
