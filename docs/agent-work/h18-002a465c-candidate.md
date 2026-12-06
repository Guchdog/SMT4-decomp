# H18 Candidate Report: `aocTexCtrl_func_002a465c` (`0x002A465C`)

## Summary

Implemented a typed ARMv6K C++ candidate for `aocTexCtrl_func_002a465c` (`0x002A465C..0x002A4828`, `460` bytes original including `0x40` bytes of literal-pool/source-path tail data) and validated it against the pinned `extracted/exefs/code.bin` bytes using an offline Unicorn ARMv6K differential runner.

- **Candidate source**: `experiments/semantic_equivalence/h18_002a465c_candidate.cpp`
- **Entry symbol**: `h18_002a465c_candidate(void* tm_spr, u32 flags, u32 size)`
- **Compiled size**: `204` bytes (original: `460` bytes)
- **Differential runner**: `tools/h18_002a465c_experiment.py`
- **Pytest suite**: `tests/test_h18_002a465c_experiment.py`

## Behavior & Contract Verified

1. **Type-nibble guard (`*(u8*)tm_spr & 0xF0`)**:
   - Returns `tm_spr` unchanged without calling any callee when the high nibble is not `0x10`, `0x20`, or `0x30`.
2. **Work-size query (`UiTMSpr_func_0014f3fc` at `0x0014F3FC`)**:
   - Queries `work_size`; returns `tm_spr` unchanged without allocating, uploading, or freeing when `work_size == 0`.
3. **Arena & flag selection (`AsdWork_Alloc2` at `0x002BF798`)**:
   - Passes `arena = (flags & 1) ? 0x10000 : 0x100`, `0x100`, `0`, `work_size`, `size`, and `alloc_flag = (flags & 2) ? 0 : 1`.
   - When `AsdWork_Alloc2` returns `nullptr` (`0`), still dispatches the upload routine with `(tm_spr, 0)`, calls `AsdMem_Free(tm_spr)`, and returns `nullptr` (`0`), matching the pinned original.
4. **Upload dispatch & cleanup**:
   - `0x10` -> `UiTMSpr_func_0014f070(tm_spr, buffer)` (`0x0014F070`)
   - `0x20` -> `UiTMSpr_func_0014f30c(tm_spr, buffer)` (`0x0014F30C`)
   - `0x30` -> `UiTMSpr_func_0014f1cc(tm_spr, buffer)` (`0x0014F1CC`)
   - Calls `AsdMem_Free(tm_spr)` (`0x002C4360`) and returns `buffer`.
5. **ABI preservation**:
   - Callee-saved registers `r4..r11` and `sp` are preserved across all 8 differential scenarios.

## Differential Cases & Negative Controls

All `8` differential cases (`invalid_type_00`, `invalid_type_45`, `zero_work_size`, `type10_flags0`, `type20_flags1`, `type30_flags2`, `type20_flags3`, `type10_flags3_null_alloc`) matched on return pointer, struct/buffer memory parity, callee call sequence/arguments, and ABI preservation.

All `3` compiled mutant negative controls were detected:
- `h18_002a465c_mutant_wrong_arena` (`204` B): flips `flags & 1` arena selection (`0x100` vs `0x10000`).
- `h18_002a465c_mutant_skip_free` (`208` B): omits `AsdMem_Free(sprite)`.
- `h18_002a465c_mutant_wrong_upload` (`184` B): dispatches `0x20` to `UiTMSpr_func_0014f070` instead of `UiTMSpr_func_0014f30c`.

## Verification Commands

- `python tools/h18_002a465c_experiment.py --overwrite` -> `H18 aocTexCtrl_func_002a465c: passed=True compiled_size=204B orig_size=460B cases=8 controls=3` (exit code `0`)
- `python -m pytest -p no:faulthandler tests/test_h18_002a465c_experiment.py -v` -> `3 passed in 5.64s`
