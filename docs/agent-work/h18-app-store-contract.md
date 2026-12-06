# Contract: `0x00325478` (`Ui_DemonicaAppStore` / `effPolygonThunder` Update)

## 1. Identity, Location, and Byte Bounds

- **Repo symbol (mislabeled)**: `smt4::camp::Ui_DemonicaAppStore`
- **Source file**: [`src/camp/app_store.cpp`](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/src/camp/app_store.cpp#L33-L353)
- **Function table entry**: [`config/functions.csv`](file:///C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/config/functions.csv#L7433) — `0x00325478,5072,matching,ui,Ui_DemonicaAppStore,src/camp/app_store.cpp`
- **Address range**: `0x00325478` – `0x00326848` (`5,072` bytes = `1,268` 32-bit ARM words)
- **`code.bin` file offset**: `0x00225478` – `0x00226848` (base `0x00100000`). Verified **0 mismatches** across all `1,268` `.word` entries between `src/camp/app_store.cpp` and `extracted/exefs/code.bin`.
- **True identity**: ASD SDK effect update / vertex-generation callback for **`effPolygonThunder`** (`c:\SMT4\XRD686\AsdSDK\Source\Gfx\Effect\effPolygonThunder.cpp`), NOT a Demonica App Store UI function.
  - Note: `Ui_DemonicaAppStore_Decompiled(AppStoreWork*, u32)` in `src/camp/app_store.cpp` (lines 7–28) is an unrelated placeholder stub and does not correspond to the binary at `0x00325478`.

### Embedded Literal Pools (21 words inside `0x00325478..0x00326848`)

| Address Range | Words | Values / Purpose |
| --- | --- | --- |
| `0x00325a00` – `0x00325a24` | 10 | `0x00472520` (`{1,1,1,1}`), `0x004ea81c` (global scratch), `0x00472530` (`{0,1,0,1,0,0,0,0}`), `1.0f`, `2.0f`, `0x00472550` (`{0,0,0,1}`), `0x00006667` (fixed-point reciprocal for `smulbb`/`asr`), `0.0f`, `2*pi` (`6.2831855f`), `256/(2*pi)` (`40.743664f`) |
| `0x00325e3c` – `0x00325e40` | 2 | `pi` (`3.1415927f`), `4.0f` |
| `0x003265c0` – `0x003265e0` | 9 | `pi`, `pi`, `0.95f`, `1.0f`, `256/(2*pi)` (`40.743664f`), `0.5f`, `2.0f`, `20 deg` (`0.34906584f`), `0.0f` |

---

## 2. ABI, Signature, and Callers

- **Actual binary signature**: `void effPolygonThunder_update_00325478(EffPolygonThunderInstance* object)` (ARM AAPCS, hard-float VFP).
  - **Parameter `r0`**: `EffPolygonThunderInstance* object`.
  - **No 2nd parameter**: `0x0032547c` immediately executes `add r1, r0, #0x30`, overwriting `r1` without reading it.
  - **Return type `void`**: Neither the early exit (`0x003254ac -> 0x0032683c`) nor the normal exit (`0x0032683c..0x00326844`) sets `r0`. Both callers discard `r0` immediately after `blx r1`.
  - **Callee-saved registers**: `{r4, r5, r6, r7, r8, sb, sl, fp, lr}` and VFP `{d8..d15}`; stack frame `0xF4` bytes.
- **Callers (indirect via vtable)**:
  - `0x00325478` appears at `0x00472814`, which is slot `+0x0C` of entry `4` (`0x00472808`) in the 24-byte-per-entry effect type table `g_EffTypeTable_004727a8`:
    - `+0x00`: `0x00326b7c` (`engine_func_00326b7c`)
    - `+0x04`: `0x00327d90` (`effPolygonThunder_func_00327d90`, segment allocator)
    - `+0x08`: `0x00328108` (`func_00328108`)
    - `+0x0C`: `0x00325478` (this function)
    - `+0x10`: `0x00326848` (`func_00326848`)
    - `+0x14`: `0x00000088` (parameter struct size = `0x88` bytes)
  - Dispatched by:
    1. `func_002d1804` (`src/engine/leaf_batch35_a.cpp`) at `0x002d1824: blx r1`
    2. `func_003158e0` (`src/engine/leaf_batch32_a.cpp`) at `0x00315900: blx r1`
    Both load `idx = *(u32*)(object + 0x2C)`, index `0x004727a8 + idx * 0x18`, call slot `+0x0C` with `r0 = object`, and then call `ui_func_00269cb8()`.

---

## 3. Callees (10 unique `BL` targets, all `matching`)

| Address | Symbol | File | Role in `0x00325478` |
| --- | --- | --- | --- |
| `0x0019d9d4` | `func_0019d9d4` | `src/engine/leaf_batch24_a.cpp` | Writes 4-float vector to `[sp, #0x10..#0x1C]` |
| `0x002a2f1c` | `ui_func_002a2f1c` | `src/engine/leaf_batch41_a.cpp` | Vector/matrix op on `0x004ea81c + 0x100` |
| `0x0024603c` | `func_0024603c` (x2) | `src/engine/leaf_batch23_b.cpp` | Vector/quaternion helper on `0x004ea81c + 0x100` |
| `0x00217538` | `func_00217538` | `src/engine/leaf_batch29_b.cpp` | Called after `sqrt(x^2 + y^2 + z^2)` of `0x004ea81c + 0x100` |
| `0x0024ba44` | `engine_func_0024ba44` (x3) | `src/engine/leaf_batch23_b.cpp` | `f32 engine_func_0024ba44(u32 mode)` — uniform `[0, 1)` PRNG |
| `0x002b740c` | `ui_func_002b740c` (x3) | `src/engine/leaf_batch38_c.cpp` | `f32 ui_func_002b740c(f32 angle)` — trig lookup (`cos`/`sin`) |
| `0x002486ec` | `func_002486ec` | `src/engine/leaf_batch27_b.cpp` | `void func_002486ec(const f32* axis, f32 angle)` — axis-angle rotation |
| `0x0024b990` | `engine_func_0024b990` | `src/engine/leaf_batch20_b.cpp` | `u32 engine_func_0024b990(u32 mode)` — integer PRNG |
| `0x002c6c10` | `ui_func_002c6c10` | `src/engine/leaf_batch40_c.cpp` | `s32 ui_func_002c6c10(s32 value, s32 limit)` — modulo/wrap |
| `0x00269cb8` | `ui_func_00269cb8` | `src/engine/leaf_batch21_b.cpp` | `s32 ui_func_00269cb8()` — frame step added to `record->timer` |

---

## 4. Memory / Struct Effects and Behavior

### Instance (`object`, `r0`)
- `+0x10..+0x1F`: `f32 vec[4]` read as base position/direction (`r6 = r0 + 0x10`).
- `+0x28`: `s32 elapsed` — early-exit guard: if `elapsed > thunder->field_34 && thunder->field_34 != 0`, returns immediately (`0x003254a0..0x003254ac`).
- `+0x2C`: `u32 type_index` (equals `4` for `effPolygonThunder`).
- `+0x30`: `EffThunderRecord**` — dereferenced to `EffThunderRecord* records`, an array of `thunder->segments` records (`0x0C` bytes each, matching `effPolygonThunder_func_00327d90`):
  - `+0x00`: `EffGeometry* geometry` (vertex buffer at `geometry->render->vertices_38`, stride `0x14` bytes, point count in `*(u16*)((u8*)geometry + 2)`).
  - `+0x04`: `s32 timer` (initialized to `-1 - segment * 4`; incremented each iteration by `ui_func_00269cb8()`).
  - `+0x08`: `u32 state` (top byte `0xFF000000` compared against `0x40000000`; decremented by `0x40000000` when `> 0x40000000`, or re-randomized via `engine_func_0024b990`/`ui_func_002c6c10` when `<= 0x40000000`).
- `+0x34`: `EffPolygonThunder* thunder` (`0x88` bytes):
  - Reads `+0x34` (max duration), `+0x38` (`segments`), `+0x3C` (`points`), `+0x40`, `+0x44`, `+0x7C`, `+0x80`, `+0x84`.
  - Note: `include/engine/asd_effect2.h` currently defines `sizeof(EffPolygonThunder) == 0x7C`, omitting `+0x7C..+0x87`.

### Global Scratch (`0x004ea81c`)
- Uses `0x004ea81c + 0x100..0x12F` (three 4-float vectors) as temporary vector/rotation math workspace across calls to `ui_func_002a2f1c`, `func_0024603c`, `func_00217538`, and `func_002486ec`, consistent with `src/engine/asd_runtime.cpp`.

### Segment / Vertex Update Loop
1. Computes base direction/normal frame and step scale `s0 = (length * 4.0f?) / (f32)thunder->points` (`[sp, #0xCC]`).
2. Loops `segment = 0 .. thunder->segments - 1`:
   - If `record->timer == -1`, skips geometry update and jumps to `0x003265e4` (updates `record->state` if `record->timer > 0`).
   - If `(record->state & 0xFF000000) <= 0x40000000`, skips geometry update (`0x003256e8 -> 0x003265f4`).
   - Otherwise decrements `record->state` by `0x40000000`, builds jittered thunder polyline/ribbon vertices across `geometry` points (`0x00325a90..0x003267f4`) using PRNG (`engine_func_0024ba44`), trig (`ui_func_002b740c`), and axis-angle rotation (`func_002486ec`), and advances `record->timer += ui_func_00269cb8()`.

---

## 5. Readiness for C++ Implementation

- **Ready for C++ reconstruction**, **not** for H18/camp/app_store:
  1. **Reclassification required**: `0x00325478` is `effPolygonThunder` update code, not `Ui_DemonicaAppStore`. Replacing it with a function taking `(AppStoreWork*, u32)` and returning `s32` would violate the actual caller ABI (`(EffPolygonThunderInstance*) -> void`).
  2. **Header updates needed before C++**: Extend `EffPolygonThunder` in `include/engine/asd_effect2.h` from `0x7C` to `0x88` bytes (adding `+0x7C`, `+0x80`, `+0x84`) and define `EffPolygonThunderInstance` / `EffThunderRecord` (`0x0C` bytes).
  3. **All 10 callees are already `matching`** in `src/engine/`, so differential testing against `extracted/exefs/code.bin` is straightforward once the struct definitions and symbol classification are updated.
