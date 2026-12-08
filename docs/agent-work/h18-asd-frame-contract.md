# H18 `asd_frame.cpp` Contract (`src/engine/asd_frame.cpp`)

Verified against `extracted/exefs/code.bin` (ARMv6K / 3DS `.text` base `0x00100000`), `config/functions.csv`, `include/engine/asd_frame.h`, `include/engine/asd_symbols.h`, `include/engine/asd_effect.h`, and `src/engine/asd_frame.cpp`.

All 6 remaining `__attribute__((naked))` functions in `src/engine/asd_frame.cpp` match `extracted/exefs/code.bin` byte-for-byte, and each already has an `#if 0` C++ draft in `src/engine/asd_frame.cpp`:

| Function | Address Range | Size (B) | Naked `.word` Lines | `config/functions.csv` | `#if 0` Draft Lines | Readiness |
|---|---|---|---|---|---|---|
| `FrameTex_func_00104378` | `0x00104378..0x0010495c` | 1,508 (`0x5e4`) | 310–407 | `matching`, `camp` | 205–307 | **Ready with pinned global** (`g_FrameTex` at `0x0043E278` + `UiSpriteGroup_BindTable` pointer/callback casts) |
| `FrameTex_func_00280d30` | `0x00280d30..0x00280f3c` | 524 (`0x20c`) | 421–562 | `matching`, `engine` | 555–621 | **Ready with pinned global + `extern "C"` alias** (`g_FrameTex` at `0x0043E278`) |
| `Npc2d_func_002fdfb8` | `0x002fdfb8..0x002fe108` | 336 (`0x150`) | 717–835 | `matching`, `engine` | 804–834 | **Ready with constant fix + `extern "C"` alias** (`0x3EA8F5C3` is `0.33f`, not `1.0f / 3.0f`; `g_CampMessageBundle` at `0x00433158`) |
| `Npc2d_func_0031bdd0` | `0x0031bdd0..0x0031bfcc` | 508 (`0x1fc`) | 849–984 | `matching`, `engine` | 979–1032 | **Ready now** (pin `g_CampMessageBundle` at `0x00433158`) |
| `SmokeFade_func_002cf0a0` | `0x002cf0a0..0x002cf2d8` | 568 (`0x238`) | 1053–1202 | `matching`, `engine` | 1198–1257 | **Ready with pinned globals** (`g_SmokeFade` at `0x0043DF28`, `g_SmokeFadeTextures` at `0x0043DF40`) |
| `EffectEditor_func_0024246c` | `0x0024246c..0x00242964` | 1,272 (`0x4f8`) | 1495–1578 | `matching`, `engine` | 1280–1491 | **Ready with pinned globals + Thumb `blx`** (`0x0044F858`, `0x0044F8C8`, `0x0044EA80`, `0x004D8CA0`; `UiText_Format` `0x002be7fc` is Thumb) |

No literal-pool/data function-pointer references to any of these 6 entry addresses exist in `code.bin`; all observed callers are direct ARM `bl` or `b` branches.

---

## Global, Linkage, and Interworking Findings

1. **Pinned `.data`/`.bss` Globals vs. C++ Storage:**
   `src/engine/asd_frame.cpp` (lines 13–46) currently defines `g_FrameTex`, `g_SmokeFade`, `g_SmokeFadeTextures`, `g_EffectEditorCursor`, and `g_EffectEditorList` as fresh C++ variables in `namespace smt4::engine` rather than binding them to their pinned image addresses. Other TUs read/write those pinned addresses directly (e.g., `src/engine/leaf_batch38_b.cpp:403` dereferences `0x0043E278`, `src/engine/leaf_batch41_c.cpp:5666` uses `0x0044EA80`, `src/engine/leaf_batch45_b.cpp:31` dereferences `0x00433158`), while `battle_extras.cpp:805` and `ui_scene_extras.cpp:71` reference `engine::g_FrameTex` and `engine::g_EffectEditor`. In any hybrid/integrated build, all of these must resolve to the pinned addresses:
   - `g_FrameTex`: `0x0043E278` (`FrameTexScene*`)
   - `g_SmokeFade`: `0x0043DF28` (`SmokeFadeScene*`)
   - `g_SmokeFadeTextures`: `0x0043DF40` (`SmokeFadeTexture[2]`)
   - `g_EffectEditorCursor`: `0x0044F858` (`EffectEditorWidget`)
   - `g_EffectEditorList`: `0x0044F8C8` (`EffectEditorWidget`)
   - `g_EffectEditor`: `0x0044EA80` (`EffectEditorState`)
   - `kEditorDrawDesc`: `0x004D8CA0` (0x80-byte live draw descriptor)
   - `g_CampMessageBundle`: `0x00433158` (`void*`)
