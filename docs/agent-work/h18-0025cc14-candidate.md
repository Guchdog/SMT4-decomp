# `effParts_func_0025cc14` (`0x0025cc14`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0025cc14..0x0025ccb8` (`164` bytes, including literal pool at `0x0025ccb0..0x0025ccb8`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_effect.cpp` (`effParts_func_0025cc14` at line 858)
- **Existing candidate check**: No prior `h18_*` candidate covered `0x0025cc14..0x0025ccb8`.
- **Literal pool**:
  - `0x0025ccb0`: `0x0000045e` (dead debug line arg)
  - `0x0025ccb4`: `0x004093f8` (dead debug file arg)

## ABI & Signature
```cpp
extern "C" void h18_0025cc14_candidate(
    EffPartsBuffer* self, const void* src, s32 size, u16 tag);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `EffPartsBuffer`: `+0x1C tag` (`u16`), `+0x20 data` (`void*`), `+0x24 size` (`s32`), `+0x28 owned_buf` (`void*`), size `0x2C`.

## Semantics
1. If `self->owned_buf != nullptr` (`+0x28`): calls `AsdMem_Free(self->owned_buf)` (`0x002C4360`) and clears `self->data = nullptr`, `self->size = 0`, `self->owned_buf = nullptr`.
2. If `src == nullptr || size <= 0` (signed comparison matching `cmp r7, #0; cmpne r5, #0; ble`), returns immediately.
3. Allocates via `AsdMem_AllocAligned(0x10000, 0x100, 0, size, 0x10, 1)` (`0x002C34A4`).
4. Stores `self->tag = tag` as a 16-bit write (`strh r6, [r4, #0x1C]`, preserving `+0x1E..+0x1F`), `self->owned_buf = buf`, `self->data = buf`, `self->size = size`.
5. Copies `size` bytes from `src` to `buf` via `memcpy(buf, src, size)` (`0x002C5FF4`, tail call in original).

## Validation Results
- **Candidate compiled size**: `176` bytes (`.rodata`: `0` bytes; original `164` B)
- **Candidate SHA-256**: `7c0f4c0d9f8cb586ffb74ec79ae239312edc8b97f9564217f7d3a04eb9fae300`
- **Differential runner**: `python tools/h18_0025cc14_experiment.py --output build/agent-work/h18-0025cc14/self --overwrite` -> `passed: true` (`10/10` cases: 6 targeted + 4 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0025cc14_experiment.py` -> `3 passed in 5.15s` (`10/10` differential cases with `--seed 29 --cases 4`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `skip_free_old_buffer` (`if (self->owned_buf != nullptr)` -> `if (false && ...)`)
2. `wrong_alloc_alignment` (`0x10u` -> `0x20u`)
3. `u32_tag_store_clobbers_upper_half` (`self->tag = tag` -> 32-bit store)
4. `wrong_size_zero_guard` (`size <= 0` -> `size < 0`)
5. `skip_clear_size_after_free` (omit `self->size = 0;`)

## Limitations
- All 3 extern callees (`AsdMem_Free` at `0x002C4360`, `AsdMem_AllocAligned` at `0x002C34A4`, and `memcpy` at `0x002C5FF4`) are stubbed at their `code.bin` VAs with deterministic outputs and full argument tracing.
- Original ends with a tail call `b #0x2c5ff4` to `memcpy`; the candidate emits a normal or tail call with identical observable state on return.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
