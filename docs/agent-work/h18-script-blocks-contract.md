# H18 Contract: `src/script/script_blocks.cpp` Remaining Naked Functions

Verified against `extracted/exefs/code.bin` (load base `0x00100000`, size `0x377000`), `src/script/script_blocks.cpp`, `include/script/script_blocks.h`, and `config/functions.csv`.

Both `__attribute__((naked))` blocks in `src/script/script_blocks.cpp` match `code.bin` word-for-word (100% byte identity confirmed).

---

## 1. `script_vm_func_0024c828` (Battle Target-Selection Helper)

### Bounds & Location
- **VA span:** `[0x0024C828, 0x0024D648)` — **3,616 bytes** (`0xE20`, 904 words)
- **`code.bin` file offset:** `[0x0014C828, 0x0014D648)`
- **`src/script/script_blocks.cpp`:** `script_vm_func_0024c828` at line 1361 (Draft: `script_vm_func_0024c828_Draft` at lines 82–475)
- **Embedded data / tables:**
  - `0x0024C868..0x0024C894`: 12-entry `command_id` jump table (`cmp r0, #0xc; ldrlo pc, [pc, r0, lsl #2]`)
  - `0x0024CA94..0x0024CB00`: 28-entry `mode` jump table (`cmp sb, #0x1c; ldrlo pc, [pc, sb, lsl #2]`)
  - `0x0024D640`: `0x0000014E` (offset of `ScriptActorState::unit_id`)
  - `0x0024D644`: `0x00002710` (initial sentinel `10000` for mode 5 min-rank scan)

### ABI, Arguments & Return Value
- **C++ signature:** `extern "C" void script_vm_func_0024c828(ScriptBattleContext* ctx, s32 mode, s32 param);`
- **Calling convention:** ARMv6K AAPCS (`-mfloat-abi=hard` in `CMakeLists.txt`).
  - `r0`: `ScriptBattleContext* ctx` (dereferenced via `[r4]` -> `ScriptBattleWork*`, and passed to `script_vm_func_0027eb98`)
  - `r1`: `s32 mode` (`0..0x1B`, default/out-of-range returns immediately)
  - `r2`: `s32 param` (used in modes 7–10, 13–14, 17–27)
  - **Return:** `void` (no caller reads `r0` after `bl 0x0024C828`; epilogue `add sp, sp, #0x1c4; pop {r4-r11, pc}`)
- **Stack frame:** `push {r4-r11, lr}; sub sp, sp, #0x1c4` (452 bytes: `[sp+0x00]` outgoing arg4 for `0x003D0E18`, `[sp+0x04]` `out_result`, `[sp+0x08]` `out_flag`, `[sp+0x0C]` `u16 result` or `s32 candidates[0x6D]`).

### Memory & Struct Effects
1. **Command polarity & result (`0x0024C848..0x0024C9E4`):**
   - Resolves `slot = script_vm_func_0027eb98(ctx)` and switches on `slot->actor->command_id` (`+0x14C`, `s16`):
     - `1`: `out_flag = !(input->flags & 0x10)`; calls `camp_func_002475e4(&result, ctx->work, input)`; `out_result = (result != 0) ? 1 : 0`.
     - `2, 3`: calls `battle_func_003d0e18(ctx, input, slot->actor->unit_id, &out_flag, &out_result)`.
     - `8`: looks up `row = camp_func_002b4854(unit_id)`; if `row->target_count != 0`, calls `battle_func_003d0e18(..., row->target_count, &out_flag, &out_result)`; else `out_flag = (input->flags & 0x10) ? 1 : 0` and `out_result = (row->flags & 0x80) ? 1 : 0`.
     - `11`: `out_flag = (input->flags & 0x10) ? 1 : 0`; `out_result = 0`.
     - `0, 4..7, 9, 10, >=12`: `out_flag = 0`, `out_result = 0`.