2. **Linkage Mismatch with `extern "C"` Callers:**
   `include/engine/asd_frame.h` declares all 6 functions in `namespace smt4::engine` (C++ mangled linkage), and `src/engine/runtime_blocks.cpp:1192` calls `FrameTex_func_00104378()` with C++ linkage. However, other TUs declare `extern "C"` prototypes:
   - `FrameTex_func_00280d30`: `src/engine/leaf_batch45_a.cpp:12695`, `src/engine/leaf_batch46_a.cpp:1018`, `src/engine/map_runtime.cpp:48`
   - `Npc2d_func_002fdfb8`: `src/engine/leaf_batch19_b.cpp:9` (called via `bl Npc2d_func_002fdfb8`), `src/engine/leaf_batch41_c.cpp:6037`
   Keep the `namespace smt4::engine` definitions and provide `extern "C"` aliases (or update callers) when linking.
3. **ARM-to-Thumb Interworking (`EffectEditor_func_0024246c`):**
   `0x002424f0` executes `blx #0x2be7fc` (`UiText_Format` / `ui_func_002be7fc`, 44 B, `src/engine/leaf_batch39_b.cpp`), which is a **Thumb** function (`0x002be7fc | 1`). Any C++ call to `UiText_Format` in a hybrid image must target a Thumb `STT_FUNC` symbol or `0x002be7fd` so the CPU enters Thumb state.

---

## 1. `FrameTex_func_00104378` (`0x00104378..0x0010495c`, 1,508 B)

- **Signature & ABI:** `void FrameTex_func_00104378()` (AAPCS ARM, VFPv2/VFPv3 single-precision floats; no arguments, `void` return; note `runtime_blocks.cpp:1192` passes `r0 = 1` which is ignored).
- **Direct ARM Callers (1):**
  - `0x00101af0` (`crt_func_00101308+0x7e8`, `src/engine/runtime_blocks.cpp`), `bl`.
- **Direct Callees (7 targets, 30 calls):**
  - `AsdMem_Alloc` (`0x002c4b84`, 1x at `0x001043a8`)
  - `AsdMem_Zero` (`0x002c4b30`, 1x at `0x001043bc`)
  - `AsdGxRenderSystem_func_002c336c` (`0x002c336c`, 4x at `0x001043c4..0x001043e8`)
  - `UiSpriteGroup_Init` (`0x002c3344` / `camp_func_002c3344`, 1x at `0x00104410`)
  - `UiSpriteGroup_BindTable` (`0x002c32f8` / `camp_func_002c32f8`, 1x at `0x0010444c`)
  - `AsdUi_Create` (`0x002c5978` / `engine_func_002c5978`, 1x at `0x001044a4`)
  - `AsdUi_CreateLabel` (`0x002c4c00` / `camp_func_002c4c00`, 21x at `0x001044d4..0x0010491c`)
- **Memory / Struct Effects:**
  - Allocates `0xFEC` bytes (`AsdMem_Alloc(0x100, 0x100, 0, 0xFEC, 1)`), stores pointer to `g_FrameTex` (`0x0043E278`), zeroes all `0xFEC` bytes. (Loads dead debug args `"c:\\SMT4\\XRD686\\sdds4\\program\\frame_tex\\FrameTex.cpp"` and `0x15A` at `0x00104380..0x00104388` before overwriting `r0`.)
  - Creates 4 `AsdTexture*` via `AsdGxRenderSystem_func_002c336c(0)` into `+0x04`, `+0x08`, `+0xF20`, `+0xF24`.
  - Clears `+0xFDC`, `+0x0C`, `+0x10`, `+0x14`, `+0x18`, `+0x1C`, `+0xE8C`, `+0xEDC`, `+0xF28`, `+0xF2B`, `+0xF2C`, `+0xF98`, `+0xF99`, `+0xFE0`.
  - Initializes `scene->header` (`+0x34`) via `UiSpriteGroup_Init` and `UiSpriteGroup_BindTable(&scene->header, 0x0040420C, 0x18, 0x00404224, 0x0C, 0x00404230, 0x0C, 0, 0, 0x0040423C, 0x70)`.
  - Sets `field_28 = 0.25f`, `field_2c = 0.25f` (`0x3E800000`), `field_30 = 20.0f` (`0x41A00000`).
  - Creates main widget `"HDRCL"` (`0x6A`, `cb0=0x00108300`, `cb1=0x00107890`, `obj=scene`) into `scene->main_widget` (`+0x00`), then 21 child widgets parented to `main_widget` (`HDRCR`, `HDRDL`, `HDRDR`, `ZanCL`, `ZanCR`, `ZanDL`, `ZanDR`, `CAMPCL`, `CAMPCR`, `CAMPDL`, `CAMPDR`, `ENCEFFCL`, `ENCEFFCR`, `ENCEFFDL`, `ENCEFFDR`, duplicate `ENCEFFCL`/`ENCEFFCR` for `InfoWin_ShowMessage`/`InfoWin_UpdateTimer`, `XFADECL`, `XFADECR`, `XFADEDL`, `XFADEDR`).
