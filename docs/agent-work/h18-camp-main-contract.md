# H18 Contract: `Camp_MainProc` (`0x0017FE9C`) & `Camp_DrawStereoViews` (`0x0019A3EC`)

## Overview

`src/camp/camp_main.cpp` contains the last two `__attribute__((naked))` functions in the Camp/Unite module. Both have `0` byte mismatches against `extracted/exefs/code.bin`. Note that the two `_Decompiled` stubs at the top of `src/camp/camp_main.cpp` (`Camp_MainProc_Decompiled` at lines `7–20` and `Camp_DrawStereoViews_Decompiled` at lines `23–34`) are generic placeholder comments and do **not** reflect the actual binary implementations below.

---

## 1. `Camp_MainProc` (`0x0017FE9C`)

### 1.1 Identity & Bounds

- **Symbol**: `smt4::camp::Camp_MainProc(void*)` (`Camp_MainProc` in `config/functions.csv`)
- **Virtual Address Range**: `0x0017FE9C` – `0x00186948` (exclusive)
- **Size**: `27308` bytes (`0x6AAC` bytes, `6827` 32-bit ARM words)
- **`extracted/exefs/code.bin` File Offset**: `0x0007FE9C` – `0x00086948` (image base `0x00100000`)
- **`src/camp/camp_main.cpp` Location**: Lines `35–896` (`// DECOMP_FUNC(0x0017fe9c, 27308)` at line `35`; `__attribute__((naked)) void Camp_MainProc(void*)` at lines `39–896`)
- **Inline Data / Jump Tables / Strings**:
  - Primary jump table (`mode = *(u32*)(work + 0x400)`, `36` cases `0x00..0x23`): `0x001801F8` – `0x00180288` (`cmp r0, #0x24; ldrlo pc, [pc, r0, lsl #2]`)
  - Sub-switch jump tables: `0x00180E70` – `0x00180E90` (`8` cases, `0x00180E68`) and `0x00181558` – `0x00181570` (`6` cases, `0x00181550`)
  - Embedded asset strings:
    - `0x001803E8`: `"camp/jakyou.bcenv"`
    - `0x00184C0C`: `"camp/jakyou_all.bam"`
    - `0x0018630C`: `"camp/jakyou_all_mido.bam"`

### 1.2 ABI, Signature, and Callers

- **Calling Convention**: ARM AAPCS (`push {r4-r12, lr}; vpush {d8}; sub sp, sp, #0x1240`, `4672`-byte local stack frame; ARM mode).
- **Signature**: `int Camp_MainProc(void* arg)` (currently declared `void Camp_MainProc(void*)` in `src/camp/camp_main.cpp`, but both epilogues return `0` in `r0` — `mov r0, #0` at `0x001801E0` and `0x00186938`).
  - `r0` (`arg`): Ignored on entry; `r4` is loaded directly from the global `UniteWork*` pointer at `0x0043DD68`.
  - **Return value**: `0` (`int` / `s32`) on both early-exit (`0x001801E8`) and normal-exit (`0x00186940`) epilogues.
- **Callers / References in `code.bin`**:
  - Zero direct `bl`/`blx` callers.
  - **1 pointer reference**: `0x001F3368` in `Unite_Setup` (`0x001F2F58`, `src/camp/unite.cpp`), loaded at `0x001F2FC4` and registered as task `"Unite Calc"` via `engine_func_002c5978(desc, 2, 0, 0, ...)`.
  - `Camp_MainProc` is the **Cathedral of Shadows (Unite) main per-frame calc task**, not the general Demonica Camp menu.

### 1.3 Control Flow & Memory/Struct Effects

1. **Per-Frame Preamble (`0x0017FE9C` – `0x001801EC`)**:
   - Loads `work = *(UniteWork**)0x0043DD68` (`r4`) and `cfg = camp_func_002a0fac()` (`r5 = cfg + 0x1C`).
   - Updates four UI sub-panels on `work`: `ui_func_002bf9f0` on `work + 0x24`, `work + 0xB0`, `work + 0x13C`, and `work + 0x254`.
   - Checks pending script/shop/status-down completion (`*(u8*)(work + 0x430)`, `script_vm_func_0019dfbc(*(u32*)(work + 0x42C)) == 2`, `script_vm_func_002a0f88() != 0`), clearing `*(u32*)(work + 0x434)` cases `{7..13}`, closing `*(s32*)(work + 0x478)` via `camp_func_002a0ea8()`, and resetting `*(s32*)(work + 0x478) = -1` and `*(u8*)(work + 0x430) = 0`.
   - Unless `work->mode` (`*(u32*)(work + 0x400)`) is in `{0x16, 0x17, 0x18, 0x1D, 0x1E}`, handles `*(u32*)(work + 0x95D8)` (`0`, `1`, `2`) for fade/cancel/camera-tween (`engine_func_002ae16c`, `camp_func_002a0de8`, `camp_func_00210030`, indirect `blx r1` at `0x00180140`).
   - Increments `*(u32*)(work + 0x5BC)`. If `mode` is `5` or `6` and `cfg[0x13] != 0`, checks `camp_func_002c1830(1, 1)` and may clear `work->result_count` (`work + 0x5B4`) and return `0` early (`0x001801E8`).
