# `func_00238b30` (`0x00238b30`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x00238b30..0x00238be8` (`184` bytes ARM instructions, no literal pool)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `config/functions.csv` (`func_00238b30`, `non_matching`)
- **Existing candidate check**: No prior `h18_00238b30*` candidate/experiment/test/doc existed.

## ABI & Signature
```cpp
extern "C" u32 h18_00238b30_candidate(
    const KeyBuffer* keys, PatternNode** node_ptr, u32 start, u32 count);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `KeyBuffer`: `+0x00 data (const u16*)`.
  - `PatternNode`: `+0x04 next (PatternNode*)`, `+0x0A key (u16)`.
  - `AltKeyEntry`: `+0x02 alt0 (u16)`, `+0x04 alt1 (u16)`, `+0x06 alt2 (u16)`.

## Semantics
1. Computes `end = start + count` (unsigned 32-bit comparison).
2. Loops `i = start; i < end; ++i`:
   - Reads `actual = keys->data[i]` and `expected = (*node_ptr)->key`.
   - If `actual != expected`:
     - Calls `alt = LookupAltKeys(expected)` (`0x00238BE8`).
     - Returns `0` if `alt == nullptr`, or if `alt0 == 0`, or if `actual != alt0` and (`alt1 == 0` or (`actual != alt1` and (`alt2 == 0` or `actual != alt2`))).
   - Advances `*node_ptr = (*node_ptr)->next`.
3. Returns `1` (including when `count == 0`).

## Validation Results
- **Candidate compiled size**: `184` bytes (`.rodata`: `0` bytes; original `184` B — exact size match)
- **Candidate SHA-256**: `6815b8ea19715f2b4dec55d9d617940abd06cec173d821345299a8b2c0f4c008`
- **Differential runner**: `python tools/h18_00238b30_experiment.py --output build/agent-work/h18-00238b30/self --overwrite` -> `passed: true` (`15/15` cases: 9 targeted + 6 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_00238b30_experiment.py` -> `3 passed in 5.55s` (`15/15` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `skip_alt0_zero_guard` (`if (alt->alt0 == 0u)` disabled, tested with `actual == 0`)
2. `ignore_alt1_zero_stops` (`if (alt->alt1 == 0u)` disabled, tested with `alt1 == 0 && actual == alt2`)
3. `ignore_alt2_match` (reject `alt2` match)
4. `skip_node_advance` (omit `*node_ptr = (*node_ptr)->next;`)
5. `wrong_empty_return` (`return 1u;` -> `return 0u;`)
6. `wrong_alt_null_returns_1` (`if (alt == nullptr)` returns `1u`)

## Limitations
- Single callee (`LookupAltKeys` at `0x00238BE8`) is stubbed with `bx lr` at its `code.bin` VA with argument tracing and controlled `AltKeyEntry` table returns.
- Null `keys`, `node_ptr`, and `*node_ptr` pointers are not tested because the original dereferences them unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
