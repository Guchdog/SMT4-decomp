# H18 Candidate Report: `bibleLegionSkill_func_003ab770` (`0x003AB770`)

## Target & Artifacts
- **Original function**: `smt4::camp::bibleLegionSkill_func_003ab770(UniteExtrasWork*)` (`0x003AB770..0x003AB9C0`, 592 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_003ab770_candidate.cpp` (`extern "C" void h18_003ab770_candidate(void* raw_work)`)
- **Compiled ARMv6K size**: 532 bytes `.text` + 67 bytes `.rodata`
- **Differential runner**: `tools/h18_003ab770_experiment.py`
- **Tests**: `tests/test_h18_003ab770_experiment.py`

## Semantics & Contract Notes
- Clears `field_014` (`+0x14`), `field_018` (`+0x18`), `completion` (`+0x94`), and `field_a5b0` (`+0xA5B0`).
- Resets `work->list` (`+0x5A8`) via `unite_func_0022e490`, invokes `work->vtable[8](work)` (`+0x20`), and calls `engine_func_003acd48()`.
- Allocates a 4-byte handle via `AsdMem_Alloc(0x100, 0x100, 0, 4, 1)`, stores it at `g_BibleLegionSkillManager.work_handle` (`0x0043D9F8`), sets `handle[0] = work`, and passes `handle` (not `&handle`) as `user_data` to `AsdTask_CreateCalc` (`"BIBLE LEGIONSKILL CALC"`, `0x003AD034`, `0x003AD05C`) and `AsdTask_CreateDraw` (`"BIBLE LEGIONSKILL UP"` at prio `0x6F` / `0x003AD288`, `"BIBLE LEGIONSKILL DOWN"` at prio `0xE6` / `0x003AD588`).
- Initializes `skill_panel` (`+0xC8`) and `sub_panel` (`+0xDC`, slots `0` and `1`), allocates `0x68` bytes for `ui_list` (`+0x590`), constructs it via `unite_func_002333bc`, overwrites its vtable to `0x0042207C`, and sets `ui_list[+0x64] = work + 0xC8`.
- Calls `unite_func_003ab0d0(work)`, `unite_func_00233804(work + 0x55C, 0x1D, 0x40E, 0xA)`, sets `result_enabled = 1` (`+0x56C`), calls `camp_func_0029f10c(0, 0x323232FF)`, calls `bibleLegionDraw_func_003ad300()`, and sets `field_014 = 1`, `field_018 = 0`.

## Validation Results
- `python tools/h18_003ab770_experiment.py --overwrite`: **passed** (`532` B `.text`, `67` B `.rodata`, `8/8` randomized `work` states with full memory parity across `0xA5B4` bytes, `0x0043D9F8`, heap allocs, `17` ordered callee events per run, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (3/3 detected)**:
  - `wrong_final_field_014` (`work->field_014 = 0;`)
  - `wrong_ui_list_vtable` (`0x00422080u`)
  - `wrong_result_rows_limit` (`0x9u` instead of `0xAu`)
- `python -m pytest -q tests/test_h18_003ab770_experiment.py`: **3 passed**.

## Limitations
- All 14 direct extern callees plus `vtable[8]` are stubbed at their `code.bin` VAs with deterministic return values; full in-game callee side effects and `AsdMemory_func_002c23f8` returning `nullptr` are out of scope.
- `bibleLegionSkill_func_003ab770` has zero direct `bl`/`b` callers in `code.bin` (vtable-dispatched via `0x004220A0`), so caller-composition is not applicable here.
