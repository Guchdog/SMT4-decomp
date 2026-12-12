# H18 `src/engine/map_runtime.cpp` Naked-Function Recon & ABI Contracts

Date: 2026-12-12  
Owner: `recon-remaining`  
Sources verified:
- `src/engine/map_runtime.cpp`
- `config/functions.csv`
- `config/game_info.json`
- `extracted/exefs/code.bin` (`.text` base `0x00100000`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)

---

## 1. Byte-Level Inventory

All 9 `__attribute__((naked))` functions in `src/engine/map_runtime.cpp` match `extracted/exefs/code.bin` byte-for-byte. Each span is a single standalone function followed by inline string constants and a trailing literal pool (no multi-function packing).

Note: `EventOpening3d_func_002f62d0` in `src/engine/map_runtime.cpp` corresponds to `3dEventOpening_func_002f62d0` in `config/functions.csv` (renamed in C++ because identifiers cannot start with a digit).

| `functions.csv` Name | `map_runtime.cpp` Line | Address Range | Total Size | Byte Match vs `code.bin` | ABI / VFP | Readiness |
| --- | --- | --- | --- | --- | --- | --- |
| `lmapMain_func_001d2b14` | 276 | `0x001D2B14..0x001D2E0C` | 760 (`0x2F8`) | Exact | ARM AAPCS; internal VFP only (28 insns) | **Ready** |
| `mapIf_func_0018aba8` | 442 | `0x0018ABA8..0x0018AE60` | 696 (`0x2B8`) | Exact | ARM AAPCS; internal VFP only (43 insns) | **Ready** |
| `NkmGrowEvent_func_0033bb94` | 609 | `0x0033BB94..0x0033BDC8` | 564 (`0x234`) | Exact | ARM AAPCS, no VFP; calls Thumb `0x002B7F0A` | **Ready** |
| `mapEnemy_func_001a8924` | 746 | `0x001A8924..0x001A8B4C` | 552 (`0x228`) | Exact | ARM AAPCS; internal VFP only (14 insns) | **Ready** |
| `mapDepart_func_0027ee6c` | 854 | `0x0027EE6C..0x0027F094` | 552 (`0x228`) | Exact | ARM AAPCS, no VFP | **Ready** |
| `3dEventOpening_func_002f62d0` | 976 | `0x002F62D0..0x002F64F8` | 552 (`0x228`) | Exact | ARM AAPCS; calls `ui_func_002c1ffc` with `s0..s3` (`aapcs-vfp`) | **Ready** |
| `mapEpl_func_001fa408` | 1113 | `0x001FA408..0x001FA5DC` | 468 (`0x1D4`) | Exact | ARM AAPCS; internal VFP only (15 insns); calls Thumb `ui_func_002be7fc` | **Ready** |
| `mapMain_func_001b4410` | 1222 | `0x001B4410..0x001B45C8` | 440 (`0x1B8`) | Exact | ARM AAPCS, no VFP | **Ready** |
| `naviMain_func_00291cac` | 1322 | `0x00291CAC..0x00291E48` | 412 (`0x19C`) | Exact | ARM AAPCS; internal VFP only (6 insns) | **Ready** |

---

## 2. Per-Function Contracts