2. **Actor sweep (`0x0024C9E8..0x0024CA74`):**
   - Iterates `0x6D` (`109`) `ScriptActor` entries (stride `0x288`) at `ctx->work->actors` (`+0x1FC0`).
   - Skips `actor.slot < 0` (`+0x6E`), `(actor.flags & 1) == 0`, `(actor.flags & 0x40) != 0`.
   - Sets `actor.flags |= 0x400` (`kActorSelected`) if:
     - `out_flag == 1` and `(flags & 0x10) != 0`, OR
     - `out_flag != 1`, `(flags & 0x10) == 0`, and (`(flags & 0x20) == 0` or `script_vm_func_003c8608() != 0`).
3. **Early result dispatch (`0x0024CA78..0x0024CA84`):**
   - If `out_result == 1 || out_result == 2`: calls `script_vm_func_003d11f8(ctx, out_flag)` and returns.
4. **Mode dispatch (`0x0024CA88..0x0024D63C`):**
   - `0` / `>=0x1C`: no-op return.
   - `1`: rolls `script_vm_func_0023ec3c(0x63)`; dispatches to `0x003D038C(ctx, 2|3)`, `0x003CFA28(ctx)`, or `0x003CF3D4(ctx)` based on selected count (`>=3` vs `<3`), UI panel id (`*(u16*)((u8*)ui_func_00293c98() + 0x1FC4) == 2`), and thresholds `0x1E`, `0x28`, `0x41`.
   - `2, 3, 4`: delegates to `0x003CF3D4(ctx)`, `0x00229B2C(ctx)`, `0x003CFA28(ctx)` respectively.
   - `5, 6`: scans selected actors for min (`< 0x2710`) or max (`> 0`) `actor.rank_key` (`+0x1B8`); if none, calls `0x003CF3D4(ctx)`, else marks `slot->selected[candidates[count - 1]] = 1`.
   - `7..14, 16..27`: filters selected actors into `candidates[]` (by `party_mask` bit `param`, `flags & 0x20`, `target_id ==/!= param`, `slot != slot->actor_index`, `(lane[param] >> 10)` vs `1/2/3/4`, or `group[param] >= 1 / <= -1`), then picks `index = script_vm_func_0023ec3c((count - 1) & 0xFFFF)` (note: no `count == 0` guard in the binary) and sets `slot->selected[candidates[index]] = 1`.
   - `15`: sets `slot->selected[slot->actor_index] = 1`.

### Callees (12 external `BL` targets)
| Address | Symbol | Status (`functions.csv`) |
|---|---|---|
| `0x00229B2C` | `script_vm_func_00229b2c` | `non_matching` (`src/engine/leaf_batch30_c.cpp`) |
| `0x0023EC3C` | `script_vm_func_0023ec3c` | `matching` (`src/engine/leaf_batch20_b.cpp`) |
| `0x002475E4` | `camp_func_002475e4` | `matching` (`src/engine/leaf_batch44_a.cpp`) |
| `0x0027EB98` | `script_vm_func_0027eb98` | `matching` (`src/engine/leaf_batch33_c.cpp`) |
| `0x00293C98` | `ui_func_00293c98` | `matching` (`src/engine/leaf_batch21_b.cpp`) |
| `0x002B4854` | `camp_func_002b4854` | `matching` (`src/engine/leaf_batch35_b.cpp`) |
| `0x003C8608` | `script_vm_func_003c8608` | `matching` (`src/engine/leaf_batch27_c.cpp`) |
| `0x003CF3D4` | `script_vm_func_003cf3d4` | `matching` (`src/engine/leaf_batch28_c.cpp`) |
| `0x003CFA28` | `script_vm_func_003cfa28` | `matching` (`src/engine/leaf_batch28_c.cpp`) |
| `0x003D038C` | `script_vm_func_003d038c` | `matching` (`src/engine/leaf_batch33_b.cpp`) |
| `0x003D0E18` | `battle_func_003d0e18` | `matching` (`src/engine/leaf_batch43_a.cpp`) |
| `0x003D11F8` | `script_vm_func_003d11f8` | `matching` (`src/engine/leaf_batch28_c.cpp`) |

