# `0x00349C64` / `0x00349C70` (`engine_func_00349c64` + `func_00349c70`) Contract

## Recommendation

`0x00349C64` (`720` B in `config/functions.csv`) is a **compound span** containing two separate ARM functions in `src/engine/leaf_batch45_a.cpp`:

1. `engine_func_00349c64` (`0x00349C64..0x00349C6F`, `12` B): already reconstructed as C++ (`return 1u;`). Keep as-is.
2. `func_00349c70` (`0x00349C70..0x00349F33`, `708` B): currently an `__attribute__((naked))` raw `.hword` block (`src/engine/leaf_batch45_a.cpp:10071-10164`). Ready for C++ reconstruction as `extern "C" void func_00349c70(void* out, void* ctx)` (preserving `engine_func_00349c64` and `config/functions.csv` unless split during integration).

All 7 callees are already present in `src/` (4 in C++: `0x002C15D8`, `0x003DECD0`, `0x00262AC0`, `0x002C23F8`; 3 in naked ARM asm: `0x0023B17C`, `0x0023B03C`, `0x0035729C`). Offline differential testing against `extracted/exefs/code.bin` (`0x00349C70..0x00349F33`) with stubbed/harnessed callees and `0x0047E54C` shader-lookup context is straightforward.

No compiler, build, or emulator run was performed in this recon pass.

## Entry, Bounds, and Neighbors

- **Compound span (`config/functions.csv:7879`):** `0x00349C64..0x00349F33` (`720` B, `non_matching`, `engine`, `engine_func_00349c64`, `src/engine/leaf_batch45_a.cpp`).
- **Sub-function 1 — `engine_func_00349c64` (`0x00349C64..0x00349C6F`, `12` B, ARM):**
  - `0x00349C64`: `mov r0, #1`
  - `0x00349C68`: `bx lr`
  - `0x00349C6C`: `mov r0, r0` (alignment/NOP padding)
  - Source state: `src/engine/leaf_batch45_a.cpp:10067-10069` (`extern "C" u32 engine_func_00349c64() { return 1u; }`).
- **Sub-function 2 — `func_00349c70` (`0x00349C70..0x00349F33`, `708` B, ARM):**
  - Code: `0x00349C70..0x00349F08` (`167` ARM instructions = `668` B; ends with `add sp, sp, #0x74; pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}`).
  - Literal pool / embedded strings: `0x00349F0C..0x00349F33` (`40` B):
    - `0x00349F0C`: `"Position\0\0\0\0"` (`12` B, referenced at `0x00349CC8`)
    - `0x00349F18`: `.word 0x0047E54C` (`4` B, `.bss` address loaded into `r7` at `0x00349CA4`)
    - `0x00349F1C`: `"Color\0\0\0"` (`8` B, referenced at `0x00349CE0`)
    - `0x00349F24`: `"aTexCoord\0\0\0"` (`12` B, referenced at `0x00349CF0`)
    - `0x00349F30`: `.word 0x000007AC` (`4` B, allocation size `0x7AC` loaded into `r10` at `0x00349E00`)
  - Source state: `src/engine/leaf_batch45_a.cpp:10071-10164` (`func_00349c70`), byte-for-byte identical to `extracted/exefs/code.bin` (`0x00349C70..0x00349F33`).
- **Neighbors:**
  - Preceding: `func_00349bb8` (`0x00349BB8..0x00349C63`, `172` B, `matching`, `src/engine/leaf_batch16_c.cpp`).
  - Following: `ui_func_00349f34` (`0x00349F34..0x00349FDF`, `172` B, `matching`, `src/engine/leaf_batch33_b.cpp`).

## ABI and Register / Side-Effect Contract (`func_00349c70`)

- **Signature:** `extern "C" void func_00349c70(void* out, void* ctx);`
  - `r0` (`out`): output descriptor/container struct pointer (at least `0x14` bytes; writes `+0x04`, `+0x08`, `+0x0C`, `+0x10`).
  - `r1` (`ctx`): input model/mesh context pointer passed to `engine_func_003decd0`, `engine_func_0023b17c`, and `engine_func_0035729c`.
  - Return: `void` (no return value constructed; `r0` holds `out->count` at exit as a loop-condition artifact).
