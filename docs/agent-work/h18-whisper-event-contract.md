# `0x00332100` (`Camp_WhisperSkillTransfer`) Contract

## Recommendation

**Not ready for single-shot leaf C++ conversion in H18.** `Camp_WhisperSkillTransfer` (`0x00332100`) is a `5,968`-byte (`1,492`-word) non-leaf ARM state-machine handler with a `1,552`-byte (`0x610`) local stack frame and `71` unique external callees (`56` `matching`, `15` `non_matching`, `0` unknown). In addition, the existing declaration in `include/camp/whisper_event.h:25` (`s32 Camp_WhisperSkillTransfer(WhisperEventWork*, u32)`) and the speculative `Camp_WhisperSkillTransfer_Decompiled` stub (`src/camp/whisper_event.cpp:7-22`) do not match the `0x00332100` binary ABI or struct layout. Recommend updating the contract/header expectations first, stabilizing the remaining `15` `non_matching` callees (notably `engine_func_002994b4`, `camp_func_002bdac0`, `camp_func_002c1830`, `ui_func_0029d8fc`, `script_vm_func_002b8b78`, `camp_func_0029cee4`), and then converting `0x00332100` as a staged semantic reconstruction.

No compiler, build, or emulator run was performed in this recon pass.

## Entry, Bounds, and Neighbors

- **Callable entry:** `0x00332100` (ARM state).
- **Exact bounds:** `0x00332100..0x0033384F` (`5,968` bytes = `1,492` 32-bit words; `extracted/exefs/code.bin` file offset `0x00232100..0x0023384F`).
  - Contains ARM code and two inline literal pools: `0x00333014..0x00333044` (`13` words) and `0x0033384C` (`1` word).
- **Source state:** In `src/camp/whisper_event.cpp` (lines 27–217), `Camp_WhisperSkillTransfer` is an `__attribute__((naked))` `.word` block whose `1,492` words (`5,968` bytes) match `extracted/exefs/code.bin` at `0x00332100..0x0033384F` with `0` mismatches.
- **Neighbors (`config/functions.csv`):**
  - Preceding: `ui_func_003316d0` (`0x003316D0..0x003320FF`, `2,608` B, `matching`, `src/engine/leaf_batch46_c.cpp`).
  - Following: `engine_func_00333850` (`0x00333850..0x003338B3`, `100` B, `matching`, `src/engine/leaf_batch20_c.cpp`).

## ABI and Register / Stack Contract

- **Observed binary signature:** `extern "C" s32 Camp_WhisperSkillTransfer(void);` (or `void` from caller perspective).
  - **Arguments (`r0`, `r1`):** **Unused.** `r0` is immediately overwritten at `0x00332108` (`ldr r0, [pc, #0xf04]` loading `0x0043DA90`), and `r1` is never read prior to being overwritten.
  - **Header/stub mismatch:** `include/camp/whisper_event.h:12-25` and `src/camp/whisper_event.cpp:7-27` declare `WhisperEventWork* work, u32 confirm_choice` and check `work == nullptr` / `confirm_choice == 1`, which do not exist in `0x00332100`.
  - **Return (`r0`):**
    - Normal returns via `pop {r4, r5, r6, r7, r8, sb, sl, fp, ip, pc}` at `0x0033223C` and `0x00333810` (returning `r0` from `camp_func_002b8ccc()`, `g_CampWork` pointer, `0`/`1`, or `camp_func_0029d924()`).
    - Tail-call exits via `pop {r4..r12, lr}; b <target>` at `0x00332210` (`script_vm_func_002b8b78(0x9E)`), `0x00333614` (`camp_func_0029e260`), and `0x00333724` (`script_vm_func_0029ccf8`).
    - The sole caller (`Camp_SubModeProcess` at `0x0032D260`) ignores the return value.
- **Prologue & stack frame:**
  - `0x00332100`: `push {r4, r5, r6, r7, r8, sb, sl, fp, ip, lr}` (`40` bytes saved).
  - `0x00332104`: `sub sp, sp, #0x610` (`1,552`-byte local stack frame).
  - Stack slots accessed directly: `[sp, #0]`, `[sp, #4]`, `[sp, #8]`, plus a large stack buffer at `sp` passed to `camp_func_00257c84`, `camp_func_0029db94`, and `camp_func_0029c784` (with `s16`/`u16` read at `[sp, #0x46]`).
- **Instruction set constraints:**
  - `0` VFP instructions.
  - `0` indirect branches (`bx`, `blx`, `mov pc`, `ldr pc`).

## Control Flow and Memory / Struct Effects

1. **Global workspace & pre-check (`0x00332108..0x0033223C`):**
   - Loads `r4 = g_CampWork` (`*(void**)0x0043DA90`).
   - Steps UI widget at `g_CampWork + 0xD64` via `ui_func_002bf9f0`.
   - Evaluates `camp_func_0028f914()`, `script_vm_func_002c0ba8` (flags `0x418`, `0x453`, `0x425`), `func_00223fa0()`, `camp_func_002b8ccc()`, and `camp_func_00222a38()`.
   - If `camp_func_00222a38() == 0`, transitions `g_CampWork` to sub-mode `0x2A` (`+0x24 = +0x18`, `+0x18 = 0x2A`, `+0x20 = 0`, `+0x14 = 0`) and returns.
   - If early-exit condition is met, either returns (when `camp_func_002b8ccc()` is `0x9A`, `0x9B`, or `0x9E`) or tail-calls `script_vm_func_002b8b78(0x9E)` at `0x00332210`.
