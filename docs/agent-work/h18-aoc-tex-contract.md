# H18 Contract: `src/engine/aoc.cpp` & `src/engine/tex_convert.cpp`

**Status:** Recon complete (verified against `extracted/exefs/code.bin` at image base `0x00100000` and `config/functions.csv`).

---

## 1. `src/engine/aoc.cpp` — All Naked Functions Skipped

Both `__attribute__((naked))` functions in `src/engine/aoc.cpp` already have `experiments/semantic_equivalence/h18_<addr>_candidate.cpp` and are skipped per assignment:
- `aocFileLoad_func_0015c728` (`0x0015c728`, `2220` bytes) — `h18_0015c728_candidate.cpp` exists.
- `aocTexCtrl_func_002a465c` (`0x002a465c`, `460` bytes) — `h18_002a465c_candidate.cpp` exists.

---

## 2. `src/engine/tex_convert.cpp` — Remaining Naked Functions

Three `__attribute__((naked, used))` descriptor initializer functions remain (all three already have `#if 0` C++ drafts in `src/engine/tex_convert.cpp:3065-3221`):

| Symbol | Address Range | Size (B) | `code.bin` Offset | `tex_convert.cpp` Lines | Callers (`code.bin`) | ABI | Readiness |
|---|---|---|---|---|---|---|---|
| `func_00170d70` | `0x00170d70`–`0x00170e20` | `176` (`0xb0`) | `0x00070d70`–`0x00070e20` | `3062–3064` | `func_0016dab0` (`+0x68` `beq`, `+0x74` `blne`, `+0x1ac` `blne`) | **Custom non-AAPCS** | **Blocked on callers / trampoline** |
| `func_00177370` | `0x00177370`–`0x00177420` | `176` (`0xb0`) | `0x00077370`–`0x00077420` | `3129–3131` | `func_001740b0` (`+0x68` `beq`, `+0x74` `blne`, `+0x1ac` `blne`) | **Custom non-AAPCS** | **Blocked on callers / trampoline** |
| `func_0017d970` | `0x0017d970`–`0x0017da20` | `176` (`0xb0`) | `0x0007d970`–`0x0007da20` | `3181–3183` | `func_0017a6b0` (`+0x68` `beq`, `+0x74` `blne`, `+0x1ac` `blne`) | **Custom non-AAPCS** | **Blocked on callers / trampoline** |

*(All three are 100% byte-identical in `code.bin`: 0 differing 32-bit words across all 44 instructions.)*

### Contract Details (shared across all 3 copies)
- **Callees:** None (pure leaf, 0 `bl`/`blx`, 0 VFP instructions).
- **Custom Register ABI (NOT standard `aapcs`):**
  - **Arguments:**
    - `r0`: `TexConvertDesc* desc` (preserved on return).
    - `r4`: `s32 format` (clamped to `[0x0C, 0x34]`). **Warning:** `format` is passed in `r4`, **not** `r1`!
  - **Return:** `void` (`mov pc, lr` at `+0xAC`).
  - **Clobbers:** `r4`, `r5`, `r6`, `r7`, `r8`, `sb (r9)`, `sl (r10)`, `fp (r11)` are all overwritten **without** being pushed/popped on the stack.
- **Memory Effects & Tables:**
  - Writes `desc->format` (`*(u32*)(r0 + 0x48)`).
  - Reads PC-relative lookup tables located immediately before each function (`-0x2FC .. -0x5E` relative to `pc`), computing:
    - `desc->words_178[0..15]` (`r0 + 0x178`, 16 words): `kTexTranspose16[i] | (kTexPack16[group][i] << (8 + kTexGroupShift[format]))`.
    - `desc->words_78[0..63]` (`r0 + 0x78`, 64 words): `kTexTranspose64[i] | (kTexPack64[group][i] << (6 + kTexGroupShift[format]))`.
  - Sets 8 byte fields to `9`: `desc + 0x51, 0x52, 0x53, 0x54, 0x58, 0x60, 0x68, 0x70`.
- **Readiness Assessment:**
  - The `#if 0` C++ implementations (`void func_0017xxxx(TexConvertDesc* desc, s32 format)`) use standard AAPCS (`r0, r1`) and preserve `r4..r11`.
  - **Cannot** be promoted as standalone `aapcs` C++ while `func_0016dab0`, `func_001740b0`, and `func_0017a6b0` (in `src/engine/leaf_batch46_a.cpp`) remain assembly callers passing `format` in `r4`.
  - **Ready** only if paired with either (a) a small `naked` `(r0, r4) -> (r0, r1)` adapter, or (b) reconstructing `func_0016dab0` / `func_001740b0` / `func_0017a6b0` in C++ simultaneously.
