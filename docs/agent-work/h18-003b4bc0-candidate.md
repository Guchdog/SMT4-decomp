# `0x003B4BC0` (`Ui_DemonCompendiumSearch`) Semantic Candidate

## Summary

- **Target:** `0x003B4BC0..0x003B614F` (`5,520` bytes, `Ui_DemonCompendiumSearch` — Result screen party/stock status & EXP/level-up UI renderer).
- **Signature:** `extern "C" void h18_003b4bc0_candidate(void* work_ptr, s32 x_offset, s32 y_offset)` (matching caller `func_001c8874` in `src/ui/result.cpp`).
- **Candidate source:** `experiments/semantic_equivalence/h18_003b4bc0_candidate.cpp`
- **Differential runner:** `tools/h18_003b4bc0_experiment.py`
- **Tests:** `tests/test_h18_003b4bc0_experiment.py`

## Implementation Notes

- Reconstructs all 6 stages of `0x003B4BC0`:
  1. Setup & mode flag decoding (`mode == 2, 3, 4, 5, 10`) and party pointer lookup via `camp_func_002a89e4`.
  2. Header / protagonist name and title/class rendering.
  3. Active party loop (`0..7`) with mode-3 selection skip, mode-4 / mode-5 alpha & scroll-offset animation, empty-slot `"－ － －"` Shift-JIS fallback, highlight color `0x008400FF`, EXP/level formatting, and level-up badge rendering.
  4. Mode-3 active-party expanded detail panel using render-state slot `+0x130C` (`3` -> `0`) and `func_0029a418` EXP gauge.
  5. Stock demon loop (`0..7`) with mode-2 selection skip, mode-3 selection highlight/color override, grayed-out `0x5A5A5AFF` color logic, and mode-10 level-up badge.
  6. Mode-2 / mode-5 stock expanded detail panel using render-state slot `+0x130C` (`3` -> `0`).
- Calls all 25 pinned direct callees plus the indirect render-state callback via `*(u8**)0x0044EA00` (`+0x12AC` and `+0x130C`).

## Verification

- Compiled with freestanding ARMv6K hard-float flags (`clang++ --target=armv6k-none-eabihf -mcpu=mpcore -mfpu=vfpv2 -mfloat-abi=hard -O2 -std=c++20`), producing `6,052` bytes of ARM code.
- Offline Unicorn ARMv6K differential runner (`python tools/h18_003b4bc0_experiment.py`):
  - `8/8` cases passed with exact call-trace, float/string/coordinate, render-state memory (`+0x12AC`, `+0x130C`), read-only `work`, and ABI preservation (`r4..r11`, `d8..d10`, `sp`) equivalence against pinned `extracted/exefs/code.bin`.
  - `3/3` compiled mutant negative controls detected (`H18_MUTANT_SKIP_STOCK_LOOP`, `H18_MUTANT_WRONG_RENDER_SLOT`, `H18_MUTANT_BAD_MODE3_COLOR`).
- Pytest suite (`pytest tests/test_h18_003b4bc0_experiment.py`): `2 passed`.
