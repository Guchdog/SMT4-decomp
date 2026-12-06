# H18 Contract: `src/camp/unite_extras.cpp` Remaining Naked Functions

Verified against `extracted/exefs/code.bin` (image base `0x00100000`, size `3,633,152` bytes), `config/functions.csv`, `include/camp/unite_extras.h`, and `src/camp/unite_extras.cpp`. All five `.word` blocks in `src/camp/unite_extras.cpp` match `code.bin` byte-for-byte.

## Summary

| Symbol | VA Range (excl.) | `code.bin` Offset | Size (B / words) | Naked Lines | `*_Decompiled` Lines | Callers / Refs |
|---|---|---|---|---|---|---|
| `bibleDevil_func_003a7ad8` | `0x003A7AD8`–`0x003A7D74` | `0x002A7AD8`–`0x002A7D74` | `668` (`167`) | `605`–`629` | `305`–`380` | Vtable ptr `0x0042201C` |
| `bibleLegionSkill_func_003ab770` | `0x003AB770`–`0x003AB9C0` | `0x002AB770`–`0x002AB9C0` | `592` (`148`) | `635`–`657` | `387`–`441` | Vtable ptr `0x004220A0` |
| `bibleLegionDraw_func_003ad300` | `0x003AD300`–`0x003AD554` | `0x002AD300`–`0x002AD554` | `596` (`149`) | `663`–`685` | `448`–`506` | `bl` `0x001D0894`, `0x003AB90C` |
| `UniteCtrl_func_003c9ebc` | `0x003C9EBC`–`0x003CA154` | `0x002C9EBC`–`0x002CA154` | `664` (`166`) | `691`–`715` | `513`–`598` | `blne` `0x001F3024`, `0x0028BB9C` |
| `unite_func_0022d5c8` | `0x0022D5C8`–`0x0022D944` | `0x0012D5C8`–`0x0012D944` | `892` (`223`) | `721`–`752` | `173`–`298` | `bl` `0x003A7C30`, `0x003A7F5C`, `0x003A8380` |

---

## 1. `bibleDevil_func_003a7ad8` (`0x003A7AD8`)

### Identity & Bounds
- **Symbol**: `smt4::camp::bibleDevil_func_003a7ad8(UniteExtrasWork*)` (`config/functions.csv:9462`, `matching`, `668` B)
- **Code**: `0x003A7AD8`–`0x003A7CE8` (ARM mode; tail branch at `0x003A7CE4`)
- **Literal Pool**: `0x003A7CE8`–`0x003A7D74` (`"c:\\SMT4\\XRD686\\sdds4\\program\\bible\\bibleDevil.cpp"`, `&g_BibleDevilManager` `0x0043D9C8`, `0x003AAF30`, `0x003AAF08`, `"BIBLE DEVIL CALC"`, `0x003AC958`, `"BIBLE DEVIL UP"`, `0x003ACC74`, `"BIBLE DEVIL DOWN"`, vtable `0x0042207C`, `0x0000040E`, `0x323232FF`)

### ABI & Callers
- **Calling Convention**: ARM AAPCS (`push {r4-r10, lr}; sub sp, sp, #0x10`).
- **Signature**: `void bibleDevil_func_003a7ad8(UniteExtrasWork* work)` (`r0` = `work`). Tail-calls `camp_func_0022d33c(work)` (`b #0x22d33c` at `0x003A7CE4`).
- **Callers**: Zero direct `bl`/`b` callers; referenced via vtable slot at `0x0042201C` (`+0x04` of vtable `0x00422018`).

### Semantics & Struct Effects
Matches `bibleDevil_func_003a7ad8_Decompiled` (`src/camp/unite_extras.cpp:305–380`):
1. Initializes `work->sort_mode = 1` (`+0x5A5`), `work->completion = 0` (`+0x94`), `work->field_a5b2 = -1` (`+0xA5B2`), `work->field_a5b0 = 0` (`+0xA5B0`).
2. Calls `unite_func_0022e490(&work->list)`, invokes `work->vtable[8](work)` (`+0x20`), and calls `camp_func_0029e01c(2)`.
3. Allocates a 4-byte handle via `AsdMem_Alloc(0x100, 0x100, 0, 4, 1)`, stores it in `g_BibleDevilManager.work_handle` (`0x0043D9C8`), sets `handle[0] = work`, and registers three tasks:
   - `work->calc_task = AsdTask_CreateCalc("BIBLE DEVIL CALC", 2, 0, 0, 0x003AAF08, 0x003AAF30, &handle)` (`+0x04`)
   - `work->draw_up_task = AsdTask_CreateDraw("BIBLE DEVIL UP", 0x6F, 1, 0, 0x003AC958, 0, &handle, work->calc_task)` (`+0x08`)
   - `work->draw_down_task = AsdTask_CreateDraw("BIBLE DEVIL DOWN", 0xE6, 1, 0, 0x003ACC74, 0, &handle, work->calc_task)` (`+0x0C`)
