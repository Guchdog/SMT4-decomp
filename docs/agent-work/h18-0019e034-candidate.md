# H18 Candidate: `btlUI_Calc` (`0x0019E034..0x0019F2D8`, 4772 B)

## Summary

- **Candidate:** [h18_0019e034_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_0019e034_candidate.cpp) (`h18_0019e034_candidate`)
- **Runner:** [h18_0019e034_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_0019e034_experiment.py)
- **Tests:** [test_h18_0019e034_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_0019e034_experiment.py)
- **ABI:** `s32 h18_0019e034_candidate(void* task_ctx)` (ARM AAPCS; preserves `{r4-fp, lr}` and `{d8}`; returns `0`).

## Recovered Behavior

1. Extracts `work = ui_func_002c0ac8(task_ctx)`, loads `buf = *(u8**)(0x00439C88 + 0x20)`, and checks 9-slot readiness via `ui_func_002a63f8(0x14, 0..4)` and `ui_func_002a63f8(0x15, 0..3)`, returning `0` early if `buf == nullptr` or `< 9`.
2. Updates UI subsystems (`ui_func_00206a1c`, `ui_func_001f52e8`, `Camp_DrawStereoViews`, `battle_func_00205b64`) and advances the `buf + 0xC9D8` / `0xC9E0` / `0xC9DC` timer, firing `camp_func_0017fac4()` on expiration.
3. Iterates 12 UI slots (`buf + i * 0x14C`, `0xE0AC..0xE1F4`) handling states `2`, `3` (VFP angle step `0.15707963705062866f`), and `4` (setting `0xE1CC` and `*E1F4 |= 0x02000000u`).
4. Dispatches `ui_func_0033d324`, clears `buf + 0x7E4B` when `buf + 0x7EC0` reaches state `0xE`, and runs the 17-entry mode switch on `*(u32*)(buf + 0x7E38)` (`0..16`), including mode `7` (`ui_func_003aed84` + `0x2000` unit loop), mode `8` (`PartyPanel_DrawAndCalc` / `Camp_Calc` dispatch), mode `12` (`camp_func_00337c40`), mode `14` (cursor/position debug adjustment), mode `15` (`aapcs-vfp` `camp_func_0028a338` and `camp_func_0028a210` with sprite lookup), and mode `16` (teardown freeing `buf + 0x7E20`, `buf`, and calling `battle_func_002c45b8`).
5. Computes the `buf + 0x5CF0` / `0x5CEC` oscillation wave using `aapcs-vfp` `ui_func_002b740c(angle)` and updates `buf + 0x5CE4` / `0x5CE8`.

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_0019e034_experiment.py`: 3 passed.
- `python tools/h18_0019e034_experiment.py --output build/agent-work/h18-0019e034/self --overwrite`: `passed: true` (`candidate_size_bytes: 4788`, `rodata_size_bytes: 20`, 8/8 direct Unicorn differential cases, 5/5 negative-control compiled mutants detected).

## Limitations

- All 84 external callees are stubbed at their pinned `code.bin` VAs with deterministic memory/return effects and full register, VFP `s0..s2`, and stack-word tracing.
- Registered as `calc_fn` by `btlUI_Init` (`0x001A8548`); caller is not executed directly in this runner.
