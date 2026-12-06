# `0x0032B0B4` (`ui_func_0032b0b4`) Contract

## Recommendation

`ui_func_0032b0b4` (`0x0032B0B4`, `820` B) is **already implemented in C++** in `src/engine/leaf_batch45_a.cpp` (lines 12971–13090, `non_matching`, `772` B compiled), recorded in `config/functions.csv` (line 7537), documented in `docs/function-records/0032b0b4.md`, and covered by `tools/test_leaf_0032b0b4.py` (`ALL PASS: 7 cases + 5 negative controls`). It appears in `tools/find_candidates.py` (`#7` in `--include-existing-candidates`, `#4` in raw discovery) because it is `non_matching` in `config/functions.csv` and participates in the active H18 milestone.

No new C++ reconstruction is needed unless H18 wants to:
1. Strengthen `tools/test_leaf_0032b0b4.py` (currently 7 cases, `round(..., 4)` on floats, constant `mode_ret=2`, missing `flag20=1/kind=2` and `flag20=0/kind=3,4` and `state not in {3..6}` coverage, and no callee-saved register / ULP check), or
2. Replace the inline `__asm__("vsqrt.f32 ...")` at `src/engine/leaf_batch45_a.cpp:13030` with a pure C++/builtin square root if desired, or integrate `UniteEffect_Init` (`0x002E315C`) -> `ui_func_0032b0b4` (`0x0032B0B4`) testing.

## Entry, Bounds, and Neighbors

- **Callable entry:** `0x0032B0B4` (ARM state).
- **Exact bounds:** `0x0032B0B4..0x0032B3E7` (`820` bytes total):
  - `186` ARM instructions at `0x0032B0B4..0x0032B398` (`744` bytes).
  - `19` literal-pool 32-bit words at `0x0032B39C..0x0032B3E4` (`76` bytes).
- **Source state:** `src/engine/leaf_batch45_a.cpp` lines 12971–13090 (`extern "C" u32 ui_func_0032b0b4()`, `772` B compiled ARMv6K Clang).
- **Neighbors:**
  - Preceding: `ui_func_0032b070` (`0x0032B070..0x0032B0B3`, `68` B, `matching`, `src/engine/leaf_batch25_c.cpp`). Ends with `pop {r4, r5, r6, pc}` at `0x0032B0A8` + 2 literal-pool words (`0x0043DC88`, `0x0044EA00`); no fallthrough.
  - Following: `func_0032b3e8` (`0x0032B3E8..0x0032B4AB`, `196` B, `matching`, `src/engine/leaf_batch14_b.cpp`). Starts with `ldrb r2, [r0, #0x6a]`.

## ABI and Register / Side-Effect Contract

- **Signature:** `extern "C" u32 ui_func_0032b0b4();` (0 arguments; task/draw callback).
- **Return (`r0`):** Always `0u` via `pop {r4, r5, r6, r7, pc}` (`0x0032B398`).
- **Prologue / Epilogue:** Saves `{r4, r5, r6, r7, lr}`, `vpush {d8, d9, d10, d11}`, allocates `0x14` bytes on stack (`[sp, #0x00]`..`[sp, #0x13]`), restores all on exit.
- **Stack frame layout (`sp + 0x00 .. 0x13`):**
  - `[sp, #0x00]`: `u32 color` (5th arg to `ui_func_0033e394`).
  - `[sp, #0x04]`: `u32 zero` (`0u`, 6th arg to `ui_func_0033e394`).
  - `[sp, #0x08..0x10]`: `float pos[3]` (passed via `r3 = sp + 8` to `ui_func_0033e394`).
