# H18 `src/battle/btl_main.cpp` Naked-Function Recon & ABI Contracts

Date: 2026-12-12  
Owner: `recon-remaining`  
Sources verified:
- `src/battle/btl_main.cpp`
- `config/functions.csv`
- `config/game_info.json`
- `extracted/exefs/code.bin` (`.text` base `0x00100000`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)

---

## 1. Byte-Level Inventory & Span Decomposition

All 7 `__attribute__((naked))` blocks in `src/battle/btl_main.cpp` match `extracted/exefs/code.bin` byte-for-byte. However, **2 of the 7 `config/functions.csv` spans (`btlMain_DrawUp`, `btlMain_DrawDown`) pack 3 distinct functions each**, and `Btl_ActionCalc` has an **`aapcs-vfp` signature with `f32` in `s0` and stack arguments** that is currently truncated in `btl_main.cpp`.

| `functions.csv` Name | `btl_main.cpp` Line | Address Range | Total Size | Byte Match vs `code.bin` | Internal Decomposition | ABI / VFP | Readiness |
| --- | --- | --- | --- | --- | --- | --- | --- |
| `btlMain_Init` | 12 | `0x001B0CB0..0x001B0FDC` | 812 (`0x32C`) | Exact | Single function (`0x001B0CB0..0x001B0F3C`) + string/literal pool (`0x001B0F3C..0x001B0FDC`) | ARM AAPCS, no VFP | **Ready** (indexes into `DrawUp`/`DrawDown` spans until split) |
| `btlMain_Setup` | 84 | `0x001B6A98..0x001B71B8` | 1824 (`0x720`) | Exact | Single function with mid-body literal pool (`0x001B6FB0..0x001B7008`) & trailing pool (`0x001B71AC..0x001B71B8`) | ARM AAPCS; internal VFP only (13 insns) | **Ready** |
| `btlMain_Calc` | 159 | `0x001B55F0..0x001B6A98` | 5288 (`0x14A8`) | Exact | Single function (25-state `ldrlo pc` jump table at `0x001B5614`) + literal pools | ARM AAPCS; internal VFP only (7 insns); returns `0` or `-1` | **Ready (large)** |
| `btlMain_DrawUp` | 337 | `0x001E4990..0x001E4AE4` | 340 (`0x154`) | Exact | **3 functions**: `btlEffect_TaskDtor_001e4990` (`0x001E4990..0x001E49C4`, 52 B), `btlMain_Noop_001e49c4` (`0x001E49C4..0x001E49CC`, 8 B), `btlMain_DrawUp_impl` (`0x001E49CC..0x001E4AE4`, 280 B) | ARM AAPCS; `DrawUp_impl` calls `ui_func_002c0b1c` via `s0..s4` (`aapcs-vfp`) | **Needs split** before C++ conversion |
| `btlMain_DrawDown` | 373 | `0x0020EEE8..0x0020F35C` | 1140 (`0x474`) | Exact | **3 functions**: `btlMain_Dtor` (`0x0020EEE8..0x0020F23C`, 852 B), `btlMain_Noop_0020f23c` (`0x0020F23C..0x0020F244`, 8 B), `btlMain_DrawDown_impl` (`0x0020F244..0x0020F35C`, 280 B) | ARM AAPCS; `DrawDown_impl` calls `ui_func_002c0b1c` via `s0..s4` (`aapcs-vfp`) | **Needs split** before C++ conversion |
| `Btl_ActionCalc` | 441 | `0x003CCCD8..0x003CF0C0` | 9192 (`0x23E8`) | Exact | Single function (`0x003CCCD8..0x003CF000`) + literal pool | **`aapcs-vfp`** (`s0` float arg + `r0..r3` + 8 stack args) | **Signature fix + large** |
| `Btl_CameraCalc` | 756 | `0x003D3DD4..0x003D58C4` | 6896 (`0x1AF0`) | Exact | Single function (`0x003D3DD4..0x003D58C4`) | ARM AAPCS; internal VFP only (18 insns) | **Ready (large)** |

> **Critical C++ Migration Hazard:** `btlMain_Init` (`0x001B0E4C..0x001B0F0C`) references `0x0020EEE8` (`btlMain_Dtor`), `0x0020F23C` (`btlMain_DrawDown + 0x354`), `0x0020F244` (`btlMain_DrawDown + 0x35C`), `0x001E49C4` (`btlMain_DrawUp + 0x34`), and `0x001E49CC` (`btlMain_DrawUp + 0x3C`), while `btlEffect_func_001f80b0+0xd4` (`0x001F8184`) references `0x001E4990`. Converting `btlMain_DrawUp` or `btlMain_DrawDown` to C++ **requires splitting those sub-functions into distinct symbols** and updating `btlMain_Init`.

