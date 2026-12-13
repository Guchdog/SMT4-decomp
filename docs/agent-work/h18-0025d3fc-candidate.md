# `Ui_BattleCommandMenu` (`0x0025D3FC`) Semantic Candidate

## Summary

- **Target**: `Ui_BattleCommandMenu` at `0x0025D3FC..0x0025F09C` (`code.bin` `0x15D3FC`, 7328 B).
- **Candidate**: `experiments/semantic_equivalence/h18_0025d3fc_candidate.cpp` (`h18_0025d3fc_candidate`, 6528 B compiled ARMv6K + 30 B `.rodata`).
- **Runner**: `tools/h18_0025d3fc_experiment.py`
- **Tests**: `tests/test_h18_0025d3fc_experiment.py`

## Reconstructed Contract & ABI

- **Signature**: `void Ui_BattleCommandMenu(BattleCommandWork* work)` (`r0` only; `r1` is unused by both callers and callee).
- **Entry gates**:
  - Reads `mode_305c = *(s32*)(work + 0x305C)`. If `mode_305c == 0` and `battle_func_0023de14() != 0`, returns early.
  - Reads `state_3048 = *(s32*)(work + 0x3048)` and `visible_307e = *(u8*)(work + 0x307E)`. Returns early if `visible_307e == 0` (checked before clamping `limit` when `state_3048` is `0x10` or `0x29`, and after).
  - Determines `draw_detail`: enabled when `state_3048` is `8`, `0xA`, or `0xC`, `limit >= camp_func_0029d8e4(cursor)`, and `*(s32*)(work + limit * 0x8C + 0xDEC) >= 0x3F800000` (`1.0f`).
  - Determines `highlight_flag`: `1` when `state_3048` is `0x12..0x15`.
- **Row & Detail Rendering**:
  - Queries `disp_mode = camp_func_00297f40(work, 0)` and renders rows `0..limit-1` (skipping the selected row when `draw_detail != 0`) across `disp_mode` `1` (Attack/Shoot/Skills), `2` (Summon/Stock), `7` (Items), and `3` (Talk/Extra).
  - When `draw_detail != 0`, draws the enlarged selected row, description box (`0x9A`/`0x9B`), scissor-clipped scroll indicator (`0x9C` with render-state slot `0x130C` on global `0x0044EA00`), detail text/icon/cost, and scrollbar (`camp_func_00290c38`) when `camp_func_0029f0f4(cursor) > 6`.

## Offline Differential & Negative-Control Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_0025d3fc_experiment.py`: 3 passed.
- `python tools/h18_0025d3fc_experiment.py --output build/agent-work/h18-0025d3fc/self --overwrite`: 10/10 differential cases passed (`abi_ok=True`, `work_readonly_ok=True`, exact `rs_12ac`/`rs_130c` and callee-trace parity), and 5/5 compiled negative-control mutants detected (`H18_MUTANT_SKIP_GATE`, `H18_MUTANT_WRONG_BASE_NODE`, `H18_MUTANT_WRONG_RENDER_SLOT`, `H18_MUTANT_WRONG_ALPHA`, `H18_MUTANT_WRONG_SCROLLBAR_THRESH`).
