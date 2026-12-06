# H18 Camp Core Contract (`src/camp/camp.cpp`)

**Status:** Recon complete (evidence from `extracted/exefs/code.bin`, `config/functions.csv`, and `src/camp/camp.cpp`).
**Important:** `src/camp/camp.cpp` currently contains three placeholder `*_Decompiled` functions (`Camp_Init_Decompiled`, `Camp_Calc_Decompiled`, `PartyPanel_DrawAndCalc_Decompiled`) that do **not** match the actual binary behavior or signatures of the three `__attribute__((naked))` functions. Do not use those stubs as behavioral references.

---

## Summary Table

| Symbol (`functions.csv` / `camp.cpp`) | Address | Size | Byte Range | Actual Role (from binary) | Recovered C++ Signature | Readiness for C++ |
|---|---|---|---|---|---|---|
| `Camp_Init` | `0x0028a688` | `1284` (`0x504`) | `[0x0028a688, 0x0028ab8c)` | `Camp.cpp` top-level Camp initializer; tail-calls `Camp_Calc(1, 0, -1)` | `void Camp_Init()` | Ready (depends on `PartyPanel_DrawAndCalc`, `Camp_Calc`, and external callees) |
| `Camp_Calc` | `0x0028ab8c` | `3796` (`0xed4`) | `[0x0028ab8c, 0x0028ba60)` | `PartyPanel` mode/state dispatcher (17-way jump table on `mode`, `0..16`), operating on `0x0043DCF0` | `void Camp_Calc(u32 mode, s32 param1, s32 param2)` | Ready (17-case switch + `0x17` tail-call to `0x002935ec`) |
| `PartyPanel_DrawAndCalc` | `0x0028ba60` | `1608` (`0x648`) | `[0x0028ba60, 0x0028c0a8)` | `PartyPanel.cpp` initializer (`PartyPanelWork` `0x17F8` bytes at `0x0043DCF0`) | `void PartyPanel_DrawAndCalc(u32 flag)` | Ready (straightforward init; must preserve `r0` flag branching) |

All three `.word` blocks in `src/camp/camp.cpp` were verified byte-for-byte against `extracted/exefs/code.bin` (loaded at base `0x00100000`):
- `Camp_Init`: 321 words (`1284` bytes), `src/camp/camp.cpp:101-185`
- `Camp_Calc`: 949 words (`3796` bytes), `src/camp/camp.cpp:190-431`
- `PartyPanel_DrawAndCalc`: 402 words (`1608` bytes), `src/camp/camp.cpp:436-508` (with `.word`s ending before `GauntletAppMenu_Init`)

---

## 1. `Camp_Init` (`0x0028a688`, `1284` bytes)

### Bounds & Literal Pool
- **Code + inline data:** `0x0028a688 .. 0x0028ab8b` (`0x504` bytes).
- **Embedded literal pool & strings:** `0x0028aa00 .. 0x0028aa93`:
  - `0x0028aa00`: `0x0043DA90` (`&g_CampWork`)
  - `0x0028aa04`: `0x000025C4` (`sizeof(CampWork)`)
  - `0x0028aa08`: `0x00001F33` (line/tag constant)
  - `0x0028aa0c`: `"c:\\SMT4\\XRD686\\sdds4\\program\\camp\\Camp.cpp"`
  - `0x0028aa38`: `0x00493784` (global state struct)
  - `0x0028aa3c`: `0x0032CB08` (`Camp_SubModeProcess`)
  - `0x0028aa40`: `"TMD CALC"`
  - `0x0028aa4c`: `0x0018B1A4` (`ui_func_0018b1a4`)
  - `0x0028aa50`: `"Camp DrawUpLeft"`
  - `0x0028aa60`: `"Camp DrawUpRight"`
  - `0x0028aa74`: `0x001A001C` (`ui_func_001a001c`)
  - `0x0028aa78`: `"TMD DDRAW"`
  - `0x0028aa84`: `0x0049F91C` (global config/state)
  - `0x0028aa88`: `0x00402734` (static `.rodata` layout/resource table base)
  - `0x0028aa8c`: `0x3F800000` (`1.0f`)
  - `0x0028aa90`: `0x0000079F` (loop start ID `1951`; `r7 = 0x79F + 0x63 = 0x802`)

