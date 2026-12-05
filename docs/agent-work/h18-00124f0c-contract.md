# `0x00124F0C` (`func_00124f0c`) Contract

## Recommendation

Implement `func_00124f0c` (`0x00124F0C`) as a bounded leaf C++ function in `src/engine/leaf_batch45_a.cpp`, keeping its exact `extern "C" u32 func_00124f0c(u32 code)` ABI and preserving the already-reconstructed `ui_func_00124c48` (`0x00124C48..0x00124F0B`) neighbor. Because `0x002C1830` (`camp_func_002c1830`, mode 2 fallback) is its sole static direct caller, validate `func_00124f0c` offline against the pinned `0x00124F0C..0x00124FA7` ARM bytes across all `code` classes (`0`, `1`, `2`, `3`, `4`, `5`, `6`, `8`, `9`, `0xFF`, `0x100`, `0xFFFFFFFF`), null/non-null `*(0x0043DA2C)` states, and all 6 slot positions, plus caller composition from `camp_func_002c1830` (`0x002C1830`, mode `2`).

No compiler, build, or emulator run was performed in this recon pass.

## Entry, Bounds, and Neighbors

- **Callable entry:** `0x00124F0C` (ARM state).
- **Exact bounds:** `0x00124F0C..0x00124FA7` (`156` bytes total: `38` ARM instructions at `0x00124F0C..0x00124FA0` + `1` literal-pool word `.word 0x0043DA28` at `0x00124FA4`).
- **Source state:** In `src/engine/leaf_batch45_a.cpp` (lines 13493-13517), `func_00124f0c()` is currently an `__attribute__((naked))` raw `.hword` block whose 156 bytes match `extracted/exefs/code.bin` at `0x00124F0C..0x00124FA7` byte-for-byte.
- **Neighbors:**
  - Preceding: `ui_func_00124c48` (`0x00124C48..0x00124F0B`, `708` bytes; returns via `pop {r4, r5, r6, r7, r8, sb, sl, pc}` at `0x00124EF0` followed by `20` bytes of literal pool `0x00124EF4..0x00124F08`, no fallthrough). Already reconstructed as C++ in `src/engine/leaf_batch45_a.cpp` (`non_matching`, `668` B compiled; `config/functions.csv` still records the `864`-byte compound span `0x00124C48`).
  - Following: `engine_func_00124fa8` (`0x00124FA8`, `460` bytes; starts with `push {r4, r5, r6, r7, r8, lr}`). Recorded `matching` in `config/functions.csv` (`src/engine/leaf_batch44_c.cpp`, currently naked asm).

## ABI and Register / Side-Effect Contract

- **Signature:** `extern "C" u32 func_00124f0c(u32 code);`
  - `r0` (`code`): 32-bit unsigned word; compared as a full 32-bit value against zero-extended `u8` slot codes and constants `4` and `3`. Values `>= 256` never match any `u8` slot code (`0..255`).
  - Return (`r0`): `1u` or `0u` via `bx lr` (`0x00124F88` / `0x00124FA0`).
- **Preserved state:** Pure leaf function. No stack allocation (`sp` untouched), no callee-saved register writes (`r4..r11`, `sp` preserved), no VFP instructions, and no memory writes.
- **Clobbered volatile state:** `r0`, `r1`, `r2`, `r3`, `r12` (`ip`), `CPSR`.

## Exact ARM Control Flow and State / Lookup Behavior

1. Loads global base address `0x0043DA28` from literal pool `0x00124FA4`, then reads `ptr = *(const u8* const*)(0x0043DA28 + 4)` (i.e. `*(const u8* const*)0x0043DA2C`).
   - In the pinned static `code.bin` `.data` image, `0x0043DA28..0x0043DA37` are all zero; runtime initialization and object lifetime are outside this leaf.
2. If `ptr == nullptr`, immediately returns `0`.
3. Otherwise loops `i = 0..5` (`i < 6`):
   - Reads `slot_code = *(const u8*)(ptr + i * 4 + 0x494)` (6-entry array with 4-byte stride at `ptr + 0x494..0x4AA`).
   - Evaluates match condition:
     - `slot_code == code`, OR
     - `slot_code == 8 && code == 4`, OR
     - `slot_code == 9 && code == 3`.
   - Short-circuit read: **only when** the match condition holds does it read `slot_active = *(const u8*)(ptr + i + 0x4B8)` (6-entry byte array at `ptr + 0x4B8..0x4BD`).
   - If `slot_active != 0`, immediately returns `1`.
   - If `slot_active == 0` (even when `slot_code == code`), continues checking subsequent slots `i + 1..5`.
