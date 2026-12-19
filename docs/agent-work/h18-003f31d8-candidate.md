# `func_003f31d8` (`0x003f31d8`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x003f31d8..0x003f3274` (`156` bytes: `144` B ARM code at `0x003f31d8..0x003f3264` + `12` B literal pool at `0x003f3268..0x003f3270`)
- **Compound ledger span**: `config/functions.csv` lists `[0x003f31d8, 0x003f34f8)` (`800` B); the 12 trailing static initializers (`0x003f3274..0x003f34f8`) are tracked separately (`h18_003f3274`, `h18_003f32f4_family`, `h18_003f3454_family`).
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_003f31d8*` candidate/experiment existed (`docs/agent-work/h18-003f31d8-contract.md` and `tools/test_leaf_003f31d8.py` cover the older 116 B draft in `src/engine/leaf_batch45_a.cpp`, which omitted the `__aeabi_atexit` tail-call).
- **Caller context**: Registered via PC-relative `.init_array` entry at `0x0042a8b0` (`+0xfffc8928 -> 0x003f31d8`); no direct `BL` callers exist in `code.bin`.

## ABI & Signature
```cpp
extern "C" u8* h18_003f31d8_candidate();
```
- AAPCS ARM; preserves `r4..r11`, `d8..d11`, `sp`, and returns singleton pointer `0x004E8568` in `r0`.
- `static_assert`s enforce `SingletonHeader` field offsets (`+0x10`, `+0x14`, `+0x18`).

## Semantics
1. Writes `*(u32*)(base + 0x10) = 0`, `*(u32*)(base + 0x14) = 0`, `*(s32*)(base + 0x18) = -1` on `base = 0x004E8568`.
2. Loops `i = 0..23` (`0x18` iterations) with `elem_cursor = base + 0x001C` (stride `0x6C`) and `sub_cursor = base + 0x0A3C` (stride `0x7C`):
   - Calls `elem = func_00360354(elem_cursor, i)` (guarded on non-null) and stores `elem` at `table[i]` (`base + 0x15DC + i * 4`).
   - Calls `sub = ui_func_003603f4(sub_cursor, i)` (guarded on non-null) and stores `sub` at `*(void**)(table[i] + 0x68)`.
3. Tail-calls `__aeabi_atexit(base, 0x00360124, 0x00100000)` (`0x00225E4C`) and returns `base` (`0x004E8568`).

## Validation Results
- **Candidate compiled size**: `156` bytes (`.rodata`: `0` bytes; exact size match with original `156` B including literal pool)
- **Candidate SHA-256**: `3c6dcc603c706ce4e1b2cf23ca6f07a4d0f7ef2a1814110f90b40ef7b56fbd20`
- **Differential runner**: `python tools/h18_003f31d8_experiment.py --output build/agent-work/h18-003f31d8/self --overwrite` -> `passed: true` (`7/7` cases: `3` targeted + `4` randomized; `49` traced calls per case; all `abi_ok`, `parity_ok`, full `0x1640`-byte singleton & synthetic element stub-area SHA-256 parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_003f31d8_experiment.py` -> `3 passed in 6.73s` (`7/7` differential cases with `--seed 29 --cases 4`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_field_18` (`hdr->field_18 = -1;` -> `0;`)
2. `wrong_count_23` (`kElementCount = 24u;` -> `23u;`)
3. `wrong_elem_stride` (`kElementStride = 0x6Cu;` -> `0x68u;`)
4. `wrong_sub_stride` (`kSubObjectStride = 0x7Cu;` -> `0x78u;`)
5. `wrong_sub_ptr_off` (`kElementSubPtrOffset = 0x68u;` -> `0x64u;`)
6. `wrong_atexit_dtor` (`kDestructorAddr = 0x00360124u;` -> `0x00360128u;`)

## Limitations
- Covers the `156` B entry function `func_003f31d8` (`0x003f31d8..0x003f3274`); the 12 trailing static initializers in `[0x003f3274, 0x003f34f8)` are tracked separately (`h18_003f3274`, `h18_003f32f4_family`, `h18_003f3454_family`).
- All 3 direct callees (`func_00360354`, `ui_func_003603f4`, `__aeabi_atexit`) are stubbed with deterministic return values and full argument tracing.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
