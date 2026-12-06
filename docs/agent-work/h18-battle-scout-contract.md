# `0x003c6714` (`Btl_DemonNegotiationCalc` / Battle Debug Menu) Reconnaissance & Contract

## 1. Bounds, Neighbors, and Ledger Status

- **Catalog entry (`config/functions.csv:9870`):** `0x003c6714,4724,matching,battle,Btl_DemonNegotiationCalc,src/battle/battle_scout.cpp`
- **Source location:** `src/battle/battle_scout.cpp:35-186` (`__attribute__((naked))` `.word` block of `1181` words = `4724` bytes).
- **Exact span in `extracted/exefs/code.bin` (base `0x00100000`):** `[0x003c6714, 0x003c7988)` (`4724` bytes; file offset `0x002c6714..0x002c7988`). Byte-for-byte match between `src/battle/battle_scout.cpp` `.word` data and `code.bin` verified (`True`).
- **Neighbors in `config/functions.csv`:**
  - Predecessor: `battle_func_003c65d0` at `[0x003c65d0, 0x003c6714)` (`324` B, `matching`, `src/engine/leaf_batch41_a.cpp`)
  - Successor: `battle_func_003c7988` at `[0x003c7988, 0x003c7a94)` (`268` B, `matching`, `src/engine/leaf_batch29_c.cpp`)

## 2. Identity & ABI Correction

> [!IMPORTANT]
> `include/battle/battle_scout.h` and the `#if 0` draft in `src/battle/battle_scout.cpp:9-32` misidentify this function as `Btl_DemonNegotiationCalc(DemonScoutWork* work, u32 player_choice, u32 flynn_stats)` (3 arguments, demon negotiation).
> Disassembly proves `0x003c6714` is the **Battle Debug Menu** state machine (`"btl Debug Menu"`, `"btl Camera Menu"`, `"btl Param Menu"`, `"btl Bad Menu"`, `"btl Talk Menu"`, `"btl Result Menu"`) and takes **2 arguments**.

- **ABI (AAPCS ARM):**
  - `r0` (`r4`): `DebugMenuWork* work` (state/menu handle struct; see Section 4).
  - `r1` (`r6`): `BattleContext* ctx` (large battle state struct accessed up to `+0x44ac`).
  - `r2` (`flynn_stats` in the old header) is **never read**.
  - **Return (`r0`):** `s32` — returns `0` for states `0x00..0x19` and default (`>= 0x1b`); returns `-1` (`0xffffffff`) for state `0x1a` (`26`, menu exit).
- **Recommended C++ signature (keeping symbol name if required by ledger/link):**
  ```cpp
  s32 Btl_DemonNegotiationCalc(DebugMenuWork* work, BattleContext* ctx); // true 2-arg ABI
  ```
- **Prologue / Epilogue:**
  - `push {r4, r5, r6, r7, lr}`, `sub sp, sp, #0xc`
  - Normal exit (`0x003c7968`): `add sp, sp, #0xc; mov r0, #0; pop {r4, r5, r6, r7, pc}`
  - State `0x1a` exit (`0x003c7974`): `add sp, sp, #0xc; mvn r0, #0; pop {r4, r5, r6, r7, pc}`

## 3. Caller & Registration

- **Direct caller (`1` in `code.bin`):**
  - `0x001d3ccc` (`b 0x003c6714` tail-call) inside `ui_func_001d3ca4` (`[0x001d3ca4, 0x001d3cd8)`, `52` B, `matching`, `src/engine/leaf_batch22_a.cpp:1676`).
  - `ui_func_001d3ca4` calls `r0 = ui_func_002c0ac8()`, reads `r2 = *(u32*)(0x00434388 + 8)` (`0x00434388` from literal `0x001d3cd4`), returns `0` if `r2 == 0`, otherwise tail-calls `0x003c6714(r2, r0)`.
- **Pointer references in `code.bin`:** `0`.

## 4. Memory, Struct, and Global Effects

