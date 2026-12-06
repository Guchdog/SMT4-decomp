# H18 `src/battle/btl_ui.cpp` Naked-Function Recon & ABI Contracts

Date: 2026-12-06  
Owner: `btl-ui-recon`  
Sources verified:
- `src/battle/btl_ui.cpp`
- `include/battle/battle.h`
- `config/functions.csv`
- `config/game_info.json`
- `extracted/exefs/code.bin` (`.text` base `0x00100000`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)

---

## 1. Byte-Level Inventory & Span Decomposition

All 5 `__attribute__((naked))` blocks in `src/battle/btl_ui.cpp` match `extracted/exefs/code.bin` byte-for-byte. However, **3 of the 5 `config/functions.csv` spans pack multiple distinct functions or inline data**:

| `functions.csv` Name | `btl_ui.cpp` Line | Address Range | Total Size | Byte Match vs `code.bin` | Internal Decomposition |
| --- | --- | --- | --- | --- | --- |
| `btlUI_Calc` | 309 | `0x0019E034..0x0019F2D8` | 4772 (`0x12A4`) | Exact | Single function (`0x0019E034..0x0019F2C4`) + literal pool (`0x0019F2C4..0x0019F2D8`, plus mid-body pool at `0x0019E468`). |
| `btlUI_DrawUp` | 475 | `0x001B71E0..0x001B7E78` | 3224 (`0xC98`) | Exact | **2 functions**: `btlUI_DrawUp` (`0x001B71E0..0x001B790C`, 1836 B) + `btlUnit_Calc` (`0x001B790C..0x001B7E78`, 1388 B). |
| `btlUnit_Init` | 114 | `0x001D2744..0x001D29C8` | 644 (`0x284`) | Exact | Single function (`0x001D2744..0x001D2958`, 532 B) + literal pool & inline strings (`0x001D2958..0x001D29C8`, 112 B). |
| `btlUI_DrawDown` | 589 | `0x001E4AE4..0x001E4C4C` | 360 (`0x168`) | Exact | **3 functions**: `fn_001e4ae4` (`0x001E4AE4..0x001E4AF8`, 20 B), `btlUI_CalcDtor` (`0x001E4AF8..0x001E4AFC`, 4 B), `btlUI_DrawDown_impl` (`0x001E4AFC..0x001E4C4C`, 336 B). |
| `btlUI_DrawNumber` | 623 | `0x0020F35C..0x0020F484` | 296 (`0x128`) | Exact | **2 functions**: `btlTalk_Dtor` (`0x0020F35C..0x0020F3FC`, 160 B) + `btlUI_DrawNumber_impl` (`0x0020F3FC..0x0020F484`, 136 B). |

> **Critical C++ Migration Hazard:** `btlUI_Init` (`src/battle/btl_ui.cpp:241-292`) and `btlTalk_Init` (`src/battle/btl_ui.cpp:76`) currently index into `btlUI_DrawDown` (`+0x14`, `+0x18`) and `btlUI_DrawNumber` (`+0xA0`), and `script_vm_func_001f81ec+0xA8` (`0x001F8294`) holds a literal pointer to `0x001E4AE4`, while `btlUnit_Init` holds a literal pointer to `0x001B790C`. Converting `btlUI_DrawDown`, `btlUI_DrawNumber`, or `btlUI_DrawUp` to C++ **requires splitting those sub-functions into distinct symbols** and updating `btlUI_Init` (and `btlTalk_Init` / `btlUnit_Init` / `script_vm_func_001f81ec` if linked).

---

## 2. Per-Function Contracts

### 2.1 `btlUI_DrawNumber` Span (`0x0020F35C..0x0020F484`, 296 B)

