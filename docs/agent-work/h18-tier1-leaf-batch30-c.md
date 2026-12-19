# Tier 1 Batch K: `src/engine/leaf_batch30_c.cpp` (36/100 verified, 64 deferred)

## Summary
- **Batch**: `tier1_leaf_batch30_c` (`src/engine/leaf_batch30_c.cpp`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Shared harness**: Reuses `tools/h18_batch_support.py` (`compile_batch_tu`, `load_pinned_image`, `SHARED_CALLEE_STUBS`).
- **Functions**:
  - Total `non_matching` in file: `100` (`14,008` B)
  - **Passed (verified)**: **`36 / 100`** (`5,020` B original, `5,960` B compiled)
  - **Deferred** (honestly excluded from verified count): **`64 / 100`**
    - `semantic_diff_under_generic_stubs`: `34`
    - `orig_emu_error`: `28`
    - `abi_mismatch`: `1`
    - `cand_emu_error`: `1`

## Artifacts
- Single TU: `experiments/semantic_equivalence/h18_tier1_leaf_batch30_c.cpp` (`2,889` lines, `101` compiled symbols incl. 1 helper, `137` stub VAs, SHA-256 `6f8491ae199d2143da9df7ddfeb7298624e9af58336d4f894596145c94501a1f`)
- Object SHA-256: `76e984fd782d7d90eeb250e6084e784322bcbc753cea3a2343ede00c6fe21caa`
- Runner: `tools/h18_tier1_leaf_batch30_c_experiment.py`
- Pytest: `tests/test_h18_tier1_leaf_batch30_c_experiment.py`
- Self report: `build/agent-work/h18-tier1-leaf-batch30-c/self/report.json`

## Validation Results
- **Differential runner**: `python tools/h18_tier1_leaf_batch30_c_experiment.py --output build/agent-work/h18-tier1-leaf-batch30-c/self --overwrite`
  - `passed: true`, **`36 / 100` verified**, `64` deferred with exact reasons recorded per function in `report.json`.
  - Every passing function matched across `3` cases (`UC_HOOK_MEM_WRITE` byte-map parity, ordered stub call trace `(callee_addr, r0..r3)`, and callee-save ABI `r4..r11`/`d8..d11`/`sp`/`pc`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_leaf_batch30_c_experiment.py` -> `3 passed in 29.59s`.

## Negative Controls (`5/5` detected on seed `18`; `>= 4` asserted in pytest for seed-dependent pass set)
1. `wrong_eac4_arg1` (`func_00296f60(1)` -> `(0)`, target `0x20eac4`)
2. `invert_eac4_guard` (`!= 0` -> `== 0`, target `0x20eac4`)
3. `wrong_118a0_arg0` (`func_0028df3c(0)` -> `(1)`, target `0x2118a0`)
4. `wrong_221fb4_arg0` (`engine_func_00259510(0)` -> `(1)`, target `0x221fb4`)
5. `wrong_221fb4_arg1` (`engine_func_00296f60(1)` -> `(2)`, target `0x221fb4`)

## Limitations
- Only the `36` functions with `status == "passed"` count as verified; the `64` deferred entries require per-function global seeding or richer stub return models in follow-up Tier 2/3 batches.
- All external callees (`137` stub VAs, including `Tbb_GetPayloadData`, `Tbb_GetGlobalSubTable`, and `SHARED_CALLEE_STUBS`) are stubbed with `bx lr` returning `STUB_RET_PTR` (or `0` in randomized cases).
- Standalone experimental TU; not yet promoted into the canonical full build or runtime-verified in Azahar.
- Existing `config/functions.csv` ledger labels remain `non_matching` until integrated replacement.