### 2.1 `lmapMain_func_001d2b14` (`0x001D2B14..0x001D2E0C`, 760 B)
- **ABI & Signature:** `void lmapMain_func_001d2b14()` (ARM AAPCS; preserves `{r4-r8, lr}`).
- **Callers / Refs:** Function pointer in `.data` at `0x00446E60`.
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0x4F04` B), `engine_func_002c2b1c` (`0x002C2B1C`), `FrameTex_func_00280d30` (`0x00280D30`, arg `1`), `engine_func_00396534` (`0x00396534`, arg `work + 0xEC`), `engine_func_001b3ca0` (`0x001B3CA0`), `engine_func_002c5978` (`0x002C5978`, proc task with `FlowScript_ExecuteOpcode`? `0x001D3D40` / `0x0021EDD4`), `camp_func_002c4c00` (`0x002C4C00`, draw task with `ui_func_001fd950` / `0x002D4FDC`).
- **Memory Effects:** Allocates `0x4F04`-byte local-map work struct, stores pointer at `0x00447060`, initializes camera/projection floats at `*0x00447E88` (`+0x1C..+0x50`, `+0x15C`), zeroes 32-entry table at `+0xA10` and 128-entry table at `+0xB31`/`+0xB32`, clears `*(u8*)(sys + 0x790)` and `*(u8*)(0x0049F91C + 0x22B)`, and registers proc/draw tasks.
- **Readiness:** **Ready.**

### 2.2 `mapIf_func_0018aba8` (`0x0018ABA8..0x0018AE60`, 696 B)
- **ABI & Signature:** `void mapIf_func_0018aba8(void* arg0, u32 arg1)` (ARM AAPCS; preserves `{r4-r8, sb, sl, lr}`, `{d8}`; tail-calls `script_vm_func_00297c9c()`).
- **Callers:** `FlowScript_DispatchNativeCommands+0x238` (`0x001B80B0`), `FlowScript_ExecuteOpcode+0x1dc` (`0x001D3F1C`).
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0xCCE8` B), `camp_func_002c4c00` (`0x002C4C00`, 4 tasks using `0x001E5D5C`/`0x0019F97C`, `0x001E8390`, `shopMain_DrawDown` `0x0021EE14`, `ui_func_001e83fc` `0x001E83FC`), tail-calls `script_vm_func_00297c9c` (`0x00297C9C`).
- **Memory Effects:** Allocates `0xCCE8`-byte struct into `*0x00447A78`, initializes fields (`+0x14..+0x38`, `+0xCC70..+0xCCE4`, `*(u8*)(work+0x15) = (u8)arg1`), initializes 3 quad/vertex blocks at `0x004B5D30` (`+0x00`, `+0x630`, `+0xC60`) with `{-64, 16, -16, 64, 0}`.
- **Readiness:** **Ready.**

### 2.3 `NkmGrowEvent_func_0033bb94` (`0x0033BB94..0x0033BDC8`, 564 B)
- **ABI & Signature:** `u16 NkmGrowEvent_func_0033bb94(NkmGrowEventWork* work)` (ARM AAPCS; returns selected demon/skill ID `u16` in `r0`, or `0` if none). Preserves `{r4-r8, sb, lr}`.
- **Callers:** `ui_func_003004bc+0x3c` (`0x003004F8`).
- **Callees:** `engine_func_002c54f0` (`0x002C54F0`, alloc `0x3EA` B = `501 * u16`), `camp_func_002b9364` (`0x002B9364`), `camp_func_0029ec14` (`0x0029EC14`), `engine_func_002c0bcc` (`0x002C0BCC`, RNG), `0x002B7F0A` (Thumb `qsort` with comparator `0x0032B570`), `script_vm_func_0029c950` (`0x0029C950`), `script_vm_func_00295760` (`0x00295760`), `engine_func_002c4360` (`0x002C4360`, free).
- **Memory Effects:** Reads `work->+0x46` and `work->+0x34[0..7]`, scans compendium IDs `1..0x1F4`, writes selected `u16` into first zero slot of `work->+0x34[0..7]`, triggers `0x0029C950`/`0x00295760`, frees temporary `0x3EA`-byte buffer.
- **Readiness:** **Ready.**

