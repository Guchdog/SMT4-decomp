# `0x002BF9F0` (`ui_func_002bf9f0`) — Contract & Status

## 1. Identity, Bounds, and Current Source Status

- **Address range:** `0x002BF9F0..0x002BFC87` (664 bytes, 166 contiguous 32-bit ARM instructions in `extracted/exefs/code.bin`).
- **Ledger entry:** `config/functions.csv:5719` — `0x002bf9f0,664,non_matching,ui,ui_func_002bf9f0,src/engine/leaf_batch32_c.cpp`.
- **Current implementation status:** **Already C++** (not naked asm). Implemented as `extern "C" s32 ui_func_002bf9f0(void* obj_ptr)` in `src/engine/leaf_batch32_c.cpp:1182-1288`.
  - Other source declarations/aliases exist: `u32 ui_func_002bf9f0(void*)` in `src/battle/btl_target_select.cpp` and `src/ui/window.cpp`; `s32` in `src/engine/leaf_batch45_b.cpp` and `leaf_batch44_b.cpp`; `void UiAnimSprite_StepAnimation(UiAnimSprite*)` in `src/ui/status_down.cpp`; `void UiAnimSprite_UpdateCalc(void*)` in `src/ui/status.cpp` (note: distinct from `UiAnimSprite_UpdateCalc` at `0x002B9220`).
  - **Existing verification:** `tools/batch32_c_part14_experiment.py` (`test_ui_func_002bf9f0`) passes 9/9 differential cases against `extracted/exefs/code.bin` (run and observed passing). Also previously analyzed in `docs/agent-work/h1-preview-helper-contract.md` and `docs/function-records/0x002bf9f0.md` / `002bf9f0.md`.

## 2. ABI, Arguments, and Return Value

- **Calling convention:** ARM AAPCS32 (`push {r4, r5, r6, r7, r8, lr}` / `pop {r4, r5, r6, r7, r8, pc}`).
- **Signature:** `s32 ui_func_002bf9f0(void* obj_ptr)`
  - `r0`: pointer to UI animation/sprite object (`obj`), or `nullptr`.
- **Return value (`r0`):**
  - Returns `1` immediately (skipping tail updates) if `obj == nullptr` (`0x002BF9F8`), OR if `*(s32*)(obj + 0x04) < 0 && *(s32*)(obj + 0x08) < 0` (`0x002BF9FC..0x002BFA14`).
  - Otherwise executes the motion/sequence update (if active) and the common tail (`0x002BFC2C..0x002BFC84`), returning `(s32)(s8)obj[0x8A]` (`0` or `1`, where `1` means all four completion bytes `obj[0x86..0x89]` are non-zero).

## 3. Memory / Struct Effects on `obj`

- **Reads:**
  - `+0x04` (`s32`), `+0x08` (`s32`): early-exit gate (both `< 0` returns `1`).
  - `+0x4C` (`u8*`): pointer to 12-byte motion segment table (`row = p4c + (s16)obj[0x50] * 12`).
    - Row layout: `+0x00` (`s16 x0`), `+0x02` (`s16 y0`), `+0x04` (`s16 x1`), `+0x06` (`s16 y1`), `+0x08` (`u16 duration`), `+0x0A` (`u8 loop`).
  - `+0x50` (`s16`): current motion segment index.
  - `+0x52` (`s16`): current frame/step progress within segment.
  - `+0x54` (`u8`): direction flag (`0` = forward `x0->x1`, non-zero = reverse `x1->x0`).
  - `+0x78` (`u8*`): pointer to 28-byte sequence command entries (`entry = p78 + (s16)obj[0x7C] * 28`).
    - Entry layout: `+0x00` (`s32 cmd`), `+0x04` (`s8 arg2`).
  - `+0x7C` (`s16`): current sequence index.
  - `+0x84` (`u8`): sequence enable flag.
  - `+0x86..+0x89` (`u8`): 4 sub-channel completion flags (`+0x86` is motion channel).