- **Draft Verification (`asd_frame.cpp:205-307`):**
  - Control flow, field offsets, constants, and all 22 widget registrations match the disassembly.
  - Needs: pinned `g_FrameTex` (`0x0043E278`) and explicit casts for the raw `.rodata`/callback addresses passed to `UiSpriteGroup_BindTable` / `AsdUi_Create` / `AsdUi_CreateLabel` (if typed as pointers).

---

## 2. `FrameTex_func_00280d30` (`0x00280d30..0x00280f3c`, 524 B)

- **Signature & ABI:** `void FrameTex_func_00280d30(u32 alternate)` (AAPCS ARM, no return value).
- **Direct ARM Callers (6):**
  - `0x001b4458` (`mapMain_func_001b4410+0x48`, `bl`, passes `1`)
  - `0x001bb690` (`FlowScript_DispatchNativeCommands+0x3818`, `bl`)
  - `0x001d2b5c` (`lmapMain_func_001d2b14+0x48`, `bl`, passes `1`)
  - `0x001d5bec` (`FlowScript_ExecuteOpcode+0x1eac`, `bl`)
  - `0x002eeda0` (`camp_func_002eeb2c+0x274`, `bl`)
  - `0x003c8444` (`battle_func_003c83f0+0x54`, `bl`)
- **Direct Callees (3 targets, 11 calls):**
  - `AsdTexture_func_002bd940` (`0x002bd940`, 3x: `0x00280d44`, `0x00280e30`, `0x00280e94`)
  - `AsdMem_AllocAlign` (`0x002c54f0`, 4x: `0x00280db8`, `0x00280e14`, `0x00280e78`, `0x00280edc`)
  - `AsdGpu_Address` (`0x002bc300`, 4x: `0x00280dc0`, `0x00280e20`, `0x00280e84`, `0x00280ee8`)
- **Memory / Struct Effects:**
  - Reads `scene = *(FrameTexScene**)0x0043E278` (`g_FrameTex`).
  - Calls `AsdTexture_func_002bd940(0)` first; if `scene->field_fdc != nullptr`, returns immediately (discarding that allocated texture, matching original).
  - Initializes first `AsdTexture` (`512x400`, `data_size = 0x64000`, `format2 = 0x8D62`, `param = 0x1403`, `gpu_format = 3`, `field_10 = 0`):
    - If `alternate != 0`: sets `scene->field_fe0 = 0`, allocates `0x64000` bytes with `AsdMem_AllocAlign(0x30000, 0x100, 0, 0x64000, 1)`, stores `gpu_address`, sets `scene->field_fdc`.
    - If `alternate == 0`: sets `scene->field_fe0 = 1`, allocates `0x64000` bytes with pool `0x20000`, stores `scene->field_fdc`, and additionally allocates two helper textures (`256x256` / `0x20000` -> `scene->field_fe4`, and `128x128` / `0x8000` -> `scene->field_fe8`), both using pool `0x20000`.
  - Both paths clear `scene->field_fd8 = 0`, `scene->field_e96 = 0`, `scene->field_e95 = 0` (`0x00280dcc..0x00280dd4`).
- **Draft Verification (`asd_frame.cpp:555-621`):**
  - Exact semantic match to the disassembly. Needs pinned `g_FrameTex` (`0x0043E278`) and an `extern "C"` alias for `leaf_batch45_a.cpp` / `leaf_batch46_a.cpp` / `map_runtime.cpp`.

