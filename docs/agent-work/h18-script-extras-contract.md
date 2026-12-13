# H18 Contract: `src/script/` Remaining Naked Functions (`script_exec.cpp`, `script_runtime.cpp`, `script_vm.cpp`, `script_vm_extras.cpp`, `script_extras.cpp`)

**Status:** Recon complete (verified against `extracted/exefs/code.bin` at image base `0x00100000` and `config/functions.csv`). None of the 23 remaining `__attribute__((naked))` functions have existing `experiments/semantic_equivalence/h18_<addr>_candidate.cpp` files.

---

## 1. Summary Table

### Ready for C++ Reconstruction (`src/script/script_extras.cpp` — 8 functions)

All 8 functions in `src/script/script_extras.cpp` already have detailed `*_Decompiled` implementations in `script_extras.cpp` and `static_assert`-verified struct layouts in `include/script/script_extras.h`:

| Symbol | Address Span | Size | `code.bin` Off | Callers / Refs | Callees (`M`/`NM`) | Readiness |
|---|---|---|---|---|---|---|
| `NpcRoom_func_0026df40` | `[0x0026DF40, 0x0026E594)` | 1,620 B | `0x16DF40` | 3 `bl` (`0x001C3DA4` x2, `0x001ED5C0`) | 21 (14 M, 7 NM) | **Ready** (`_Decompiled` present, 0 VFP, 0 JT) |
| `UIQuest_func_0026a02c` | `[0x0026A02C, 0x0026A5B0)` | 1,412 B | `0x16A02C` | 10 `bl` | 25 (18 M, 7 NM) | **Ready** (`_Decompiled` present, 3 VFP, 0 JT) |
| `qcUtility_func_003816e4` | `[0x003816E4, 0x00381AD8)` | 1,012 B | `0x2816E4` | 2 `bl` (`0x003816A0`, `0x00381B68`) | 11 (10 M, 1 NM) | **Ready** (`_Decompiled` present, 0 VFP, 5 args) |
| `scrScriptProcess_func_002972f8` | `[0x002972F8, 0x00297674)` | 892 B | `0x1972F8` | 68 `bl` | 2 (1 M, 1 NM) | **Ready** (`_Decompiled` present, 1 JT, high fan-in) |
| `qcMain_func_001a969c` | `[0x001A969C, 0x001A9920)` | 644 B | `0x0A969C` | 2 `bl` + 1 ptr (`0x00446EC0`) | 6 (6 M, 0 NM) | **Ready** (`_Decompiled` present, 0 VFP, all M) |
| `eventCommand_func_0025955c` | `[0x0025955C, 0x00259760)` | 516 B | `0x15955C` | 5 `bl` | 3 (3 M, 0 NM) | **Ready** (`_Decompiled` present, 16 VFP, all M) |
| `EventEffect_func_0030a4fc` | `[0x0030A4FC, 0x0030A6F4)` | 504 B | `0x20A4FC` | 1 `bl` (`0x0020087C`) | 7 (5 M, 2 NM) | **Ready** (`_Decompiled` present, 2 VFP) |
| `clearSave_func_001e1118` | `[0x001E1118, 0x001E1300)` | 488 B | `0x0E1118` | 1 ptr (`0x00446EFC`) | 12 (9 M, 3 NM) | **Ready** (`_Decompiled` present, 0 VFP) |

### Ready with Draft Fixes (`src/script/script_vm.cpp` — 2 small init functions)

| Symbol | Address Span | Size | `code.bin` Off | Callers / Refs | Callees (`M`/`NM`) | Readiness |
|---|---|---|---|---|---|---|
| `nameMain_Init` | `[0x001D374C, 0x001D38E4)` | 408 B | `0x0D374C` | 1 `bl` (`0x002CDB6C`) + 1 ptr (`0x00446E84`) | 5 (5 M, 0 NM) | **Ready after draft fix** (`_Decompiled` has wrong `arg1`/zeroing/callbacks) |
| `onesRoom_Init` | `[0x001D38FC, 0x001D3A84)` | 392 B | `0x0D38FC` | 1 ptr (`0x00446EF0`) | 10 (5 M, 5 NM) | **Ready after draft rewrite** (`_Decompiled` omits `.bf`/`.mbm` load & uses wrong alloc) |

