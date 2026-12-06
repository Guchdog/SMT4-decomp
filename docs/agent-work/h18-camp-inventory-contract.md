# Contract: `0x002d966c` (currently named `Camp_ItemInventorySort`)

## 1. Identity & Byte Bounds

- **Symbol in `config/functions.csv` & `src/camp/camp_inventory.cpp`**: `smt4::camp::Camp_ItemInventorySort`
- **Address**: `0x002d966c`
- **Size**: `5,336` bytes (`0x14d8`, 1,334 32-bit words)
- **End Address**: `0x002dab44` (exclusive; last instruction at `0x002dab38`, followed by 8 bytes of trailing literal data at `0x002dab3c..0x002dab43`)
- **`extracted/exefs/code.bin` file offset**: `0x001d966c..0x001dab44` (verified byte-for-byte identical to the `.word` array in `src/camp/camp_inventory.cpp` lines 23–189)
- **Note on existing stub**: `src/camp/camp_inventory.cpp` lines 7–16 (`Camp_ItemInventorySort_Decompiled(ItemInventoryWork*, u32)`) and `include/camp/camp_inventory.h` (`void Camp_ItemInventorySort(ItemInventoryWork* work, u32 sort_mode)`) do **not** match this function. The actual function at `0x002d966c` is a 4-argument Camp/Cathedral-of-Shadows **Fusion Possible / Demon List UI renderer** (layout group `0x24`, `"Ｆｕｓｉｏｎ　Ｐｏｓｓｉｂｌｅ："`), not an item inventory sorter.

---

## 2. ABI, Arguments & Return Value

- **Calling convention**: ARM32 AAPCS (`void`, 4 integer arguments in `r0..r3`).
- **Signature**:
  ```cpp
  void Camp_FusionPossibleDraw(s32 x, s32 y, u32 list_mode, u32 hide_selected);
  ```
  - `r0` (`x`, `s32`, saved in `r7`): Base screen/panel X coordinate.
  - `r1` (`y`, `s32`, saved in `r6`): Base screen/panel Y coordinate.
  - `r2` (`list_mode`, `u32`, read from `[sp, #0xc4]`): Selects which demon/fusion list pair to render (`0` = primary list at `work + 0x61b0` / `0x6214`, non-zero = secondary list at `work + 0x9270` / `0x92d4`).
  - `r3` (`hide_selected`, `u32`, read from `[sp, #0xc8]`): When non-zero, skips drawing the currently selected row in the unselected-row loop and renders the highlighted/selected-demon detail panel (and secondary list icons).
- **Return value**: `void` (does not set `r0` before returning).
- **Prologue / Stack Frame / Epilogue**:
  - `0x002d966c`: `push {r0, r1, r2, r3, r4, r5, r6, r7, r8, r9, r10, r11, lr}` (52 bytes)
  - `0x002d9670`: `vpush {d8, d9, d10}` (24 bytes)
  - `0x002d9674`: `sub sp, sp, #0xa4` (164 bytes)
  - Saved arg offsets: `[sp, #0xbc]` = `r0`, `[sp, #0xc0]` = `r1`, `[sp, #0xc4]` = `r2`, `[sp, #0xc8]` = `r3`.
  - Local stack slots:
    - `[sp + 0x00 .. 0x10]`: Outgoing stack arguments for `ui_func_002bf460`, `func_002bf558`, `engine_func_002be16c`, `func_0029a418`, `camp_func_00290c38`, `ui_func_002b6a98`.
    - `[sp + 0x14]`: Base scroll index (`camp_func_0029ebdc(list_b)`).
    - `[sp + 0x18]`: Passed as part of `camp_func_00290c38` arg block (`0xeb`).
    - `[sp + 0x1c]`: Matched demon/compendium ID (`u32`, initialized `0`, updated from `work + 0x933c + i*2`).
    - `[sp + 0x20 .. 0x2f]`: Scrollbar/window struct passed to `camp_func_00290c38` (loaded from `work + 0x472..0x476`).
    - `[sp + 0x24]`: Pointer to demon table entry (`camp_func_002b9364`).
    - `[sp + 0x28]`: Layout node pointer (`camp_func_002bf6d0(0x24, 0xd2)`).
    - `[sp + 0x38 .. 0x77]`: `char[64]` formatting buffer for `ui_func_002be7fc` / `ui_func_002be77c` / `engine_func_002b7118`.
    - `[sp + 0x78]`: `list_a` pointer (`work + 0x61b0` or `work + 0x9270`).
    - `[sp + 0x7c]`: `list_b` pointer (`work + 0x6214` or `work + 0x92d4`).
    - `[sp + 0x80 .. 0x97]`: Output buffer passed to `camp_func_0029ba58`.
    - `[sp + 0x98]`: Text color (`0xff` or `0x5a5a5aff`).
    - `[sp + 0x9c]`: `is_unknown` / masked flag (`1` when `camp_func_0029ba58(...) == 0`, else `0`; renders `"???"` instead of demon name and hides portrait).
  - Epilogue (`0x002dab2c..0x002dab38`): `add sp, sp, #0xa4` -> `vpop {d8, d9, d10}` -> `add sp, sp, #0x10` -> `pop {r4-r11, pc}`.

