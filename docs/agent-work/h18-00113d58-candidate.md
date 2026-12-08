# H18 Candidate Report: `AsdFile_func_00113d58` (`0x00113D58`)

## Target & Artifacts
- **Original function**: `smt4::engine::AsdFile_func_00113d58()` (`0x00113D58..0x00114374`, 1564 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_00113d58_candidate.cpp` (`extern "C" void h18_00113d58_candidate(void)`)
- **Compiled ARMv6K size**: 1608 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_00113d58_experiment.py`
- **Tests**: `tests/test_h18_00113d58_experiment.py`

## Semantics & Contract Notes
- Implements the `AsdFile` worker thread loop:
  - Waits on `g_AsdFile.sync` (`0x00465024`) via `AsdSync_Wait` (`0x002C3628`) and exits immediately if `g_AsdFile.field_00 != 0`.
  - Snapshots `g_AsdFile.head` (`0x0046500C`) under `g_AsdFile.mutex` (`0x00465010`) via `AsdKernel_WaitProcessWideKey` (`0x002C42FC`) / `AsdKernel_ReleaseMutex` (`0x002C5450`), aborting via `AsdKernel_AbortOnFailure` (`0x002C5468`) on negative status.
  - On `request == nullptr`, checks `g_AsdFile.field_00 != 0` to exit, otherwise locks `g_AsdFile.sync` via `AsdSync_Lock` (`0x00138F5C`) and sleeps via `AsdThread_Sleep(0x002DC6C0, 0)` (`0x002BB490`) before looping back to `AsdSync_Wait`.
  - For requests in `state == 4 || state == 5`: decrements `request->pending -= request->completed` under the mutex; if `pending > 0`, advances to `request->next`; otherwise unlinks `request` from the doubly linked list (`g_AsdFile.head`, `next` `+0x13C`, `prev` `+0x140`), frees `request->buffer` via `AsdMem_Free` (`0x002C4360`) when `field_10 == 0 && buffer != nullptr`, clears `request->buffer = nullptr`, frees `request`, and advances to `next`.
  - Runs `request->cancel_callback(request->path)` under the mutex and clears `cancel_callback` when non-null.
  - For `state == 0`: allocates/initializes `0x18`-byte `AsdFileObject` (`AsdMemory_func_002c23f8`, vtable table `0x00420870`), converts `request->path` to UTF-16 via Thumb `MbsInit` (`0x002B9427`), `MbrLen` (`0x002B9409`), and `MbrToWc` (`0x002C6389`), opens the file via `AsdFile_Open` (`0x002BB8E4`), records `state = 5` if `open_result & 0x80000000`, queries `file_size` via `vtable[0x24]`, seeks to `0` via `vtable[0x0C]` (`(void*, u64, u32)` with ARM EABI `r1` padding), allocates `request->buffer` via `AsdWork_Alloc2` (`0x002BF798`) according to `read_mode` (`0x10`, `1`, `0x11`, default) when `buffer == nullptr`, reads under `*0x00465124` (`AsdMemLock_Acquire` / `AsdMemLock_Release`, setting `g_AsdFile.field_04 = 1/0`), records `state = 5` if `read_result & 0x80000000`, closes handle (`AsdFile_NotifyClose` if bit 0 set, `AsdFile_ReleaseHandle` on `handle & ~1`), calls `vtable[1]` destructor, and sets `state = 3; file = nullptr; state = 4;`.
  - For `state == 3`: promotes `request->state = 4`.
  - For `state == 4 || state == 5`: invokes `request->callback(callback_arg ? callback_arg : request)` under the mutex, then advances to `request->next`.

## Validation Results
- `python tools/h18_00113d58_experiment.py --overwrite`: **passed** (`1608` B `.text`, `0` B `.rodata`, `14/14` scenarios across `clean_exit_immediate`, `idle_sleep_then_exit`, `state0_read_mode_default_and_cb`, `state0_read_mode_0x10_prealloc_buf`, `state0_read_modes_1_and_0x11`, `state0_open_error_path`, `state0_read_error_path`, `state3_promote_and_cancel_cb`, `state4_5_unlink_and_pending_queue`, `state1_and_state2_noop_advance`, and 4 randomized cases with full callee trace parity, `g_AsdFile` / `AsdFileRequest` / buffer parity, Thumb & ARM `CPSR.T` interworking checks, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_read_mode_0x10_flag`
  - `wrong_unlink_skip_buffer_free`
  - `wrong_open_error_no_state5`
  - `wrong_sleep_duration`
- `python -m pytest -q tests/test_h18_00113d58_experiment.py`: **3 passed** (verified after final edits).

## Limitations
- Extern callees (`AsdSync_*`, `AsdThread_Sleep`, `AsdKernel_*`, `AsdMemory_func_002c23f8`, `AsdWork_Alloc2`, `AsdMem_Free`, `AsdFile_*`, `AsdMemLock_*`), Thumb `Mbs*` callees, and `AsdFileObject` vtable slots are stubbed at their `code.bin` VAs with deterministic behavior.
- `AsdThread_Sleep` sets `g_AsdFile.field_00 = 1` after the first idle sleep so the infinite worker loop terminates deterministically in offline emulation.
- `AsdFileObject::Seek` stub ignores `r1` because ARM EABI aligns the 64-bit `offset` argument to `r2:r3`, leaving `r1` as unspecified padding.
