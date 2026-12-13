# H18 Candidate: `Btl_CameraCalc` (`0x003D3DD4..0x003D58C4`, 6896 B)

## Summary

- **Candidate:** [h18_003d3dd4_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_003d3dd4_candidate.cpp) (`h18_003d3dd4_candidate`)
- **Runner:** [h18_003d3dd4_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_003d3dd4_experiment.py)
- **Tests:** [test_h18_003d3dd4_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_003d3dd4_experiment.py)
- **ABI:** `void h18_003d3dd4_candidate(void* camera, void* btl_ctx)` (ARM AAPCS; preserves `{r4-fp, lr}` and `{d8}`).

## Recovered Behavior

1. Checks `btl_ctx->p28 + 0x14C == 2` and `battle_func_002ae3f0` unit state (`+0x45`), updating `btl_ctx` flags (`0x80` / `0x1000`) from `cam_work + 0x44A0`.
2. Initializes `btl_ctx` counters (`+0x10`, `+0x18`, `+0x1C`), clears `cam_work + 0x48B8`, queries `camp_func_002475e4`, and populates up to `0x85` action entries via `ui_func_003cf724`.
3. Loops over action entries, dispatching `ui_func_002283b4` and switching on `v_28` (`0..16`), including `aapcs-vfp` call to `Btl_ActionCalc` (`s0 = 1.0f` + 8 stack-word args), `r7` slot processing, and random follow-up selection via `script_vm_func_0023ec3c`.
4. Performs post-loop UI/script/camera state updates (`0x004342C8..0x0043434C`, `0x00435D18`, `0x00439CA8`), including VFP `f32 * 100.0f` -> `s32` conversions for `battle_func_0023f3d8` when `state_634 & 0x100` is set.

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_003d3dd4_experiment.py`: 3 passed.
- `python tools/h18_003d3dd4_experiment.py --output build/agent-work/h18-003d3dd4/self --overwrite`: `passed: true` (`candidate_size_bytes: 7556`, 7/7 direct Unicorn differential cases, 5/5 negative-control compiled mutants detected).

## Limitations

- All 62 external callees are stubbed at their pinned `code.bin` VAs with deterministic memory/return effects and full register, VFP `s0`, and stack-word tracing.
- Single caller at `0x003D26F8` (`battle_func_003d236c+0x38c`) is not executed directly in this runner.
