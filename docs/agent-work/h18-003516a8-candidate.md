# H18 Candidate Report: `helper_S4Player_func_003516a8` (`0x003516a8`)

## Target & Artifacts
- **Original function**: `helper_S4Player_func_003516a8(S4Player* player, u32 source, void* data, void* frame, void* arg4, void* arg5)` (`0x003516A8..0x003518D0`, 552 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_003516a8_candidate.cpp` (`extern "C" u32 h18_003516a8_candidate(S4Player* player, u32 source, void* data, void* frame, void* arg4, void* arg5)`)
- **Compiled ARMv6K size**: 516 bytes `.text` + 16 bytes `.rodata` (`S4ThreadDesc`)
- **Differential runner**: `tools/h18_003516a8_experiment.py`
- **Tests**: `tests/test_h18_003516a8_experiment.py`

## Semantics & Contract Notes
- Validates `source != 0`, `data != nullptr`, `frame != nullptr`, and `arg4 != nullptr` (`arg5` is not checked); returns `0` immediately without modifying `S4Player` or `g_S4Player` if any required argument is zero/null.
- Stores `source` (`+0x14`), `data` (`+0x18`), `frame` (`+0x1B8`), `arg4` (`+0x1BC`), and `arg5` (`+0x1C0`), and resets `S4Player` (`0x55C` bytes) fields: `0xFFFFFFFF` at `+0x46C`, `+0x470`, `+0x548`, and `0` at `+0x0C`, `+0x10`, `+0x11`, `+0x1C`, `+0x130`, `+0x134`, `+0x140..+0x154`, `+0x1C4`, `+0x2E8`, `+0x474..+0x484`, `+0x54C`, `+0x550..+0x558`.
- Calls `AsdDecoder_Reset(player->decoder)` (`0x0034EF48`), `AsdSync_Init(player->sync, 1u)` (`0x002C541C`), `AsdPlayer_InitLock(player)` (`0x002C3B00`), and `AsdSync_Signal(player->sync)` (`0x002C4244`).
- Allocates `0x2000` bytes via `AsdWork_Alloc(0x100u, 0x100u, 0u, 0x2000u, 0x1000u, 1u)` (`0x002C34A4`) into `g_S4Player.work_buffer` (`0x0044D158`), allocates `0x18` bytes via `AsdMemory_AllocHeap(0x18u)` (`0x002C23F8`), zeroes `+0x00..+0x10` when non-null, stores it into `g_S4Player.heap` (`0x0044D15C`), and initializes it with `AsdHeap_Init(heap, work_buffer, 0x2000u)` (`0x002BCF34`).
- Creates the player thread on `player->thread` (`+0x28`) via `AsdThread_Create` (`0x002BCE50`) with `S4ThreadDesc {4u, 0x003F7110u, 0x003F7228u, 0x003F71C4u}`, entry `0x0034FDA4u`, `&player`, stack size `heap->field_08 + heap->field_0C`, priority `0x11u`, processor `-2`, and `arg7 = 0u`. Calls `AsdKernel_AbortOnFailure(res)` (`0x002C5468`) if `res < 0`, and returns `1u`.
- Unused diagnostic literals (`c:\SMT4\XRD686\sdds4\program\mobiclip_ctrl\helper_S4Player.cpp` / `0x32b`) in the ROM's literal pool are omitted from the C++ candidate.

## Validation Results
- `python tools/h18_003516a8_experiment.py --output build/agent-work/h18-003516a8/self --overwrite`: **passed** (`516` B `.text`, `16` B `.rodata`, `8/8` scenarios across `valid_default`, `valid_arg5_null_thread_fail`, `invalid_source_zero`, `invalid_data_null`, `invalid_frame_null`, `invalid_arg4_null`, `random_0`, `random_1` with full `0x55C`-byte `S4Player` memory, `0x08`-byte `g_S4Player` memory, `0x18`-byte `S4PlayerHeap` memory, ordered 8- or 9-call callee trace, return value `r0`, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (6/6 detected)**:
  - `missing_arg4_null_check` (omitting `arg4 == nullptr` guard)
  - `wrong_field_548_init` (`player->field_548 = 0xFFFFFFFFu` changed to `0u`)
  - `wrong_work_buffer_size` (`0x2000u` changed to `0x1000u` in `AsdWork_Alloc`)
  - `wrong_thread_priority` (`0x11u` changed to `0x10u` in `AsdThread_Create`)
  - `missing_abort_on_failure` (`if (res < 0)` changed to `if (res > 0)`)
  - `wrong_thread_desc_fn1` (`kS4PlayerDesc1Addr` changed to `kS4PlayerDesc2Addr`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_003516a8_experiment.py`: **3 passed in 6.62s**.

## Limitations
- All nine extern callees (`AsdDecoder_Reset` at `0x0034EF48`, `AsdSync_Init` at `0x002C541C`, `AsdPlayer_InitLock` at `0x002C3B00`, `AsdSync_Signal` at `0x002C4244`, `AsdWork_Alloc` at `0x002C34A4`, `AsdMemory_AllocHeap` at `0x002C23F8`, `AsdHeap_Init` at `0x002BCF34`, `AsdThread_Create` at `0x002BCE50`, and `AsdKernel_AbortOnFailure` at `0x002C5468`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument tracing.
