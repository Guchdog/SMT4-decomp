# `Result_DrawUp` (`0x001A15B0`) Semantic Candidate

## Target & ABI
- **Address**: `0x001A15B0..0x001A1954` (`code.bin` `0x0A15B0`, 932 B)
- **Candidate**: `experiments/semantic_equivalence/h18_001a15b0_candidate.cpp` (`s32 h18_001a15b0_candidate(void* task_ctx)`, compiled ARMv6K size 1060 B, `.rodata` 0 B)
- **ABI**: Incoming `r0` (`task_ctx`) is unused; returns `0` in `r0` on all exit paths. Preserves `r4-r11`, `d8-d9`, and `sp`.

## Reconstructed Behavior
1. Reads `g_ResultManager.work` (`0x0044DC20`); returns `0` if `nullptr` or if `script_vm_func_00296cbc(work) == 0`.
2. Calls `ui_func_002c3ba8(g_AsdGpuState)` (`0x0044EA00`) and pushes `ui_func_002c5f7c(1, 0)` onto `RenderStateSlot` at `g_AsdGpuState + 0x124C`.
3. When `work->state == 0x0C` (`+0x352C`), `work->sub_mode == 5` (`+0x3534`), and `work->flag_7c6 == 0` (`+0x7C6`, signed byte):
   - If `work->step_counter < 0x10` (`+0x3544`), computes `y = max(-240, -30 * step_counter)`, sets `g_AsdGpuState + 0x12AC` to `battle_func_002c5fa4(6, 1, 0)`, draws sprite `0x113` at `(0, y)` if `y > -240`, draws sprite `0x114` at `(0, y + 0xF0)`, and sets `+0x12AC` to `battle_func_002c5fa4(6, 7, 0)`.
   - If `work->step_counter > 8`, calls `ui_func_002bf710(work->alpha_75c)` (`+0x75C`), draws sprite `0x115` at `(0, 0)` with layer `0xF2`, and restores alpha via `ui_func_002bf710(1.0f)`.
4. Pops `RenderStateSlot` at `g_AsdGpuState + 0x124C`.
5. If `work->state >= 9`, returns `0`.
6. Otherwise (`0 <= state < 9`):
   - If `state != 0`, pushes `ui_func_002c5f7c(1, 0)` onto `+0x124C`, calls `Ui_ShopInventoryCatalog(work, ui_func_002bef7c(work + 0x20), shop_func_002bef70(work + 0x20))`, and pops `+0x124C`.
   - Sets `+0x12AC` to `battle_func_002c5fa4(6, 7, 0)`, calls `ui_func_002c1b64(g_AsdGpuState)` and `ui_func_002c1abc(g_AsdGpuState)`, and returns `0`.

## Validation
- `python -m pytest -p no:faulthandler -q tests/test_h18_001a15b0_experiment.py`
- `python tools/h18_001a15b0_experiment.py --output build/agent-work/h18-001a15b0/self --overwrite`
  - 16/16 direct Unicorn ARMv6K differential cases pass (12 targeted branch/boundary/dirty-slot cases + 4 seeded random cases).
  - 6/6 negative-control compiled mutants detected.
