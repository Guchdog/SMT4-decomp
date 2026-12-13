# H18 Candidate Report: `clearSave_func_001e1118` (`0x001e1118`)

## Target & Artifacts
- **Original function**: `clearSave_func_001e1118(u32 arg)` (`0x001e1118..0x001e1300`, 488 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001e1118_candidate.cpp` (`extern "C" void h18_001e1118_candidate(u32 arg)`)
- **Compiled ARMv6K size**: 440 bytes `.text` + 85 bytes `.rodata` (`"clear_save/clearSave.bf\0"`, `"clear_save/clearSave.mbm\0"`, `"clearSave C\0"`, `"clearSave L\0"`, `"clearSave R\0"`)
- **Differential runner**: `tools/h18_001e1118_experiment.py`
- **Tests**: `tests/test_h18_001e1118_experiment.py`

## Semantics & Contract Notes
- Allocates `0x94` bytes for `ClearSaveWork` via `AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(ClearSaveWork), 1u)` (`0x002C54F0`), stores the pointer into `g_ClearSaveWork` (`0x0043DE80`), and zeroes the full `0x94`-byte struct via `AsdMem_Zero(work, sizeof(ClearSaveWork))` (`0x002C4B30`).
- When `arg == 0u` (`cmp r4, #0; strbeq r6, [r0, #8]` in `code.bin`), sets `work->flag_08 = 1` (`+0x08`).
- Calls `Tbb_EnsureSlotLoaded(0x3Cu)` (`0x002976AC`), `CommonBg_func_00289b4c()` (`0x00289B4C`), `ButtonHelp_Init()` (`0x0028D974`), and `ScriptVm_func_00289ae8()` (`0x00289AE8`).
- Loads `"clear_save/clearSave.bf"` (`+0x88`) and `"clear_save/clearSave.mbm"` (`+0x90`) via `ScriptRes_Load` (`0x002C5E2C`), creates the script process via `scrScriptProcess_func_002972f8(script_bf, msg_mbm)` (`0x002972F8`, stored at `+0x8C`), sets `script_proc->state = 2` (`+0x108`), and calls `AsdRow_LoadNow(2u, 0x83u)` (`0x002C5AB8`).
- If `work->flag_08 != 0`, calls `ClearSave_SetFade(0u, 0xFFu)` and `ClearSave_SetFade(1u, 0xFFu)` (`0x00282E6C`).
- Registers three tasks passing `g_ClearSaveWork` as user data:
  - `work->calc_task = AsdTask_CreateCalc("clearSave C", 2u, 0u, 0u, 0x001B0FE0, 0x00206B40u, g_ClearSaveWork)` (`0x002C5978`, stored at `+0x00`).
  - `AsdTask_CreateDraw("clearSave L", 0x65u, 0u, 0u, 0x001E1318, 0u, g_ClearSaveWork, work->calc_task)` (`0x002C4C00`).
  - `AsdTask_CreateDraw("clearSave R", 0xCCu, 0u, 0u, 0x001E1318, 0u, g_ClearSaveWork, work->calc_task)` (`0x002C4C00`).
- Unused diagnostic literal (`c:\SMT4\XRD686\sdds4\program\clear_save\clearSave.cpp` / `0x250`) in the ROM's literal pool is a `mov r0, r0` no-op before `AsdMem_AllocAlign` and is omitted from the C++ candidate.

## Validation Results
- `python tools/h18_001e1118_experiment.py --output build/agent-work/h18-001e1118/self --overwrite`: **passed** (`440` B `.text`, `85` B `.rodata`, `5/5` scenarios across `arg_0_clear_mode`, `arg_1_nonzero_mode`, `arg_ff_sentinel`, `random_0`, `random_1` with full `0x94`-byte `ClearSaveWork` memory, `0x10C`-byte `ScrScriptProcess` memory, `g_ClearSaveWork` pointer, ordered 15-call / 13-call callee trace with path and task name strings, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `wrong_alloc_size` (`sizeof(ClearSaveWork)` changed to `sizeof(ClearSaveWork) - 4u`)
  - `inverted_arg_zero_check` (`if (arg == 0u)` changed to `if (arg != 0u)`)
  - `wrong_script_state` (`work->script_proc->state = 2u` changed to `1u`)
  - `wrong_row_load_id` (`AsdRow_LoadNow(2u, 0x83u)` changed to `0x84u`)
  - `skip_fade_row_1` (`ClearSave_SetFade(1u, 0xFFu)` changed to `ClearSave_SetFade(0u, 0xFFu)`)
  - `wrong_draw_right_prio` (`0xCCu` changed to `0xCDu`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001e1118_experiment.py`: **3 passed**.

## Limitations
- All twelve extern callees (`AsdMem_AllocAlign` at `0x002C54F0`, `AsdMem_Zero` at `0x002C4B30`, `Tbb_EnsureSlotLoaded` at `0x002976AC`, `CommonBg_func_00289b4c` at `0x00289B4C`, `ButtonHelp_Init` at `0x0028D974`, `ScriptVm_func_00289ae8` at `0x00289AE8`, `ScriptRes_Load` at `0x002C5E2C`, `scrScriptProcess_func_002972f8` at `0x002972F8`, `AsdRow_LoadNow` at `0x002C5AB8`, `ClearSave_SetFade` at `0x00282E6C`, `AsdTask_CreateCalc` at `0x002C5978`, and `AsdTask_CreateDraw` at `0x002C4C00`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
