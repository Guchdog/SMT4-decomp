# H18 `src/engine/asd_runtime.cpp` Naked Functions Contract

Reconnaissance of the 4 remaining `__attribute__((naked))` functions in `src/engine/asd_runtime.cpp`, verified against `extracted/exefs/code.bin` (base `0x00100000`), `config/functions.csv`, and `include/engine/asd_runtime.h`.

## Summary Table

| Address | Symbol | Size (B) | Byte Bounds | `asd_runtime.cpp` Lines | Caller(s) | Callees | Existing `#if 0` Draft |
| :--- | :--- | ---: | :--- | :--- | :--- | ---: | :--- |
| `0x0018844c` | `engine_func_0018844c` | 4016 (`0xfb0`) | `0x0018844c..0x001893fc` | 1450–2084 (draft), 2087+ (naked) | `Camp_SubModeProcess` (`0x0032e898`) | 50 `BL` + 1 tail `B` (`0x0029933c`) | Yes (complete) |
| `0x001aba94` | `engine_func_001aba94` | 4672 (`0x1240`) | `0x001aba94..0x001accd4` | 533–1115 (draft), 1118+ (naked) | `FlowScript_DispatchNativeCommands` (`0x001b8b4c`) | 17 `BL` | Yes (complete) |
| `0x002e4b10` | `engine_func_002e4b10` | 4116 (`0x1014`) | `0x002e4b10..0x002e5b24` | 2423–2881 (draft), 2884+ (naked) | Indirect via `.rodata` table `0x0047361c` | 12 `BL` | Yes (complete) |
| `0x00304164` | `engine_func_00304164` | 3684 (`0xe64`) | `0x00304164..0x00304fc8` | 3160–3548 (draft), 3551+ (naked) | Indirect via `.rodata` table `0x004727fc` | 14 `BL` | Yes (complete) |

All 4 `.word` naked bodies in `src/engine/asd_runtime.cpp` match `extracted/exefs/code.bin` byte-for-byte.

---

## 1. `engine_func_0018844c` (`0x0018844c`, 4016 B)

- **Role**: Camp slot command state machine (party/slot menu & model preview lifecycle for commands `0x11..0x17`).
- **Bounds & Layout**: `0x0018844c..0x001893fc` (`0xfb0` bytes). Contains an inline switch jump table (`0x00188578..0x0018858c`, 5 entries for `work->state` `0..4`), a mid-function literal pool (`0x0018893c..0x0018895c`, including `0x0043da90`, `"player/pl_dammy.bam"`, `-10000.0f`), and a trailing literal pool (`0x001893e4..0x001893fc`, event/flag IDs `0x0100016d`, `0x0100016e`, `0x0100016f`).
- **ABI**:
  - **Signature**: `void engine_func_0018844c(u32 command)`
  - **Arguments**: `r0` = `command` (observed `0x11..0x17` from `engine_func_002994b4`).
  - **Return**: `void` (caller at `0x0032e898` branches immediately to `0x0032fc30` without reading `r0`).
  - **Prologue / Frame / Epilogue**: `push {r4-r8, sb, sl, fp, lr}; sub sp, sp, #0x1c` (28-byte local frame, no VFP callee-saved regs). Five `pop {r4-r8, sb, sl, fp, pc}` exits (`0x00188864`, `0x00188a40`, `0x00188bb4`, `0x00188bc4`, `0x00188e98`) plus one tail-call exit at `0x001893e0` (`b 0x0029933c`, `camp_func_0029933c()`).
- **Memory & Struct Effects**:
  - Reads global pointer `0x0043da90` (`camp::g_CampWork` -> `CampSlotCommandWork*`).
  - Reads/writes `work->state` (`+0x1C`), `work->field_020` (`+0x20`), `work->field_024` (`+0x24`), `work->field_031..033` (`+0x31..+0x33`), `work->field_098` (`+0x98`), list header `+0x34`, embedded sub-object `+0x6D4`, model pointer `+0x25C0`, 7 `CampSlotRecord` entries (`0x64`-byte stride starting at `+0x2A4`), and 7 `u16` ID arrays (`+0x1E7C`, `+0x1F6C`, `+0x205C`, `+0x20C0`, `+0x21B0`, `+0x22A0`, `+0x2390`).
