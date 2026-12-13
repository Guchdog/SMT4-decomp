# H18 UI Extras Contract Recon

Ground-truth disassembly and contract recovery for the 9 remaining `__attribute__((naked))` functions in `src/ui/battle_hud.cpp`, `src/ui/debug_hud.cpp`, `src/ui/mikado_ui.cpp`, `src/ui/minimap.cpp`, `src/ui/quest_ui.cpp`, and `src/ui/result.cpp` against `extracted/exefs/code.bin` (base `0x00100000`, ARMv6K / ARM-state, AAPCS hard-float `-mfloat-abi=hard`) and `config/functions.csv`.

> **Skipped battle files**: All 7 `__attribute__((naked))` functions in `src/battle/battle_ailment.cpp` (`0x0021C598`), `src/battle/battle_scout.cpp` (`0x003C6714`), `src/battle/battle_extras.cpp` (`0x00117CA4`, `0x00249FAC`, `0x0033EADC`, `0x00348548`), and `src/battle/btl_target_select.cpp` (`0x002E08D4`) already have `experiments/semantic_equivalence/h18_<addr>_candidate.cpp` and existing contract docs (`h18-btl-statuseffectcalc-contract.md`, `h18-battle-scout-contract.md`, `h18-battle-extras-contract.md`, `h18-btl-target-select-contract.md`).

---

## Summary Table

| Symbol | Source File | VA Span (excl.) | `code.bin` Offset | Size | True ABI Signature | Callers / Refs | Readiness |
|---|---|---|---|---|---|---|---|
| `Ui_BattleActionEffectOverlay` | `battle_hud.cpp` | `[0x003EC954, 0x003EC9E8)` | `0x2EC954` | 148 B | `void Ui_BattleActionEffectOverlay()` (ignores `r0,r1`) | 0 direct (`.init_array` static init) | **Ready (trivial)**: 4 global zero/flag inits + `ui_func_002c3b00` + tail `__aeabi_atexit` (`0x00225E4C`) |
| `Ui_BattleMessageWindow` | `battle_hud.cpp` | `[0x003F34F8, 0x003F36B0)` | `0x2F34F8` | 440 B | `void Ui_BattleMessageWindow()` (ignores `r0,r1`) | 0 direct (`.init_array` static init) | **Ready (easy)**: `ui_func_002c5f58`, 3 `0x38`-byte global objects (`vtable 0x00420B9C`, `0x002A4E50`, `0x002C3B00`), tail `0x00225E4C` |
| `Result_DrawUp` | `result.cpp` | `[0x001A15B0, 0x001A1954)` | `0x0A15B0` | 932 B | `s32 Result_DrawUp()` (ignores `r0`; returns `0`) | Task ptr ref at `0x0029BD8C` (`Result_Init`) | **Ready (medium)**: small draw-up callback, 11 callees + 7 indirect `blx` |
| `Ui_MikadoCastleScene` | `mikado_ui.cpp` | `[0x001EEEA0, 0x001F0454)` | `0x0EEEA0` | 5556 B | `void Ui_MikadoCastleScene(void* a0, void* a1, s32 flag)` (**3 args**, decl has 2) | 1 `bl` (`0x001ADFF0` in `ui_func_001adc98`) | **Needs ABI fix + full recon**: 30 callees + 8 indirect `blx`; no draft |
| `Ui_QuestCenterListRender` | `quest_ui.cpp` | `[0x0021243C, 0x00213AF8)` | `0x11243C` | 5820 B | `s32 Ui_QuestCenterListRender()` (ignores `r0,r1`; returns `0`) | Task ptr ref at `0x0028BE58` | **Needs full recon**: 28 callees + 8 indirect `blx`; `#if 0` is comment-only stub |
| `Ui_BattleCommandMenu` | `battle_hud.cpp` | `[0x0025D3FC, 0x0025F09C)` | `0x15D3FC` | 7328 B | `void Ui_BattleCommandMenu(BattleCommandWork* work)` (1 arg; `r1` unused) | 4 `bl` in `ui_func_001e0618` (`0x001E07CC`, `0x001E0818`, `0x001E0864`, `0x001E08BC`) | **Needs full recon**: 40 callees + 2 indirect `blx`; no draft |
| `Ui_DebugStatsRender` | `debug_hud.cpp` | `[0x001B1A90, 0x001B3B30)` | `0x0B1A90` | 8352 B | `void Ui_DebugStatsRender(DebugStatsWork* work, void* display_ctx)` | 0 direct / 0 ptr refs (dead/debug) | **Ready for offline recon (draft bug)**: 6 callees + 1 indirect `blx`, 1501 insns + 2.3 KB debug strings; `#if 0` inverts bit-0 guard |
| `Ui_MiniMapRender` | `minimap.cpp` | `[0x0025F8F0, 0x002623EC)` | `0x15F8F0` | 11004 B | `void Ui_MiniMapRender(UiMiniMapWork* work, s32 a1, s32 a2, s32 a3)` (**4+ args**, decl has 2) | 17 `bl` in `ui_func_001e0618` (`0x001E079C`..`0x001E0C30`) | **Needs ABI fix + full recon**: 42 callees + 40 indirect `blx`; `#if 0` is comment-only |
| `Result_Calc` | `result.cpp` | `[0x0018BFEC, 0x0018F178)` | `0x08BFEC` | 12684 B | `s32 Result_Calc()` (ignores `r0`; returns `0`) | Task ptr ref at `0x0029BD84` (`Result_Init`) | **Large / late**: 20-case switch (`0x0018C034`), 137 callees (`qsort` Thumb + 136 ARM); `#if 0` is comment-only |

