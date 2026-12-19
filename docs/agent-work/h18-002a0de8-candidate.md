# `camp_func_002a0de8` (`0x002a0de8`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002a0de8..0x002a0ea8` (`192` bytes: `180` B ARM code at `0x002a0de8..0x002a0e98` + `12` B literal pool at `0x002a0e9c..0x002a0ea4`: `0x0044E178`, `0.0f`, `1.0f`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002a0de8*` candidate/experiment existed (`config/functions.csv` lists `non_matching`, `src/engine/leaf_batch31_c.cpp`). Direct callee of `0x0032b0b4` (`ui_func_0032b0b4`).

## ABI & Signature
```cpp
extern "C" void h18_002a0de8_candidate();
```
- ARMv6K hard-float AAPCS; takes no arguments, preserves `r4..r11`, `d8..d11`, `sp`, and returns void.
- `static_assert`s enforce `CampCameraObj` offsets (`+0x0508 eye[3]`, `+0x0514 dir[3]`, `+0x052C dist`, `+0x0530 extra[3]`).

## Semantics
1. Loads `obj = *(CampCameraObj**)(0x0044E178)`. If `obj == nullptr`, returns immediately.
2. Computes `target[i] = obj->eye[i] + obj->dir[i] * obj->dist` for `i = 0, 1, 2`.
3. Builds `up = { 0.0f, 1.0f, 0.0f }`.
4. Calls `0x002C20A8(obj, obj->eye, target, up)`.
5. Calls `0x001DB28C(obj, 0, obj->extra[0], obj->extra[1], obj->extra[2])` (VFP hard-float `s0..s2`).

## Validation Results
- **Candidate compiled size**: `180` bytes (`.rodata`: `0` bytes; smaller than original `192` B including literal pool)
- **Candidate SHA-256**: `5752c791332934a59eb86ee25b0db494f71be6e2a4dca95815c989eba1cf1d17`
- **Differential runner**: `python tools/h18_002a0de8_experiment.py --output build/agent-work/h18-002a0de8/self --overwrite` -> `passed: true` (`10/10` cases: `4` targeted + `6` randomized; all `abi_ok`, `parity_ok`, exact IEEE-754 float bit parity on `eye`/`target`/`up` vectors and VFP `s0..s2`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002a0de8_experiment.py` -> `3 passed in 4.96s` (`10/10` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `skip_null_guard` (removes `if (obj == nullptr) return;`)
2. `wrong_target_sub_y` (`+` -> `-` on `target[1]`)
3. `wrong_up_y` (`up[1] = 1.0f;` -> `-1.0f;`)
4. `wrong_params_mode` (`0u` -> `1u` in `0x001DB28C` call)
5. `swap_extra_yz` (swaps `extra[1]` and `extra[2]` in `0x001DB28C` call)

## Limitations
- Both direct callees (`0x002C20A8`, `0x001DB28C`) are stubbed with full register and VFP-bit/vector-pointer tracing.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
