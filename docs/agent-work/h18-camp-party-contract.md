# `0x0032CB08` (`Camp_SubModeProcess`) Contract

## Recommendation

**Not ready for single-shot leaf C++ conversion in H18.** `Camp_SubModeProcess` (`0x0032CB08`) is a `12,620`-byte (`3,155`-word) monolithic ARM state-machine dispatcher with a `55`-case (`0x00..0x36`) jump table, a `1,584`-byte (`0x630`) stack frame, and `177` unique external `BL` callees (`139` `matching`, `38` `non_matching`). Recommend keeping `Camp_SubModeProcess` as a tracked non-leaf milestone target and decomposing it by sub-mode case groups once its key `CampWork` field layouts and remaining `non_matching` callees (e.g., `camp_func_002bdac0`, `ui_func_002bf9f0`, `camp_func_002b9220`, `engine_func_002994b4`, `camp_func_0029933c`) are stabilized.

No compiler, build, or emulator run was performed in this recon pass.

## Entry, Bounds, and Neighbors

- **Callable entry:** `0x0032CB08` (ARM state).
- **Exact bounds:** `0x0032CB08..0x0032FC53` (`12,620` bytes = `3,155` 32-bit words).
  - Contains ARM code, a `55`-entry jump table at `0x0032CC7C..0x0032CD54` (`220` bytes), and three inline literal pools (`0x0032DA38..0x0032DA48`, `0x0032EC4C..0x0032EC6C`, `0x0032FC48..0x0032FC50`).
- **Source state:** In `src/camp/camp_party.cpp` (lines 30-427), `Camp_SubModeProcess(void*)` is currently an `__attribute__((naked))` `.word` block whose `12,620` bytes match `extracted/exefs/code.bin` at `0x0032CB08..0x0032FC53` byte-for-byte.
  - Note: The existing `Camp_SubModeProcess_Decompiled(void*)` stub (`src/camp/camp_party.cpp:7-25`) and `CampPartyWork` (`include/camp/camp_party.h:13-20`) do not reflect `0x0032CB08`'s actual prologue or struct layout (e.g., `0x0032CB08` does not check `work == nullptr || work->state == 0` at entry).
- **Neighbors (`config/functions.csv`):**
  - Preceding: `engine_func_0032c94c` (`0x0032C94C..0x0032CB07`, `444` B, `matching`, `src/engine/leaf_batch25_c.cpp`).
  - Following: `func_0032fc54` (`0x0032FC54..0x0032FEF3`, `672` B, `non_matching`, `src/engine/leaf_batch45_a.cpp`).

## ABI and Register / Stack Contract

- **Observed binary signature:** `extern "C" u32 Camp_SubModeProcess(void* task_ctx);` (declared as `void Camp_SubModeProcess(void*)` in `src/camp/camp_party.cpp:30` and `include/camp/camp_party.h:28`).
  - `r0` (`task_ctx`): **Unused.** Immediately overwritten at `0x0032CB10` (`ldr r0, [pc, #0xf20]` loading `0x0043DA90`).
  - **Return (`r0`):** Always returns `0u` (`mov r0, #0` at `0x0032FC40`) via `pop {r4, r5, r6, r7, r8, sb, sl, fp, ip, pc}` (`0x0032FC44`).
- **Prologue & stack frame:**
  - `0x0032CB08`: `push {r4, r5, r6, r7, r8, sb, sl, fp, ip, lr}` (`40` bytes saved).
  - `0x0032CB0C`: `sub sp, sp, #0x630` (`1,584`-byte local stack frame).
  - Epilogue (`0x0032FC3C..0x0032FC44`): `add sp, sp, #0x630`, `mov r0, #0`, `pop {r4..r12, pc}`.
- **Instruction set constraints:**
  - `0` VFP instructions.
  - `0` `bx`/`blx`/`mov pc` instructions; the only indirect branch is `ldrlo pc, [pc, r0, lsl #2]` at `0x0032CC74` for the `55`-entry switch table (`r0 < 0x37`).

## Control Flow and Memory / Struct Effects

