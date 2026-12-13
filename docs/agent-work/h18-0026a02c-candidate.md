# H18 Semantic Candidate: `UIQuest_func_0026a02c` (`0x0026A02C`)

## Scope and Artifacts

- Candidate C++: `experiments/semantic_equivalence/h18_0026a02c_candidate.cpp` (`h18_0026a02c_candidate`)
- Differential runner: `tools/h18_0026a02c_experiment.py`
- Tests: `tests/test_h18_0026a02c_experiment.py`

## Contract Summary

- **Original range:** `[0x0026A02C, 0x0026A5B0)` (`1,412` B in `code.bin`).
- **ABI:** `void UIQuest_func_0026a02c()` (`0` args; `r0` is clobbered). Preserves `r4-r11`, `d8-d9`, and `sp`.
- **Behavior:**
  1. Lazy-allocates `0x9FC`-byte `UIQuestWork` into `g_UIQuestWork` (`0x0043DD50`) via `AsdMem_Alloc(0x100, 0x100, 0, 0x9FC, 1)` when `nullptr`, then zeroes it via `AsdMem_Zero`.
  2. Registers `"UIQuest Calc"` (`0x001955BC`), `"UIQuest UDrawLeft"` (`0x7D`, `0x001AD8EC`), `"UIQuest UDrawRight"` (`0xDB`, `0x001AD8EC`), and `"UIQuest DDraw"` (`0xE6`, `0x001DDB74`).
  3. Calls `QuestUi_SetVisible(0)`, loads `"event/quest/QuestSys.mbm"` and `"event/quest/QuestScr.bf"`, creates `scrScriptProcess_func_002972f8(script_bf, msg_mbm)`, zeroes `field_982` / `field_984`, loads texture group `0x29` row `0` and slot `0x34`, and calls `QuestUi_Reset()`.
  4. Sweeps quest IDs `0..0x18F` twice (first for `QuestFlag_Get7 != 0`, second for `QuestFlag_Get7 == 0`), calling `QuestFlags_Clear60` when `QuestStatus_Get(i, 2) != 0` and `(QuestFlag_Get20(i) != 0 || QuestFlag_Get40(i) != 0)`.
  5. Initializes `layout` (`+0x14`), binds the 4 layout tables (`0x00402E54..0x00402F2C`), configures sprites `0..9` (`0x8C` stride at `+0x34`, including sprite `6` `+0x3A = 2` and `UiAnimSprite_SetPos(..., 0, 0x78)`), and shifts `draw_up_left = nullptr`, `draw_up_right = old_left`, `field_010 = 0`.

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_0026a02c_experiment.py`
- `python tools/h18_0026a02c_experiment.py --output build/agent-work/h18-0026a02c/self --overwrite`

## Limitations

- All 25 extern callees are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/VFP/string tracing in the offline Unicorn harness.
