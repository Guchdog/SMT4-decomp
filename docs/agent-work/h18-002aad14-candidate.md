# H18 Candidate Report: `engine_func_002aad14` (`0x002AAD14`)

## Target & Artifacts
- **Target:** `engine_func_002aad14` (`0x002AAD14..0x002ABAB0`, 3,484 bytes in `extracted/exefs/code.bin`)
- **Candidate C++:** `experiments/semantic_equivalence/h18_002aad14_candidate.cpp`
  - Entry point: `extern "C" s32 h18_002aad14_candidate(EngineDrawDesc* desc, DrawStream* out, DrawStream* out2, void* ctx, EngineDrawPacked* packed, u32 call_word, u32 scale_bits, void* tail_arg, s32 commit)`
  - Compiled ARMv6K size: **3,220 bytes** (`_ZN12_GLOBAL__N_122ReserveHeaderPayload32EPN4smt46engine10DrawStreamEjj`: 76 bytes)
- **Differential Runner:** `tools/h18_002aad14_experiment.py`
- **Pytest Suite:** `tests/test_h18_002aad14_experiment.py`

## Contract Alignment & Draft Fixes Found
- **Softfp `u32` stack/arg float words under `-mfloat-abi=hard`:**
  - `scale_bits` (`[sp_entry + 0x08]`) is declared `u32` instead of `f32`, preserving stack offsets for `tail_arg` (`[sp_entry + 0x0C]`) and `commit` (`[sp_entry + 0x10]`).
  - `engine_func_0012b7c4` (`[sp]`), `func_002b4454` (`[sp], [sp+4]`), and `func_0012e3a0` (`[sp]..[sp+16]`) take `u32` float-bit parameters so stack slots match the pinned softfp callees.
- **5 semantic discrepancies caught by Unicorn differential testing against `#if 0` draft in `src/engine/engine_blocks.cpp`:**
  1. `0x40000000` (`commit != 0`): final block size is `(count * packet.field_0c) << 2` (`0x002AAF08`/`0x002AAF58`), not `count << 4`.
  2. `0x40000002` & `0x40000012` (`commit != 0`): pass `packet.field_04` as 4th argument to `func_002b4454` / `func_0012e3a0`, not hardcoded `4`.
  3. `0x4000000A`, `0x40000122`, `0x40000222`, `0x40000422` (`commit != 0`): pass `packet.field_0c` as 6th argument, not hardcoded `1`.
  4. `0x40000092` (`commit != 0`): blocks C and D (`0x002AB28C..0x002AB328`) reserve only `(count + (count << 1)) << 4` at `0x20` alignment (no `0x60` header), and the two `0x14` + `N * 4` pairs (`0x002AB32C..0x002AB38C`) use `packet.field_04`, not `count`.
  5. `vtable_walk` (`commit == 0`): when `*node == &g_EngineDrawSentinel_44e858` and `tail_arg != nullptr`, `func_00132904` receives `result` in `r3` (`0x002ABA4C: movs r3, r7`), not `0`.

## Verification Results
- **Differential runner (`python tools/h18_002aad14_experiment.py --overwrite`):**
  - `passed=True`, `compiled_size=3220B`, `orig_size=3484B`, `cases=36`, `controls=3`.
  - All 36 cases (all 13 tags in both `commit=0` and `commit=1`, `packed == nullptr`, default tag, `out == nullptr`/`out2 == nullptr`, `0x40000000` flag/count branches, `0x40000092` lane/record scan hit/miss, `vtable_walk` sentinel/chain/null) matched on `r0` return, `call_log` (including stack float/word args and packet contents), `out`/`out2` `DrawStream` state, and `r4..r11`/`d8..d15`/`sp` ABI preservation.
  - All 3 compiled mutant negative controls (`mutant_hardfp_scale_abi_mismatch`, `mutant_skip_out2_in_40000112`, `mutant_skip_vtable_walk_sentinel_tail`) were detected (`detected=True`).
- **Pytest (`pytest -q tests/test_h18_002aad14_experiment.py`):**
  - `4 passed in 8.58s` (`test_candidate_compiles_arm32`, `test_differential_cases_and_negative_controls`, `test_cli_output_and_overwrite_semantics`, `test_cli_help`).
