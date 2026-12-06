# `tmnlMain_DrawDown` Contract (`src/battle/btl_target_select.cpp`)

## 1. Identity & Exact Bounds
- **Symbol**: `smt4::battle::tmnlMain_DrawDown`
- **Source location**: `src/battle/btl_target_select.cpp:242-262` (currently `__attribute__((naked))`), declared in `include/battle/target_select.h:30`
- **Address**: `0x002e08d4` – `0x002e0af4`
- **Size**: `544` bytes (`0x220` bytes = 136 ARM32 words: 133 instructions at `0x002e08d4..0x002e0ae4`, 3 literal-pool words at `0x002e0ae8..0x002e0af0`)
- **`config/functions.csv:6316`**: `0x002e08d4,544,matching,battle,tmnlMain_DrawDown,src/battle/btl_target_select.cpp`
- **Binary verification**: `extracted/exefs/code.bin` (base `0x00100000`, file offset `0x1e08d4..0x1e0af4`) matches all 136 `.word` entries in `src/battle/btl_target_select.cpp` 100%.

## 2. ABI, Arguments & Return Value
- **ISA / Mode**: ARM32 (no Thumb bit; sole pointer reference is `0x002e08d4`).
- **Calling convention**: AAPCS with VFP hard-float (`-mfloat-abi=hard` — `engine_func_00286834` receives its `f32` argument in `s0`).
- **Arguments**: `void* task_ctx` in `r0` — **unused** (`0x002e08d4` immediately overwrites `r0` with `0x00432ce0` before reading `r0`).
- **Return value**: Sets `r0 = 0` (`mov r0, #0` at `0x002e0ae0`) on both early-exit and normal-exit paths, matching other `AsdTask_CreateDraw` callbacks (`btlTargetSelect_DrawUp`, `StaffRoll_U_UR_Draw`). C++ declaration in `include/battle/target_select.h:30` is `void tmnlMain_DrawDown(void* task_ctx)`.
- **Callee-saved registers**: `push {r4, r5, r6, r7, r8, lr}` / `pop {r4, r5, r6, r7, r8, pc}`.

## 3. Callers & Callees

### Callers
- **Direct `bl` callers in `code.bin`**: None (`0`).
- **Pointer references in `code.bin`**:
  - `0x001db248` (literal pool of `tmnlMain_func_001dafbc` at `0x001dafbc`, `src/camp/title_flow.cpp:467-476`), which registers it as a draw task:
    ```cpp
    AsdTask_CreateDraw(
        "TMNL UD", 0xd3, 0, 0,
        reinterpret_cast<void(*)(void*)>(0x002e08d4),
        0, 0, calc_task);
    ```

### Callees
| Address | Symbol / Existing Name | Signature | Arguments Passed |
|---|---|---|---|
| `0x00286834` | `engine_func_00286834` | `u32 engine_func_00286834(u32 a0, f32 f0)` | `(6, 0.0f)` (`r0=6`, `s0=0.0f`) |
| `0x002c5f7c` | `ui_func_002c5f7c` | `u32 ui_func_002c5f7c(s32 mode, s32 sub_mode)` | `(1, 0)` |
| `0x002c5fa4` | `battle_func_002c5fa4` | `u32 battle_func_002c5fa4(u32 a0, u32 a1, u32 a2)` | `(6, 1, 0)` |
| `0x00281adc` | `engine_func_00281adc` (`UiPart_SubmitD`) | `void engine_func_00281adc(u32 handle)` | `handle` from `TerminalMainWork` slot `i` (`0..3`) |
| `[slot + 0x1C]` | GPU state stack flush callback | `void (*)(u32 val)` | `val` in `r0` (on push or pop when `slot[0x18] != 0 \|\| old != new`) |

## 4. Globals & Memory / Struct Effects

### `g_TerminalMainWork` (`0x00432ce0`, `TerminalMainWork*`, `include/camp/title_flow.h:178-222`)
1. **Guard check (`0x002e08dc..0x002e08ec`)**:
   - Reads `u32 state = work->field_10` (`+0x010`).
   - If `state - 1 >= 0x63` (unsigned), i.e. `state == 0 || state > 99`, returns immediately without touching `g_AsdGpuState` or submitting UI parts.