### Deferred / Large VM & Runtime Functions (13 functions)

| File | Symbol | Address Span | Size | `code.bin` Off | Callers / Refs | Callees (`M`/`NM`/`Unk`) | Blockers / Notes |
|---|---|---|---|---|---|---|---|
| `script_vm_extras.cpp` | `script_vm_func_002c8c90` | `[0x002C8C90, 0x002C9AD8)` | 3,656 B | `0x1C8C90` | 1 `b` (`0x002716CC`) | 21 (15 M, 6 NM) | 111 VFP, `0x294` frame, tail-called from `FlowScript_OpcodeEvaluator` |
| `script_vm_extras.cpp` | `script_vm_func_0039d8b8` | `[0x0039D8B8, 0x0039E788)` | 3,792 B | `0x29D8B8` | 1 `bl` (`0x002316A0`) | 13 (10 M, 2 NM, 1 U) | 131 VFP, 1 unknown callee |
| `script_vm_extras.cpp` | `script_vm_func_00399f28` | `[0x00399F28, 0x0039AE80)` | 3,928 B | `0x299F28` | 1 `bl` (`0x0039F238`) | 20 (14 M, 6 NM) | 235 VFP, `d8-d15` saved |
| `script_vm_extras.cpp` | `script_vm_func_00276cac` | `[0x00276CAC, 0x00277DCC)` | 4,384 B | `0x176CAC` | 13 `bl` + 1 `b` | 16 (12 M, 4 NM) | 295 VFP, 2 JT, `ScriptCameraWork` state machine |
| `script_vm.cpp` | `FlowScript_MessageWindowHook` | `[0x00307978, 0x00308C58)` | 4,832 B | `0x207978` | 7 `bl` + 1 `b` | 15 (14 M, 1 NM) | 287 VFP, 1 JT, fallthrough-chained subfunc `0x003085D0` |
| `script_vm.cpp` | `FlowScript_BranchCondition` | `[0x001FC644, 0x001FD950)` | 4,876 B | `0x0FC644` | 1 `bl` (`0x001B55F0`) | 80 (67 M, 13 NM) | 4 JT, 15 tail-call `b` exits, `script_vm.h` signature mismatch |
| `script_vm.cpp` | `FlowScript_EventVmExecute` | `[0x001955BC, 0x00196C70)` | 5,812 B | `0x0955BC` | 1 ptr (`0x0026A464`) | 44 (27 M, 17 NM) | 1 JT, `script_vm.h` signature mismatch (`r0` unused) |
| `script_vm.cpp` | `FlowScript_OpcodeEvaluator` | `[0x0027154C, 0x002735C8)` | 8,316 B | `0x17154C` | 6 `bl` + 1 `b` | 35 (27 M, 8 NM) | 347 VFP, 7 JT, 15 tail-call `b` exits, `r0` unused |
| `script_runtime.cpp` | `FlowScript_ProcessFlagBank` | `[0x001E5D84, 0x001E8390)` | 9,740 B | `0x0E5D84` | 2 `bl` | 16 (10 M, 6 NM) | 645 VFP, 5 JT, `script_runtime.h` 3-arg mismatch (only 1 arg) |
| `script_runtime.cpp` | `FlowScript_InitRuntimeMemory` | `[0x00277F9C, 0x0027AF3C)` | 12,192 B | `0x177F9C` | 5 `bl` + 1 `b` | 17 (16 M, 1 NM) | 724 VFP, `0xdc` frame |
| `script_exec.cpp` | `FlowScript_EvalStateControl` | `[0x001C3ED4, 0x001C87B8)` | 18,660 B | `0x0C3ED4` | 1 ptr (`0x0028BE48`) | 132 (93 M, 39 NM) | 1 JT, `script_exec.h` signature mismatch (`r0` unused) |
| `script_vm.cpp` | `FlowScript_ExecuteOpcode` | `[0x001D3D40, 0x001D9538)` | 22,520 B | `0x0D3D40` | 1 ptr (`0x001D2DF0`) | 210 (175 M, 35 NM) | 4 JT, 3 internal subfuncs, 19 Thumb `blx` (`0x002BE7FC`) |
| `script_exec.cpp` | `FlowScript_DispatchNativeCommands` | `[0x001B7E78, 0x001C05F4)` | 34,684 B | `0x0B7E78` | 1 ptr (`0x001B45AC`) | 337 (277 M, 59 NM, 1 U) | 4 JT, 1 internal subfunc (`0x001C0304`), 16 Thumb `blx` (`0x002BE7FC`) |