---

## 3. `Npc2d_func_002fdfb8` (`0x002fdfb8..0x002fe108`, 336 B)

- **Signature & ABI:** `void* Npc2d_func_002fdfb8(u32 row_index)` (AAPCS ARM, VFPv2/VFPv3). Returns `void*` handle from `AsdUi_Create("EVE_2dTex", ...)`.
- **Direct ARM Callers (2):**
  - `0x001a0f28` (`engine_func_001a0f1c+0xc`, `bl`)
  - `0x003a197c` (`shop_func_003a18b8+0xc4`, `bl`)
- **Direct Callees (10 targets, 10 calls):**
  - `AsdMem_Alloc` (`0x002c4b84`), `AsdMem_Zero` (`0x002c4b30`)
  - `Tbb_GetGlobalSubTable` (`0x002c0ec4`), `Tbb_GetPayloadData` (`0x002c0e9c`), `Tbb_GetRowCount` (`0x002c0e4c`, return value unused)
  - `AsdScene_LoadMode` (`0x002c1f28`), `AsdRow_Has` (`0x002aec20`), `AsdRow_Request` (`0x002aeb78`), `AsdRow_LoadNow` (`0x002c5ab8`)
  - `AsdUi_Create` (`0x002c5978`)
- **Memory / Struct Effects:**
  - Allocates and zeroes `0x98`-byte `Npc2dSprite`.
  - Sets `field_20 = 1.0f`, `field_24 = 1.0f`, `field_28 = 0.0f`, `field_04 = 4`, `field_00 = 0`, `field_3c = 2`, `field_14 = -8`, `field_10 = -0x38` (`0xFFFFFFC8`), `field_18 = 0.33f` (`0x3EA8F5C3`).
  - Reads `s16` at `payload[(row_index - 1) * 2]` from global sub-table `(0x1A, 0)` and sign-extends into `field_40`.
  - Runs `Npc2d_LoadRowKey(sprite)` (checks `AsdScene_LoadMode()`; if `!= 0`, sets `field_0c = 1`, else clears `field_0c = 0` and requests `(2, field_40)` from `g_CampMessageBundle` at `0x00433158` or calls `AsdRow_LoadNow`).
  - Creates `"EVE_2dTex"` widget (`id=2`, `cb0=0x001DFB60`, `cb1=0x002DB8C4`, `obj=sprite`) and returns it.
- **Draft Discrepancy (`asd_frame.cpp:804-834`):**
  1. Line 831 writes `sprite->field_18 = 1.0f / 3.0f; // 0x3EA8F5C3`. Literal pool `0x002fe0f8` is `0x3EA8F5C3` = **`0.33f`**, not `1.0f / 3.0f` (`0x3EAAAAAB`). Change to `0.33f`.
  2. Needs pinned `g_CampMessageBundle` (`0x00433158`) and `extern "C"` alias for `leaf_batch19_b.cpp` / `leaf_batch41_c.cpp`.

---

## 4. `Npc2d_func_0031bdd0` (`0x0031bdd0..0x0031bfcc`, 508 B)

- **Signature & ABI:** `void* Npc2d_func_0031bdd0(u32 id, u32 variant, u32 arg2)` (AAPCS ARM, VFPv2/VFPv3). Returns `void*` handle from `AsdUi_Create("EVE_2dTex", ...)`, or `nullptr` if event bit `0x522` is set and `AsdTable_GetRowEntry(AsdTable_FindNpcRow(id), arg2) == nullptr`.
- **Direct ARM Callers (1):**
  - `0x001ed2a4` (`engine_func_001ed280+0x24`, `bl`)
- **Direct Callees (10 targets, 12 calls):**
  - `Flag_CheckEventBit` (`0x002c0ba8`, 1x)
  - `AsdTable_FindNpcRow` (`0x00245b44`, 2x), `AsdTable_GetRowEntry` (`0x002aef6c`, 2x)
  - `AsdMem_Alloc` (`0x002c4b84`, 1x), `AsdMem_Zero` (`0x002c4b30`, 1x)
  - `AsdScene_LoadMode` (`0x002c1f28`, 1x), `AsdRow_Has` (`0x002aec20`, 1x), `AsdRow_Request` (`0x002aeb78`, 1x), `AsdRow_LoadNow` (`0x002c5ab8`, 1x)
  - `AsdUi_Create` (`0x002c5978`, 1x)