- **Callers**:
  - Direct `BL` at `0x0032e898` in `Camp_SubModeProcess` (`0x0032cb08`), passing `r0` from `engine_func_002994b4(ldrsb [r4, #0x98])`.
- **Callees**:
  - 50 unique `BL` targets + 1 tail `B` (`camp_func_0029933c` @ `0x0029933c`), 0 indirect `BLX`: `script_vm_func_002b66ec`, `engine_func_0029a400`, `camp_func_0029e248`, `script_vm_func_0029e398`, `script_vm_func_0029a3c4`, `script_vm_func_0029c768`, `script_vm_func_0029ccf8`, `engine_func_0029a384`, `engine_func_0029a368`, `camp_func_0029d924`, `camp_func_0029f260`, `camp_func_0029f248`, `camp_func_0029f278`, `engine_func_0029a320`, `engine_func_0029a2d0`, `engine_func_002ae16c`, `engine_func_002a06c8`, `engine_func_0029a2b0`, `ui_func_0029a25c`, `engine_func_0029a03c`, `engine_func_0029a020`, `engine_func_00299e60`, `engine_func_00299b9c`, `engine_func_002999e8`, `ui_func_00299974`, `camp_func_002bf6d0`, `camp_func_0029f878`, `camp_func_002c1830`, `engine_func_00299874`, `engine_func_0029960c`, `camp_func_002bc200`, `script_vm_func_002bf9e8`, `engine_func_0029957c`, `ui_func_0029d8fc`, `engine_func_00299558`, `engine_func_0029eba8`, `engine_func_0029ebf8`, `engine_func_002994b4`, `script_vm_func_002b8b78`, `SortMenu_Init`, `engine_func_0029e5c8`, `camp_func_0029f10c`, `camp_func_002b8ccc`, `camp_func_002bdac0`, `script_vm_func_002a7aa0`, `engine_func_00299410`, `engine_func_002993d4`, `camp_func_0029e8e8`, `ui_func_002998d8`, `camp_func_0029933c`.
- **Readiness**: High. `#if 0` draft (lines 1450–2084) and `CampSlotCommandWork` / `CampSlotRecord` in `include/engine/asd_runtime.h` are complete. Differential validation will need stubbed/mocked `camp_*`, `engine_*`, `ui_*`, and `script_vm_*` callees across states `0..4` and commands `0x11..0x17`.

---

## 2. `engine_func_001aba94` (`0x001aba94`, 4672 B)

- **Role**: Maze Engine generator & scene-population driver (handles fixed layouts for `map_id != 0` and randomized carving/backtracking/wall-masking/model placement for `map_id == 0`).
- **Bounds & Layout**: `0x001aba94..0x001accd4` (`0x1240` bytes). Inline literal pool `0x001ac8bc..0x001ac91c` (globals + float thresholds + `"map/mr02/mr02_%02d.bam"`) and trailing string pool `0x001accbc..0x001accd4` (`"map/mr01/mr01_%02d.bam"`).
- **ABI**:
  - **Signature**: `void engine_func_001aba94()`
  - **Arguments**: None (`0x001abaa0` immediately calls `UiEngine_GetContext()`).
  - **Return**: `void` (caller at `0x001b8b4c` overwrites `r0` at `0x001b8b50`).
  - **Prologue / Frame / Epilogue**: `push {r4-r8, sb, sl, fp, lr}; vpush {d8-d12}; sub sp, sp, #0x9c` (156-byte local frame, 5 VFP `d8..d12` callee-saved pairs). Single epilogue at `0x001accb0..0x001accb8`: `add sp, sp, #0x9c; vpop {d8-d12}; pop {r4-r8, sb, sl, fp, pc}`.