### ABI, Arguments, Return, and Tail-Call
- **Signature:** `void Camp_Init()` (no incoming register arguments are read; callers `0x002eecf8` and `0x003bad2c` zero `r0, r1` before `BL`, and none of the callers read `r0` on return).
- **Prologue:** `push {r4-r8, sb, sl, lr}; vpush {d8}; sub sp, sp, #0x20`.
- **Epilogue / Tail-call:** At `0x0028ab70..0x0028ab88`, it restores the stack, VFP `d8`, and `{r4-r8, sb, sl, lr}`, sets `r0 = 1`, `r1 = 0`, `r2 = -1` (`0xFFFFFFFF`), and **falls through directly into `Camp_Calc` (`0x0028ab8c`)** with no branch instruction (`mov r0, r0` NOP at `0x0028ab88`).
  - In C++: must end with `Camp_Calc(1, 0, -1); return;` (tail call).

### Behavior & Memory/Struct Effects
1. **Workspace allocation & zeroing (`g_CampWork` at `0x0043DA90`):**
   - If `*0x0043DA90 == nullptr`, calls `engine_func_002c4b84(0x100, 0x100, 0, 0x25C4, 1)` (with `Camp.cpp` / `0x1F33` in `r0/r1` prior to overwrite) and stores result in `*0x0043DA90`.
   - Calls `engine_func_002c4b30(work, 0x25C4)` to zero `CampWork`.
2. **Global flags & task creation:**
   - Calls `camp_func_003eb280(0x00493784)` and `CommonBg_func_00289b4c()`.
   - Creates calc task `"TMD CALC"` via `engine_func_002c5978("TMD CALC", 2, 0, 0, Camp_SubModeProcess, 0, 0)` and stores handle at `work + 0x00` (`calc_task`).
   - Creates draw tasks via `camp_func_002c4c00`:
     - `"Camp DrawUpLeft"`, priority `0x7A`, callback `0x0018B1A4`, parent `work->calc_task`.
     - `"Camp DrawUpRight"`, priority `0xD8`, callback `0x0018B1A4`, parent `work->calc_task`.
     - `"TMD DDRAW"`, priority `0xE7`, callback `0x001A001C`, parent `work->calc_task`; stores handle at `work + 0x08` (note: in `CampWork`, `+0x08` is used here for this draw task handle, not `state`).
   - Sets `work[0xAC] = 0`, `work[0xAD] = 3` (u8); `*(u8*)(0x00493784 + 0x0A) = 0`; `*(u8*)(0x0049F91C + 0x34) = 0`.
3. **Subsystems & UI sprite group (`work + 0x628`):**
   - Calls `camp_func_002976a4()`, `ButtonHelp_Init()`, `camp_func_002d65fc(0)`.
   - Initializes sprite group at `work + 0x628` via `camp_func_002c3344(work + 0x628)` and `camp_func_002c32f8(work + 0x628, 0x00402698, 0x6C, 0x00402704, 0x30, 0, 0, 0, 0x00402734, 0x150)` (note: `0x00402734 - 0x30 - 0x6C = 0x00402698`).
   - Registers sprites with `camp_func_002bdb2c(..., type=0x1D, ..., group=work+0x628, 0xC9, 1.0f)` and sets animations via `camp_func_002bdac0` / `camp_func_002bf030`:
     - `work + 0x648` (`0xC9 << 3`), anim `(1, 0)`
     - `work + 0x6D4`, anim `(1, 0)`
     - `work + 0x760`, anim `(8, 0)`
     - `work + 0x7EC`, `camp_func_002bf030(..., 2)`
     - `work + 0x878`, anim `(1, 0)`
     - 8 slots (`i = 0..7`) at `work + 0x904 + i * 0x8C` (`i * 7 * 5 * 4 = i * 140 = 0x8C`), id `0x22`, anim `(1, 0)`
     - `work + 0xD64`, `camp_func_002bf030(..., 1)`
   - Sets `work[0x98] = 1` (u8).
