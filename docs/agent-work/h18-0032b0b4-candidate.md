# `ui_func_0032b0b4` (`0x0032b0b4`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0032b0b4..0x0032b3e8` (`820` bytes: `744` B ARM code at `0x0032b0b4..0x0032b398` + `76` B literal pool at `0x0032b39c..0x0032b3e4`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_0032b0b4*` candidate/experiment existed (`docs/agent-work/h18-0032b0b4-contract.md` and `tools/test_leaf_0032b0b4.py` cover the older `non_matching` 772 B draft in `src/engine/leaf_batch45_a.cpp`). This standalone candidate strengthens coverage with bit-exact IEEE-754 float checks, full callee-saved register ABI verification, and all branch combinations.
- **Caller context**: Registered as the `"TMD DDRAW"` task callback pointer in `UniteEffect_Init` (`0x002E315C`, literal pool word at `0x002E32B0`); no direct `BL` callers exist in `code.bin`.

## ABI & Signature
```cpp
extern "C" u32 h18_0032b0b4_candidate();
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and always returns `0u` in `r0`.
- `static_assert`s enforce offsets for `RenderModeStack` (`gpu + 0x124C`: `+0x00 index`, `+0x08 entries[4]`, `+0x18 dirty`, `+0x1C set_mode`), `UniteEffect` (`*(0x0043DD90)`: `+0x04 state`, `+0x08 timer`, `+0x1E kind`, `+0x20 flag20`, `+0x7C draw_arg2`, `+0x80 draw_arg0`), and `CameraState` (`+0x04 eye_x`, `+0x0C eye_z`, `+0x10 target_x`, `+0x18 target_z`, `+0x28 fov_deg`).

## Semantics
1. Queries `mode = ui_func_002c5f7c(1, 0)` and pushes it onto `gpu + 0x124C` (`gpu = *(0x0044EA00)`). Calls `set_mode(mode)` and clears `dirty` when `dirty != 0 || prev != mode`.
2. Computes the `state == 3` timer threshold from `flag20` and `kind`:
   - `flag20 != 0`: `kind == 2 -> 0x320`, `kind in {3, 4} -> 0x375`, else `0`.
   - `flag20 == 0`: `kind == 2 -> 0x28E`, `kind in {3, 4} -> 0x311`, else `0`.
3. Draws when `(state == 3 && timer > threshold) || state in {4, 5} || (state == 6 && timer < 0x14)`:
   - Calls `camp_func_002a0de8()` and `cam = ui_func_002c5218()`.
   - Normalizes XZ delta `(dx, 0, dz) = (target_x - eye_x, 0, target_z - eye_z)` using `vsqrt.f32` (`hardware_sqrtf`) and computes `dot = 0*nx + 0*ny + (-1)*nz`.
   - Angle: `0.0f` if `dot_bits == 0x3F800000`, `128.0f` if `dot_bits == 0xBF800000`, else `ui_func_002885d4(dot) * (128.0f/pi)` negated when `-nx < 0.0f`.
   - Position: `{ target_x + nx * 20.0f, -7.5f + ny * 20.0f, target_z + nz * 20.0f }`.
   - Scale: `(dist + 20.0f) / (120.0f / engine_func_00288424(fov_deg * 0.5f * (1/180) * pi))`.
   - Fade color: `alpha = (state == 6) ? (1.0f - timer * 0.05f) : 1.0f`, `color = static_cast<u32>(alpha * 255.0f) - 0x100u`.
   - Calls `ui_func_0033e394(draw_arg0, 0, draw_arg2, pos, scale, angle, color, 0)`.
4. Reloads `gpu = *(0x0044EA00)`, pops `gpu + 0x124C` (calling `set_mode(restored)` and clearing `dirty` if `dirty != 0 || prev != restored`), calls `ui_func_002c1b64(gpu)` and `ui_func_002c1abc(gpu)`, and returns `0u`.

## Validation Results
- **Candidate compiled size**: `804` bytes (`.rodata`: `14` bytes; smaller than original `820` B including literal pool)
- **Candidate SHA-256**: `d39afc0971f55d693acbf865186026d0678f5dcc1c9e0eb0e56fb93a0144a380`
- **Differential runner**: `python tools/h18_0032b0b4_experiment.py --output build/agent-work/h18-0032b0b4/self --overwrite` -> `passed: true` (`27/27` cases: `21` targeted + `6` randomized; all `abi_ok`, `parity_ok`, exact IEEE-754 float bit parity, full `RenderModeStack` & read-only `UniteEffect` parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0032b0b4_experiment.py` -> `3 passed in 7.41s` (`27/27` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_thresh_28e` (`kThreshFlag0Kind2 = 0x28Eu;` -> `0x28Fu;`)
2. `wrong_thresh_320` (`kThreshFlag1Kind2 = 0x320u;` -> `0x321u;`)
3. `wrong_thresh_375` (`kThreshFlag1Kind34 = 0x375u;` -> `0x376u;`)
4. `wrong_angle_128` (`angle = 128.0f;` -> `angle = 64.0f;`)
5. `wrong_fade_step` (`kBitsFadeStep = 0x3D4CCCCDu;` -> `0x3DCCCCCDu;`)
6. `wrong_state6_limit` (`kState6FadeLimit = 0x14;` -> `0x15;`)

## Limitations
- All 8 direct callees and the indirect render-mode setter at `gpu + 0x124C + 0x1C` are stubbed with deterministic return values and full argument/VFP-bit tracing.
- Isolates VFPv2 `vsqrt.f32` inline asm in `hardware_sqrtf` because default `compile_tu_armv6k` flags keep math-errno enabled and lower `__builtin_sqrtf` to an external `sqrtf()` libcall.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