4. Initializes rect `work + 0xC8` via `unite_func_00232800(..., 0x140, 0, 0x1D)`.
5. Allocates `0x68`-byte `UniteUiList` via `AsdMemory_func_002c23f8(0x68)`, constructs with `unite_func_002333bc`, overwrites vtable to `0x0042207C`, stores in `work->ui_list` (`+0x590`), and sets `ui_list[+0x64] = work + 0xC8`.
6. Calls `unite_func_0022d5c8(work)`, `unite_func_003aad60(work->selected_ids)`, `unite_func_0022df7c(work->selected_ids, 0)`, then marks up to `unite_func_002338ac(work + 0x20)` non-zero `work->list.entries[i].demon_id` values via `unite_func_0022df7c`.
7. Calls `unite_func_00233600(work + 0xDC)`, `unite_func_00233804(&work->result_rows, 0x1D, 0x40E, min(work->result_count, 10))`, sets `work->result_rows.enabled = 1` (`+0x56C`), calls `camp_func_0029f10c(0, 0x323232FF)`, clears `work->field_014 = 0` and `work->field_018 = 0`, calls `unite_func_002e32c8()`, sets `g_BibleDevilManager.field_04 = -1`, and tail-calls `camp_func_0022d33c(work)`.

### Callees (16)
`unite_func_0022e490`, `camp_func_0029e01c`, `AsdMem_Alloc` (`0x002C4B84`), `AsdTask_CreateCalc` (`0x002C5978`), `AsdTask_CreateDraw` (`0x002C4C00`), `unite_func_00232800`, `AsdMemory_func_002c23f8`, `unite_func_002333bc`, `unite_func_0022d5c8`, `unite_func_003aad60`, `unite_func_0022df7c`, `unite_func_002338ac`, `unite_func_00233600`, `unite_func_00233804`, `camp_func_0029f10c`, `unite_func_002e32c8`, tail `camp_func_0022d33c`.

---

## 2. `bibleLegionSkill_func_003ab770` (`0x003AB770`)

### Identity & Bounds
- **Symbol**: `smt4::camp::bibleLegionSkill_func_003ab770(UniteExtrasWork*)` (`config/functions.csv:9529`, `matching`, `592` B)
- **Code**: `0x003AB770`–`0x003AB920` (ARM mode)
- **Literal Pool**: `0x003AB920`–`0x003AB9C0` (`"c:\\SMT4\\XRD686\\sdds4\\program\\bible\\bibleLegionSkill.cpp"`, `&g_BibleLegionSkillManager` `0x0043D9F8`, `0x003AD05C`, `0x003AD034`, `"BIBLE LEGIONSKILL CALC"`, `0x003AD288`, `"BIBLE LEGIONSKILL UP"`, `0x003AD588`, `"BIBLE LEGIONSKILL DOWN"`, vtable `0x0042207C`, `0x0000040E`, `0x323232FF`)

### ABI & Callers
- **Calling Convention**: ARM AAPCS (`push {r4, r6-r8, lr}; sub sp, sp, #0x14`).
- **Signature**: `void bibleLegionSkill_func_003ab770(UniteExtrasWork* work)` (`r0` = `work`; `r0` is not set before `pop {r4, r6-r8, pc}`).
- **Callers**: Zero direct `bl`/`b` callers; referenced via vtable slot at `0x004220A0` (`+0x04` of vtable `0x0042209C`).

### Semantics & Struct Effects
Matches `bibleLegionSkill_func_003ab770_Decompiled` (`src/camp/unite_extras.cpp:387–441`):
1. Clears `work->field_014 = 0`, `work->field_018 = 0`, `work->completion = 0`, `work->field_a5b0 = 0`, resets `work->list` via `unite_func_0022e490`, calls `work->vtable[8](work)`, and calls `engine_func_003acd48()`.
2. Allocates 4-byte handle (`AsdMem_Alloc(0x100, 0x100, 0, 4, 1)`), stores in `g_BibleLegionSkillManager.work_handle` (`0x0043D9F8`), sets `handle[0] = work`, and creates `calc_task` (`0x003AD034` / `0x003AD05C`), `draw_up_task` (`0x003AD288`), and `draw_down_task` (`0x003AD588`).
3. Initializes `work + 0xC8` (`unite_func_00232800`), `work + 0xDC` (`unite_func_00233600`, `shop_func_002333d4` for slots `0` and `1`), and `work->ui_list` (`AsdMemory_func_002c23f8(0x68)`, `unite_func_002333bc`, vtable `0x0042207C`, `+0x64 = work + 0xC8`).
4. Calls `unite_func_003ab0d0(work)`, `unite_func_00233804(&work->result_rows, 0x1D, 0x40E, 0xA)`, sets `work->result_rows.enabled = 1`, calls `camp_func_0029f10c(0, 0x323232FF)`, calls `bibleLegionDraw_func_003ad300()`, and sets `work->field_014 = 1`, `work->field_018 = 0`.