4. **Menu / Demon list / PartyPanel setup:**
   - Calls `camp_func_00298d74()`, `camp_func_002c4450(work + 0xDF0, 0x4A, -1)`, `camp_func_002a8a08()`.
   - Calls `camp_func_0026a62c(0xB)`, `(0xC)`, `(0xD)` and `camp_func_00262f6c()`.
   - Scans IDs `r4 = 0x79F .. 0x802` (with `r4 == 0` clamped to `1`): if `camp_func_00262edc((u16)r4) != 0` and `camp_func_002890d0(r4) != 0`, appends `(u16)r4` to `work + 0x1DB4 + count * 2` (`0x1D00 + 0xB4`).
   - Calls `camp_func_0026ace0()`, passes result to `camp_func_0029fae8(work + 0x240, r0, 0xB, 1, 1, 1)`.
   - Calls `camp_func_002831f0(0xA)`.
   - Calls `engine_func_0029a03c(0x11..0x17)` (7 calls).
   - Calls `PartyPanel_DrawAndCalc(1)`.
   - Tail-calls `Camp_Calc(1, 0, -1)`.

### Callers (`extracted/exefs/code.bin`)
- Direct `BL` (4):
  - `0x001bb5d4` in `FlowScript_DispatchNativeCommands` (`0x001b7e78+0x375c`)
  - `0x001d5bb4` in `FlowScript_ExecuteOpcode` (`0x001d3d40+0x1e74`)
  - `0x002eecf8` in `camp_func_002eeb2c` (`0x002eeb2c+0x1cc`)
  - `0x003bad2c` in `engine_func_003babb8` (`0x003babb8+0x174`)
- Data word reference (1): `0x00446e24` (function pointer table entry).

---

## 2. `Camp_Calc` (`0x0028ab8c`, `3796` bytes)

### Bounds & Literal Pool
- **Code + jump table + pool:** `0x0028ab8c .. 0x0028ba5f` (`0xED4` bytes).
- **Jump table:** `0x0028ac98 .. 0x0028acd8` (17 entries, `mode = 0..16`, dispatched via `cmp r8, #0x11; ldrlo pc, [pc, r8, lsl #2]`).
- **Trailing literal pool:** `0x0028ba54 .. 0x0028ba5f`:
  - `0x0028ba54`: `0x0043DCF0` (`PartyPanelWork**`, same global initialized by `PartyPanel_DrawAndCalc`)
  - `0x0028ba58`: `0x0000073C` (slot visibility/flag halfword offset in `PartyPanelWork`)
  - `0x0028ba5c`: `0x00009108` (active party slot byte offset in `camp_func_002a8a08()` struct)

### ABI, Arguments, Return, and Tail-Call
- **Signature:** `void Camp_Calc(u32 mode, s32 param1, s32 param2)`
  - `r0` (`r8`): `mode` (`0..16`; `>= 17` skips switch and jumps to `0x0028b4c0`)
  - `r1` (`fp`): `param1` (used as `s32` in case `3` -> `work+0x670`, `u16` in cases `5..15`, or `s32` id in cases `8..9` for `camp_func_002b4854`)
  - `r2` (`sl`): `param2` (stored as `s16` at `work + 0x38` in cases `5..14`)
- **Prologue:** `push {r4-r8, sb, sl, fp, ip, lr}`.
- **Return / Tail-call:**
  - At `0x0028b93c..0x0028b954`: if `*(u32*)(work + 0x1C) == 0x17`, pops `{r4-r8, sb, sl, fp, ip, lr}`, sets `r0 = *(u32*)(work + 0x20)`, `r1 = 1`, and tail-calls `script_vm_func_002935ec(r0, 1)`.
  - Otherwise (`0x0028ba50`), returns `void` (`pop {r4-r8, sb, sl, fp, ip, pc}`).
  - Callers ignore `r0` after `BL Camp_Calc`.

