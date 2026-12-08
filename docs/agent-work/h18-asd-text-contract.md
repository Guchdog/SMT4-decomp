# H18 `src/engine/asd_text.cpp` Naked Functions Contract

Reconnaissance of the 8 remaining `__attribute__((naked))` functions in `src/engine/asd_text.cpp` against `extracted/exefs/code.bin` (base `0x00100000`) and `config/functions.csv`.

All 7 `.word`-encoded `asm volatile` blocks in `src/engine/asd_text.cpp` match `extracted/exefs/code.bin` byte-for-byte over their `config/functions.csv` spans, and `AsdFont_func_0010a588` matches its `0x0010a588..0x0010a620` disassembly. None of the 8 spans contain trailing foreign helpers or veneers.

## Summary

| Function | Address | Ledger Size | True Body + Pool/Str | End (Ledger) | Callers | Existing Draft in `asd_text.cpp` | Readiness |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `AsdFont_func_0010a588` | `0x0010a588` | 152 B (`0x98`) | 152 B (`0x0010a588..0x0010a620`) | `0x0010a620` | 1 (`BL`) | None | Ready |
| `AsdFont_func_002c4710` | `0x002c4710` | 1004 B (`0x3ec`) | 1004 B (`0x002c4710..0x002c4afc`) | `0x002c4afc` | 6 (`BL`) | `AsdFont_func_002c4710_Decompiled` (lines 142–301) | Ready |
| `AsdText_func_00286c5c` | `0x00286c5c` | 1596 B (`0x63c`) | 1596 B (`0x00286c5c..0x00287298`) | `0x00287298` | 4 (`BL`) | `AsdText_func_00286c5c_Decompiled` (lines 379–583) | Ready |
| `AsdText_func_00296de0` | `0x00296de0` | 280 B (`0x118`) | 280 B (`0x00296de0..0x00296ef8`) | `0x00296ef8` | 27 (`BL`) | `AsdText_func_00296de0_Decompiled` (lines 695–731) | **Draft fix needed**: variadic `fmt, ...` + Thumb `vsnprintf` (`0x002b2574`), not `ConvertName` |
| `message_func_002c4c2c` | `0x002c4c2c` | 508 B (`0x1fc`) | 508 B (`0x002c4c2c..0x002c4e28`) | `0x002c4e28` | 3 (`BL`) | None | Ready |
| `AsdListBox_func_002272d0` | `0x002272d0` | 172 B (`0xac`) | 172 B (`0x002272d0..0x0022737c`) | `0x0022737c` | 16 (`BL`) | None | Ready |
| `AsdListBox_func_0025c550` | `0x0025c550` | 628 B (`0x274`) | 628 B (`0x0025c550..0x0025c7c4`) | `0x0025c7c4` | 15 (`BL`) | `AsdListBox_func_0025c550_Decompiled` (lines 960–1055) | Ready |
| `AsdListBox_func_00263408` | `0x00263408` | 300 B (`0x12c`) | 300 B (`0x00263408..0x00263534`) | `0x00263534` | 6 (`BL`) | None | Ready |

---

## 1. `AsdFont_func_0010a588` (`0x0010a588`)

- **Bounds**: `0x0010a588..0x0010a620` (152 B / `0x98`).
  - Code: `0x0010a588..0x0010a5dc` (84 B).
  - Literal pool & strings (`"SJIS\0\0\0\0"`, `0x00464a70`, `0x00000269`, `"c:\SMT4\XRD686\AsdSDK\Source\Gfx\Font\AsdFont.cpp\0"`): `0x0010a5dc..0x0010a620` (68 B).
- **Signature / ABI**: `void AsdFont_func_0010a588(s32 count)` (ARM, in `smt4::engine`).
  - `r0 = count`, `void` return.
- **Callers** (1):
  - `0x00102aac` (`ui_func_00102aa0+0xc`, `BL`).
- **Callees** (2):
  - `0x00100238` (`Crt_SetEncoding`, Thumb `blx`): called with `(2, "SJIS")`.
  - `0x002c54f0` (`AsdMem_AllocAlign`): called with `(0x100, 0x100, 0, count * 0x2c, 1)`.
- **Memory / Struct Effects**:
  - Mutates `g_AsdFontManager` (`0x00464a70`): sets `count` (`+0x04`) and `entries` (`+0x00`) to the allocated `count * 0x2c` buffer.
- **Implementation Notes**:
  - Straightforward 3-statement C++ implementation.

---

## 2. `AsdFont_func_002c4710` (`0x002c4710`)

