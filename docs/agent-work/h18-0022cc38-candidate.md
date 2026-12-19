# `func_0022cc38` (`0x0022cc38`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0022cc38..0x0022ccec` (`180` bytes: `168` bytes ARM instructions + `12`-byte literal pool: `0x0044ce08`, `0x3e7`, `0x0044cdf0`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/leaf_batch31_c.cpp` (`func_0022cc38`, `non_matching` in `config/functions.csv`)
- **Existing candidate check**: No prior `h18_0022cc38*` candidate/experiment/test/doc existed.

## ABI & Signature
```cpp
extern "C" void* h18_0022cc38_candidate(void* unused, s32 target_id);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `StaticLookupEntry`: `+0x00 id (s16)`, `+0x02 payload[0x20]`, size `0x22`.
  - `DynamicLookupItem`: `+0x20 id (s16)`.
  - `FallbackHolder` (`0x0044CDF0`): `+0x04 fallback (void*)`.

## Semantics
1. If `target_id >= 100`:
   - Scans `table = 0x0044CE08` for `i = 0..998` (`0x3E7` entries, stride `0x22`):
     - If `table[i].id == -1`, returns `*(void**)0x0044CDF4`.
     - If `table[i].id == target_id`, returns `table[i].payload` (`&table[i] + 2`).
   - Falls back to `*(void**)0x0044CDF4`.
2. Else (`target_id < 100`):
   - Loops `i = 0; i < script_vm_func_0024f7e8(); ++i` (`0x0024F7E8`, re-evaluated each iteration):
     - Calls `item = camp_func_0024f7a8(i)` (`0x0024F7A8`).
     - If `item->id == -1`, returns `*(void**)0x0044CDF4`.
     - If `item->id == target_id`, returns `item`.
   - Falls back to `*(void**)0x0044CDF4`.

## Validation Results
- **Candidate compiled size**: `184` bytes (`.rodata`: `0` bytes; original `180` B)
- **Candidate SHA-256**: `9167da10efff6a056616b0d53fc3f15ea7df9b5eb19baf72493bb750e546bfe0`
- **Differential runner**: `python tools/h18_0022cc38_experiment.py --output build/agent-work/h18-0022cc38/self --overwrite` -> `passed: true` (`14/14` cases: 8 targeted + 6 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0022cc38_experiment.py` -> `3 passed in 6.30s` (`14/14` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_threshold_101` (`100` -> `101`)
2. `return_static_base_instead_of_payload` (`table[i].payload` -> `&table[i]`)
3. `ignore_static_sentinel` (`id == -1` -> `id == -2` in static path)
4. `wrong_static_limit_998` (`kStaticTableCount = 999` -> `2`, tested with hit at index 2)
5. `ignore_dyn_sentinel` (`id == -1` -> `id == -2` in dynamic path)
6. `return_null_instead_of_fallback` (`return GetFallback();` -> `return nullptr;` in static sentinel branch)

## Limitations
- Both dynamic lookup callees (`script_vm_func_0024f7e8` at `0x0024F7E8` and `camp_func_0024f7a8` at `0x0024F7A8`) are stubbed with `bx lr` at their `code.bin` VAs with argument tracing and controlled returns.
- Null dynamic item pointers from `camp_func_0024f7a8` are not tested because the original dereferences `item+0x20` unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