### Callers (31 `BL` sites, 0 pointer references)
- `src/engine/leaf_batch23_b.cpp`: `func_00224d24`, `func_002cfb80`, `func_002dbee0`, `func_002dbf04`, `func_002e3efc`, `func_002e3f20`, `func_002e3f44`, `func_002e3f68`, `func_002e3f8c`, `func_002ffe4c`
- `src/engine/leaf_batch26_b.cpp`: `engine_func_00224d48`, `engine_func_002cfb54`, `engine_func_002dbeb4`, `engine_func_002dbf28`, `engine_func_002dbf54`, `engine_func_002e3fb0`, `engine_func_002e3fdc`, `engine_func_002f1058`, `engine_func_002f1084`, `engine_func_002f10b0`, `engine_func_002f760c`, `engine_func_002f7638`, `engine_func_002ffe70`
- `src/engine/leaf_batch24_c.cpp`: `engine_func_0030b490`, `engine_func_0030b4dc`, `engine_func_0030b508`
- `src/engine/leaf_batch27_b.cpp`: `script_vm_func_002f01c8`
- `src/engine/leaf_batch28_b.cpp`: `engine_func_002ffe00`
- `src/engine/leaf_batch42_b.cpp`: `battle_func_003cf454` (2 call sites: `0x003CF5A8`, `0x003CF5C0`)
- `src/engine/leaf_batch45_c.cpp`: `battle_func_003d2afc` (`0x003D2CE8`) — **note:** line 8092 declares `extern "C" void script_vm_func_0024c828(u8* ctx, u32 a);` with only 2 parameters (safe for `mode == 1`, but should match the 3-arg signature).

---

## 2. `script_vm_func_0027b8cc` (Effect / Particle Emission & Slot Update)

### Bounds & Location
- **VA span:** `[0x0027B8CC, 0x0027C640)` — **3,444 bytes** (`0xD74`, 861 words)
- **`code.bin` file offset:** `[0x0017B8CC, 0x0017C640)`
- **`src/script/script_blocks.cpp`:** `script_vm_func_0027b8cc` at line 1136 (Draft: `script_vm_func_0027b8cc_Draft` at lines 575–1130)
- **Embedded data / tables:**
  - `0x0027BB68..0x0027BB7C`: 6-entry `row->field_1c` jump table (`cmp r0, #6; ldrlo pc, [pc, r0, lsl #2]`)
  - `0x0027BC2C..0x0027BC40`: `200.0f` (`0x43480000`), `800.0f` (`0x44480000`), `0x00447A30` (`&g_ScriptEffectTable_447a28.color[0]`), `0x02802001`, `0x03303001`, `0x03402001`
  - `0x0027C3D4..0x0027C3E8`: `"POLY\0\0\0\0"`, `"NA\0\0"`, `"BOX\0"`, `0x00447A28`, `0x004A1264`

### ABI, Arguments & Return Value
- **C++ signature:** `extern "C" void script_vm_func_0027b8cc(s32 filter_a, s32 filter_b);`
- **Calling convention:** ARMv6K AAPCS (`-mfloat-abi=hard`).
  - `r0`: `s32 filter_a` (saved on stack via `push {r0, r1, r4-r11, lr}` at `[sp+0xA4]` after frame alloc)
  - `r1`: `s32 filter_b` (saved at `[sp+0xA8]`)
  - **Return:** `void` (epilogue `add sp, sp, #0x8c; vpop {d8, d9, d10}; add sp, sp, #8; pop {r4-r11, pc}`)
- **Stack frame:** `push {r0, r1, r4-r11, lr}; vpush {d8, d9, d10}; sub sp, sp, #0x8c` (44 + 24 + 140 = 208 bytes).

