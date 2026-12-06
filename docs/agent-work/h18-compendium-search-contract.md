# `0x003B4BC0` (`Ui_DemonCompendiumSearch`) Contract

## Recommendation

Reconstruct `Ui_DemonCompendiumSearch` (`0x003B4BC0`, `5,520` bytes) as a non-leaf C++ function taking **3 arguments** (`void* work, s32 x_offset, s32 y_offset` / `u32 a1, u32 a2`), matching its sole direct caller `func_001c8874` (`0x001C8874` in `src/ui/result.cpp`), rather than the mismatched 2-argument `CompendiumSearchWork*` prototype currently in `include/camp/compendium_search.h` and `src/camp/compendium_search.cpp`. Despite its legacy symbol name (`Ui_DemonCompendiumSearch`), the function is a **Result screen party/stock status & EXP/level-up UI renderer** invoked during `Result` state `0x11` (`kModeB`).

Before C++ implementation:
1. Resolve the signature mismatch between `include/camp/compendium_search.h` (currently 2 arguments: `(CompendiumSearchWork*, void*)`) and `src/ui/result.cpp` (3 arguments: `(void* work, u32 a1, u32 a2)`).
2. Confirm whether `Ui_DemonCompendiumSearch_Decompiled` in `src/camp/compendium_search.cpp` (a placeholder stub) should be replaced or removed when implementing `0x003B4BC0`.
3. Note that `0x003B4BC0` calls `25` direct callees (`16` `matching`, `9` `non_matching`, including `ui_func_002bf460`, `func_002bf558`, `camp_func_002bf6d0`, `engine_func_002be16c`, `battle_func_0029abc0`, `camp_func_0029f248`, `ui_func_0029d8fc`), plus indirect render-state callbacks via `*(u8**)0x0044EA00 + 0x12AC + 0x1C`.

No compiler, build, or emulator run was performed in this recon pass.

## Entry, Bounds, and Neighbors

- **Callable entry:** `0x003B4BC0` (ARM state).
- **Exact bounds:** `0x003B4BC0..0x003B614F` (`5,520` bytes = `1,380` 32-bit words).
  - Contains ARM instructions interspersed with `5` inline literal-pool / constant islands (`24` words total):
    - `0x003B4EE0..0x003B4EFC` (`7` words): `1.0f`, `0x00003534`, `"%s"`, `0.0f`, `0.26f`, `0.166667f` (`0x3E2AAAAB`), `0.5f`.
    - `0x003B5548..0x003B5558` (`5` words): `0x008400FF`, `"%d"`, `0x0044EA00`, `0.2f`, `0x0000357E`.
    - `0x003B5918..0x003B592C` (`6` words): `"%s"`, `0x00000102` (`258`), `0.375f`, `"\x81\x7C \x81\x7C \x81\x7C\0"` (Shift-JIS `"－ － －"`).
    - `0x003B5EF4..0x003B5EF8` (`2` words): `0x5A5A5AFF`, `"%d"`.
    - `0x003B6140..0x003B614C` (`4` words): `"%s"`, `"\x81\x7C \x81\x7C \x81\x7C\0"` (Shift-JIS `"－ － －"`).
- **Source state:** In `src/camp/compendium_search.cpp` (lines 21-197), `Ui_DemonCompendiumSearch` is currently an `__attribute__((naked))` `.word` asm block whose `1,380` words (`5,520` bytes) match `extracted/exefs/code.bin` at `0x003B4BC0..0x003B614F` byte-for-byte.
- **Neighbors in `config/functions.csv`:**
  - Preceding: `Ui_ShopInventoryCatalog` (`0x003B35A8..0x003B4BBF`, `5,656` B, `matching`, `src/shop/shop_catalog.cpp`).
  - Following: `ui_func_003b6150` (`0x003B6150..0x003B67C3`, `1,652` B, `matching`, `src/engine/leaf_batch40_a.cpp`).

## ABI and Register / Side-Effect Contract

- **Signature:** `extern "C" void Ui_DemonCompendiumSearch(void* work, s32 x_offset, s32 y_offset);` (declared in `src/ui/result.cpp` as `void Ui_DemonCompendiumSearch(void* work, u32 a1, u32 a2)`).
  - `r0` (`work`): Pointer to Result UI work struct (`ResultWork*` / `u8*`), saved in `r6`.
  - `r1` (`x_offset`): 32-bit signed X screen offset (from `ui_func_002bef7c(work + 0xAC)`), saved in `fp` (`r11`).
  - `r2` (`y_offset`): 32-bit signed Y screen offset (from `shop_func_002bef70(work + 0xAC)`), saved in `sl` (`r10`).
  - Return: `void` (does not return a value in `r0`).
