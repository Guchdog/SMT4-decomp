# H18 Candidate Report: `qcUtility_func_003816e4` (`0x003816E4`)

## Target & Artifacts
- **Original function**: `qcUtility_func_003816e4(void* state, u32 block, void* context, s32 selected, u32 ext_offset, s32 min_index, s32 max_index)` (`0x003816E4..0x00381AD8`, 1,012 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_003816e4_candidate.cpp` (`extern "C" u32 h18_003816e4_candidate(...)`)
- **Compiled ARMv6K size**: 1,104 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_003816e4_experiment.py`
- **Tests**: `tests/test_h18_003816e4_experiment.py`

## Semantics & Contract Notes
- Initializes the 20 `s32` selection slots at `state + block * 0x50 + 0x10` to `-2`.
- Reads `category` (`u8` at `state + 0x00`) and `target_index` (`u16` at `state + 0x0C`), queries `QcTable_GetRowCount(context, category)` (`0x003EA530`), allocates a temporary `QcListEntry[row_count]` buffer via `AsdMem_AllocAlign(0x100, 0x100, 0, row_count * 8, 1)` (`0x002C54F0`), and fetches the row table via `QcTable_GetRows(context, category, 0)` (`0x00235758`).
- Filters rows (`0x20`-byte stride) where `*(row + ext_offset + 0x1A) != 0` and (`flag == 0` or `!Flag_CheckEventBit(flag)` at `0x002C0BA8`), recording `{index, value, quantity}` and accumulating `total`.
- If `target_index != 0` and `count > 0`, pins the first matching `out[i].value == target_index` into `slots[0]`, subtracts its quantity from `total`, and zeroes `out[i].quantity`.
- Computes `budget` from `QcSave_CountCompleted()` (`0x00348D84`) and `QcProgress_Get14/16/18/1a` (`0x00343CD4`, `0x00343C9C`, `0x00343E00`, `0x00343C8C`) based on `block` (`0..3`, else `0`), clamping `budget` to `0x50` (`80`).
- Iterates `i = 0..19` for any slot still `-2`: either marks `slots[i] = -1` and sets return `result = 1` (explicit `selected == i`, or auto-selection in `[min_index, max_index]` when `i == max_index` or `Random_Range(0x63) < budget`), or performs weighted random selection (`Random_Range(static_cast<u16>(total))`, subtracting each candidate's `quantity` from `rem` until `rem <= 0`), restricting `value` in `{3, 4, 5}` to `min_index < i && i < max_index`.
- Frees the temporary buffer via `AsdMem_Free(out)` (`0x002C4360`) and returns `result`.
- Note: `src/script/script_extras.cpp`'s `_Decompiled` reference omitted mutating `pick -= entry->quantity` inside the weighted-draw loop (`sub r1, r1, r3` at `0x00381A20`); the candidate implements the subtraction and matches `code.bin` across all cases.

## Validation Results
- `python tools/h18_003816e4_experiment.py --output build/agent-work/h18-003816e4/self --overwrite`: **passed** (`1,104` B `.text`, `0` B `.rodata`, `7/7` scenarios across `block0_explicit_select_with_target`, `block1_auto_budget_low_val`, `block2_high_budget_capped`, `block3_empty_rows`, `block4_default_budget`, `random_0`, `random_1` with full `0x200`-byte `state` memory, ordered callee trace, `AsdMem_AllocAlign`/`AsdMem_Free` checks, return value `r0`, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_slot_init` (`slots[i] = -2` changed to `-1`)
  - `wrong_target_pin_clear` (`out[i].quantity = 0u` changed to `1u`)
  - `wrong_budget_cap` (`budget > 0x50` changed to `0x40`)
  - `wrong_type_filter` (`type == 3 || type == 4 || type == 5` changed to `type == 3 || type == 4`)
  - `wrong_weighted_draw_sub` (`rem -= static_cast<s32>(entry->quantity)` removed)
- `python -m pytest -p no:faulthandler -q tests/test_h18_003816e4_experiment.py`: **3 passed**.

## Limitations
- All eleven extern callees (`QcTable_GetRowCount`, `AsdMem_AllocAlign`, `QcTable_GetRows`, `Flag_CheckEventBit`, `QcSave_CountCompleted`, `QcProgress_Get14`, `QcProgress_Get16`, `QcProgress_Get18`, `QcProgress_Get1a`, `Random_Range`, and `AsdMem_Free`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument tracing.