2. **36-State Machine (`work + 0x400`, `0x00..0x23`)**:
   - `0x00`: Initialization, `"camp/jakyou.bcenv"` environment setup, camera/scene init.
   - `0x01, 0x02, 0x07, 0x14, 0x19`: Idle / increment frame counter `*(u32*)(work + 0x3FC)` (`0x00186928`) and return `0`.
   - `0x03 – 0x06`: Main menu / fusion mode selection (`0x05` has 8-case sub-switch at `0x00180E68`; `0x06` has 6-case sub-switch at `0x00181550`, calling `qsort` at `0x002B7F0A`).
   - `0x08 – 0x13`: Search/filter/compendium/skill-inherit/special-fusion UI states (`0x11` also calls `qsort` at `0x002B7F0A`; `0x12` is empty/fallthrough).
   - `0x15 – 0x18`: Fusion execution (`UniteEffect_Init` at `0x16`, `Result_Init` at `0x18`).
   - `0x1A – 0x1E`: Result/confirmation/Mido dialog states (`0x1D`, `0x1E` invoke indirect `blx r1` camera tween callbacks at `0x00185FF8`, `0x0018625C`; `"camp/jakyou_all.bam"`, `"camp/jakyou_all_mido.bam"`).
   - `0x1F – 0x23`: `Status_GetSubState` (`0x20`), cleanup/exit states (`0x21`, `0x22`, `0x23`).

### 1.4 Callees

- **162 unique ARM direct callees** (all resolved in `config/functions.csv`), including `Status_GetSubState`, `Unite_Init`, `Result_Init`, `StatusDown_Close`, `StatusDown_SetFlag412`, `StatusDown_IsNotState1`, `StatusDown_IsNotState2`, `Tbb_GetRowCount`, `Tbb_GetPayloadData`, `Tbb_GetGlobalSubTable`, `UniteEffect_Init`, `ui_func_002bf9f0`, `camp_func_002a0fac`, `camp_func_002bdac0`, etc.
- **1 Thumb callee**: `0x002B7F08` (`camp_func_002b7f08`, `qsort`), called via `blx #0x2b7f0a` at `0x0018180C` and `0x00183DEC`.
- **3 indirect `blx r1` call sites** (`0x00180140`, `0x00185FF8`, `0x0018625C`): each loads `obj2 = *(void**)(*(void**)(ptr) + 4)`, passes `r0 = *(void**)(obj2 + 0x50)`, `s0, s1 = *(float[2]*)(obj2 + 0x44)`, `s2 = 60.0f`, and calls `*(fn*)(obj2 + 0x4C)`, storing the returned `float s0` to `*(float*)(obj2 + 0x38)`.

---

## 2. `Camp_DrawStereoViews` (`0x0019A3EC`)

### 2.1 Identity & Bounds

- **Symbol**: `smt4::camp::Camp_DrawStereoViews(void*)` (`Camp_DrawStereoViews` in `config/functions.csv`)
- **Virtual Address Range**:
  - Main function body + literal pool: `0x0019A3EC` – `0x0019D62C` (`12864` bytes = `0x3240` bytes, `3216` ARM words)
  - **Trailing leaf function bundled in `functions.csv`**: `0x0019D62C` – `0x0019D650` (`36` bytes = `9` ARM words), a separate `qsort`/comparator helper (`int cmp(const void* a, const void* b)` comparing `((const s8*)b)[1] - ((const s8*)a)[1]` then `((const s8*)b)[2] - ((const s8*)a)[2]`, referenced by pointer at `0x00225074`).
  - Combined `config/functions.csv` span: `0x0019A3EC` – `0x0019D650` (`12900` bytes = `0x3264` bytes, `3225` ARM words).
- **`extracted/exefs/code.bin` File Offset**: `0x0009A3EC` – `0x0009D650` (`0x0009D62C` for the main body)
- **`src/camp/camp_main.cpp` Location**: Lines `897–1308` (`// DECOMP_FUNC(0x0019a3ec, 12900)` at line `897`; `__attribute__((naked)) void Camp_DrawStereoViews(void*)` at lines `901–1308`)
- **Inline Jump Tables**:
  - Primary jump table (`state = *(u32*)(obj + 0x3048)`, `46` cases `0x00..0x2D`): `0x0019A770` – `0x0019A828` (`cmp r0, #0x2e; ldrlo pc, [pc, r0, lsl #2]`)
  - Sub-switch jump table (`6` cases `0..5`): `0x0019CF00` – `0x0019CF18` (`0x0019CEF8`)