---

## 1. `Ui_BattleActionEffectOverlay` (`0x003EC954`)

- **Span**: `[0x003EC954, 0x003EC9E8)` (`code.bin` `0x2EC954`, 148 B = 28 insns + 9 literal words at `0x003EC9C4..0x003EC9E4`).
- **ABI**: `void Ui_BattleActionEffectOverlay()`. Frame: `push {r4, r5, r6, lr}`, `pop {r4, r5, r6, lr}`, tail `b #0x225e4c`. Current `battle_hud.cpp` declaration `(BattleActionOverlayWork*, void*)` has dummy unused args.
- **Callers**: None in `.text` (C++ static initializer).
- **Callees**: `ui_func_002c3b00` (`0x002C3B00`), tail-call `0x00225E4C` (`__aeabi_atexit(obj, dtor, dso_handle)`).
- **Behavior & Memory Effects**:
  1. Zeroes `*0x004E9BA8` (`u32`) and calls `ui_func_002c3b00(0x004E9BA8)`.
  2. Zeroes `*0x00471B94` (`u32`).
  3. Zeroes `*0x00471B9C` (`u32`) and sets `*(u8*)0x00471BA0 = 1`.
  4. Zeroes `*0x00471B98` (`u32`) and tail-calls `0x00225E4C(0x00471B98, 0x00360474, 0x00100000)`. (Prior `0x003EC96C..0x003EC988` / `0x003EC9A4..0x003EC9B8` load `r1`/`r2` for `0x003576B8`/`0x00357964`/`0x00357938` with `0x00100000` in dead/no-op slots.)
- **Readiness**: **Ready (trivial)**.

---

## 2. `Ui_BattleMessageWindow` (`0x003F34F8`)

- **Span**: `[0x003F34F8, 0x003F36B0)` (`code.bin` `0x2F34F8`, 440 B = 98 insns + 12 literal words at `0x003F3680..0x003F36AC`).
- **ABI**: `void Ui_BattleMessageWindow()`. Frame: `push {r4-r8, lr}; sub sp, sp, #8`, `add sp, sp, #8; pop {r4-r8, lr}`, tail `b #0x225e4c`. Current declaration `(BattleMessageWork*, void*)` has dummy unused args.
- **Callers**: None in `.text` (C++ static initializer).
- **Callees**: `ui_func_002c5f58` (`0x002C5F58`, Thumb `blx`), `ui_func_002c3b00` (`0x002C3B00`), `ui_func_002a4e50` (`0x002A4E50`), tail-call `0x00225E4C`.
- **Behavior & Memory Effects**:
  1. Calls `ui_func_002c5f58(0x004D43E0, "", 0x10, 0x20)`.
  2. Zeroes `*0x0044E660` (`u32`) and `*0x004D43D0` (`u32`), calls `ui_func_002c3b00(0x004D43D0)`.
  3. Initializes three `0x38`-byte global objects at `0x004D431C` (`0x004D43D0 - 0xB4`), `0x004D4358` (`+0x3C`), and `0x004D4394`: zeroes fields `+0x04..+0x14`, `+0x24`, `+0x30`, `+0x34`, sets `+0x38 = -1`, sets vtable `[0] = 0x00420B9C`, calls `ui_func_002a4e50(obj, count, 0, stride, 4, 0)` (count=`0x10`/`8`/`8`, stride=`0x100`/`0x100`/`0x80`), calls `ui_func_002c3b00(obj + 0x30)`.
  4. Tail-calls `0x00225E4C(0x004D4394, 0x004308C0, 0x00100000)`.
