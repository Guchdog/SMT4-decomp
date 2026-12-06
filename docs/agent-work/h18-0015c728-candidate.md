# `aocFileLoad_func_0015c728` Semantic Candidate (`0x0015C728..0x0015CFD4`)

## Summary

- **Symbol**: `aocFileLoad_func_0015c728` (`[0x0015C728, 0x0015CFD4)`, `2220` bytes in `extracted/exefs/code.bin`)
- **Candidate**: `experiments/semantic_equivalence/h18_0015c728_candidate.cpp` (`extern "C" void h18_0015c728_candidate(void* ctx, void* job_ptr)`)
- **Compiled ARMv6K size**: `1780` bytes (`AocFile_Close` helper `52` bytes; `0` bytes `.rodata`)
- **Runner**: `tools/h18_0015c728_experiment.py`
- **Tests**: `tests/test_h18_0015c728_experiment.py`

## Contract Fixes Applied

Following `docs/agent-work/h18-aoc-contract.md` and direct disassembly of `0x0015C728..0x0015CFD4`:
1. **`&result` vs `&file.handle`**: `Result_IsClassA`, `Result_IsClassB`, and `Result_Value` in the retry-classification block receive `&path_object.result` (`sp + 0x24`), not `&file.handle` (`sp + 0x0C`), and `AocPathObject` embeds `SdkResult result` at `+0x04..+0x0B` so `path_object = built` populates `result` identically to `code.bin`.
2. **Sequential `-4` / `-5` result normalization checks**: Matches `0x0015CF48..0x0015CFC8` where `-4` and `-5` are checked sequentially via `AocNormaliseResultCode(Result_Value(&path_object.result))`.
3. **ARM/Thumb `blx` interworking**: `MbsInit` (`0x002B9426`), `MbrLen` (`0x002B9408`), and `MbrToWc` (`0x002C6388`) are relocated as ARM `blx` instructions targeting Thumb stubs.

## Offline Differential Verification

Executed in Unicorn `UC_CPU_ARM_11MPCORE` with VFPv2 enabled against pinned `extracted/exefs/code.bin` (`SHA-256: 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`):

- **Cases (`14/14` passed)**:
  - `state_2_cancel`, `state_3_noop`
  - `state_1_no_flag2`, `state_1_sync_load`, `state_1_async_callback`, `state_1_async_immediate`
  - `state_0_idle_no_flag2`, `state_0_idle_with_flag2`
  - `state_0_success_callback_mode1` (UTF-8->UTF-16 conversion, `AsdFile_Open`, `AsdFile_GetSize`, `AsdWork_Alloc2` 6-arg mode 1, `AsdFile_Read`, `AsdFile_Close`, `*out`, indirect `job->callback`, `notify`)
  - `state_0_success_nocallback_mode10_prealloc` (`buffer != nullptr`, `callback == nullptr`, `context->initialized == 0`, `AocPath_BuildLocal`)
  - `state_0_error_class_a_minus4` (`Result_IsClassA(&result)` -> `AsdFile_NotifyClose`)
  - `state_0_error_class_b_minus5_empty_read` (`read_count == 0` -> `0xD9004586`, `Result_IsClassB(&result)` -> `AsdFile_NotifyClose`)
  - `state_0_error_non_retryable_0xc9413891`
  - `state_0_error_check98_reinit` (`AocPath_Commit` with `0x66`)
- **ABI Preservation**: Verified `sp == ENTRY_SP`, `r4..r11`, and `d8..d15` preserved across all 14 cases.
- **Compiled Mutant Negative Controls (`3/3` detected)**:
  - `wrong_result_ptr_file_handle`: detected on `state_0_error_class_a_minus4`
  - `skip_callback`: detected on `state_0_success_callback_mode1`
  - `wrong_alloc_flag_mode1`: detected on `state_0_success_callback_mode1`

## Caveats

- External callees (26 targets) and `job->callback` are stubbed in the offline Unicorn harness.