- **Memory / Struct Effects:**
  - Reads `r4 = *(u8**)(0x0043DD90)` (`UniteEffect` state struct):
    - `[r4 + 0x04]` (`u32 state`), `[r4 + 0x08]` (`s32 timer/counter`)
    - `[r4 + 0x1E]` (`u16 kind`), `[r4 + 0x20]` (`u8 flag20`)
    - `[r4 + 0x7C]` (`u32`), `[r4 + 0x80]` (`u32`)
  - Reads `gpu = *(u8**)(0x0044EA00)` and mutates render-mode stack `stk = gpu + 0x124C`:
    - `[stk + 0x00]` (`u32 idx`, incremented on push, decremented on pop)
    - `[stk + 0x08 + idx * 4]` (`u32[]` mode stack)
    - `[stk + 0x18]` (`u8 dirty`, cleared to `0` after invoking `[stk + 0x1C]`)
    - `[stk + 0x1C]` (`void (*set_mode)(u32)`)

## Literal Pool (`0x0032B39C..0x0032B3E4`)

| Address | Raw Word | Decoded Value / Meaning |
|---|---|---|
| `0x0032B39C` | `0x0043DD90` | Global pointer to `UniteEffect` state (`r4`) |
| `0x0032B3A0` | `0x0044EA00` | Global pointer to GPU state (`gpu`) |
| `0x0032B3A4` | `0x00000375` | `885` (`thresh` for `flag20 != 0`, `kind in {3, 4}`) |
| `0x0032B3A8` | `0x0000028E` | `654` (`thresh` for `flag20 == 0`, `kind == 2`) |
| `0x0032B3AC` | `0x00000311` | `785` (`thresh` for `flag20 == 0`, `kind in {3, 4}`) |
| `0x0032B3B0` | `0x00000000` | `0.0f` |
| `0x0032B3B4` | `0x3F800000` | `1.0f` |
| `0x0032B3B8` | `0xBF800000` | `-1.0f` |
| `0x0032B3BC` | `0x43000000` | `128.0f` (half-turn angle unit) |
| `0x0032B3C0` | `0x4222F983` | `40.743664f` (`128.0f / pi`) |
| `0x0032B3C4` | `0xC0F00000` | `-7.5f` (`pos[1]` base Y) |
| `0x0032B3C8` | `0x41A00000` | `20.0f` (billboard offset along `(nx, ny, nz)`) |
| `0x0032B3CC` | `0xC1A00000` | `-20.0f` (`dist - (-20.0f)` = `dist + 20.0f`) |
| `0x0032B3D0` | `0x3F000000` | `0.5f` (half FOV) |
| `0x0032B3D4` | `0x3BB60B61` | `0.0055555557f` (`1.0f / 180.0f`) |
| `0x0032B3D8` | `0x40490FDB` | `3.1415927f` (`pi`) |
| `0x0032B3DC` | `0x42F00000` | `120.0f` (FOV scale numerator) |
| `0x0032B3E0` | `0x3D4CCCCD` | `0.05f` (fade step in `state == 6`) |
| `0x0032B3E4` | `0x437F0000` | `255.0f` (alpha byte scale) |

## Exact Control Flow

1. Pushes `mode = ui_func_002c5f7c(1, 0)` onto `gpu + 0x124C` stack; if `stk[0x18] != 0 || prev != mode`, calls `(*(void(*)(u32))(stk + 0x1C))(mode)` and clears `stk[0x18] = 0`.
2. Computes `thresh` from `r4[0x20]` (`flag20`) and `*(u16*)(r4 + 0x1E)` (`kind`):
   - `flag20 != 0`: `kind == 2 -> 0x320`, `kind in {3, 4} -> 0x375`, else `0`.
   - `flag20 == 0`: `kind == 2 -> 0x28E`, `kind in {3, 4} -> 0x311`, else `0`.
