# `func_0011d9fc` Semantic Candidate (`0x0011D9FC..0x0011F504`)

## Summary

- **Symbol**: `smt4::engine::func_0011d9fc` (`[0x0011D9FC, 0x0011F504)`, `6920` bytes in `extracted/exefs/code.bin`)
- **Candidate**: `experiments/semantic_equivalence/h18_0011d9fc_candidate.cpp` (`extern "C" void* h18_0011d9fc_candidate(const void* counts, void* owner)`)
- **Compiled ARMv6K size**: `1376` bytes (`0` external symbol relocations; indirect calls via `owner->vtable[2]` and `owner->vtable[3]`)
- **Runner**: `tools/h18_0011d9fc_experiment.py`
- **Tests**: `tests/test_h18_0011d9fc_experiment.py`

## Contract Coverage

Following `docs/agent-work/h18-event-runtime-contract.md`:
1. **Inline vector initialization**: All 15 `AsdPtrVector` slots start with `{owner, nullptr, nullptr, 0x40000000}`.
2. **`counts->active` gating**: When `counts->active == 0`, no array allocations are issued and all 15 vectors in the returned `EventResourceTable` retain `capacity = 0x40000000`.
3. **Out-of-order array construction**: When `counts->active != 0`, arrays are constructed in order `0, 1, 2, 3, 6, 7, 8, 9, 10, 4, 5, 11, 12, 13, 14` (`count * 4` bytes, alignment `0x20` via `owner->vtable[2]`) and capacity is masked with `0x3FFFFFFF`. Zero counts clear `capacity` to `0` without allocating.
4. **Partial array failure tolerance**: If an individual array allocation returns `nullptr`, construction continues with `begin = end = nullptr`.
5. **`0xF8`-byte table allocation and reverse teardown**: Allocates `0xF8` bytes (alignment `4`) via `owner->vtable[2]`, installs `vtable = 0x00420D30` and `owner`, and moves all 15 vectors. If the `0xF8` allocation returns `nullptr`, releases all non-null `arrays[i].begin` via `owner->vtable[3]` in reverse construction order (`14, 13, 12, 11, 5, 4, 10, 9, 8, 7, 6, 3, 2, 1, 0`) and returns `nullptr`.

## Offline Differential Verification

Executed in Unicorn `UC_CPU_ARM_11MPCORE` against pinned `extracted/exefs/code.bin`:

- **Differential Cases (`9/9` passed)**:
  - `inactive_zero_counts`: `active=0`, all counts `0` -> `1` alloc (`0xF8`), `0` releases, exact `EventResourceTable` match.
  - `inactive_nonzero_counts`: `active=0`, all 15 counts non-zero -> `1` alloc (`0xF8`), `0` releases, `0x40000000` inline capacities preserved.
  - `active_all_zero_counts`: `active=1`, all counts `0` -> `1` alloc (`0xF8`), `0` releases, `capacity = 0` for all 15 slots.
  - `active_mixed_counts_order`: `active=1`, mixed zero/non-zero counts -> `10` allocs in exact construction order, exact table layout.
  - `active_full_15_arrays`: `active=1`, all 15 counts non-zero -> `16` allocs (`15` arrays + `0xF8` table), exact table layout.
  - `capacity_mask_high_bits`: `active=1`, counts with `0xC0000000`/`0x80000000`/`0x40000000` tag bits -> `capacity = count & 0x3FFFFFFF`, `size = (count * 4) & 0xFFFFFFFF`.
  - `partial_array_alloc_null_continues`: `active=1`, 3rd alloc (`index=2`) returns `nullptr` -> `16` allocs still issued, table returned with `begin=end=0` in that slot.
  - `table_alloc_fail_reverse_teardown`: `active=1`, `0xF8` alloc fails -> returns `nullptr` and calls `vtable[3]` `15` times in exact reverse construction order.
  - `table_alloc_fail_inactive_no_release`: `active=0`, `0xF8` alloc fails -> returns `nullptr` with `0` release calls.
- **ABI Preservation**: Verified `sp` and `r4..r11` preserved across all 9 cases for both original and candidate.
- **Compiled Mutant Negative Controls (`4/4` detected)**:
  - `mutant_wrong_array_order` (`1376` B): detected via call log and table memory mismatch.
  - `mutant_unmasked_capacity` (`1316` B): detected via `EventResourceTable` capacity field mismatch.
  - `mutant_forward_release_on_fail` (`1364` B): detected via release order mismatch on `0xF8` alloc failure.
  - `mutant_ignore_active_gate` (`1364` B): detected via unexpected array allocations when `active=0`.

## Test Results

- `python -m pytest tests/test_h18_0011d9fc_experiment.py -v`: `3 passed` (`test_h18_0011d9fc_differential_and_controls`, `test_h18_0011d9fc_cli_output_and_overwrite`, `test_h18_0011d9fc_cli_help`).
- `python tools/h18_0011d9fc_experiment.py --overwrite`: `passed=True compiled_size=1376B orig_size=6920B cases=9 controls=4`.