#### A. `btlTalk_Dtor` (`0x0020F35C..0x0020F3FC`, 160 B)
- **ABI & Signature:** `void btlTalk_Dtor(void* task_ctx)` (ARM,AAPCS; tail-calls `battle_func_002c45b8`, returning its `s32`/void result). Preserves `{r4-r8, lr}`.
- **Callers:** `btlTalk_Init` (`0x001D2728`, passed as `dtor_fn` for `"btlTalk Calc"`).
- **Callees:**
  - `ui_func_002c0ac8` (`0x002C0AC8`) — extracts `BtlTalkWork*` from `task_ctx`.
  - `script_vm_func_0026ca8c` (`0x0026CA8C`) — called with `*(void**)0x00439CA8`.
  - `engine_func_002c4360` (`0x002C4360`) — free helper (called on `buf+0x08`, `buf+0x0C`, `buf+0x14`, and `buf` itself).
  - `script_vm_func_002a755c` (`0x002A755C`) — cleanup helper called on `buf+0x10`.
  - `battle_func_002c45b8` (`0x002C45B8`) — tail-called as `battle_func_002c45b8(work->talk_task, 0)` (`work+0x20`).
- **Memory/Struct Effects:**
  - Reads `g_pBtlTalkBuffer` (`0x00439B58`). If non-null: calls `script_vm_func_0026ca8c(*(void**)0x00439CA8)`, frees and zeroes `buf+0x08`, `buf+0x10`, `buf+0x0C`, `buf+0x14`, then frees `buf` and sets `g_pBtlTalkBuffer = nullptr`.
  - Tail-calls `battle_func_002c45b8(work->talk_task, 0)`.

#### B. `btlUI_DrawNumber_impl` (`0x0020F3FC..0x0020F484`, 136 B)
- **ABI & Signature:** `s32 btlUI_DrawNumber(void* task_ctx)` (ARM AAPCS; `task_ctx` in `r0` is ignored; returns `0` in `r0`). Preserves `{r4-r6, lr}`.
- **Callers:** `btlUI_Init` (`0x001A8598` via `draw_number_bytes + 0xA0`, registered as `calc_fn` for `"btlUI DrawNumber"`, tag `0xE9`).
- **Callees:**
  - `ui_func_002a63f8` (`0x002A63F8`) — readiness predicate `(u32 group, s32 idx) -> s32`.
  - `ui_func_00224e7c` (`0x00224E7C`) — render helper `(void* buf, s32 pass)`.
- **Behavior & Memory Effects:**
  1. Loads `buf = g_BtlUIManager.buffer` (`*(void**)(0x00439C88 + 0x20)`). If `nullptr`, returns `0`.
  2. Counts ready slots: `ui_func_002a63f8(0x14, 0..4)` (5) + `ui_func_002a63f8(0x15, 0..3)` (4). If `count < 9`, returns `0`.
  3. Calls `ui_func_00224e7c(buf, 0)`.
  4. Returns `0`.

---

### 2.2 `btlUI_DrawDown` Span (`0x001E4AE4..0x001E4C4C`, 360 B)

#### A. `fn_001e4ae4` (`0x001E4AE4..0x001E4AF8`, 20 B)
- **ABI & Signature:** `s32 fn_001e4ae4(void* arg)` (forwards `r0` to `camp_func_002b89a0`; returns `0` if `camp_func_002b89a0` returns `0`, else `-1` / `0xFFFFFFFF`). Preserves `{r4, lr}`.
- **Callers:** `script_vm_func_001f81ec+0xA8` (`0x001F8294` literal pool reference).
- **Callees:** `camp_func_002b89a0` (`0x002B89A0`).

#### B. `btlUI_CalcDtor` (`0x001E4AF8..0x001E4AFC`, 4 B)
- **ABI & Signature:** `void btlUI_CalcDtor(void* task_ctx)` (`bx lr` no-op; ARM/Thumb interworking safe).
- **Callers:** `btlUI_Init` (`0x001A8544` via `draw_down_bytes + 0x14`, registered as `dtor_fn` for `"btlUI Calc"`).

