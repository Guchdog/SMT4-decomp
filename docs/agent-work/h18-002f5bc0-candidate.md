# H18 Candidate Report: `CampCecSetting_func_002f5bc0` (`0x002F5BC0`)

## Summary

- **Target**: `smt4::camp::CampCecSetting_func_002f5bc0` (`0x002F5BC0..0x002F5DC0`, `512` B in `extracted/exefs/code.bin`)
- **Original SHA-256**: `60ed6a93716ae1e95dd2f1b4e8dc17871a932e94f5e2d14b5261896e64a22347`
- **Candidate Symbol**: `extern "C" void h18_002f5bc0_candidate(void)`
- **Compiled Size**: `388` B code + `120` B `.rodata` (`5` `.rodata` relocations, `fits_slot=true`, `size_delta=-124` B)
- **Status**: All 4 differential cases and 4/4 compiled mutant negative controls passed.

## Files

- Candidate C++: `experiments/semantic_equivalence/h18_002f5bc0_candidate.cpp`
- Offline Unicorn ARMv6K runner: `tools/h18_002f5bc0_experiment.py`
- Pytest suite: `tests/test_h18_002f5bc0_experiment.py`
- Default report artifact: `build/agent-work/batch-h18/h18-002f5bc0-candidate/run-001/differential.json`

## Implemented Contract

1. Checks `g_CecSettingWork` (`0x0043DAF8`); if `nullptr`, allocates `0x44` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x44, 1)` (`0x002C4B84`) and stores the pointer.
2. Zeroes `0x44` bytes via `AsdMem_Zero(work, 0x44)` (`0x002C4B30`).
3. Creates calc task `"CampCecSetting Calc"` (prio `1`, callback `0x001FFF64`) via `AsdTask_CreateCalc` (`0x002C5978`) into `work->calc_task`.
4. Creates two draw tasks parented to `work->calc_task` via `AsdTask_CreateDraw` (`0x002C4C00`):
   - `"CampCecSetting DrawUpLeft"` (`0x81`, callback `0x001FFF48`)
   - `"CampCecSetting DrawUpRight"` (`0xDF`, callback `0x001FFF48`)
5. Loads `"camp/CecSetting_scr.bf"` -> `work->script_bf` (`+0x08`) and `"camp/CecSetting_msg.mbm"` -> `work->msg_mbm` (`+0x0C`) via `ScriptVm_LoadTable` (`0x00297704`).
6. Initializes `field_10 = 0`, `field_14 = 1`, `table_a[0..4] = {2, 3, 4, 5, 6}`, `field_2c = 10`, `field_30 = 7`, `field_34 = 11`, `field_38 = 0`, `field_3c = 2`.
7. Calls `Sound_PlaySE(0xE2)` (`0x002B8B78`).

## Verification

- `python -m pytest tests/test_h18_002f5bc0_experiment.py -v`: **2 passed** (`test_h18_002f5bc0_arm_differential`, `test_h18_002f5bc0_cli_help_and_existing_dir`).
- Differential cases (`4/4` passed):
  - `cold_null_work_nonzero_r0` (`g_CecSettingWork == nullptr`, `r0 = 0xDEADBEEF`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=8`.
  - `cold_null_work_zero_r0` (`g_CecSettingWork == nullptr`, `r0 = 0`): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=8`.
  - `warm_nonzero_prefilled_work` (`g_CecSettingWork != nullptr`, `0x5A` prefill): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=7`.
  - `warm_zero_prefilled_work` (`g_CecSettingWork != nullptr`, `0x00` prefill): `abi_ok=true`, `trace_ok=true`, `memory_ok=true`, `guard_ok=true`, `callee_count=7`.
- Compiled mutant negative controls (`4/4` detected):
  - `MUTANT_WRONG_ALLOC_SIZE` (`0x40` instead of `0x44`): detected (`trace_ok=false`, `memory_ok=false`).
  - `MUTANT_WRONG_TABLE_VALUE` (`table_a[2] = 99`): detected (`memory_ok=false`).
  - `MUTANT_WRONG_SE_ID` (`0xE1` instead of `0xE2`): detected (`trace_ok=false`).
  - `MUTANT_SKIP_SECOND_DRAW` (omits `"CampCecSetting DrawUpRight"`): detected (`trace_ok=false`).