- **Memory & Struct Effects**:
  - Reads `MazeEngineState*` from `UiEngine_GetContext()` (`0x002c2b1c`) and mutates grid cells, `width`, `height`, `requested_size`, `carved`, `start_x/y`, `goal_x/y`, `cursor_x/y`, wall kinds/styles, model handles, and `ready` (`+0x250`..`+0x791` etc.).
  - Reads/writes `g_MazeGenWork` (`0x004bce8c`), writes `g_MapRuntimeState + 8` (`0x0049f91c + 8`), reads `g_MazeLayoutTable` (`0x00447f40`), `g_MazeDirectionOrders` (`0x00447ec0`), `g_MazeWallKinds` / `g_MazeWallStyles` (`0x00447f20`).
- **Callers**:
  - Direct `BL` at `0x001b8b4c` in `FlowScript_DispatchNativeCommands` (`0x001b7e78`).
- **Callees**:
  - 17 unique `BL` targets, 0 indirect `BLX`: `UiEngine_GetContext` (`0x002c2b1c`), `Random_Range` (`0x002c0bcc`), `Flag_CheckEventBit` (`0x002c0ba8`), `script_vm_func_002857e4`, `engine_func_00316e2c`, `engine_func_00285560`, `script_vm_func_0028550c`, `script_vm_func_002854ec`, `UiText_Format` (`0x002be7fc`), `engine_func_0029bddc`, `engine_func_002a06c8`, `engine_func_0028549c`, `engine_func_002ce434`, `engine_func_00284c14`, `engine_func_002e0200`, `engine_func_002e294c`, `engine_func_00316e2c`, `script_vm_func_00284aa8`.
  - **Non-standard callee ABIs**:
    - `script_vm_func_0028550c`: reads two stack words via `vldmia r4, {s0, s1}` (`sp+0x10` in callee); both call sites pass `0, 0`.
    - `engine_func_002e294c`: `r0` is dead (callee reloads engine context), four float args arrive in `s0..s3` (hardfp/VFP).
- **Readiness**: High. `#if 0` draft (lines 533–1115) and `MazeEngineState` / `MazeGenWork` / `MazeLayoutTable` in `include/engine/asd_runtime.h` & `asd_runtime.cpp` are complete. Note `engine_func_002e294c` hardfp `s0..s3` ABI if differential harness links against raw ARM bytes.

---

## 3. `engine_func_002e4b10` (`0x002e4b10`, 4116 B)

- **Role**: UI particle/part update loop (evaluates cubic Bezier / spin / quaternion transform and updates `UiPartInstance` & `UiPartDescriptor` arrays).
- **Bounds & Layout**: `0x002e4b10..0x002e5b24` (`0x1014` bytes). Three literal pools: `0x002e4f54..0x002e4f78`, `0x002e54b4..0x002e54d4`, `0x002e5b18..0x002e5b24`.
- **ABI**:
  - **Signature**: `void engine_func_002e4b10(UiPartUpdateOwner* owner)`
  - **Arguments**: `r0` = `UiPartUpdateOwner* owner`.
  - **Return**: `void`.
  - **Prologue / Frame / Epilogue**: `push {r4-r8, sb, sl, fp, lr}; vpush {d8-d15}; sub sp, sp, #0xb4` (180-byte local frame, all 8 VFP `d8..d15` callee-saved pairs). Single epilogue at `0x002e50dc..0x002e50e0`: `vpop {d8-d15}; pop {r4-r8, sb, sl, fp, pc}`.
- **Memory & Struct Effects**:
  - Reads `owner->count` (`+0x04`), `owner->limit` (`+0x10`), `owner->source` (`+0x20`); updates `owner->time` (`+0x14`), `owner->instances[0..count-1]` (`0x28`-byte stride), and `owner->parts[0..count-1]` (`0x4C`-byte stride).
  - Uses global render state `ui::g_UiPartRenderState` (`0x004ea81c`: `vector` at `+0x100` / `0x004ea91c`, `color` at `+0x110` / `0x004ea92c`, `scratch` at `+0x120`, `matrix` at `+0x140`) and `g_TrailScratchA` (`0x00472530`).
- **Callers**:
  - 0 direct `B/BL` callers; referenced in `.rodata` function/vtable entry at `0x0047361c`.
