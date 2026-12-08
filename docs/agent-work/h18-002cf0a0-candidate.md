# H18 `SmokeFade_func_002cf0a0` (`0x002cf0a0`) Candidate Report

## Summary

- **Target:** `SmokeFade_func_002cf0a0` (`0x002cf0a0..0x002cf2d8`, 568 B in `extracted/exefs/code.bin`)
- **Candidate:** `h18_002cf0a0_candidate` in `experiments/semantic_equivalence/h18_002cf0a0_candidate.cpp`
- **Compiled size:** 448 B `.text` + 79 B `.rodata` (ARMv6K)
- **Pinned globals:**
  - `g_SmokeFade` (`0x0043DF28`, `SmokeFadeScene*`)
  - `g_SmokeFadeTextures` (`0x0043DF40`, `SmokeFadeTexture[2]`, 24 B)
- **Runner:** `tools/h18_002cf0a0_experiment.py`
- **Tests:** `tests/test_h18_002cf0a0_experiment.py` (`3 passed in 6.52s`)

## Implemented Contract

1. Checks `g_SmokeFade` (`0x0043DF28`); if `nullptr`, allocates `0x28` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x28, 1)` and stores the pointer at `0x0043DF28`.
2. Zeroes all 10 words (`+0x00..+0x24`) of the `SmokeFadeScene` struct regardless of whether it was freshly allocated or pre-existing.
3. Creates `"SmokeFade Calc"` (`id=1`, `cb0=0x001AD5F8`) via `AsdUi_Create` (`AsdTask_CreateCalc` at `0x002C5978`) into `scene->calc`, then creates two child draw tasks `"SmokeFade DrawUpLeft"` (`0x81`, `cb0=0x001AD3F0`) and `"SmokeFade DrawUpRight"` (`0xDF`, `cb0=0x001AD3F0`) via `AsdUi_CreateLabel` (`AsdTask_CreateDraw` at `0x002C4C00`) parented to `scene->calc`.
4. Initializes `field_18 = 0`, `field_0c = 0`, `field_24 = 0`, `field_20 = 1.0f`, `field_1c = 1.0f`, `field_10 = arg0`, and `field_14 = arg1`.
5. Iterates `i = 0..1` over `g_SmokeFadeTextures` (`0x0043DF40`):
   - If `AsdTMTexTable_IsGroupLoaded(entry->group_id) == 0`, calls `smt4::engine::AsdTMTexTable_func_002c5b04(entry->group_id, 0)` and sets `entry->table_loaded = 1`.
   - If `AsdRes_IsLoaded(entry->group_id, entry->row_id) == 0`, calls `AsdRes_Request(entry->group_id, entry->row_id)` and sets `entry->row_loaded = 1`.
6. Calls `ScriptVm_LoadTable("event/smoke_fade.tbl", &scene->field_08, 0)` (tail-call in the original binary).

## Verification

- **CLI run:** `python tools/h18_002cf0a0_experiment.py --overwrite` -> `passed: true`, 8/8 direct scenarios passed (`null_scene_all_unloaded`, `prealloc_scene_all_loaded`, `mixed_entry0_group_only_entry1_res_only`, `mixed_entry0_res_only_entry1_group_only`, plus 4 seeded random cases) with full `g_SmokeFade` pointer, `0x28`-byte `SmokeFadeScene`, `0x18`-byte `g_SmokeFadeTextures`, callee trace, and `r4..r11`/`sp` ABI parity.
- **Negative controls:** 3/3 compiled mutant controls detected (`wrong_scene_alloc_size`, `wrong_draw_left_id`, `wrong_table_loaded_flag`).
- **Pytest:** `pytest tests/test_h18_002cf0a0_experiment.py -v` -> `3 passed`.
- **Limitations:** All 8 extern callees are stubbed at their `code.bin` VAs with deterministic returns and argument/order tracing; the single direct ARM caller (`0x001a0900`) was not executed separately.
