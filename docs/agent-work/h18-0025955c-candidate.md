# H18 Candidate Report: `eventCommand_func_0025955c` (`0x0025955c`)

## Target & Artifacts
- **Original function**: `eventCommand_func_0025955c(u32 owner, s32 frames, u32 mode, f32 target_val)` (`0x0025955C..0x00259760`, 516 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0025955c_candidate.cpp` (`extern "C" void h18_0025955c_candidate(u32 owner, s32 frames, u32 mode, f32 target_val)`)
- **Compiled ARMv6K size**: 396 bytes `.text` + 48 bytes `.rodata` (`"EventMessUnderFade_Proc\0"`, `"EventMessUnderFade_Draw\0"`)
- **Differential runner**: `tools/h18_0025955c_experiment.py`
- **Tests**: `tests/test_h18_0025955c_experiment.py`

## Semantics & Contract Notes
- Reads `g_EventCommandWork` at `0x0043E088`. When `nullptr`, allocates `0x18` bytes via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(EventCommandWork), 1u)` (`0x002C4B84`), stores the pointer at `0x0043E088`, initializes `value = 0.0f`, `frames = 0`, `field_10 = 0`, and creates:
  - `AsdTask_CreateCalc("EventMessUnderFade_Proc", 2u, 0u, 0u, 0x002E21DCu, 0x00317EB8u, work)` (`0x002C5978`), storing the returned handle in `work->calc_task` (`+0x00`).
  - `AsdTask_CreateDraw("EventMessUnderFade_Draw", 0x80u, 0u, 0u, 0x002E2074u, 0u, work, calc_task)` (`0x002C4C00`).
  - `AsdTask_CreateDraw("EventMessUnderFade_Draw", 0xDEu, 0u, 0u, 0x002E2074u, 0u, work, calc_task)` (`0x002C4C00`).
- Sets `work->frames = static_cast<u32>(frames)` (`+0x14`) and `work->field_10 = 0u` (`+0x10`), then updates fade state:
  - `mode != 0`: sets `work->owner = owner`. If `frames == 0`, sets `work->value = target_val` and `work->step = 0.0f`; otherwise sets `work->value = 0.0f` and `work->step = target_val / static_cast<f32>(frames)`.
  - `mode == 0` and `frames == 0`: sets `work->owner = owner`, `work->value = 0.0f`, and `work->step = 0.0f`.
  - `mode == 0` and `frames != 0`: updates `work->owner = owner` only if `work->value == 0.0f` (including `-0.0f`), then sets `work->value = target_val` and `work->step = -(target_val / static_cast<f32>(frames))`.

## Validation Results
- `python tools/h18_0025955c_experiment.py --output build/agent-work/h18-0025955c/self --overwrite`: **passed** (`396` B `.text`, `48` B `.rodata`, `9/9` differential scenarios covering cold initialization and warm reuse across `mode=0/1`, `frames=0/>0/<0`, `value==0.0f/-0.0f/!=0.0f`, `g_EventCommandWork` pointer, `0x18`-byte `EventCommandWork` memory, ordered 4-call/0-call callee trace, `aapcs-vfp` `s0` input, and `r4..r11`/`d8..d15`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `wrong_alloc_size` (`sizeof(EventCommandWork)` changed to `sizeof(EventCommandWork) - 4u`)
  - `wrong_draw_prio_1` (`0x80u` changed to `0x81u` on first `AsdTask_CreateDraw`)
  - `wrong_mode0_step_sign` (`-(target_val / static_cast<f32>(frames))` changed to `(target_val / static_cast<f32>(frames))`)
  - `wrong_mode0_owner_guard` (`work->value == 0.0f` changed to `work->value != 0.0f`)
  - `wrong_proc_name` (`"EventMessUnderFade_Proc"` changed to `"EventMessUnderFade_Xroc"`)
  - `wrong_mode1_nonzero_value` (`work->value = 0.0f;` changed to `work->value = target_val;` in `mode != 0 && frames != 0`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_0025955c_experiment.py`: **3 passed in 5.73s**.

## Limitations
- All three extern callees (`AsdMem_Alloc` at `0x002C4B84`, `AsdTask_CreateCalc` at `0x002C5978`, and `AsdTask_CreateDraw` at `0x002C4C00`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and full argument/string tracing.
