# `AsdModel_ReloadEffectParts` (`0x0014ece0`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x0014ece0..0x0014ef80` (`672` bytes, including literal pool at `0x0014ef40..0x0014ef80`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_model.cpp` (`AsdModel_ReloadEffectParts`, `#if 0` draft at line 668)
- **Existing candidate check**: No prior `h18_*` candidate covered `0x0014ece0..0x0014ef80`.
- **Literal pool**:
  - `0x0014ef40`: `0x00409490` (`"ATBC"`)
  - `0x0014ef44`: `0x00409498` (`"EPLSIGN"`)
  - `0x0014ef48`: `0x00000699` (dead debug line arg)
  - `0x0014ef4c`: `"c:\\SMT4\\XRD686\\AsdSDK\\Source\\Gfx\\Model\\AsdModel.cpp"` (dead debug file arg)

## ABI & Signature
```cpp
extern "C" void h18_0014ece0_candidate(AsdModelWork* model, const void* atbc, s32 filter);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Interworking: calls Thumb `memcmp` at `0x002C1A48` via function pointer `0x002C1A49u`.
- Layout `static_assert`s enforce:
  - `AtbcChunkHeader`: `+0x08 next_offset`, size `0x10`.
  - `AtbcEplEntry`: `+0x00 begin` (`u16`), `+0x02 end` (`u16`), `+0x0C flags` (`u32`), `+0x10 filter` (`s32`), `+0x14 payload`.
  - `EffectPartSlot`: `+0x00 flags`, `+0x04 key` (`u32`), `+0x08 part` (`void*`), size `0x0C`.
  - `AsdModelWork`: `+0x94 atbc_chunk_count`, `+0xA0 effect_part_count`, `+0xA4 effect_parts`.

## Semantics
1. Sets `model->effect_part_count = 0`.
2. **Pass 1 (count)**: For `i = 0; i < model->atbc_chunk_count; ++i` (re-loading `model->atbc_chunk_count` each iteration):
   - Walks the inlined `FindEplEntry(atbc, i)`: compares `atbc` to `"ATBC"` (4 bytes via `0x002C1A48` Thumb), checks `table_count = *(s32*)(atbc + 8) > 0 && i < table_count`, walks chunks from `atbc + *(s32*)(atbc + 0x10)` checking `"EPLSIGN"` (7 bytes), copies each `0x10`-byte header to stack via `0x002BD610`, and advances by `header.next_offset` (`+0x08`). Returns `cursor + 0x10`.
   - Skips entries where `(entry->flags & 1u) != 0` or `entry->filter != filter`.
   - Accumulates `key_count = (s32(end) - s32(begin)) + key_count + 1` (unconditionally, even if `begin > end`).
3. Stores `model->effect_part_count = key_count`. If `key_count == 0`, sets `model->effect_parts = nullptr` and returns.
4. Allocates `key_count * 12` bytes via `AsdMem_Alloc(0x100, 0x100, 0, size, 1)` (`0x002C4B84`) and stores the pointer in `model->effect_parts`.
5. **Pass 2 (populate)**: For `i = 0; i < model->atbc_chunk_count; ++i`:
   - Walks `FindEplEntry(atbc, i)` again; computes `payload = entry ? entry->payload : nullptr`.
   - Skips entries where `(entry->flags & 1u) != 0`, `entry->filter != filter`, or `s32(end) < s32(begin)`.
   - Loops `key = begin` through `end` inclusive: calls `EffParts_Create(payload)` (`0x002A51DC`), writes `slot->key = u32(key)` (32-bit store clearing upper 16 bits), `slot->part = part`, and `slot->flags = entry->flags` into `model->effect_parts[out]`, incrementing `key` and `out`.

### Discrepancy Found vs. `#if 0` Draft
- The `#if 0` draft in `src/engine/asd_model.cpp` wrote `slot->key` as a 16-bit `u16` store (`*reinterpret_cast<u16*>(slot + 4) = begin`). The actual binary at `0x0014ef04` executes `str r4, [r5, #4]`, a **32-bit zero-extended store**. Our candidate matches the binary, and negative control `u16_key_store_leaves_upper_bits` catches the 16-bit store against the `0xAA`-filled allocation.

## Validation Results
- **Candidate compiled size**: `728` bytes (`.rodata`: `13` bytes for `"ATBC\0"` and `"EPLSIGN\0"`; original `672` B including literal pool)
- **Candidate SHA-256**: `eef48479524499aa2b64547fc4f1d4c3cdec525527a9da60de3c8cf288e3a0bc`
- **Differential runner**: `python tools/h18_0014ece0_experiment.py --output build/agent-work/h18-0014ece0/self --overwrite` -> `passed: true` (`10/10` cases: 7 targeted + 3 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_0014ece0_experiment.py` -> `3 passed in 6.19s` (`10/10` differential cases with `--seed 29 --cases 3`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_slot_stride` (`sizeof(EffectPartSlot)` -> `0x08u`)
2. `u16_key_store_leaves_upper_bits` (32-bit `slot->key = u32(key)` -> 16-bit store)
3. `wrong_flag_mask` (`entry->flags & 1u` -> `entry->flags & 2u`)
4. `missing_plus_one_in_count` (`(end - begin) + key_count + 1` -> `(end - begin) + key_count`)
5. `wrong_alloc_flag_arg` (`AsdMem_Alloc(..., 1u)` -> `0u`)
6. `skip_filter_check` (`if (entry->filter != filter)` -> `if (false && ...)`)

## Limitations
- All four extern callees (`memcmp` at `0x002C1A48` Thumb, `CopyBytes_SrcDst` at `0x002BD610` ARM, `AsdMem_Alloc` at `0x002C4B84` ARM, and `EffParts_Create` at `0x002A51DC` ARM) are stubbed at their `code.bin` VAs with deterministic outputs and full argument tracing.
- Malformed ATBC/EPL headers (bad `"ATBC"`/`"EPLSIGN"` magic or `table_count <= i`) are not tested because the original code skips initialization of `r7` and dereferences it unconditionally in pass 1.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