### Callees (14)
`unite_func_0022e490`, `engine_func_003acd48`, `AsdMem_Alloc`, `AsdTask_CreateCalc`, `AsdTask_CreateDraw`, `unite_func_00232800`, `unite_func_00233600`, `shop_func_002333d4`, `AsdMemory_func_002c23f8`, `unite_func_002333bc`, `unite_func_003ab0d0`, `unite_func_00233804`, `camp_func_0029f10c`, `bibleLegionDraw_func_003ad300`.

---

## 3. `bibleLegionDraw_func_003ad300` (`0x003AD300`)

### Identity & Bounds
- **Symbol**: `smt4::camp::bibleLegionDraw_func_003ad300()` (`config/functions.csv:9577`, `matching`, `596` B)
- **Code**: `0x003AD300`–`0x003AD4E8` (ARM mode, VFP `vpush {d8}`)
- **Literal Pool**: `0x003AD4E8`–`0x003AD554` (`&g_BibleLegionDrawManager` `0x0043D9E0`, `1.0f` `0x3F800000`, `0x00000339`, `"c:\\SMT4\\XRD686\\sdds4\\program\\bible\\bibleLegionDraw.cpp"`, `0x00000474`, `0.0f`, `-3.0f` `0xC0400000`, `0x003AC6A0`, `"LegionDrawUp CALC"`, `0x00402450`)

### ABI & Callers
- **Calling Convention**: ARM AAPCS + VFP (`push {r4-r8, lr}; vpush {d8}; sub sp, sp, #0x20`).
- **Signature**: `void bibleLegionDraw_func_003ad300()` (no arguments; leaves `mgr->draw_ref_count` in `r0`, ignored by both callers).
- **Callers**:
  - `0x001D0894` (`bl #0x3ad300`; `r0` immediately overwritten by `add r0, r4, #0x240`)
  - `0x003AB90C` (`bl #0x3ad300` in `bibleLegionSkill_func_003ab770`; `r0` unused)

### Semantics & Struct Effects
Matches `bibleLegionDraw_func_003ad300_Decompiled` (`src/camp/unite_extras.cpp:448–506`):
1. If `g_BibleLegionDrawManager.draw_ref_count > 0` (`s8` at `0x0043D9E0`), increments `draw_ref_count` and returns.
2. If `g_BibleLegionDrawManager.work == nullptr`, allocates `0x474` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x474, 1)`, stores in `mgr->work`, initializes scalar/float fields (`field_274 = 0.0f`, `field_278 = 0.0f`, `field_27c = 1.0f`, `field_280 = -3.0f`, `field_288/28a = Random_Range(0xC8) + 0x64`), and zeroes `block_290` (`0x1E0` bytes via `AsdMem_Zero`).
3. Creates `work->calc_task = AsdTask_CreateCalc("LegionDrawUp CALC", 2, 0, 0, 0x003AC6A0, 0, 0)`.
4. Calls `UiSpriteGroup_Init(work + 0x20)` and `UiSpriteGroup_BindTable(work + 0x20, 0x00402414, 0x24, 0x00402438, 0x18, 0, 0, 0, 0, 0x00402450, 0x70)`.
5. Loops `i = 0..1` initializing 4 sprite nodes (`work + 0x40`, `0x158`, `0xCC`, `0x1E4`) via `camp_func_002bdb2c(..., 0x23, 0, work + 0x20, 1.0f, 0x15)` and `battle_func_002af854(..., 0/1, 0)`.
6. Increments `g_BibleLegionDrawManager.draw_ref_count`.

### Callees (8)
`AsdMem_Alloc`, `Random_Range` (`0x002C0BCC`), `AsdMem_Zero` (`0x002C4B30`), `AsdTask_CreateCalc`, `UiSpriteGroup_Init` (`0x002C3344`), `UiSpriteGroup_BindTable` (`0x002C32F8`), `camp_func_002bdb2c`, `battle_func_002af854`.

---

## 4. `UniteCtrl_func_003c9ebc` (`0x003C9EBC`)

### Identity & Bounds
- **Symbol**: `smt4::camp::UniteCtrl_func_003c9ebc(UniteCtrlRoster*)` (`config/functions.csv:9913`, `matching`, `664` B)
- **Code**: `0x003C9EBC`–`0x003CA114` (ARM mode)
- **Literal Pool**: `0x003CA114`–`0x003CA154` (`"c:\\SMT4\\XRD686\\sdds4\\program\\gamedata\\unite\\UniteCtrl.cpp"`, comparator `func_00219600` `0x00219600`)

### ABI & Callers
- **Calling Convention**: ARM AAPCS (`push {r4-r9, lr}; sub sp, sp, #0x44`).
- **Signature**: **`UniteCtrlRoster* UniteCtrl_func_003c9ebc(UniteCtrlRoster* roster)`**
  - **CRITICAL ABI NOTE**: `0x003CA10C` executes `mov r0, r5; pop {r4-r9, pc}` — this is a C++ constructor returning `this` (`roster`) in `r0`. Currently `include/camp/unite_extras.h:377` and `UniteCtrl_func_003c9ebc_Decompiled` declare it returning `void`; **both callers consume `r0`**:
    - `0x001F3024`: `AsdMemory_func_002c23f8(0x180)` -> `cmp r0, #0; blne #0x3c9ebc; str r0, [r4]`
    - `0x0028BB9C`: `AsdMemory_func_002c23f8(0x180)` -> `cmp r0, #0; blne #0x3c9ebc; str r0, [r1, r5]; mov r1, #1; strb r1, [r0, #0x142]`