---

## 3. Callers

All references in `extracted/exefs/code.bin` are inside `ui_func_001adc98` (`src/engine/leaf_batch46_b.cpp`):

1. `0x001adfa0` (`ui_func_001adc98 + 0x308`):
   - `r0 = ui_func_002bef7c(r4 + 0x1c8)` (`x`)
   - `r1 = shop_func_002bef70(r4 + 0x1c8)` (`y`)
   - `r2 = 0` (`list_mode`)
   - `r3 = (case_val == 0xb && *(s8*)(r4 + 0x1c8 + 0x8a) != 0) ? 1 : 0` (`hide_selected`)
2. `0x001ae114` (`ui_func_001adc98 + 0x47c`):
   - `r0 = ui_func_002bef7c(r4 + 0x1c8)` (`x`)
   - `r1 = shop_func_002bef70(r4 + 0x1c8)` (`y`)
   - `r2 = 1` (`list_mode`)
   - `r3 = (case_val == 0x1a && *(s8*)(r4 + 0x1c8 + 0x8a) != 0) ? 1 : 0` (`hide_selected`)

---

## 4. Callees & Embedded Data

### Direct Callees (35 functions)
- **State / Table Lookups**:
  - `0x00262a44` (`func_00262a44`, matching): returns global fusion/camp work pointer `work` (early return if `nullptr`).
  - `0x002a0fac` (`camp_func_002a0fac`, matching): returns global UI state; `r5 = ret + 0x1c` (base layout node offset, `+0x18` = header visibility flag).
  - `0x002b9364` (`camp_func_002b9364`, matching): looks up demon entry by `u16` ID (`+0x00` u16 ID, `+0x03` u8 level).
  - `0x0029fa74` (`camp_func_0029fa74`, matching): looks up entry by `u16` from `work + 0x933c + i*2` (`+0x1a` u16 demon ID).
  - `0x0029ba58` (`camp_func_0029ba58`, matching): checks compendium/registration status `(work[0], matched_id, &sp[0x80])`; `0` sets `is_unknown = 1`.
  - `0x0029ed08` (`camp_func_0029ed08`, matching): checks whether demon `u16` is already in stock/registered (`== 0` draws status icon).
  - `0x002b0824` (`camp_func_002b0824`, matching): checks demon restriction/availability (`!= 0` dims text color to `0x5a5a5aff`).
  - `0x0029e080` (`camp_func_0029e080`, matching): returns player level for level-cap comparison (`entry->level > player_lv` dims/highlights red `0xdc0f14ff`).
  - `0x002bd020` (`script_vm_func_002bd020`, non_matching): returns demon race string for `(id, 0)`.
  - `0x002bd258` (`camp_func_002bd258`, matching): returns demon name string for `id`.
  - `0x0029d8fc` (`ui_func_0029d8fc`, non_matching): classifies `s16` at `work + 0x438 + cursor*2` (`1, 2, 6` selects sprite `0x3d` vs `0x3c`).
- **List Accessors**:
  - `0x0029f260` (`camp_func_0029f260`, non_matching): list base/scroll index.
  - `0x0029f248` (`camp_func_0029f248`, non_matching): list cursor index.
  - `0x0029d8e4` (`camp_func_0029d8e4`, matching): visible count of `list_a`.
  - `0x0029ebdc` (`camp_func_0029ebdc`, matching): base index of `list_b`.
  - `0x0028d260` (`camp_func_0028d260`, matching): visible count of `list_b`.
  - `0x0029eba8` (`engine_func_0029eba8`, matching): selected row offset of `list_b`.
- **UI Drawing / Text / Scissoring**:
  - `0x002bf6d0` (`camp_func_002bf6d0`, non_matching): fetches layout node `(0x24, node_id)` (`+0x08` s16 x, `+0x0a` s16 y, `+0x0c` s16* bounds).
  - `0x002bf460` (`ui_func_002bf460`, non_matching): draws UI sprite `(2, 0x24, sprite_id, x, y, depth)`.
  - `0x002bf558` (`func_002bf558`, non_matching): draws UI panel/icon `(2, 0x24, icon_id, x, y, depth)`.
  - `0x002be7fc` (`ui_func_002be7fc`, matching, Thumb via `blx`): `snprintf`-style string formatter.
  - `0x002be77c` (`ui_func_002be77c`, matching): draws formatted text `(layer, color, buf, fx, fy, scale, rot, alpha)`.
  - `0x002b7118` (`engine_func_002b7118`, matching): measures text pixel width `(buf, style)` for centering/alignment.
  - `0x002be16c` (`engine_func_002be16c`, non_matching): draws numeric/formatted label `(0, x, y, 1, flags, depth, "%d", val)`.
  - `0x002bf710` (`ui_func_002bf710`, matching): sets UI alpha (`0.3f`, `0.8f`, `1.0f`, or `*(float*)(work + 0x44)`).
  - `0x0029a418` (`func_0029a418`, matching): sets scissor/clip rect `(x, y, w, h, 1)`.
  - `0x002b6a98` (`ui_func_002b6a98`, matching): draws demon portrait/silhouette `(id_or_0, x, y, depth, 0)`.
  - `0x00258308` (`camp_func_00258308`, non_matching): draws demon icon/badge `(id, x, y, depth)`.
  - `0x00290c38` (`camp_func_00290c38`, matching): draws list scrollbar/frame (`tail/final` call at `0x002dab28` or `0x002da184`).
  - `0x002bef7c` / `0x002bef70`: reads X/Y offset from `work + 0xb0`.
  - `0x002c5fa4` (`battle_func_002c5fa4`, matching) + `0x002bef14` (`script_vm_func_002bef14`, matching): blend/draw-state push/pop around `[0x0044ea00] + 0x12ac` and `+ 0x130c` with indirect callback `blx [reg + 0x1c]`.

