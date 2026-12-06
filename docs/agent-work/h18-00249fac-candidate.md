# H18 Candidate: `EftLoadFile_func_00249fac` (`0x00249FAC`)

## Overview

- **Target**: `EftLoadFile_func_00249fac` (`[0x00249FAC, 0x0024A80C)`, 2144 bytes in `extracted/exefs/code.bin`)
- **Candidate**: `extern "C" u32 h18_00249fac_candidate(s32 effect_id, const u8* path)` in [experiments/semantic_equivalence/h18_00249fac_candidate.cpp](../../experiments/semantic_equivalence/h18_00249fac_candidate.cpp)
- **Runner**: [tools/h18_00249fac_experiment.py](../../tools/h18_00249fac_experiment.py)
- **Tests**: [tests/test_h18_00249fac_experiment.py](../../tests/test_h18_00249fac_experiment.py)

## Contract & Draft Fixes Verified

1. **Color scale constant (`0x0024A79C`)**: Uses `8.226f` (`0x41039DB2`) instead of the `#if 0` draft's `8.225806f`.
2. **Stack scratch buffers (`scratch0..3`)**: Not zero-initialized at entry; only `scratch1..3` are initialized (`0xFF, 0xFF, 0xFF, 0...`) on the `has_names == 0` path (`0x0024A1D0..0x0024A258`).
3. **Signed header counts**: `effect_count` and `item_count` are signed `s32` (`ble`/`bgt` comparisons), while `AsdMem_Copy` (v4+) and `AsdMem_CopyLarge` (items) are called unconditionally.
4. **Pre-v4 `transform` copy (`0x0024A0DC..0x0024A110`)**: Copies the 8 `f32` values directly (`vldmia`/`vstmia`) without calling `AsdMem_Copy`.
5. **Callback mirror (`0x0024A490..0x0024A498`)**: `record + 0x14C` mirrors `record + 0x228` (the first sub-record's callback result), not `(sub_count - 1) * 0x28 + 0x228` as in the `#if 0` draft.

## Validation

- Compiled ARMv6K hard-float size: **3400 B** `.text` + **8 B** `.rodata` (original: 2144 B).
- Differential Unicorn ARMv6K run: **12/12** cases matched (bad-magic `0xFF` returns, `v0.0`/`v1.0`/`v1.2`..`v1.7` branches, pre-v4 vs v4+ record strides, type-3 `0xB4` flags, `v1.5` odd/even bit-3 clears, `_35`/`_53` suffix stripping, `color_scale` / `position_scale` VFP conversions, and `r4..r11`/`d8..d15`/`sp` ABI preservation).
- Negative-control mutants: **3/3** detected (`MUTANT_BAD_MAGIC_RETURNS_ZERO`, `MUTANT_WRONG_COLOR_SCALE`, `MUTANT_SKIP_SUFFIX_STRIP`).
- Pytest: `pytest tests/test_h18_00249fac_experiment.py` passed (**2/2**).
