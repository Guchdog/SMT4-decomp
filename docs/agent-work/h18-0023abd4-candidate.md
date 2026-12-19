# `engine_func_0023abd4` (`0x0023abd4`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0023abd4..0x0023ac88` (`180` bytes: `172` bytes ARM/VFP instructions + `8`-byte literal pool: `2.0f`, `0.5f`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `config/functions.csv` (`engine_func_0023abd4`, `non_matching`)
- **Existing candidate check**: No prior `h18_0023abd4*` candidate/experiment/test/doc existed.

## ABI & Signature
```cpp
extern "C" void h18_0023abd4_candidate(
    const ScaleTargetObj* obj, float* out_vec3, float scale);
```
- ARMv6K hard-float AAPCS (`r0=obj`, `r1=out_vec3`, `s0=scale`); preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `InnerMetrics`: `+0x24 width (u16)`, `+0x26 height (u16)`.
  - `ObjPart04`: `+0x10 metrics`.
  - `OverrideDims`: `+0x14 width (s32)`, `+0x18 height (s32)`.
  - `ObjPart08`: `+0x0C dims`.
  - `ScaleTargetObj`: `+0x04 p04`, `+0x08 p08`, `+0x10 pad_x (float)`, `+0x14 pad_y (float)`, `+0x1C use_override (u8)`.

## Semantics
1. Reads `metrics = obj->p04->metrics`.
2. If `obj->use_override != 0`:
   - `w = (float)obj->p08->dims->width`, `h = (float)obj->p08->dims->height` (signed `s32` -> `f32`).
3. Else:
   - `w = (float)metrics->width + fabsf(obj->pad_x) * 2.0f`.
   - `h = (float)metrics->height + fabsf(obj->pad_y) * 2.0f`.
4. Computes `max_dim = (w > h) ? w : h` (matching `vcmpe`/`vstrgt`/`vstrle` NaN behavior).
5. Writes `out_vec3[0] = out_vec3[1] = max_dim * scale`.
6. Writes `out_vec3[2] = ((float)metrics->width * scale) * 0.5f`.

## Validation Results
- **Candidate compiled size**: `164` bytes (`.rodata`: `0` bytes; original `180` B)
- **Candidate SHA-256**: `3bd3bcbc84a62b20a759a61b0d1e354f3d52e6122918cf7f587faf68c3feb649`
- **Differential runner**: `python tools/h18_0023abd4_experiment.py --output build/agent-work/h18-0023abd4/self --overwrite` -> `passed: true` (`14/14` cases: 8 targeted + 6 randomized; all `abi_ok`, `parity_ok` bit-exact IEEE-754 `u32` comparison).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0023abd4_experiment.py` -> `3 passed in 6.59s` (`14/14` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `drop_abs_pad_y` (`AbsF(obj->pad_y)` -> `obj->pad_y`)
2. `wrong_pad_multiplier_1` (`* 2.0f` -> `* 1.0f`)
3. `pick_min_instead_of_max` (`w > h` -> `w < h`)
4. `invert_override_flag` (`!= 0u` -> `== 0u`)
5. `wrong_z_half_factor` (`* 0.5f` -> `* 0.25f`)
6. `swap_z_metric_to_height` (`metrics->width` -> `metrics->height`)

## Limitations
- Pure leaf function with zero callees; null `obj`/`p04`/`metrics`/`p08`/`dims`/`out_vec3` pointers are not tested because the original dereferences them unconditionally.
- NaN inputs for `pad_x`/`pad_y`/`scale` are not included in targeted cases.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
