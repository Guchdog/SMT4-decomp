# H18 Candidate: `tmnlMain_DrawDown` (`0x002e08d4`)

## Summary
- **Target:** `tmnlMain_DrawDown` at `0x002e08d4..0x002e0af4` (`544` bytes in `extracted/exefs/code.bin`)
- **Candidate:** `extern "C" u32 h18_002e08d4_candidate(void*)` in `experiments/semantic_equivalence/h18_002e08d4_candidate.cpp`
- **Compiled size:** `632` bytes (ARMv6K `clang++ -O2`)
- **Contract:** `docs/agent-work/h18-btl-target-select-contract.md`

## Implementation Notes
- **Guard check:** Reads `g_TerminalMainWork->field_10` (`+0x10`); returns `0` immediately when `state - 1 >= 0x62u` (unsigned, i.e., `state == 0 || state >= 99`). Note: the original instruction at `0x002e08e8` is `cmp r0, #0x62` followed by `bhs #0x2e0ae0`, so valid active states are `1..98` (`99` and `100` both early-exit).
- **GPU state stack push/pop:** Uses local `PushGpuStack` and `PopGpuStack` helpers on `g_AsdGpuState` (`0x0044EA00`):
  1. Push `+0x126C` <- `engine_func_00286834(6, 0.0f)`
  2. Push `+0x124C` <- `ui_func_002c5f7c(1, 0)`
  3. Push `+0x12AC` <- `battle_func_002c5fa4(6, 1, 0)`
  4. Loop `i = 0..3` over 12-byte slots at `g_TerminalMainWork + 0x564`; when `active != 0` (`+0x08` within slot), call `engine_func_00281adc(handle)` (`+0x04` within slot).
  5. Pop in exact reverse order: `+0x12AC`, `+0x124C`, `+0x126C`.
  6. Return `0`.

## Validation
- **Differential runner:** `python tools/h18_002e08d4_experiment.py` (`8` scenarios covering `field_10` out-of-range `0, 99, 100`, active `1, 42, 50, 77, 98` with `0`/mixed/`4` active slots, clean/equal no-flush vs dirty-flag forced flush, full callee + flush callback trace including `s0 == 0.0f`, `g_TerminalMainWork` + `g_AsdGpuState` SHA-256 parity, and `r4..r11`/`sp` ABI preservation).
- **Negative controls:** `3` compiled mutants (`mutant_wrong_guard_upper_bound`, `mutant_wrong_pop_order`, `mutant_skip_active_check`) all detected.
- **Pytest:** `python -m pytest tests/test_h18_002e08d4_experiment.py` (4/4 passing).
