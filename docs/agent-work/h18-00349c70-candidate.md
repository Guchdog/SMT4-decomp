# `0x00349C70` (`func_00349c70`) Semantic Candidate Report

## Summary

Reconstructed `extern "C" void func_00349c70(void* out, void* ctx)` in
`experiments/semantic_equivalence/h18_00349c70_candidate.cpp` from the
`0x00349C70..0x00349F34` (`708` B) ARM routine in `extracted/exefs/code.bin`
(SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`).

## Compiled Footprint

- **Compiled `.text` (`func_00349c70`):** `668` bytes (`candidate_sha256`: `f475c5cc93cad3b6ec20b2f785a7736897f716fe13019dcb1f166eed88a4b552`)
- **Compiled `.rodata.str1.1`:** `25` bytes (`"Position\0Color\0aTexCoord\0"`)
- **Relocations:** `22` (`19` `R_ARM_CALL` to the 7 callees, `3` `R_ARM_ABS32` to `.rodata.str1.1`; zero `__aeabi_memclr8` dependency)
- **Original span (`0x00349C70..0x00349F34`):** `708` bytes (`668` B code + `40` B literal pool)

## Behavior & Contract Preserved

1. Initializes three 8-byte `AttrQuery` structs (`{0, 1, 0xFF, 0xFF}, 0`) and queries
   `engine_func_002c15d8(0x0047E54C + 8, ..., name)` for `"Position"`, `"Color"`, and `"aTexCoord"`.
2. Zeroes the 64-byte `AttrDescTable` and populates `count = 3`, `usages = {7, 0x0F, 0x0B, 0}`,
   and `ptrs[0..2] = {&tex_attr, &col_attr, &pos_attr}`.
3. Reads `count = engine_func_003decd0(ctx)`, stores `out->count = count`, allocates
   `pos_arr` (`+0x08`), `col_arr` (`+0x04`), and `tex_arr` (`+0x0C`) via `AsdMemory_func_00262ac0(count << 2)`,
   and zeroes all entries when `count > 0`.
4. For `i = 0 .. count - 1`, processes channels in exact `5` (`pos_arr`), `4` (`col_arr`), `6` (`tex_arr`) order:
   when `engine_func_0023b17c(ctx, i, ch) != 0`, allocates `0x7AC` bytes via `AsdMemory_func_002c23f8`,
   initializes non-null allocations with `EnemyGrRenderer_func_0023b03c(obj, n)`, stores `obj` into the
   corresponding array slot, and calls `engine_func_0035729c(obj, &attr_desc, ctx, i, ch)`.

## Offline Differential & Negative-Control Results

Runner: `tools/h18_00349c70_experiment.py` (Unicorn ARMv6K `UC_CPU_ARM_11MPCORE` with stubbed callees).

- **Differential cases (`7/7` passed):**
  - `count_0` (`count=0`, `7` calls)
  - `count_1_all_active` (`count=1`, channels 5/4/6 active, `19` calls)
  - `count_1_none_active` (`count=1`, no active channels, `10` calls)
  - `count_1_partial_pos` (`count=1`, channel 5 only, `13` calls)
  - `count_1_partial_col` (`count=1`, channel 4 only, `13` calls)
  - `count_1_partial_tex` (`count=1`, channel 6 only, `13` calls)
  - `count_3_mixed_and_null_alloc` (`count=3`, mixed active/inactive channels + null `AsdMemory_func_002c23f8` return, `33` calls)
- **Callee-saved & ABI checks:** `r4..r11`, `sp`, and `pc == RETURN` verified on every case; `out + 0x00` untouched.
- **Compiled mutant negative controls (`3/3` detected):**
  - `swapped_channel_order` (detected: `observable mismatch on pos_arr`)
  - `wrong_alloc_size` (`0x7A8` instead of `0x7AC`, detected: `observable mismatch on col_arr`)
  - `wrong_out_offset` (swapped `+0x04`/`+0x08`, detected: `observable mismatch on col_arr_ptr`)
- **Pytest (`tests/test_h18_00349c70_experiment.py`):** `4 passed in 4.85s`.