#### C. `btlUI_DrawDown_impl` (`0x001E4AFC..0x001E4C4C`, 336 B)
- **ABI & Signature:** `s32 btlUI_DrawDown(void* task_ctx)` (ARM AAPCS; `task_ctx` in `r0` is ignored; returns `0` in `r0`). Preserves `{r4-r8, lr}`.
- **Callers:** `btlUI_Init` (`0x001A8584` via `draw_down_bytes + 0x18`, registered as `calc_fn` for `"btlUI DrawDown"`, tag `0xE7`).
- **Callees:**
  - `ui_func_002a63f8` (`0x002A63F8`) — 9-slot readiness check (`0x14` x5, `0x15` x4).
  - `ui_func_002c3ba8` (`0x002C3BA8`) — called with `*g_0044EA00`.
  - `ui_func_002c5f7c` (`0x002C5F7C`) — called as `ui_func_002c5f7c(1, 0)` -> `u32 token`.
  - Indirect `blx` callback at `state + 0x1C` (`(u8*)(*g_0044EA00) + 0x124C`) with `r0 = token`.
  - `camp_func_0028a580` (`0x0028A580`) — visibility/active gate `() -> s32`.
  - `ui_func_001e0618` (`0x001E0618`) — called with `(u8*)buf + 0x2460` when `camp_func_0028a580() != 0`.
  - `ui_func_002c1b64` (`0x002C1B64`), `ui_func_002c1abc` (`0x002C1ABC`) — called with `*g_0044EA00` on exit.
- **Memory/Struct Effects:**
  - Reads `g_BtlUIManager.buffer` (`0x00439C88 + 0x20`).
  - Pushes/pops render-state stack at `(u8*)(*g_0044EA00) + 0x124C`: `+0x00` stack index `u32`, `+0x08` token array `u32[]`, `+0x18` dirty `u8`, `+0x1C` `void (*apply)(u32)` (`blx`).
  - Returns `0`.

---

### 2.3 `btlUnit_Init` (`0x001D2744..0x001D29C8`, 644 B: 532 B code + 112 B pool/strings)
- **ABI & Signature:** `void btlUnit_Init(BtlUnitWork* work)` (ARM AAPCS; `r0 = work`, no return value). Preserves `{r4-r11, lr}`, stack frame `0x24` bytes.
- **Callers:** `FlowScript_BranchCondition+0x39C` (`0x001FC9E0`, `bl btlUnit_Init`).
- **Callees:**
  - `camp_func_002c4c00` (`0x002C4C00`) — creates `"btlUnit Calc"` (tag `2`, `calc_fn = 0x001B790C` [`btlUnit_Calc`], `dtor_fn = 0x0020F484` [`battle_func_0020f484`], `work`, `work->parent_work`) and `"btlUnit DrawUp"` (tag `0x6F`, `calc_fn = 0x001E4C4C` [`ui_func_001e4c4c`], `dtor_fn = nullptr`, `work`, `work->unit_task`).
  - `AsdMemory_func_002c23f8` (`0x002C23F8`) — `alloc(0x14)`.
  - `engine_func_002c54f0` (`0x002C54F0`) — allocator `(0x10000, 0x100, 0, 0xC, 1, src_file, line)` (`line = 0xD7` / `0xDD`, `src_file = "c:\\SMT4\\XRD686\\sdds4\\program\\battle\\btlUnit.cpp"`).
  - `engine_func_002c31d8` (`0x002C31D8`) — returns object/buffer passed in `r1` to `battle_func_0036773c`.
  - `battle_func_0036773c` (`0x0036773C`) — creates/initializes unit object from stack descriptor (`sp+0x08..sp+0x1C`).
  - `battle_func_001c0898` (`0x001C0898`) — called with `(unit_obj, 1)`.
- **Memory/Struct Effects:**
  - Writes `work->unit_task` (`work + 0x34`).
  - Allocates header node (`0x14` bytes) stored at `*(void**)(0x00439CE0 + 4)`.
  - Loops `i = 0..1` creating two per-unit records in `0x0049356C` (stride `8` bytes: `[0] = unit_obj`, `[4] = list_node`), linking `unit_obj+0x14C` doubly-linked list, and setting `unit_obj+0x148 = 0`, `+0x149 = 0x0B`, `+0x14A = (i == 0 ? 2 : 3)`.
