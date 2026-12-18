# `effParts_func_0024972c` (`0x0024972c`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0024972c..0x002497d0` (`164` bytes, including literal pool at `0x002497c8..0x002497d0`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_effect.cpp`
- **Existing candidate check**: No prior `experiments/semantic_equivalence/h18_*.cpp` covered `0x0024972c..0x002497d0` (only referenced as a callee from `h18_0024246c_candidate.cpp`).
- **Literal pool**:
  - `0x002497c8`: `0x00000438` (dead debug line arg)
  - `0x002497cc`: `0x004093f8` (dead debug file arg)

## ABI & Signature
```cpp
extern "C" void h18_0024972c_candidate(
    EffPartsBlob* self, const void* src, s32 size, u16 tag); // (r0, r1, r2, r3) -> void
```
- ARMv6K AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `EffPartsBlob`: `+0x0C tag` (`u16`), `+0x10 data`, `+0x14 size` (`s32`), `+0x18 alloc`, size `0x1C` (`+0x00..+0x0B` and `+0x0E..+0x0F` untouched).

## Semantics
1. If `self->alloc != nullptr` (`+0x18`), calls `AsdMem_Free(self->alloc)` (`0x002C4360`) and clears `self->data = nullptr`, `self->size = 0`, `self->alloc = nullptr`.
2. If `src == nullptr || size <= 0` (matching `cmp r7, #0; cmpne r5, #0; ble 0x2497c0`), returns early without updating `self->tag`.
3. Allocates `buf = AsdMem_AllocEffect(0x10000, 0x100, 0, (u32)size, 0x10, 1)` (`0x002C34A4`).
4. Stores `self->tag = tag` (`strh`), `self->alloc = buf`, `self->data = buf`, `self->size = size`.
5. Copies `size` bytes from `src` to `buf` via `AsdMem_Copy(buf, src, (u32)size)` (`0x002C5FF4`, tail-called in original).

## Validation Results
- **Candidate compiled size**: `176` bytes (`.rodata`: `0` bytes; original `164` B)
- **Candidate SHA-256**: `64372863eab853c899460f329249538eb547b5e10bf2fabfae7a8d5eb5a715f8`
- **Differential runner**: `python tools/h18_0024972c_experiment.py --output build/agent-work/h18-0024972c/self --overwrite` -> `passed: true` (`11/11` cases: 7 targeted + 4 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0024972c_experiment.py` -> `3 passed`.

## Negative Controls (`5/5` detected)
1. `skip_free_existing` (`if (self->alloc != nullptr)` -> `if (false && self->alloc != nullptr)`)
2. `wrong_signed_size_guard` (`size <= 0` -> `size == 0`; faults on `-4` copy in Unicorn and is detected)
3. `wrong_alloc_align` (`0x10u` -> `0x08u`)
4. `omit_tag_store` (omitted `self->tag = tag;`)
5. `skip_memcpy` (omitted `AsdMem_Copy(buf, src, static_cast<u32>(size));`)

## Limitations
- All 3 extern callees (`0x002C4360`, `0x002C34A4`, `0x002C5FF4`) are stubbed in Unicorn at their `code.bin` VAs with deterministic behavior and full argument tracing.
- Null `self` pointer is not tested because the original dereferences `self+0x18` unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
