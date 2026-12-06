# H18 Contract: `src/engine/engine_blocks.cpp` Remaining Naked Functions

Verified against `extracted/exefs/code.bin` (`.text` load base `0x00100000`, size `0x002FE624`), `src/engine/engine_blocks.cpp`, `include/engine/engine_blocks.h`, and `config/functions.csv`.

All three `__attribute__((naked))` blocks in `src/engine/engine_blocks.cpp` match `extracted/exefs/code.bin` word-for-word (100% byte identity confirmed). Each function already has a `#if 0` C++ draft immediately preceding its naked body in `src/engine/engine_blocks.cpp`.

---

## 1. `engine_func_00236958` (Render-List & Pointer-List Builder)

### Bounds & Location
- **VA span:** `[0x00236958, 0x00237738)` — **3,552 bytes** (`0xDE0`, 888 words)
- **`code.bin` file offset:** `[0x00136958, 0x00137738)`
- **`src/engine/engine_blocks.cpp`:**
  - Naked body: lines 309–532
  - `#if 0` draft: lines 216–306 (using helpers at lines 40–199)
  - Declaration: `include/engine/engine_blocks.h:313`
- **Embedded data / tables:**
  - `0x00236EA0..0x00236ECC`: 12-entry `id` jump table (`cmp r6, #0xc; ldrlo pc, [pc, r6, lsl #2]`)
  - `0x00237674..0x00237734`: literal pool (vtable `.rodata` pointers `0x00421170..0x00421CB0`, init-guard callback pointers `0x0036ACC0..0x00380C6C`, `0x00100000`, `.bss` init flags `0x00471F48..0x00471F74`, and `.bss` render-node singletons `0x00471F78..0x00471FC8`, `0x004E9DB8`).

### ABI, Arguments & Return Value
- **C++ signature:** `s32 engine_func_00236958(RenderListContext* ctx, s32 resize_last);` (inside `namespace smt4::engine`, or `extern "C"` if called by naked/asm callers; note `leaf_batch45_b.cpp:10359` and `leaf_batch46_a.cpp:2524` declare `extern "C"`).
- **Calling convention:** Standard ARM AAPCS (no float args; safe under `-mfloat-abi=hard`).
  - `r0`: `RenderListContext* ctx` (moved to `r4`)
  - `r1`: `s32 resize_last` (saved on stack at `[sp+0x70]` via `push {r0, r1, r4-r11, lr}; sub sp, sp, #0x6c`; read once at `0x00237408`)
- **Return:** `s32` in `r0`: `0` on success, or `0x80000000` (`static_cast<s32>(0x80000000u)`) if any `allocator->vtable[2]` allocation returns `nullptr`.
- **Stack frame:** `push {r0, r1, r4-r11, lr}; sub sp, sp, #0x6c` (epilogue `add sp, sp, #0x74; pop {r4-r11, pc}`).

### Memory & Struct Effects
1. **Phase 1 — Command vector (`ctx+0x0C`, `0x00236968..0x00236F50`):**
   - Reads `source = ctx->source` (`+0x08`) and `command_count = source->count_18` (`+0x18`).
   - Allocates `command_count << 2` bytes (align `4`) via `ctx->allocator->vtable[2](allocator, bytes, 4)`. Returns `0x80000000` on null.
   - Swaps a fresh `AsdPtrVector{allocator, block, block, (old_cap_tags & 0xC0000000) | count}` (clearing `0xC0000000` bits) into `ctx->commands` (`+0x0C`), releasing any old `begin != nullptr` via `old.ctx->vtable[3](old.ctx, old.begin)`.
   - If `command_count > 0`, loops `i = 0 .. command_count - 1`:
     - Reads `id = IdArray(source)[i]` where `IdArray(source) = (source->rel_1c != 0) ? ((u8*)source + 0x1C + source->rel_1c) : nullptr` (`0x00236AA0..0x00236AB0`).
     - Runs 12 lazy-init checks (`0x00236AB4..0x00236E90`): if `(*flag & 1) == 0 && AsdFlag_TestAndSet(flag) != 0`, initializes the `.bss` render-node singleton (`vtable`, `visible`, `enabled`, plus `extra=0x0042134C, flag_0c=1, flag_0d=1` for `0x004E9DB8`).
     - Selects singleton via 12-case jump table (`0..11`, default `nullptr`) and appends it to `ctx->commands.end` (`+0x14`), advancing `end` by 4.
