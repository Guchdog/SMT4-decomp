# `AsdModel_func_0014515c` (`0x0014515c`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0014515c..0x0014540c` (`688` bytes, including literal pool at `0x001453bc..0x0014540c`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_model.cpp` (`#if 0` draft + exact ARM body at `0x0014515c`)
- **Existing candidate check**: No prior `experiments/semantic_equivalence/h18_*.cpp` covered `0x0014515c..0x0014540c` (only referenced as a callee from `h18_00192594_candidate.cpp`).
- **Literal pool**:
  - `0x001453bc`: `0x00409490` -> `"ATBC"`
  - `0x001453c0`: `0x00409498` -> `"EPLSIGN"`
  - `0x001453c4`: `0x000006cb` (dead debug line arg)
  - `0x001453c8`: `c:\SMT4\XRD686\AsdSDK\Source\Gfx\Model\AsdModel.cpp` (dead debug file arg)

## ABI & Signature
```cpp
extern "C" void h18_0014515c_candidate(AsdModelWork* model, const u8* atbc); // (r0, r1) -> void
```
- ARMv6K AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- ARM->Thumb interworking verified via `cpsr & 0x20` when calling `AsdMem_Compare` (`0x002C1A49u`, Thumb `0x002C1A48`).
- `AsdMem_CopyFrom` (`0x002BD610`) takes `(src, dst, size)` (verified against `0x002BD610` prologue swapping `r0`/`r1` into `memcpy`).
- Layout `static_assert`s enforce:
  - `AtbcHeader`: `+0x08 chunk_count`, `+0x10 table_offset`.
  - `EplSignHeader`: `+0x08 next_delta`, size `0x10`.
  - `EplSignEntry`: `+0x00 begin`, `+0x02 end`, `+0x0C flags`, `+0x14 payload`.
  - `AtbcKeySlot`: `+0x00 flags`, `+0x04 key` (`u32`, matching `str r4, [r5, #4]`), `+0x08 part`, size `0x0C`.
  - `AsdModelWork`: `+0x94 atbc_chunk_count`, `+0x98 atbc_key_count`, `+0x9C atbc_keys`.

## Semantics
1. Calls `AsdMem_Compare(atbc, "ATBC", 4)` unconditionally; if `0`, reads `chunk_count = *(s32*)(atbc + 8)`, else `0`.
2. Stores `model->atbc_chunk_count = chunk_count` and `model->atbc_key_count = 0`.
3. **Pass 1** (for `i` in `0..chunk_count-1`): resolves the `i`-th `EPLSIGN` entry (`atbc + table_offset`, stepping by `next_delta` after verifying `"EPLSIGN"` for 7 bytes and copying header via `0x002BD610`). If `flags & 1`, adds `(s32)end - (s32)begin + 1` to `key_count`.
4. Stores `model->atbc_key_count = key_count`. If `key_count == 0`, stores `model->atbc_keys = nullptr` and returns.
5. Allocates `key_count * 12` bytes via `AsdMem_Alloc(0x100, 0x100, 0, size, 1)` (`0x002C4B84`) into `model->atbc_keys`.
6. **Pass 2** (for `i` in `0..model->atbc_chunk_count-1`): for each `EPLSIGN` entry with `flags & 1`, emits one `AtbcKeySlot` for each `key` in `[begin, end]` inclusive:
   - `slot->part = EffParts_Create(entry + 0x14)` (`0x002A51DC`)
   - `slot->key = (u32)key` (full 32-bit store, fixing the `#if 0` draft's `u16` store discrepancy)
   - `slot->flags = entry->flags`

## Validation Results
- **Candidate compiled size**: `884` bytes (`.rodata`: `13` bytes for `"ATBC\0"` and `"EPLSIGN\0"`; original `688` B)
- **Candidate SHA-256**: `6a4a51d91989937463ffde6f979ab2c9ee191f410717ac8516b7222fc02ab113`
- **Differential runner**: `python tools/h18_0014515c_experiment.py --output build/agent-work/h18-0014515c/self --overwrite` -> `passed: true` (`10/10` cases: 7 targeted + 3 randomized; all `abi_ok`, `parity_ok`, `thumb_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0014515c_experiment.py` -> `3 passed in 6.18s` (10 differential cases with `--seed 29 --cases 3`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `u16_key_store_leaves_upper_bits` (16-bit `key` store leaves pre-filled upper bits dirty)
2. `wrong_alloc_stride` (`sizeof(AtbcKeySlot)` -> `8u`)
3. `wrong_flag_mask` (`flags & 1u` -> `flags & 2u`)
4. `exclusive_end_range` (`key <= end` -> `key < end` in pass 2)
5. `wrong_payload_offset` (`entry->payload` -> `entry->payload - 4`)
6. `wrong_span_missing_plus_one` (`key_count += span + 1` -> `key_count += span`)

## Limitations
- All 4 extern callees (`0x002C1A48` [Thumb], `0x002BD610`, `0x002C4B84`, `0x002A51DC`) are stubbed in Unicorn at their `code.bin` VAs with deterministic behavior and full argument tracing.
- Malformed `EPLSIGN` headers (missing magic or `chunk_count` mismatch) are not tested because the original leaves `r7` unmodified/uninitialized and dereferences it unconditionally.
- Null `model`/`atbc` pointers are not tested because the original passes `atbc` directly to `AsdMem_Compare` without a null check.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
