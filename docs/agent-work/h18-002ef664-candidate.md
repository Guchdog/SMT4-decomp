# H18 Candidate: `MobiclipCtrlProcess_func_002ef664` (`0x002EF664..0x002EF814`)

- **Target:** `MobiclipCtrlProcess_func_002ef664` (`0x002EF664..0x002EF814`, 432 B in `extracted/exefs/code.bin`)
- **Candidate:** `experiments/semantic_equivalence/h18_002ef664_candidate.cpp` (`h18_002ef664_candidate`, compiled ARMv6K size 468 B `.text` + 48 B `.rodata`)
- **Runner:** `tools/h18_002ef664_experiment.py`
- **Tests:** `tests/test_h18_002ef664_experiment.py`

## Behavior & Contract

`MobiclipCtrlProcess_func_002ef664(s32 movie_index, u8 flag)` (ARM AAPCS):

1. Allocates `0x74`-byte `MobiclipCtrlProcess` via `AsdMem_Alloc(0x100, 0x100, 0, 0x74, 1)` (`0x002C4B84`), stores it to `g_MobiclipProcess.process` (`0x0044D04C`), and zeroes it via `AsdMem_Zero` (`0x002C4B30`).
2. Creates three process/scene nodes and stores them in `ctrl->move`, `ctrl->move_ncl`, `ctrl->move_ncr`:
   - `AsdProcess_CreateMove("Move", 2, 0, 0, 0x001DD178, 0x002FEA58, ctrl)` (`0x002C5978`)
   - `AsdProcess_CreateMoveNc("Move NCL", 0x7A, 0, 0, 0x002016CC, 0, ctrl, ctrl->move)` (`0x002C4C00`)
   - `AsdProcess_CreateMoveNc("Move NCR", 0xD8, 0, 0, 0x002016CC, 0, ctrl, ctrl->move)` (`0x002C4C00`)
3. Checks `AsdNode_HasState()` (`0x0025B978`):
   - If non-zero: sets `ctrl->state = 9`.
   - Else if `movie_index == -1`: sets `ctrl->state = 0`, `ctrl->flag_5b = 1`, `ctrl->flag_18 = 0`, `ctrl->flag_19 = 0`.
   - Else: formats `"%s/%s.moflex"` with `"rom:/moflex"` and `g_MobiclipMovieNames[movie_index]` (`0x0044D060`, 26 entries in `code.bin`) via Thumb `UiText_Format` (`0x002BE7FC`, called with bit 0 set for ARM->Thumb interworking), sets `ctrl->state = 2`, copies the formatted path into `ctrl->path` (`+0x1B`) via `AsdStr_Copy` (`0x002BF86C`), sets `ctrl->flag_5b = 0`, `ctrl->flag_18 = 0`, `ctrl->field_6c = 0.0f`, `ctrl->field_70 = 0`, and sets `ctrl->flag_18 = 1` when `movie_index == 3`, or `ctrl->flag_19 = 1` when `movie_index` is in `{0x0B, 0x0D, 0x10, 0x18, 0x19}`.
4. Sets `ctrl->flag_1a = flag` and returns `ctrl->move` in `r0`.

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_002ef664_experiment.py` -> `3 passed` (11 differential cases + 7 negative-control mutants + overwrite guard + `--help` check).
- `python tools/h18_002ef664_experiment.py --output build/agent-work/h18-002ef664/self --overwrite` -> `{"passed": true, "candidate_size_bytes": 468, "rodata_size_bytes": 48}`.

## Limitations

- All seven extern callees (`0x002C4B84`, `0x002C4B30`, `0x002C5978`, `0x002C4C00`, `0x0025B978`, Thumb `0x002BE7FC`, `0x002BF86C`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
- Caller integration (`0x001ED438`, `0x0023F38C`) is not run in this isolated candidate harness.