- **Readiness**: **Ready (easy)**.

---

## 3. `Result_DrawUp` (`0x001A15B0`)

- **Span**: `[0x001A15B0, 0x001A1954)` (`code.bin` `0x0A15B0`, 932 B; 4 trailing literal words `0x001A1944..0x001A1950`: `0x0044DC20` `&g_ResultManager`, `0x0044EA00` `g_AsdGpuState`, `0x00003534`, `1.0f`).
- **ABI**: `s32 Result_DrawUp()` (`r0` incoming `task_ctx` is unused; returns `0` in `r0` at `0x001A193C` and via early-exit path `0x001A1810..0x001A1818`). Frame: `push {r4-fp, lr}; sub sp, sp, #0xC`.
- **Callers**: Registered as task callback for `"Result DrawUpLeft"` (`tag 0x80`) and `"Result DrawUpRight"` (`tag 0xDE`) in `Result_Init` (`0x0029BD8C`).
- **Callees (11 + 7 indirect `blx`)**: `script_vm_func_00296cbc`, `ui_func_002c3ba8`, `ui_func_002c5f7c`, `battle_func_002c5fa4`, `ui_func_002bf460`, `ui_func_002bf710`, `ui_func_002bef7c`, `shop_func_002bef70`, `Ui_ShopInventoryCatalog` (`0x003B35A8`), `ui_func_002c1b64`, `ui_func_002c1abc`.
- **Behavior & Memory Effects**: Reads `g_ResultManager.work` (`0x0044DC20`), guards with `script_vm_func_00296cbc(work)`, configures GPU viewport/render modes on `g_AsdGpuState` (`0x0044EA00`), draws upper-screen result UI elements and `work + 0x3534` catalog, clears `work->field_18`, and flushes display list.
- **Readiness**: **Ready (medium)**.

---

## 4. `Ui_MikadoCastleScene` (`0x001EEEA0`)

- **Span**: `[0x001EEEA0, 0x001F0454)` (`code.bin` `0x0EEEA0`, 5556 B; 1363 reachable ARM insns + 20 inline literal pool entries including `0x001F0424..0x001F0430`, epilogue at `0x001F0444..0x001F0450`).
- **ABI**: **`void Ui_MikadoCastleScene(void* arg0, void* arg1, s32 flag)`** — **3 arguments** (`push {r0, r1, r2, r4-fp, lr}; vpush {d8}; sub sp, sp, #0xA8`; reads `[sp, #0xB0]` = `r1` and `[sp, #0xB4]` = `r2`, passes `r0` to `func_00262a44`). Current declaration in `mikado_ui.cpp` has only 2 args.
- **Callers**: 1 `bl` at `0x001ADFF0` in `ui_func_001adc98` (`r0 = ui_func_002bef7c(r4 + 0x1C8)`, `r1 = shop_func_002bef70(r4 + 0x1C8)`, `r2 = flag (0/1)`).
- **Callees (30 + 8 indirect `blx`)**: `func_00262a44`, `camp_func_00258308`, `camp_func_002883bc`, `camp_func_00290c38`, `func_0029a418`, `camp_func_0029d8e4`, `ui_func_0029d8fc`, `camp_func_0029e080`, `camp_func_0029e990`, `camp_func_0029f248`, `camp_func_0029f260`, `camp_func_002a8a08`, `camp_func_002b0824`, `ui_func_002b6a98`, `engine_func_002b7118`, `camp_func_002b9364`, `script_vm_func_002bd020`, `camp_func_002bd258`, `engine_func_002be16c`, `func_002be4dc`, `ui_func_002be77c`, `ui_func_002be7fc`, `script_vm_func_002bef14`, `shop_func_002bef70`, `ui_func_002bef7c`, `ui_func_002bf460`, `func_002bf558`, `camp_func_002bf6d0`, `ui_func_002bf710`, `battle_func_002c5fa4`.
- **Readiness**: **Needs ABI fix (`3` args) + full disassembly recon** (only prefix `func_00262a44` check is decompiled).

