# H18 Candidate: `shopMain_DrawDown` Span (`0x0021ee14`–`0x0021f39c`)

## Summary

- **Original span:** `0x0021ee14`–`0x0021f39c` (`1416` bytes, `src/shop/shop.cpp`)
- **Structure:** Bundle of **8 independent task callbacks** referenced by pointer from UI module initializers.
- **Candidate:** `experiments/semantic_equivalence/h18_0021ee14_candidate.cpp` (`1604` compiled bytes across 8 `extern "C"` functions, ARMv6K `aapcs-vfp`)
- **Differential runner:** `tools/h18_0021ee14_experiment.py`
- **Tests:** `tests/test_h18_0021ee14_experiment.py`

## Entry Points

| # | Original VA | Original Size | Candidate Symbol | Candidate Size | Behavior |
|---|---|---|---|---|---|
| 1 | `0x0021ee14` | 920 B | `h18_0021ee14_map_if_draw_down` | 1100 B | `mapIf_DrawDown`: optional `400x240` render pass when `draw_active != 0`, slide-in/hold/slide-out state machine (`anim_state` 0..3), script VM area check, `func_002f46e4` check, and lower-screen UI/area-name draw. |
| 2 | `0x0021f1ac` | 24 B | `h18_0021f1ac_name_draw_down_a` | 24 B | Sets `*(u8*)(*(u8**)(0x0044D180 + 4) + 0x0C) = 1`. |
| 3 | `0x0021f1c4` | 40 B | `h18_0021f1c4_name_draw_down_b` | 56 B | If `ready_flag` (`+0x0D`) == 1, calls `ui_func_00397458(work + 0x10)`; returns `0`. |
| 4 | `0x0021f1ec` | 24 B | `h18_0021f1ec_shop_draw_down_a` | 24 B | Sets `*(u8*)(*0x0044E050 + 4) = 1`. |
| 5 | `0x0021f204` | 60 B | `h18_0021f204_shop_draw_down_b` | 64 B | If `state` (`+0x05`) in `{0, 1, 2}` and `sub_obj` (`+0x18`) != null, calls `shop_func_003a140c(sub_obj)`; returns `0`. |
| 6 | `0x0021f240` | 24 B | `h18_0021f240_tmnl_draw_down_a` | 24 B | Sets `*(u8*)(*0x00432CE0 + 4) = 1`. |
| 7 | `0x0021f258` | 276 B | `h18_0021f258_tmnl_draw_down_b` | 284 B | If `1 <= state <= 0x62`: draws label from `0x00432CF8[label_idx].text` at `(150.0f, 0.0f)` when `state == 1`, then pushes/pops render target `ui_func_002c5f7c(1, 0)`; returns `0`. |
| 8 | `0x0021f36c` | 48 B | `h18_0021f36c_title_draw_down` | 28 B | Sets `*(u8*)(*0x0044E300 + 4) = 1`, reads `active` (`+0x10`), returns `0`. |

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_0021ee14_experiment.py`: **3 passed** (24 differential cases, 12 negative-control compiled mutants, overwrite guard, `--help` non-creation guard).
- `python tools/h18_0021ee14_experiment.py --output build/agent-work/h18-0021ee14/self --overwrite`: **passed: true** (`24/24` direct cases, `12/12` negative controls detected).

## Limitations

- External callees (`ui_func_*`, `camp_func_*`, `script_vm_func_0024f7e8`, `func_002f46e4`, `func_00250b4c`, `shop_func_003a140c`) and the render-target stack `on_change` callback are stubbed at deterministic addresses with full argument, VFP (`s0`–`s4`), stack-buffer, and memory-state tracing in Unicorn ARMv6K.
- Caller integration is not run in this standalone candidate; all 8 entry points are task callbacks referenced by pointer from UI module initializers.