### 2.4 `mapEnemy_func_001a8924` (`0x001A8924..0x001A8B4C`, 552 B)
- **ABI & Signature:** `void mapEnemy_func_001a8924(void* arg0)` (ARM AAPCS; preserves `{r4-r8, sb, sl, lr}`, `{d8}`).
- **Callers:** `FlowScript_DispatchNativeCommands+0xcdc` (`0x001B8B54`).
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0x30F4` B), `camp_func_002c4c00` (`0x002C4C00`, task `engine_func_0021edec`/`0x001D9198` with `arg0`), `engine_func_002c0bcc` (`0x002C0BCC`, arg `0x64`).
- **Memory Effects:** Allocates `0x30F4`-byte struct into `*0x00447600`, initializes 32 enemy slots (`0x180` B each starting at `+0x34`) and 21 trailing entries (`8` B each starting at `+0x304C`).
- **Readiness:** **Ready.**

### 2.5 `mapDepart_func_0027ee6c` (`0x0027EE6C..0x0027F094`, 552 B)
- **ABI & Signature:** `void mapDepart_func_0027ee6c(const MapDepartRequest* req)` (ARM AAPCS; preserves `{r4-r8, sb, lr}`).
- **Callers / Refs:** `FlowScript_DispatchNativeCommands+0x4100` (`0x001BBF78`), `FlowScript_ExecuteOpcode+0x366c` (`0x001D73AC`), `script_vm_func_0027079c+0x438` (`0x00270BD4`), `.data` ptr `0x00446E6C`.
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0x80` B), `engine_func_002c2b1c` (`0x002C2B1C`), `engine_func_0025c374` (`0x0025C374`), `engine_func_002c5978` (`0x002C5978`, proc task `0x002CA030`/`script_vm_func_001e5448`), `camp_func_002c4c00` (`0x002C4C00`, 2 draw tasks `0x002F4AE8`/`0x002CA650` and `0x002F4AE4`/`ui_func_002ca048`).
- **Memory Effects:** Allocates `0x80`-byte struct into `*0x004475B8`, copies fields from `req` based on `req->mode` (`0`, `1`, `2`, or `req == nullptr`), and copies `req+0x10..+0x1C` to `work+0x48..+0x54` if `*(s32*)0x0049F91C >= 0x64`.
- **Readiness:** **Ready.**

### 2.6 `3dEventOpening_func_002f62d0` (`0x002F62D0..0x002F64F8`, 552 B)
- **ABI & Signature:** `void* EventOpening3d_func_002f62d0()` (ARM AAPCS; returns `work->task` (`*(void**)(*0x0043DF98)`) in `r0`). Preserves `{r4-r8, sb, sl, lr}`. Calls `ui_func_002c1ffc` using `s0..s3` (`aapcs-vfp`).
- **Callers:** `engine_func_002f5fa8+0x2c` (`0x002F5FD4`).
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0x574` B), `engine_func_002c4b30` (`0x002C4B30`), `engine_func_002c2210` (`0x002C2210`), `ui_func_002c1774` (`0x002C1774`), `engine_func_002c20a8` (`0x002C20A8`), `ui_func_002c1ffc` (`0x002C1FFC`, `aapcs-vfp` `(cam, 1, 30.0f, 1.0f, 10000.0f, 1.6666666f)`), `ui_func_00298fec` (`0x00298FEC`), `engine_func_002c5978` (`0x002C5978`), `engine_func_002c1f28` (`0x002C1F28`), `engine_func_002a0c54` (`0x002A0C54`, `"event/oc/oc_loop.bcenv"`), `camp_func_00263e48` (`0x00263E48`, `"event/oc/oc_loop.bccam"`, `"event/oc/oc_start.bccam"`), `engine_func_0029a2d0` (`0x0029A2D0`, `"event/oc/oc_loop.bam"`).
- **Memory Effects:** Singleton-initializes `*0x0043DF98` (`0x574` B), sets up camera at `+0x04` and event assets at `+0x554..+0x570`.
- **Readiness:** **Ready.**

### 2.7 `mapEpl_func_001fa408` (`0x001FA408..0x001FA5DC`, 468 B)
- **ABI & Signature:** `void mapEpl_func_001fa408(u32 arg0, u32 arg1)` (ARM AAPCS; compares `arg0`, `arg1` against signed bytes `(s8)entry[0]`, `(s8)entry[1]`). Preserves `{r4-r8, sb, sl, fp, lr}`, `{d8}`.
- **Callers:** `FlowScript_DispatchNativeCommands+0x1188` (`0x001B9000`), `FlowScript_DispatchNativeCommands+0x7854` (`0x001BF6CC`).
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0x188` B into `*0x00447A10`), `engine_func_002fb3b8` (`0x002FB3B8`), `engine_func_002c9ba4` (`0x002C9BA4`), `ui_func_002be7fc` (Thumb `UiText_Format`), `engine_func_002c5e3c` (`0x002C5E3C`), `effParts_func_002a51dc` (`0x002A51DC`), `engine_func_002a3d50` (`0x002A3D50`).
- **Memory Effects:** Lazy-allocates `0x188`-byte manager (`16` x `0x18`-byte slots at `+0x08`) at `*0x00447A10`, loads matching effect entries, and updates slot positions via `engine_func_002a3d50`.
- **Readiness:** **Ready.**