2. **Phase 2 — Four pointer lists (`+0x20`, `+0x30`, `+0x40`, `+0x50`, `0x00236F54..0x00237670`):**
   - Reads `list_count = source->count_10` (`+0x10`).
   - Unconditionally rebuilds `list_a` (`+0x20`), `list_b` (`+0x30`), `list_c` (`+0x40`), and conditionally rebuilds `list_d` (`+0x50`) when `resize_last != 0` (`0x00237408`).
   - Each list allocates `list_count << 2` bytes (align `4`), swaps into the vector (releasing old storage), and resizes `end = begin + list_count` (with an inline-growth fallback when `(cap & 0xC0000000) == 0x40000000`, which is unreachable here because the swap clears tag bits).

### Callees (1 external `BLX` target)
| Address | Symbol | Status (`functions.csv`) | Notes |
|---|---|---|---|
| `0x002C00D4` | `engine_func_002c00d4` (`AsdFlag_TestAndSet`) | `matching` (20 B, Thumb) | Called via `blx 0x2c00d4` (`r0 = &flag`, `r1 = guard_fn`, `r2 = 0x00100000`). |

Plus indirect vtable calls: `allocator->vtable[2](allocator, size, align)` (alloc) and `allocator->vtable[3](allocator, ptr)` (free).

### Callers (5 `BL` sites, 0 literal refs)
- `0x002378A0` in `func_0023780c` (`0x0023780C`)
- `0x0036570C` in `engine_func_003655ec` (`0x003655EC`)
- `0x0036E498` in `func_0036e404` (`0x0036E404`)
- `0x00371514` in `func_0037143c` (`0x0037143C`)
- `0x00372748` in `func_003726b4` (`0x003726B4`)

### Readiness for C++ Implementation
**High — almost ready**, with 3 minor items to fix/verify before promotion:
1. **`GrowInlineEight` bug in draft (`src/engine/engine_blocks.cpp:77`):** The `#if 0` helper calls `Allocate(vec->ctx, 0x20, 8)`, whereas the binary (`0x0023716C`, `0x0023732C`, `0x002374FC`, `0x002375DC`) passes `(vec->ctx, requested << 2, 0x20)` (size `r8 = list_count << 2`, alignment `0x20`). Even though the `0x40000000` tag path is unreachable after `ReplaceVector`, `GrowInlineEight` should be fixed to match.
2. **Loop order (`0x00236AA0` vs line 240):** Binary reads `IdArray(source)[i]` before `EnsureRenderNodes()`; draft does `EnsureRenderNodes()` first. Identical for valid `source`, trivial to align.
3. **Global `.bss` singleton `0x004E9DB8`:** `0x004E9DB8` (`g_RenderNode_4e9db8`) is also referenced at `0x0010FF94` in `code.bin`. When promoting to C++, ensure `g_RenderNode_4e9db8` is either pinned to `0x004E9DB8` or shared consistently with `0x0010FF94` (whereas `0x00471F48..0x00471FC8` have no other `.text` references). Also check `extern "C"` linkage vs `smt4::engine::` namespace against `leaf_batch45_b.cpp` and `leaf_batch46_a.cpp`.

---

## 2. `engine_func_002aad14` (Tagged Draw-Command Dispatcher)

### Bounds & Location
- **VA span:** `[0x002AAD14, 0x002ABAB0)` — **3,484 bytes** (`0xD9C`, 871 words)
- **`code.bin` file offset:** `[0x001AAD14, 0x001ABAB0)`
- **`src/engine/engine_blocks.cpp`:**
  - Naked body: lines 1202–1424
  - `#if 0` draft: lines 739–1199 (using helpers/decls at lines 536–736)
  - Declaration: `include/engine/engine_blocks.h:324`
- **Embedded data / tables:**
  - `0x002ABAA4`: `0x40000042` (base tag for `sub r3, r0, r3` tree)
  - `0x002ABAA8`: `0x40000112` (mask `bics r3, ip, r3` for `0x40000112` path)
  - `0x002ABAAC`: `0x0044E858` (`g_EngineDrawSentinel_44e858` RTTI/type sentinel)

### ABI, Arguments & Return Value
- **Current header signature (ABI MISMATCH under `-mfloat-abi=hard`):**
  ```cpp
  s32 engine_func_002aad14(EngineDrawDesc* desc, DrawStream* out,
                           DrawStream* out2, void* ctx,
                           EngineDrawPacked* packed, u32 call_word, f32 scale,
                           void* tail_arg, s32 commit);
  ```
