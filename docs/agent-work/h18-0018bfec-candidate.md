# H18 Candidate: `Result_Calc` (`0x0018BFEC`)

## Summary

- **Target**: `Result_Calc` at `0x0018BFEC..0x0018F178` (`12,684 B` in `extracted/exefs/code.bin`)
- **Candidate**: `experiments/semantic_equivalence/h18_0018bfec_candidate.cpp` (`17,024 B` compiled ARMv6K `.text`, `23 B` `.rodata`)
- **Runner**: `tools/h18_0018bfec_experiment.py`
- **Tests**: `tests/test_h18_0018bfec_experiment.py`

## Recovered Contract & ABI

- **Signature**: `s32 h18_0018bfec_candidate(void* task_ctx)`
  - Ignores incoming `r0` (`task_ctx`), reads `g_ResultManager.work` at `0x0044DC20`.
  - Returns `0` immediately (without incrementing `work + 0x3544`) if `work == nullptr` or `script_vm_func_00296cbc(work) == 0`.
  - Otherwise updates `ui_func_002bf9f0(work + 0x3F4)` and `ui_func_002bf9f0(work + 0x480)`, dispatches on the 20-case switch at `work + 0x352C` (`0..19`, with `>= 20` falling through to epilogue), increments `*(s32*)(work + 0x3544)`, and returns `0`.
- **Switch & Sub-State Machines**:
  - **Cases 0–4**: Battle/quest result entry, digit sprite layout for hero + 3 active party demons (`work + 0x35B4`), fade-in polling (`+0x8A`), and initial reveal.
  - **Case 5**: 64-bit Q12 fixed-point EXP bar animation (`work + 0xD2D8`, `0xD3A0`) for hero and 24 stock demon slots, level-up detection, skill/mutation/evolution flags (`+0x608..0x61E`), and Thumb `qsort` (`0x002B7F0A`) of the 25 `0x620`-byte unit entries at `work + 0x3654` using `camp_func_00217590`.
  - **Cases 6–10**: Confirmation, party talk-icon setup, loop over leveled units (`work + 0xCF78` vs `work + 0xCF74`), hero stat-point allocation (`camp_func_0029fae8`), and state 10 (`script_vm_func_002041f4`).
  - **Cases 11–16**: Demon level-up dialogue (`"battle/DevilMsg/%s.mbm"` via TBB `0x25` lookup), skill learning into empty slots (Case 13), skill replacement with compaction (Case 14), skill mutation prompt & confirmation (Case 15), and evolution (Case 16), including exact fallthrough from Case 11 subcase `0` into subcase `1`.
  - **Cases 17–19**: `Ui_StatusScreenSkills` (Case 17), Macca/gauge animation with Case 18 subcase `0 -> 1` fallthrough, and final close/transition to state `0x14` (Case 19).

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_0018bfec_experiment.py`: `3 passed` (differential + negative controls, overwrite guard, `--help` non-writing check).
- `python tools/h18_0018bfec_experiment.py --output build/agent-work/h18-0018bfec/self --overwrite`: `passed: true` (`43/43` Unicorn ARMv6K differential cases covering all 20 switch states and `2` random fuzz cases; `6/6` compiled negative-control mutants detected).

## Limitations

- All 135 external callees (`134` ARM + `1` Thumb `qsort`) are stubbed at their pinned `code.bin` VAs with deterministic memory/return effects and argument/register/VFP tracing.
- `0x002AA504` (`__aeabi_uldivmod`) is executed/stubbed without trace recording because GCC compiles `u64 / 60ULL` and `u64 / 20ULL` to inline `umull` multiply-high sequences.
