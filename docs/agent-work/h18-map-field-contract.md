# H18 `src/engine/map_field.cpp` Naked-Function Contract

Static reconnaissance against `C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp/extracted/exefs/code.bin` (VMA base `0x00100000`) and `config/functions.csv`.

## 1. Exact Locations & Byte Bounds

`src/engine/map_field.cpp` contains 2 remaining `__attribute__((naked))` functions (plus 1 already-decompiled 16-byte comparator `Engine_TextureStreamer_Compare` at `0x003878c0`):

| Symbol | VMA Range | Size (bytes / words) | `code.bin` Offset | `map_field.cpp` Line | `functions.csv` |
| --- | --- | --- | --- | --- | --- |
| `Map_Field3DManager` | `0x00208ce8..0x0020ce84` | `16796` (`0x419c` / `4199`) | `0x108ce8` | L43 (`#if 0` stub L12-L40) | L2784 (`matching`, `engine`) |
| `Engine_TextureStreamer` | `0x00386184..0x003878c0` | `5948` (`0x173c` / `1487`) | `0x286184` | L50 | L9098 (`matching`, `engine`) |

---

## 2. `Map_Field3DManager` (`0x00208ce8`, 16,796 B)

### ABI, Signature, and Caller

- **True ABI:** `void Map_Field3DManager(void)` (0 arguments, `void` return).
  - **Prologue (`0x00208ce8..0x00208cf4`):** `push {r4-r8, sb, sl, fp, lr}`, `ldr r0, [pc, #0x4ec]` (`=0x00447600`), `vpush {d8-d12}`, `sub sp, sp, #0x84`. Incoming `r0` is immediately overwritten and `r1..r3` are never read.
  - **Epilogue (`0x0020ce74..0x0020ce7c`):** `add sp, sp, #0x84`, `vpop {d8-d12}`, `pop {r4-r8, sb, sl, fp, pc}` (followed by 1 literal word `0x0000270f` at `0x0020ce80`). Does not set `r0`.
  - **Header mismatch:** `include/engine/map_field.h` (`Map_Field3DManager(MapFieldWork* work, void* scene_ctx)`) and `MapFieldWork` are inaccurate placeholders (already noted in `docs/agent-work/h4-field-control-contract.md`).
- **Direct callers in `code.bin`:** 1 site, `bl 0x00208ce8` at `0x001d30cc` (inside `script_vm_func_001d2f1c+0x1b0`). Preceding instructions decrement `*(s32*)(r4 + 0x1c0)` if `> 0` without setting argument registers. No literal/data references to `0x00208ce8`.

### Memory, Globals, and State Machine

- **Globals accessed:**
  - `0x00447600`: `g_MapEnemyWork` (`MapEnemyWork*`, defined in `include/engine/map_runtime.h`, size `0x30F4`).
  - `0x00447e88`: view/player object pointer (`*(u8**)0x00447e88`; `+0x1c` holds a `vec3` `{s0, s1, s2}` used in the post-loop distance pass).
  - `0x0049f91c`, `0x0049fb1c`, `0x00448ca8`, `0x00447620`: field/game state globals.
- **Per-frame flow:**
  1. `0x00208cfc..0x00208d4c`: Calls `UiEngine_GetContext()` (`0x002c2b1c`) twice; stores first result in `[sp, #0x7c]` (`dispatch_context`) and uses the second (`flags_context`) to clear bit `0x10` in 16 records of stride `0x14` at `+0xF20`.
  2. `0x00208d58..0x00208d68`: Decrements `g_MapEnemyWork->field_3040` if `> 0`.
  3. `0x00208d6c..0x0020ce18`: Loops `i = 0..31` over `g_MapEnemyWork->entries[i]` (`base + 0x34 + i * 0x180`, `MapEnemyEntry`). If `entry[0] != 0`, dispatches `entry->field_84` (`0..0x19`) via a 26-entry ARM jump table at `0x00208d90..0x00208df4` (`ldrlo pc, [pc, r0, lsl #2]`). Accesses 70+ offsets on `MapEnemyEntry` (`+0x04..+0x17d`), `g_MapEnemyWork->spawns` (`+0x304c + idx*8`), and inline literal pools (`0x002091e0..`, `0x00209608..`, etc.).
  4. `0x0020ce1c..0x0020ce70`: Second loop `i = 0..31` over active `entries[i]`: computes distance between `entry + 0x20` (`vec3`) and `(*(u8**)0x00447e88) + 0x1c` via `engine_func_00287d54`, storing the result to `entry + 0x3c` (`f32`).

