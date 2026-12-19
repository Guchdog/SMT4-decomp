# H18 Tier 1 Batch F: `leaf_batch31_a.cpp` (80 / 100 Verified)

## Scope & Ground Truth
- **Source reference**: `src/engine/leaf_batch31_a.cpp` (`100` `non_matching` functions, `3,988` B total in `config/functions.csv`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Batch TU**: `experiments/semantic_equivalence/h18_tier1_leaf_batch31_a.cpp` (compiled in a **single** ARMv6K Clang invocation with `extern "C"` linkage; `99` compiled symbols, `0` B `.rodata`, `108` stubbed direct callees including `3` Thumb `BLX` targets)
- **Runner**: `tools/h18_tier1_leaf_batch31_a_experiment.py` (reuses `tools/h18_batch_support.py` constants/ABI sentinels; `config/functions.csv` drives all 100 entries; auto-resolves `BLX imm` Thumb targets with `0xFA000000` encoding & `0x4770` Thumb `bx lr` stubs)
- **Pytest**: `tests/test_h18_tier1_leaf_batch31_a_experiment.py`

## Validation Results
- **Verified / Total**: **`80 / 100`** (`20` explicitly deferred with exact reasons/diffs in `report.json`)
- **Differential cases**: `297` total (`3` cases per compiled function across boundary/mixed args, VFP `s0` inputs, and non-uniform memory fills; exact byte-write map + `r0`/`s0` return parity + callee trace + callee-saved `r4..r11`, `d8..d11`, `sp` ABI checks)
- **Verified compiled size**: `3,044` B vs `3,064` B original (`-20` B; full TU `.text`: `3,960` B, `.rodata`: `0` B)
- **Batch SHA-256s**:
  - `source_sha256`: `c9ace8a82634154f90346b05d5f98307eb51f897c285110c138425ee24012442`
  - `text_sha256`: `1621738e6d249e3468ab24ff6f7ec29c69ac15a5920907d1176cea62eaad63c5`
- **Runner command**: `python tools/h18_tier1_leaf_batch31_a_experiment.py --output build/agent-work/h18-tier1-leaf-batch31-a/self --overwrite` -> `passed: true`
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_leaf_batch31_a_experiment.py` -> `3 passed in 8.76s`

## Deferred / Skipped (`20 / 100`)
- `1` `symbol_missing` (`engine_func_00360574` — inlined/no emitted standalone symbol)
- `7` `UC_ERR_READ_UNMAPPED` + `1` `UC_ERR_WRITE_UNMAPPED` (nested/struct-pointer fixtures requiring dedicated setup)
- `5` `UC_ERR_FETCH_UNMAPPED` (indirect function-pointer / vtable dispatch)
- `6` `semantic_diff` (return/write/call diffs under generic stub return `0x20070000`; queued for focused review)
*(Full per-function list and first-diff records are stored in `build/agent-work/h18-tier1-leaf-batch31-a/self/report.json`.)*

## Negative Controls (`5 / 5` detected)
1. `wrong_slot_off_48` (`engine_func_00302674`: `+ 0x44` -> `+ 0x48`)
2. `skip_call_308d00` (`script_vm_func_00308c7c`: omits `script_vm_func_00308d00(obj)`)
3. `invert_camp_flag` (`camp_func_0030ab70`: `obj[0x5C4] != 0` -> `== 0`)
4. `wrong_counter_step` (`camp_func_003a65e4`: `*counter += 1` -> `+= 2`)
5. `wrong_slot_loop_37` (`engine_func_003ca154`: `i < 0x38` -> `i < 0x37`)

## Limitations
- `108` direct callee VAs (`3` Thumb `BLX` targets, `Tbb_GetSubTable` -> `0x002AC2F4`) are stubbed with deterministic return pointer `0x20070000` and call-target/`r0` tracing.
- Only the `80` passing functions are counted as verified; the `20` deferred entries remain queued for targeted Tier 2/Tier 3 fixtures.
- Standalone batch TU is not yet promoted in `config/functions.csv` or runtime-verified in Azahar.