- **Actual binary ABI (`softfp` stack layout):**
  - `r0`: `EngineDrawDesc* desc` (`r4`)
  - `r1`: `DrawStream* out` (`r5`)
  - `r2`: `DrawStream* out2` (`r9`)
  - `r3`: `void* ctx` (`lr`)
  - `[sp_entry + 0x00]` (`[sp+0x68]`): `EngineDrawPacked* packed` (`r6`)
  - `[sp_entry + 0x04]` (`[sp+0x6C]`): `u32 call_word`
  - `[sp_entry + 0x08]` (`[sp+0x70]`): `u32 scale_bits` (`f32` bit-pattern loaded via `vldr s16, [sp, #0x70]`, **NOT** in `s0`!)
  - `[sp_entry + 0x0C]` (`[sp+0x74]`): `void* tail_arg`
  - `[sp_entry + 0x10]` (`[sp+0x78]`): `s32 commit` (`r8`)
- **CRITICAL `-mfloat-abi=hard` FIX REQUIRED:** Declaring `f32 scale` in C++ under `-mfloat-abi=hard` causes the compiler to expect `scale` in `s0` and shifts `tail_arg` to `[sp_entry+0x08]` and `commit` to `[sp_entry+0x0C]`, corrupting `tail_arg` and `commit` for all binary callers (`func_00132904`, `engine_func_002c3188`). `scale` MUST be `u32 scale_bits` (matching how `engine_func_002c3188` passes `r2` on the stack).
- **Return:** `s32` in `r0`: pointer/result `r7` (`0` if `packed == nullptr` or streaming-only path).
- **Stack frame:** `push {r4-r11, lr}; vpush {d8}; sub sp, sp, #0x3c` (0x68 bytes to `sp_entry`).

### Memory & Struct Effects
Dispatches on `packed->tag` (`[r6]`) across 13 explicit tag values + default:
- `0x40000000`, `0x40000002`, `0x40000006`, `0x4000000A`, `0x40000012`, `0x40000042`, `0x40000092`, `0x400000A2`, `0x40000112`, `0x40000122`, `0x40000222`, `0x40000422`, `0x00800000`, plus default (`common_tail`).
- When `commit == 0`: builds a stack `DrawPacket16`/`DrawPacket28`/`DrawPacket32` from `desc` (`+0x04, +0x08, +0x0C, +0x10, +0x14, +0x18, +0x1C, +0x24`) and calls the corresponding non-streaming builder with `(ctx, packed, &packet, call_word)` (or `func_002b3cb0` / `func_0012d444` / `engine_func_0012b7c4`).
- When `commit != 0`: reserves aligned space in `out` (`DrawStream`: `cursor` `+0x00`, `align` `+0x04`, `max_align` `+0x08`) and optionally `out2` (`0x40000112`), then calls the streaming builder.
- **Tail paths:**
  - `commit != 0` (`0x002AB4B8`): if `tail_arg != nullptr`, calls `func_00132904(desc, out, out2, 0, packed, 0, 0, 1)`.
  - `commit == 0` (`0x002ABA28`): if `result != nullptr`, calls `result->vtable[2](result)` and walks `*node` until `nullptr` or `0x0044E858` (`g_EngineDrawSentinel_44e858`); if `0x0044E858` and `tail_arg != nullptr`, calls `func_00132904(desc, nullptr, nullptr, 0, packed, call_word, scale_bits, 0)`.

### Callees (28 external `BL` targets)
- **Non-streaming builders (`commit == 0`):** `engine_func_0012f0ec` (`0x0012F0EC`), `engine_func_0012becc` (`0x0012BECC`), `ui_func_0012c97c` (`0x0012C97C`, `non_matching`), `engine_func_0012e6a4` (`0x0012E6A4`), `func_0012b570` (`0x0012B570`), `engine_func_0012b7c4` (`0x0012B7C4`, **softfp stack float** `[sp]`), `engine_func_0012acdc` (`0x0012ACDC`), `engine_func_0012b1ac` (`0x0012B1AC`), `engine_func_0012c348` (`0x0012C348`), `engine_func_0012daac` (`0x0012DAAC`), `engine_func_0012ecdc` (`0x0012ECDC`), `engine_func_002b3cb0` (`0x002B3CB0`), `func_0012d444` (`0x0012D444`).
- **Streaming builders (`commit != 0`):** `func_002b4454` (`0x002B4454`, **2 softfp stack floats** `[sp], [sp+4]`), `func_0012e3a0` (`0x0012E3A0`, `non_matching`, **5 softfp stack floats** `[sp]..[sp+16]`), `func_0012c69c` (`0x0012C69C`), `func_0012ea84` (`0x0012EA84`), `func_0012d99c` (`0x0012D99C`), `func_0012b478` (`0x0012B478`), `func_0012c090` (`0x0012C090`), `func_0012abe4` (`0x0012ABE4`), `func_0012b0b4` (`0x0012B0B4`), `func_0012b638` (`0x0012B638`), `func_0012b728` (`0x0012B728`), `func_0012d314` (`0x0012D314`), `func_002b43b0` (`0x002B43B0`).
- **Commit tail:** `func_00132904` (`0x00132904`, `matching`, takes `scale_bits` at `[sp+0x08]` in softfp).