---

## 2. Detailed Contracts: Ready & Near-Ready Functions

### 2.1 `src/script/script_extras.cpp` (8 Ready Functions)

All 8 functions use standard ARM AAPCS (`-mfloat-abi=hard`), have `0` indirect `blx`/`bx` calls, `0` Thumb `blx` calls, and have verified `static_assert` layouts in `include/script/script_extras.h`:

1. **`NpcRoom_func_0026df40`** (`[0x0026DF40, 0x0026E594)`, `1,620` B)
   - **ABI:** `void NpcRoom_func_0026df40(u32 room_id)` (`r0 -> r6`). Frame: `push {r4-fp, lr}; sub sp, #0x24`. Single epilogue `0x0026E56C`.
   - **Callers:** `0x001C3DB8`, `0x001C3DCC` (`script_vm_func_001c3da4`), `0x001ED648` (`script_vm_func_001ed5c0`).
   - **Memory Effects:** Allocates `0x108`-byte `NpcRoomWork` into global `0x0044D198` (`g_NpcRoomWork`), zeroes it, loads `"npc_room/npcMsg.mbm"` and `"npc_room/npc.bf"`, registers `"NpcRoom Calc"`, `"NpcRoom UDrawLeft"`, `"NpcRoom UDrawRight"`, `"NpcRoom DDraw"` tasks.
   - **Readiness:** **Ready** (`NpcRoom_func_0026df40_Decompiled` at `script_extras.cpp:113-324`).

2. **`UIQuest_func_0026a02c`** (`[0x0026A02C, 0x0026A5B0)`, `1,412` B)
   - **ABI:** `void UIQuest_func_0026a02c()` (`0` args; `r0` overwritten by `ldr r7, [0x0043DD50]`). Frame: `push {r4-r8, lr}; vpush {d8}; sub sp, #0x20`. Single epilogue `0x0026A5AC`.
   - **Callers:** `10` `bl` sites (`camp_func_001d0650` x2, `script_vm_func_00223190`, `002231fc`, `002cdd1c`, etc.).
   - **Memory Effects:** Allocates `UIQuestWork` into `0x0043DD50`, loads `"event/quest/QuestSys.mbm"` and `"event/quest/QuestScr.bf"`, registers `"UIQuest Calc"` / `"UIQuest UDrawLeft"` / `"UIQuest UDrawRight"` / `"UIQuest DDraw"` (linking `FlowScript_EventVmExecute` at `0x0026A464`).
   - **Readiness:** **Ready** (`UIQuest_func_0026a02c_Decompiled` at `script_extras.cpp:442-572`).

3. **`qcUtility_func_003816e4`** (`[0x003816E4, 0x00381AD8)`, `1,012` B)
   - **ABI:** `u32 qcUtility_func_003816e4(void* state, u32 block, void* context, u32 arg3, u32 arg4)` — 5th arg `arg4` read from `[sp, #0x44]` after `push {r0-r3, r4-fp, lr}; sub sp, #0xc`. Returns `u32` from `[sp, #4]`.
   - **Callers:** `0x003816C8` (`0x003816A0`), `0x00381B9C` (`0x00381B68`).
   - **Memory Effects:** Allocates temporary quest table buffer (`AsdMem_AllocAlign`), filters/populates up to `0x14` (`20`) quest slots in `state` (`0x50`-byte stride), frees temp buffer (`AsdMem_Free`).
   - **Readiness:** **Ready** (`qcUtility_func_003816e4_Decompiled` at `script_extras.cpp:673-847`).