- **Inline Pool/Strings (`0x001D2958..0x001D29C8`):** `"btlUnit Calc"`, `"btlUnit DrawUp"`, `"c:\\SMT4\\XRD686\\sdds4\\program\\battle\\btlUnit.cpp"`, vtable/global pointers `0x004203BC`, `0x00420534`, `0x00420628`, `0x00439CE0`, `0x0049356C`, and function pointers `0x001B790C`, `0x001E4C4C`, `0x0020F484`.

---

### 2.4 `btlUI_DrawUp` Span (`0x001B71E0..0x001B7E78`, 3224 B)

#### A. `btlUI_DrawUp` (`0x001B71E0..0x001B790C`, 1836 B)
- **ABI & Signature:** `s32 btlUI_DrawUp(void* task_ctx)` (ARM AAPCS; `task_ctx` in `r0` is ignored; returns `0` in `r0`). Preserves `{r4-r11, lr}` and VFP `{d8, d9}`, stack frame `0x5C` bytes.
- **Callers:** `btlUI_Init` (`0x001A8558`, `0x001A8568` — registered for both `"btlUI DrawUpLeft"` [tag `0x7A`] and `"btlUI DrawUpRight"` [tag `0xD8`]).
- **Callees (21 external):** `ui_func_002a63f8`, `ui_func_002c3ba8`, `ui_func_002c5f7c`, `ui_func_00224e7c`, `ui_func_002ba46c`, `script_vm_func_002b2808`, `ui_func_002b9708`, `battle_func_002c5fa4`, `ui_func_002bf710`, `ui_func_002bf460`, `ui_func_00293c98`, `ui_func_002c1d3c`, `ui_func_002c1b64`, `ui_func_002c1abc`, `ui_func_003c1710`, `ui_func_003c1974`, `ui_func_002b740c`, `ui_func_002b7978`, `ui_func_002be77c`, `ui_func_002be7fc`, `ui_func_0033ceb8` (plus indirect `blx` on render-state stack).
- **Behavior & Memory Effects:**
  1. Checks `g_BtlUIManager.buffer` (`0x00439C88 + 0x20`) and 9-slot readiness via `ui_func_002a63f8`.
  2. Pushes render-state token (`ui_func_002c5f7c(1, 0)`) onto `*g_0044EA00 + 0x124C`.
  3. Calls `ui_func_00224e7c(buf, 1)`.
  4. Iterates UI element array at `buf + 0xE000` / `+ 0xE100` (stride `0x14C`), rendering top-screen HUD elements, bust-up/window depths (`"tex = %d"`, `"bustUp depth = %f"`, `"win depth = %f"`), and popups.
  5. Pops render-state stack, calls `ui_func_002c1b64` / `ui_func_002c1abc`, returns `0`.

#### B. `btlUnit_Calc` (`0x001B790C..0x001B7E78`, 1388 B)
- **ABI & Signature:** `s32 btlUnit_Calc(void* task_ctx)` (ARM AAPCS; `r0 = task_ctx`, returns `0` in `r0`). Preserves `{r4-r11, lr}` and VFP `{d8, d9, d10}`, stack frame `0x04` bytes.
- **Callers:** `btlUnit_Init` (`0x001D275C`, registered as `calc_fn` for `"btlUnit Calc"`, tag `2`).
- **Callees:** `ui_func_002c0ac8` (extracts `BtlUnitWork*`), `ui_func_0027dd78`, `ui_func_002820a4`, `ui_func_0027dd20`, `ui_func_0027dca0`, `ui_func_00282b94`, `ui_func_00297004`, `ui_func_0027dc58`, `ui_func_00293ca8`, `ui_func_002c615c`, `ui_func_00293c98`, `ui_func_002bf6d0`, `ui_func_002253fc`, `ui_func_00218b54`.
- **Behavior & Memory Effects:**
  1. Extracts `work = ui_func_002c0ac8(task_ctx)`.
  2. Reads `*(void**)0x004342C8` and computes camera/viewport delta if non-null.
  3. Loops `i = 0..0x6C` (109 entries, stride `0x14C`) over `*(u8**)(work + 0x1E98)` (`0x1C00 + 0x298`), running a 5-state jump-table switch on `entry->+0x48`, updating timers (`+0x98`, `+0x9C`, `+0xA0`, `+0x4C`) and float interpolation (`+0xA4`, `+0xDC`).
  4. Returns `0`.

