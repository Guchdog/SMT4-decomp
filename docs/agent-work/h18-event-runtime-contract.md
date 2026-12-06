# `func_0011d9fc` Contract (`src/engine/event_runtime.cpp`)

## 1. Identity and Byte Bounds

- **Symbol:** `smt4::engine::func_0011d9fc(const EventResourceCounts* counts, void* owner)`
- **Source location:** [`src/engine/event_runtime.cpp`](../../src/engine/event_runtime.cpp#L159-L594) (`__attribute__((naked))` body); [`include/engine/event_runtime.h`](../../include/engine/event_runtime.h#L95) (declaration)
- **Ledger entry:** `config/functions.csv` line 485 — `0x0011d9fc,6920,matching,engine,func_0011d9fc,src/engine/event_runtime.cpp`
- **Binary range (`extracted/exefs/code.bin`, base `0x00100000`):**
  - Start: `0x0011D9FC` (file offset `0x0001D9FC`)
  - Last instruction: `0x0011F4FC` (`pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}`)
  - Literal pool word: `0x0011F500` (`0x00420D30`)
  - End (exclusive): `0x0011F504` (file offset `0x0001F504`)
  - Total size: **6,920 bytes** (1,730 32-bit words: 1,729 ARM instructions + 1 literal-pool word), verified 0-diff against `src/engine/event_runtime.cpp`.

## 2. ABI and Register Usage

- **Calling convention:** Standard ARM AAPCS (32-bit ARM mode).
  - `r0`: `const EventResourceCounts* counts` (saved to `r5`)
  - `r1`: `void* owner` (saved to `r4`)
  - Return (`r0`): `EventResourceTable*` (or `nullptr` on `0xF8`-byte allocation failure)
- **Prologue / Epilogue:**
  - `0x0011D9FC`: `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}`
  - `0x0011DA0C`: `vpush {d8-d15}`
  - `0x0011DA10`: `sub sp, sp, #0x2c4` (stack frame holds 15 local `AsdPtrVector` slots, temporaries, and move flags)
  - `0x0011F4F0..0x0011F4FC`: `add sp, sp, #0x2c4`, `mov r0, r4`, `vpop {d8-d15}`, `pop {r4-r11, pc}`

## 3. Arguments, Structs, and Memory Effects

### Inputs
- **`counts` (`const EventResourceCounts*`, `0x40` bytes):**
  - `+0x00` (`u8 active`): `ldrb r0, [r5]` (`0x0011DC1C`). Gates all 15 array allocations. When `0`, all 15 vectors remain in their empty inline state (`{owner, nullptr, nullptr, 0x40000000}`).
  - `+0x04..+0x3C` (`u32 count_04 .. count_3c`): 15 element counts.
- **`owner` (`void*`):** Task/allocator context with a vtable pointer at `+0x00`:
  - `vtable[2]` (`+0x08`): `void* alloc(void* owner, u32 size, u32 align)`
  - `vtable[3]` (`+0x0C`): `void release(void* owner, void* block)`
  - Assumed non-null (dereferenced unconditionally for the `0xF8`-byte table allocation at `0x0011EA50` and for non-zero array allocations).

### Output (`EventResourceTable`, `0xF8` bytes)
Allocated via `owner->vtable[2](owner, 0xF8, 4)` (`0x0011EA50..0x0011EA64`):
- `+0x00` (`const void* vtable`): `0x00420D30` (literal pool at `0x0011F500`). In `code.bin`, `0x00420D30` is a vtable with `vtable[0] = 0x003632C4` (`func_003632c4`), `vtable[4] = 0x003637AC` (`func_003637ac`), and zeroed slots at indices 1–3, 5–7 (RTTI/offset-to-top are `0`).
- `+0x04` (`void* owner`): `owner` (`0x0011EDC4`).
- `+0x08..+0xF7` (`AsdPtrVector arrays[15]`, 16 bytes each): `{ctx=owner, begin, end, capacity}`.

### Construction Order and `counts` -> `arrays` Mapping
When `counts->active != 0`, the 15 vectors are constructed in the following order (which differs from output slot order for `arrays[4]` and `arrays[5]`):

| Order | `counts` offset | `arrays` index | Table offset |
|---:|---|---|---|
| 1 | `+0x04` (`count_04`) | `arrays[0]` | `+0x08` |
| 2 | `+0x08` (`count_08`) | `arrays[1]` | `+0x18` |
| 3 | `+0x0C` (`count_0c`) | `arrays[2]` | `+0x28` |
| 4 | `+0x10` (`count_10`) | `arrays[3]` | `+0x38` |
| 5 | `+0x18` (`count_18`) | `arrays[6]` | `+0x68` |
| 6 | `+0x1C` (`count_1c`) | `arrays[7]` | `+0x78` |
| 7 | `+0x20` (`count_20`) | `arrays[8]` | `+0x88` |
| 8 | `+0x24` (`count_24`) | `arrays[9]` | `+0x98` |
| 9 | `+0x28` (`count_28`) | `arrays[10]` | `+0xA8` |
| 10 | `+0x14` (`count_14`) | `arrays[4]` | `+0x48` |
| 11 | `+0x2C` (`count_2c`) | `arrays[5]` | `+0x58` |
| 12 | `+0x30` (`count_30`) | `arrays[11]` | `+0xB8` |
| 13 | `+0x34` (`count_34`) | `arrays[12]` | `+0xC8` |
| 14 | `+0x38` (`count_38`) | `arrays[13]` | `+0xD8` |
| 15 | `+0x3C` (`count_3c`) | `arrays[14]` | `+0xE8` |

For each member:
- If `count == 0`: `begin = nullptr`, `end = nullptr`, `capacity = 0` (note: `0x40000000` inline bit is cleared).
- If `count != 0`: calls `owner->vtable[2](owner, count * 4, 0x20)`, sets `begin = end = block` (even if `block == nullptr`), and `capacity = count & 0x3FFFFFFF`.

### Failure Handling
- Individual array allocation returning `nullptr` does **not** abort construction.
- If the final `0xF8`-byte table allocation (`0x0011EA50..0x0011EA64`) returns `nullptr`, execution branches to `0x0011EF88` (`beq #0x11ef88`), releases all non-null `arrays[i].begin` via `owner->vtable[3](owner, begin)` in exact reverse construction order (`14, 13, 12, 11, 5, 4, 10, 9, 8, 7, 6, 3, 2, 1, 0`), and returns `nullptr`.

## 4. Callers and Callees

- **Callers in `code.bin`:**
  - Single direct `bl` caller: `engine_func_001112bc` (`0x001112bc`, 884 B, `src/engine/leaf_batch43_a.cpp`) at `0x001113C4` (`bl #0x11d9fc`), storing the returned `EventResourceTable*` into `[r5, #4]`.
  - No other `BL`/`BLX` or literal-pool references to `0x0011D9FC` exist in `code.bin`.
- **Callees inside `func_0011d9fc`:**
  - Zero direct `BL` calls.
  - 19 `blx r3` sites (`owner->vtable[2]`: 15 array allocations + 1 `0xF8`-byte table allocation + 3 unreachable/dead-guarded paths).
  - 41 `blx r2` sites (`owner->vtable[3]`: 15 swap-release sites during construction + 11 unreachable pre-move teardown sites + 15 reverse-order failure teardown sites).

## 5. Readiness for C++ Implementation

**Ready.** A complete, semantically equivalent C++ reconstruction already exists under `#if 0` in [`src/engine/event_runtime.cpp`](../../src/engine/event_runtime.cpp#L95-L156), matching every verified behavior:
- Empty inline initialization (`capacity = 0x40000000`)
- `counts->active` gating
- Exact 15-member construction order and `counts` -> `arrays` mapping
- `count * 4` allocation with `0x20` alignment and `count & ~0xC0000000` capacity masking
- `0xF8`-byte table allocation with alignment `4`, `vtable = 0x00420D30`, and `owner` installation
- Reverse-order `ReleaseArrays` cleanup on `0xF8` allocation failure

Enabling the `#if 0` C++ implementation and removing the `__attribute__((naked))` block requires updating `config/functions.csv` for `func_0011d9fc` (`matching` -> `non_matching`) and running the project's build/differential validation with a mock `owner` allocator vtable.