### Semantics & Struct Effects
Matches `UniteCtrl_func_003c9ebc_Decompiled` (`src/camp/unite_extras.cpp:513–598`), plus returning `roster`:
1. Fetches TBB table `Tbb_GetGlobalSubTable(0, 0)`, calls `Tbb_GetPayloadData(table)` (discarded), and gets `row_count = Tbb_GetRowCount(table)`.
2. Zeroes `local_counts[0x38]` (`sp + 8`) and `roster->counts[0x38]` (`+0x000..+0x038`).
3. Counts rows `0..row_count-1` via `Battle_GetTalkEntry(i)` where `row->race < 0x38` and `(row->flags & 1) != 0`.
4. Allocates `roster->counts[i] * 4` bytes via `AsdMem_Alloc(0x100, 0x100, 0, count << 2, 1)` into `roster->buckets[i]` (`+0x038..+0x118`, `nullptr` if count is `0`).
5. Populates each `UniteCtrlEntry` `{demon_id = row->id, field_02 = row->field_03}` in table order.
6. Sorts each non-empty bucket with `qsort` at `0x002B7F0A` (Thumb entry, `blx #0x2b7f0a`) using comparator `0x00219600`.
7. Clears tail fields `+0x118..+0x17C` (`field_134 &= 0x03FF`, `field_138 = 0xFFFF`, `field_13a = 0xFFFF`) and returns `roster`.

### Callees (6 + comparator)
`Tbb_GetGlobalSubTable` (`0x002C0EC4`), `Tbb_GetPayloadData` (`0x002C0E9C`), `Tbb_GetRowCount` (`0x002C0E4C`), `Battle_GetTalkEntry` (`0x002B9364`), `AsdMem_Alloc` (`0x002C4B84`), `camp_func_002b7f08` (`blx #0x2b7f0a`, Thumb `qsort` entry), comparator `func_00219600`.

---

## 5. `unite_func_0022d5c8` (`0x0022D5C8`)

### Identity & Bounds
- **Symbol**: `smt4::camp::unite_func_0022d5c8(UniteExtrasWork*)` (`config/functions.csv:3253`, `matching`, `892` B)
- **Code**: `0x0022D5C8`–`0x0022D93C` (ARM mode; tail branch `b #0x2c583c` at `0x0022D7BC`)
- **Literal Pool**: `0x0022D93C`–`0x0022D944` (`0x000004FF`, `0x0000040E`)

### ABI & Callers
- **Calling Convention**: ARM AAPCS (`push {r4-r11, lr}; sub sp, sp, #0x34`).
- **Signature**: `void unite_func_0022d5c8(UniteExtrasWork* work)` (`r0` = `work`; sets `r0 = 0` and tail-calls `AsdSound_GetTableEntry(0)`).
- **Callers**:
  - `0x003A7C30` (`bl #0x22d5c8` in `bibleDevil_func_003a7ad8`; `r0` unused)
  - `0x003A7F5C` (`bl #0x22d5c8`; `r0` unused)
  - `0x003A8380` (`bl #0x22d5c8`; `r0` unused)

