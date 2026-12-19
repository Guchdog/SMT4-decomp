# H18 Tier 1 Batch H: `leaf_batch31_b.cpp` (71 / 100 Verified)

## Scope & Ground Truth
- **Source reference**: `src/engine/leaf_batch31_b.cpp` (`100` `non_matching` functions, `5,264` B total in `config/functions.csv`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Batch TU**: `experiments/semantic_equivalence/h18_tier1_leaf_batch31_b.cpp` (compiled in a **single** ARMv6K Clang invocation with `extern "C"` linkage; `100` symbols, `7` B `.rodata`, `61` stubbed direct callees including `3` Thumb `BLX` targets and `Tbb_GetGlobalSubTable` / `Tbb_GetPayloadData` / `Tbb_GetRowCount`)
- **Runner**: `tools/h18_tier1_leaf_batch31_b_experiment.py` (reuses `tools/h18_batch_support.py` constants/ABI sentinels; resolves `R_ARM_CALL`, `R_ARM_JUMP24`, and `R_ARM_ABS32` relocations; auto-resolves ARM->Thumb `BLX imm` targets with `0xFA000000` & `0x4770` Thumb `bx lr` stubs)
- **Pytest**: `tests/test_h18_tier1_leaf_batch31_b_experiment.py`

## Validation Results
- **Verified / Total**: **`71 / 100`** (`29` explicitly deferred with exact reasons/diffs in `report.json`)
- **Differential cases**: `300` total (`3` cases per function across boundary/mixed args, VFP `s0` inputs, and non-uniform memory fills; exact byte-write map + `r0`/`s0` return parity + callee trace + callee-saved `r4..r11`, `d8..d11`, `sp` ABI checks)
- **Verified compiled size**: `3,240` B vs `3,280` B original (`-40` B; full TU `.text`: `5,400` B, `.rodata`: `7` B)
- **Batch SHA-256s**:
  - `source_sha256`: `345f293ec5490c06f523e4800aeb853d78b204c30a52bcf459e65f263942fb86`
  - `text_sha256`: `28b2696e7052ba29102597d0b9b70fdea5908c3e1b7bef582b2d568ec3ecdef7`
- **Runner command**: `python tools/h18_tier1_leaf_batch31_b_experiment.py --output build/agent-work/h18-tier1-leaf-batch31-b/self --overwrite` -> `passed: true`
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_leaf_batch31_b_experiment.py` -> `3 passed in 9.55s`

## Deferred / Skipped (`29 / 100`)
- `2` `Unhandled CPU exception` (`svc 0x23` / `svc 0x19` kernel syscalls)
- `6` `Invalid memory fetch` (indirect function-pointer / callback dispatch)
- `12` `Invalid memory read` + `1` `Invalid memory write` (nested/struct-pointer fixtures requiring dedicated setup)
- `7` `semantic_diff` (under generic stub return `0x20070000`; queued for focused review)
- `1` `needs_custom_fixture_or_review` (ABI sentinel check failed on indirect/custom call)
*(Full per-function list and first-diff records are stored in `build/agent-work/h18-tier1-leaf-batch31-b/self/report.json`.)*

## Negative Controls (`5 / 5` detected)
1. `mut_ui_func_00300150`
2. `mut_func_00302770`
3. `mut_func_00324b68`
4. `mut_func_00327b18`
5. `mut_func_00338658`

## Limitations
- `61` direct callee VAs (`3` Thumb `BLX` targets, `Tbb_GetGlobalSubTable` `0x002C0EC4`, `Tbb_GetPayloadData` `0x002C0E9C`, `Tbb_GetRowCount` `0x002C0E4C`) are stubbed with deterministic return pointer `0x20070000` and call-target/`r0` tracing.
- Only the `71` passing functions are counted as verified; the `29` deferred entries remain queued for targeted Tier 2/Tier 3 fixtures.
- Standalone batch TU is not yet promoted in `config/functions.csv` or runtime-verified in Azahar.
