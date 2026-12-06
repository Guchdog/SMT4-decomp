# H18 `engine_func_001aba94` (`0x001ABA94`) Candidate Report

## Summary

- **Symbol**: `engine_func_001aba94`
- **Address Range**: `0x001ABA94..0x001ACCD4` (4672 B)
- **Candidate File**: `experiments/semantic_equivalence/h18_001aba94_candidate.cpp`
- **Compiled Size**: 5584 B (ARMv6K hardfp, zero external relocations)
- **Differential Runner**: `tools/h18_001aba94_experiment.py`
- **Tests**: `tests/test_h18_001aba94_experiment.py`

## Contract & ABI Details

Differential testing against the pinned `extracted/exefs/code.bin` bytes (`SHA-256: 11ae50c5c0f8832db6ae068b995bb852927fe1d2688512aadf9e84e8c09886b6`) verified the `engine_func_001aba94` contract and `#if 0` draft in `src/engine/asd_runtime.cpp`:

1. **Signature & ABI**: `extern "C" void h18_001aba94_candidate(void)` preserves `r4..r11`, `d8..d15` (`s16..s31`), and `sp`.
2. **Non-standard / Hardfp Callee ABIs**:
   - `script_vm_func_0028550c` (`0x0028550C`): receives `layout->field_04 & 0xFF` in `r0`, `0` in `r1..r3`, and two zero words at `[sp]` and `[sp + 4]` (6 `u32` arguments).
   - `engine_func_002e294c` (`0x002E294C`): receives `engine->width - 1` in `r0` (dead in callee) and `(x, y, angle, col)` in `s0..s3` (hardfp).
   - `engine_func_002e0200` (`0x002E0200`): receives `engine->field_db0` in `r0` and `(fx, 0.0f, fy)` in `s0..s2` (hardfp).
3. **Globals & Tables**: Reads/writes `g_MazeGenWork` (`0x004BCE8C`), `g_MapRuntimeState + 8` (`0x0049F91C + 8`), `g_MazeLayoutTable` (`0x00447F40`), `g_MazeDirectionOrders` (`0x00447EC0`), `g_MazeWallKinds` (`0x00447F20`), and `g_MazeWallStyles` (`0x00447F30`).

## Validation Results

- **8/8 differential cases passed** across `map0_ready_skip_carve` (early jump to `place_models`), `map0_random_carve_7x7_bits0`, `map0_random_carve_9x9_bit648`, `map0_random_carve_9x9_bit6d2` (random carving, backtracking, dead-end sorting, event-bit effect IDs), `map1_fixed_layout_cancel_override`, `map5_fixed_layout_optional_bytes` (`field_10 != 0` and `carved > 0`), `map8_special_even_col_markers` (`col_start = 2, attempts = retry`), and `map11_fixed_layout_15x9`.
- **Parity**: Exact `MazeEngineState` (`0xDD8` B), `g_MazeGenWork` (`0x884` B), `g_MapRuntimeState + 8`, and side-effecting callee trace parity (excluding pure `UiEngine_GetContext` getter calls) across all 8 cases.
- **ABI preservation**: `r4..r11`, `d8..d15`, and `sp` preserved in all 8 cases.
- **Negative controls**: 3/3 compiled mutants detected (`mutant_wrong_mr01_path`, `mutant_wrong_special_col_start`, `mutant_wrong_type5_base`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_001aba94_experiment.py` -> 2 passed.
