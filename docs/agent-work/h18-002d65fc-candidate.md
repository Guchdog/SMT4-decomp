# `camp_func_002d65fc` (`0x002d65fc`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002d65fc..0x002d669c` (`160` bytes: `156` B ARM code at `0x002d65fc..0x002d6694` + `4` B literal pool `0x0043DA28` at `0x002d6698`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002d65fc*` candidate/experiment existed (`config/functions.csv` lists `non_matching`, `src/engine/leaf_batch31_c.cpp`).

## ABI & Signature
```cpp
extern "C" void h18_002d65fc_candidate(u32 enable);
```
- AAPCS ARM; takes `enable` in `r0`, preserves `r4..r11`, `d8..d11`, `sp`, and returns void.
- `static_assert`s enforce `CampWidget` size (`0x8C`: `+0x0C field_0c`, `+0x10 field_10`, `+0x14 field_14`, `+0x3A mode_3a`, `+0x3C hidden_3c`), `CampWork` (`+0x37C widgets[2]`, `+0x4C8 flag_4c8`), and `CampMgr` (`+0x04 work`).

## Semantics
1. Reads `work = ((CampMgr*)0x0043DA28)->work` and stores `work->flag_4c8 = static_cast<u8>(enable)`.
2. If `enable != 0`: clears `work->widgets[i].hidden_3c = 0` for `i = 0, 1` and returns.
3. If `enable == 0`: for `i = 0, 1`, sets `mode_3a = 2`, calls `0x00296154(&work->widgets[i], 0x12, 0)`, sets `hidden_3c = 1`, and zeroes `field_0c`, `field_10`, `field_14`.

## Validation Results
- **Candidate compiled size**: `152` bytes (`.rodata`: `0` bytes; smaller than original `160` B including literal pool)
- **Candidate SHA-256**: `0da190679b5ffc4573b30be22b667b0cbab1a61f6e4e776ef7e589bd9468f8ea`
- **Differential runner**: `python tools/h18_002d65fc_experiment.py --output build/agent-work/h18-002d65fc/self --overwrite` -> `passed: true` (`10/10` cases: `4` targeted + `6` randomized; all `abi_ok`, `parity_ok`, full `0x500`-byte `CampWork` SHA-256 & `0x00296154` trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002d65fc_experiment.py` -> `3 passed in 6.97s` (`10/10` differential cases with `--seed 29 --cases 6`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `wrong_flag_4c8_invert` (`static_cast<u8>(enable)` -> `static_cast<u8>(enable == 0u)`)
2. `wrong_enable_hidden_val` (`hidden_3c = 0u` -> `1u`)
3. `wrong_disable_mode_3a` (`mode_3a = 2u` -> `1u`)
4. `wrong_cmd_id` (`0x12u` -> `0x13u` in `0x00296154` call)
5. `skip_clear_field_14` (omits `w->field_14 = 0u;`)

## Limitations
- Direct callee `0x00296154` is stubbed with full argument tracing.
- Null `mgr->work` pointer is unguarded matching the original binary.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
