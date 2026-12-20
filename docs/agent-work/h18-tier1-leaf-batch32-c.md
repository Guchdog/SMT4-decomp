# Tier 1 Batch M: `src/engine/leaf_batch32_c.cpp` (27/100 verified, 73 deferred)

## Summary
- **Batch**: `tier1_leaf_batch32_c` (`src/engine/leaf_batch32_c.cpp`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Shared harness**: Reuses `tools/h18_batch_support.py` (`compile_batch_tu`, `load_pinned_image`, `SHARED_CALLEE_STUBS`).
- **Functions**:
  - Total `non_matching` in file: `100` (`28,280` B)
  - **Passed (verified)**: **`27 / 100`** (`5,276` B original, `4,868` B compiled, `-408` B)
  - **Deferred** (honestly excluded from verified count): **`73 / 100`**
    - `semantic_diff_under_generic_stubs`: `34`
    - `orig_emu_error`: `30`
    - `abi_mismatch`: `5`
    - `cand_emu_error`: `4`

## Artifacts
- Single TU: `experiments/semantic_equivalence/h18_tier1_leaf_batch32_c.cpp` (`4,625` lines, `108` compiled symbols incl. 8 helpers, `198` stub VAs, SHA-256 `eb3c5126c911e4b3b7bc87d43eae5b854b842fcce5eb03f36bad85d9e62ae272`)
- Object SHA-256: `74f6530397d1ed675f898b80b648cf9640692a96b49a5e18d7b2d39d4818e252`
- Runner: `tools/h18_tier1_leaf_batch32_c_experiment.py`
- Pytest: `tests/test_h18_tier1_leaf_batch32_c_experiment.py`
- Self report: `build/agent-work/h18-tier1-leaf-batch32-c/self/report.json`

## Validation Results
- **Differential runner**: `python tools/h18_tier1_leaf_batch32_c_experiment.py --output build/agent-work/h18-tier1-leaf-batch32-c/self --overwrite`
  - `passed: true`, **`27 / 100` verified**, `73` deferred with exact reasons recorded per function in `report.json`.
  - Every passing function matched across `3` cases (`UC_HOOK_MEM_WRITE` byte-map parity, ordered stub call trace `(callee_addr, r0..r3)`, and callee-save ABI `r4..r11`/`d8..d11`/`sp`/`pc`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_leaf_batch32_c_experiment.py` -> `3 passed in 45.27s`.

## Negative Controls (`5/5` detected)
1. `wrong_2b626c_loop_5` (`i < 6` -> `i < 5`, target `0x2b626c`)
2. `wrong_2b626c_stride_20` (`src + i * 24` -> `src + i * 20`, target `0x2b626c`)
3. `wrong_2b626c_shift_5` (`<< 4` -> `<< 5`, target `0x2b626c`)
4. `wrong_2b626c_off_12` (`entry[13]` -> `entry[12]`, target `0x2b626c`)
5. `wrong_2bc744_factor_m` (`(p1 == 1) ? 2 : 1` -> `2 : 3`, target `0x2bc744`)

## Limitations
- Only the `27` functions with `status == "passed"` count as verified; the `73` deferred entries require per-function global seeding, indirect-call handling, or richer stub return models in follow-up Tier 2/3 batches.
- All external callees (`198` stub VAs, including `ButtonHelp_Init`, `Tbb_GetRowCount`, `Tbb_GetPayloadData`, `Tbb_GetGlobalSubTable`, and `SHARED_CALLEE_STUBS`) are stubbed with `bx lr` returning `STUB_RET_PTR` (or `0` in randomized cases).
- Standalone experimental TU; not yet promoted into the canonical full build or runtime-verified in Azahar.
- Existing `config/functions.csv` ledger labels remain `non_matching` until integrated replacement.