- **Writes:**
  - `+0x0C` (`s32`), `+0x10` (`s32`): 20.12 fixed-point X/Y position. During interpolation (`(s32)(u16)row[8] > (s32)(s16)obj[0x52]`), adds `ui_func_002c615c(diff << 12, duration)` to each and increments `+0x52` (`u16`). On segment completion, snaps `+0x0C`/`+0x10` to endpoint `<< 12`.
  - `+0x52` (`u16`): incremented during interpolation, or reset to `0` on row loop (`row[0x0A] != 0`).
  - `+0x7C` (`s16`): incremented when advancing sequence, or reset to `0` on `next_cmd == -2`.
  - `+0x86` (`u8`): set to `1` when sequence is disabled/null, current `cmd == -1`, or `next_cmd == -1` or `-3`.
  - `+0x8A` (`u8`): set to `1` iff `obj[0x86] && obj[0x87] && obj[0x88] && obj[0x89]`, else `0`.
  - `+0x85` (`u8`): unconditionally set to `1` on non-early-exit path.

## 4. Callees (5 direct `BL` targets, 9 call sites)

| Callee | Address | Status (`functions.csv`) | Call sites in `0x002BF9F0` | Role |
|---|---|---|---|---|
| `ui_func_002c615c` | `0x002C615C` | `non_matching` (`leaf_batch32_c.cpp`) | `0x002BFBA4`, `0x002BFBC8`, `0x002BFBEC`, `0x002BFC10` | Fixed-point division `(diff << 12) / duration` |
| `camp_func_002bdac0` | `0x002BDAC0` | `non_matching` (`leaf_batch13_c.cpp`) | `0x002BFB48`, `0x002BFB78` | Start/switch animation `(obj, (s16)cmd, (s8)arg2)` |
| `ui_func_002b1fc0` | `0x002B1FC0` | `matching` (`leaf_batch14_c.cpp`) | `0x002BFC30` | Sub-component update (`obj`) |
| `ui_func_002b1dfc` | `0x002B1DFC` | `matching` (`leaf_batch14_c.cpp`) | `0x002BFC3C` | Sub-component update (`obj`) |
| `ui_func_002b1c8c` | `0x002B1C8C` | `matching` (`leaf_batch16_a.cpp`) | `0x002BFC48` | Sub-component update (`obj`) |

## 5. Callers

Scanning `extracted/exefs/code.bin` finds **304 `BL` call sites across 61 functions**, including:
- `Camp_SubModeProcess` (`0x0032CB08`, `matching`, `src/camp/camp_party.cpp`): **35** calls.
- `Camp_DemonicaArchiveLoad` (`0x00114374`, `matching`): 24 calls.
- `StatusDown_CalcTaskCallback` (`0x001CA648`, `matching`): 23 calls.
- `ui_func_001f52e8` (`0x001F52E8`, `matching`): 21 calls.
- `Camp_DrawStereoViews` (`0x0019A3EC`, `matching`): 18 calls.

## 6. Readiness for C++ Implementation / H18

- **No new C++ reconstruction is needed:** `ui_func_002bf9f0` is already implemented in C++ in `src/engine/leaf_batch32_c.cpp:1182-1288` and passes `tools/batch32_c_part14_experiment.py` (9/9 cases).
- **One minor edge-case note in existing C++:** at `src/engine/leaf_batch32_c.cpp:1204`, `if (duration > static_cast<u16>(r2))` casts `s16 r2` (`+0x52`) to `u16`, whereas the binary (`0x002BFA3C` `ldrsh r2`, `0x002BFA48` `ldrh r1`, `0x002BFA4C` `cmp r1, r2`, `0x002BFA50` `bgt`) compares `duration` against signed `s32(r2)`. For non-negative `r2 >= 0` (normal progress counters), both behave identically.
- **Transitive `non_matching` callees:** `ui_func_002c615c` and `camp_func_002bdac0` are also `non_matching` C++ in `src/engine/`; `ui_func_002b1fc0`, `ui_func_002b1dfc`, `ui_func_002b1c8c` are `matching`.