- **Bounds**: `0x002c4710..0x002c4afc` (1004 B / `0x3ec`).
  - Code + inline 12-entry jump table (`0x002c48a8..0x002c48d8`): `0x002c4710..0x002c4a94` (900 B).
  - Literal pool & string (`0x00464a70`, `0xb9b1b6ba`, `0x0000010d`, `"c:\SMT4\XRD686\AsdSDK\Source\Gfx\Font\AsdFont.cpp\0"`, format/GL constants): `0x002c4a94..0x002c4afc` (104 B).
- **Signature / ABI**: `int AsdFont_func_002c4710(u32 index, const void* data)` (ARM, in `smt4::engine`).
  - `r0 = index`, `r1 = data`. Returns `0` (invalid table/index) or `1` (success) in `r0`.
- **Callers** (6):
  - `0x00102ac0`, `0x00102ad4`, `0x00102ae8`, `0x00102afc`, `0x00102b10`, `0x00102b24` (all `BL` in `ui_func_00102aa0`).
- **Callees** (8 direct + 1 virtual):
  - `0x002c0a6c` (`AsdRef_Dec`), `0x002c4360` (`AsdMem_Free`), `0x002c23f8` (`AsdMemory_func_002c23f8`)
  - `0x00121d58` (`AsdFont_CreateInfo`), `0x00121b80` (`AsdFont_Parse`)
  - `0x002c54f0` (`AsdMem_AllocAlign`), `0x002bd940` (`AsdTexture_Create`), `0x002bd730` (`AsdTexture_Finalize`)
  - Virtual: `entry->info->vtable[1]` (`+0x04` destructor via `blx r1`).
- **Memory / Struct Effects**:
  - Indexes `g_AsdFontManager.entries[index]` (`0x2c`-byte `AsdFontEntry`).
  - Frees any prior `textures` (`+0x0c`), `info` (`+0x08`), `resource` (`+0x00`), and clears `chunk` (`+0x04`).
  - Allocates `0x18`-byte `AsdFontInfo`, parses `data`, scans chunks for `"FINF"` (`0x464e4946`, checked via `adds r5, r5, #0xb9b1b6ba`), allocates `glyph_count * 4` texture pointer array, maps `header->format` (`0..11`) to `field_18`/`field_1c`/`field_20`/`encoding` (`2` if `field_18 == 0x6756`, else `1`), and creates/finalizes `glyph_count` `AsdFontTexture` objects.
- **Implementation Notes**:
  - `AsdFont_func_002c4710_Decompiled` (lines 142–301) matches the disassembly and is ready for promotion.

---

## 3. `AsdText_func_00286c5c` (`0x00286c5c`)

- **Bounds**: `0x00286c5c..0x00287298` (1596 B / `0x63c`).
  - Code + embedded literal pool (`0x00287018..0x00287074`) + trailing literal pool (`0x00287290..0x00287298`): 1596 B.
- **Signature / ABI**: `void AsdText_func_00286c5c(AsdText* text, s32 font_id, s32 mode, s32 width, s32 height, const char* utf8)` (ARM, in `smt4::engine`).
  - `r0 = text`, `r1 = font_id`, `r2 = mode`, `r3 = width`, `[sp_entry+0] = height`, `[sp_entry+4] = utf8`.
- **Callers** (4):
  - `0x00296dd4` (`script_vm_func_00296d8c+0x48`), `0x00296ea8` (`AsdText_func_00296de0+0xc8`), `0x00390550` (`engine_func_003903d4+0x17c`), `0x00390770` (`engine_func_003903d4+0x39c`).
- **Callees** (9 direct + 2 virtual):
  - `0x002aed40` (`AsdFont_GetEntry`), `0x002c4360` (`AsdMem_Free`), `0x001eb498` (`AsdText_Utf8ToCodes`), `0x002d602c` (`AsdText_SerializeCodes`), `0x002c4b84` (`AsdMem_Alloc`), `0x002ae6b0` (`AsdText_IsControlCode`), `0x00248130` (`AsdFont_GetGlyph`), `0x002b3398` (`AsdText_UpdateLayout`), `0x00210878` (`AsdText_ClearGlobalState`, tail-call `b`)
  - Virtual on `AsdFontInfo::vtable`: `+0x40` (`store`) and `+0x44` (`has_glyph`).