- **Memory / Struct Effects:**
  - Allocates and zeroes `0x98`-byte `Npc2dSprite`.
  - Sets `field_20 = 1.0f`, `field_24 = 1.0f`, `field_28 = 0.0f`, `field_44 = -1`, `field_00 = id`, `field_04 = 0x41`, `field_50 = arg2`, `field_3c = 3`, `field_54 = AsdTable_FindNpcRow(id)`, `field_40 = *(u16*)AsdTable_GetRowEntry(field_54, arg2)`.
  - `variant` switch:
    - `0`: `field_10 = -0x14` (`0xFFFFFFEC`), `field_1c = -48.0f`, `field_38 = 3`
    - `1`: `field_10 = 0xA0`, `field_1c = 48.0f`, `field_38 = 4`
    - `2`: `field_10 = 0x48`, `field_28 = 0.25f`, `field_1c = 0.0f`, `field_24 = 0.0f`, `field_38 = 5`
    - `default`: leaves `field_10 = 0`, `field_1c = 0.0f`, `field_38 = 0`
  - Runs `Npc2d_LoadRowKey(sprite)` (with `key = 3`), sets `field_18 = 0.3f` (`0x3E99999A`), and returns `AsdUi_Create("EVE_2dTex", 2, 0, 0, 0x001DFB60, 0x002DB8C4, sprite)`.
- **Draft Verification (`asd_frame.cpp:979-1032`):**
  - Exact semantic match to the disassembly. Needs pinned `g_CampMessageBundle` (`0x00433158`).

---

## 5. `SmokeFade_func_002cf0a0` (`0x002cf0a0..0x002cf2d8`, 568 B)

- **Signature & ABI:** `void SmokeFade_func_002cf0a0(u32 arg0, u32 arg1)` (AAPCS ARM, VFPv2/VFPv3; tail-calls `ScriptVm_LoadTable` at `0x002cf22c`).
- **Direct ARM Callers (1):**
  - `0x001a0900` (`engine_func_001a08bc+0x44`, `bl`)
- **Direct Callees (8 targets, 9 calls):**
  - `AsdMem_Alloc` (`0x002c4b84`, 1x)
  - `AsdUi_Create` (`0x002c5978`, 1x), `AsdUi_CreateLabel` (`0x002c4c00`, 2x)
  - `AsdTMTexTable_IsGroupLoaded` (`0x0024bd24`, 2x in loop), `AsdTMTexTable_func_002c5b04` (`0x002c5b04`, 2x max)
  - `AsdRes_IsLoaded` (`0x002a63f8`, 2x in loop), `AsdRes_Request` (`0x002a6214`, 2x max)
  - `ScriptVm_LoadTable` (`0x00297704`, tail-call `b` at `0x002cf22c`)
- **Memory / Struct Effects:**
  - Lazily allocates `0x28`-byte `SmokeFadeScene` into `g_SmokeFade` (`0x0043DF28`) if null, zeroes all 10 words `+0x00..+0x24`.
  - Creates `"SmokeFade Calc"` (`id=1`, `cb0=0x001AD5F8`) into `scene->calc`, and two children `"SmokeFade DrawUpLeft"` (`0x81`, `cb0=0x001AD3F0`) and `"SmokeFade DrawUpRight"` (`0xDF`, `cb0=0x001AD3F0`).
  - Sets `field_18 = 0`, `field_0c = 0`, `field_24 = 0` (byte), `field_20 = 1.0f`, `field_1c = 1.0f`, `field_10 = arg0`, `field_14 = arg1`.
  - Loops `i = 0..1` over `g_SmokeFadeTextures` (`0x0043DF40`), loading texture group (`AsdTMTexTable_func_002c5b04(group_id, 0)`, setting `table_loaded = 1`) and requesting resource (`AsdRes_Request(group_id, row_id)`, setting `row_loaded = 1`) if not loaded.
  - Tail-calls `ScriptVm_LoadTable("event/smoke_fade.tbl", &scene->field_08, 0)`.
- **Draft Verification (`asd_frame.cpp:1198-1257`):**
  - Exact semantic match to the disassembly. Needs pinned `g_SmokeFade` (`0x0043DF28`) and `g_SmokeFadeTextures` (`0x0043DF40`).

---

## 6. `EffectEditor_func_0024246c` (`0x0024246c..0x00242964`, 1,272 B)

