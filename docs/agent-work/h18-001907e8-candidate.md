# `UIFade_CalcTaskCallback` (`0x001907e8`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x001907e8..0x00190890` (`168` bytes, including literal pool at `0x00190880..0x00190890`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/ui/status_exact_tail.cpp` (`UIFade_CalcTaskCallback`)
- **Existing candidate check**: No prior `experiments/semantic_equivalence/h18_*.cpp` or `tools/h18_*.py` covered `0x001907e8..0x00190890`.
- **Literal pool**:
  - `0x00190880`: `0x0043dd38` (`UIFadeGlobal*`, `work` at `+0x04`)
  - `0x00190884`: `0.0625f` (`0x3d800000`, `1/16`)
  - `0x00190888`: `0.5f` (`0x3f000000`)
  - `0x0019088c`: `0.0f` (`0x00000000`)

## ABI & Signature
```cpp
extern "C" s32 h18_001907e8_candidate(); // () -> r0 (0)
```
- Pure leaf ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `UIFadeWork`: `+0x04 state` (`s32`), `+0x08 frame` (`s32`), `+0x0C alpha` (`f32`), size `0x10` (`+0x00..+0x03` untouched).
  - `UIFadeGlobal`: `+0x04 work`.

## Semantics
1. Reads `work = ((UIFadeGlobal*)0x0043DD38)->work`.
2. Switches on `work->state`:
   - `1` (fade out): reads pre-increment `frame = work->frame`, stores `work->frame = frame + 1`, sets `work->alpha = 0.5f - (f32)frame * 0.0625f`; if `work->frame >= 8`, sets `work->alpha = 0.0f` and `work->state = 0`.
   - `2` (fade in): reads pre-increment `frame = work->frame`, stores `work->frame = frame + 1`, sets `work->alpha = (f32)frame * 0.0625f`; if `work->frame >= 8`, sets `work->alpha = 0.5f` and `work->state = 0`.
   - `0` / default: no-op.
3. Returns `0`.

## Validation Results
- **Candidate compiled size**: `164` bytes (`.rodata`: `0` bytes; smaller than original `168` B)
- **Candidate SHA-256**: `df0dd8356677477fa091df89ebba9ab7d68314d6b9c8ae31337f6ae90fcbfd8a`
- **Differential runner**: `python tools/h18_001907e8_experiment.py --output build/agent-work/h18-001907e8/self --overwrite` -> `passed: true` (`19/19` cases: 13 targeted + 6 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_001907e8_experiment.py` -> `3 passed in 4.84s`.

## Negative Controls (`5/5` detected)
1. `wrong_alpha_step` (`0.0625f` -> `0.125f`)
2. `wrong_frame_limit` (`8` -> `7`)
3. `use_incremented_frame_fade_out` (`static_cast<f32>(frame)` -> `static_cast<f32>(work->frame)`)
4. `wrong_fade_in_end_alpha` (`kAlphaMax` -> `1.0f`)
5. `wrong_return_value` (`return 0;` -> `return 1;`)

## Limitations
- Pure leaf function with no extern callees; global pointer at `0x0043DD3C` is populated in the Unicorn map to point at a writable `0x10`-byte `UIFadeWork`.
- Null global/work pointers are not tested because the original dereferences `0x0043DD3C` unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
