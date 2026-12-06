# `0x00124F0C` (`func_00124f0c`) Candidate Verification

## Candidate Summary

- **Source:** [experiments/semantic_equivalence/h18_00124f0c_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_00124f0c_candidate.cpp)
- **Promoted TU:** [src/engine/leaf_batch45_a.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/src/engine/leaf_batch45_a.cpp) (`func_00124f0c` promoted from naked `.hword` block to C++, preserving `ui_func_00124c48` and all neighbors)
- **Runner:** [tools/h18_00124f0c_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_00124f0c_experiment.py)
- **Tests:** [tests/test_h18_00124f0c_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_00124f0c_experiment.py)
- **Contract:** [docs/agent-work/h18-00124f0c-contract.md](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/docs/agent-work/h18-00124f0c-contract.md)

## Compiled Size & ABI

- **Compiled ARMv6K size:** `144` bytes (with `#pragma clang loop unroll(disable)`, including the `0x0043DA2C` literal-pool word; verified in both `h18_00124f0c_candidate.cpp` and promoted `src/engine/leaf_batch45_a.cpp`).
- **Pinned `0x00124F0C..0x00124FA7` slot size:** `156` bytes (`fits_slot: true`, `-12` bytes under the in-place slot).
- **ABI & side effects:** Preserves `r4..r11` and `sp` across all cases; performs zero non-stack memory writes.

## Offline Differential & Caller Composition Results

Executed `python tools/h18_00124f0c_experiment.py --overwrite` and `pytest tests/test_h18_00124f0c_experiment.py -v`:

- **Leaf differential (`func_00124f0c` vs `0x00124F0C..0x00124FA7`):** `260` / `260` cases passed (`0` failures):
  - Null `*(0x0043DA2C) == 0` across all `code` classes (`0, 1, 2, 3, 4, 5, 6, 8, 9, 0xFF, 0x100, 0x104, 0x80000004, 0xFFFFFFFF`).
  - All 6 slot positions (`0..5`) with `active = 0` and `active = 1` across all `code` classes.
  - Alias rules (`slot_code == 8` with `code == 4`/`8`/`3`, `slot_code == 9` with `code == 3`/`9`/`4`) across all 6 slots.
  - Inactive-then-active shadowing across slots `0..4` followed by active alias in slot `5`.
  - Short-circuit read verification:
    - Unmapped guard page at `ptr + 0x4B8..0x4BD` (`ptr = 0x20001B48`) with non-matching slots completed without faulting.
    - Inactive slot `0` before active slot `1` read only `active[0]` and `active[1]` (`[0, 1]`), matching the original.
- **Caller composition (`camp_func_002c1830` at `0x002C1830`, mode `2`):** `60` / `60` cases passed (`0` failures) across `id` `0..11` and 5 scenarios (`null_ptr`, `all_active`, `alias_8_9_active`, `inactive_codes`, `helper_nonzero_early_return`), verifying tail-branch `0x002C19E4 -> 0x00124F0C` for `id` in `{0, 1, 7, 8, 9, 10}` and non-tail-branch paths for `{2..6, 11}`.
- **Negative controls (compiled ARMv6K mutants):** `3` / `3` detected:
  - `missing_alias_8_to_4`: `original_r0=1`, `mutant_r0=0` (`detected: true`)
  - `missing_alias_9_to_3`: `original_r0=1`, `mutant_r0=0` (`detected: true`)
  - `wrong_active_offset` (`+0x4B9` instead of `+0x4B8`): `original_r0=1`, `mutant_r0=0` (`detected: true`)
- **Pytest:** `2 passed in 12.77s` (`test_h18_00124f0c_arm_differential_and_caller`, `test_h18_00124f0c_cli_help_and_existing_dir`).