### Callers (3 `BL` sites, 0 literal refs)
- `0x001329A0`, `0x001329E4` in `func_00132904` (`src/engine/leaf_batch28_a.cpp`, naked)
- `0x002C31B0` in `engine_func_002c3188` (`src/engine/leaf_batch19_c.cpp`, naked)

### Readiness for C++ Implementation
**Needs ABI fixes before C++ conversion:**
1. Change `f32 scale` in `engine_func_002aad14` (`engine_blocks.h` & `engine_blocks.cpp`) to `u32 scale_bits`.
2. Change `f32` stack-float parameters to `u32` in the callee `extern "C"` declarations in `engine_blocks.cpp` (lines 667, 687, 689):
   - `engine_func_0012b7c4(..., u32 scale_bits)` (`0x002AB5F0`: `vstr s16, [sp]`)
   - `func_002b4454(..., u32 f0_bits, u32 f1_bits)` (`0x002AB020`: `vstmia sp, {s0, s1}`)
   - `func_0012e3a0(..., u32 f0_bits, ..., u32 f4_bits)` (`0x002AB100`/`0x002AB3CC`: `vstmia sp, {s0..s4}`)
3. Pin/link `g_EngineDrawSentinel_44e858` to `0x0044E858` (also referenced at `0x00104D28` and `0x002200D0` in `code.bin`).

---

## 3. `battle_func_002553ec` (Battle Effect / Action Emitter)

### Bounds & Location
- **VA span:** `[0x002553EC, 0x00256020)` — **3,124 bytes** (`0xC34`, 781 words)
- **`code.bin` file offset:** `[0x001553EC, 0x00156020)`
- **`src/engine/engine_blocks.cpp`:**
  - Naked body: lines 1903–2105
  - `#if 0` draft: lines 1489–1900 (using helpers at lines 1426–1486)
  - Declaration: `include/engine/engine_blocks.h:338`
- **Embedded data / tables:**
  - `0x002557B8..0x002557F0`: 15-entry `arg12` jump table (`cmp r1, #0xf; ldrlo pc, [pc, r1, lsl #2]`), cases `0, 1` -> `0x002557F4`, cases `2..14` -> `0x00255888`, default -> `0x002559FC`.
  - `0x00255D8C..0x00255DA8`: literal pool (`0x00439960` `g_BattleEffectRows_439960`, `0x00434290` `g_BattleActionManager_434290`, `0x00006667`, `0x0043427C` `g_ScriptVmContext_43427c`, `0x00435D18` `g_BattleGlobal_435d18`, `0x0019D6B4` `battle_func_0019d650` comparator, `0x3F800000` `1.0f`, `0x010001A0`).

### ABI, Arguments & Return Value
- **Current header signature (TYPE + ABI MISMATCH under `-mfloat-abi=hard`):**
  ```cpp
  s32 battle_func_002553ec(s32 base, void* actor, BattleActorRecord* attack,
                           u32 a3, s32 arg4, s32 arg5, s32 arg6, f32 arg7,
                           f32 arg8, s32 arg9, ..., f32 arg23, s32 arg24);
  ```