### Behavior & Memory/Struct Effects
Operates on `work = *(u8**)0x0043DCF0` (`PartyPanelWork*`) and `party = camp_func_002a8a08()`:
1. **Common preamble (`0x0028ab9c..0x0028ac88`):**
   - Stores `(u8)mode` at `work + 0x66C`.
   - Calls `camp_func_002c4450(work + 0x678, 4, 1)` (Wait: `work + 0x400 + 0x278 = work + 0x678`).
   - Sets `*(u16*)(work + 0x700 + i*8 + 0x3C) = 1` for `i = 0..23` (`0x18` stock slots).
   - For `i = 0..3`: clears bytes `+0x25, +0x26, +0x27` and calls `script_vm_func_00292e88(slotPtr, 0, 0)` on `work->[0x6C8 + i*4]`.
   - For `i = 0..23`: clears bytes `+0x25, +0x26, +0x27` and calls `script_vm_func_00292e88(slotPtr, 0, 0)` on `work->[0x6D8 + i*4]`.
2. **17-way `mode` switch (`0x0028ac8c..0x0028b4bc`):**
   - `mode == 0`: `work->0x20 = 1`, `ui_func_0029eb14(0)`.
   - `mode == 1`: clears `work->0x678 = 0` and `*(u16*)(work + 0x73C + i*8) = 0` for `i=0..23`, then falls into `mode == 0`.
   - `mode == 2, 4, 15`: sets `work->0x38 = -1`, `work[0x678] = 0`, filters 24 stock slots (`work + 0x738 + i*8`) via `camp_func_002a89e4(id)` flags (`+0x44`: bit `0x2` unless `mode == 15`, and bits `0x404`), clears active party stock matches (`party + 0x9108 + j`), sets `work->0x20 = 8` and jumps to post-switch cursor/panel update (`0x0028b4cc`).
   - `mode == 3`: stores `param1` at `work + 0x670`, `work->0x38 = 0`, filters 24 stock slots (`+0x44 & 0x0406 == 0` check via `bic 0xfb00 / bics 0xf9`), checks active party slot `+0x46` equality, calls `camp_func_002eff60(1)` and `camp_func_001d12b0()`, sets `work->0x20 = 6`, jumps to `0x0028b934`.
   - `mode == 5..9, 10, 11`: sets `work->0x36 = (s16)param1`, `work->0x38 = (s16)param2`.
     - `mode == 5..9`: filters active party & stock slots (`+0x44` bits), resolves item/skill via `camp_func_002b4854` (for `mode 8, 9`) and `battle_func_002ae3f0` (`+0x35` bit 3, `+0x28` bitfield `[28:24]` == 3 or 8, `+0x23 == 7`), updates `work + 0x678..0x67B` and `work + 0x73C + i*8` via `script_vm_func_0026c8c0` / `0026c97c`, and calls `camp_func_0026ba2c` / `0020592c` / `0026d3b0` / `0026d64c`.
     - `mode == 10`: clears `work->0x38 = -1`, `work->0xB34 = -1`, `work->0xB38 = -1`, `work[0xB40] = -1`, `work[0xB41] = -1`, `work->0xB3C = 0`, calls `script_vm_func_0026cc2c()`, sets `work->0x20 = 8`.
     - `mode == 11`: `work->0x36 = param1`, `work->0x38 = -1`, calls `camp_func_002e3684()`, `script_vm_func_002b8b78(work[0x42] ? 0xC5 : 0xC4)`, sets `work->0x20 = 8`.
   - `mode == 12, 13, 14`: sets `work->0x36 = param1`, `work->0x38 = param2`, `work->0x20 = 8`, jumps to `0x0028b4cc`.
   - `mode == 16`: clears `work[0x678] = 0`, sets `work->0x20 = 8`, filters active party (`0..2`) and stock (`0..23`) for `0x402` flags.
3. **Post-switch cursor & panel update (`0x0028b4c0..0x0028b934`):**
   - If `work->0x20 == 8`: checks `func_001a7c38(0, engine_func_0029eba8(panel), camp_func_0029f248(panel), work->0x2C)` (on `work + 0xA6C` if `work[0x42] != 0`, else `work + 0xA08`), and if `0`, updates cursor position/page via `camp_func_0029eb58` / `camp_func_0029edfc` and sprite page toggle (`script_vm_func_00293a30` on `0x6C8` and `0x6D8` arrays).
   - Calls `script_vm_func_0026cad4()`, then checks `work->0x1C == 0x17` for tail-call to `script_vm_func_002935ec(work->0x20, 1)`.

