# Candidate Report: `0x002d966c` (`h18_002d966c_candidate`)

## Summary

Implemented a semantic C++ reconstruction of `0x002d966c..0x002dab44` (5,336 bytes, currently named `Camp_ItemInventorySort` in `src/camp/camp_inventory.cpp`) in [`experiments/semantic_equivalence/h18_002d966c_candidate.cpp`](../../experiments/semantic_equivalence/h18_002d966c_candidate.cpp) per [`docs/agent-work/h18-camp-inventory-contract.md`](./h18-camp-inventory-contract.md).

- **Entry signature**: `extern "C" void h18_002d966c_candidate(s32 x, s32 y, u32 list_mode, u32 hide_selected)`
- **Compiled ARMv6K size**: `6,452` bytes (`.text`) + `43` bytes (`.rodata` string literals: Shift-JIS `"Ｆｕｓｉｏｎ　Ｐｏｓｓｉｂｌｅ："`, `"%d"`, `"%s"`, `"???"`).
- **Behavior**:
  - Early returns when `func_00262a44()` returns `nullptr`.
  - Draws layout group `0x24` header panels, `"Ｆｕｓｉｏｎ　Ｐｏｓｓｉｂｌｅ："` title (`0.55f, 0.0f, 1.0f`), and `camp_func_0029e080()` count.
  - Branches on `*(u8*)(camp_func_002a0fac() + 0x34)` (`!= 0` Branch A list/detail view vs `== 0` Branch B compact fusion-possible view).
  - Resolves `list_mode` (`0` vs non-zero) for `list_a` / `list_b` and `0x9338`/`0x933C` compendium matching (`camp_func_0029ba58`), `hide_selected` row skipping and selected-row/cursor rendering, level-cap/restriction coloring (`0x5A5A5AFF`, `0xDC0F14FF`), render-state caching (`0x0044EA00 + 0x12AC / 0x130C`), Thumb `ui_func_002be7fc` formatting, and `camp_func_00290c38` scrollbar tail call.

## Differential & Negative Control Validation

- **Runner**: [`tools/h18_002d966c_experiment.py`](../../tools/h18_002d966c_experiment.py)
  - Compares compiled ARMv6K ELF object (with `.rodata` relocated) against pinned `0x002d966c..0x002dab44` bytes from `extracted/exefs/code.bin` (`orig_sha256`: `90d05f6e7bb8063cea8a68e6668b83aac047af8e5e2c57e6168f24e5a98db190`).
  - **7/7 differential cases passed**:
    - `null_work_early_return` (1 call)
    - `branch_a_empty_list0_hide0` (22 calls)
    - `branch_a_populated_list0_hide1_known` (109 calls)
    - `branch_a_populated_list1_hide1_unknown` (112 calls)
    - `branch_b_empty_list0_hide0` (17 calls)
    - `branch_b_populated_list1_hide1_unknown` (113 calls)
    - `branch_b_populated_list0_hide1_known` (109 calls)
  - **ABI preservation**: `r4..r11`, `d8..d15`, and `sp` preserved across all 7 cases; `render_state` (`+0x12AC`, `+0x130C`) memory identical.
  - **3/3 compiled mutant negative controls detected**:
    - `mutant_wrong_list_mode` (breaks `list_mode != 0` `list_a` offset)
    - `mutant_skip_hide_selected` (skips selected detail block in Branch A)
    - `mutant_wrong_header_scale` (changes header float arg `0.55f` -> `0.25f`)
- **Pytest suite**: [`tests/test_h18_002d966c_experiment.py`](../../tests/test_h18_002d966c_experiment.py)
  - `python -m pytest -p no:faulthandler tests/test_h18_002d966c_experiment.py -v`: **2 passed** (`test_h18_002d966c_differential_and_mutants`, `test_h18_002d966c_cli_help_and_overwrite_guard`).

## Limitations

- All 35 direct callees and the indirect render-cache callback are stubbed in the offline Unicorn harness; their internal rendering side effects are not executed.
- Real `src/`/`include/` integration is deferred until `include/camp/camp_inventory.h` and `src/camp/camp_inventory.cpp` are updated to the 4-argument signature per the contract.