2. **Input, tab/page, and grid dispatch (`0x00332240..0x00333848`):**
   - Queries `r5 = camp_func_002b9094()` and `r6 = camp_func_002b90a8()`, steps UI elements at `g_CampWork + 0xE02`, `+0xE04`, `+0xE06` via `ui_func_0029d8fc`.
   - Handles `r5 == 6` (`0x0033231C..0x003326EC`, scanning `g_CampWork + 0xDF0 + i*2` and checking story/event flags `0x520`, `0x521`, `0x526`, `0x527`, `0x215`), `r5 == 1 || r5 == 2` (`0x003326F0..0x0033283C`), and general menu/slot navigation (`0x00332840..0x00333848`).
   - Uses `engine_func_002994b4(x, y)` over a `15 x 10` (`0..14`, `0..9`) grid and updates `g_CampWork` cursor/selection fields (`+0x98`, `+0x99`, `+0x9A`, `+0x9B[page]`, `+0xAB`, `+0xAC`, `+0xAD`).
   - Steps `0x8C`-byte slot structs at `g_CampWork + 0x648`, `+0x878`, and `+0x904 + i*0x8C` (`i = 0..7`) via `camp_func_002bdac0`.
   - Transitions `g_CampWork` sub-mode (`+0x24 = +0x18`, `+0x1C = 0`, `+0x14 = 0`, `+0x18` / `+0x20`) to modes `3`, `7`, `0x1E`, `0x20`, `0x2A`, `0x30`, or executes the selection action at `0x00333790..0x00333848` using `camp_func_00257c84(sp, *(s8*)(r4 + 0xAD), *(s8*)(r4 + 0xAC))`.
3. **Observed `g_CampWork` (`r4`, `0x0043DA90`) offsets:**
   - `+0x0014` (w), `+0x0018` (r/w), `+0x001C` (w), `+0x0020` (r), `+0x0024` (w), `+0x0034` (party/stock block), `+0x0098..+0x009A` (u8/s8 r/w), `+0x009B` (byte table), `+0x00AB..+0x00AD` (u8/s8 r/w), `+0x0648` (`0x8C` slot), `+0x0878` (`0x8C` slot), `+0x0904 + i*0x8C` (`8` x `0x8C` slots), `+0x0D64` (UI widget), `+0x0DF0 + i*2` (`s16` table), `+0x0E02/+0x0E04/+0x0E06/+0x0E22/+0x0E28` (UI elements), `+0x25BC` (u8 r/w).
4. **Literal pool constants:**
   - `0x0043DA90` (`g_CampWork` pointer), `0x000025BC` (`g_CampWork` byte offset), `0x323232FF` & `0xA11923FF` (RGBA colors), `0x0100016C..0x0100016E` (SE IDs), and flag IDs `0x215`, `0x418`, `0x425`, `0x453`, `0x521`, `0x526`, `0x527`.

## Callers and Callees

- **Direct Callers (`extracted/exefs/code.bin` scan):**
  - `1` `BL` caller: `0x0032D260` inside `Camp_SubModeProcess` (`0x0032CB08`, `matching`, Case `0x06` at `0x0032D25C`).
  - `0` external `B` callers, `0` pointer references.
- **External Callees (`71` unique targets: `56` `matching`, `15` `non_matching`, `0` unknown):**
  - All `3` tail-call `B` targets (`script_vm_func_002b8b78` at `0x00332210`, `camp_func_0029e260` at `0x00333614`, `script_vm_func_0029ccf8` at `0x00333724`) are also called via `BL`.
  - Highest-frequency `BL` callees:
    - `script_vm_func_002c0ba8` (`0x002C0BA8`, `matching`) — `30` calls
    - `engine_func_002994b4` (`0x002994B4`, `non_matching`) — `12` calls
    - `engine_func_0029eba8` (`0x0029EBA8`, `matching`) — `10` calls
    - `camp_func_00292ae8` (`0x00292AE8`, `matching`) — `10` calls
    - `camp_func_002bdac0` (`0x002BDAC0`, `non_matching`) — `9` calls
    - `camp_func_002c1830` (`0x002C1830`, `non_matching`) — `8` calls
    - `ui_func_0029d8fc` (`0x0029D8FC`, `non_matching`) — `7` calls
    - `camp_func_002b8ccc` (`0x002B8CCC`, `matching`) — `6` calls
    - `engine_func_0029ebf8` (`0x0029EBF8`, `matching`) — `6` calls
    - `engine_func_00299558` (`0x00299558`, `matching`) — `6` calls
  - Remaining `non_matching` callees (`11`): `script_vm_func_002b8b78` (`6x` total), `camp_func_0029cee4` (`4x`), `camp_func_0029933c` (`2x`), `script_vm_func_0029ccf8` (`2x` total), `func_00223fa0` (`1x`), `camp_func_00269f34` (`1x`), `engine_func_00299b9c` (`1x`), `camp_func_0029dcd4` (`1x`), `camp_func_0029e19c` (`1x`), `camp_func_0029f278` (`1x`), `ui_func_002bf9f0` (`1x`).