- **Memory / Struct Effects**:
  - Initializes `AsdText` fields (`mode`, `scale_x`, `scale_y`, `font`/`font2`/`font3`, clears `flags & 0x10` and `field_08..b0`), frees any prior `glyphs`.
  - If `utf8[0] != 0`, decodes via `g_AsdTextDecodeBuffer` (`0x004daf08`) and `g_AsdTextCodeBuffer` (`0x004dcf08`), allocates `count * 0x20` `AsdTextGlyph` array, and populates glyph shapes/bitmaps and control-code expansions using `g_AsdTextCodes` (`0x00464d48`), `g_AsdTextCodeTable` (`0x004daee8`), `g_AsdTextCodeChars` (`0x004def18`), and `g_AsdTextCodeCounts` (`0x004def28`).
  - When `mode == -1`, polls `AsdText_UpdateLayout(text)` until non-zero, then tail-calls `AsdText_ClearGlobalState()`.
- **Implementation Notes**:
  - `AsdText_func_00286c5c_Decompiled` (lines 379–583) matches the disassembly and is ready for promotion.

---

## 4. `AsdText_func_00296de0` (`0x00296de0`)

- **Bounds**: `0x00296de0..0x00296ef8` (280 B / `0x118`).
  - Code: `0x00296de0..0x00296ec0` (224 B).
  - String & literal pool (`"c:\SMT4\XRD686\AsdSDK\Source\Gfx\Text\AsdText.cpp\0"`, `0x00000ffd`): `0x00296ec0..0x00296ef8` (56 B).
- **Signature / ABI**: `void AsdText_func_00296de0(AsdText* text, s32 font_id, s32 mode, s32 width, s32 height, const char* fmt, ...)` (ARM, variadic, in `smt4::engine`).
  - `r0 = text`, `r1 = font_id`, `r2 = mode`, `r3 = width`, `[sp_entry+0] = height`, `[sp_entry+4] = fmt`, `[sp_entry+8..] = ...` (`va_list` formed via `add r3, sp, #0x38` = `sp_entry + 8`).
- **Callers** (27):
  - `0x0025359c` (`engine_func_00253538`), `0x0026f1ac..0x0026f22c` (3 in `engine_func_0026f17c`), `0x0026f4c4..0x0026f9c0` (16 in `engine_func_0026f480`), `0x0028ea04` (`engine_func_0028e974`), `0x002901e8` (`script_vm_func_002900b0`), `0x002d7bd0..0x002d7bf8` (2 in `CommonBg_func_002d7b48`), `0x00382da8..0x00382ecc` (3 in `engine_func_00382a88`).
- **Callees** (5):
  - `0x002c4b84` (`AsdMem_Alloc`): allocates `0x1000`-byte scratch buffer (`0x100, 0x100, 0, 0x1000, 0`).
  - `0x002c3290` (`AsdString_Length`): called on `fmt` (unused) and on formatted `buffer`.
  - `0x002b2574` (Thumb `vsnprintf(char* dst, u32 size, const char* fmt, va_list ap)`): called with `(buffer, 0x1000, fmt, va_list)`.
  - `0x00286c5c` (`AsdText_func_00286c5c`): called with `(text, font_id, mode, width, height, buffer)`.
  - `0x002c4360` (`AsdMem_Free`): tail-called (`b`) to free `buffer`.
- **Memory / Struct Effects**:
  - Formats `fmt` + variadic args into a temporary `0x1000`-byte buffer, sets `buffer[0xfff] = 0`, appends `{0xff, 0xff, 0xff, 0x00}` at `min(strlen(buffer), 0xffc)`, forwards to `AsdText_func_00286c5c`, and frees `buffer`.
- **Implementation Notes**:
  - **Existing draft bug**: `AsdText_func_00296de0_Decompiled` (lines 695–731) and `include/engine/asd_text.h` (lines 272–273) treat `AsdText_func_00296de0` as non-variadic and misidentify `0x002b2574` as `AsdText_ConvertName(buffer, 0x1000, utf8, conv_state)` with a zeroed `conv_state[2]`. In reality `0x002b2574` is Thumb `vsnprintf`, and `AsdText_func_00296de0` must be declared/implemented with `const char* fmt, ...` + `va_list`.

---

## 5. `message_func_002c4c2c` (`0x002c4c2c`)

- **Bounds**: `0x002c4c2c..0x002c4e28` (508 B / `0x1fc`).
  - Code: `0x002c4c2c..0x002c4db8` (396 B).
  - Literal pool & strings (`"c:\SMT4\XRD686\sdds4\program\font\message.cpp\0"`, `0xa3c`, `0x320202ff`, `0.0f`, `0x646464ff`, `0x00114374`, `"MESS_C\0"`, `0x00116954`, `"MESS_U LEFT\0"`, `"MESS_U RIGHT\0"`, `0x00403ea0`): `0x002c4db8..0x002c4e28` (112 B).
