# H18 Tier 1 Batch N: `src/ui/window.cpp`

## Summary

- **Batch**: `h18_tier1_window`
- **Source module**: `src/ui/window.cpp` (`34` `non_matching` functions, `12,176` B total)
- **Standalone batch TU**: [`experiments/semantic_equivalence/h18_tier1_window.cpp`](../../experiments/semantic_equivalence/h18_tier1_window.cpp)
- **Differential runner**: [`tools/h18_tier1_window_experiment.py`](../../tools/h18_tier1_window_experiment.py)
- **Pytest suite**: [`tests/test_h18_tier1_window_experiment.py`](../../tests/test_h18_tier1_window_experiment.py)
- **Self-check report**: `build/agent-work/h18-tier1-window/self/report.json`

## Hashes and sizes

| Artifact | Value |
| --- | --- |
| Pinned `extracted/exefs/code.bin` SHA-256 | `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` |
| Batch TU SHA-256 | `65082187b2267adcc8108dfae000eb3338dc3c65acfb4d14d9d05dc48b73969a` |
| Compiled object SHA-256 | `324ad1ffecdfeae25c0b635be1170614d87e3fb2572743864edf7dcd5ff123a4` |
| Compiled `.text` SHA-256 | `c6e85f12084b410677c83f2afcc3434f836928985d0a752e23bae8cb49289e63` |
| Total `.text` / `.rodata` | `11,364` B / `305` B (`36` symbols, `83` stubs, `1` Thumb stub) |
| Verified functions original bytes (`21` funcs) | `4,036` B |
| Verified functions compiled ARMv6K bytes (`21` funcs) | `3,764` B |

## Validation results

- **Differential pass**: `21` / `34` passed (including all 6 `*_Init` window constructors), `13` honestly deferred
- **Differential cases**: `132` total (`4` cases per compiled function: boundary, nominal, negative/flag, randomized with `seed=18`)
- **ABI checks**: `sp`, callee-saved GPRs (`r4–r11`), and VFP callee-saved regs (`d8–d11`) verified on every passing function
- **Task name normalization**: `AsdTask_CreateCalc` and `AsdTask_CreateDraw` `r0` task-name string pointers are compared by null-terminated C-string content rather than raw `.rodata` address
- **Globals mapped to pinned `code.bin` VAs**: `g_ComWinWork` (`0x0043E0F8`), `g_GuestWinWork` (`0x0043E110`), `g_InfoWinWork` (`0x0043E128`), `g_PlaceWinWork` (`0x0043E140`), `g_RunWinWork` (`0x0043E158`), `g_SearchWinWork` (`0x0043E170`)
- **Extra externs mapped**: `UiSpriteGroup_Init` (`0x002C3344`), `UiSpriteGroup_BindTable` (`0x002C32F8`), `AsdString_Strcpy` (`0x002C5FF4`), `__aeabi_memclr4` (`0x002C4B30` stub)
- **Pytest**: `3 passed in 19.45s` (`python -m pytest -p no:faulthandler -q tests/test_h18_tier1_window_experiment.py`)

## Negative controls

All `5` / `5` executable mutants were detected against the pinned original:

| Mutant | Target | Detected |
| --- | --- | --- |
| `wrong_comwin_setstate_slot6` | `ComWin_SetState` | `true` |
| `wrong_infowin_setstate_cmp` | `InfoWin_SetState` | `true` |
| `mutate_InfoWin_UpdateTimer_0xF65_to_0xf66` | `InfoWin_UpdateTimer` | `true` |
| `mutate_PlaceWin_Dismiss_8_to_9` | `PlaceWin_Dismiss` | `true` |
| `mutate_PlaceWin_CheckState_8_to_9` | `PlaceWin_CheckState` | `true` |

## Limitations and deferred breakdown

- `13` / `34` functions are honestly deferred under generic synthetic seeding and `bx lr` stubs:
  - `1` missing compiled symbol (`GuestWin_Calc`, `0x0011b128` — referenced as extern `GuestWin_Calc_0011b128`)
  - `1` write-count diff (`PlaceWin_ShowMessage`, `0x00263978`: `5` vs `8` writes under stubbed `AsdMem_Zero`/`AsdString_Strcpy`)
  - `11` unmapped reads under generic seeding (`ComWin_ProcessDialog`, `ComWin_DrawUp`, `GuestWin_DrawUp`, `InfoWin_DrawUp`, `RunWin_DrawDownAndCalc`, `SearchWin_DrawUpAndCalc`, `PlaceWin_SetPos`, `PlaceWin_SetScale`, `PlaceWin_IsActive`, `PlaceWin_Calc`, `SearchWin_IsActive`)
- Standalone batch TU is semantic verification evidence only; `config/functions.csv` is unchanged and compiled bytes (`3,764` B vs `4,036` B for the 21 verified functions) are not claimed as byte-matching.