### Callers (`extracted/exefs/code.bin`)
- Direct `BL` (28):
  - `Camp_Init` tail-call (`0x0028a688+0x4ec`, fallthrough)
  - `btlUI_Calc`: `0x0019e83c`, `0x0019e8c4`, `0x0019e920`, `0x0019e970`, `0x0019e9a4`
  - `FlowScript_EvalStateControl`: `0x001c7230`, `0x001c7cc0`
  - `Camp_SubModeProcess`: 15 calls (`0x0032cfc0`..`0x0032f108`)
  - Other `camp_func_*` / `script_vm_func_*`: `0x001d11c8`, `0x001dbe00`, `0x001dc550`, `0x001ebdd4`, `0x00211450`, `0x002d6f04`
- Data word references: `0`.

---

## 3. `PartyPanel_DrawAndCalc` (`0x0028ba60`, `1608` bytes)

### Bounds & Literal Pool
- **Code + inline data:** `0x0028ba60 .. 0x0028c0a7` (`0x648` bytes).
- **Embedded literal pool & strings:** `0x0028be00 .. 0x0028be9b` and `0x0028c0a4`:
  - `0x0028be00`: `0x0043DCF0` (`PartyPanelWork**`)
  - `0x0028be04`: `0x000017F8` (`sizeof(PartyPanelWork)`)
  - `0x0028be08`: `"c:\\SMT4\\XRD686\\sdds4\\program\\camp\\PartyPanel\\PartyPanel.cpp"`
  - `0x0028be44`: `0x00212438` (TMD CALC callback)
  - `0x0028be48`: `0x001C3ED4` (`FlowScript_EvalStateControl` — note: loaded into `r2` / `[sp]` as argument to `engine_func_002c5978`)
  - `0x0028be4c`: `"TMD CALC"`
  - `0x0028be58`: `0x0021243C` (`Ui_QuestCenterListRender`)
  - `0x0028be5c`: `"TMD DDRAW"`
  - `0x0028be68`: `"camp/partypanel.mbm"`
  - `0x0028be7c`: `"camp/partypanel.bf"`
  - `0x0028be90`: `0x0000115C` (offset in `PartyPanelWork` for `0x180`-byte `UniteCtrl_func_003c9ebc` object)
  - `0x0028be94`: `0x00402B60` (static `.rodata` layout/resource table base)
  - `0x0028be98`: `0x3F800000` (`1.0f`)
  - `0x0028c0a4`: `0x000006BC` (offset in `PartyPanelWork`, `u16` cleared to `0` at exit)

### ABI, Arguments, and Return
- **Signature:** `void PartyPanel_DrawAndCalc(u32 flag)`
  - `r0` (`r4`): `flag` (boolean/mode flag; if `!= 0`, calls `ui_func_0029eb14(1)` and `camp_func_0029ea28()`; if `0`, calls `ui_func_0029eb14(0)`).
- **Return:** `void` (`pop {r4-r8, sb, sl, pc}` at `0x0028c060`).

### Behavior & Memory/Struct Effects
1. **Workspace allocation & zeroing (`0x0043DCF0`):**
   - If `*0x0043DCF0 == nullptr`, allocates `0x17F8` bytes via `engine_func_002c4b84(0x100, 0x100, 0, 0x17F8, 1)` and stores in `*0x0043DCF0`.
   - Zeroes `0x17F8` bytes via `engine_func_002c4b30(work, 0x17F8)`.
2. **Task & script setup:**
   - Calls `camp_func_002a0fac()`, copies `*(u8*)(r0 + 0x40)` to `work[0x42]`.
   - Creates `"TMD CALC"` task (`prio=1`, `0x001C3ED4`, `0x00212438`) -> `work + 0x00`.
   - Creates `"TMD DDRAW"` task (`prio=0xE6`, `Ui_QuestCenterListRender`, `work->calc_task`) -> `work + 0x08`.
   - Loads `"camp/partypanel.mbm"` -> `work + 0x0C` and `"camp/partypanel.bf"` -> `work + 0x10` via `script_vm_func_00297704(..., 1)`.
   - Calls `Status_Init()`.
   - Branches on `flag` (`r4 != 0` -> `ui_func_0029eb14(1); camp_func_0029ea28()`, else `ui_func_0029eb14(0)`).