### Memory & Struct Effects
1. Iterates `0..camp_func_00248418()-1` over `ScriptEffectEntry* entry = camp_func_002483b8(index)`, stopping on `entry->filter_a == -1`.
2. Matches `entry->filter_a == filter_a` and (`entry->filter_a >= 0x64` or `entry->filter_b == filter_b`).
3. Searches up to 6 effect lists (A–F) and list G (`0x0030F6FC`/`0x002764D4`), using event-bit checks (`0x002C0BA8`) and state predicates (`0x00299064`, `0x0027DBD8`, `0x002762D0`, `0x002DF798`, `0x002F35CC`).
4. Emits draw commands via:
   - `script_vm_func_0024f460` (`"POLY"`, `sprite_mode == 1`): `r0..r3` (`id_word`, `handle`, `"POLY"`, `type_arg`), 15 stack words (`[sp+0x00..0x38]`), and **6** VFP floats `s0..s5` (`c16, c18, c1a, out_a, out_b, c1c`).
   - `script_vm_func_00263ee4` (`"BOX"` when `sprite_mode == 0`, or `"NA"` second pass when `sprite_mode == 1` and `type_arg in {0, 1, 2, 0xA, 0x2A}`): `r0..r3`, 15 stack words, and **7** VFP floats `s0..s6` (note `s6 = c1c`).
5. Updates `g_ScriptEffectTable_447a28` (`0x00447A28`, count + 5-byte `color` buffer at `+0x08`) and matching `ScriptEffectSlot` (`0x004A1264`, stride `0x178`, id at `+0x12C`): fields `+0x134`, `+0x138` (strcpy), `+0x15C`, `+0x15E`, `+0x160`, `+0x162`, `+0x164`, `+0x166`, `+0x168`, `+0x16E` (color copy via `0x002A7FC4`).

### Callees (30 external `BL` targets)
| Address | Symbol | Status (`functions.csv`) |
|---|---|---|
| `0x00248320` | `script_vm_func_00248320` | `matching` (`leaf_batch27_b.cpp`) |
| `0x00248358` | `script_vm_func_00248358` | `non_matching` (`leaf_batch30_b.cpp`) |
| `0x002483B8` | `camp_func_002483b8` | `non_matching` (`leaf_batch30_b.cpp`) |
| `0x00248418` | `camp_func_00248418` | `matching` (`leaf_batch26_b.cpp`) |
| `0x0024F460` | `script_vm_func_0024f460` | `matching` (`leaf_batch41_c.cpp`) |
| `0x0024F6E4` | `script_vm_func_0024f6e4` | `matching` (`leaf_batch39_a.cpp`) |
| `0x0025B8A8` | `script_vm_func_0025b8a8` | `matching` (`leaf_batch39_c.cpp`) |
| `0x00263EE4` | `script_vm_func_00263ee4` | `non_matching` (`leaf_batch41_c.cpp`) |
| `0x002762D0` | `script_vm_func_002762d0` | `matching` (`leaf_batch17_c.cpp`) |
| `0x0027636C` | `script_vm_func_0027636c` | `matching` (`leaf_batch24_b.cpp`) |
| `0x002764D4` | `script_vm_func_002764d4` | `non_matching` (`leaf_batch30_b.cpp`) |
| `0x0027DBD8` | `script_vm_func_0027dbd8` | `matching` (`leaf_batch18_c.cpp`) |
| `0x00287B10` | `script_vm_func_00287b10` | `matching` (`leaf_batch24_b.cpp`) |
| `0x00299064` | `script_vm_func_00299064` | `matching` (`leaf_batch18_b.cpp`) |
| `0x002A7FC4` | `engine_func_002a7fc4` | `matching` (`leaf_matching.cpp`) |
| `0x002BF86C` | `engine_func_002bf86c` | `matching` (`leaf_batch35_a.cpp`) — `AsdString_Strcpy` |
| `0x002C0BA8` | `script_vm_func_002c0ba8` | `matching` (`leaf_batch18_c.cpp`) — `Flag_CheckEventBit` |
| `0x002DF798` | `engine_func_002df798` | `matching` (`leaf_batch17_c.cpp`) |
| `0x002DFD94` | `script_vm_func_002dfd94` | `non_matching` (`leaf_batch32_c.cpp`) |
| `0x002E00F0` | `script_vm_func_002e00f0` | `matching` (`leaf_batch44_a.cpp`) |
| `0x002EABF4` | `script_vm_func_002eabf4` | `non_matching` (`leaf_batch46_a.cpp`) |
| `0x002EAE80` | `script_vm_func_002eae80` | `matching` (`leaf_batch44_a.cpp`) |
| `0x002EAFE4` | `script_vm_func_002eafe4` | `matching` (`leaf_batch14_c.cpp`) |
| `0x002F35CC` | `engine_func_002f35cc` | `matching` (`leaf_batch24_b.cpp`) |
| `0x00308C98` | `camp_func_00308c98` | `matching` (`leaf_batch33_a.cpp`) |
| `0x0030F6FC` | `camp_func_0030f6fc` | `matching` (`leaf_batch24_c.cpp`) |
| `0x00316FC4` | `camp_func_00316fc4` | `matching` (`leaf_batch20_c.cpp`) |
| `0x0031B8FC` | `camp_func_0031b8fc` | `matching` (`leaf_batch24_c.cpp`) |
| `0x00321AA4` | `camp_func_00321aa4` | `matching` (`leaf_batch24_c.cpp`) |
| `0x00324720` | `script_vm_func_00324720` | `matching` (`leaf_batch37_a.cpp`) |
| `0x00327074` | `script_vm_func_00327074` | `matching` (`leaf_batch37_a.cpp`) |

