# H18 Candidate Report: `EnemyDraw_func_0033eadc` (`0x0033EADC`)

## Summary

- **Target**: `EnemyDraw_func_0033eadc` (`[0x0033EADC, 0x0033F3AC)`, `2256` bytes, ARMv6K hard-float AAPCS, `code.bin` offset `0x23EADC`, SHA-256 `25c68a2de3a059994ae61f5cfbc2419bea121e1444d62ae01231864fc6890f9d`).
- **Candidate**: `h18_0033eadc_candidate` in [h18_0033eadc_candidate.cpp](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/experiments/semantic_equivalence/h18_0033eadc_candidate.cpp) (`2412` bytes compiled ARMv6K).
- **Differential Runner**: [h18_0033eadc_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tools/h18_0033eadc_experiment.py).
- **Pytest Suite**: [test_h18_0033eadc_experiment.py](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/tests/test_h18_0033eadc_experiment.py).

## Contract & Draft Fixes Applied

Following [h18-battle-extras-contract.md](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/docs/agent-work/h18-battle-extras-contract.md):

1. **Scale fallback (`0x0033EB1C`)**: Uses literal `0x42480000` (`50.0f`), not `75.0f`, when `g_EnemyDrawGlobal.field_10 < 1.0f` and `work->field_08 != 0x0C`.
2. **Per-sub-unit indexing (`0x0033ED4C..0x0033EDD0`)**: Resolves `start_unit = index_array[entry_idx * 2]` and `sub_count = index_array[entry_idx * 2 + 1]` and advances `work->units[unit_slot]` per inner `j` iteration rather than holding `work->units[entry_idx]` fixed.
3. **`vnmls.f32` sign on rotation & billboard offsets (`0x0033EFCC`, `0x0033F08C`)**: Computes `offset[0] = -(unit->x + 0.5f * unit->width)` and `offset[1] = -(unit->y + 0.5f * unit->height)` (and `offset[0] = -(unit->x + 0.5f * unit->width)` in the billboard pass).
4. **3x4 row-major matrix layout**: `g_EnemyDrawMatrix` and stack matrices (`matrix`, `rotation`) are 12-float (48-byte) row-major 3x4 affine matrices, matching `Battle_LoadMatrix` (`vldmia`/`vstmia` of `s0..s11`) and the 12-float initialization at `0x0033EF68..0x0033EF98`.

## Offline Differential & Negative-Control Results

All 5 differential test cases pass with `0.0` max float diff (exact VFP bit-for-bit parity), full ABI preservation (`r4..r11`, `d8..d15`, `sp`), identical callee call logs (`13`, `14`, `87`, `29`, `24` calls), identical `counters` and `max_counter_6`/`max_counter_8`, and identical `g_EnemyDrawMatrix`:

| Case | Result | Calls (Orig / Cand) | Max Float Diff | ABI Preserved |
|---|---|---|---|---|
| `single_enemy_default_scale_50` | PASS | 13 / 13 | `0.0` | Yes |
| `single_enemy_count_scale_0c` | PASS | 14 / 14 | `0.0` | Yes |
| `multi_enemy_multi_unit_rot_billboard` | PASS | 87 / 87 | `0.0` | Yes |
| `alpha_bias_uv_flip_and_modes` | PASS | 29 / 29 | `0.0` | Yes |
| `even_enemies_and_zero_subcount` | PASS | 24 / 24 | `0.0` | Yes |

### Compiled Mutant Negative Controls

| Mutant | Detected | First Failing Case |
|---|---|---|
| `mutant_wrong_scale_75` (`50.0f` -> `75.0f`) | Yes | `single_enemy_default_scale_50` |
| `mutant_fixed_unit_index` (`unit_slot` -> `entry_idx`) | Yes | `multi_enemy_multi_unit_rot_billboard` |
| `mutant_wrong_vnmls_sign` (`-(x + 0.5*w)` -> `0.5*w - x`) | Yes | `multi_enemy_multi_unit_rot_billboard` |
