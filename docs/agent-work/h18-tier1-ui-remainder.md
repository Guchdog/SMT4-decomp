# H18 Tier 1 Batch Q: Remaining `src/ui/` `non_matching` sweep

## Summary

- **Batch**: `h18_tier1_ui_remainder`
- **Source modules** (`31` `non_matching` functions, `12,032` B total across `6` remaining `src/ui/` files):
  - `src/ui/tbb_loader.cpp` (`5` funcs, `444` B)
  - `src/ui/battle_hud.cpp` (`7` funcs, `324` B)
  - `src/ui/result.cpp` (`3` funcs, `788` B)
  - `src/ui/status.cpp` (`7` funcs, `2,252` B)
  - `src/ui/save_load.cpp` (`8` funcs, `4,300` B)
  - `src/ui/ui_runtime2.cpp` (`1` func, `3,924` B — `ui_func_001e989c`, honestly deferred due to 6,032-line TU)
- **Standalone batch TU**: [`experiments/semantic_equivalence/h18_tier1_ui_remainder.cpp`](../../experiments/semantic_equivalence/h18_tier1_ui_remainder.cpp)
- **Differential runner**: [`tools/h18_tier1_ui_remainder_experiment.py`](../../tools/h18_tier1_ui_remainder_experiment.py)
- **Pytest suite**: [`tests/test_h18_tier1_ui_remainder_experiment.py`](../../tests/test_h18_tier1_ui_remainder_experiment.py)
- **Self-check report**: `build/agent-work/h18-tier1-ui-remainder/self/report.json`

## Hashes and sizes

| Artifact | Value |
| --- | --- |
| Pinned `extracted/exefs/code.bin` SHA-256 | `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` |
| Batch TU SHA-256 | `f2fa72390983dc127b700f8683e1d27af810cc24b0f13af0c5c9c52e8e9103d7` |
| Compiled object SHA-256 | `ce93227274e8bcc05870e6dff09367652854c17b4f0b0a1b2bab73faadf48331` |
| Compiled `.text` SHA-256 | `9a83f389bbe177d7f564cc3e8952b56309d4b31566d8f147567036283ecc43f7` |
| Total `.text` / `.rodata` | `57,052` B / `268` B (`53` symbols, `69` stubs, `1` Thumb stub) |
| Verified functions original bytes (`18` funcs) | `2,824` B |
| Verified functions compiled ARMv6K bytes (`18` funcs) | `2,468` B |

## Validation results

- **Differential pass**: `18` / `31` passed (`13` honestly deferred, incl. `ui_runtime2.cpp::ui_func_001e989c`)
- **Differential cases**: `120` total (`4` cases per compiled function with `seed=18`)
- **ABI checks**: `sp`, callee-saved GPRs (`r4–r11`), and VFP callee-saved regs (`d8–d11`) verified on every passing function
- **Single standalone TU adjustment**: aligned `engine_func_002c5978` declaration in `h18_tier1_ui_remainder.cpp` to `s32`/`const void*` to reconcile `tbb_loader.cpp` and `result.cpp` (no edits to `src/`)
- **Pytest**: `3 passed in 79.29s` (`python -m pytest -p no:faulthandler -q tests/test_h18_tier1_ui_remainder_experiment.py`)

## Negative controls

All `5` / `5` executable mutants (5 distinct passing functions) were detected against the pinned original:

| Mutant | Target | Detected |
| --- | --- | --- |
| `mutate_SaveLoadProcess_Init_0x100_to_0x101` | `SaveLoadProcess_Init` | `true` |
| `mutate_SaveLoadProcess_Read_0x100_to_0x101` | `SaveLoadProcess_Read` | `true` |
| `mutate_SaveLoadProcess_Close_0x100_to_0x101` | `SaveLoadProcess_Close` | `true` |
| `mutate_func_003efa48_0x0D00_to_0xd01` | `func_003efa48` | `true` |
| `mutate_func_003efacc_1_to_2` | `func_003efacc` | `true` |

## Deferred functions (`13` / `31`)

- `src/ui/ui_runtime2.cpp`: `ui_func_001e989c` (`0x1e989c`, `3,924` B) — `deferred_large_tu_ui_runtime2_6032_lines`
- `src/ui/tbb_loader.cpp`: `IfTouch_Init` (`0x10299c`, `260` B)
- `src/ui/result.cpp`: `Result_Init` (`0x29bc38`, `368` B)
- `src/ui/save_load.cpp`: `saveLoadUI_Init` (`0x191eac`, `208` B), `saveLoadUI_DrawMain` (`0x1c897c`, `940` B), `saveLoadUI_Calc` (`0x202950`, `1,256` B)
- `src/ui/status.cpp`: `Status_DrawBackUp` (`0x1cddf8`, `516` B), `StatusBustUp_Init` (`0x223a90`, `248` B), `StatusCamera_Init` (`0x258e38`, `480` B), `Status_Destroy` (`0x289158`, `112` B), `Status_HandleLRPrompt` (`0x293d64`, `204` B), `Status_UpdateAffinityTable` (`0x293e4c`, `520` B), `Status_GetCalculatedScale` (`0x295010`, `172` B)

## Limitations

- Generic synthetic seeding with `bx lr` callee stubs (task-name C-string normalization applied for `AsdTask_CreateCalc`/`AsdTask_CreateDraw`/`engine_func_002c5978`).
- Standalone batch TU is semantic verification evidence only; `config/functions.csv` is unchanged and compiled bytes (`2,468` B vs `2,824` B for the 18 verified functions) are not claimed as byte-matching.
