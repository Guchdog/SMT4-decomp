# `battle_func_0022a76c` (`0x0022a76c`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0022a76c..0x0022a824` (`184` bytes: `180` bytes ARM instructions + `4`-byte literal pool `0x44a0` at `0x0022a820`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/leaf_batch31_c.cpp` (`battle_func_0022a76c`, line 366, `non_matching` in `config/functions.csv`)
- **Existing candidate check**: No prior `h18_0022a76c*` candidate/experiment/test/doc existed.

## ABI & Signature
```cpp
extern "C" u32 h18_0022a76c_candidate(u32 arg0, u32 arg1, u32 arg2);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `BattleUiContext`: `+0x2230 field_2230 (u32)`, `+0x44A0 flags_44a0 (u32)`.

## Semantics
1. Calls `ctx = ui_func_00293c98()` (`0x00293C98`).
2. If `(ctx->flags_44a0 & 0x140) != 0`, returns `0`.
3. If `arg1 != 0`:
   - Returns `btlHelp_func_0022a640(1, 0, arg0, ctx->field_2230, arg1, arg2, 0x0D)` (`0x0022A640`).
4. Calls `ctx = ui_func_00293c98()` a second time (`0x00293C98`).
5. If `(ctx->flags_44a0 & 0x140) != 0`, returns `0`.
6. Returns `btlHelp_func_0022a640(0, 0, arg0, ctx->field_2230, 0, arg2, -1)` (`0x0022A640`).

## Validation Results
- **Candidate compiled size**: `192` bytes (`.rodata`: `0` bytes; original `184` B)
- **Candidate SHA-256**: `d5817332d281038501a95b10e4b3da625bdeb6088681caed418e63957ca5e43a`
- **Differential runner**: `python tools/h18_0022a76c_experiment.py --output build/agent-work/h18-0022a76c/self --overwrite` -> `passed: true` (`11/11` cases: 5 targeted + 6 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0022a76c_experiment.py` -> `3 passed in 5.57s` (`11/11` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_skip_mask` (`0x140u` -> `0x40u`)
2. `wrong_mode1_last_arg` (`0x0D` -> `0x0C`)
3. `skip_second_ctx_call` (omit second `ctx = ui_func_00293c98();`)
4. `wrong_mode0_last_arg` (`-1` -> `0`)
5. `wrong_skip_return_value` (`return 0u;` -> `return 1u;`)
6. `wrong_mode1_a0` (`a0 = 1u` -> `0u`)

## Limitations
- Both callees (`ui_func_00293c98` at `0x00293C98` and `btlHelp_func_0022a640` at `0x0022A640`) are stubbed with `bx lr` at their `code.bin` VAs with argument/stack tracing and controlled return values.
- Null context pointer returns from `ui_func_00293c98` are not tested because the original dereferences them unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
