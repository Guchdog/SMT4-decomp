# `AsdModel_func_002a9acc` (`0x002a9acc`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002a9acc..0x002aa224` (`1880` bytes, including mid-function literal pool at `0x002a9fa4..0x002a9ff4` and tail literal at `0x002aa220`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_model.cpp` (`AsdModel_func_002a9acc`)
- **Existing candidate check**: No prior `h18_*` file matched `0x002a9acc..0x002aa224`.
- **Globals & constants**:
  - `0x00464af0`: `model_mgr` (`+0x03` shader-override byte, `+0x40` counter, `+0x7C` fallback shader resource)
  - `0x0044e858`: RTTI type A (for raw creation cast)
  - `0x00472288`: RTTI type B (for `out_work->models[i]` cast)
  - `0x00464b8c`: `group_table` (indexed by `out_work->group_index` at `+0x90`)
  - `0x00464bd8`: array of 3 `const char*` material name prefixes

## ABI & Signature
```cpp
extern "C" void h18_002a9acc_candidate(
    ResHolder* holder, ModelWork* out_work, u32 flags, void* src);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce `PtrVec` (`0x10`), `CreateDescSrc` (`0x20`), `CreateDescRaw` (`flag_24` `+0x24`), `ModelWork` (`mat_indices` `+0x1C`, `models` `+0x24`, `model_count` `+0x28`, `first_model` `+0x2C`, `group_index` `+0x90`), and `GroupEntry` (`root_node` `+0x0C`, `group_id` `+0x10`, `vec` `+0x14`).

## Semantics
1. Dispatches optional flag-gated pre-passes (`0x08/0x40 -> 0x002a691c`, `0x20/0x100 -> 0x002a671c`, `0x10/0x80 -> 0x002a65a8`) with `0x02020000` (primary) or `0x02030000` (alternate).
2. Calls `Res_BindShader(holder, GetCtxB(), holder->raw)` (`0x002c2cf0`); if bit 31 and bit 1 are both set (`(ret & 0x80000000) && (ret & 2)`), retries with `model_mgr->fallback` (`+0x7C`).
3. Initializes a temporary `PtrVec` on the stack (`cap_flags = 0x40000000`), records `out_work->model_count = *(holder->raw + 0x1C)`, and allocates `out_work->models` (`model_count * 4` bytes via `0x002c54f0`).
4. Iterates `dict + 0x1C` (stride `0x10`) for `model_count` entries:
   - If `src != nullptr`, calls `0x002b3cb0` with `CreateDescSrc` and `*(src->sub_2c + 0x220)`.
   - Else calls `0x002c3188` with `CreateDescRaw` (`field_18 = 0, field_1c = 4, flag_24 = 1`) and dynamic-casts to `0x0044e858`.
   - Calls `0x0014e9f4(model)`; if non-zero, sets `any_flag = 1` and ORs `2` into `out_work->flags`.
   - Appends `model` to `temp_vec` (growing via `0x002af528`), and stores dynamic-cast to `0x00472288` into `out_work->models[i]`.
5. If `any_flag != 0`, increments `*(model_mgr + 0x40)`. Stores `out_work->first_model = out_work->models[0]`.
6. If the loop ran at least once, resolves `first_model->sub_08` (clearing it to null if `(0x40000092 & ~*(u32*)sub) != 0`), walks `+0xE0`, calls `0x001524d0(&out_work->mat_indices, -1)`, and matches material names against the 3 prefixes at `0x00464bd8` via `0x002c3290` / `0x002b45f8` / `0x002c31e8`, storing each found index (or `-1`) as `s16` at `+0x1C + k * 2`.
7. If `model_mgr[3] != 0`, resolves the shader pointer from `fallback +0x40 -> +0x28 -> +0x2C -> +0x00` and writes it to `item+0x20` while clearing `*(item->sub_08 + 0x2A4) = 0` for each element in `[first_model+0x164, first_model+0x168)`.
8. Calls `0x00150158(a, b)` for every ordered pair in `temp_vec`.
9. Registers each unowned node in `group_table[out_work->group_index]` (checking `root_node` and `0x002af604`), pushing to `group->vec` and assigning `*(node + 0x0C) = group->group_id`.
10. Destroys `temp_vec` via allocator vtable slot 3.

## Validation Results
- **Candidate compiled size**: `2020` bytes (`0` B `.rodata`, vs `1880` B orig)
- **Candidate SHA-256**: `964a3c36f6135512f969607afcfb748c840ae0233bb5e67e65c4e346225e4b93`
- **Differential runner**: `python tools/h18_002a9acc_experiment.py --output build/agent-work/h18-002a9acc/self --overwrite` -> `passed: true` (`9/9` cases: 5 targeted + 4 random; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002a9acc_experiment.py` -> `3 passed in 7.23s` (8 differential cases with `seed=29, cases=3`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_flag_alt_constant` (`0x02030000` -> `0x02040000`)
2. `drop_bind_fallback_bit2` (drops `(bind_ret & 0x02) != 0`)
3. `wrong_out_work_flag_or` (`|= 2u` -> `|= 4u`)
4. `skip_mgr_counter_inc`
5. `skip_item_2a4_clear`
6. `wrong_group_id_write` (`group->group_id` -> `0u`, caught via `node_0cs`)

## Limitations
- 17 extern callees plus RTTI vtable slot-2 getter and allocator vtable slot-3 free are stubbed in Unicorn at their `code.bin` VAs with deterministic outputs and full argument/string tracing.
- In `zero_models_no_loop`, `mgr_byte3` is kept `0` because the original reads `out_work->models[0]` unconditionally even when `model_count == 0`.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
