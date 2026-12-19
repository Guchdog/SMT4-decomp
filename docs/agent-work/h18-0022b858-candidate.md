# `engine_func_0022b858` (`0x0022b858`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0022b858..0x0022b90c` (`180` bytes ARM instructions, no literal pool)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/leaf_batch31_c.cpp` (`engine_func_0022b858`, line 391, `non_matching` in `config/functions.csv`)
- **Existing candidate check**: No prior `h18_0022b858*` candidate/experiment/test/doc existed.

## ABI & Signature
```cpp
extern "C" void h18_0022b858_candidate(ShopMenuWork* self);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `ShopItemEntry`: `+0x5A value_5a (u16)`.
  - `ShopSlot`: size `0x8C`.
  - `ShopMenuWork`: `+0xA8 sub_a8`, `+0x530 items`, `+0x631 flag_631`, `+0x632 flag_632`, `+0x654 slots[10]`, `+0xC58 field_c58`, `+0xC5C field_c5c`, `+0xC60 field_c60`, `+0xC64 field_c64`, `+0xC78 seen_flags`, `+0xCB8 field_cb8`.

## Semantics
1. Clears `flag_631`, `flag_632`, `field_c58`, `field_c5c`, and `field_cb8` to `0`.
2. Loops `i = 0..9`: calls `battle_func_002af854(&self->slots[i], 0, 0)` (`0x002AF854`, stride `0x8C`).
3. Calls `shop_func_002333d4(self->sub_a8, 0)` and `shop_func_002333d4(self->sub_a8, 1)` (`0x002333D4`).
4. Calls `idx = shop_func_002337a0(self)` (`0x002337A0`), reads `val = self->items[idx]->value_5a` (`u16`).
5. Stores `self->field_c64 = val + 1` and `self->field_c60 = val + 2`.
6. If `self->seen_flags[val + 1] == 0`, calls `camp_func_002a6214(0x2A)` (`0x002A6214`) and sets `self->seen_flags[val + 1] = 1`.

## Validation Results
- **Candidate compiled size**: `352` bytes (`.rodata`: `0` bytes; original `180` B; compiler unrolls the 10-iteration slot loop)
- **Candidate SHA-256**: `026d6f7265f0b8e138911b6f8754144f9b18386e120bcd5721c1d75cf988bd09`
- **Differential runner**: `python tools/h18_0022b858_experiment.py --output build/agent-work/h18-0022b858/self --overwrite` -> `passed: true` (`10/10` cases: 4 targeted + 6 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0022b858_experiment.py` -> `3 passed in 6.16s` (`10/10` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_slot_count_9` (`i < 10` -> `i < 9`)
2. `wrong_slot_stride` (stride `0x8C` -> `0x88` at call site)
3. `skip_sub_a8_mode1` (omit `shop_func_002333d4(self->sub_a8, 1);`)
4. `wrong_val_p2_const` (`val + 2u` -> `val + 3u`)
5. `wrong_camp_id_2b` (`0x2Au` -> `0x2Bu`)
6. `skip_seen_flag_store` (omit `self->seen_flags[val_p1] = 1;`)

## Limitations
- All 4 callees (`0x002AF854`, `0x002333D4`, `0x002337A0`, `0x002A6214`) are stubbed with `bx lr` at their `code.bin` VAs with argument tracing and controlled return index for `shop_func_002337a0`.
- Null `self` or null `items[idx]` pointers are not tested because the original dereferences them unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
