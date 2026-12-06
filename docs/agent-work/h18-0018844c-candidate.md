# H18 `engine_func_0018844c` (`0x0018844C`) Candidate Report

## Summary

- **Symbol**: `engine_func_0018844c`
- **Address Range**: `0x0018844C..0x001893FC` (4016 B)
- **Caller**: `Camp_SubModeProcess` (`0x0032E898`)
- **Candidate File**: `experiments/semantic_equivalence/h18_0018844c_candidate.cpp`
- **Compiled Size**: 3604 B (ARMv6K hardfp, zero external relocations)
- **Differential Runner**: `tools/h18_0018844c_experiment.py`
- **Tests**: `tests/test_h18_0018844c_experiment.py`

## Contract & Corrections Over `#if 0` Draft

Differential testing against the pinned `extracted/exefs/code.bin` bytes (`SHA-256: b609b1b8c516d4ac6268c64981e608632a4e48521093211abb99f252fd4bf908`) uncovered four divergences in the `#if 0` draft in `src/engine/asd_runtime.cpp` that are corrected in `h18_0018844c_candidate.cpp`:

1. **`engine_func_002994b4` return value (`0x00188DC0..0x00188DC4`, `0x00189050..0x00189054`)**: Both `scan_down` and `scan_up` assign `command = engine_func_002994b4(work->field_098, current)` (`mov r5, r0`) before calling `engine_func_00299b9c(command)` and `script_vm_func_002b8b78(...)`.
2. **State 0 slot-ID call order (`0x00188608..0x001886CC`)**: `engine_func_0029a320` is called for the two fixed `table[3..5]` slots first and the `selected` slot last (`0x14`: `1, 2, 0`; `0x15`: `0, 2, 1`; `0x16`/default: `0, 1, 2`).
3. **`scan_up` ordering and `0x14` guard (`0x00188F04..0x00189030`)**: `camp_func_0029f260`/`0029f248` and `0x29957c`/`0x299974` execute before `engine_func_0029eba8`/`0029ebf8`; `command == 0x14` skips `engine_func_0029957c(0)` (mirroring `scan_down` skipping `engine_func_0029957c(2)` for `0x16`); and `++row` wraps inside the `count > 0` loop.
4. **Unsigned touch bytes (`0x00188E78`, `0x00188E9C`)**: `work + 0xE08` and `work + 0xE0A` are loaded with `ldrb` (`u8`), not `ldrsb` (`s8`).

## Validation Results

- **16/16 differential cases passed** across state `0` early returns and `0x14`/`0x15` slot init, state `1` model hide (`-10000.0f`) and `uses_slot` advance, state `2` (`0x16` and `0x11`), state `3` (`field_024 == 0x29` commit + confirm changed, invalid ID, cancel B, downward/upward record scans with event bit `0x410` off/on, sort menu `0x14`), state `4` teardown + tail call `camp_func_0029933c`, and `default` state `5` no-op.
- **ABI preservation**: `r4..r11` and `sp` preserved in all 16 cases.
- **Negative controls**: 3/3 compiled mutants detected (`mutant_ignore_94b4_return` at `state3_scan_down_event_bit_off`, `mutant_wrong_state4_field20` at `state4_exit_tail_call`, `mutant_wrong_hide_y` at `state1_model_hide_wait`).
