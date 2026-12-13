# `btlMain_DrawDown` Span (`0x0020EEE8..0x0020F35C`) Semantic Candidate

## Summary

Reconstructed all three entry points packed inside the `btlMain_DrawDown` span (`0x0020EEE8..0x0020F35C`, 1140 B in `extracted/exefs/code.bin`) as standalone, readable C++20 functions in [h18_0020eee8_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_0020eee8_candidate.cpp), and verified semantic equivalence against the pinned original binary (`sha256: 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`) using an offline Unicorn ARMv6K differential runner.

## Entry Points & Contracts

| Entry | Original Address | Orig Size | Candidate Symbol | Cand Size | Contract Summary |
| --- | --- | --- | --- | --- | --- |
| A | `0x0020EEE8` | 852 B | `h18_0020eee8_dtor` | 1008 B | Tears down `BtlMainWork` (`*(BtlMainGlobals*)0x00435D90`): marks teardown flags (`+0x60 = 1`, `+0x49F0 = 1`), calls `0x001A9948`, `0x0026ABC0(0)`, conditional `0x001E1774(work)` if `*(u32*)0x00439CA8 != 0`, `0x0029B310`, waits on handle `+0x49EC` via `0x002C42FC` (calling `0x002C5468` if `< 0`), calls `0x002C41E8(&work->field_49ec)` and closes `+0x49EC` via `svc #0x23` if non-zero, tears down `+0x49F8`, `+0x49F4`, `+0x4394` (via `0x00288990` + vtable slot 1), `0x003391E4(work)`, `0x00337C68(work)`, clears `+0x2230..+0x2254`, `+0x4A44..+0x4A4C`, `+0x2310`, `+0x1E88`, `+0x1FC0`, `+0x1E98`, `+0x1FBC`, `aux_ptr_04`, `aux_ptr_08`, loops `i = 0..41` over `+0x2134[i]` via `0x00295208`, calls `0x00310B24`, `0x00252630`, `0x00295E48(1)`, conditionally calls `0x002C45B8(work->field_0000, 0)` if `0x002BF41C(work->field_0000) != 0`, and frees/clears `globals->work` via `0x002C4360`. |
| B | `0x0020F23C` | 8 B | `h18_0020f23c_noop` | 8 B | Ignores `task_ctx` and returns `0`. |
| C | `0x0020F244` | 280 B | `h18_0020f244_draw_down` | 316 B | Reads `work = *(BtlMainWork**)0x00435D90` (`draw_down_target` at `+0x4A10`) and `mgr = *(RenderManager**)0x0044EA00`. Acquires target `1` via `ui_func_002c5f7c(1, 0)`, pushes onto `mgr->target_stack` (`+0x124C`), invokes `ui_func_002c3ba8(mgr)`, `ui_func_002c1d3c(mgr, 0)`, `ui_func_002c0b1c` (`r0..r3 = draw_down_target`, `aapcs-vfp` `s0..s4 = {0.0f, 0.0f, 320.0f, 240.0f, 0.0f}`), `ui_func_0025b988()`, pops `mgr->target_stack`, and returns `0`. |

## Verification

- **Runner:** [h18_0020eee8_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_0020eee8_experiment.py)
- **Tests:** [test_h18_0020eee8_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_0020eee8_experiment.py)

Commands run after final edits:
- `python tools/h18_0020eee8_experiment.py --output build/agent-work/h18-0020eee8/self --overwrite`:
  `passed: true`, `candidate_size_bytes: 1332` (`dtor`: 1008, `noop`: 8, `draw_down`: 316), 15/15 differential cases passed (`abi_ok`, `parity_ok`, `contract_ok`), 7/7 negative-control mutants detected (`dtor_missing_wait_error_check`, `dtor_missing_svc_close`, `dtor_loop_off_by_one`, `noop_wrong_return`, `drawdown_wrong_target_id`, `drawdown_wrong_viewport_width`, `drawdown_skip_dirty_check`).
- `python -m pytest -p no:faulthandler -q tests/test_h18_0020eee8_experiment.py`: `3 passed`.

## Limitations

External callees, the `field_4394` virtual destructor, the `RenderTargetStack::on_change` callback, and `svc #0x23` (`svcCloseHandle`) are stubbed at deterministic VAs / interrupt hooks in Unicorn with full register, VFP (`s0..s4`), SVC, and memory state comparison.