- **Signature / ABI**: `void* message_func_002c4c2c()` (ARM, in `smt4::ui`).
  - 0 arguments, returns `Message*` in `r0`.
- **Callers** (3):
  - `0x0010288c`, `0x00102898`, `0x001028a4` (all `BL` in `ui_func_00102848`).
- **Callees** (11):
  - `0x002c4b84` (`AsdMem_Alloc`), `0x002c4b30` (`AsdMem_Zero`), `0x002bc2c4` (`AsdText_ResetGlobals`)
  - `0x002bda1c` (`AsdScriptText_Create`), `0x002bda10` (`AsdScriptText_SetColor`), `0x001182c0` (`AsdScriptText_SetPlacement`), `0x002bda00` (`AsdScriptText_SetChannels`)
  - `0x002c5978` (`AsdTask_CreateCalc`), `0x002c4c00` (`AsdTask_CreateDraw`)
  - `0x002c3344` (`UiSpriteGroup_Init`), `0x002c32f8` (`UiSpriteGroup_BindTable`)
- **Memory / Struct Effects**:
  - Allocates and zeroes `0xA3C`-byte `Message`; sets `field_a11 = 0x14`, clears `field_08/32/33/34/35/7d/7e`, sets `field_a26 = 1`, `field_a38 = -2`.
  - Resets text globals, creates `Message::text` (`+0x04`) via `AsdScriptText_Create(0)` and configures color `0x320202ff`, placement `(3, -1, 0.0f)`, and channels `(0, 0x646464ff, 0.0f)`.
  - Creates calc task `"MESS_C"` (tag `2`, callback `0x00114374`, work `msg`) stored in `Message::ui` (`+0x00`), plus two draw tasks `"MESS_U LEFT"` (tag `0x81`, callback `0x00116954`) and `"MESS_U RIGHT"` (tag `0xDF`, callback `0x00116954`).
  - Initializes `Message::layout` (`+0xA4`) with `UiSpriteGroup_Init` and `UiSpriteGroup_BindTable` using table base `0x00403ea0` (`-0x54`, `-0x48`, `-0x78` offsets).
- **Implementation Notes**:
  - Ready for straightforward C++ implementation.

---

## 6. `AsdListBox_func_002272d0` (`0x002272d0`)

- **Bounds**: `0x002272d0..0x0022737c` (172 B / `0xac`).
  - Code: `0x002272d0..0x00227370` (160 B).
  - Literal pool: `0x00227370..0x0022737c` (12 B: `0x000003f3`, `0x00409bb0`, `0x002e117c`).
- **Signature / ABI**: `u32 AsdListBox_func_002272d0(void* handle, const char* name)` (ARM, in `smt4::ui`).
  - `r0 = handle`, `r1 = name`. Returns `item->id` (`u32`) in `r0`.
- **Callers** (16):
  - `0x003d8dc8..0x003d8dec` (4 in `ui_func_003d8d60`), `0x003d8f50..0x003d8ff4` (4 in `ui_func_003d8eb4`), `0x003d92ac..0x003d94d8` (8 in `ui_func_003d918c`).
- **Callees** (6):
  - `0x002c0ac8` (`AsdRef_Get`), `0x002c4b84` (`AsdMem_Alloc`), `0x00262b60` (`AsdString_Copy`), `0x002b2814` (`AsdList_func_002b2814`), `0x00259d88` (`AsdListBox_Relayout`), `0x002d567c` (`AsdListBox_AdvanceCounter`).
- **Memory / Struct Effects**:
  - Resolves `box = (AsdListBox*)AsdRef_Get(handle)`, allocates `0x220`-byte `AsdListBoxItem` (`0x100, 0x100, 0, 0x220, 1`), copies `name` into `item->name` (`0x100` max), sets `item->type = 0`, `item->id = box->item_count++`, appends to `box` via `AsdList_func_002b2814(box, item, (void*)0x002e117c)`, calls `AsdListBox_Relayout(handle)` and `AsdListBox_AdvanceCounter((u8*)box + 0x0c)`, updates `box->field_6c = box->field_28`, and returns `item->id`.
- **Implementation Notes**:
  - Ready for straightforward C++ implementation.

---

## 7. `AsdListBox_func_0025c550` (`0x0025c550`)