- **Preserved state:** Saves and restores `{r4, r5, r6, r7, r8, r9 (sb), r10 (sl), r11 (fp), lr}` and allocates/frees `0x74` bytes of stack (`sp` preserved). No VFP instructions.
- **Dead-argument quirk:** At `0x00349D84`, `0x00349D94`, and `0x00349DA8`, `mov r1, r5` passes an uninitialized `r5` before calling `AsdMemory_func_00262ac0(size)`. `AsdMemory_func_00262ac0(u32 size)` takes only `r0` (`AsdMem_AllocAlign(0x100, 0x100, 0, size, 1)`), so `r1` is ignored.

## Exact Control Flow and Struct / Memory Effects

1. **Attribute query setup (`0x00349C78..0x00349CFC`):**
   - Initializes three `8`-byte query/output descriptors on the stack:
     - `pos_attr` at `sp + 0x68` (`u8[4] = {0, 1, 0xFF, 0xFF}`, `u32 = 0`)
     - `col_attr` at `sp + 0x60` (`u8[4] = {0, 1, 0xFF, 0xFF}`, `u32 = 0`)
     - `tex_attr` at `sp + 0x08` (`u8[4] = {0, 1, 0xFF, 0xFF}`, `u32 = 0`)
   - Calls `engine_func_002c15d8(reinterpret_cast<void*>(0x0047E54Cu + 8u), ...)` three times for `"Position"`, `"Color"`, and `"aTexCoord"` to populate `pos_attr`, `col_attr`, and `tex_attr`.
2. **Attribute descriptor table (`sp + 0x20..sp + 0x5F`, `0x40` bytes):**
   - Zeroes `sp + 0x20..0x5F`, then sets:
     - `*(u8*)(sp + 0x20) = 3` (attribute count)
     - `*(u8*)(sp + 0x24) = 7` (type/usage for slot 0)
     - `*(u8*)(sp + 0x25) = 0x0F` (type/usage for slot 1)
     - `*(u8*)(sp + 0x26) = 0x0B` (type/usage for slot 2)
     - `*(void**)(sp + 0x30) = &tex_attr` (`sp + 0x08`)
     - `*(void**)(sp + 0x34) = &col_attr` (`sp + 0x60`)
     - `*(void**)(sp + 0x38) = &pos_attr` (`sp + 0x68`)
3. **Output array allocation and zeroing (`0x00349D78..0x00349DF0`):**
   - `count = engine_func_003decd0(ctx)` (reads `*(u16*)(*(u8**)(ctx + 0x10) + 0x0C)`).
   - Stores `*(s32*)(out + 0x10) = count`.
   - Allocates three `count * 4`-byte pointer arrays via `AsdMemory_func_00262ac0(count << 2)`:
     - `*(void***)(out + 0x08)` (`pos_arr`)
     - `*(void***)(out + 0x04)` (`col_arr`)
     - `*(void***)(out + 0x0C)` (`tex_arr`)
   - If `(s32)count > 0`, zeroes all `count` entries in `pos_arr`, `col_arr`, and `tex_arr`.