- **Actual binary ABI (25 words: `r0..r3` + 21 stack words `[sp_entry+0x00..0x50]`):**
  - `r0`: `s32 base` (`fp`)
  - `r1`: `void* actor` (`r7`)
  - `r2`: `BattleActorRecord* attack` (`r6`)
  - `r3`: `u32 a3` (saved at `[sp+0x100]`, read at `0x00255A80` & `0x00255B00`)
  - `arg4` (`[sp+0x128]` / `entry+0x00`): `s32` (`sl`, passed to `battle_func_00226a60` & `battle_func_0029c0fc`)
  - `arg5` (`[sp+0x12C]` / `entry+0x04`): `s32`
  - `arg6` (`[sp+0x130]` / `entry+0x08`): **unused**
  - `arg7` (`[sp+0x134]` / `entry+0x0C`): **`s32` (NOT `f32`!)** — loaded via `vldmia r0, {s17, s18}` (`0x0025541C`) and converted via **`vcvt.f32.s32 s0, s0`** (`0x002555C4`)!
  - `arg8` (`[sp+0x138]` / `entry+0x10`): **`s32` (NOT `f32`!)** — converted via **`vcvt.f32.s32 s1, s1`** (`0x002555C8`)!
  - `arg9` (`[sp+0x13C]` / `entry+0x14`): `s32` (nonzero emits 3 `BattleAction`s `0x13, 0x08, 0x1D` and checks `battle_func_003bd310`)
  - `arg10` (`[sp+0x140]` / `entry+0x18`): **unused**
  - `arg11..arg22` (`entry+0x1C..0x48`): `s32`
  - `arg23` (`[sp+0x174]` / `entry+0x4C`): **`u32` (32-bit word on stack, NOT `s2`)** — loaded via `vldr s16, [sp, #0x174]` and forwarded via `vstr s16, [sp, #0xc]` to `battle_func_00226a60`.
  - `arg24` (`[sp+0x178]` / `entry+0x50`): `s32`
- **CRITICAL `-mfloat-abi=hard` FIX REQUIRED:** Declaring `f32 arg7, f32 arg8, ..., f32 arg23` under `-mfloat-abi=hard` shifts all stack arguments after `arg6` by 12 bytes and omits `s32 -> f32` conversion for `arg7, arg8`. `arg7` and `arg8` MUST be `s32`, and `arg23` MUST be `u32` (matching `leaf_batch45_b.cpp:244-249`).
- **Return:** Always returns `1` (`mov r0, #1` at `0x00255FFC`).
- **Stack frame:** `push {r0-r3, r4-r11, lr}; vpush {d8, d9}; sub sp, sp, #0xe4` (`0x128` bytes to `sp_entry`).

### Memory & Struct Effects
1. If `attack->id_62 >= 0x6D`, skips to `final_entry` (`0x00255BE4`, `success = 1`).
2. Otherwise, if `arg14 == 0`, calls `script_vm_func_00255318(attack->id_62, 0, 1, 0)`.
3. If `arg11 == 1`, calls `battle_func_003de10c(base + arg15, actor, attack, arg12, 1, 1)` and jumps to `post_notify`.
4. Else:
   - If `arg9 != 0`, emits `BattleAction` kinds `0x13`, `0x08`, `0x1D` via `btlActionReflect_func_00226b2c` and gates `allow_emit` on `battle_func_003bd310(arg9)`.
   - If `attack->flags_50 & 0x10`: counts eligible units in `unit_table[0..0x6C]`, computes `clamped = clamp_s8((s32)((raw + max(3, (s8)(raw * 0x6667 >> 18))) * (f32)arg7 / (f32)arg8))`, if `eligible - clamped > 0` sets `slot->action_latched = 1`, sets `g_BattleGlobal_435d18[0x3028] |= 0x8000` (when `arg12 == 0`), shuffles candidate pointers via `camp_func_002b7f08(candidates, count, 4, battle_func_0019d650)`, sets `unit->flags_f8 |= 4` on selected entries, then iterates `unit_table[4..0x35]` emitting `0x13`/`0x1B`/`0x25`/`0x17` actions via `btlActionReflect_func_00226b2c` and `battle_func_00226948`/`battle_func_0022686c`.
   - Calls `script_vm_func_00255318(attack->id_62, 1, 1, 0)`; if `success == 0`, emits primary/AOE `0x12` actions (`arg16 >= 0 && allow_emit != 0`), `0x010001A0` via `battle_func_00250800`, and `0x2A` via `btlActionReflect_func_00226b2c`.
5. `final_entry` (`0x00255BE4..0x0025601C`): emits `battle_func_00226a60` / `0x32` / `0x22` / `0x0D` / `0x0B` actions depending on `arg18`, `arg14`, `arg5`, `arg24`, `arg13`, and optionally calls `camp_func_0029c0fc(6|7, arg4)` when `arg21 != 0 && arg4 >= 0`.