- **Bounds**: `0x0025c550..0x0025c7c4` (628 B / `0x274`).
  - Code + inline 5-entry jump table (`0x0025c62c..0x0025c640`): `0x0025c550..0x0025c7b8` (616 B).
  - Literal pool: `0x0025c7b8..0x0025c7c4` (12 B: `0x000003f3`, `0x00409bb0`, `0x002e117c`).
- **Signature / ABI**: `void AsdListBox_func_0025c550(void* handle, const AsdListBoxEntry* entries, s32 count)` (ARM, in `smt4::ui`).
  - `r0 = handle`, `r1 = entries`, `r2 = count`.
- **Callers** (15):
  - `0x001e2060` (`btlDebug_func_001e1f4c`), `0x003c3c54..0x003c53a8` (5 in `battle_func_*`), `0x003c55dc..0x003c6100` (3 in `ui_func_*`), `0x003c6ebc..0x003c7944` (6 in `Btl_DemonNegotiationCalc`).
- **Callees** (7):
  - `0x002c0ac8` (`AsdRef_Get`), `0x002c4b84` (`AsdMem_Alloc`), `0x00262b60` (`AsdString_Copy`), `0x002b2814` (`AsdList_func_002b2814`), `0x00259d88` (`AsdListBox_Relayout`), `0x002d567c` (`AsdListBox_AdvanceCounter`), `0x00254ff0` (`AsdListBox_FindItem`).
- **Memory / Struct Effects**:
  - Loops `i = 0 .. count - 1` over `0x20`-byte `AsdListBoxEntry` records, adding each row as in `AsdListBox_func_002272d0`, then switches on `entry->type` (`1` copies `entry->text` to `name2`, `2` sets boolean `field_208` + `0`/`1` bounds, `3` copies raw `u32` `value`/`param_a`/`param_b`/`subtype`, `4` converts `s32 value` to `f32` in `field_20c` + `param_a`/`param_b`) and optionally links `entry->next` at `found->link` (`+0x21c`).
- **Implementation Notes**:
  - `AsdListBox_func_0025c550_Decompiled` (lines 960–1055) matches the disassembly and is ready for promotion.

---

## 8. `AsdListBox_func_00263408` (`0x00263408`)

- **Bounds**: `0x00263408..0x00263534` (300 B / `0x12c`).
  - Code: `0x00263408..0x00263520` (280 B).
  - Literal pool: `0x00263520..0x00263534` (20 B: `0x00409bb0`, `0x001ff3a8`, `0x001fe590`, `0x00409be4`, `0x43000000`).
- **Signature / ABI**: `void* AsdListBox_func_00263408(void* handle, const char* name, s32 width, s32 height, u32 flag)` (ARM, in `smt4::ui`).
  - `r0 = handle`, `r1 = name`, `r2 = width`, `r3 = height`, `[sp_entry+0] = flag`. Returns created task handle in `r0` (or `nullptr` on allocation failure).
- **Callers** (6):
  - `0x0025c7d0` (`battle_func_0025c7c4+0xc`), `0x003d8d8c` (`ui_func_003d8d60+0x2c`), `0x003d8ee4` (`ui_func_003d8eb4+0x30`), `0x003d9274`, `0x003d9384`, `0x003d9488` (`ui_func_003d918c`).
- **Callees** (6):
  - `0x002c4b84` (`AsdMem_Alloc`), `0x002c5978` (`AsdTask_CreateCalc`), `0x002bf41c` (`AsdUi_IsRegistered`), `0x002c4460` (`AsdProc_Attach`), `0x00296f18` (`AsdLayout_Setup`), `0x00296ef8` (`AsdLayout_SetupSlots`).
- **Memory / Struct Effects**:
  - Allocates `0x18c`-byte `AsdListBoxWidget` (returns `nullptr` if allocation fails); creates calc task `"AsdListBox"` with `name`, callbacks `0x001ff3a8` and `0x001fe590`, and `widget`; attaches to `handle` via `AsdProc_Attach(handle, task)` if `AsdUi_IsRegistered(handle)` is non-zero.
  - Initializes `widget`: `field_3c = (u8)flag`, `field_50 = field_54 = 128.0f`, `field_48 = (f32)width`, `field_4c = (f32)height`, `field_38 |= 4`, `field_5c = 0xD`, `field_58 = field_68 = 0xA`, `field_34 = 0`, and configures layout block `widget + 0x0c` via `AsdLayout_Setup(..., 10, 0)` and `AsdLayout_SetupSlots(..., 6, 5, 0x20, 0x20)`.
- **Implementation Notes**:
  - Ready for straightforward C++ implementation.