- **Signature & ABI:** `u32 EffectEditor_func_0024246c(void* owner, const EffectEditorSlot* slots, u32 count)` (AAPCS ARM, VFPv2/VFPv3).
  - Returns `0x00800000` on the B-button rebuild path (`Ui_PressedB(0) && menu_count != 0`).
  - Otherwise returns `0x00200001` if `UiInput_Trigger2(1) == 0` both before and after `UiInput_Reset(1)`, or `0` otherwise.
- **Direct ARM Callers (12 tail-call `b` sites):**
  - `0x00327a40` (`func_00327a34+0xc`), `0x003287b8` (`func_003287ac+0xc`), `0x003287d8` (`func_003287cc+0xc`), `0x00328e9c` (`func_00328e90+0xc`), `0x00328f2c` (`func_00328f20+0xc`), `0x00328f4c` (`func_00328f40+0xc`), `0x0032913c` (`func_00329130+0xc`), `0x0032915c` (`func_00329150+0xc`), `0x0032917c` (`func_00329170+0xc`), `0x00329264` (`func_00329258+0xc`), `0x00329288` (`func_0032927c+0xc`), `0x00329378` (`func_0032936c+0xc`).
- **Direct Callees (23 targets, 31 calls):**
  - `AsdWork_Alloc` (`0x002c34a4`), `AsdMem_Free` (`0x002c4360`), `AsdMem_Copy` (`0x002c5ff4`), `AsdMem_CopyLarge` (`0x002bcf58`), `AsdString_Strcpy` (`0x002bf86c`)
  - `UiText_Format` (`0x002be7fc`, **`blx` ARM-to-Thumb**!)
  - `AsdUiObject_CreateAndReset` (`0x0024dfa4`, `bleq`), `AsdUiObject_Update` (`0x0024df5c`), `UiInput_Trigger2` (`0x002bffbc`, 4x), `UiInput_Reset` (`0x0024df94`, 2x)
  - `AsdDrawDesc_Init` (`0x002a3ff8`, 2x), `EffParts_LoadElement` (`0x0019da14`, 2x), `AsdRes_ResolveOffset` (`0x0024c60c`), `EffParts_CreateById` (`0x00192168`), `EffParts_SetData` (`0x0024972c`, 2x), `EffParts_SetRow` (`0x001e192c`), `EffParts_SetValue` (`0x0025cc14`), `EffParts_WrapElement` (`0x002c79c8`), `AsdPart_Wrap` (`0x0024fe64`, 2x), `AsdPart_Update3` (`0x00250440`), `AsdParts_Count` (`0x00246a74`), `AsdPart_Close` (`0x00262bd4`, 3x), `AsdPart_Release` (`0x00262c1c`)
- **Memory / Struct Effects:**
  - Allocates `count * 0x2C` temporary work buffer via `AsdWork_Alloc(0x10000, 0x100, 0, count * 0x2C, 0x10, 1)` (freed via `AsdMem_Free` before return), holding `EffectEditorMenuEntry[count]` (`0x18`-byte stride) followed by `char[0x14]` label buffers formatted with `"%-14s"`.
  - Updates `g_EffectEditorList` (`0x0044F8C8`), clamping `list.mode` with unsigned `<=` (`menu_count <= list.mode` -> `list.mode = menu_count - 1`), and sets `list.owner = owner`.
  - On `Ui_PressedB(0) && menu_count != 0`: rebuilds active effect part/track in `g_EffectEditor` (`0x0044EA80`), updates `kEditorDrawDesc` (`0x004D8CA0`), updates `g_EffectEditorCursor` (`0x0044F858`) and `*(void**)((u8*)slot->owner + 0x34) = &g_EffectEditorCursor`, closes `work_part`, and returns `0x00800000`.
  - On idle preview (`(result & 1) != 0` and `menu_count != 0`): previews `slot->element` into `g_EffectEditor.work_part` when selection changed, or closes `work_part` when `(result & 1) == 0`.
- **Draft Verification (`asd_frame.cpp:1280-1491`):**
  - Exact semantic match to the disassembly. Needs pinned addresses for `g_EffectEditorCursor` (`0x0044F858`), `g_EffectEditorList` (`0x0044F8C8`), `g_EffectEditor` (`0x0044EA80`), and `kEditorDrawDesc` (`0x004D8CA0`), plus Thumb interworking (`0x002be7fd`) for `UiText_Format`.