---

## 2. Per-Function Contracts

### 2.1 `btlMain_Init` (`0x001B0CB0..0x001B0FDC`, 812 B)
- **ABI & Signature:** `void btlMain_Init(void* arg0, s32 arg1)` (ARM AAPCS; preserves `{r4-r8, sb, lr}`).
- **Callers / Refs:** Function pointer in `.data` at `0x00446E3C`.
- **Callees:** `engine_func_002c4b84` (`0x002C4B84`), `camp_func_002a8a08` (`0x002A8A08`), `ui_func_002bcf58` (`0x002BCF58`), `battle_func_00282e54` (`0x00282E54`), `engine_func_002c5ff4` (`0x002C5FF4`), `btlMain_Setup` (`0x001B6A98`), `engine_func_002c5978` (`0x002C5978`), `camp_func_002c4c00` (`0x002C4C00`, 5 draw tasks).
- **Memory Effects:** Allocates `BtlMainWork` into `g_BtlMainWork` (`0x00435D90`), calls `btlMain_Setup(work)`, registers `"btlMain Calc"` (`btlMain_Calc` / `btlMain_Dtor`) and 5 draw tasks (`0x73`, `0xE6`, `0x80`, `0xDE`, `0xE9`) using `0x001E49C4`, `0x0020F23C`, `0x001E49CC` (x2), and `0x0020F244`.
- **Readiness:** **Ready.**

### 2.2 `btlMain_Setup` (`0x001B6A98..0x001B71B8`, 1824 B)
- **ABI & Signature:** `void btlMain_Setup(BtlMainWork* work)` (ARM AAPCS; preserves `{r3-fp, lr}`).
- **Callers:** `btlMain_Init+0xc8` (`0x001B0D78`).
- **Callees:** `btlAction_func_0019d84c` (`0x0019D84C`), `battle_func_002bf41c` (`0x002BF41C`), `script_vm_func_0027dd94` (`0x0027DD94`), `battle_func_00394c6c` (`0x00394C6C`), `btlMain_func_0033a648` (`0x0033A648`), `engine_func_002c4b30` (`0x002C4B30`), `engine_func_002c4b84` (`0x002C4B84`), `battle_func_002a84bc` (`0x002A84BC`), `camp_func_002c4450` (`0x002C4450`), `engine_func_002c4360` (`0x002C4360`), `script_vm_func_002a755c` (`0x002A755C`), `battle_func_002ae3f0` (`0x002AE3F0`).
- **Memory Effects:** Resets `BtlMainWork` fields, frees/resets `work+0x4A44` and `work+0x4A48`, and populates `work+0x8C..+0xB4` with active battle unit IDs (`1..0x18F`).
- **Readiness:** **Ready.**

### 2.3 `btlMain_Calc` (`0x001B55F0..0x001B6A98`, 5288 B)
- **ABI & Signature:** `s32 btlMain_Calc(void* task_ctx)` (ARM AAPCS; `task_ctx` ignored; returns `0` normally or `-1` on exit state; preserves `{r4-fp, lr}`).
- **Callers / Refs:** `btlMain_Init+0x2d0` (`0x001B0F80`).
- **Callees:** 73 external functions (battle state machine, TBB readers, script VM, sound, camera, UI).
- **Memory Effects:** Reads `g_BtlMainWork` (`0x00435D90`), dispatches `work->state` (`+0x64`, 25-case jump table `0..0x18`), updates battle flow, party/enemy state, and transitions.
- **Readiness:** **Ready (large).**

