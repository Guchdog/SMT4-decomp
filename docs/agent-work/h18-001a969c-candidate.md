# H18 Candidate Report: `qcMain_func_001a969c` (`0x001a969c`)

## Target & Artifacts
- **Original function**: `qcMain_func_001a969c(const u32* args, u32 mode)` (`0x001a969c..0x001a9920`, 644 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001a969c_candidate.cpp` (`extern "C" void h18_001a969c_candidate(const u32* args, u32 mode)`)
- **Compiled ARMv6K size**: 572 bytes `.text` + 60 bytes `.rodata` (`"QuestCenterMainProc\0"`, `"QuestCenterDrawUp L\0"`, `"QuestCenterDrawDown\0"`)
- **Differential runner**: `tools/h18_001a969c_experiment.py`
- **Tests**: `tests/test_h18_001a969c_experiment.py`

## Semantics & Contract Notes
- Calls `AsdSound_GetTableEntry(0u)` (`0x002C583C`) and discards its return value.
- Allocates `0x20` bytes for `QcMainWork` via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(QcMainWork), 1u)` (`0x002C4B84`), stores the pointer into `g_QcMainState.work` (`0x0044DB88 + 0x04`), and clears `work->flag_18` (`+0x18`), `work->field_1c` (`+0x1C`), and `work->flag_19` (`+0x19`) while leaving the remaining allocated bytes untouched.
- Branches on `args != nullptr`:
  - `mode == 0x0Cu`: updates `g_QcMainState.field_08` (`+0x08`) from `args[0]` only when `static_cast<s32>(args[0]) != -1`, and stores `args[1]` and `args[2]` into `field_0c` (`+0x0C`) and `field_10` (`+0x10`).
  - `mode == 4u`: stores `args[0]` into `field_08` and clears `field_0c` and `field_10` to `0`.
  - Other `mode` values: leave `field_08`, `field_0c`, and `field_10` unchanged.
  - All `args != nullptr` paths call `QcMain_SetTab(g_QcMainState.field_08, 1)` (`0x00343D94`).
- When `args == nullptr`: sets `field_0c = 0` and `field_10 = 1` (preserving `field_08`), and calls `QcMain_SetFlag(flag, 1u, 1u)` (`0x002899C4`) for flags `0x50`, `0x20`, `0x5F`, `0x143`, and `0x157`.
- Registers five QuestCenter tasks passing `g_QcMainState.work` as user data:
  - `work->calc_task = AsdTask_CreateCalc("QuestCenterMainProc", 2u, 0u, 0u, 0x001A9970, 0x001FE0B4u, state->work)` (`0x002C5978`, stored at `+0x00`).
  - `work->draw_up = AsdTask_CreateDraw("QuestCenterDrawUp L", 0x6Fu, 1u, 0u, 0x001FE134, 0u, state->work, work->calc_task)` (`0x002C4C00`, stored at `+0x04`).
  - `AsdTask_CreateDraw("QuestCenterDrawUp L", 0x7Du, 1u, 0u, 0x001D9510, 0u, state->work, work->calc_task)` (handle discarded).
  - `AsdTask_CreateDraw("QuestCenterDrawUp L", 0xDBu, 1u, 0u, 0x001D9510, 0u, state->work, work->calc_task)` (handle discarded).
  - `work->draw_down = AsdTask_CreateDraw("QuestCenterDrawDown", 0xE7u, 1u, 0u, 0x001FE0F8, 0u, state->work, work->calc_task)` (stored at `+0x0C`).
- Unused diagnostic literal (`c:\SMT4\XRD686\dds4\program\quest_center\qcMain.cpp` / `0x9e`) in the ROM's literal pool is overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_001a969c_experiment.py --output build/agent-work/h18-001a969c/self --overwrite`: **passed** (`572` B `.text`, `60` B `.rodata`, `7/7` scenarios across `args_null_default`, `mode_0c_normal`, `mode_0c_args0_neg1`, `mode_4_single`, `mode_other_preserves_state`, `random_0`, `random_1` with full `0x14`-byte `g_QcMainState` memory, `0x20`-byte `QcMainWork` memory including non-zero sentinel preservation on untouched bytes, ordered 8-call / 12-call callee trace with task name strings, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `wrong_alloc_size` (`sizeof(QcMainWork)` changed to `sizeof(QcMainWork) - 4u`)
  - `skip_neg_one_guard` (`if (first != -1)` changed to `if (true)`)
  - `wrong_default_field_10` (`state->field_10 = 1` changed to `state->field_10 = 0`)
  - `wrong_flag_0x143` (`QcMain_SetFlag(0x143u, 1u, 1u)` changed to `0x144u`)
  - `wrong_draw_down_prio` (`0xE7u` changed to `0xE8u`)
  - `wrong_draw_up_handle_slot` (omits storing the `0x6Fu` draw handle into `work->draw_up`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001a969c_experiment.py`: **3 passed in 5.68s**.

## Limitations
- All six extern callees (`AsdSound_GetTableEntry` at `0x002C583C`, `AsdMem_Alloc` at `0x002C4B84`, `QcMain_SetTab` at `0x00343D94`, `QcMain_SetFlag` at `0x002899C4`, `AsdTask_CreateCalc` at `0x002C5978`, and `AsdTask_CreateDraw` at `0x002C4C00`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
