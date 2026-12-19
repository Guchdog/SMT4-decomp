# Tier 1 Batch G: `src/engine/leaf_batch30_b.cpp` (43/100 verified, 57 deferred)

## Summary
- **Batch**: `tier1_leaf_batch30_b` (`src/engine/leaf_batch30_b.cpp`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Shared harness**: Reuses `tools/h18_batch_support.py` (`compile_batch_tu`, `load_pinned_image`, `SHARED_CALLEE_STUBS`).
- **Functions**:
  - Total `non_matching` in file: `100` (`11,052` B)
  - **Passed (verified)**: **`43 / 100`** (`4,768` B original, `5,420` B compiled)
  - **Deferred** (honestly excluded from verified count): **`57 / 100`**
    - `orig_emu_error`: `27` (unmapped nested global/struct pointer reads under generic synthetic seeding)
    - `semantic_diff_under_generic_stubs`: `25` (diverge under generic `STUB_RET_PTR` / `0` stub return model)
    - `abi_mismatch`: `5` (non-AAPCS or unexpected register state in generic harness)

## Artifacts
- Single TU: `experiments/semantic_equivalence/h18_tier1_leaf_batch30_b.cpp` (`2,179` lines, `100` compiled symbols, `130` stub VAs, SHA-256 `c433af129ee403f64d50d0d21f6df6b3cb57a20827a19901a569ba4deec7fce4`)
- Object SHA-256: `9e37c9862a1b9b5001e724890586023e0a7929db5842f67ce6af346886d9c116`
- Runner: `tools/h18_tier1_leaf_batch30_b_experiment.py`
- Pytest: `tests/test_h18_tier1_leaf_batch30_b_experiment.py`
- Self report: `build/agent-work/h18-tier1-leaf-batch30-b/self/report.json`

## Validation Results
- **Differential runner**: `python tools/h18_tier1_leaf_batch30_b_experiment.py --output build/agent-work/h18-tier1-leaf-batch30-b/self --overwrite`
  - `passed: true`, **`43 / 100` verified**, `57` deferred with exact reasons recorded per function in `report.json`.
  - Every passing function matched across `3` cases (`UC_HOOK_MEM_WRITE` byte-map parity, ordered stub call trace `(callee_addr, r0..r3)`, and callee-save ABI `r4..r11`/`d8..d11`/`sp`/`pc`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_leaf_batch30_b_experiment.py` -> `3 passed in 51.68s`.

## Negative Controls (`5/5` detected)
1. `wrong_ui227c48_count` (`i < 109` -> `i < 108`, target `0x227c48`)
2. `wrong_ui227c48_stride` (`i * 10` -> `i * 12`, target `0x227c48`)
3. `wrong_ui227c48_base_off` (`dst + 0x900` -> `dst + 0x904`, target `0x227c48`)
4. `wrong_camp23ec74_arg0` (`camp_func_002c0ec4(2, 2)` -> `(3, 2)`, target `0x23ec74`)
5. `invert_ui228338_guard` (`!= 0` -> `== 0`, target `0x228338`)

## Limitations
- Only the `43` functions with `status == "passed"` count as verified; the `57` deferred entries require per-function global seeding or richer stub return models in follow-up Tier 2/3 batches.
- All external callees (`130` stub VAs, including `Tbb_GetRowCount`, `Tbb_GetPayloadData`, `Tbb_GetGlobalSubTable`, and `SHARED_CALLEE_STUBS`) are stubbed with `bx lr` returning `STUB_RET_PTR` (or `0` in randomized cases).
- Standalone experimental TU; not yet promoted into the canonical full build or runtime-verified in Azahar.
- Existing `config/functions.csv` ledger labels remain `non_matching` until integrated replacement.
