# H18 Candidate: `Camp_Init` (`0x0028a688`)

## Summary
- **Target:** `Camp_Init` (`0x0028a688`, `1284` bytes, ARM32)
- **Candidate:** `experiments/semantic_equivalence/h18_0028a688_candidate.cpp` (`h18_0028a688_candidate`, compiled size `1444` bytes under `compile_tu_armv6k` `-O2`)
- **Runner:** `tools/h18_0028a688_experiment.py`
- **Tests:** `tests/test_h18_0028a688_experiment.py`

## Reconstructed Behavior
1. **Workspace allocation & zeroing:** Checks `g_CampWork` (`0x0043DA90`); if null, allocates `0x25C4` bytes via `engine_func_002c4b84(0x100, 0x100, 0, 0x25C4, 1)` and stores the pointer in `g_CampWork`, then zeroes `0x25C4` bytes via `engine_func_002c4b30`.
2. **Global state & tasks:** Calls `camp_func_003eb280(0x00493784)` and `CommonBg_func_00289b4c()`. Creates `"TMD CALC"` (`engine_func_002c5978`, prio `2`, `Camp_SubModeProcess`) -> `work + 0x00`, and draw tasks `"Camp DrawUpLeft"` (`0x7A`), `"Camp DrawUpRight"` (`0xD8`), and `"TMD DDRAW"` (`0xE7`) -> `work + 0x08` via `camp_func_002c4c00`. Initializes `work[0xAC] = 0`, `work[0xAD] = 3`, `0x00493784[0x0A] = 0`, `0x0049F91C[0x34] = 0`.
3. **Sprite group & UI setup:** Calls `camp_func_002976a4()`, `ButtonHelp_Init()`, `camp_func_002d65fc(0)`, initializes sprite group `work + 0x628` (`camp_func_002c3344`, `camp_func_002c32f8`), registers sprites at `work + 0x648`, `0x6D4`, `0x760`, `0x7EC`, `0x878`, 8 slots at `0x904 + i * 0x8C`, and `0xD64` with `camp_func_002bdb2c(..., 0x1D, ..., 0xC9, 1.0f)` + `camp_func_002bdac0` / `camp_func_002bf030`, and sets `work[0x98] = 1`.
4. **Demon list & PartyPanel setup:** Calls `camp_func_00298d74()`, `camp_func_002c4450(work + 0xDF0, 0x4A, -1)`, `camp_func_002a8a08()`, `camp_func_0026a62c(0xB..0xD)`, `camp_func_00262f6c()`, filters IDs `0x79F..0x802` via `camp_func_00262edc` and `camp_func_002890d0` into `work + 0x1DB4`, calls `camp_func_0026ace0()` + `camp_func_0029fae8(work + 0x240, ..., 0xB, 1, 1, 1)`, `camp_func_002831f0(0xA)`, `engine_func_0029a03c(0x11..0x17)`, `PartyPanel_DrawAndCalc(1)`, and tail-calls `Camp_Calc(1, 0, -1)`.

## Validation
- **Differential runner:** `python tools/h18_0028a688_experiment.py`
  - `passed=True`, `compiled_size=1444B`, `orig_size=1284B`
  - `cases=3`: `cold_alloc_even_ids`, `warm_prealloc_all_ids`, `warm_prealloc_no_ids` — all passed `work_match`, `calls_match`, `tail_match` (`Camp_Calc(1, 0, 0xFFFFFFFF)`), and `abi_preserved` (`r4..r11`, `sp`, `lr`).
  - `controls=3`: `mutant_wrong_tail_args`, `mutant_skip_zeroing`, `mutant_wrong_flag_byte` — all detected.
- **Pytest:** `python -m pytest -v tests/test_h18_0028a688_experiment.py` — `4 passed`.