4. If no slot `0..5` matches with `slot_active != 0`, returns `0`.

Equivalent bounded C++ form:

```cpp
extern "C" u32 func_00124f0c(u32 code) {
    const u8* const ptr = *reinterpret_cast<const u8* const*>(0x0043DA2Cu);
    if (ptr == nullptr) {
        return 0u;
    }
    for (u32 i = 0u; i < 6u; ++i) {
        const u32 slot_code = ptr[i * 4u + 0x494u];
        const bool match = (slot_code == code) ||
                           (slot_code == 8u && code == 4u) ||
                           (slot_code == 9u && code == 3u);
        if (match && ptr[i + 0x4B8u] != 0u) {
            return 1u;
        }
    }
    return 0u;
}
```

## Callers and Dependencies

- **Callees / Dependencies:** None (leaf function; only depends on `*(const u8* const*)0x0043DA2C` and pointee offsets `+0x494..+0x4A8` stride 4 and `+0x4B8..+0x4BD` stride 1).
- **Direct Callers (pinned image aligned scan):**
  - `0x002C19E4` inside `camp_func_002c1830` (`0x002C1830`, `504` B, `non_matching` in `src/engine/leaf_batch40_a.cpp`): `b #0x124f0c` (unconditional tail branch after `pop {r4, r5, r6, lr}` with `r0 = fallback_code` in `{1, 2, 3, 4, 5, 6}` when `mode == 2`).
  - Zero `BL`, zero `BLX`, zero aligned 32-bit pointer words in `.text`, `.rodata`, or `.data` targeting `0x00124F0C` or any interior address `0x00124F10..0x00124FA4`.
  - Note: Aligned scans do not detect Thumb, indirect/register, or dynamically computed jumps.

## Offline Validation Plan

1. **Leaf differential (`func_00124f0c` vs `0x00124F0C..0x00124FA7`):**
   - Null `*(0x0043DA2C) == 0` -> returns `0` without dereferencing `ptr`.
   - Single and multi-slot hits across indices `0..5` for `code` in `{0..10, 8, 9, 255, 256, 0x104, 0xFFFFFFFF}`.
   - Alias cases: `slot_code == 8` with `code == 4` (hit) vs `code == 8` (hit) vs `code == 3` (miss); `slot_code == 9` with `code == 3` (hit) vs `code == 9` (hit) vs `code == 4` (miss).
   - Inactive-then-active shadowing: slot `i` has `slot_code == code` with `slot_active == 0`, slot `j > i` has `slot_code == code` (or `8`/`9` alias) with `slot_active != 0` -> returns `1`.
   - Negative controls: verify high-bit `code` (`0x104`, `0x80000004`) does not truncate to `u8`, and verify `r4..r11`/`sp` preservation.
2. **Caller composition:**
   - Compose `camp_func_002c1830(id, 2)` (`0x002C1830`) with `func_00124f0c` for `id` in `{0, 1, 7, 8, 9, 10}` (which map to `fallback_code` `{1, 2, 6, 5, 3, 4}` when `ui_func_002c17d4` returns `0`) and `id` in `{2..6, 11}` (which do not tail-branch to `0x00124F0C`).
3. **Ledger / span note:**
   - Reconstructing `func_00124f0c` completes the remaining raw ARM bytes in the `864`-byte `0x00124C48` compound span; check whether `0x00124F0C` should remain a helper inside `0x00124C48` (`ui_func_00124c48`) or be split in `config/functions.csv` during integration.

## Provenance

- Pinned `extracted/exefs/code.bin` SHA-256 verified: `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` (`3633152` bytes).
- Capstone ARM disassembly of `0x00124EF0..0x00124FE8` and `0x002C19B0..0x002C1A00`, byte-for-byte comparison against `src/engine/leaf_batch45_a.cpp` lines 13493-13517 (`156` bytes), and aligned `.text`/`.rodata`/`.data` reference scan all exited `0`.
