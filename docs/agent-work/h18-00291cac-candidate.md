# H18 Semantic Candidate: `naviMain_func_00291cac` (`0x00291CAC`)

## Scope and Files
- Candidate C++: `experiments/semantic_equivalence/h18_00291cac_candidate.cpp` (`h18_00291cac_candidate`)
- Differential runner: `tools/h18_00291cac_experiment.py`
- Pytest suite: `tests/test_h18_00291cac_experiment.py`
- Reference binary: `extracted/exefs/code.bin` (`sha256: 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`), `0x00291CAC..0x00291E48` (412 B)

## Contract Summary
- **Signature:** `void naviMain_func_00291cac(u32 arg0, u32 arg1)` (ARM AAPCS; `r0` is ignored, `r1` is forwarded to `engine_func_00240e1c`; preserves `{r4-r8, lr}` and VFP callee-saved registers).
- **Allocation & Global:** Allocates `0x12344` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x12344, 1)` (`0x002C4B84`) and stores the pointer into `*0x0044CDF0` (`g_NaviMainWork`).
- **Field Initialization:**
  - `u8` zero fields at `+0x08`, `+0x09`, `+0x0A`
  - `u32` zero fields at `+0x0C`, `+0x10`, `+0x14`, `+0x2C`; `1` at `+0x28`
  - `f32` fields: `0.0f` at `+0x18`, `+0x38`, `+0x3C`; `1.0f` at `+0x34`
- **Subsystem Calls:**
  1. `engine_func_00399594(work + 0x40)` (`0x00399594`)
  2. `CommonBg_func_00289b4c()` (`0x00289B4C`)
  3. `Flag_CheckEventBit(0x16)` (`0x002C0BA8`); if `0`, calls `ScriptVm_func_00289ae8()` (`0x00289AE8`)
  4. `ButtonHelp_Init()` (`0x0028D974`)
  5. `engine_func_00240e1c(arg1)` (`0x00240E1C`)
  6. `work->proc_task = AsdTask_CreateCalc("NAVI PROC", 2, 0, 0, 0x001A95B8, 0x001A959C, work)` (`0x002C5978`)
  7. `work->down_task = AsdTask_CreateDraw("NAVI DOWN", 0xE5, 1, 0, 0x001FC480, 0, work, work->proc_task)` (`0x002C4C00`)
  8. `work->fade_task = AsdTask_CreateDraw("NAVI FADE DRAW", 0xE6, 0, 0, 0x001FC454, 0, nullptr, work->proc_task)` (`0x002C4C00`)
  9. `engine_func_003c2c58(work + 0x12334, 1)` (`0x003C2C58`)
  10. Reloads `current = *0x0044CDF0`; if `current != nullptr`, calls `engine_func_003c2c20(current + 0x12334, 0, 0)` (`0x003C2C20`).

## Verification
- `python -m pytest -p no:faulthandler -q tests/test_h18_00291cac_experiment.py`: 3 passed (`test_h18_00291cac_differential_and_negative_controls`, `test_h18_00291cac_overwrite_guard`, `test_h18_00291cac_cli_help`).
- `python tools/h18_00291cac_experiment.py --output build/agent-work/h18-00291cac/self --overwrite`: `passed: true`, `candidate_size_bytes: 464`, `rodata_size_bytes: 35`, 5/5 direct Unicorn ARMv6K differential cases passing (including `flag_clear_default`, `flag_set_skip_reset`, `null_global_skip_fade_start`, and 2 seeded random cases), and 5/5 compiled negative-control mutants detected (`wrong_alloc_size`, `wrong_field_034`, `inverted_event_flag_branch`, `wrong_draw_tag`, `wrong_fade_init_mode`).

## Limitations
- All 11 extern callees are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing; caller-composition and emulator runtime checks are not part of this isolated unit experiment.
