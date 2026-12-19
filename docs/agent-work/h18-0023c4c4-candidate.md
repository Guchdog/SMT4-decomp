# `battle_func_0023c4c4` (`0x0023c4c4`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0023c4c4..0x0023c584` (`192` bytes: `188` bytes ARM/VFP instructions + `4`-byte literal pool `0x00434290` at `0x0023c580`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `config/functions.csv` (`battle_func_0023c4c4`, `non_matching`)
- **Existing candidate check**: No prior `h18_0023c4c4*` candidate/experiment/test/doc existed.

## ABI & Signature
```cpp
extern "C" u32 h18_0023c4c4_candidate(
    s32 param0, u32 param1, u32 param2, u32 param3,
    s32 delay_delta, u32 val1_bits, u32 val2_bits, u32 keep_flags);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- `val1_bits` and `val2_bits` are typed `u32` because the original binary loads them from integer stack slots (`[sp+0x04]` and `[sp+0x08]` relative to entry SP) into `s17`/`s16` and stores them bit-exactly to `+0x28` with no arithmetic.
- Layout `static_assert`s enforce `BattleActionNode`: `+0x04 kind_04 (u8)`, `+0x05 flags_05 (u8)`, `+0x14 field_14 (u32)`, `+0x28 fval_28 (u32)`, `+0x4C field_4c (u32)`.

## Semantics
1. Allocates `first = btlActionReflect_func_00226b2c(*0x00434290, (s16)param0, 0, param1)`.
2. If `keep_flags == 0`, sets `first->flags_05 |= 4`.
3. Writes `first->kind_04 = 0x21`, `first->field_14 = param2`, `first->fval_28 = val1_bits`, `first->field_4c = param3`.
4. Allocates `second = btlActionReflect_func_00226b2c(*0x00434290, (s16)(param0 + delay_delta), 0, param1)`.
5. If `keep_flags == 0`, sets `second->flags_05 |= 4`.
6. Writes `second->kind_04 = 0x22`, `second->field_14 = param2`, `second->fval_28 = val2_bits`, `second->field_4c = 0`.
7. Returns `1`.

## Validation Results
- **Candidate compiled size**: `188` bytes (`.rodata`: `0` bytes; original `192` B)
- **Candidate SHA-256**: `1071064bc80917ddf789231cf4ccc59ff0056b22899d952e1796b11e18f09e92`
- **Differential runner**: `python tools/h18_0023c4c4_experiment.py --output build/agent-work/h18-0023c4c4/self --overwrite` -> `passed: true` (`10/10` cases: 4 targeted + 6 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0023c4c4_experiment.py` -> `3 passed in 6.16s` (`10/10` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `skip_first_flag_or` (omit `first->flags_05 |= 4u;`)
2. `wrong_first_kind_20` (`0x21u` -> `0x20u`)
3. `swap_val1_val2` (`first->fval_28 = val2_bits`)
4. `skip_sxth_on_second_delay` (omit `static_cast<s16>`)
5. `wrong_second_field_4c_nonzero` (`0u` -> `param3`)
6. `wrong_return_zero` (`return 1u;` -> `return 0u;`)

## Limitations
- Single callee (`btlActionReflect_func_00226b2c` at `0x00226B2C`) is stubbed with `bx lr` at its `code.bin` VA with argument tracing and controlled `node1`/`node2` returns.
- `val1_bits`/`val2_bits` are typed `u32` to match the original's integer stack slot ABI under hard-float ARMv6K AAPCS.
- Null action manager or null node pointers are not tested because the original dereferences them unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
