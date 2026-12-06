# `0x0022d5c8` (`h18_0022d5c8_candidate` / `unite_func_0022d5c8`) Semantic Candidate

## Summary

- **Target span:** `0x0022d5c8..0x0022d944` (`892` bytes in `extracted/exefs/code.bin`)
- **Contract reference:** `docs/agent-work/h18-unite-extras-contract.md`
- **Candidate source:** `experiments/semantic_equivalence/h18_0022d5c8_candidate.cpp`
- **Entrypoint:** `extern "C" void h18_0022d5c8_candidate(void* work)` (1-argument AAPCS ARM ABI)
- **Compiled size (ARMv6K):** `1052` bytes `.text` + `0` bytes `.rodata` (vs. `892` bytes original)

## Implemented Behavior

1. **UI list & result-row reset:**
   - Clears `work->ui_list` (`+0x590`) via `shop_func_002339e8` (`0x002339E8`) and `&work->result_rows` (`+0x55C`) via `shop_func_002339ac` (`0x002339AC`), then resets `&work->list` (`+0x5A8`) via `unite_func_0022e490` (`0x0022E490`).
2. **Legion roster path (`work->list_mode == 1`, `+0x5A4`):**
   - Reads `base = camp_func_002a8a08()` (`0x002A8A08`) and walks `roster_count = base[0x910B]` indices `slot = (s8)base[0x90F0 + i]` (`>= 0`), skipping records where `camp_func_002cd2cc(base + 0x90 + slot * 0x604) != 0` (`0x002CD2CC`).
   - Looks up `Battle_GetTalkEntry(record->demon_id)` (`0x002B9364`), builds `UnitePickEntry` (`camp_func_0022e310(..., 1)`, `camp_func_0029d100(..., work->sort_mode, 0, work->completion >= 0x64 ? 1 : 0, 0)`), and appends via `unite_func_0022e2ec` (`0x0022E2EC`).
   - Sets `list->capacity = 0x18`, calls `unite_func_002338c4(work + 0x20, 0xA, (s16)list->count, 0, 1, 1)` (`0x002338C4`), sets `work->result_field_02d = 1`, scans demon IDs `1..0x4FF` (`Battle_GetTalkEntry`, `flags & 1`, `camp_func_0029ed08`), sets `work->completion = unite_func_003ad8c0(available, total)` (`0x003AD8C0`), and calls `AsdSound_GetTableEntry(0)` (`0x002C583C`).
3. **Compendium path (`work->list_mode != 1`):**
   - Scans demon IDs `1..0x4FF`, counts `available` (`flags & 1`), and appends owned entries (`camp_func_0029ed08(row->id) != 0`) with `camp_func_0022e310(..., 0)`, `camp_func_0029d100`, and `unite_func_0022e2ec`.
   - Sets `list->capacity = (s16)available`. If `list->count != 0`, reads `selector = camp_func_002a0fac() + 0xF` (`0x002A0FAC`), maps `raw & 0x7F` (`1->6, 2->4, 3->0x16, 7->0x18`, default writes `(raw & 0x80) | 1` and uses `6`), increments `sort_mode` if bit 7 is set, and calls `unite_func_0022e290(list, sort_mode)` (`0x0022E290`).
   - Calls `unite_func_002338c4(work + 0x20, 0xA, (s16)list->count, 0, 1, 1)`, sets `work->result_field_02d = 1`, sets `work->completion = unite_func_0022e244(list)` (`0x0022E244`), and calls `AsdSound_GetTableEntry(0)`.
4. **Common tail & contract note on `ui->vtable[2]`:**
   - Calls `ui->vtable[2](ui, work + 0x20)` (2 arguments: `r0 = ui`, `r1 = work + 0x20`; **note:** `unite_func_0022d5c8_Decompiled` in `src/camp/unite_extras.cpp:287-288` omitted the `ui` `this` pointer and passed only `work + 0x20`).
   - Sets `ui->flags |= 0x1000`, updates `work->result_rows` via `unite_func_00233804(rows, 0x1D, 0x40E, min(work->result_count, 10))` (`0x00233804`), sets `rows->enabled = 1`, and tail-calls `AsdSound_GetTableEntry(0)` (`0x002C583C`).

## Verification

- **Runner:** `tools/h18_0022d5c8_experiment.py` (Unicorn `UC_CPU_ARM_11MPCORE` differential harness against `extracted/exefs/code.bin` `[0x0022d5c8, 0x0022d944)` with 18 stubbed external/vtable callees).
- **Coverage:** `6/6` differential cases matched on full `work` SHA-256 (`0xA5B4` bytes), `ui_list->flags`, `config[0x0F]`, ordered callee/tail-call trace with exact argument arity, and `r4..r11` / `sp` ABI preservation.
- **Negative controls (`3/3` detected):**
  - `MUTANT_WRONG_LIST_CAPACITY`
  - `MUTANT_SKIP_HIGH_BIT_SORT`
  - `MUTANT_NO_CLAMP_ROWS`
- **Tests:** `tests/test_h18_0022d5c8_experiment.py` (`pytest tests/test_h18_0022d5c8_experiment.py -v`, 2/2 passed).
