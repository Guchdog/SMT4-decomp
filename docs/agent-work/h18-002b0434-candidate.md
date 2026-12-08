# H18 Candidate Report: `AsdFile_func_002b0434` (`0x002B0434`)

## Target & Artifacts
- **Original function**: `smt4::engine::AsdFile_func_002b0434(const char*, u8)` (`0x002B0434..0x002B0614`, 480 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002b0434_candidate.cpp` (`extern "C" void* h18_002b0434_candidate(const char* path, u8 mode)`)
- **Compiled ARMv6K size**: 528 bytes `.text` + 8 bytes `.rodata` (`"rom:/%s"`)
- **Differential runner**: `tools/h18_002b0434_experiment.py`
- **Tests**: `tests/test_h18_002b0434_experiment.py`

## Semantics & Contract Notes
- Acquires `g_AsdFile.mutex` (`0x00465010`) via `AsdKernel_WaitProcessWideKey(&lock_out, &lock_key, 1, 0, -1, -1)` (`0x002C42FC`) and calls `AsdKernel_AbortOnFailure(result)` (`0x002C5468`) on negative status.
- Allocates a `0x144`-byte `AsdFileRequest` via `AsdMem_Alloc(0x100, 0x100, 0, 0x144, 1)` (`0x002C4B84`) and zeroes it with `AsdMem_Zero(request, 0x144)` (`0x002C4B30`).
- Appends the new request to the tail of the doubly linked list rooted at `g_AsdFile.head` (`0x0046500C`, `next` at `+0x13C`, `prev` at `+0x140`).
- Calls `AsdString_Length(path)` (`0x002C3290`), clamps the scan window to `min(length, 8)` bytes, and checks for `':'`:
  - If `':'` is found within the first 8 bytes, copies `path` into `request->path` (`+0x02C`) via `AsdString_Strcpy` (`0x002BF86C`).
  - Otherwise, formats `"rom:/%s"` into `request->path` via Thumb `UiText_Format` (`0x002BE7FC`, `blx` target `0x002BE7FD`).
- Initializes `state = 0`, `mode` (`+0x020`), `buffer = nullptr`, `field_10 = 0`, `field_14 = 0`, `file_size = 0`, `request_size = 0x80` (`+0x028`), `file = nullptr`, `pending = 1` (`+0x004`), and `completed = 0` (`+0x008`).
- Releases `g_AsdFile.mutex` via `AsdKernel_ReleaseMutex(&release_slot, g_AsdFile.mutex, 1)` (`0x002C5450`), aborting on negative status, and returns `request` in `r0` (consumed by 4 `code.bin` callers: `0x00155BC8`, `0x0029A2F4`, `0x0029BE00`, `0x002C5EB4`).

## Validation Results
- `python tools/h18_002b0434_experiment.py --overwrite`: **passed** (`528` B `.text`, `8` B `.rodata`, `10/10` scenarios across `null_path_mode0`, `relative_path_mode1`, `scheme_rom_mode2`, `scheme_at_index7_boundary`, `colon_at_index8_outside_scan`, `append_to_existing_list`, and 4 randomized cases with `r0` return parity, full `0x144`-byte `AsdFileRequest` + `g_AsdFile.head`/linked-list parity, ordered callee trace parity, Thumb `CPSR.T` interworking check, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_return_null` (`return nullptr;`)
  - `wrong_request_size` (`request->request_size = 0x40u;`)
  - `wrong_pending_flag` (`request->pending = 0;`)
  - `wrong_scheme_scan_limit` (`length = 4;` instead of `8`)
- `python -m pytest -q tests/test_h18_002b0434_experiment.py`: **3 passed**.

## Limitations
- Extern callees (`AsdKernel_WaitProcessWideKey`, `AsdKernel_ReleaseMutex`, `AsdKernel_AbortOnFailure`, `AsdMem_Alloc`, `AsdMem_Zero`, `AsdString_Length`, `AsdString_Strcpy`) and Thumb `UiText_Format` (`0x002BE7FC`) are stubbed at their `code.bin` VAs with deterministic behavior.
- `AsdString_Length` stub returns `0` on `nullptr` and `UiText_Format` formats `nullptr` as `"(null)"` so null-path parity can be tested without a data abort.
