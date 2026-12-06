# H18 Candidate Report: `battle_func_002553ec` (`0x002553EC`)

## Summary
- **Target:** `battle_func_002553ec` (`0x002553EC..0x00256020`, `3,124 B`)
- **Candidate:** `h18_002553ec_candidate` in `experiments/semantic_equivalence/h18_002553ec_candidate.cpp`
- **Compiled ARMv6K size:** `2,780 B` (`.rodata`: `0 B`) under `compile_tu_armv6k` (`-mfloat-abi=hard`)
- **Runner:** `tools/h18_002553ec_experiment.py`
- **Tests:** `tests/test_h18_002553ec_experiment.py`

## Contract & `#if 0` Draft Fixes Verified
1. **Softfp stack/VFP ABI under `-mfloat-abi=hard`:**
   - `arg7` and `arg8` are `s32` (converted to `f32` via `vcvt.f32.s32`), and `arg23_bits` is `u32` passed on the stack and forwarded as `u32 f_bits` to `battle_func_00226a60`.
2. **Missing `ui_base` first argument:**
   - `ui_func_00282b94(ui, attack->id_62)`, `ui_func_0027dca0(ui2, unit->id_62)`, and `ui_func_0027dd20(ui3, unit)`.
3. **Additional `#if 0` draft bugs caught by differential execution against `code.bin`:**
   - `g_BattleEffectRows_439960 + static_cast<u32>(arg12)` (not `* 3u`, because `sizeof(BattleEffectRowView) == 0x0C`).
   - `arg9 != 0` second `NewAction` (`kind = 8`) uses `position + 1` (`static_cast<s16>(position + 1)`).
   - `battle_func_00250800(0, 0, 0x010001A0u, 0, 1, 0, 0)` passes `0` as the second argument (not `1`).
   - `final_entry` `arg4 >= 0 && arg5 >= 0` `kind = 0x1C` passes `0` as `stack_word` (not `arg4`), and `battle_func_00226a60` passes `arg5` as its 6th argument (not `arg14`).
   - `a3 == 1` / `a3 == 2` `kind = 7` sets `action->record = attack` (not `actor`).

## Differential Validation
- **6 scenarios:** `early_exit_id_ge_0x6d`, `arg11_override`, `arg9_allow_emit_false`, `aoe_shuffle_arg12_0`, `aoe_shuffle_arg12_9`, `aoe_shuffle_arg12_5_dedup`.
- **Checks:** `r0 == 1`, `r4..r11` and `d8..d15` preservation, `sp` / `pc` restoration, full 17-callee trace (including Thumb `camp_func_002b7f08` at `0x002B7F0A`), `BattleAction` memory records, `unit_flags_f8`, `script_latched`, `global_3028`, and `ui_counter`.
- **Negative controls (4/4 detected):** `wrong_return_zero`, `wrong_a3_record_actor`, `wrong_arg7_arg8_no_float_div`, `wrong_ui_table_field_24`.
- **Limitations:** All 17 external callees are stubbed at their `code.bin` VAs, and the 4 pinned globals (`0x00434290`, `0x0043427C`, `0x00435D18`, `0x00439960`) are populated in Unicorn memory.
