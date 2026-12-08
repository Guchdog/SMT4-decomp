# H18 Candidate Report: `AsdLoadFile_func_002ae6c8` (`0x002AE6C8`)

## Target & Artifacts
- **Original function**: `smt4::engine::AsdLoadFile_func_002ae6c8(const char*, u32*, u32, void*, f32, u32)` (`0x002AE6C8..0x002AE818`, 336 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002ae6c8_candidate.cpp` (`extern "C" __attribute__((pcs("aapcs"))) u32 h18_002ae6c8_candidate(const char* name, u32* out_status, u32 flags, void* owner, f32 scale, u32 size)`)
- **Compiled ARMv6K size**: 300 bytes `.text` + 8 bytes `.rodata` (`"rom:/%s"`)
- **Differential runner**: `tools/h18_002ae6c8_experiment.py`
- **Tests**: `tests/test_h18_002ae6c8_experiment.py`

## Semantics & Contract Notes
- Uses `__attribute__((pcs("aapcs")))` under `-mfloat-abi=hard` so `f32 scale` is read from `[sp+0]` and `u32 size` from `[sp+4]`, matching the soft-float AAPCS stack layout of `0x002AE6C8`.
- Zero-initializes a `0x100`-byte stack `path` buffer via `AsdMem_Zero(path, 0x100)` (`0x002C4B30`).
- Checks `g_AsdLoadFileRawPath` (`0x00465040`, `u8`) and `AsdFile_HasScheme(name)` (`0x002B0614`):
  - If either is non-zero, formats `name` into `path` via Thumb `UiText_Format(path, name)` (`0x002BE7FC`, `blx` target `0x002BE7FD`).
  - Otherwise, formats `"rom:/%s"` with `name` into `path` via Thumb `UiText_Format(path, "rom:/%s", name)`.
- Allocates a `0x18`-byte `AsdLoadFileContext` via `AsdMem_Alloc(0x100, 0x100, 0, 0x18, 0)` (`0x002C4B84`) and stores `out_status` (`+0x14`), `owner` (`+0x04`), `scale` (`+0x08`), `flags` (`+0x0C`), and `size` (`+0x10`).
- Zeroes `*out_status` if `out_status != nullptr`.
- Calls `AsdFile_CreateRequestWithCallback(path, 0, 0x00155B30, context)` (`0x00155BBC`) and stores the returned request pointer at `context->request` (`+0x00`).
- Maps `flags & 3` into `read_mode` (`bit 0 -> 0x1`, `bit 1 -> 0x10`), calls `AsdFile_SetReadMode(context->request, read_mode)` (`0x002B0418`), and returns `AsdFile_SetRequestSize(context->request, size)` (`0x0014E744`) in `r0` (consumed by 5 `code.bin` callers: `0x0015CDEC`, `0x00297718`, `0x002A1500`, `0x002A6584`, `0x002B67D4`).

## Validation Results
- `python tools/h18_002ae6c8_experiment.py --overwrite`: **passed** (`300` B `.text`, `8` B `.rodata`, `10/10` scenarios across `relative_flags0_with_status`, `relative_flags1_null_status`, `scheme_flags2_with_status`, `raw_path_override_flags3`, `flags_upper_bits_ignored`, `negative_zero_scale`, and 4 randomized cases with `r0` return parity, `*out_status` parity, full `0x18`-byte `AsdLoadFileContext` parity including `scale` bits, ordered callee trace parity, Thumb `CPSR.T` interworking check, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_read_mode_bit2` (`read_mode |= 0x20u;`)
  - `wrong_scale_zero` (`context->scale = 0.0f;`)
  - `wrong_out_status_value` (`*out_status = 1u;`)
  - `wrong_raw_path_check` (`if (false && raw_path != 0u && AsdFile_HasScheme(name) != 0u)`)
- `python -m pytest -q tests/test_h18_002ae6c8_experiment.py`: **3 passed**.

## Limitations
- Extern callees (`AsdMem_Zero`, `AsdFile_HasScheme`, `AsdMem_Alloc`, `AsdFile_CreateRequestWithCallback`, `AsdFile_SetReadMode`, `AsdFile_SetRequestSize`) and Thumb `UiText_Format` (`0x002BE7FC`) are stubbed at their `code.bin` VAs with deterministic behavior.
- `g_AsdLoadFileRawPath` (`0x00465040`) is explicitly initialized per scenario in Unicorn data memory.