4. **`scrScriptProcess_func_002972f8`** (`[0x002972F8, 0x00297674)`, `892` B)
   - **ABI:** `ScrScriptProcess* scrScriptProcess_func_002972f8(void* script, u32 arg1, u32 arg2)`. `1` jump table at `0x00297360` (`fp` switch). Returns `ScrScriptProcess*` in `r0` (`r4`).
   - **Callers:** `68` `bl` sites across `script_vm`, `Result_Calc`, `FlowScript_EventVmExecute`, `onesRoom_Init`, `clearSave_func_001e1118`, etc.
   - **Memory Effects:** Validates `"FLW0"` magic (`0x46, 0x4C, 0x57, 0x30`), allocates `0x10C`-byte `ScrScriptProcess`, parses section headers, appends to global list `0x0044DE78` (`ScrScriptProcessList`).
   - **Readiness:** **Ready** (`scrScriptProcess_func_002972f8_Decompiled` at `script_extras.cpp:925-1065`). High fan-in (`68` callers) makes it a high-value leaf target.

5. **`qcMain_func_001a969c`** (`[0x001A969C, 0x001A9920)`, `644` B)
   - **ABI:** `void qcMain_func_001a969c(const u32* args, u32 mode)` (`r0 -> r5`, `r1 -> r6`). Single epilogue `0x001A9888`.
   - **Callers:** `0x00317F70`, `0x00322D2C`, plus pointer ref `0x00446EC0`.
   - **Memory Effects:** Allocates `0x20`-byte `QcMainWork` into `QcMainState` (`0x0044DB88`), registers `"QuestCenterMainProc"`, `"QuestCenterDrawUp L"`, `"QuestCenterDrawDown"`.
   - **Readiness:** **Ready** (`qcMain_func_001a969c_Decompiled` at `script_extras.cpp:1111-1169`; all `6` callees `matching`).

6. **`eventCommand_func_0025955c`** (`[0x0025955C, 0x00259760)`, `516` B)
   - **ABI:** `void eventCommand_func_0025955c(u32 owner, s32 frames, u32 mode, f32 target_val)` — hard-float `s0 -> s16`, `r0 -> r6`, `r1 -> r5`, `r2 -> r7`. `3` epilogues (`0x0025968C`, `0x002596C8`, `0x002596E0`).
   - **Callers:** `5` `bl` sites (`0x001ED398`, `0x001ED4C0`, `0x00201368`, `0x002CD8D4`, `0x002D8890`).
   - **Memory Effects:** Lazy-allocates `0x18`-byte `EventCommandWork` at `0x0043E088`, computes fade `step` (`target_val / frames` or negated), registers `"EventMessUnderFade_Proc"` and `"EventMessUnderFade_Draw"`.
   - **Readiness:** **Ready** (`eventCommand_func_0025955c_Decompiled` at `script_extras.cpp:1207-1263`; all `3` callees `matching`).

7. **`EventEffect_func_0030a4fc`** (`[0x0030A4FC, 0x0030A6F4)`, `504` B)
   - **ABI:** `void EventEffect_func_0030a4fc()` (`0` args). Single epilogue `0x0030A660`.
   - **Callers:** `1` `bl` (`0x002008A8` in `engine_func_0020087c`).
   - **Memory Effects:** Lazy-allocates `0x1C`-byte `EventEffectWork` at `0x0043DEE8`, initializes `BlinkFadeTexture` entries (`0x0043DF00`), registers `"BlinkFade Calc"`, `"BlinkFade DrawUpLeft"`, `"BlinkFade DrawUpRight"`.
   - **Readiness:** **Ready** (`EventEffect_func_0030a4fc_Decompiled` at `script_extras.cpp:1298-1342`).

