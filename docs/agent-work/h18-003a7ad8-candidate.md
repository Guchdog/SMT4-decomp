# `0x003a7ad8` (`h18_003a7ad8_candidate` / `bibleDevil_func_003a7ad8`) Semantic Candidate

## Summary

- **Target span:** `0x003a7ad8..0x003a7d74` (`668` bytes in `extracted/exefs/code.bin`)
- **Contract reference:** `docs/agent-work/h18-unite-extras-contract.md`
- **Candidate source:** `experiments/semantic_equivalence/h18_003a7ad8_candidate.cpp`
- **Entrypoint:** `extern "C" void h18_003a7ad8_candidate(void* work)` (1-argument AAPCS ARM ABI)
- **Compiled size (ARMv6K):** `680` bytes `.text` + `49` bytes `.rodata` (vs. `668` bytes original)

## Implemented Behavior

1. **Work initialization & vtable setup:**
   - Initializes `work->sort_mode = 1` (`+0x5A5`), `work->completion = 0` (`+0x94`), `work->field_a5b2 = -1` (`+0xA5B2`), `work->field_a5b0 = 0` (`+0xA5B0`).
   - Calls `unite_func_0022e490(&work->list)` (`0x0022E490`), `work->vtable[8](work)` (`+0x20`), and `camp_func_0029e01c(2)` (`0x0029E01C`).
2. **Manager handle & task registration:**
   - Allocates 4-byte handle via `AsdMem_Alloc(0x100, 0x100, 0, 4, 1)` (`0x002C4B84`), stores it in `g_BibleDevilManager.work_handle` (`0x0043D9C8`), and sets `handle[0] = work`.
   - Registers `work->calc_task` (`AsdTask_CreateCalc` `"BIBLE DEVIL CALC"`, `0x002C5978`), `work->draw_up_task` (`AsdTask_CreateDraw` `"BIBLE DEVIL UP"`, `0x002C4C00`), and `work->draw_down_task` (`AsdTask_CreateDraw` `"BIBLE DEVIL DOWN"`, `0x002C4C00`).
3. **UI list & selection marking:**
   - Initializes rect `work + 0xC8` (`0x00232800`), allocates `0x68`-byte `UniteUiList` (`0x002C23F8`), constructs with `0x002333BC`, overwrites vtable to `0x0042207C`, stores in `work->ui_list` (`+0x590`), and sets `ui_list[+0x64] = work + 0xC8`.
   - Calls `unite_func_0022d5c8(work)` (`0x0022D5C8`), `unite_func_003aad60(work->selected_ids)` (`0x003AAD60`), and `unite_func_0022df7c(work->selected_ids, 0)` (`0x0022DF7C`).
   - Marks non-zero `work->list.entries[i].demon_id` values for `0 <= i < unite_func_002338ac(work + 0x20)` via `0x0022DF7C`.
4. **Result rows, manager state & tail call:**
   - Calls `unite_func_00233600(work + 0xDC)` (`0x00233600`), `unite_func_00233804(&work->result_rows, 0x1D, 0x40E, min(work->result_count, 10))` (`0x00233804`), sets `work->result_rows.enabled = 1` (`+0x56C`).
   - Calls `camp_func_0029f10c(0, 0x323232FF)` (`0x0029F10C`), clears `work->field_014 = 0` and `work->field_018 = 0`, calls `unite_func_002e32c8()` (`0x002E32C8`), sets `g_BibleDevilManager.field_04 = -1`, and tail-calls `camp_func_0022d33c(work)` (`0x0022D33C`).

## Verification

- **Runner:** `tools/h18_003a7ad8_experiment.py` (Unicorn `UC_CPU_ARM_11MPCORE` differential harness against `extracted/exefs/code.bin` `[0x003a7ad8, 0x003a7d74)` with 18 stubbed external/vtable callees).
- **Coverage:** `7/7` differential cases matched on full `work` SHA-256 (`0xA5B4` bytes), `handle[0]`, `ui_list`, `g_BibleDevilManager` (`0x0043D9C8`), ordered callee/tail-call trace with exact argument arity and task-name string parity, and `r4..r11` / `sp` ABI preservation.
- **Negative controls (`3/3` detected):**
  - `MUTANT_WRONG_SORT_MODE`
  - `MUTANT_SKIP_LOOP_MARK`
  - `MUTANT_NO_CLAMP_ROWS`
- **Tests:** `tests/test_h18_003a7ad8_experiment.py` (`pytest tests/test_h18_003a7ad8_experiment.py -v`, 2/2 passed).
