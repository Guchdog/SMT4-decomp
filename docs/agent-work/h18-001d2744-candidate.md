# H18 `btlUnit_Init` (`0x001D2744..0x001D29C8`) Semantic Equivalence Candidate

Date: 2026-12-06  
Owner: `001d2744-impl`  
Contract source: `docs/agent-work/h18-btl-ui-contract.md` (§2.3)

## Summary

- **Target:** `btlUnit_Init(BtlUnitWork* work)` at `0x001D2744..0x001D29C8` (644 B total: 532 B code + 112 B literal pool & inline strings).
- **Candidate:** `extern "C" void h18_001d2744_candidate(void* work)` in `experiments/semantic_equivalence/h18_001d2744_candidate.cpp`.
- **Compiled size (ARMv6K):** `564` bytes (plus `.rodata` task-name strings `"btlUnit Calc"` and `"btlUnit DrawUp"`).

## Reconstructed Behavior

1. Registers `"btlUnit Calc"` (tag `2`, `calc_fn = 0x001B790C`, `dtor_fn = 0x0020F484`, `work`, `work->+0x00`) via `camp_func_002c4c00` (`0x002C4C00`) and stores the returned task pointer in `work->+0x34`.
2. Registers `"btlUnit DrawUp"` (tag `0x6F`, `calc_fn = 0x001E4C4C`, `dtor_fn = nullptr`, `work`, `unit_task`) via `camp_func_002c4c00`.
3. Allocates a `0x14`-byte header node via `AsdMemory_func_002c23f8(0x14)` (`0x002C23F8`), initializes `{vtable = 0x00420628, work}` when non-null, and stores it at `*(void**)(0x00439CE0 + 4)`.
4. Loops `i = 0..1` over `UnitRecord[2]` at `0x0049356C` (stride `8` B):
   - Allocates a `0x0C`-byte list node via `engine_func_002c54f0(0x10000, 0x100, 0, 0xC, 1)` (`0x002C54F0`), setting `vtable = (i == 0 ? 0x004203BC : 0x00420534)` and `header = *(void**)(0x00439CE0 + 4)` when non-null, and stores it in `records[i].list_node`.
   - Calls `engine_func_002c31d8()` (`0x002C31D8`) and `battle_func_0036773c(&desc, ctx)` (`0x0036773C`) with the `0x18`-byte stack descriptor (`{0, 1, 4, 8, 1, 0, 0, 0, 0}`), storing the returned `unit_obj` in `records[i].unit_obj`.
   - Unlinks any existing head at `unit_obj + 0x14C` (`old_head->+0x04 = nullptr`) and links `list_node` as the new head (`unit_obj->+0x14C = list_node`, `list_node->+0x04 = unit_obj`).
   - Calls `battle_func_001c0898(unit_obj, 1)` (`0x001C0898`).
   - Sets `unit_obj[0x14A] = 2 + i`, `unit_obj[0x148] = 0`, `unit_obj[0x149] = 0x0B`.

## Offline Differential Verification

- **Runner:** `tools/h18_001d2744_experiment.py`
- **Tests:** `tests/test_h18_001d2744_experiment.py`
- **Cases (5/5 passed):**
  - `default_clean_units`
  - `existing_old_heads_unlinked`
  - `null_header_alloc`
  - `distinct_work_parent_ctx_tasks`
  - `prepopulated_work_and_globals`
- **Checks per case:** full callee trace parity (normalized C-string task names and active descriptor fields), full memory parity (`work`, `0x00439CE4`, `0x0049356C`, header, list nodes, unit objects, old heads), and ARM AAPCS ABI preservation (`r4..r11`, `sp`, VFP `d8..d15`).
- **Compiled Mutant Negative Controls (3/3 detected):**
  - `MUTANT_SKIP_DRAWUP_TASK`
  - `MUTANT_WRONG_UNIT_TYPE_TAG`
  - `MUTANT_SWAP_LIST_NODE_VTABLES`
- **Pytest:** `python -m pytest tests/test_h18_001d2744_experiment.py -v` -> `2 passed`.