### `work` (`r4`) Layout
- `+0x00` (`u32`): `state` (`0x00..0x1a` dispatched via jump table `0x003c673c..0x003c67a4`)
- `+0x04` (`u32`): `flag` (checked in state `0`: `0 -> next=1`, `!=0 -> next=2`)
- `+0x08` (`u32`): `mode` (checked in states `3`, `4`, `2` sub-case `1`)
- `+0x0c` (`u32`): `sub_id` (`0` or `1`, written in state `4`, read in states `5`, `6`)
- `+0x10` (`void*`): `list_box` (menu widget handle created by `0x0025c7c4` and queried via `0x002564cc`, `0x0022a5f8`, `0x0022a5d8`, `0x0022a53c`, `0x0022a594`)
- `+0x14..+0x16` (`u8[3]`): zeroed in state `0x0d` (`btl Bad Menu`)
- `+0x18` (`u32`): zeroed in state `0x0d`
- `+0x1c` (`s32`): set to `-1` in states `0x0b` (`btl Param Menu`) and `0x0d` (`btl Bad Menu`)

### `ctx` (`r6`) Offsets Accessed
- `+0x5c`: passed as `r0` to `0x0025c7c4(..., 0x73, 0, 0)` when creating menus
- `+0x68`: set to `0x16` on cancel (`ui_func_002bffbc(1) != 0`) in state `1`
- `+0xc0`, `+0xc4`: `{ -1, val }` / `{ val, -1 }` written in state `1` sub-case `0`
- `+0x13c`, `+0x140`, `+0x14c` (`u8`): written in state `1` sub-cases `7`, `8`, `9`
- `+0x1e98`: pointer to array of `109` (`0x6d`) elements of stride `0x114` (`(i + i*4 + i*64) * 4`); in state `8` sub-cases `1..3`, if `(elem[+0x50] & 3) == 3`, writes `0x00439cf8` color to `elem[+0x64, +0x68, +0x6c]`
- `+0x2268`: `u32` passed to `0x0022a53c` in state `0x11` (`btl Talk Menu`)
- `+0x2f28`: `s32` written from `*(s16*)(0x00434388 + 2)` in state `1` sub-case `10` (`0x0a`)
- `+0x44a0`, `+0x44a8`, `+0x44ac`: bitfield flags modified in state `1` sub-cases `4..6, 0x0b..0x0e`, state `0x11` (read), state `0x17` (read), and state `0x18` (bits `3`, `4` of `+0x44ac`)

### Globals / `.rodata` Referenced (Literal Pools `0x003c76f0..0x003c774c`, `0x003c7980..0x003c7984`)
- `0x00434388`: `+0x00` (`u8`), `+0x02` (`s16`), `+0x04` (`u32`), `+0x08` (`DebugMenuWork*` used by `ui_func_001d3ca4`)
- `0x00435dc0` (`u32`), `0x00435dd8` (`u32`)
- `0x00439ce0..0x00439ce3` (`u8[4]`), `0x00439ce8` (`u32`), `0x00439cf0` (`u32`), `0x00439cf4` (`u32`), `0x00439cf8` (`u32` RGBA color)
- `0x00439a50`: `s16[12]` array (`+0x00..+0x16`)
- Menu descriptors & titles: `0x00434588` / `'btl Debug Menu'` (`0x00400534`), `0x004357c8` / `'btl Camera Menu'` (`0x004005a8`), `0x00434e28` / `'btl Param Menu'` (`0x00400598`), `0x00434fc8` / `'btl Bad Menu'` (`0x00400588`), `0x004353a8` / `'btl Talk Menu'` (`0x00400578`), `0x00435788` / `'btl Result Menu'` (`0x00400558`).

## 5. State Machine & Callees (`36` External Functions)

