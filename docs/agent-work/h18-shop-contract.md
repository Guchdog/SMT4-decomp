# H18 Contract: `src/shop/shop.cpp` & `src/shop/shop_catalog.cpp`

**Status:** Recon complete (verified against `extracted/exefs/code.bin` at image base `0x00100000` and `config/functions.csv`).

---

## Summary Table

| Symbol (`functions.csv`) | Address Range | Size (B) | `code.bin` Offset | ABI | Actual Structure / Role | Readiness |
|---|---|---|---|---|---|---|
| `shopMain_DrawUp` | `0x001fdf4c`–`0x001fe3b8` | `1132` (`0x46c`) | `0x000fdf4c`–`0x000fe3b8` | `pcs("aapcs")` (1 `vldr s0` in subfn #7) | **Bundle of 7 separate task callbacks** (see §1) | **Ready if split into 7 functions** |
| `shopMain_DrawDown` | `0x0021ee14`–`0x0021f39c` | `1416` (`0x588`) | `0x0011ee14`–`0x0011f39c` | `pcs("aapcs")` (VFP `d8-d9` callee-saved) | **Bundle of 8 separate task callbacks** (see §2) | **Ready if split into 8 functions** |
| `Ui_ShopInventoryCatalog` | `0x003b35a8`–`0x003b4bc0` | `5656` (`0x1618`) | `0x002b35a8`–`0x002b4bc0` | `pcs("aapcs")` at boundary (VFP `d8-d10` + `aapcs-vfp` callees) | Result/inventory catalog UI renderer (`Result_DrawUp` callee) | **Ready (fix signature to 3 args)** |

---

## 1. `shopMain_DrawUp` (`0x001fdf4c`, `1132` bytes, `src/shop/shop.cpp:192-231`)

**Critical Finding:** This `functions.csv` span is **not** a single function. It contains **7 independent functions**, each referenced by pointer from a different UI module initializer (`0` direct `bl` callers):

| # | Entry VA | End VA | Size (B) | Signature / Return | Referenced By (Pointer Ref) | Key Callees / Effects |
|---|---|---|---|---|---|---|
| 1 | `0x001fdf4c` | `0x001fe08c` | `320` | `s32 fn(void*)` (returns `0` or `-1` on `state==3`) | `mikadoMain_func_001fc2ec+0x118` (`0x001fc404`) | State machine (`0..3`) on `*(u8**)(0x0044CFD0 + 4)`; allocs `0xEB0` bytes via `AsdMemory_func_002c23f8`, calls `engine_func_0025503c`, `0028757c`, `003ba954`, `ui_func_003bb61c`, `002a7b7c`, `00263e60`, `002b2520`. |
| 2 | `0x001fe08c` | `0x001fe0b4` | `40` | `s32 fn(void*)` (`0`) | `nameMain_Init+0x188` (`0x001d38d4`) | Reads `*(u8**)(0x0044D180 + 4)`; if `byte[0xD] == 1`, calls `ui_func_00398dc4(ptr + 0x10)`. |
| 3 | `0x001fe0b4` | `0x001fe0f8` | `68` | `s32 fn(void*)` (`0` via `b 0x2c583c`) | `qcMain_func_001a969c+0x234` (`0x001a98d0`) | Sets `*(u8*)(ptr + 0x18) = 1` on `0x0044DB88[1]`; frees `ptr[0x1C]` via `script_vm_func_002a72fc` + `engine_func_002b2520`, tail-calls `engine_func_002c583c(0)`. |
| 4 | `0x001fe0f8` | `0x001fe134` | `60` | `s32 fn(void*)` (`0`) | `qcMain_func_001a969c+0x26c` (`0x001a9908`) | If `0x0044DB88[1]->byte[0x19]` in `{1,3,4}` and `ptr[0x1C] != 0`, calls `ui_func_00384ce8(ptr[0x1C])`. |
| 5 | `0x001fe134` | `0x001fe15c` | `40` | `s32 fn(void*)` (`0`) | `qcMain_func_001a969c+0x250` (`0x001a98ec`) | If `0x0044DB88[1]` and `ptr[0x1C]` non-null, calls `ui_func_00384dc8(ptr[0x1C])`. |
| 6 | `0x001fe15c` | `0x001fe198` | `60` | `s32 fn(void*)` (`0`) | `shopMain_Init+0x15c` (`0x001d3c6c`) | Reads `*0x0044E050` (actual Shop state); if `byte[5]` in `{0,1,2}` and `ptr[0x18] != 0`, calls `ui_func_003a31a4(ptr[0x18])`. |
| 7 | `0x001fe198` | `0x001fe3b8` | `544` | `s32 fn(void*)` (`0`) | `tmnlMain_func_001dafbc+0x280` (`0x001db23c`) | Reads `*0x00432CE0` (`tmnlMain`), `*0x0044EA00` (UI draw stack); calls `engine_func_00286834(6)` (VFP `s0=0.0f`), `ui_func_002c5f7c`, `battle_func_002c5fa4`, `engine_func_00281adc` (4 slots at `r5+0x568`). |

- **Readiness:** Ready for C++ **only if** all 7 entry points are preserved (or split into 7 functions and `mikadoMain`/`nameMain`/`qcMain`/`shopMain`/`tmnlMain` are updated/kept pointing to each entry). Note `shopMain_DrawUp_Decompiled` stub at `src/shop/shop.cpp` is unrelated to `0x001fdf4c` (which is actually `mikadoMain_DrawUp`).

---

## 2. `shopMain_DrawDown` (`0x0021ee14`, `1416` bytes, `src/shop/shop.cpp:242-290`)

**Critical Finding:** This `functions.csv` span is also **not** a single function. It contains **8 independent functions**, each referenced by pointer from a UI module initializer (`0` direct `bl` callers):

| # | Entry VA | End VA | Size (B) | Signature / Return | Referenced By (Pointer Ref) | Key Callees / Effects |
|---|---|---|---|---|---|---|
| 1 | `0x0021ee14` | `0x0021f1ac` | `920` | `s32 fn(void*)` (`0`) | `mapIf_func_0018aba8+0x288` (`0x0018ae30`) | Reads `*0x00447A78`, `*0x0044EA00`; draws lower-screen UI using `ui_func_002c5f7c`, `002c3ba8`, `002c1d3c`, `002c0b1c`, `0025b988`, `camp_func_002bf6d0`, `script_vm_func_0024f7e8`, `camp_func_0024f7a8`, `func_002f46e4`, `ui_func_002bf460`, `00250b4c`, `002be77c`. |
| 2 | `0x0021f1ac` | `0x0021f1c4` | `24` | `void fn(void*)` | `nameMain_Init+0x17c` (`0x001d38c8`) | Sets `*(u8*)(*(u8**)(0x0044D180 + 4) + 0xC) = 1`. |
| 3 | `0x0021f1c4` | `0x0021f1ec` | `40` | `s32 fn(void*)` (`0`) | `nameMain_Init+0x190` (`0x001d38dc`) | Reads `0x0044D180[1]`; if `byte[0xD] == 1`, calls `ui_func_00397458(ptr + 0x10)`. |
| 4 | `0x0021f1ec` | `0x0021f204` | `24` | `void fn(void*)` | `shopMain_Init+0x150` (`0x001d3c60`) | Sets `*(u8*)(*0x0044E050 + 4) = 1`. |
| 5 | `0x0021f204` | `0x0021f240` | `60` | `s32 fn(void*)` (`0`) | `shopMain_Init+0x164` (`0x001d3c74`) | Reads `*0x0044E050`; if `byte[5]` in `{0,1,2}` and `ptr[0x18] != 0`, calls `shop_func_003a140c(ptr[0x18])`. |
| 6 | `0x0021f240` | `0x0021f258` | `24` | `void fn(void*)` | `tmnlMain_func_001dafbc+0x270` (`0x001db22c`) | Sets `*(u8*)(*0x00432CE0 + 4) = 1`. |
| 7 | `0x0021f258` | `0x0021f36c` | `276` | `s32 fn(void*)` (`0`) | `tmnlMain_func_001dafbc+0x290` (`0x001db24c`) | Reads `*0x00432CE0`, `*0x0044EA00`; if `work[0x10] == 1`, calls `ui_func_002be77c` with table `0x00432CF8`. |
| 8 | `0x0021f36c` | `0x0021f39c` | `48` | `s32 fn(void*)` (`0`) | `titleMain_func_001eb02c+0x1e8` (`0x001eb214`) | Sets `*(u8*)(*0x0044E300 + 4) = 1`; checks `byte[0x10]` and returns `0`. |

- **Readiness:** Ready for C++ **only if** all 8 entry points are preserved/split individually. Note `0x0021ee14` itself is `mapIf_DrawDown`, while `shopMain_DrawDown` is actually entries #4 (`0x0021f1ec`) and #5 (`0x0021f204`).

---

## 3. `Ui_ShopInventoryCatalog` (`0x003b35a8`, `5656` bytes, `src/shop/shop_catalog.cpp:7`)

- **Bounds:** `0x003b35a8` – `0x003b4bc0` (`5656` bytes = `0x1618`, `1414` ARM words; `code.bin` offset `0x002b35a8`–`0x002b4bc0`). Single function (`push {r0, r1, r2, r4-fp, lr}; vpush {d8-d10}; sub sp, sp, #0xf0` ... `pop {r4-fp, pc}`).
- **ABI & Signature:** `pcs("aapcs")` at function boundary (no float parameters/return); uses VFP internally (`aapcs-vfp` calls to `ui_func_002ba46c`, `ui_func_002bf558`, `ui_func_002be77c`, etc.).
  - **Actual Signature (3 arguments, NOT 2):** `s32 Ui_ShopInventoryCatalog(void* work, s32 y_offset, s32 param2)`
    - `r0` -> `r7`: `ResultWork* work` (accesses `work + 0x3560`).
    - `r1` -> `[sp, #0x10c]`: `s32 y_offset` (added to `(s32)s0` after `ui_func_002ba46c` to form `fp`).
    - `r2` -> `r6`: `s32 param2` (passed via stack arg to `ui_func_002bf558`).
  - **Return Value:** `0` (`mov r0, #0` at `0x003b4ba4`; caller ignores `r0`).
- **Callers (`1`):** `Result_DrawUp` at `0x001a1894` (`0x001a15b0+0x2e4`), passing `r0 = r4`, `r1 = ui_func_002bef7c(r4 + 0x20)`, `r2 = func_002bef70(r4 + 0x20)`.
- **Callees (`31` unique ARM direct callees, `1` indirect `blx r1` UI draw-stack flush):** Includes `ui_func_002ba46c`, `camp_func_002a8a08`, `camp_func_002a89e4`, `ui_func_002bf558`, `ui_func_002bf460`, `ui_func_002be77c`, `ui_func_002b9708`, `ui_func_002b0788`, `ui_func_002c615c`, `battle_func_002c5fa4`, `camp_func_0031ed1c`, `script_vm_func_002b66ec`, `engine_func_002b7118`, `engine_func_002be16c`, etc.
- **Readiness:** **Ready for C++ reconstruction**, provided the signature in `src/shop/shop_catalog.cpp` is corrected from 2 arguments `(ShopCatalogWork*, u32)` to 3 arguments `(void*, s32, s32)`.
