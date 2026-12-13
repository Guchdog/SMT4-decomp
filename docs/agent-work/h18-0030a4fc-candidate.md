# H18 Candidate Report: `EventEffect_func_0030a4fc` (`0x0030a4fc`)

## Target & Artifacts
- **Original function**: `EventEffect_func_0030a4fc()` (`0x0030a4fc..0x0030a6f4`, 504 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0030a4fc_candidate.cpp` (`extern "C" void h18_0030a4fc_candidate()`)
- **Compiled ARMv6K size**: 464 bytes `.text` + 58 bytes `.rodata` (`"BlinkFade Calc\0"`, `"BlinkFade DrawUpLeft\0"`, `"BlinkFade DrawUpRight\0"`)
- **Differential runner**: `tools/h18_0030a4fc_experiment.py`
- **Tests**: `tests/test_h18_0030a4fc_experiment.py`

## Semantics & Contract Notes
- Lazy-allocates `0x1C` bytes for `EventEffectWork` into `g_EventEffectWork` (`0x0043DEE8`) via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(EventEffectWork), 1u)` (`0x002C4B84`) when `*g_EventEffectWork == nullptr`, and reuses the existing pointer when non-null.
- Zeroes all `0x1C` bytes of `EventEffectWork` (including the 32-bit tail at `+0x18..+0x1C`).
- Registers `"BlinkFade Calc"` (`1, 0, 0, 0x00222428, 0, 0`) via `AsdTask_CreateCalc` (`0x002C5978`) into `work->calc_task`, then registers `"BlinkFade DrawUpLeft"` (`0x81, 0, 0, 0x002221F0, 0, 0, work->calc_task`) and `"BlinkFade DrawUpRight"` (`0xDF, 0, 0, 0x002221F0, 0, 0, work->calc_task`) via `AsdTask_CreateDraw` (`0x002C4C00`).
- Sets `work->field_10 = 0`, `work->draw_up_right = nullptr`, `work->flag_18 = 0`, `work->field_14 = 1.0f` (`0x3F800000`), and `work->field_0c = 0x28`.
- Iterates `i = 0..1` over `g_BlinkFadeTextures[2]` (`0x0043DF00`, `0x0C`-byte stride):
  - If `AsdTMTexTable_IsGroupLoaded(texture->key) == 0` (`0x0024BD24`), calls `AsdTMTexTable_LoadGroup(texture->key, 0)` (`0x002C5B04`) and sets `texture->table_loaded = 1`.
  - If `AsdRes_IsLoaded(texture->key, texture->row) == 0` (`0x002A63F8`), calls `AsdRes_Request(texture->key, texture->row)` (`0x002A6214`) and sets `texture->res_loaded = 1`.
- Unused diagnostic literal (`c:\SMT4\XRD686\sdds4\program\event\2dEvent\EventEffect.cpp` / `0x54`) in the ROM's literal pool is overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_0030a4fc_experiment.py --output build/agent-work/h18-0030a4fc/self --overwrite`: **passed** (`464` B `.text`, `58` B `.rodata`, `5/5` scenarios across `cold_all_unloaded`, `warm_existing_work_all_loaded`, `partial_loaded_mixed`, `random_0`, `random_1` with full `g_EventEffectWork` pointer, `0x1C`-byte `EventEffectWork` memory, `0x18`-byte `g_BlinkFadeTextures` memory, ordered callee trace with task names/args, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (7/7 detected)**:
  - `wrong_alloc_size` (`sizeof(EventEffectWork)` -> `sizeof(EventEffectWork) - 4u`)
  - `wrong_calc_task_name` (`"BlinkFade Calc"` -> `"BlinkFade Xalc"`)
  - `wrong_draw_left_prio` (`0x81u` -> `0x82u`)
  - `wrong_field_14` (`1.0f` -> `2.0f`)
  - `wrong_field_0c` (`0x28u` -> `0x29u`)
  - `wrong_loop_count` (`i < 2` -> `i < 1`)
  - `wrong_table_loaded_flag` (`texture->table_loaded = 1u;` -> `0u;`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_0030a4fc_experiment.py`: **3 passed in 11.09s**.

## Limitations
- All seven extern callees (`AsdMem_Alloc` at `0x002C4B84`, `AsdTask_CreateCalc` at `0x002C5978`, `AsdTask_CreateDraw` at `0x002C4C00`, `AsdTMTexTable_IsGroupLoaded` at `0x0024BD24`, `AsdTMTexTable_LoadGroup` at `0x002C5B04`, `AsdRes_IsLoaded` at `0x002A63F8`, and `AsdRes_Request` at `0x002A6214`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
