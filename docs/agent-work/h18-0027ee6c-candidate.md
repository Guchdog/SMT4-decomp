# H18 Candidate: `mapDepart_func_0027ee6c` (`0x0027EE6C..0x0027F094`)

## Summary

- **Target:** `mapDepart_func_0027ee6c` (`0x0027EE6C..0x0027F094`, 552 B)
- **Candidate:** `experiments/semantic_equivalence/h18_0027ee6c_candidate.cpp` (`h18_0027ee6c_candidate`)
- **Runner:** `tools/h18_0027ee6c_experiment.py`
- **Tests:** `tests/test_h18_0027ee6c_experiment.py`

## Contract & Semantic Notes

1. Allocates `0x80` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x80, 1)` (`0x002C4B84`) and stores the pointer to `g_MapDepartWork` (`0x004475B8`).
2. Obtains `engine = UiEngine_GetContext()` (`0x002C2B1C`).
3. Handles `request == nullptr` by calling `engine_func_0025c374(work, 1)` (`0x0025C374`).
4. When `request != nullptr`, dispatches on `request->mode`:
   - `mode == 0`: `engine_func_0025c374(work, 1)`, `work->field_00c = 0`, `work->field_010 = request->field_04`, `*(u32*)(engine + 0x24) = request->field_04`.
   - `mode == 1`: `engine_func_0025c374(work, 0)`, `work->field_00c = 1`, `work->field_014 = request->field_08`.
   - `mode == 2`: `engine_func_0025c374(work, 0)`, `work->field_00c = 2`, `work->field_014 = request->field_08`.
   - `default`: skips `engine_func_0025c374` and field/tail copies.
5. For `request->mode <= 2` when `*(const s32*)0x0049F91C >= 0x64` (signed comparison), copies `request->field_10..field_1c` into `work->field_048..field_054`.
6. Sets `work->field_008 = 0`, creates `"DEPART C"` calc task (`0x002C5978`, args `(2, 0, 0, 0x001E5448, 0x002CA030, 0)`) stored into `work->calc_task`, then creates `"SEARCH3D"` (`0x6F`, `0x002CA650`, `0x002F4AE8`, `0`, `work->calc_task`) and `"SEARCH2D"` (`0x73`, `0x002CA048`, `0x002F4AE4`, `0`, `work->calc_task`) draw tasks (`0x002C4C00`).
