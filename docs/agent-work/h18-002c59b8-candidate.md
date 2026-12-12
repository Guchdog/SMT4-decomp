# H18 Candidate: `AsdSequence_func_002c59b8` (`0x002c59b8`)

- **Function**: `AsdSequence_func_002c59b8` (`0x002c59b8 .. 0x002c5a6c`, 180 B)
- **Source**: `src/engine/asd_scene.cpp:925` (original TU: `AsdSequence.cpp`)
- **Candidate**: `experiments/semantic_equivalence/h18_002c59b8_candidate.cpp`
- **Runner**: `tools/h18_002c59b8_experiment.py`
- **Tests**: `tests/test_h18_002c59b8_experiment.py`

## Contract Summary

- **Signature / ABI**: `void AsdSequence_func_002c59b8(u32 index, const void* data, u32 size)` (standard AAPCS).
- **Behavior**:
  1. Reads `g_AsdSequence` at `0x004E3F4C` (`AsdSequenceState`).
  2. Checks `state->table[index].selector != 0`. If `0`, returns immediately without updating `requested`, `buffer`, `buffer_size`, or calling any callback.
  3. Stores `state->requested = index` (`+0x0C`).
  4. If `data != nullptr`: calls `AsdMem_Alloc(0x100, 0x100, 0, size, 1)` (`0x002C4B84`), stores `state->buffer` (`+0x10`) and `state->buffer_size = size` (`+0x14`), and copies `size` bytes from `data` to `buffer` via `AsdMem_Copy` (`0x002C5FF4`).
  5. If `data == nullptr`: clears `state->buffer = nullptr` and `state->buffer_size = 0`.
  6. If `state->current >= 0` (`+0x08`, signed `s32`): invokes `reinterpret_cast<void (*)()>(state->table[state->current].callback)()`.

## Offline Differential Verification

- Executed in Unicorn ARMv6K (`UC_CPU_ARM_11MPCORE`) against pinned `extracted/exefs/code.bin`.
- Direct cases cover:
  - `selector == 0` early return
  - `data == nullptr` clearing `buffer`/`buffer_size` with `current == 0`
  - `data != nullptr` with `current < 0` (no callback)
  - `data != nullptr` with `current >= 0` (alloc, copy, callback)
  - Additional seeded random scenarios
- Negative-control compiled mutants:
  - `ignore_selector_zero`
  - `skip_null_buffer_clear`
  - `wrong_current_sign_check` (`>= 0` -> `> 0`)
  - `wrong_alloc_flag` (`1u` -> `0u`)
- Limitation: `AsdMem_Alloc`, `AsdMem_Copy`, and synthetic sequence callbacks are stubbed in Unicorn with deterministic memory/return effects and argument/order tracing.
