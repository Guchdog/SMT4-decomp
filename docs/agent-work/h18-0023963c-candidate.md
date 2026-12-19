# `engine_func_0023963c` (`0x0023963c`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0023963c..0x002396f8` (`188` bytes ARM instructions, no literal pool)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/leaf_batch31_c.cpp` (`engine_func_0023963c`, `non_matching` in `config/functions.csv`)
- **Existing candidate check**: No prior `h18_0023963c*` candidate/experiment/test/doc existed.

## ABI & Signature
```cpp
extern "C" ContainerItem* h18_0023963c_candidate(
    IndexedContainer* self, s32 which, u32 index);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `LookupKey`: size `8`.
  - `ContainerItem`: `+0x20 key_20[8]`.
  - `IndexedContainer`: `+0x210 count_210`, `+0x21C items_21c`, `+0x3C0 count_3c0`, `+0x3CC items_3cc`, `+0x560 count_560`, `+0x564 keys_564`.

## Semantics
1. If `which == 0`: returns `items_21c[index]` if `index < count_210`, else `nullptr`.
2. If `index >= count_3c0`: returns `nullptr`.
3. If `count_560 != count_3c0`: returns `items_3cc[index]` directly.
4. Otherwise calls `key = ui_func_00238e18(&key_buf, &keys_564[index])` (`0x00238E18`, stride 8).
5. Linearly scans `i = 0..count_3c0 - 1`, returning the first `items_3cc[i]` where `engine_func_003e0dbc(key, items_3cc[i]->key_20) != 0` (`0x003E0DBC`), or `nullptr`.

## Validation Results
- **Candidate compiled size**: `200` bytes (`.rodata`: `0` bytes; original `188` B)
- **Candidate SHA-256**: `db5929ced6e4c76479822ef8eaf7dc2c93f915893f26d9efb4d03cade250adf4`
- **Differential runner**: `python tools/h18_0023963c_experiment.py --output build/agent-work/h18-0023963c/self --overwrite` -> `passed: true` (`12/12` cases: 6 targeted + 6 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0023963c_experiment.py` -> `3 passed in 5.93s` (`12/12` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_which0_bounds_le` (`index < count_210` -> `<=`)
2. `wrong_which1_bounds_gt` (`index >= count_3c0` -> `>`)
3. `invert_count_560_check` (`!=` -> `==`)
4. `wrong_key_stride_4` (`keys_564` stride `8` -> `4`)
5. `wrong_item_key_offset_1c` (`item+0x20` -> `item+0x1C`)
6. `invert_cmp_result` (`!= 0` -> `== 0`)

## Limitations
- Both callees (`ui_func_00238e18` at `0x00238E18` and `engine_func_003e0dbc` at `0x003E0DBC`) are stubbed with `bx lr` at their `code.bin` VAs with argument tracing and controlled returns.
- Null `self` or null `items_3cc[i]` pointers are not tested because the original dereferences them unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