### Callees (31 direct `bl`, 0 `blx`, 0 indirect calls)

All 31 callees are ARM functions:
- **6 `non_matching` (already C++):** `engine_func_00253eb0` (`0x00253eb0`), `engine_func_0025b6e8` (`0x0025b6e8`), `ui_func_002820a4` (`0x002820a4`), `script_vm_func_0028277c` (`0x0028277c`), `script_vm_func_00287ce0` (`0x00287ce0`), `engine_func_002dfad4` (`0x002dfad4`).
- **25 `matching`:** `script_vm_func_00152af8`, `camp_func_00253634`, `engine_func_00253814`, `engine_func_0025382c`, `engine_func_0025387c`, `engine_func_00253aa0`, `engine_func_00253ba8`, `engine_func_00253de0`, `engine_func_00256790`, `engine_func_0025c064`, `camp_func_0025c294`, `script_vm_func_0027f150`, `script_vm_func_00282600`, `engine_func_0028549c`, `script_vm_func_00287c44`, `engine_func_00287d54`, `script_vm_func_00287d74`, `script_vm_func_00287e4c`, `engine_func_002a06c8`, `script_vm_func_002a7aa0`, `battle_func_002b087c`, `script_vm_func_002c0ba8`, `engine_func_002c0bcc`, `engine_func_002c2b1c` (`UiEngine_GetContext`), `engine_func_002df8d4`.

---

## 3. `Engine_TextureStreamer` (`0x00386184`, 5,948 B)

### ABI, Signature, and Caller

- **True ABI:** `void Engine_TextureStreamer(u8* mgr)` (1 pointer argument in `r0`, `void` return).
  - **Prologue (`0x00386184..0x00386190`):** `push {r4-r8, sb, sl, fp, lr}`, `sub sp, sp, #0xbc`, `mov r4, r0`, `bl 0x002b4a50`. `r1` and `r2` are never read.
  - **Epilogue (`0x0038789c..0x003878a0`):** `add sp, sp, #0xbc`, `pop {r4-r8, sb, sl, fp, pc}` (no return value).
  - **Literal pool (`0x003878a4..0x003878bc`):** 7 ARM function pointers (`0x00385d84`, `0x003878c0` = `Engine_TextureStreamer_Compare`, `0x00385d74`, `0x00387e78`, `0x00140dec`, `0x00151a8c`, `0x00151a7c`).
  - **Header mismatch:** `include/engine/map_field.h` declares `(TextureStreamerWork*, void*, u32)` with unrelated VRAM fields, whereas `src/engine/leaf_batch45_c.cpp` (verified C++) already declares and calls `extern "C" void Engine_TextureStreamer(u8* mgr);`.
- **Direct callers in `code.bin`:** 1 site, `bl 0x00386184` at `0x00388f10` (inside `engine_func_003889dc+0x534`, state `5`), passing only `r0 = mgr`. No literal/data references to `0x00386184`.

### Behavior & `mgr` Memory Effects