### Embedded Literal Pools & Strings
- `0x002d9adc..0x002d9b1b`:
  - `0x002d9adc`: `"Ｆｕｓｉｏｎ　Ｐｏｓｓｉｂｌｅ："` (Shift-JIS, 29 bytes + NUL + pad)
  - `0x002d9b00`: `1.0f` (`0x3f800000`), `0x002d9b04`: `0.0f` (`0x00000000`), `0x002d9b08`: `0.55f` (`0x3f0ccccd`)
  - `0x002d9b0c`: `"%d"`
  - `0x002d9b10`: `0.3f` (`0x3e99999a`), `0x002d9b14`: `0.8f` (`0x3f4ccccd`)
  - `0x002d9b18`: `0x0044ea00` (global render-state pointer)
- `0x002da0bc..0x002da0cb`: `0x5a5a5aff` (dimmed gray), `"???"`, `"%s"`, `0xdc0f14ff` (red level-warning color)
- `0x002da6f4..0x002da6fb`: `0x7a4c00ff` (race label color), `"%d"`
- `0x002dab3c..0x002dab43`: `"%s"`, `"???"`

---

## 5. Behavior Summary & Memory Effects

- **Memory/struct effects**: Read-only on `work` (`func_00262a44()`) and `camp_func_002a0fac()`; only mutates the global render-state cache at `*(u8**)0x0044ea00 + 0x12ac` / `+0x130c` via `set_draw_mode` (and invokes UI draw/render queue functions).
- **Control flow**:
  1. If `func_00262a44()` is `nullptr`, return immediately.
  2. Draw panel background (`func_002bf558` / `ui_func_002bf460` sprites `0xf0..0xf2`, `0xd0`, `0x4a`) depending on `*(u8*)(r5 + 0x18)`, then `"Ｆｕｓｉｏｎ　Ｐｏｓｓｉｂｌｅ："` and fusion-possible count (`camp_func_0029e080()`).
  3. **Branch A (`*(u8*)(r5 + 0x18) != 0`)**:
     - Iterates `sb = 0 .. camp_func_0029d8e4(list_a) - 1`, skipping `sb == camp_func_0029f248(list_a)` if `hide_selected != 0`.
     - For each visible row, draws card (`0x24`, `0xd8`/`0xd9`), demon name (or `"???"`), race, level (`"%d"`), portrait (`ui_func_002b6a98`), badge (`camp_func_00258308`), and unregistered icon (`func_002bf558` if `camp_func_0029ed08 == 0`).
     - Then draws the selected row (`0x002da4cc..0x002daabc`) if `hide_selected != 0` with cursor frame (`0x38..0x3e`), scissor rect, and larger text/portrait, followed by `camp_func_00290c38` (`0x002daabc..0x002dab28`).
  4. **Branch B (`*(u8*)(r5 + 0x18) == 0`)**:
     - Iterates `sl = 0 .. camp_func_0028d260(list_b) - 1`, drawing compact fusion-possible rows (cards `0x38..0x3b`, centered race, name/level, `0xf5..0xfa` icons), optional `hide_selected` cursor overlay (`0x002d9f24..0x002da0e0`), and exits via `camp_func_00290c38(..., 0x24, 0x23, ...)` at `0x002da184`.

---

## 6. Readiness for C++ Implementation

**Ready with one prerequisite**:
- **Signature/Header Fix Required**: `include/camp/camp_inventory.h` and `src/camp/camp_inventory.cpp` currently declare `Camp_ItemInventorySort(ItemInventoryWork*, u32)` (2 args) with a fabricated `Camp_ItemInventorySort_Decompiled` stub. Before replacing the naked assembly with C++, update the signature (or add/alias the 4-arg signature `void Camp_ItemInventorySort(s32 x, s32 y, u32 list_mode, u32 hide_selected)` while keeping symbol/address `0x002d966c` consistent with `config/functions.csv` and `leaf_batch46_b.cpp` callers).
- All 35 callees are already declared/implemented in the codebase (matching `ui_func_00203554` in `src/engine/leaf_batch45_c.cpp` provides an exact template for `set_draw_mode`, `camp_func_002bf6d0`, `ui_func_002be77c`, `camp_func_00290c38`, etc.).
- Note on `ui_func_002be7fc`: called via `blx` (Thumb interworking) — ensure Thumb-compatible call/declaration when writing C++.
