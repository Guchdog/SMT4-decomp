# `btlMain_DrawUp` Span (`0x001E4990..0x001E4AE4`) Semantic Candidate

## Summary

Reconstructed all three entry points packed inside the `btlMain_DrawUp` span (`0x001E4990..0x001E4AE4`, 340 B in `extracted/exefs/code.bin`) as standalone, readable C++20 functions in [h18_001e4990_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_001e4990_candidate.cpp), and verified semantic equivalence against the pinned original binary (`sha256: 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`) using an offline Unicorn ARMv6K differential runner.

## Entry Points & Contracts

| Entry | Original Address | Orig Size | Candidate Symbol | Cand Size | Contract Summary |
| --- | --- | --- | --- | --- | --- |
| A | `0x001E4990` | 52 B | `h18_001e4990_task_dtor` | 64 B | Calls `ui_func_002c0ac8(task_ctx)`. Reads `*(void**)(0x00435D00 + 0x18)`; if null returns `0`, otherwise tail-calls `engine_func_003dd3d0(obj, item)` and returns its `s32` result. |
| B | `0x001E49C4` | 8 B | `h18_001e49c4_noop` | 8 B | Ignores `task_ctx` and returns `0`. |
| C | `0x001E49CC` | 280 B | `h18_001e49cc_draw_up` | 316 B | Reads `work = *(BtlMainWork**)0x00435D90` (`draw_up_target` at `+0x4A0C`) and `mgr = *(RenderManager**)0x0044EA00`. Acquires target `5` via `ui_func_002c5f7c(5, 1)`, pushes onto `mgr->target_stack` (`+0x124C`), invokes `ui_func_002c3ba8(mgr)`, `ui_func_002c1d3c(mgr, 0)`, `ui_func_002c0b1c` (`r0..r3 = draw_up_target`, `aapcs-vfp` `s0..s4 = {0.0f, 0.0f, 400.0f, 240.0f, 0.0f}`), `ui_func_0025b988()`, pops `mgr->target_stack`, and returns `0`. |

### `RenderTargetStack` (`RenderManager + 0x124C`)
- `+0x00`: `u32 top`
- `+0x08`: `void* entries[4]`
- `+0x18`: `u8 dirty`
- `+0x1C`: `void (*on_change)(void* target)`

Both push and pop invoke `on_change(target)` and clear `dirty = 0` only when `dirty != 0` or the previous/old target differs from the new/restored target.

## Verification

- **Runner:** [h18_001e4990_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_001e4990_experiment.py)
- **Tests:** [test_h18_001e4990_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_001e4990_experiment.py)

Commands run after final edits:
- `python tools/h18_001e4990_experiment.py --output build/agent-work/h18-001e4990/self --overwrite`:
  `passed: true`, `candidate_size_bytes: 388` (`task_dtor`: 64, `noop`: 8, `draw_up`: 316), 13/13 differential cases passed (`abi_ok`, `parity_ok`, `contract_ok`), 6/6 negative-control mutants detected (`dtor_missing_null_guard`, `dtor_wrong_return_on_nonnull`, `noop_wrong_return`, `drawup_wrong_target_id`, `drawup_wrong_viewport_width`, `drawup_skip_dirty_check`).
- `python -m pytest -p no:faulthandler -q tests/test_h18_001e4990_experiment.py`: `3 passed in 5.70s`.

## Limitations

External callees (`0x002C0AC8`, `0x003DD3D0`, `0x002C5F7C`, `0x002C3BA8`, `0x002C1D3C`, `0x002C0B1C`, `0x0025B988`) and the `RenderTargetStack::on_change` callback are stubbed at deterministic VAs in Unicorn with full register, VFP (`s0..s4`), and memory state comparison.