---

## 5. `Ui_QuestCenterListRender` (`0x0021243C`)

- **Span**: `[0x0021243C, 0x00213AF8)` (`code.bin` `0x11243C`, 5820 B; 2 epilogues at `0x002124D4` and `0x00213ACC`, trailing literal pool `0x00213AE0..0x00213AF4`).
- **ABI**: `s32 Ui_QuestCenterListRender()` — overwrites `r0` at entry (`ldr r0, [pc, #0x3BC]` -> `0x0044DC20`? manager global) without reading incoming `r0`/`r1`; returns `0` in `r0` at both epilogues. Frame: `push {r4-fp, lr}; vpush {d8, d9}; sub sp, sp, #0x114`.
- **Callers**: Task ptr ref at `0x0028BE58`.
- **Callees (28 + 8 indirect `blx`)**: `func_001c35b8`, `ui_func_002513bc`, `ui_func_00251504`, `ui_func_0025165c`, `ui_func_00251fd8`, `func_002523c0`, `func_0029a504`, `ui_func_0029d8fc`, `engine_func_0029eba8`, `camp_func_0029f248`, `camp_func_002a8a08`, `engine_func_002be16c`, `func_002be4dc`, `ui_func_002be7fc`, `script_vm_func_002bef14`, `shop_func_002bef70`, `ui_func_002bef7c`, `ui_func_002bf460`, `func_002bf558`, `camp_func_002bf6d0`, `ui_func_002bf710`, `ui_func_002c0b1c`, `ui_func_002c1abc`, `ui_func_002c1b64`, `ui_func_002c1d3c`, `ui_func_002c3ba8`, `ui_func_002c5f7c`, `battle_func_002c5fa4`.
- **Behavior & Draft**: Checks `work->field_1c` (`0x17`, `0x0B`, `0x0D`), `field_18 == 4`, `field_24 == 8`, and renders quest list entries. `#if 0` in `quest_ui.cpp` is a comment-only stub.
- **Readiness**: **Needs full recon** (and return type `s32` / 0-arg signature check).

---

## 6. `Ui_BattleCommandMenu` (`0x0025D3FC`)

- **Span**: `[0x0025D3FC, 0x0025F09C)` (`code.bin` `0x15D3FC`, 7328 B; 1806 reachable ARM insns + 10 pool entries, embedded strings `"333?%s"`, `"Attack"`, single epilogue at `0x0025F088..0x0025F090`).
- **ABI**: `void Ui_BattleCommandMenu(BattleCommandWork* work)` (`r0` saved to `fp`; `r1` is not passed by callers and unused). Frame: `push {r4-fp, lr}; vpush {d8, d9}; sub sp, sp, #0x9C`.
- **Callers**: 4 `bl` sites in `ui_func_001e0618` (`0x001E07CC`, `0x001E0818`, `0x001E0864`, `0x001E08BC`), all passing only `r0 = r5`.
- **Callees (40 + 2 indirect `blx`)**: `battle_func_0023de14`, `camp_func_0024504c`, `camp_func_0025cdf8`, `func_0025ce3c`, `script_vm_func_0025ce6c/8c/c4`, `camp_func_0028d27c/4f0/58c/fde4/90c38`, `battle_func_002931cc`, `ui_func_00293c98`, `camp_func_00297f40`, `func_0029a418`, `battle_func_0029abc0/ac70`, `camp_func_0029d8e4`, `ui_func_0029d8fc`, `camp_func_0029f0f4/248/260`, `camp_func_002a89e4/a08`, `camp_func_002b6f74`, `func_002b70f0`, `camp_func_002b9364`, `engine_func_002bcff0`, `engine_func_002be16c`, `script_vm_func_002be548`, `ui_func_002be77c/7fc`, `script_vm_func_002be828`, `shop_func_002bef70`, `ui_func_002bef7c`, `ui_func_002bf460`, `camp_func_002bf6d0`, `ui_func_002bf710`, `script_vm_func_002c0ba8`.
- **Readiness**: **Needs full recon** (no draft).

---

## 7. `Ui_DebugStatsRender` (`0x001B1A90`)

