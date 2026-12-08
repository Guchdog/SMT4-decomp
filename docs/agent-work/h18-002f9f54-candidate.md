# H18 Candidate Report: `func_002f9f54` (`0x002F9F54`)

## Target & Artifacts
- **Original function**: `smt4::engine::func_002f9f54(SplineState* spline, u32 row, const f32* point, f32 time)` (`0x002F9F54..0x002FAD88`, 3,636 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002f9f54_candidate.cpp` (`extern "C" void h18_002f9f54_candidate(void* state, u32 count, const f32* pts, f32 t)`)
- **Compiled ARMv6K size**: 2,504 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_002f9f54_experiment.py`
- **Tests**: `tests/test_h18_002f9f54_experiment.py`

## Semantics & Contract Notes
- Binds pinned `.bss` globals `g_UiPartRenderState` (`0x004EA81C`), `g_TrailScratchA` (`0x00472530`), and `g_TrailScratchB` (`0x00472550`) directly so `ui_func_0030f418` (`0x0030F418`) and callers share state without standalone C++ storage divergence.
- Uses `extern "C"` linkage matching `src/engine/leaf_batch45_c.cpp:8299` and inline `vsqrt.f32` (`arm_sqrtf`) with exact literal-pool IEEE-754 constants from `0x002F9F54`.
- Shifts `spline->input` row tangents backwards by `0x24`-byte `SplineVertex` strides, inserts `pts` at `+0x0C`, increments `spline->counters[row]` up to `sample_limit = ((input_count * 0xAAABu) >> 17) - 1`, computes `sample_count - 1` ribbon vertices via `ui_func_0030f418(angle)` + `3x4` row-vector transform, replicates the final vertex across remaining slots, and writes the 8 cross-section `vec3`s to `spline->output`.

## Validation Results
- `python tools/h18_002f9f54_experiment.py --overwrite`: **passed** (`2,504` B `.text`, `0` B `.rodata`, `12/12` scenarios covering `counter_init == 0`, `1`, multi-sample loop, saturated counter at `sample_limit`, overshoot counter `> sample_limit`, zero-delta tangent normalization guard, and randomized spline counts/floats; `max_float_diff = 0.0` across all 12 cases; full `r4..r11`, `d8..d15`, `sp`, `pc` ABI preservation).
- **Negative controls (3/3 detected)**:
  - `wrong_pinned_render_state_addr` (`0x004EA820u` instead of `0x004EA81Cu`)
  - `wrong_cross_section_color_scale` (`0.5f` instead of `0.85f`)
  - `wrong_half_pi_angle_scale` (`pi` instead of `pi/2`)
- `python -m pytest -q tests/test_h18_002f9f54_experiment.py`: **3 passed**.

## Limitations
- Extern callee `ui_func_0030f418` (`0x0030F418`) is stubbed at its `code.bin` VA with a deterministic `3x4` rotation matrix builder.
