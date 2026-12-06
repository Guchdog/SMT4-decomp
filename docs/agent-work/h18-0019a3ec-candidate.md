# H18 Candidate: `Camp_DrawStereoViews` (`0x0019A3EC`)

## Summary

- **Original Range**: `0x0019A3EC..0x0019D62C` (`12864` bytes, `3216` ARM words; excludes trailing `36`-byte comparator at `0x0019D62C..0x0019D650`).
- **Reference SHA-256**: `b06f88272201d23ff9e0deb377f64e120f46c16c83039c4ccf5d446bc3e69525`
- **Candidate Symbol**: `extern "C" void h18_0019a3ec_candidate(void* obj_ptr)` in `experiments/semantic_equivalence/h18_0019a3ec_candidate.cpp`.
- **Compiled Size (ARMv6K)**: `14076` bytes (`candidate_sha256`: `acb0ab30f40ea4118a39b4af2491ffb303b6e53a9fcb92ce73b69e579e2fe2f9`).
- **Runner**: `tools/h18_0019a3ec_experiment.py`
- **Tests**: `tests/test_h18_0019a3ec_experiment.py`

## Behavior Implemented

1. **Preamble**:
   - Updates panels `obj + 0x3218` and `obj + 0x3344` based on `ui_func_00293c98() + 0x44A8` bits `0x40` and `0x1000` and global state `0x00435DE0`.
   - Polls `ui_func_002bf9f0` on `obj + 0xAC`, `0x598`, `0x624`, `0x6B0`, `0x122C`, scans `0..0x1F` entries at `obj + 0x5716` against `camp_func_002b90a8()`, sets `obj[0x3060] = 0x20`, and updates up to `6` slot panels (`obj + 0xE58 + i * 0x8C`).
2. **46-State Machine (`obj + 0x3048`, `0x00..0x2D`)**:
   - Implements all active state handlers (`0x01, 0x03..0x05, 0x08..0x13, 0x16, 0x18, 0x1C, 0x1F, 0x22..0x25, 0x27, 0x2A..0x2D`) and shared default handling (`0x00, 0x02, 0x06, 0x07, 0x14, 0x15, 0x17, 0x19..0x1B, 0x1D, 0x1E, 0x20, 0x21, 0x26, 0x28, 0x29`).
3. **Post-Switch Slot Loop & Epilogue**:
   - Loops over slots `0..4`, updating `0x37BC`/`0x37F0` timers, `0x38CC`/`0x38D1` status-down transitions, `0x5950` 6-case sub-switch (including VFP single-precision position interpolation in sub-case `4`), `0x5925` demon swap timers, and status icon animation cycling via `__aeabi_idivmod` (`0x002C615C`).
   - Increments `*(s32*)(obj + 0x3044)` before returning.

## Verification

- Offline Unicorn ARMv6K differential runner (`tools/h18_0019a3ec_experiment.py`):
  - `12/12` representative cases pass with identical `0x6000`-byte `obj` SHA-256, `0x00435DE0` global state, `frame_cnt`, callee call sequence + key args, and `r4..r11`/`sp` ABI preservation.
  - `2/2` compiled mutant negative controls (`mutant_wrong_2b_next_state`, `mutant_wrong_frame_increment`) detected.
- `pytest tests/test_h18_0019a3ec_experiment.py`: `2 passed`.
