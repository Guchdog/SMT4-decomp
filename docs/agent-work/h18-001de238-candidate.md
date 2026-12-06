# H18 Candidate: `Unite_DrawAndCalc` (`0x001DE238`)

## Summary

- **Target**: `smt4::camp::Unite_DrawAndCalc(void*)` (`0x001DE238`–`0x001DF5D4`, `5020` bytes)
- **Contract**: [h18-unite-contract.md](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/docs/agent-work/h18-unite-contract.md)
- **Candidate**: `extern "C" void h18_001de238_candidate(void* work_ptr)` in [h18_001de238_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_001de238_candidate.cpp)
- **Compiled ARMv6K size**: `4476` bytes (`0` unresolved relocations)
- **Differential runner**: [h18_001de238_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_001de238_experiment.py)
- **Tests**: [test_h18_001de238_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_001de238_experiment.py)

## Implementation Notes

- Reconstructs the worker-thread loop (`*(volatile u8*)(work + 0x95E0) == 0`), active-mode gating (`mode` in `{2, 5, 6}` and `*(volatile u8*)(work + 0x9450) != 0`), calculator filter configuration (`mode == 5` and `mode == 2`), all three fusion enumeration branches (Branch A party/stock pairs, Branch B fixed slot-0 + compendium scan, Branch C compendium query + pair scan), post-enumeration talk-level compaction and `qsort` (`0x002B7F0B` Thumb), top-3 result extraction for `mode == 2`, unique result ID extraction (`work + 0x6278`), UI panel updates, secondary `qsort` (`1`, `2`, `0x31`, `3` ascending/descending), and `mode == 5` completion status (`work + 0x9460`).
- **Disassembly verification finding**: In `extracted/exefs/code.bin`, `camp_func_002b7f08` (`qsort`) actually enters at `0x002B7F0A` (`blx #0x2b7f0a`, Thumb `0x002B7F0B`); `0x002B7F08` is the `pop {r4-r7, pc}` epilogue of the preceding function.

## Verification

- **Offline Unicorn ARMv6K (`UC_CPU_ARM_11MPCORE`) differential cases (7/7 passed)**:
  - `immediate_exit` (`*(work + 0x95E0) = 1`)
  - `sleep_then_exit_inactive_mode` (`mode = 1`, sleeps then exits)
  - `sleep_then_exit_pending_zero` (`mode = 5`, `search_pending = 0`, sleeps then exits)
  - `active_mode5_branch_a_sort1_asc` (Branch A, mode 5 filter setup, sort 1 asc, `work + 0x9460` status)
  - `active_mode2_branch_a_talk_top3` (Branch A, mode 2 talk-level compaction, `0x002DCF34` sort, top-3 extraction into `work + 0x9438`)
  - `active_mode5_branch_b_fixed_slot0` (Branch B, fixed slot 0, `filter[0x17] > 0`, sort 2 desc)
  - `active_mode6_branch_c_compendium_sort31` (Branch C, compendium query, sort `0x31` asc)
  - All cases verify `r4..r11`, `sp`, `pc` ABI preservation, exact callee call sequence/arguments, and identical `UniteWork` + `Calc` memory.
- **Compiled mutant negative controls (3/3 detected)**:
  - `mutant_wrong_mode5_status` (detected via `UniteWork` memory mismatch)
  - `mutant_wrong_qsort_comparator` (detected via callee log mismatch)
  - `mutant_wrong_branch_a_flag` (detected via callee log mismatch)

## Limitations

- All 33 external callees are stubbed in the Unicorn harness; real callee side effects, thread contention, and emulator runtime execution are outside scope.
- `Unite_DrawAndCalc` has 0 direct `bl` callers (thread entry passed by pointer in `Unite_Setup` at `0x001F3390`).
