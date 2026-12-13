# `Ui_QuestCenterListRender` (`0x0021243C`) Semantic Candidate

## Overview

- **Target**: `Ui_QuestCenterListRender` (`[0x0021243C, 0x00213AF8)`, 5820 B in `code.bin`).
- **Candidate**: `experiments/semantic_equivalence/h18_0021243c_candidate.cpp` (`extern "C" s32 h18_0021243c_candidate()`).
- **Runner**: `tools/h18_0021243c_experiment.py`.
- **Tests**: `tests/test_h18_0021243c_experiment.py`.

## Recovered Contract & ABI

- **Signature**: `s32 Ui_QuestCenterListRender()` — ignores incoming `r0`/`r1`, loads `work` from `*(const u8**)0x0043DCF0`, and returns `0` in `r0` at both epilogues (`0x002124D4` and `0x00213ACC`).
- **Early-return gates**:
  - `work == nullptr`
  - `state_1c == 0x17 && field_18 > 4`
  - `state_1c == 0x0B`
  - `state_1c == 0x0D && field_24 != 8`
  - `(*(s16*)(work + 0x2E8) == 8 || == 7) && *(s8*)(work + 0x322) != 0`
- **Render-state management**:
  - Begins GPU pass via `ui_func_002c3ba8(*g_0044EA00)`, pushes `ui_func_002c5f7c(1, 0)` onto `RenderStateSlot` at `+0x124C` (invoking `slot->callback` via indirect `blx` when `dirty_flag != 0` or value changes), and pops/ends via `ui_func_002c1b64` / `ui_func_002c1abc`.
  - Updates `RenderStateSlot` at `+0x12AC` with `battle_func_002c5fa4(6, 1, 0)` and `battle_func_002c5fa4(6, 7, 0)` across blend passes.
- **Two rendering paths (`*(u8*)(work + 0x42)`)**:
  - `flag_42 != 0`: Direct draw path (`func_002bf558(2, 0x19, 3, ...)`, 4 header entries + `quest_total` list entries via `ui_func_0025165c`), followed by `draw_selection_markers_direct` (`ui_func_002513bc`) when `func_002523c0(*(u32*)(work + 0x6C8)) == 0`.
  - `flag_42 == 0`: 5-layer batched rendering (`ui_func_00251fd8` + `ui_func_0025165c`) for 4 header entries and up to 12 paged list entries (`field_2c * 12`, clamped to 24 and `quest_total`), panel sprites (`0x1E..0x23`, `0x28`), page counters formatted with Thumb `ui_func_002be7fc` (called at interworking address `0x002BE7FDu`) and drawn via `engine_func_002be16c`, pagination arrows (`0x24..0x27` when `field_30 > 1`), and `draw_selection_markers_indirect` (`ui_func_00251504`).
- **Fade overlay (`state_1c == 0x0E`)**:
  - Computes ramp/fade alpha (`t * 0.075f` for `t < 8`, `0.6f` for `8 <= t < 32`, `max(0.0f, 0.6f - (t - 32) * 0.075f)` for `t >= 32`), calls `ui_func_002c1d3c(*g_0044EA00, 0)` and `ui_func_002c0b1c(col, col, col, col, 0.0f, 0.0f, 320.0f, 240.0f, 0.0f)`, and draws `work + 0x554` / `work + 0x5E0` via `func_0029a504` when `t > 8`.

## Verification

- `python tools/h18_0021243c_experiment.py --output build/agent-work/h18-0021243c/self --overwrite` -> `passed: true` (15/15 direct Unicorn ARMv6K differential cases + 5/5 compiled negative-control mutants detected).
- `python -m pytest -p no:faulthandler -q tests/test_h18_0021243c_experiment.py` -> all tests passed.
