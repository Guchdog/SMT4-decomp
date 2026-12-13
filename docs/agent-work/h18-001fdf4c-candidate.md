# H18 Candidate: `shopMain_DrawUp` (`0x001fdf4c`–`0x001fe3b8`, 1132 B, 7 entry points)

## Summary

`shopMain_DrawUp` (`0x001fdf4c`, `1132` bytes in `src/shop/shop.cpp`) is a bundle of **7 independent task callbacks** referenced by pointer from separate UI module initializers:

| # | Candidate Symbol | Orig VA | Size (B) | Role |
|---|---|---|---|---|
| 1 | `h18_001fdf4c_mikado_draw_up` | `0x001fdf4c` | 320 | `mikadoMain` DrawUp state machine (`0..3`) on `*(MikadoMainWork**)(0x0044CFD0 + 4)`; allocates/constructs `0xEB0`-byte UI object, advances on `ui[0x24] != 0`, destroys/frees on state `2`, returns `-1` on state `3`. |
| 2 | `h18_001fe08c_name_draw_up` | `0x001fe08c` | 40 | `nameMain` DrawUp; if `(*(NameMainWork**)(0x0044D180 + 4))->field_0d == 1`, calls `ui_func_00398dc4(work->field_10)`. |
| 3 | `h18_001fe0b4_qc_draw_up_0` | `0x001fe0b4` | 68 | `qcMain` cleanup callback; sets `work->field_18 = 1`, destroys/frees `work->field_1c` if non-null, tail-calls `engine_func_002c583c(0)`. |
| 4 | `h18_001fe0f8_qc_draw_up_1` | `0x001fe0f8` | 60 | `qcMain` DrawUp; if `work->field_19` in `{1, 3, 4}` and `work->field_1c != nullptr`, calls `ui_func_00384ce8(work->field_1c)`. |
| 5 | `h18_001fe134_qc_draw_up_2` | `0x001fe134` | 40 | `qcMain` DrawUp; if `work->field_1c != nullptr`, calls `ui_func_00384dc8(work->field_1c)`. |
| 6 | `h18_001fe15c_shop_draw_up` | `0x001fe15c` | 60 | Actual `shopMain` DrawUp; reads `*0x0044E050`, if `state` in `{0, 1, 2}` and `work->field_18 != nullptr`, calls `ui_func_003a31a4(work->field_18)`. |
| 7 | `h18_001fe198_tmnl_draw_up` | `0x001fe198` | 544 | `tmnlMain` DrawUp; if `work->state` in `1..98`, pushes 3 render targets onto `RenderManager` stacks (`+0x126C`, `+0x124C`, `+0x12AC`) including `aapcs-vfp` call `engine_func_00286834(6, 0.0f)`, invokes `engine_func_00281adc` on active slots `work->slots[0..3]`, and pops the 3 stacks in reverse order. |

## Files

- Candidate: [`experiments/semantic_equivalence/h18_001fdf4c_candidate.cpp`](../../experiments/semantic_equivalence/h18_001fdf4c_candidate.cpp)
- Harness: [`tools/h18_001fdf4c_experiment.py`](../../tools/h18_001fdf4c_experiment.py)
- Tests: [`tests/test_h18_001fdf4c_experiment.py`](../../tests/test_h18_001fdf4c_experiment.py)

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_001fdf4c_experiment.py`
- `python tools/h18_001fdf4c_experiment.py --output build/agent-work/h18-001fdf4c/self --overwrite`
