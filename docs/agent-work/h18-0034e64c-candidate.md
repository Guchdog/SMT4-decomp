# H18 Candidate Report: `helper_S4AudioDevice_func_0034e64c` (`0x0034e64c`)

## Target & Artifacts
- **Original function**: `helper_S4AudioDevice_func_0034e64c(void* device, u32 count, void* data, u32 size)` (`0x0034E64C..0x0034E828`, 476 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0034e64c_candidate.cpp` (`extern "C" u32 h18_0034e64c_candidate(void* device, u32 count, void* data, u32 size)`)
- **Compiled ARMv6K size**: 528 bytes `.text` + 16 bytes `.rodata` (`S4ThreadDesc` initializer `{4, 0x00123BAC, 0x00123BD8, 0x00123BC8}`)
- **Differential runner**: `tools/h18_0034e64c_experiment.py`
- **Tests**: `tests/test_h18_0034e64c_experiment.py`

## Semantics & Contract Notes
- Calls `AsdSound_InitDsp()` (`0x0011BD78`).
- If `data != nullptr && size != 0`, calls `nn_sdk_func_0035a52c(data, size, 0xFFu, 0xFFu)` (`0x0035A52C`); otherwise calls `engine_func_0011be44()` (`0x0011BE44`).
- Calls `engine_func_0011cb3c()` (`0x0011CB3C`) and `engine_func_002bce38(1.0f)` (`0x002BCE38`, passing `1.0f` in `s0` via `aapcs-vfp`).
- Checks `g_S4AudioDevice.device` (`0x0044D0F8 + 0x04`); if non-null, returns `0`.
- Stores `count` at `+0x14` and `device` at `+0x04`, then invokes `device->vtable[0](device, count * 0x70u, 4u)` and stores the returned buffer pointer at `+0x08`. If `buffer == nullptr`, clears `device` (`+0x04`) and `count` (`+0x14`) to `0` and returns `0`.
- Zeroes `buffer` (`count * 0x70u` bytes) via `AsdMem_Zero` (`0x002C4B30`), clears `g_S4AudioDevice.field_18` (`+0x18`) and `field_1C` (`+0x1C`), and initializes `g_MobiclipLock` (`0x004C40F8`) via `AsdMemBlock_InitLock` (`0x002C3B00`).
- Allocates `0x1000`-byte `heap_buffer` (`+0x0C`) via `AsdWork_Alloc(0x100u, 0x100u, 0u, 0x1000u, 0x1000u, 1u)` (`0x002C34A4`) and `0x18`-byte `S4AudioHeap` (`+0x10`) via `AsdMemory_func_002c23f8(0x18u)` (`0x002C23F8`), zeroing `+0x00..+0x10` when non-null.
- Initializes the heap with `AsdHeap_Init(heap, heap_buffer, 0x1000u)` (`0x002BCF34`).
- Creates `g_S4AudioThread` (`0x0044D128`) via `AsdThread_Create(0x0044D128, &thread_desc, 0x0034E928, &thread_arg, heap->field_08 + heap->field_0C, 2u, -2, 0u)` (`0x002BCE50`), calls `AsdKernel_AbortOnFailure(res)` (`0x002C5468`) if `res < 0`, and returns `1`.
- Unused diagnostic literals (`c:\SMT4\XRD686\sdds4\program\mobiclip_ctrl\helper_S4AudioDevice.cpp` at `0x00404F90` and line `0x10F`) in the ROM's literal pool are overwritten before `AsdWork_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_0034e64c_experiment.py --output build/agent-work/h18-0034e64c/self --overwrite`: **passed** (`528` B `.text`, `16` B `.rodata`, `8/8` scenarios across `data_and_size_success`, `null_data_else_branch`, `zero_size_else_branch`, `already_initialized_early_exit`, `vtable_alloc_failure`, `thread_create_negative_abort`, `random_0`, `random_1` with full `g_S4AudioDevice` (`0x20` B), `g_S4AudioThread` (`0x08` B), `g_MobiclipLock` (`0x0C` B), `S4AudioHeap` (`0x18` B), and allocated buffer memory parity, ordered callee trace including `aapcs-vfp` `s0 = 0x3f800000`, `S4ThreadDesc` and stack args, return value `r0`, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_vfp_float` (`1.0f` changed to `2.0f`)
  - `wrong_buffer_stride` (`count * 0x70u` changed to `count * 0x6Cu`)
  - `wrong_thread_priority` (`2u` changed to `3u`)
  - `wrong_thread_processor` (`-2` changed to `-1`)
  - `missing_abort_on_neg` (`res < 0` changed to `res < -10`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_0034e64c_experiment.py`: **3 passed in 5.67s**.

## Limitations
- All external callees (`0x0011BD78`, `0x0035A52C`, `0x0011BE44`, `0x0011CB3C`, `0x002BCE38`, `device->vtable[0]`, `0x002C4B30`, `0x002C3B00`, `0x002C34A4`, `0x002C23F8`, `0x002BCF34`, `0x002BCE50`, and `0x002C5468`) are stubbed with deterministic memory/return effects and argument/VFP/descriptor tracing.
