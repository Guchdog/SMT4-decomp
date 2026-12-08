# H18 `func_003b11a8` Semantic Candidate (`0x003B11A8..0x003B236C`)

## Summary

- **Target:** `func_003b11a8` (`0x003B11A8..0x003B236C`, 4,548 B in `extracted/exefs/code.bin`)
- **Candidate:** `extern "C" u32 h18_003b11a8_candidate(void* raw_state, u32 index, void* raw_cursor, u32 end)` in `experiments/semantic_equivalence/h18_003b11a8_candidate.cpp`
- **Compiled ARMv6K size:** 2,728 B bundled `.text` (1,588 B entry `h18_003b11a8_candidate` + 2 internal helpers `CreateChildRecord` and `EraseAndRebalanceKeyTreeNode`, 0 B `.rodata`)
- **Differential runner:** `tools/h18_003b11a8_experiment.py` (18/18 cases passed, 3/3 compiled mutant negative controls detected)
- **Pytest suite:** `tests/test_h18_003b11a8_experiment.py` (4/4 passed)

## Contract & Draft Discrepancies Resolved

In addition to the two discrepancies noted in `docs/agent-work/h18-runtime-blocks-contract.md` (`CreateChildRecord` stack temporaries for `func_003fca6c` and the `0x003B1F94..0x003B22EC` RB-tree erase/rebalance block), differential execution against `0x003B11A8..0x003B236C` uncovered four further differences in the `src/engine/runtime_blocks.cpp` `#if 0` draft:

1. **`func_003b01bc` key argument in `CreateChildRecord`:** At `0x003B16A4..0x003B16B0`, `CreateChildRecord` passes the decoded LEB128 `key` (`[sp, #0x1c]`) to `func_003b01bc(&allocator_copy, key, record)`, not `*(parent_payload + 0x14)` (which is only passed to `func_003af524` and stored at `record + 0x14`).
2. **Variant cleanup on `key_tree` node allocation failure:** When `AllocateTreeNode` (`0x24` bytes) returns `nullptr` at `0x003B1390`, `0x003B1400..0x003B1508` destroys and frees the newly created `variant` via `variant->vtable[0]` and `allocator->vtable[1]` before returning `0x44`.
3. **`AppendNode` vector growth cleanup & failure free:** When `vec.capacity >= vec.size + 1`, `0x003B1D58` calls `func_0022c6f8(&vec, vec.size, vec.size)` before incrementing `vec.size`. When growing, `0x003B1F30..0x003B1F48` calls `func_0022c6f8(&old_vec, 0, old_vec.size)` and frees the old buffer via `old_vec.owner->vtable[1](old_vec.owner, old_vec.begin)`; on growth allocation failure, `0x003B2038..0x003B2044` calls `allocator->vtable[1](allocator, nullptr)` before returning `0x44`.
4. **Two-child RB-tree erase (`0x003B2054..0x003B2298`) swaps `key` and `IntrusiveLinkNode`:** When erasing a `key_tree` node with two non-header children, the ARM code descends to the in-order predecessor (`node->left` rightmost), swaps both `key` (`+0x10`) and the 16-byte intrusive `ChildLinkNode` (`+0x14..+0x23`, calling `variant->vtable[0]` + `allocator->vtable[1]` if an unlinked variant is displaced), unlinks and frees the predecessor via `tree->vtable[0]`, decrements `tree->size`, and rebalances up to `tree->root` via `func_00397208`.

## Stubbed Extern Callees & Indirect Vtable Calls

- **Direct extern callees:** `func_003b03b0`, `func_003b01bc`, `func_003af524`, `func_00397158`, `func_00397208`, `func_00397314`, `func_00397398`, `func_003fca6c`, `func_0022c198`, `func_0022c1cc`, `func_0022c6f8`.
- **Indirect `blx` targets:** allocator `vtable[0..2]` (alloc, free, OOM log), `key_tree` `vtable[0]` (node free), payload/variant `vtable[0, 3, 4, 5, 6]`, and `state->callback_1480`.

## Negative Controls

- `zero_temp_create_child` (`MUTANT_ZERO_TEMP_CREATE_CHILD`): detected (zeros `func_003fca6c` and `func_0022c1cc` temporaries).
- `skip_rbtree_erase` (`MUTANT_SKIP_RBTREE_ERASE`): detected (skips `EraseAndRebalanceKeyTreeNode` after `AppendNode`).
- `wrong_error_code` (`MUTANT_WRONG_ERROR_CODE`): detected (returns `0x43` instead of `0x45` on value mismatch / `vtable[3] == 0`).

## Validation

- `python tools/h18_003b11a8_experiment.py --overwrite` -> `func_003b11a8: passed=True size=2728 B (entry=1588 B) cases=18/18 mutants=3/3`
- `python -m pytest tests/test_h18_003b11a8_experiment.py -v` -> `4 passed in 21.14s`