4. **Per-entry renderer construction (`0x00349DF0..0x00349F04`):**
   - For `i = 0` while `i < (s32)count`:
     - **Channel `5` (Position -> `out + 0x08`):**
       `n = engine_func_0023b17c(ctx, i, 5)`. If `n != 0`:
       `obj = AsdMemory_func_002c23f8(0x7AC)`; if `obj != nullptr`, `obj = EnemyGrRenderer_func_0023b03c(obj, n)`;
       `pos_arr[i] = obj`; `engine_func_0035729c(obj, &attr_desc, ctx, i, 5)`.
     - **Channel `4` (Color -> `out + 0x04`):**
       `n = engine_func_0023b17c(ctx, i, 4)`. If `n != 0`:
       `obj = AsdMemory_func_002c23f8(0x7AC)`; if `obj != nullptr`, `obj = EnemyGrRenderer_func_0023b03c(obj, n)`;
       `col_arr[i] = obj`; `engine_func_0035729c(obj, &attr_desc, ctx, i, 4)`.
     - **Channel `6` (TexCoord -> `out + 0x0C`):**
       `n = engine_func_0023b17c(ctx, i, 6)`. If `n != 0`:
       `obj = AsdMemory_func_002c23f8(0x7AC)`; if `obj != nullptr`, `obj = EnemyGrRenderer_func_0023b03c(obj, n)`;
       `tex_arr[i] = obj`; `engine_func_0035729c(obj, &attr_desc, ctx, i, 6)`.

## Callers and Dependencies

- **Callers of `0x00349C64` (`engine_func_00349c64`):**
  - 6 aligned 32-bit vtable entries at `0x0047299C..0x004729B0` (part of vtable `0x00472990`, referenced by `engine_func_00349778` at `0x00349A58`).
  - Zero direct `BL` or `B` callers in `code.bin`.
- **Callers of `0x00349C70` (`func_00349c70`):**
  - Zero direct `BL`, `B`, or aligned 32-bit pointer references in `code.bin` (note: aligned scans do not detect Thumb or dynamically computed/indirect calls).
- **Callees of `0x00349C70`:**
  - `0x002C15D8`: `engine_func_002c15d8(void* ctx_ptr, u8* out_param, const void* query)` (`src/engine/leaf_batch32_c.cpp`, `non_matching`, C++)
  - `0x003DECD0`: `engine_func_003decd0(u8* p)` (`src/engine/leaf_matching.cpp`, `matching`, C++)
  - `0x00262AC0`: `AsdMemory_func_00262ac0(u32 size)` (`src/engine/asd_file.cpp`, `non_matching`, C++)
  - `0x0023B17C`: `engine_func_0023b17c` (`src/engine/leaf_batch16_a.cpp`, `matching`, naked asm)
  - `0x002C23F8`: `AsdMemory_func_002c23f8(u32 size)` (`src/engine/asd_texture.cpp`, `non_matching`, C++)
  - `0x0023B03C`: `EnemyGrRenderer_func_0023b03c` (`src/engine/leaf_batch41_a.cpp`, `matching`, naked asm)
  - `0x0035729C`: `engine_func_0035729c` (`src/engine/leaf_batch34_a.cpp`, `matching`, naked asm)
- **External `.bss` dependency:** `0x0047E54C` (`+8` = `0x0047E554`, passed as `ctx_ptr` to `engine_func_002c15d8`).

## Offline Validation Plan

1. **Differential harness (`func_00349c70` vs `0x00349C70..0x00349F33`):**
   - Stub/intercept all 7 callees in an offline ARM runner and record call sequence, arguments (including `attr_desc` contents at `sp + 0x20..0x5F` and `pos_attr`/`col_attr`/`tex_attr` values), and `out` struct fields (`+0x04`, `+0x08`, `+0x0C`, `+0x10`).
   - Test `count == 0` (allocates 0-byte arrays, skips both zero-init and per-entry loops), `count == 1`, and `count == 3` with mixed zero/non-zero `engine_func_0023b17c` returns across channels `5`, `4`, `6`, plus null-allocation (`AsdMemory_func_002c23f8` returning `nullptr`) negative control.
   - Verify callee-saved registers (`r4..r11`, `sp`) preservation.

## Provenance

- Pinned `extracted/exefs/code.bin` SHA-256 verified: `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` (`3,633,152` bytes).
- Capstone ARM disassembly of `0x00349C64..0x00349F34` (`720` B) and callees `0x0023B17C`, `0x0023B03C`, `0x0035729C`.
- Byte-for-byte comparison of `src/engine/leaf_batch45_a.cpp:10071-10164` (`708` B) against `code.bin[0x00349C70:0x00349F34]` (`True`), and aligned caller/pointer scan of `code.bin`.