- **Prologue / Epilogue & Preserved State:**
  - Prologue (`0x003B4BC0..0x003B4BDC`): `push {r4, r5, r6, r7, r8, sb, sl, fp, lr}`, `vpush {d8, d9, d10}`, `sub sp, sp, #0xAC`.
  - Epilogue (`0x003B60A0..0x003B60A8`): `add sp, sp, #0xAC`, `vpop {d8, d9, d10}`, `pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}`.
  - Preserves `r4..r11`, `sp`, and VFP `d8..d10` (`s16..s21`).
  - Stack frame: `0xAC` (`172`) bytes, including outgoing stack args at `sp+0x00..sp+0x0C` and a `char[64]` formatting buffer at `sp+0x10..sp+0x4F`.

## Memory, Struct Offsets, and Control Flow

1. **Setup & Mode Flags:**
   - Reads `idx = *(s32*)(work + 0xCF78)` and `slot_id = *(s8*)(work + idx * 0x620 + 0x3654)`, then calls `camp_func_002a89e4(slot_id)` -> `party_ptr` (`[sp+0x68]`).
   - Reads `mode = *(s32*)(work + 0x3534)` and sets local boolean flags for modes `2` (`[sp+0x7C]`), `3` (`sb`), `4` (`[sp+0x70]`), `5` (`[sp+0x80]`), and `10` (`[sp+0x78]`).
2. **Header / Protagonist Section (`0x003B4C74..0x003B4E08`):**
   - Draws UI frame/header sprites via `func_002bf558` (`0x0B`), `ui_func_002bf460` (`0xD1`, `0xD2`, `0xD4`, `0xD5`, `0x3EC` with `*(u32*)(work + 0x628)`), and layout nodes from `camp_func_002bf6d0(0x28, ...)`.
   - Formats protagonist name (`script_vm_func_002bd3ec()`) and title/class (`camp_func_002bd258(*(u16*)(party_ptr + 0x46))`) via `ui_func_002be7fc` (`"%s"`) and draws text via `ui_func_002be77c` (`font_id=3`, `rgba=0xFF`, `scale=(0.26f, 0.0f/1.0f)`).
3. **Active Party Loop (`r4 = 0..7`, `0x003B4E68..0x003B5348`):**
   - Queries `ui_func_0029ad98()` (`[sp+0x6C]`) for active count; skips slots if `mode == 3` and `camp_func_0029f248(work + 0xD04C) != r4`.
   - Reads demon entry at `work + 0xD100 + r4 * 2`: demon ID `*(u16*)(entry + 0x14)` and value `*(u16*)(entry + 0x24) & 0xFF`. If demon ID is `0`, draws `"－ － －"` (`0x003B5924`).
   - Otherwise draws demon portrait (`camp_func_002b6f74`), name (`engine_func_002bcff0`), level/EXP (`script_vm_func_002ae394` + `battle_func_003340dc` -> `engine_func_002be16c` with `"%d"`), and applies highlight color `0x008400FF` when `camp_func_0029d080(work + 0xD134, *(u32*)(work + 0xD2C4), demon_id) != 0`.
   - If `mode == 4` or `mode == 10` and `*(s16*)(work + 0x7C8 + r4 * 0x8C + 0x5C) != 0`, updates render state at `*(u8**)0x0044EA00 + 0x12AC` via `battle_func_002c5fa4(6, 1, 0)` / `(6, 7, 0)` and draws level-up badge (`0x97`, `0xDA`) with alpha `*(f32*)(work + 0x7C8 + r4 * 0x8C + 0x20)`.
4. **Mode 3 Detail Panel (`0x003B534C..0x003B5740`):**
   - When `mode == 3`, draws expanded panel for selected slot `camp_func_0029f248(work + 0xD04C)` using `work + 0x414` alpha, `ui_func_0029d8fc(*(s16*)(work + 0x357E + slot * 2))`, EXP gauge `func_0029a418`, and `work + 0x480` offset slot.
