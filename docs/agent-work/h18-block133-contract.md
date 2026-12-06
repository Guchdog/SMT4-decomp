# Contract recon: 0x00133568 (`func_00133568`)

## 1. Identity, bounds, and byte verification

- **Ledger row (`config/functions.csv:798`)**: `0x00133568,14908,matching,engine,func_00133568,src/engine/block_133568.cpp`
- **Source location**: `src/engine/block_133568.cpp` lines 803–1738 (`__attribute__((naked)) void func_00133568(GpuContext* gpu, u32 dirty_flags)`), preceded by an inactive `#if 0` C++ reconstruction on lines 131–800.
- **Address span in `extracted/exefs/code.bin`**:
  - Virtual address range: `0x00133568..0x00136fa4` (exclusive; last literal pool word at `0x00136fa0`).
  - File offset range in `code.bin`: `0x00033568..0x00036fa4` (`.text` load base `0x00100000`, file offset `0x00000000`).
  - Size: `14,908` bytes (`0x3A3C` bytes = `3,727` 32-bit ARM/literal words).
  - Adjacent functions in `config/functions.csv`: preceded by `battle_func_0013348c` (`0x0013348c`, 220 B) and followed by `battle_func_00136fa4` (`0x00136fa4`, 40 B).
- **Byte-for-byte parity**: All 3,727 `.word` values in `src/engine/block_133568.cpp` match `extracted/exefs/code.bin` (`sha256: 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`) identically.
- **Internal layout**: Pure ARMv6/VFPv2 code with 77 embedded literal-pool words across 5 pools (`0x001344e4..0x0013453c`, `0x0013534c..0x00135390`, `0x0013593c..0x00135968`, `0x001360d8..0x001360ec`, `0x001365e8..0x001365f4`, `0x00136b74..0x00136b90`, `0x00136f8c..0x00136fa0`). The shared epilogue sits at `0x00136d98..0x00136da8`, with out-of-line Stage 17 sub-blocks placed at `0x00136dac..0x00136f88`.

## 2. ABI, arguments, and return value

- **Signature**: `void func_00133568(GpuContext* gpu, u32 dirty_flags)` (standard AAPCS, `void` return).
- **Prologue (`0x00133568..0x00133574`)**:
  - `push {r0, r1, r4, r5, r6, r7, r8, sb, sl, fp, lr}` (44 B)
  - `vpush {d8, d9, d10, d11}` (32 B)
  - `sub sp, sp, #0x800; sub sp, sp, #0x34` (2,100 B local frame; total frame `0x880` B)
  - Argument spills on stack: `r0` (`gpu`) at `[sp, #0x854]` (14 reads), `r1` (`dirty_flags`) at `[sp, #0x858]` (17 reads).
- **Epilogue (`0x00136d98..0x00136da8`)**:
  - `add sp, sp, #0x800; add sp, sp, #0x34`
  - `vpop {d8, d9, d10, d11}`
  - `add sp, sp, #8` (discards spilled `r0, r1`)
  - `pop {r4, r5, r6, r7, r8, sb, sl, fp, pc}`
  - No branches exit the function; `0x00136da8` is the sole return point, and `r0` is not populated as a return value.

## 3. Memory, struct, and global state contract

A critical structural distinction observed in the disassembly:

- **`gpu` (`r0` / `[sp, #0x854]`) vs. `*g_LcdGpuState` (`r5` = `*(0x004655c0)`)**:
  - `r0` (`gpu`, read from `[sp, #0x854]`) is **only** dereferenced for `gpu->flags` (`+0x000`) and `gpu->flags_04` (`+0x004`).
  - `r5` (loaded at `0x00133588..0x0013358c` from `g_LcdGpuState` at `0x004655c0`) is used for **all** other `GpuContext` reads and writes: scissor/viewport (`+0x5E4..+0x5F0`, `+0x648`, `+0x698`, `+0x69C`), light arrays (`+0x398..`, `+0x468..`, `+0x6A4..`, `+0x81C..+0x864`), shadow register cache (`+0x100C + reg * 4`), texture/sampler/draw fields (`+0x64A..+0x65C`, `+0x688`, `+0x68C`, `+0x76C`, etc.).
  - In normal runtime they likely alias (`gpu == *g_LcdGpuState`), but any C++ implementation or differential harness must preserve this split unless aliasing is proven.
- **Active pass (`g_GpuPipelineState` at `0x004652ac`)**:
  - `0x001336a4..0x001336b4`: loads `pass = *g_GpuPipelineState.active_pass` (`*(*(0x004652ac + 8))`). If `pass == nullptr`, branches directly to the epilogue (`0x00136d98`), skipping Stages 2–17.
  - Stages 2–17 read `GpuPassState` fields (defined in `include/engine/block_133568.h`), update `pass->mask_1b4`, `pass->mask_348`, `pass->dirty_masks`, and `g_GpuPipelineState.prev_flag_424` (`0x004652b8`) / `active_pass[1]`.
