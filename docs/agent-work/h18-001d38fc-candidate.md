# H18 Candidate Report: `onesRoom_Init` (`0x001d38fc`)

## Target & Artifacts
- **Original function**: `onesRoom_Init(void* arg0, s32 arg1)` (`0x001d38fc..0x001d3a84`, 392 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001d38fc_candidate.cpp` (`extern "C" void h18_001d38fc_candidate(void* arg0, s32 arg1)`)
- **Compiled ARMv6K size**: 360 bytes `.text` + 56 bytes `.rodata` (`"ones_room/onesRoom.bf\0"`, `"ones_room/onesRoom.mbm\0"`, `"onesRoom C\0"`)
- **Differential runner**: `tools/h18_001d38fc_experiment.py`
- **Tests**: `tests/test_h18_001d38fc_experiment.py`

## Semantics & Contract Notes
- Allocates `0x14` bytes for `OnesRoomWork` via `AsdMem_AllocAlign(0x100u, 0x100u, 0u, sizeof(OnesRoomWork), 1u)` (`0x002C54F0`), stores `work` in `g_OnesRoomManager.work` (`0x0044D1C8`), zeroes all `0x14` bytes, and sets `work->flag_10 = (arg0 == nullptr) ? 1u : 0u` (`+0x10`).
- Calls `CommonBg_func_00289b4c()` (`0x00289B4C`), `ButtonHelp_Init()` (`0x0028D974`), `ScriptVm_func_00289ae8()` (`0x00289AE8`), and `script_vm_func_002b8b78(0xA2u)` (`0x002B8B78`).
- Loads `"ones_room/onesRoom.bf"` into `work->bf_data` (`+0x04`) and `"ones_room/onesRoom.mbm"` into `work->mbm_data` (`+0x0C`) via `script_vm_func_002c5e2c` (`0x002C5E2C`).
- Creates `work->script_proc` (`+0x08`) via `scrScriptProcess_func_002972f8(work->bf_data, work->mbm_data)` (`0x002972F8`), writes `*(u32*)(proc + 0x108) = 2u`, and calls `scrScriptProcess_func_002971e4(work->script_proc, 0u)` (`0x002971E4`).
- Clears `work->flag_11 = 0u` (`+0x11`) and, when `work->flag_10 != 0` (`arg0 == nullptr`), calls `AocMode_Set_00282e6c(0u, 0xFFu)` and `AocMode_Set_00282e6c(1u, 0xFFu)` (`0x00282E6C`).
- Registers `"onesRoom C"` via `AsdTask_CreateCalc("onesRoom C", 2u, 0u, 0u, 0x001A95F4u, 0x001FC4BCu, mgr->work)` (`0x002C5978`) and stores the returned task handle in `mgr->work->calc_task` (`+0x00`).
- Unused diagnostic literal (`c:\SMT4\XRD686\sdds4\program\ones_room\onesRoom.cpp`, line `0x7d`) in the ROM's literal pool is overwritten before `AsdMem_AllocAlign` and omitted from the C++ candidate.
- Note for future `src/script/script_vm.cpp` integration: `onesRoom_Init_Decompiled` currently uses `AsdMem_Alloc`/`AsdMem_Zero`, ignores `arg0`, and omits the `.bf`/`.mbm` loads, `scrScriptProcess` setup (`+0x108 = 2`), and conditional `0x00282E6C` calls.

## Validation Results
- `python tools/h18_001d38fc_experiment.py --output build/agent-work/h18-001d38fc/self --overwrite`: **passed** (`360` B `.text`, `56` B `.rodata`, `5/5` scenarios across `arg0_null_default`, `arg0_nonnull_dirty_mgr`, `arg0_ff_sentinel`, `random_0`, `random_1` with `g_OnesRoomManager` memory, `0x14`-byte `OnesRoomWork` layout, `0x110`-byte script process memory with `+0x108 == 2`, ordered 12-call / 10-call callee traces, string checks, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_alloc_size` (`sizeof(OnesRoomWork)` changed to `sizeof(OnesRoomWork) - 4u`)
  - `inverted_arg0_branch` (`arg0 == nullptr` changed to `arg0 != nullptr`)
  - `wrong_bf_path` (`"ones_room/onesRoom.bf"` changed to `"ones_room/onesRoom.xx"`)
  - `wrong_proc_state_value` (`*(u32*)(proc + 0x108) = 2u` changed to `3u`)
  - `wrong_task_name` (`"onesRoom C"` changed to `"onesRoom X"`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001d38fc_experiment.py`: **3 passed in 5.46s**.

## Limitations
- All ten extern callees (`AsdMem_AllocAlign` at `0x002C54F0`, `CommonBg_func_00289b4c` at `0x00289B4C`, `ButtonHelp_Init` at `0x0028D974`, `ScriptVm_func_00289ae8` at `0x00289AE8`, `script_vm_func_002b8b78` at `0x002B8B78`, `script_vm_func_002c5e2c` at `0x002C5E2C`, `scrScriptProcess_func_002972f8` at `0x002972F8`, `scrScriptProcess_func_002971e4` at `0x002971E4`, `AocMode_Set_00282e6c` at `0x00282E6C`, and `AsdTask_CreateCalc` at `0x002C5978`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