5. **Stock Demon Loop (`r4 = 0..7`, `0x003B5744..0x003B5CE8`):**
   - Queries `script_vm_func_0029cb94()` (`[sp+0x6C]`) for stock count; skips slots if `mode == 2` and `camp_func_0029f248(work + 0xD0B0) != r4`.
   - Reads stock demon ID `*(u16*)(party_ptr + 0x34 + r4 * 2)`; if `0`, draws `"－ － －"` (`0x003B6144`).
   - Otherwise draws portrait, name (gray `0x5A5A5AFF` if `camp_func_0026a9fc` returns `0` or `camp_func_0029d080` returns nonzero, else `0xFFFFFFFF`), and EXP/stat (`battle_func_0029abc0` -> `engine_func_002be16c` `"%d"`).
   - If `mode == 10` and `*(s16*)(work + 0xC28 + r4 * 0x8C + 0x5C) != 0`, updates render state at `*(u8**)0x0044EA00 + 0x12AC` and draws badge (`0xAB`, `0xDA`).
6. **Mode 2 / 5 Detail Panel (`0x003B5CEC..0x003B609C`):**
   - When `mode == 2 || mode == 5`, draws expanded stock detail panel for `camp_func_0029f248(work + 0xD0B0)` using `ui_func_0029d8fc(*(s16*)(work + 0x358E + slot * 2))`, EXP gauge `func_0029a418`, and `work + 0x480` offset slot.
- **Memory Write Effects:** `work` (`r6`) is read-only. Only stack locals, UI draw-queue callees, and `*(u8**)0x0044EA00 + 0x12AC` (render-state slot + `+0x18` byte flag + `+0x1C` indirect callback) are mutated.

## Callers and Dependencies

- **Direct Callers (pinned image aligned scan):**
  - `0x001C896C` inside `func_001c8874` (`0x001C8874`, `264` B, `non_matching` in `src/ui/result.cpp`): `bl #0x3b4bc0` in `case kModeB (0x11)`, passing `(work, ui_func_002bef7c(work + 0xAC), shop_func_002bef70(work + 0xAC))`.
  - Zero other `BL`, `BLX`, `B`, or aligned 32-bit pointer words in `extracted/exefs/code.bin` target `0x003B4BC0..0x003B614F`.
- **Direct Callees (`25` unique targets):**
  - `camp_func_0026a9fc` (`0x0026A9FC`, `matching`), `func_0029a418` (`0x0029A418`, `matching`), `battle_func_0029abc0` (`0x0029ABC0`, `non_matching`), `ui_func_0029ad98` (`0x0029AD98`, `matching`), `script_vm_func_0029cb94` (`0x0029CB94`, `matching`), `camp_func_0029d080` (`0x0029D080`, `matching`), `ui_func_0029d8fc` (`0x0029D8FC`, `non_matching`), `camp_func_0029f248` (`0x0029F248`, `non_matching`), `camp_func_002a89e4` (`0x002A89E4`, `matching`), `script_vm_func_002ae394` (`0x002AE394`, `matching`), `camp_func_002b6f74` (`0x002B6F74`, `matching`), `engine_func_002bcff0` (`0x002BCFF0`, `matching`), `camp_func_002bd258` (`0x002BD258`, `matching`), `script_vm_func_002bd3ec` (`0x002BD3EC`, `matching`), `engine_func_002be16c` (`0x002BE16C`, `non_matching`), `ui_func_002be77c` (`0x002BE77C`, `matching`), `ui_func_002be7fc` (`0x002BE7FC`, `matching`), `shop_func_002bef70` (`0x002BEF70`, `matching`), `ui_func_002bef7c` (`0x002BEF7C`, `matching`), `ui_func_002bf460` (`0x002BF460`, `non_matching`), `func_002bf558` (`0x002BF558`, `non_matching`), `camp_func_002bf6d0` (`0x002BF6D0`, `non_matching`), `ui_func_002bf710` (`0x002BF710`, `matching`), `battle_func_002c5fa4` (`0x002C5FA4`, `matching`), `battle_func_003340dc` (`0x003340DC`, `matching`).

## Provenance

- Pinned `extracted/exefs/code.bin` SHA-256 verified: `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` (`3,633,152` bytes).
- Byte-for-byte comparison of `src/camp/compendium_search.cpp` lines 21-197 (`1,380` `.word`s = `5,520` bytes) against `extracted/exefs/code.bin` at `0x003B4BC0..0x003B614F` passed (`True`).
- Capstone ARM disassembly of `0x003B4BC0..0x003B614F`, PC-relative constant/string decoding, and aligned `code.bin` reference scan completed with exit code `0`.