1. **Global workspace load:** `r4 = g_CampWork` (`*(CampWork**)0x0043DA90`, loaded from literal pools `0x0032DA38` and `0x0032EC6C`).
2. **Pre-switch tick (`0x0032CB18..0x0032CC68`):**
   - Checks `*(u32*)(r4 + 0x20) == 0xE` (and `*(u32*)(r4 + 0x18)` in `{4, 5, 0x35}`), calling `camp_func_0029e468` / `camp_func_002a0f68`.
   - Steps UI widget/sprite slots at `r4 + 0x760` and `r4 + 0x7EC` via `ui_func_002bf9f0`.
   - Calls `camp_func_002b9094` and stores byte to `*(u8*)(r4 + 0x30)`.
   - Unless `*(u32*)(r4 + 0x18)` is in `{7, 8, 9, 0x1B, 0x1C}` or `*(s16*)(r4 + 0x648 + 0x50)` is `3` or `4`, re-arms `r4 + 0x648`, loops over active demon slots (`0..count-1` from `engine_func_0029ebf8(r4 + 0x34)`), and re-arms `0x8C`-byte slot structs at `r4 + 0x904 + i * 0x8C` via `camp_func_002b9220(..., 0)`.
3. **55-case sub-mode switch (`0x0032CC6C..0x0032FC38`):**
   - Dispatches on `*(u32*)(r4 + 0x18)` for cases `0x00..0x36` (`0..54`):
     - Cases `0x25`, `0x26`, `0x27`, and `>= 0x37` branch to `0x0032FC30`, which increments `*(u32*)(r4 + 0x14)` by `1` and exits returning `0`.
     - Other cases handle camp sub-modes including party formation/swap, demon stock, status/skill menus, `Unite_Setup` (case `0x1B`), `SortMenu_Init`, and `Camp_WhisperSkillTransfer`.
4. **Observed `g_CampWork` (`r4`) and global accesses:**
   - `g_CampWork` (`0x0043DA90`): `+0x000C`, `+0x0010`, `+0x0014` (r/w), `+0x0018` (r/w, sub-mode index), `+0x0020` (r/w, sub-phase), `+0x0024`, `+0x002C`, `+0x0030` (u8 w), `+0x0034` (party/stock block), `+0x0098..+0x009A` (u8/s8 r/w), `+0x00AB..+0x00AD` (u8/s8 r/w), `+0x0648` (`0x8C`-byte slot), `+0x0760`, `+0x07EC`, `+0x0878`, `+0x0904 + i*0x8C`, `+0x0E3A` (u8 r/w).
   - Other globals referenced via literal pools: `0x00493784` (dereferenced and cleared to `0` in case `0x36` at `0x0032FBD4..0x0032FC2C`) and `0x0049F91C` (`g_MapRuntimeState`, read in case `0x2F` at `0x0032F77C`).

## Callers and Callees

- **Direct Callers (`extracted/exefs/code.bin` aligned scan):**
  - `0` `BL` callers, `0` external `B` callers.
  - `1` aligned 32-bit pointer reference: `0x0028AA3C` inside `Camp_Init` (`0x0028A688`, `1284` B, `src/camp/camp.cpp`), where `0x0032CB08` is registered as the `"TMD CALC"` task callback.
- **External Callees (`177` unique `BL` targets: `139` `matching`, `38` `non_matching`, `0` unknown):**
  - Highest-frequency callees:
    - `camp_func_002bdac0` (`0x002BDAC0`, `non_matching`, `src/engine/leaf_batch13_c.cpp`) — `38` calls
    - `ui_func_002bf9f0` (`0x002BF9F0`, `non_matching`, `src/engine/leaf_batch32_c.cpp`) — `35` calls
    - `Camp_Calc` (`0x0028AB8C`, `matching`, `src/camp/camp.cpp`) — `15` calls
    - `camp_func_0028a5d0` (`0x0028A5D0`, `matching`, `src/engine/leaf_batch40_b.cpp`) — `13` calls
    - `engine_func_002994b4` (`0x002994B4`, `non_matching`, `src/engine/leaf_batch31_c.cpp`) — `12` calls
    - `camp_func_002b9220` (`0x002B9220`, `non_matching`, `src/engine/leaf_batch32_c.cpp`) — `11` calls
    - `camp_func_00241c70` (`0x00241C70`, `matching`, `src/engine/leaf_batch43_c.cpp`) — `10` calls
    - `camp_func_0029e8e8` (`0x0029E8E8`, `matching`, `src/engine/leaf_batch42_c.cpp`) — `10` calls
    - `camp_func_0029933c` (`0x0029933C`, `non_matching`, `src/engine/leaf_batch30_c.cpp`) — `10` calls
    - `engine_func_002993d4` (`0x002993D4`, `matching`, `src/engine/leaf_batch39_b.cpp`) — `10` calls
  - Named subsystem callees include `Unite_Setup` (`0x001F2F58`, `non_matching`), `SortMenu_Init` (`0x0029E63C`, `non_matching`), `CampCec_func_001ffaf4` (`0x001FFAF4`, `matching`), and `Camp_WhisperSkillTransfer` (`0x00332100`, `matching`).
