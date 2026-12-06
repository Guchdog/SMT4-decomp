# H18 Candidate Report: `CampCecView_func_002d7410` (`0x002D7410`)

## Summary

- **Target**: `smt4::camp::CampCecView_func_002d7410` (`0x002D7410..0x002D7804`, `1012` B in `extracted/exefs/code.bin`)
- **Original SHA-256**: `82063e9ba94f29de277db419c28eb8916e099da2cd82c206baa210629df94fa5`
- **Candidate Symbol**: `extern "C" void h18_002d7410_candidate(void)`
- **Compiled Size**: `1260` B code + `161` B `.rodata` (`7` `.rodata` relocations, `fits_slot=false`, `size_delta=+248` B)
- **Status**: All 4 differential cases and 4/4 compiled mutant negative controls passed.

## Files

- Candidate C++: `experiments/semantic_equivalence/h18_002d7410_candidate.cpp`
- Offline Unicorn ARMv6K runner: `tools/h18_002d7410_experiment.py`
- Pytest suite: `tests/test_h18_002d7410_experiment.py`
- Default report artifact: `build/agent-work/batch-h18/h18-002d7410-candidate/run-001/differential.json`

## Implemented Contract

1. Checks `g_CecViewWork` (`0x0043DB10`); if `nullptr`, allocates `0x16C` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x16C, 1)` (`0x002C4B84`) and stores the pointer.
2. Zeroes `0x16C` bytes via `AsdMem_Zero(work, 0x16C)` (`0x002C4B30`).
3. Creates calc task `"CampCecView Calc"` (prio `1`, callback `0x001C0F14`) via `AsdTask_CreateCalc` (`0x002C5978`) into `work->calc_task`.
4. Creates five draw tasks parented to `work->calc_task` via `AsdTask_CreateDraw` (`0x002C4C00`):
   - `"CampCecView DrawUpLeft_b"` (`0x65`, callback `0x001EC8C0`)
   - `"CampCecView DrawUpRight_b"` (`0xCC`, callback `0x001EC8C0`)
   - `"CampCecView DrawUpLeft"` (`0x81`, callback `0x001C0EB0`)
   - `"CampCecView DrawUpRight"` (`0xDF`, callback `0x001C0EB0`)
   - `"CampCecView DrawDown"` (`0xE6`, callback `0x00211484`)
5. Clears `field_13c`, `field_140`, `field_144`, `visible_count`, `field_150`, `flag_164`, `flag_165`, and `field_168` to `0`.
6. Loops `i = 0..11`, calling `CampCecMessage_GetRow(i)` (`0x0026F25C`) and incrementing `work->visible_count` (`+0x148`) when `row->field_48 != 0`.
7. Loads `"camp/CecEdit_one_msg.mbm"` into `work->one_msg_mbm` (`+0x160`) via `ScriptVm_LoadTable` (`0x00297704`), sets `panel_base` (`+0x008 = 0x0024ABFC()`) and `current_row` (`+0x00C = 0x0026F25C(field_13c)`).
8. Creates three `text_blocks[0..2]` (`+0x12C..+0x134 = 0x00309DB8()`) and `list_block` (`+0x138 = 0x0031B9AC()`).
9. Loops `i = 0..2`, calling `CampCecMessage_GetRow(field_140 + i)` and binding `CampCecDraw_SetTextRow(text_blocks[i], row)` (`0x0026F174`) when `row->field_48 != 0`.
10. Refreshes `work->current_row = CampCecMessage_GetRow(field_13c)`, calls `CampCecDraw_SetEntryText(list_block, current_row, one_msg_mbm)` (`0x0026F474`), and calls `CampCecRow_ApplyTemplate(current_row, row_template)` (`0x0030A818`).
11. If `CampCecDraw_CreateSprite(panel_base)` (`0x0026F9F4`) returns non-zero, calls `CampCecFieldMenu_Init(panel_base, row_template)` (`0x0026F084`), `CampCecFieldMenu_Reset(panel_base)` (`0x0026F018`), `CampCecDraw_FinishSprite(panel_base, 0)` (`0x0026FA70`), and sets `work->field_14c = work->field_13c`.
12. Zeroes `grid_a[0..1]` (`+0x0A0`) and `grid_b[0..4]` (`+0x0C8`, setting `field_04 = 0x14A`) via `AsdWork_Zero(..., 0x14)` (`0x002C3B44`), then calls `Sound_PlaySE(0xB2)` (`0x002B8B78`).

## Verification

- `pytest -v tests/test_h18_002d7410_experiment.py`: **2 passed** (`test_h18_002d7410_arm_differential`, `test_h18_002d7410_cli_help_and_existing_dir`).
- Differential cases (`4/4` passed):
  - `cold_zero_rows_sprite_1` (`g_CecViewWork == nullptr`, 0/12 rows active, `CreateSprite == 1`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `visible_count=0`, `callee_count=45`.
  - `cold_mixed_rows_sprite_1` (`g_CecViewWork == nullptr`, 4/12 rows active `{0, 2, 5, 11}`, `CreateSprite == 1`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `visible_count=4`, `callee_count=47`.
  - `warm_mixed_rows_sprite_0` (`g_CecViewWork != nullptr`, `0xA5` prefill, 3/12 rows active `{1, 3, 7}`, `CreateSprite == 0`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `visible_count=3`, `callee_count=42`.
  - `warm_all_rows_sprite_1` (`g_CecViewWork != nullptr`, `0x5A` prefill, 12/12 rows active, `CreateSprite == 1`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `visible_count=12`, `callee_count=47`.
- Compiled mutant negative controls (`4/4` detected):
  - `MUTANT_WRONG_ALLOC_SIZE` (`0x168` instead of `0x16C`): detected (`trace_ok=false`).
  - `MUTANT_WRONG_GRID_B_DEFAULT` (`0x149` instead of `0x14A`): detected (`memory_ok=false`).
  - `MUTANT_SKIP_VISIBLE_COUNT` (omits `visible_count` increment): detected (`memory_ok=false`).
  - `MUTANT_WRONG_SE_ID` (`0xB1` instead of `0xB2`): detected (`trace_ok=false`).