`Engine_TextureStreamer` is a **TBB sub-table merger / asset-index builder** (not a GPU VRAM streamer):
1. **Reset (`0x00386190`):** Calls `engine_func_002b4a50(mgr)`.
2. **Pass 1 — Row counting (`0x00386194..0x00386764`):** Iterates `i = 0 .. *(s32*)(mgr + 0x310) - 1` over 80-byte items at `*(u8**)(mgr + 0x318) + i * 0x50`. For active items (`engine_func_002ac3b8(item) != 0`), iterates sub-entries (`engine_func_002ac384(item)`, stride 64, count `engine_func_002ac350(item)`) and switches on `*(s8*)sub_entry` (`0, 1, 2, 4, 0xb, 0x12, 0x13, 0x15, 0x17, 0x18, 0x19, 0x1a, 0x2b`), accumulating row counts via `Tbb_GetSubTable` + `Tbb_GetRowCount` into `mgr + 0x35c..0x43c`.
3. **Pass 2 — Buffer allocation (`0x00386768..0x00386b3c`):** Allocates arrays for each non-zero count in `mgr + 0x35c..0x440` via `AsdMemory_func_00262ac0(size)` (32 allocation blocks).
4. **Pass 3 — Payload copy (`0x00386b40..0x003877a0`):** Re-iterates all items/sub-entries and copies payloads via `Tbb_GetSubTable`, `Tbb_GetRowCount`, `Tbb_GetPayloadData`, and `ui_func_002acd38` (`memcpy`, 26 sites).
5. **Pass 4 — Sorting (`0x003877a4..0x00387864`):** Calls `camp_func_002b7f08` (`qsort` at `0x002b7f0a`, **Thumb** via `blx`) on 7 allocated arrays if non-empty:
   - `mgr+0x388` (count `+0x384`, elem `0x1b4`, cmp `0x00385d84` `*(u16*)a - *(u16*)b`)
   - `mgr+0x360` (count `+0x35c`, elem `0x94`, cmp `0x003878c0` `Engine_TextureStreamer_Compare`)
   - `mgr+0x368` (count `+0x364`, elem `0xa8`, cmp `0x00385d74` `*(u16*)a - *(u16*)b`)
   - `mgr+0x378` (count `+0x374`, elem `0x28`, cmp `0x00387e78` `*(u16*)a - *(u16*)b`)
   - `mgr+0x430` (count `+0x42c`, elem `0x18`, cmp `0x00140dec` `*(u16*)a - *(u16*)b`)
   - `mgr+0x438` (count `+0x434`, elem `0x68`, cmp `0x00151a8c` `*(u16*)(a+0x20) - *(u16*)(b+0x20)`)
   - `mgr+0x440` (count `+0x43c`, elem `0x3c`, cmp `0x00151a7c` `*(u16*)(a+0x20) - *(u16*)(b+0x20)`)
6. **Pass 5 — Item cleanup (`0x00387868..0x0038789c`):** Loops `i = 0 .. *(s32*)(mgr + 0x310) - 1`, calling `engine_func_00141080(item, 0)`.

### Callees (15 ARM `bl`, 1 Thumb `blx`, 0 indirect calls)

- **6 `non_matching` (C++):** `camp_func_002010e8`, `aocTexCtrl_func_00234ca8`, `AsdMemory_func_00262ac0`, `Tbb_GetSubTable`, `Tbb_GetPayloadData`, `aocTexCtrl_func_00393838`.
- **10 `matching`:** `engine_func_00141080`, `engine_func_002ac350`, `engine_func_002ac384`, `engine_func_002ac3b8`, `ui_func_002acd38`, `engine_func_002b4a50`, `camp_func_002b7f08` (Thumb `qsort`, `blx 0x002b7f0a`), `Tbb_GetRowCount`, `engine_func_0038e4c4`, `engine_func_003941c0`.

---

## 4. Readiness for C++ Implementation

- **`Engine_TextureStreamer` (`0x00386184`, 5,948 B): Ready now.**
  - Clean 1-arg `void Engine_TextureStreamer(u8* mgr)` ABI matching its sole caller (`engine_func_003889dc` in `src/engine/leaf_batch45_c.cpp`), no VFP, no jump tables, 5 linear passes, and all 7 `qsort` comparators are simple ARM `u16` differences (5 comparing `+0x00`, 2 comparing `+0x20`).
  - Requires updating `include/engine/map_field.h` (or declaring `extern "C" void Engine_TextureStreamer(u8* mgr)` consistently) when promoting.
- **`Map_Field3DManager` (`0x00208ce8`, 16,796 B): Ready for staged/per-state C++ reconstruction.**
  - True ABI is `void Map_Field3DManager(void)` (0 args, `void` return); update `include/engine/map_field.h` when promoting.
  - Because it is 16,796 bytes with a 26-state switch over `MapEnemyEntry` (`+0x34 + i*0x180`) and VFP `s0..s12` math, split or helper-extract by state group and validate with differential tests (including `UiEngine_GetContext()`, `g_MapEnemyWork`, `0x00447e88`, and all 26 states).