### Callers (7 `BL` sites, 0 pointer references)
- `src/script/script_exec.cpp`: `FlowScript_DispatchNativeCommands` (`0x001B8CDC`, `0x001B8DE0`, `0x001BF634`, `0x001BF668`)
- `src/engine/leaf_batch41_a.cpp`: `script_vm_func_002667b0` (`0x002667CC`)
- `src/engine/leaf_batch42_c.cpp`: `script_vm_func_00273de8` (`0x00273E28`, `0x00273E94`)

---

## 3. Readiness for C++ Implementation (Audit of Existing `_Draft`s)

1. **`script_vm_func_0024c828_Draft` (`src/script/script_blocks.cpp:82–475`):**
   - **Ready for promotion** (after differential validation). All 13 `command_id` cases, the `0x6D` actor sweep, `out_result` early exit, and all 28 `mode` cases (`0..0x1B`) match the disassembly.
   - Note: `src/engine/leaf_batch45_c.cpp:8092` should be updated to declare the 3rd `s32 param` parameter when `0024c828` is promoted.

2. **`script_vm_func_0027b8cc_Draft` (`src/script/script_blocks.cpp:575–1130`):**
   - **Needs 4 fixes before promotion** (discovered in `code.bin` disassembly):
     1. **7th float argument on `script_vm_func_00263ee4`:** Both `"BOX"` (`0x0027C208`) and `"NA"` (`0x0027C1A4`) pass `s6 = c1c` (`S16ToF32(entry->field_1c)`). `_Draft` only declares/passes 6 floats (`f0..f5`), omitting `f6` (`s6`).
     2. **`"NA"` pass `s0` argument (`0x0027C1B4`):** `s0` is `c16` (`s19`), **not** `out_b` (`_Draft` line 1034 passes `out_b` as `f0`).
     3. **`"NA"` `type_arg == 1` switch (`0x0027C150–0x0027C15C`):** When `na_type == 9`, `cmp r0, #9; movne r0, #0xb; bne #0x27c160; mov r0, #0xf` falls through to `0x0F` (same as `case 3`). `_Draft` lines 1014–1019 omit `case 9`, yielding `0x0B` instead of `0x0F`.
     4. **List B `field_0a == -1` & `SelectorFor` `kSkip`/`kSkip2` control flow:**
        - At `0x0027BAAC..0x0027BAB4`, when `field_04` or `field_06` fails on a List B row and `row->field_0a == -1`, the binary sets `direct_flag = 1`, `list_b_index = -1`, and jumps to `list_c_search` (`0x0027BB80`). `_Draft` only checks `field_0a == -1` after both flag checks pass.
        - At `0x0027BB68..0x0027BB6C`, `SelectorFor(row->field_1c)` values `0` and `1` jump to `0x0027C620` (`continue` outer loop, skipping the entire effect), **not** to `list_c_search` with `direct_flag = 1` as in `_Draft` lines 713–720.