- **Span**: `[0x001B1A90, 0x001B3B30)` (`code.bin` `0x0B1A90`, 8352 B; 1501 reachable ARM insns = 6004 B, plus ~2348 B of inline literal pools and 126 debug format strings such as `%-7s:%-d`, `%-7s:OPQ`, `%-7s:SEMI`, `%-7s:ADD`, `%-7s:SUB_1`, `%-7s:NORMAL`, `%-7s:WARP`). Single epilogue at `0x001B2458..0x001B2460`.
- **ABI**: `void Ui_DebugStatsRender(DebugStatsWork* work, void* display_ctx)` (`r0` -> `r6`; `r1` checked via `cmpne r1, #0` at `0x001B1AC0`). Frame: `push {r4-r8, sb, lr}; vpush {d8-d10}; sub sp, sp, #0x6C`.
- **Callers**: 0 `bl`/`b` callers, 0 pointer refs (unreferenced debug inspector).
- **Callees (6 + 1 indirect `blx` at `0x001B1AD4`)**: `ui_func_00282944`, `ui_func_002829f0`, `ui_func_002be7fc`, `engine_func_002c34a4`, `ui_func_002c615c`, `ui_func_002c6c10`.
- **Draft Discrepancy**: `#if 0` in `debug_hud.cpp:2103` checks `(work->display_flags & 1) == 0` to return, which is **inverted** vs `0x001B1AA0..0x001B1AA8` (`tst r0, #1; bne #0x1b2458` returns when bit 0 is **set**). Also renders GPU/material/render-state debug text rather than FPS/VRAM stats.
- **Readiness**: **Ready for offline recon** (only 6 callees, self-contained debug print formatting).

---

## 8. `Ui_MiniMapRender` (`0x0025F8F0`)

- **Span**: `[0x0025F8F0, 0x002623EC)` (`code.bin` `0x15F8F0`, 11004 B; 2710 reachable ARM insns + 39 pool entries, single epilogue at `0x002620BC..0x002620C8`).
- **ABI**: **`void Ui_MiniMapRender(UiMiniMapWork* work, s32 a1, s32 a2, s32 a3)`** — **4+ args** (`push {r0, r1, r2, r3, r4-fp, lr}; vpush {d8-d10}; sub sp, sp, #0xE4`). `r0` -> `fp`; `r1` read via `[sp, #0x100]`; `r2` read via `[sp, #0x104]` (overwritten with `1` if `*(u8*)(work + 0x3084) != 0`); `r3` read directly at `0x0025F920` (`lsl r0, r3, #3`). Callers also store a 5th arg (`0`) at `[sp]` (`[sp, #0x130]` inside callee, unread). Current `minimap.cpp` declaration `(UiMiniMapWork*, void*)` is missing `a2, a3`.
- **Callers**: 17 `bl` sites in `ui_func_001e0618` (`0x001E079C`..`0x001E0C30`).
- **Callees (42 + 40 indirect `blx`)**: Map/GPU/sprite helpers (`func_00257890`, `func_00262664`, `func_00269e54`, `ui_func_0026e910`, `battle_func_0028de4c`, `ui_func_002b740c`, `battle_func_002c5fa4`, etc.).
- **Readiness**: **Needs ABI fix (`4` args) + full recon** (`#if 0` is comment-only).

---

## 9. `Result_Calc` (`0x0018BFEC`)

- **Span**: `[0x0018BFEC, 0x0018F178)` (`code.bin` `0x08BFEC`, 12684 B; 20-case switch at `0x0018C034`, embedded `"battle/DevilMsg/%s.mbm"` at `0x0018DC60`, single epilogue at `0x0018F140..0x0018F14C`).
- **ABI**: `s32 Result_Calc()` — overwrites `r0` at entry (`ldr r0, [pc, #0xF10]`) without reading incoming `r0`; returns `0` in `r0` (`0x0018C000`, `0x0018F144`). Frame: `push {r4-fp, lr}; sub sp, sp, #0x7C`.
- **Callers**: Registered as `"Result CALC"` (`tag 2`) in `Result_Init` (`0x0029BD84`).
- **Callees (137)**: `qsort` (`0x002B7F0A` Thumb) + 136 ARM functions (`StatusDown_*`, `Tbb_*`, `btlTalkBustUp_func_002959c4`, `Ui_StatusScreenSkills`, `scrScriptProcess_func_002972f8`, etc.).
- **Readiness**: **Large / late** (`#if 0` is comment-only).
