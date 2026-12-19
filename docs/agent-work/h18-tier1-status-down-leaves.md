# H18 Tier 1 Batch J: `src/ui/status_down.cpp` pure-leaf verification

## Summary

- **Batch**: `h18_tier1_status_down_leaves`
- **Source module**: `src/ui/status_down.cpp` (28 zero-`BL`/`BLX` `non_matching` `StatusDown_*` functions)
- **Standalone batch TU**: [`experiments/semantic_equivalence/h18_tier1_status_down_leaves.cpp`](../../experiments/semantic_equivalence/h18_tier1_status_down_leaves.cpp)
- **Differential runner**: [`tools/h18_tier1_status_down_leaves_experiment.py`](../../tools/h18_tier1_status_down_leaves_experiment.py)
- **Pytest suite**: [`tests/test_h18_tier1_status_down_leaves_experiment.py`](../../tests/test_h18_tier1_status_down_leaves_experiment.py)
- **Self-check report**: `build/agent-work/h18-tier1-status-down-leaves/self/report.json`

## Hashes and sizes

| Artifact | Value |
| --- | --- |
| Pinned `extracted/exefs/code.bin` SHA-256 | `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` |
| Batch TU SHA-256 | `10bdb1f0dd9c50b7230f5b778b98e4b2ea606eb05f1de4675903373fcf6c3a71` |
| Compiled object SHA-256 | `9b44abfad7a1073cad4a4be1440231ed15c6e8f2ded5b8a038031b0314161672` |
| Compiled `.text` SHA-256 | `b0df5bdeb9347843facea08a9f2dae8f25792dd675a8b95fe08cd61149ed6af3` |
| Original bytes (28 functions) | `1,148` B |
| Compiled ARMv6K bytes (28 functions) | `2,276` B |

## Validation results

- **Compiled symbols**: `28` / `28`
- **Differential pass**: `28` / `28` passed, `0` skipped
- **Differential cases**: `163` total (5 base cases including exact `count == 8` boundary, plus targeted `state_override` and `null_work=True` cases for state predicates and null-guarded getters/setters)
- **ABI checks**: `sp`, callee-saved GPRs (`r4–r11`), and VFP callee-saved regs (`d8–d15`) verified on every case
- **Pytest**: `3 passed in 6.80s` (`python -m pytest -p no:faulthandler -q tests/test_h18_tier1_status_down_leaves_experiment.py`)

## Negative controls

All `5` / `5` executable mutants were detected against the pinned original:

| Mutant | Target | Mutation | Detected |
| --- | --- | --- | --- |
| `wrong_sound_id_val` | `StatusDown_SetActiveSoundId` | `work->active_sound_id = id + 1;` | `true` |
| `wrong_state20_cmp` | `StatusDown_IsState20` | `work->state == 0x15;` | `true` |
| `wrong_sub_ids_a_max` | `StatusDown_SetSubIdsA` | `if (count > 7)` | `true` |
| `wrong_visibility_val` | `StatusDown_SetVisibility` | `work->visibility_flag = val ^ 1;` | `true` |
| `wrong_flag412_val` | `StatusDown_SetFlag412` | `work->flag_412 = val ^ 1;` | `true` |

## Limitations

- Covers only the `28` zero-`BL`/`BLX` `non_matching` `StatusDown_*` functions in `src/ui/status_down.cpp`; the remaining `31` non-leaf functions are out of scope for this leaf pack.
- Three tail-called externs are stubbed with `bx lr` and traced for argument/call equivalence:
  - `AsdMem_Copy` (`0x002C5FF4`)
  - `camp_func_0029f248` (`0x0029F248`, synthetic return `0x1234`)
  - `StatusDown_SetupTouchRegions` (`0x0026B0D0`, mangled as `_ZN4smt42ui28StatusDown_SetupTouchRegionsEv` from `include/ui/status_down.h`)
- Standalone batch TU is semantic verification evidence only; `config/functions.csv` is unchanged and compiled bytes (`2,276` B vs `1,148` B) are not byte-matching.