3. **Sub-objects & 28 slot allocations:**
   - Allocates `0x180` bytes via `AsdMemory_func_002c23f8`, constructs via `UniteCtrl_func_003c9ebc`, stores at `work + 0x115C`, sets `obj[0x142] = 1`.
   - Calls `camp_func_002a8a08()`.
   - Allocates `0x54`-byte object -> `work + 0x6C8` (`obj[0x20] = 0`, `obj->0x34 = -1`), calls `camp_func_00269ee0(obj, 0)`.
   - Allocates 3 `0x54`-byte objects -> `work + 0x6CC + i*4` (`obj[0x21] = 1`).
   - Allocates 24 `0x54`-byte objects -> `work + 0x6D8 + i*4`.
   - Calls `camp_func_0026bed8()`.
4. **Sprite group (`work + 0x48`) & UI panels:**
   - Sets `*(u16*)(work + 0x36) = 0`, `*(u16*)(work + 0x38) = 0xFFFF`.
   - Initializes sprite group `work + 0x48` via `camp_func_002c3344` and `camp_func_002c32f8(work+0x48, 0x00402AA0, 0x6C, 0x00402B0C, 0x3C, 0x00402B48, 0x18, 0, 0, 0x00402B60, 0x1F8)`.
   - Registers sprites (`type=0x19`, `group=work+0x48`, `0x6A`, `1.0f`) at `work + 0x68`, `0xF4`, `0x180`, `0x20C`, 4 slots at `0x298 + i*0x8C`, `0x4C8`, `0x554`, `0x5E0`.
   - Initializes scroll/list widgets via `camp_func_0029fae8` at `work + 0x8DC`, `0x940`, `0xA08`, `0x9A4`, `0xA6C`, `0xAD0` based on `*(u8*)(party + 0x910B)` and `work->0x2C`.
   - Sets `work->0x670 = -1`, `work->0x674 = -1`, calls `camp_func_0026bc28()`, clears `*(u16*)(work + 0x6BC) = 0` and `work[0x44] = 0`.

### Callers (`extracted/exefs/code.bin`)
- Direct `BL` (6):
  - `Camp_Init` (`0x0028ab6c`)
  - `btlUI_Calc`: `0x0019e82c`, `0x0019e8b4`, `0x0019e910`, `0x0019e940`, `0x0019e994`
- Data word references: `0`.

---

## C++ Implementation Notes & Risks
1. **Tail-call preservation:** `Camp_Init` must tail-call `Camp_Calc(1, 0, -1)` (or call it right before returning `void`), and `Camp_Calc` must tail-call `script_vm_func_002935ec(work->0x20, 1)` when `work->0x1C == 0x17`.
2. **Global `0x0043DCF0` (`PartyPanelWork*`):** Distinct from `g_CampWork` (`0x0043DA90`). Both `PartyPanel_DrawAndCalc` (`0x0028ba60`) and `Camp_Calc` (`0x0028ab8c`) operate on `*0x0043DCF0` (`0x17F8` bytes).
3. **Unresolved externs:** All `camp_func_*`, `engine_func_*`, `ui_func_*`, `script_vm_func_*`, `battle_func_002ae3f0`, `func_001a7c38`, `Status_Init`, `ButtonHelp_Init`, `CommonBg_func_00289b4c`, `UniteCtrl_func_003c9ebc` must be declared with matching `extern "C"` AAPCS signatures (including `f32` in `s0` for `camp_func_002bdb2c` and stack args for `camp_func_002c32f8` / `camp_func_0029fae8`).
4. **Placeholder cleanup:** The existing `*_Decompiled` functions in `src/camp/camp.cpp:32-95` are inaccurate stubs and should be replaced or removed when converting the three naked functions.