### 2.4 `btlMain_DrawUp` Span (`0x001E4990..0x001E4AE4`, 340 B)
- **A. `btlEffect_TaskDtor_001e4990` (`0x001E4990..0x001E49C4`, 52 B):** `s32 fn(void* task_ctx)` (ARM AAPCS; calls `ui_func_002c0ac8(task_ctx)`, tail-calls `engine_func_003dd3d0(*(void**)(0x00435D00 + 0x18), arg)` if non-null, else returns `0`). Caller: `btlEffect_func_001f80b0+0xd4` (`0x001F8184`).
- **B. `btlMain_Noop_001e49c4` (`0x001E49C4..0x001E49CC`, 8 B):** `s32 fn(void*)` (`mov r0, #0; bx lr`). Caller: `btlMain_Init+0x1c0` (`0x001B0E70`).
- **C. `btlMain_DrawUp_impl` (`0x001E49CC..0x001E4AE4`, 280 B):** `s32 btlMain_DrawUp(void* task_ctx)` (ARM AAPCS; `task_ctx` ignored; returns `0`). Reads `*(void**)(g_BtlMainWork + 0x4A0C)`, pushes render target `5` via `ui_func_002c5f7c`, calls `ui_func_002c3ba8`, `ui_func_002c1d3c`, `ui_func_002c0b1c` (`aapcs-vfp`, `s0..s4 = {0, 0, 400.0f, 240.0f, 0}`), `ui_func_0025b988`, and pops render target. Caller: `btlMain_Init+0x210` (`0x001B0EC0`, 2 tasks).
- **Readiness:** **Needs split** into 3 symbols.

### 2.5 `btlMain_DrawDown` Span (`0x0020EEE8..0x0020F35C`, 1140 B)
- **A. `btlMain_Dtor` (`0x0020EEE8..0x0020F23C`, 852 B):** `s32 btlMain_Dtor(void* task_ctx)` (ARM AAPCS; 23 callees; tears down battle subsystems/allocations and tail-calls `battle_func_002c45b8`). Caller: `btlMain_Init+0x19c` (`0x001B0E4C`).
- **B. `btlMain_Noop_0020f23c` (`0x0020F23C..0x0020F244`, 8 B):** `s32 fn(void*)` (`mov r0, #0; bx lr`). Caller: `btlMain_Init+0x1e8` (`0x001B0E98`).
- **C. `btlMain_DrawDown_impl` (`0x0020F244..0x0020F35C`, 280 B):** `s32 btlMain_DrawDown(void* task_ctx)` (ARM AAPCS; `task_ctx` ignored; returns `0`). Reads `*(void**)(g_BtlMainWork + 0x4A10)`, pushes render target `1` via `ui_func_002c5f7c`, calls `ui_func_002c0b1c` (`aapcs-vfp`, `s0..s4 = {0, 0, 320.0f, 240.0f, 0}`), `ui_func_0025b988`, and pops render target. Caller: `btlMain_Init+0x25c` (`0x001B0F0C`).
- **Readiness:** **Needs split** into 3 symbols.

### 2.6 `Btl_ActionCalc` (`0x003CCCD8..0x003CF0C0`, 9192 B)
- **ABI & Signature:** **`aapcs-vfp`** with `r0` (`BtlActionWork* action`), `r1` (`void* btl_ctx`), `r2`, `r3`, **`s0` (`f32`)**, plus **8 stack-word arguments** (caller `Btl_CameraCalc+0x2b0` stores 8 words at `[sp+0x00..0x1C]`, and `Btl_ActionCalc` pushes `{r0-r3}`, `{d0}`, `{d8,d9}`, and reads `[sp+0x18c..0x194]` as well as saved `{r0-r3}`). Returns `s32` in `r0`. Preserves `{r4-fp, lr}`, `{d8, d9}`.
- **Callers:** `Btl_CameraCalc+0x2b0` (`0x003D4084`).
- **Callees:** 55 external functions; 63 VFP instructions.
- **Memory Effects:** Updates `action`, `btl_ctx+0x10`, and battle action/camera state via `0x00435D18` / `0x00435D48`.
- **Readiness:** **Blocked on signature fix** (current C++ declaration only lists 2 args and omits `s0` + stack args) and high complexity (9192 B).

### 2.7 `Btl_CameraCalc` (`0x003D3DD4..0x003D58C4`, 6896 B)
- **ABI & Signature:** `void Btl_CameraCalc(BtlCameraWork* camera, void* btl_ctx)` (ARM AAPCS; preserves `{r4-fp, lr}`, `{d8}`).
- **Callers:** `battle_func_003d236c+0x38c` (`0x003D26F8`, tail branch).
- **Callees:** 60 external functions including `Btl_ActionCalc` (`0x003CCCD8`); 18 VFP instructions.
- **Memory Effects:** Computes battle camera/action sequencing using `0x00435D18`, `0x004342C8..0x0043434C`, and `0x00439CA8`.
- **Readiness:** **Ready (large).**