- **Callees**:
  - 12 unique `BL` targets, 0 indirect `BLX`: `UiPart_GetSceneMatrix` (`0x002a2f1c`), `engine_func_0024ba44`, `func_0024b9d0`, `func_002486ec` (takes `axis` in `r0`, `angle` in `s0`), `ui_func_0024b874`, `func_0024afec`, `ui_func_00269cb8`, `ui_func_002b73a4` (`sin`), `ui_func_002b740c` (`cos`), `engine_func_0024b990`, `ui_func_002c6c10`, `func_0024b804`.
- **Readiness**: High. `#if 0` draft (lines 2423–2881) and `UiPartUpdateOwner` / `UiPartInstance` / `UiPartDescriptor` / `UiPartSource` in `include/engine/asd_runtime.h` are complete. Note one benign difference documented in the draft (line 2525): original code leaves `w` slots `[sp+0x1c]` / `[sp+0x20]` uninitialized when copying `vec3` into `rs.vector[3]`/`rs.color[3]`, whereas the C++ draft initializes `stack_1c = 0.0f; stack_20 = 0.0f;`.

---

## 4. `engine_func_00304164` (`0x00304164`, 3684 B)

- **Role**: Trail/ribbon geometry builder (spawns, fades, and extrudes cross-section history rings for `TrailEntry` array).
- **Bounds & Layout**: `0x00304164..0x00304fc8` (`0xe64` bytes). Three literal pools: `0x00304548..0x0030457c`, `0x00304cd0..0x00304d00`, `0x00304fb8..0x00304fc8`.
- **ABI**:
  - **Signature**: `void engine_func_00304164(TrailOwner* owner)`
  - **Arguments**: `r0` = `TrailOwner* owner`.
  - **Return**: `void`.
  - **Prologue / Frame / Epilogue**: `push {r4-r8, sb, sl, fp, lr}; vpush {d8-d15}; sub sp, sp, #0x10c` (268-byte local frame, all 8 VFP `d8..d15` callee-saved pairs). Single epilogue at `0x00304de0..0x00304de4`: `vpop {d8-d15}; pop {r4-r8, sb, sl, fp, pc}`.
- **Memory & Struct Effects**:
  - Reads `owner->limit` (`+0x28`), `owner->config` (`+0x34` -> `TrailConfig*`), `owner->buffer` (`+0x30` -> `TrailBuffer*`).
  - Updates `buffer->time`, `buffer->entries[0..entry_count-1]` (`TrailEntry` fields: `life`, `color`, `vector`, `angle_a/b`, `offset_a/b/c`, `frame->track` history `TrailSample` array).
  - Uses global render state `ui::g_UiPartRenderState` (`0x004ea81c`) and `g_TrailScratchB` (`0x00472550`) as implicit state channels with matrix/rotation helpers.
- **Callers**:
  - 0 direct `B/BL` callers; referenced in `.rodata` function/vtable entry at `0x004727fc`.
- **Callees**:
  - 14 unique `BL` targets, 0 indirect `BLX`: `func_0019d9d4`, `func_002460b4` (`acos`), `ui_func_00248650`, `ui_func_002485f0`, `func_00248444`, `func_0024603c`, `func_002486ec`, `engine_func_0024b990`, `engine_func_0024ba44`, `ui_func_00269cb8`, `ui_func_002b73a4` (`sin`), `ui_func_002b740c` (`cos`), `ui_func_002c6c10`, `func_00361074`.
- **Readiness**: High. `#if 0` draft (lines 3160–3548) and `TrailOwner` / `TrailConfig` / `TrailBuffer` / `TrailEntry` / `TrailFrame` / `TrailSample` in `include/engine/asd_runtime.h` are complete. Differential validation will need deterministic RNG/math/render-state stubs (`g_UiPartRenderState`, `g_TrailScratchB`) and hardfp `f32` argument/return handling for VFP callees (`func_002460b4`, `ui_func_002b73a4`, `ui_func_002b740c`, `func_002486ec`, `func_00361074`).