### 2.8 `mapMain_func_001b4410` (`0x001B4410..0x001B45C8`, 440 B)
- **ABI & Signature:** `void mapMain_func_001b4410()` (ARM AAPCS; preserves `{r4-r7, lr}`).
- **Callers / Refs:** Function pointer in `.data` at `0x00446E48`.
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0xC8` B), `engine_func_002c2b1c` (`0x002C2B1C`), `FrameTex_func_00280d30` (`0x00280D30`, arg `1`), `mapEpl_func_00192298` (`0x00192298`), `engine_func_001b4664` (`0x001B4664`), `engine_func_001b3ca0` (`0x001B3CA0`), `engine_func_00192320` (`0x00192320`), `engine_func_0018ab7c` (`0x0018AB7C`), `engine_func_001923d0` (`0x001923D0`), `engine_func_001a8b64` (`0x001A8B64`), `engine_func_002c5978` (`0x002C5978`, proc task `0x0020FD2C`/`FlowScript_DispatchNativeCommands`), `camp_func_002c4c00` (`0x002C4C00`, draw task `0x002CA688`/`0x001E9414`).
- **Memory Effects:** Allocates `0xC8`-byte main map work struct into `*0x00447E28`, zeroes flags/fields, clears `*(u8*)(0x0049F91C + 0x22B)` and `*(u8*)(sys + 0x790)`, initializes map subsystems, and registers proc/draw tasks.
- **Readiness:** **Ready.**

### 2.9 `naviMain_func_00291cac` (`0x00291CAC..0x00291E48`, 412 B)
- **ABI & Signature:** `void naviMain_func_00291cac(u32 unused_r0, u32 arg1)` (ARM AAPCS; `r0` is ignored, `r1` is passed to `engine_func_00240e1c`; preserves `{r4-r8, lr}`).
- **Callers:** `engine_func_001924a8+0xc` (`0x001924B4`), `FlowScript_DispatchNativeCommands+0x97c` (`0x001B87F4`), `FlowScript_ExecuteOpcode+0x630` (`0x001D4370`).
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`, alloc `0x12344` B), `engine_func_00399594` (`0x00399594`), `CommonBg_func_00289b4c` (`0x00289B4C`), `script_vm_func_002c0ba8` (`0x002C0BA8`, arg `0x16`), `0x00289AE8` (conditional if `== 0`), `ButtonHelp_Init` (`0x0028D974`), `engine_func_00240e1c` (`0x00240E1C`, `arg1`), `engine_func_002c5978` (`0x002C5978`, `"NAVI PROC"`), `camp_func_002c4c00` (`0x002C4C00`, `"NAVI DOWN"`, `"NAVI FADE DRAW"`), `engine_func_003c2c58` (`0x003C2C58`), tail-calls `0x003C2C20(work + 0x12334, 0, 0)`.
- **Memory Effects:** Allocates `0x12344`-byte navi work struct into `*0x0044CDF0`, initializes fields/subsystems, creates `"NAVI PROC"`, `"NAVI DOWN"`, `"NAVI FADE DRAW"` tasks, and tail-calls `0x003C2C20`.
- **Readiness:** **Ready.**