### Callees (17 external `BL`/`BLX` targets)
| Address | Symbol | Status (`functions.csv`) | Notes |
|---|---|---|---|
| `0x0022686C` | `battle_func_0022686c` | `matching` | |
| `0x00226948` | `battle_func_00226948` | `matching` | |
| `0x00226A60` | `battle_func_00226a60` | `matching` | Takes `arg23` at `[sp+0x0C]` |
| `0x00226B2C` | `btlActionReflect_func_00226b2c` | `matching` | 19 call sites |
| `0x00250800` | `battle_func_00250800` | `non_matching` | |
| `0x00255318` | `script_vm_func_00255318` | `matching` | |
| `0x00255398` | `script_vm_func_00255398` | `matching` | |
| `0x0027DCA0` | `ui_func_0027dca0` | `matching` | 2 args: `(ui_base, unit->id_62)` |
| `0x0027DD20` | `ui_func_0027dd20` | `matching` | 2 args: `(ui_base, unit)` |
| `0x0027EB98` | `script_vm_func_0027eb98` | `matching` | |
| `0x00282B94` | `ui_func_00282b94` | `matching` | 2 args: `(ui_base, attack->id_62)` |
| `0x002934D4` | `battle_func_002934d4` | `matching` | |
| `0x00293C98` | `ui_func_00293c98` | `matching` | |
| `0x0029C0FC` | `camp_func_0029c0fc` | `matching` | |
| `0x002B7F0A` | `camp_func_002b7f08` | `matching` (Thumb) | `blx`, comparator `0x0019D6B4` |
| `0x003BD310` | `battle_func_003bd310` | `matching` | |
| `0x003DE10C` | `battle_func_003de10c` | `matching` | |

### Callers (15 `BL` sites, 0 literal refs)
- `0x001FCCE0` in `FlowScript_BranchCondition` (`0x001FC644`)
- `0x002177B8` in `battle_func_002176ec` (`0x002176EC`, `src/engine/leaf_batch45_b.cpp`)
- `0x00224E30` in `ui_func_00224d74` (`0x00224D74`)
- `0x002E41F8` in `battle_func_002e4104` (`0x002E4104`, `src/engine/leaf_batch32_c.cpp`)
- `0x002F7A54` in `ui_func_002f7948` (`0x002F7948`)
- `0x002F7B60` in `ui_func_002f7a90` (`0x002F7A90`)
- `0x003000F4` in `ui_func_00300014` (`0x00300014`)
- `0x003006C4` in `ui_func_00300538` (`0x00300538`)
- `0x0030087C` in `engine_func_00300710` (`0x00300710`, `src/engine/leaf_batch45_a.cpp`)
- `0x003CE07C`, `0x003CE394` in `Btl_ActionCalc` (`0x003CCCD8`)
- `0x003D0220` in `battle_func_003d0040` (`0x003D0040`)
- `0x003D07C0` in `battle_func_003d0624` (`0x003D0624`)
- `0x003D54A4`, `0x003D5538` in `Btl_CameraCalc` (`0x003D3DD4`)

### Readiness for C++ Implementation
**Needs ABI & call-site fixes in the `#if 0` draft before C++ conversion:**
1. **Parameter types (`engine_blocks.h:338` & `engine_blocks.cpp:1490`):** Change `f32 arg7, f32 arg8` to `s32 arg7, s32 arg8`, and `f32 arg23` to `u32 arg23_bits`. Update line 1581 to `static_cast<f32>(raw + threshold) * static_cast<f32>(arg7) / static_cast<f32>(arg8)`.
2. **Missing `ui_base` first argument in 3 calls in `#if 0` draft:**
   - Line 1505 (`0x0025545C`): `ui_func_00282b94(attack->id_62)` -> `ui_func_00282b94(ui, attack->id_62)`.
   - Line 1713 (`0x00255964`): `ui_func_0027dca0(unit->id_62)` -> `ui_func_0027dca0(ui_func_00293c98(), unit->id_62)`.
   - Line 1715 (`0x0025597C`): `ui_func_0027dd20(unit)` -> `ui_func_0027dd20(ui_func_00293c98(), unit)`.
3. **Shared globals:** Ensure `g_BattleActionManager_434290`, `g_BattleEffectRows_439960`, `g_ScriptVmContext_43427c`, and `g_BattleGlobal_435d18` resolve to the pinned `code.bin` addresses when linking.