8. **`clearSave_func_001e1118`** (`[0x001E1118, 0x001E1300)`, `488` B)
   - **ABI:** `void clearSave_func_001e1118(u32 arg)` (`r0 -> r4`). Single epilogue `0x001E125C`.
   - **Callers:** `1` ptr ref (`0x00446EFC`).
   - **Memory Effects:** Allocates & zeroes `0x94`-byte `ClearSaveWork` at `0x0043DE80`, sets `flag_08` if `arg != 0`, loads `"clear_save/clearSave.bf"` and `"clear_save/clearSave.mbm"`, registers `"clearSave C"`, `"clearSave L"`, `"clearSave R"`.
   - **Readiness:** **Ready** (`clearSave_func_001e1118_Decompiled` at `script_extras.cpp:1375-1422`).

---

### 2.2 `src/script/script_vm.cpp` Small Init Functions (2 Near-Ready Functions)

1. **`nameMain_Init`** (`[0x001D374C, 0x001D38E4)`, `408` B, `code.bin` offset `0x0D374C`)
   - **ABI:** `void nameMain_Init(const s32* mode_ptr, s32 unused)` (`r0 -> r5`, `r1` unused). Frame: `push {r4-r8, lr}; sub sp, #0x10`. Single epilogue `0x001D3864`.
   - **Callers:** `0x002CDBCC` (`ui_func_002cdb6c`) + ptr ref `0x00446E84`.
   - **Callees (`5`, all `matching`):** `0x002C4B84` (`AsdMem_Alloc`), `0x002C4C00` (`AsdTask_CreateDraw`), `0x002C5978` (`AsdTask_CreateCalc`), `0x003986C0`, `0x003986C8`.
   - **Draft Discrepancies (`nameMain_Init_Decompiled` at `script_vm.cpp:14-38`):**
     - Binary checks `mode_ptr != nullptr && *mode_ptr == 1` (`0x001D37CC: ldr r1, [r5]; cmp r1, #1`), whereas `_Decompiled` checks `arg1 == 1` (ignoring `arg1` in binary).
     - Binary does **not** call `AsdMem_Zero`; it writes fields directly and passes actual task callback pointers (stored in literal pool `0x001D3868..0x001D38E0`, referencing `0x0040576C..0x004057B8` and `0x0044D180`) rather than `nullptr`.
   - **Readiness:** **Ready after minor draft fix** (all 5 callees `matching`, `0` VFP).

2. **`onesRoom_Init`** (`[0x001D38FC, 0x001D3A84)`, `392` B, `code.bin` offset `0x0D38FC`)
   - **ABI:** `void onesRoom_Init(void* arg0, s32 unused)` (`r0 -> r5`, `r1` unused). Frame: `push {r4-r7, lr}; sub sp, #0xc`. Single epilogue `0x001D3A04`.
   - **Callers:** `1` ptr ref (`0x00446EF0`).
   - **Callees (`10`: `5` `matching`, `5` `non_matching`):** `0x002C54F0` (`AsdMem_AllocAlign`), `0x00282E6C`, `0x00289AE8`, `0x00289B4C`, `0x0028D974` (`ButtonHelp_Init`), `0x002971E4`, `0x002972F8` (`scrScriptProcess_func_002972f8`), `0x002B8B78`, `0x002C5978`, `0x002C5E2C`.
   - **Draft Discrepancies (`onesRoom_Init_Decompiled` at `script_vm.cpp:75-91`):**
     - `_Decompiled` is a minimal stub: uses `AsdMem_Alloc` + `AsdMem_Zero` instead of `0x002C54F0` (`AsdMem_AllocAlign`, `0x14` bytes), ignores `arg0`, and omits loading `"ones_room/onesRoom.bf"` / `"ones_room/onesRoom.mbm"` and setting `work+0x108`.
   - **Readiness:** **Ready after draft rewrite** (`0` VFP, `392` B).

---

## 3. Detailed Notes: Deferred Large VM & Runtime Functions (13 Functions)