3. Draws when `(state == 3 && *(s32*)(r4 + 8) > thresh) || state in {4, 5} || (state == 6 && *(s32*)(r4 + 8) < 0x14)`:
   - Calls `camp_func_002a0de8()`, then `cam = ui_func_002c5218()`.
   - Computes XZ delta `(dx, 0, dz) = (cam[0x10] - cam[0x04], 0, cam[0x18] - cam[0x0C])`, `dist = vsqrt.f32(dx^2 + dz^2)`, normalized `(nx, 0, nz) = (dx, 0, dz) * (1.0f / dist)`.
   - Computes `dot = -nz`. If `dot_bits == 0x3F800000` -> `angle = 0.0f`; else if `dot_bits == 0xBF800000` -> `angle = 128.0f`; else `angle = ui_func_002885d4(dot) * 40.743664f`, negated if `-nx < 0.0f`.
   - Computes `pos = { cam[0x10] + nx * 20.0f, -7.5f, cam[0x18] + nz * 20.0f }`.
   - Computes `scale = (dist + 20.0f) / (120.0f / engine_func_00288424(cam[0x28] * 0.5f * (1/180) * pi))`.
   - Computes `alpha = (state == 6) ? (1.0f - *(s32*)(r4 + 8) * 0.05f) : 1.0f`, `color = static_cast<u32>(alpha * 255.0f) - 0x100u` (`0xFFFFFF00 | alpha_byte`).
   - Calls `ui_func_0033e394(*(u32*)(r4 + 0x80), 0, *(u32*)(r4 + 0x7C), pos, scale, angle, color, 0)`.
4. Pops `gpu + 0x124C` render-mode stack (restoring `restored` via `[stk + 0x1C]` if `stk[0x18] != 0 || prev != restored`, clearing `stk[0x18] = 0`).
5. Calls `ui_func_002c1b64(gpu)` and `ui_func_002c1abc(gpu)`, and returns `0`.

## Callers and Callees

- **Direct Branch Callers (pinned image scan):** None (`0` `B`/`BL` targeting `0x0032B0B4..0x0032B3E7`).
- **Registered Callback Pointer (pinned image aligned pointer scan):**
  - `0x002E32B0`: `.word 0x0032B0B4` in the literal pool of `UniteEffect_Init` (`0x002E315C`, `344` B, `non_matching`, `src/camp/unite.cpp`). Loaded at `0x002E31FC` (`ldr r1, [pc, #0xac]`) and registered via `0x002C4C00` as the `"TMD DDRAW"` draw task at priority `0x6F`.
- **Direct Callees (all 8 already exist in `config/functions.csv`):**
  - `0x002C5F7C` (`ui_func_002c5f7c`, `40` B, `matching`, `src/engine/leaf_batch10_c.cpp`)
  - `0x002A0DE8` (`camp_func_002a0de8`, `192` B, `non_matching`, `src/engine/leaf_batch31_c.cpp`)
  - `0x002C5218` (`ui_func_002c5218`, `20` B, `matching`, `src/engine/leaf_batch21_b.cpp`)
  - `0x002885D4` (`ui_func_002885d4`, `300` B, `matching`, `src/engine/leaf_batch41_a.cpp`, `acosf`-like)
  - `0x00288424` (`engine_func_00288424`, `432` B, `non_matching`, `src/engine/leaf_batch45_b.cpp`, `tanf`-like)
  - `0x0033E394` (`ui_func_0033e394`, `1636` B, `matching`, `src/engine/leaf_batch40_a.cpp`)
  - `0x002C1B64` (`ui_func_002c1b64`, `316` B, `non_matching`, `src/engine/leaf_batch38_b.cpp`)
  - `0x002C1ABC` (`ui_func_002c1abc`, `168` B, `non_matching`, `src/engine/leaf_batch31_c.cpp`)
- **Indirect Callee:** `*(void (**)(u32))(gpu + 0x124C + 0x1C)` via `blx r1` on render-mode push/pop.

## Provenance

- Disassembled `0x0032B0B4..0x0032B3E7` (`820` B), neighbors `0x0032B070..0x0032B0B3` and `0x0032B3E8..0x0032B407`, and caller literal pool `0x002E31D0..0x002E32B3` from `extracted/exefs/code.bin`.
- Inspected `src/engine/leaf_batch45_a.cpp` (lines 12965–13090), `src/camp/unite.cpp` (lines 40–65), `docs/function-records/0032b0b4.md`, `config/functions.csv`, and `tools/test_leaf_0032b0b4.py`.
- Ran `python tools/test_leaf_0032b0b4.py` -> exited `0` (`ALL PASS: 7 cases + 5 negative controls (cand_size=772B)`).