2. **UI part submission loop (`0x002e09ec..0x002e0a10`)**:
   - Loops `i = 0, 1, 2, 3` over 4 consecutive 12-byte (`0x0C`) slots starting at `work + 0x564`:
     - Slot `i` base: `reinterpret_cast<const u8*>(work) + i * 12`.
     - Active flag (`u8`): at `slot + 0x56C` (`TerminalMainWork` offsets `+0x56C`, `+0x578`, `+0x584`, `+0x590`, currently `pad_56c[0]`, `pad_578[0]`, `pad_584[0]`, `pad_590[0]`).
     - Part handle (`u32`): at `slot + 0x568` (`TerminalMainWork` offsets `+0x568`, `+0x574`, `+0x580`, `+0x58C`, i.e., `field_568`, `field_574`, `field_580`, `field_58c`).
   - If `active != 0`, calls `engine_func_00281adc(handle)`.

### `g_AsdGpuState` (`0x0044ea00`, `u8*`, already declared in `src/battle/btl_target_select.cpp:182`)
Uses the same GPU state stack layout as `StaffRoll_U_UR_Draw` (`src/battle/btl_target_select.cpp:200-238`):
- Stack header:
  - `+0x00` (`u32`): `count` (stack depth / top index)
  - `+0x08 + count * 4` (`u32`): stack entries
  - `+0x18` (`u8`): `dirty` flag (cleared to `0` after flush)
  - `+0x1C` (`void (*)(u32)`): flush callback
- **Push order** (`0x002e08f0..0x002e09ec`):
  1. `g_AsdGpuState + 0x126C` (`+0x1000 + 0x26C`) <- `engine_func_00286834(6, 0.0f)`
  2. `g_AsdGpuState + 0x124C` (`+0x1000 + 0x24C`) <- `ui_func_002c5f7c(1, 0)`
  3. `g_AsdGpuState + 0x12AC` (`+0x1000 + 0x2AC`) <- `battle_func_002c5fa4(6, 1, 0)`
- **Pop order** (`0x002e0a14..0x002e0ae0`, exact reverse):
  1. `g_AsdGpuState + 0x12AC`
  2. `g_AsdGpuState + 0x124C`
  3. `g_AsdGpuState + 0x126C`

On push, `prev = entries[count]`, `count++`, `entries[count] = val`; if `dirty != 0 || prev != val`, calls `flush(val)` and sets `dirty = 0`.
On pop, `popped = entries[count]`, `count--`, `top = entries[count]`; if `dirty != 0 || popped != top`, calls `flush(top)` and sets `dirty = 0`.

## 5. Literal Pool Constants
- `0x002e0ae8`: `0x00432ce0` (`&g_TerminalMainWork`)
- `0x002e0aec`: `0x0044ea00` (`&g_AsdGpuState`)
- `0x002e0af0`: `0x00000000` (`0.0f`)

## 6. Readiness for C++ Implementation
**Ready.** All callees, globals, struct offsets, and stack push/pop mechanics are fully recovered and match existing patterns in `src/battle/btl_target_select.cpp` (`StaffRoll_U_UR_Draw`) and `include/camp/title_flow.h` (`TerminalMainWork`).
- `g_AsdGpuState` and `ui_func_002c5f7c` are already declared in `src/battle/btl_target_select.cpp`.
- `g_TerminalMainWork` (`0x00432ce0`) can be referenced via `#include "camp/title_flow.h"` (or an `extern "C"`/pointer declaration matching `TerminalMainWork` layout).
- `engine_func_00286834(u32, f32)`, `battle_func_002c5fa4(u32, u32, u32)`, and `engine_func_00281adc(u32)` need `extern "C"` declarations in `src/battle/btl_target_select.cpp`.
- Local `PushGpuStack` / `PopGpuStack` helpers can cleanly eliminate duplication across the 3 push/pop pairs (and optionally `StaffRoll_U_UR_Draw` if desired, though keeping scope tight to `tmnlMain_DrawDown` is safest).
