# H18 `0x0024246c` (`EffectEditor_func_0024246c`) Semantic Candidate

## Summary

- **Target:** `EffectEditor_func_0024246c` at `0x0024246c..0x00242964` (1,272 B) in `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`).
- **Candidate:** [`h18_0024246c_candidate`](../../experiments/semantic_equivalence/h18_0024246c_candidate.cpp) (ARMv6K compiled size: 1,420 B, `.rodata`: 6 B for `"%-14s"`).
- **Runner:** [`tools/h18_0024246c_experiment.py`](../../tools/h18_0024246c_experiment.py).
- **Tests:** [`tests/test_h18_0024246c_experiment.py`](../../tests/test_h18_0024246c_experiment.py).

## Contract & Implementation Details

1. **Pinned Globals:**
   - `g_EffectEditor` at `0x0044EA80`
   - `g_EffectEditorCursor` at `0x0044F858`
   - `g_EffectEditorList` at `0x0044F8C8`
   - `kEditorDrawDesc` (`0x80`-byte live draw descriptor) at `0x004D8CA0`
2. **ARM-to-Thumb Interworking:**
   - `UiText_Format` (`0x002BE7FC`) is a Thumb routine; the candidate invokes `0x002BE7FD` (`| 1`) so `blx` switches to Thumb state, verified by checking CPSR `T` bit (`0x20`) in the Unicorn hook.
3. **Extern Callees (23 targets):**
   - `AsdWork_Alloc` (`0x002C34A4`), `AsdMem_Free` (`0x002C4360`), `AsdMem_Copy` (`0x002C5FF4`), `AsdMem_CopyLarge` (`0x002BCF58`), `AsdString_Strcpy` (`0x002BF86C`), `UiText_Format` (`0x002BE7FD`), `AsdUiObject_CreateAndReset` (`0x0024DFA4`), `AsdUiObject_Update` (`0x0024DF5C`), `UiInput_Trigger2` (`0x002BFFBC`), `UiInput_Reset` (`0x0024DF94`), `AsdDrawDesc_Init` (`0x002A3FF8`), `EffParts_LoadElement` (`0x0019DA14`), `AsdRes_ResolveOffset` (`0x0024C60C`), `EffParts_CreateById` (`0x00192168`), `EffParts_SetData` (`0x0024972C`), `EffParts_SetRow` (`0x001E192C`), `EffParts_SetValue` (`0x0025CC14`), `EffParts_WrapElement` (`0x002C79C8`), `AsdPart_Wrap` (`0x0024FE64`), `AsdPart_Update3` (`0x00250440`), `AsdParts_Count` (`0x00246A74`), `AsdPart_Close` (`0x00262BD4`), `AsdPart_Release` (`0x00262C1C`).

## Verification

- **Offline Unicorn ARMv6K Differential Runner:** 10/10 cases passed (`empty_count_zero`, `b_pressed_element_gt_15`, `b_pressed_create_with_row_clamped`, `b_pressed_create_no_data_no_row`, `idle_preview_selection_changed`, `idle_preview_selection_unchanged`, `idle_inactive_closes_work_part`, plus 3 randomized cases), matching `r0`, `r4..r11`, `sp`, `pc`, Thumb `T` bit, 23-callee trace, and all pinned global/descriptor/track/slot-owner memory.
- **Negative Controls:** 4/4 compiled mutants detected (`wrong_b_return_code`, `wrong_cursor_addr`, `wrong_draw_desc_addr`, `wrong_idle_return_code`).
- **Limitations:** All 23 extern callees are stubbed deterministically at their `code.bin` VAs; the 12 tail-call `b` callers (`0x00327a40..0x00329378`) forward `r0/r1/r2` directly and consume `r0`.
