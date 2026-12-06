# H18 `btlUI_DrawNumber` Split (`0x0020F35C..0x0020F484`) Candidate Report

Date: 2026-12-06  
Owner: `0020f35c-impl`  
Source Contract: `docs/agent-work/h18-btl-ui-contract.md` (Section 2.1)

---

## 1. Deliverables

- C++ candidate & mutants: `experiments/semantic_equivalence/h18_0020f35c_candidate.cpp`
- Offline Unicorn ARMv6K differential runner: `tools/h18_0020f35c_experiment.py`
- Pytest suite: `tests/test_h18_0020f35c_experiment.py`

---

## 2. Compiled Sizes vs Pinned `code.bin`

| Function | Original Address | Original Size | Compiled Size | Notes |
| --- | --- | --- | --- | --- |
| `btlTalk_Dtor` | `0x0020F35C` | 160 B | 176 B | Cleans up `g_pBtlTalkBuffer` (`0x00439B58`) sub-fields `+0x08`, `+0x10`, `+0x0C`, `+0x14`, frees buffer, zeroes global, tail-calls `battle_func_002c45b8(work->talk_task, 0)`. |
| `btlUI_DrawNumber_impl` | `0x0020F3FC` | 136 B | 240 B | Checks `g_BtlUIManager.buffer` (`0x00439C88 + 0x20`), counts 9 ready slots via `ui_func_002a63f8` (`0x14` x5 + `0x15` x4), calls `ui_func_00224e7c(buf, 0)` iff `ready >= 9`, returns `0`. |

---

## 3. Differential Validation & Negative Controls

Ran `python tools/h18_0020f35c_experiment.py --overwrite` and `pytest -p no:faulthandler -v tests/test_h18_0020f35c_experiment.py`:

- **8/8 differential cases passed** (`ret_match`, `memory_match`, `calls_match`, `abi_preserved` for `r4..r11` and `sp`):
  - `dtor_null_buffer`
  - `dtor_all_fields_nonnull`
  - `dtor_partial_fields_08_10_only`
  - `dtor_all_fields_null`
  - `draw_null_buffer`
  - `draw_all_9_ready`
  - `draw_8_of_9_ready_negative_boundary`
  - `draw_0_of_9_ready`
- **4/4 compiled mutant negative controls detected**:
  - `btlTalk_Dtor_mutant_skip_null_clear` (detected via `memory_match == False`)
  - `btlTalk_Dtor_mutant_wrong_tail_arg` (detected via `calls_match == False`)
  - `btlUI_DrawNumber_impl_mutant_wrong_threshold` (detected via `calls_match == False`)
  - `btlUI_DrawNumber_impl_mutant_wrong_pass` (detected via `calls_match == False`)
- **3/3 pytest tests passed** (`test_h18_0020f35c_differential_and_controls`, `test_h18_0020f35c_cli_output_and_overwrite`, `test_h18_0020f35c_cli_help`).