### 2.2 ABI, Signature, and Callers

- **Calling Convention**: ARM AAPCS (`push {r4-r11, lr}; vpush {d8, d9}; sub sp, sp, #0x4c`, `76`-byte local stack frame; ARM mode).
- **Signature**: `void Camp_DrawStereoViews(void* ctx)`
  - `r0` (`ctx`): Pointer to a `0x3000+`-byte UI sub-context (`r4 = r0`, `r5 = r4 + 0x3000`).
  - **Return value**: `void` (`pop {r4-r11, pc}` at `0x0019D604` without setting `r0`).
- **Callers / References in `code.bin`**:
  - **1 direct `bl` caller**: `0x0019E0D0` in `btlUI_Calc` (`0x0019E074`, `src/battle/btl_ui.cpp`), passing `r0 = r4 + 0x2460`.
  - Zero pointer references.

### 2.3 Control Flow & Memory/Struct Effects

1. **Preamble (`0x0019A3EC` – `0x0019A764`)**:
   - Queries `ui_func_00293c98() + 0x44A8` bit `0x40` and global state at `0x00435DE0`, updating panel `obj + 0x3218` via `camp_func_0029fae8` and `camp_func_0029edfc`.
   - Reads party/skill slot counts from `obj + (slot * 0x10) + 0x341A..0x342A` or `script_vm_func_002c0ba8(0x410)` / `script_vm_func_002b66ec()`.
   - Initializes UI panels at `obj + 0xAC`, `obj + 0x140`, `obj + 0x1D4`, `obj + 0x268`, `obj + 0x2FC` via `camp_func_0029fae8` / `camp_func_002bf030`, updates up to `6` slots via `camp_func_0029f878`, and loops over `0..0x1F` entries at `obj + 0x5700 + i*8`.
2. **46-State Machine (`*(u32*)(obj + 0x3048)`, `0x00..0x2D`)**:
   - `0x00, 0x02, 0x06, 0x07, 0x14, 0x15, 0x17, 0x19..0x1B, 0x1D, 0x1E, 0x20, 0x21, 0x26, 0x28, 0x29`: Default handler at `0x0019CCC4` (6-case sub-switch at `0x0019CEF8`, `camp_func_0019931c`, `battle_func_002af854`, `camp_func_0028d1d4`, `camp_func_002a89e4`, etc.).
   - `0x01, 0x03..0x05, 0x08..0x13, 0x16, 0x18, 0x1C, 0x1F, 0x22..0x25, 0x27, 0x2A..0x2D`: List navigation, sort menu (`SortMenu_Init` in `0x22..0x24`), `StatusDown_IsInactiveOrState0` / `StatusDown_GetField2384` (`0x2B`), sound/UI feedback (`camp_func_002983dc`, `camp_func_002c1830`, `camp_func_002bf030`).
3. **Epilogue (`0x0019D5F0` – `0x0019D604`)**:
   - Increments `*(u32*)(obj + 0x3044)` and returns.

### 2.4 Callees

- **85 unique ARM direct callees** (all resolved in `config/functions.csv`), including `StatusDown_GetField2384`, `StatusDown_IsInactiveOrState0`, `SortMenu_Init`, `ui_func_00293c98`, `ui_func_0029d8fc`, `ui_func_002bf9f0`, `camp_func_0029fae8`, `camp_func_002a89e4`, `camp_func_002a8a08`, `battle_func_0028dce4`, `battle_func_0028de4c`, `battle_func_002af854`, etc.
- **0 Thumb callees**, **0 indirect `blx` calls**.

---

## 3. Readiness for C++ Implementation

1. **`Camp_MainProc` (`0x0017FE9C`)**: **Ready for C++ reconstruction**, with three implementation notes:
   - Update its return type from `void` to `int` (or keep `void` only if `AsdTask` ignores `r0`, though returning `int` = `0` matches both epilogues truthfully).
   - Ensure ARM/Thumb interworking when calling `camp_func_002b7f08` (`qsort` at `0x002B7F08`).
   - Preserve the `3` indirect `float (*)(void*, float, float, float)` VFP calls (`obj2 + 0x4C` with `s0, s1, s2 = 60.0f`).
2. **`Camp_DrawStereoViews` (`0x0019A3EC`)**: **Ready for C++ reconstruction**, with one boundary note:
   - Separate the trailing 36-byte comparator at `0x0019D62C`–`0x0019D650` (referenced at `0x00225074`) from `Camp_DrawStereoViews` (`0x0019A3EC`–`0x0019D62C`, `12864` bytes) so `0x0019D62C` remains intact for its caller.