- **Command buffer globals**:
  - `g_GpuCommandCursor` (`0x004652a0`) and `g_GpuCommandEnd` (`0x004652a4`): inline `EmitCmd` writes `(param, header)` pairs and advances `*g_GpuCommandCursor` when `cursor < end`.
- **Other global tables / state**:
  - `.data` register index tables: `0x004652bc`, `0x0046531c`, `0x00465334`, `0x0046534c`.
  - `.rodata` constant tables: `0x00409bf0`, `0x0040b4e0`, `0x0040b4f8`.
  - `.data` function pointer: `g_TextureAllocCallback` (`0x0044e330`).
  - `.bss` register map: `g_GpuPicaRegisterMap` (`0x004e4f54`, `u32[256]`).

## 4. Callers and callees

- **Callers (`.text` scan + aligned pointer scan of `code.bin`)**:
  - **1 direct ARM `BL` caller**: `0x0012372c` inside `battle_func_00123674` (`0x00123674`, 484 B, `src/engine/leaf_batch28_a.cpp:8795`). Prepares `r0 = r4` (`gpu`), `r1 = r5` (`dirty_flags`), sets `gpu->byte_18 = 1` (and `gpu->byte_19 = 1` if `sb == 0`), calls `0x00133568`, then restores `gpu->byte_18`/`byte_19` from `r8` and clears handled dirty bits in `gpu->flags`.
  - **0 aligned literal pointers** to `0x00133568` or `0x00133569` found in `code.bin`.
- **Callees**:
  - `func_002aa908` (`0x002aa908`, 48 B, `src/engine/leaf_batch26_b.cpp`, **9 calls**): `u32 func_002aa908(u32 index)` — looks up texture/sampler object from global table at `0x004655e8` (`index < 0x20`). Still `__attribute__((naked))`.
  - `func_002aa938` (`0x002aa938`, 228 B, `src/engine/leaf_batch35_b.cpp`, **5 calls**): `void func_002aa938(u32 reg, u32 count, const void* data)` — emits chunked PICA register burst (max 0x80 words/packet) to command buffer. Still `__attribute__((naked))`.
  - `func_002aaa1c` (`0x002aaa1c`, 404 B, `src/engine/leaf_batch44_b.cpp`, **27 calls**): `void func_002aaa1c(u32 reg, u32 count, const void* data)` — emits chunked uniform/register array to command buffer. Still `__attribute__((naked))`.
  - `func_002aabb0` (`0x002aabb0`, 96 B, `src/engine/leaf_batch28_b.cpp`, **4 calls**): `void func_002aabb0(u32 reg, u32 count)` — emits zero-padded / header-only register packet (`count` words) to command buffer. Still `__attribute__((naked))`.
  - Indirect `blx ip` (**8 calls** at `0x1357e8`, `0x135a68`, `0x135c8c`, `0x135f04`, `0x136144`, `0x136520`, `0x13680c`, `0x136a6c`): invokes `g_TextureAllocCallback` (`*(0x0044e330)`), e.g., `(0x10000, 0x100, 0, 0x400)`.

## 5. Readiness for C++ implementation

- **Existing draft**: `src/engine/block_133568.cpp` lines 131–800 already contains a `#if 0` C++ reconstruction covering all 17 stages (`Stage 1`–`Stage 17`), paired with struct definitions in `include/engine/block_133568.h`.
- **Key blockers / gaps before enabling or promoting C++**:
  1. **Global state binding**: The `#if 0` implementation and anonymous-namespace helpers in `block_133568.cpp` define local copies of `g_GpuPipelineState`, `g_TextureAllocCallback`, and `g_GpuPicaRegisterMap` instead of referencing the real `.data`/`.bss` addresses (`0x004652ac`, `0x0044e330`, `0x004e4f54`), and `g_LcdGpuState` (`0x004655c0`) is conflated with `arg0` (`gpu`).
  2. **Naked callees**: All 4 direct callees (`0x002aa908`, `0x002aa938`, `0x002aaa1c`, `0x002aabb0`) and the sole caller (`0x00123674`) are still `__attribute__((naked))`; differential validation requires either stubbing/linking those 4 callees or reconstructing them first.
  3. **Stage-by-stage verification**: The `#if 0` C++ body (670 lines) has not been compiled or differentially tested against the 14,908-byte ARM binary; every stage (especially VFP float/depth math in Stages 11/16 and bit-span scanning in Stage 10) needs seeded differential validation against the pinned `code.bin` implementation before replacing the naked wrapper.