### Top-Level States (`work->state` at `0x003c673c..0x003c67a4`)
- `0x00`: If `work->flag == 0`, `state = 1`; else `state = 2`.
- `0x01`: Sub-switch (`15` cases, `0x003c67d4..0x003c680c`) on `0x002564cc(work->list_box)`; handles menu item reads/writes and transitions to `0x1a` on confirm (`0x002bffbc(0)`) or cancel (`0x002bffbc(1)`).
- `0x02`: Sub-switch (`11` cases, `0x003c6b7c..0x003c6ba4`) on `0x002564cc(work->list_box)`; dispatches to states `9, 3, 7, 0xb, 0xd, 0xf, 0x11, 0x13, 0x15, 0x17, 0x1a` on confirm.
- `0x03`, `0x0b`, `0x0d`, `0x11`, `0x17`, `0x19`: Menu setup (`0x0025c7c4` + `0x0025c550` + `0x0025c524` + `0x00262b40`) for Camera, Param, Bad, Talk, Result, and Debug menus; transition to `4, 0xc, 0xe, 0x12, 0x18, 0`.
- `0x04`: Reads `0x002564cc(work->list_box)`, sets `work->sub_id` & `state = 5` if `mode == 1`; handles confirm/cancel -> `0x19`.
- `0x05`, `0x06`: Sub-mode (`work->sub_id == 0/1`) helpers (`0x003c5c24`, `0x003c60d8`, `0x003c6224`, `0x003c65d0`) -> states `6` and `3`.
- `0x07`, `0x09`, `0x0a`, `0x0c`, `0x0e`, `0x10`, `0x12`, `0x14`, `0x16`: Delegate to `battle_func_*` / `ui_func_*` helpers (`0x003c3fcc`, `0x003c3c24`, `0x003c42d4`, `0x003c4cec`, `0x003c35f0`, `0x003c4970`, `0x003c5160`, `0x003c474c`, `0x003c481c`, `0x003c4be4`, `0x003c55ac`, `0x003c5900`).
- `0x08`: Sub-switch (`22` cases, `0x003c73dc..0x003c7430`) updating `0x00439ce0..0x00439cf8`, `0x00439a50`, and `ctx+0x1e98` element colors.
- `0x18`: Reads `0x002564cc(work->list_box)` (`0` or `1`) and toggles bits `3`/`4` in `*(u32*)(ctx + 0x44ac)`.
- `0x1a`: Returns `-1`.

### Callees (`36` total)
- **Menu / ListBox / Input (`14`):** `0x0022a4d8`, `0x0022a53c`, `0x0022a594`, `0x0022a5d8`, `0x0022a5f8`, `0x0024f1a4`, `0x002564cc`, `0x0025c524`, `0x0025c550` (`AsdListBox_func_0025c550`), `0x0025c7c4`, `0x00262b40`, `0x002bf41c`, `0x002bffbc`, `0x002c45b8`.
- **TBB (`3`):** `0x002c0e4c` (`Tbb_GetRowCount`), `0x002c0e9c` (`Tbb_GetPayloadData`), `0x002c0ec4` (`Tbb_GetGlobalSubTable`).
- **Battle/UI sub-handlers (`19`):** `0x003bc164`, `0x003bc898`, `0x003c3588`, `0x003c35f0`, `0x003c3c24`, `0x003c3fcc`, `0x003c42d4`, `0x003c474c`, `0x003c481c`, `0x003c4970`, `0x003c4be4`, `0x003c4cec`, `0x003c5160`, `0x003c55ac`, `0x003c5900`, `0x003c5c24`, `0x003c60d8`, `0x003c6224`, `0x003c65d0`.

## 6. Readiness for C++ Implementation

- **Ready for clean C++ reconstruction** (pure ARM state machine, no Thumb interworking, no VFP/float instructions, `4724`-byte budget).
- **Prerequisites before replacing the naked block in `src/battle/battle_scout.cpp`:**
  1. Fix the stale 3-arg `Btl_DemonNegotiationCalc(DemonScoutWork*, u32, u32)` declaration in `include/battle/battle_scout.h` to the true 2-arg ABI `(void* work, void* ctx)` (and decide whether to retain the symbol name `Btl_DemonNegotiationCalc` or rename it).
  2. Note `config/functions.csv:9870` currently marks `0x003c6714` as `matching`; replacing it with semantic C++ will require updating its classification/record per project policy.
