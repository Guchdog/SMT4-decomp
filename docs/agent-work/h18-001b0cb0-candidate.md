# H18 Candidate Report: `btlMain_Init` (`0x001B0CB0`)

## Target & Artifacts
- **Original function**: `btlMain_Init(void* arg0, s32 arg1)` (`0x001B0CB0..0x001B0FDC`, 812 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001b0cb0_candidate.cpp` (`extern "C" void h18_001b0cb0_candidate(void* arg0, s32 arg1)`)
- **Compiled ARMv6K size**: 736 bytes `.text` + 62 bytes `.rodata` (`"BTLMAIN C"`, `"BTLMAIN U"`, `"BTLMAIN D"`, `"BTLFADE UL"`, `"BTLFADE UR"`, `"BTLFADE D"`)
- **Differential runner**: `tools/h18_001b0cb0_experiment.py`
- **Tests**: `tests/test_h18_001b0cb0_experiment.py`

## Semantics & Contract Notes
- Allocates `BtlMainWork` (`0x4A58` bytes), `buf_a` (`0x97E8` bytes), and `buf_b` (`0x104A` bytes) via `AsdMem_Alloc(0x100u, 0x100u, 0u, size, 1u)` (`0x002C4B84`) into `g_BtlMainManager` (`0x00435D90 + 0x00/+0x04/+0x08`).
- Initializes `buf_a` via `ui_func_002bcf58(buf_a, camp_func_002a8a08(), 0x97E8u)` (`0x002A8A08`, `0x002BCF58`), initializes `buf_b` via `engine_func_002c5ff4(buf_b, battle_func_00282e54(), 0x104Au)` (`0x00282E54`, `0x002C5FF4`), and calls `btlMain_Setup(work)` (`0x001B6A98`).
- Handles `(arg0, arg1)` parameter initialization:
  - When `arg0 != nullptr && arg1 > 0`:
    - `arg1 == 4`: copies `*(const s32*)arg0` into `work->unk_c0` (`+0xC0`).
    - `arg1 == 0x12`: reads `BtlInitParams` (`0x12` bytes); writes sign-extended `val_02` to `work->unk_c4` (`+0xC4`) if `mode_flag != 0` or `work->unk_c0` (`+0xC0`) if `mode_flag == 0`, sign-extended `val_04..val_0a` to `+0x13C..+0x148`, `val_0c` to `work->unk_14c` (`+0x14C`) if `mode_flag == 0` else `0`, and sign-extended `val_0e..val_10` to `+0x150..+0x154`.
  - Otherwise (`arg0 == nullptr || arg1 <= 0`): sets `mgr->work->unk_68 = 1` (`+0x68`) if `mgr->work != nullptr`, and sets `work->flags_44a8 |= 0x202u` (`+0x44A8`).
- Clears `work->unk_60 = 0` (`+0x60`), registers `"BTLMAIN C"` via `engine_func_002c5978` (`0x002C5978`, priority `2`, `btlMain_Calc` `0x001B55F0`, `btlMain_Dtor` `0x0020EEE8`, `mgr->work`), stores the returned process handle in `work->proc` (`+0x00`), and registers 5 draw tasks via `camp_func_002c4c00` (`0x002C4C00`):
  - `"BTLMAIN U"` (`0x73`, `0x001E49C4`)
  - `"BTLMAIN D"` (`0xE6`, `0x0020F23C`)
  - `"BTLFADE UL"` (`0x80`, `0x001E49CC`)
  - `"BTLFADE UR"` (`0xDE`, `0x001E49CC`)
  - `"BTLFADE D"` (`0xE9`, `0x0020F244`)
- Unused debug source path literal (`c:\SMT4\XRD686\sdds4\program\battle\btlMain.cpp`) and line number (`0xF0`, `0xF4`, `0xF7`) in the ROM's literal pool are overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_001b0cb0_experiment.py --output build/agent-work/h18-001b0cb0/self --overwrite`: **passed** (`736` B `.text`, `62` B `.rodata`, `9/9` scenarios across `null_arg0`, `zero_arg1`, `neg_arg1`, `arg1_4`, `arg1_12_mode0`, `arg1_12_mode1`, `arg1_other`, `random_0`, `random_1` with full `BtlMainManager` (`12` B), `BtlMainWork` (`0x4A58` B), `buf_a` (`0x97E8` B), `buf_b` (`0x104A` B) memory parity, ordered 14-call callee trace with argument and string checks, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `wrong_work_size` (`sizeof(BtlMainWork)` changed to `sizeof(BtlMainWork) - 4u`)
  - `wrong_mode_flag_c4_branch` (`work->unk_c4 = params->val_02` changed to `work->unk_c0 = params->val_02`)
  - `wrong_unk_14c_when_mode_nonzero` (`(params->mode_flag == 0) ? params->val_0c : 0u` changed to `params->val_0c`)
  - `wrong_fallback_flags` (`work->flags_44a8 |= 0x202u` changed to `0x200u`)
  - `wrong_draw_task_priority` (`"BTLFADE UR"` priority `0xDEu` changed to `0xDFu`)
  - `wrong_task_name` (`"BTLFADE UL"` changed to `"BTLFADE XX"`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001b0cb0_experiment.py`: **3 passed in 7.32s**.

## Limitations
- All eight extern callees (`AsdMem_Alloc` at `0x002C4B84`, `camp_func_002a8a08` at `0x002A8A08`, `ui_func_002bcf58` at `0x002BCF58`, `battle_func_00282e54` at `0x00282E54`, `engine_func_002c5ff4` at `0x002C5FF4`, `btlMain_Setup` at `0x001B6A98`, `engine_func_002c5978` at `0x002C5978`, and `camp_func_002c4c00` at `0x002C4C00`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