---

### 2.5 `btlUI_Calc` (`0x0019E034..0x0019F2D8`, 4772 B)
- **ABI & Signature:** `s32 btlUI_Calc(void* task_ctx)` (ARM AAPCS; `r0 = task_ctx`, returns `0` in `r0`). Preserves `{r4-r11, lr}` and VFP `{d8}`, stack frame `0x184` bytes.
- **Callers:** `btlUI_Init` (`0x001A8548`, registered as `calc_fn` for `"btlUI Calc"`, tag `2`).
- **Callees:** 83 external functions (including `ui_func_002c0ac8`, `ui_func_002a63f8`, `ui_func_00206a1c`, `ui_func_001f52e8`, `Camp_DrawStereoViews`, `battle_func_00205b64`, `camp_func_0017fac4`, `Camp_Calc`, `PartyPanel_DrawAndCalc`, `Status_Init`, `engine_func_002c4360`, `battle_func_002c45b8`, and `camp_func_*`/`ui_func_*`/`script_vm_func_*` helpers).
- **Behavior & Memory Effects:**
  1. Extracts `work = ui_func_002c0ac8(task_ctx)`.
  2. Checks `buf = g_BtlUIManager.buffer` (`0x00439C88 + 0x20`) and 9-slot readiness via `ui_func_002a63f8`. If unready, returns `0`.
  3. Updates sub-systems (`buf + 0x2200`, `buf + 0x08`, `buf + 0x2460` via `Camp_DrawStereoViews`, `battle_func_00205b64(buf)`), advances timer at `buf + 0xC9E0` / `0xC9DC`, and iterates UI slot array (`buf + 0xE000` / `+ 0xE100`, stride `0x14C`), updating turn icons, press-turn gauges, skill descriptions, and popups.
  4. Returns `0`.

---

## 3. Readiness for C++ Implementation (Recommended Order)

1. **Tier 1 — Ready Immediately (Small, self-contained, zero VFP):**
   - `btlUI_DrawNumber` split (`btlTalk_Dtor` 160 B + `btlUI_DrawNumber_impl` 136 B).
   - `btlUI_DrawDown` split (`fn_001e4ae4` 20 B + `btlUI_CalcDtor` 4 B + `btlUI_DrawDown_impl` 336 B).
   - *Action needed:* Split into distinct C++ functions (fixing `s32` return types) and update `btlUI_Init` / `btlTalk_Init` to pass the new symbol addresses directly instead of byte offsets (`+0x14`, `+0x18`, `+0xA0`).
2. **Tier 2 — Ready with `BtlUnitWork` / List Structs (Medium):**
   - `btlUnit_Init` (532 B code). Already has a partial draft in `src/battle/btl_ui.cpp`; needs `0x00439CE0`, `0x0049356C`, `0x004203BC`, `0x00420534`, and `btlUnit_Calc` (`0x001B790C`) symbolised.
3. **Tier 3 — Large / VFP-Heavy (Split First):**
   - `btlUI_DrawUp` span: first split `btlUnit_Calc` (`0x001B790C`, 1388 B) out of `btlUI_DrawUp` (`0x001B71E0`, 1836 B), then reconstruct each separately.
   - `btlUI_Calc` (4772 B, 83 callees, `0x184` stack frame): largest and most complex; tackle last after `BtlUIWork` / `0xF040` buffer layout is typed from Tier 1/2/3a.