1. **`script_vm_extras.cpp` (`4` functions, `3,656`–`4,384` B):**
   - `script_vm_func_002c8c90` (`0x002C8C90`, `3,656` B): `0` args (`r0` overwritten by `mov r0, sp`), `0x294` frame, `111` VFP insns, tail-called (`b`) from `FlowScript_OpcodeEvaluator` (`0x002716CC`).
   - `script_vm_func_0039d8b8` (`0x0039D8B8`, `3,792` B): `(WorldMapWork*, s32)`, `131` VFP insns, `1` unknown callee.
   - `script_vm_func_00399f28` (`0x00399F28`, `3,928` B): `(WorldMapWork*)` (`r0` read from `[sp, #0xd8]`), `235` VFP insns (`d8-d15`).
   - `script_vm_func_00276cac` (`0x00276CAC`, `4,384` B): `0` args (`r0` overwritten by `bl 0x002C2B1C`), `295` VFP insns, `2` jump tables (`0x0027723C`, `0x002778C4`), `13` `bl` + `1` `b` callers (`ScriptCameraWork` in `script_vm_extras.h`).

2. **`script_vm.cpp` (`5` large functions, `4,832`–`22,520` B):**
   - `FlowScript_MessageWindowHook` (`0x00307978`, `4,832` B): `0` args (`r0` overwritten), `1` jump table (`< 0x10`), `287` VFP insns. **Span anomaly:** exits at `0x003085C8` (`pop {r4, r5, r6, lr}`) and falls through into an internal subfunction at `0x003085D0` (`push {r4-r8, lr}` .. `pop {r4-r8, pc}` at `0x00308C50`). `script_vm.h` signature `(FlowScriptVmWork*, void*)` is unused.
   - `FlowScript_BranchCondition` (`0x001FC644`, `4,876` B): takes `1` arg (`r0`, stored to `[r4, #0x64]` on `g_BattleWork`), `4` jump tables, `80` callees (`13` NM), `15` external `b` tail-calls. `script_vm.h` declares 4 args (mismatch).
   - `FlowScript_EventVmExecute` (`0x001955BC`, `5,812` B): `0` args (`r0` overwritten by `0x0043DD50`), returns `0`, `1` jump table, `44` callees (`17` NM). `script_vm.h` declares 2 args (mismatch).
   - `FlowScript_OpcodeEvaluator` (`0x0027154C`, `8,316` B): `0` args (`r0` overwritten), `7` jump tables, `347` VFP insns, `15` external `b` tail-calls, `35` callees (`8` NM). `script_vm.h` declares 2 args (mismatch).
   - `FlowScript_ExecuteOpcode` (`0x001D3D40`, `22,520` B): `0` args (`r0` overwritten), returns `0` or `-1`, `4` jump tables, `157` VFP insns, `210` callees (`35` NM), **`19` Thumb `blx` calls** to `ui_func_002be7fc` (`0x002BE7FC`), and `3` internal subfunctions (`0x001D919C`, `0x001D9480`, `0x001D9514`).

3. **`script_runtime.cpp` (`2` large functions, `9,740`–`12,192` B):**
   - `FlowScript_ProcessFlagBank` (`0x001E5D84`, `9,740` B): takes `1` arg (`r0` pushed and read via `[sp, #0xE0]`; `script_runtime.h` 3-arg signature is a mismatch), `5` jump tables, `645` VFP insns, `16` callees (`6` NM).
   - `FlowScript_InitRuntimeMemory` (`0x00277F9C`, `12,192` B): `(FlowScriptRuntimeMem*, void*)`, `724` VFP insns, `17` callees (`16` M, `1` NM).

4. **`script_exec.cpp` (`2` large functions, `18,660`–`34,684` B):**
   - `FlowScript_EvalStateControl` (`0x001C3ED4`, `18,660` B): `0` args (`r0` overwritten; `script_exec.h` 1-arg signature unused), returns `0`, `1` jump table, `132` callees (`39` NM).
   - `FlowScript_DispatchNativeCommands` (`0x001B7E78`, `34,684` B): `0` args (`r0` overwritten; `script_exec.h` 1-arg signature unused), returns `0` or `-1`, `4` jump tables, `153` VFP insns, `337` callees (`59` NM, `1` U), **`16` Thumb `blx` calls** to `ui_func_002be7fc` (`0x002BE7FC`), and `1` internal subfunction (`0x001C0304`).