### Semantics & Struct Effects
Matches `unite_func_0022d5c8_Decompiled` (`src/camp/unite_extras.cpp:173–298`):
1. Clears `work->ui_list` (`shop_func_002339e8`) and `work->result_rows` (`shop_func_002339ac`), then resets `work->list` (`unite_func_0022e490`).
2. **If `work->list_mode == 1`** (Legion roster path, `0x0022D7C0`–`0x0022D938`):
   - Walks `base = camp_func_002a8a08()`, `roster_count = base[0x910B]`, indices `slot = (s8)base[0x90F0 + i]` (`>= 0`), skipping records where `camp_func_002cd2cc(base + 0x90 + slot * 0x604) != 0`.
   - Builds `UnitePickEntry` (`camp_func_0022e310(..., 1)`, `camp_func_0029d100`), appends via `unite_func_0022e2ec`, sets `list->capacity = 0x18`, calls `unite_func_002338c4(work + 0x20, 0xA, list->count, 0, 1, 1)`, sets `work->result_field_02d = 1`.
   - Scans demon IDs `1..0x4FF` (`Battle_GetTalkEntry`, `flags & 1`, `camp_func_0029ed08`), sets `work->completion = unite_func_003ad8c0(available, total)`, calls `AsdSound_GetTableEntry(0)`.
3. **Else** (compendium path, `0x0022D610`–`0x0022D764`):
   - Scans demon IDs `1..0x4FF`, counts `available` (`flags & 1`), appends entries where `camp_func_0029ed08(id) != 0` (`camp_func_0022e310(..., 0)`, `camp_func_0029d100`, `unite_func_0022e2ec`), sets `list->capacity = available`.
   - If `list->count != 0`, maps `camp_func_002a0fac() + 0xF` sort selector (`1->6, 2->4, 3->0x16, 7->0x18`, else resets low 7 bits to `1` and uses `6`; `+1` if bit 7 set) and sorts via `unite_func_0022e290(list, sort_mode)`.
   - Calls `unite_func_002338c4(work + 0x20, 0xA, list->count, 0, 1, 1)`, sets `work->result_field_02d = 1`, `work->completion = unite_func_0022e244(list)`, calls `AsdSound_GetTableEntry(0)`.
4. **Shared tail (`0x0022D768`–`0x0022D7BC`)**:
   - Calls `ui_list->vtable[2](work + 0x20)`, ORs `ui_list->flags |= 0x1000`, updates `work->result_rows` (`unite_func_00233804(..., 0x1D, 0x40E, min(work->result_count, 10))`), sets `work->result_rows.enabled = 1`, and tail-calls `AsdSound_GetTableEntry(0)`.

### Callees (16)
`shop_func_002339e8`, `shop_func_002339ac`, `unite_func_0022e490`, `camp_func_002a8a08`, `camp_func_002cd2cc`, `Battle_GetTalkEntry`, `camp_func_0029ed08`, `camp_func_0022e310`, `camp_func_0029d100`, `unite_func_0022e2ec`, `camp_func_002a0fac`, `unite_func_0022e290`, `unite_func_002338c4`, `unite_func_0022e244`, `unite_func_003ad8c0`, `unite_func_00233804`, `AsdSound_GetTableEntry` (`0x002C583C`).

---

## 6. Readiness for C++ Implementation

**Ready for C++ reconstruction**, with the following action items for the implementer:
1. **Fix `UniteCtrl_func_003c9ebc` return type**: Change `void` to `UniteCtrlRoster*` in `include/camp/unite_extras.h` and `src/camp/unite_extras.cpp` (`return roster;`), as both `code.bin` callers (`0x001F3024`, `0x0028BB9C`) store `r0`.
2. **Replace naked bodies with `*_Decompiled` implementations**: All five `*_Decompiled` functions in `src/camp/unite_extras.cpp` already match the disassembled control flow, struct offsets, and callees.
3. **Thumb interworking**: `UniteCtrl_func_003c9ebc` calls `qsort` at Thumb entry `0x002B7F0A` (`camp_func_002b7f08` in `config/functions.csv` starts at `0x002B7F08`, which is the previous function's `pop` epilogue; ensure the function pointer or symbol resolves to the Thumb entry).
4. **Globals**: `g_BibleDevilManager` (`0x0043D9C8`), `g_BibleLegionDrawManager` (`0x0043D9E0`), and `g_BibleLegionSkillManager` (`0x0043D9F8`) are already declared/defined in `include/camp/unite_extras.h` and `src/camp/unite_extras.cpp`.
