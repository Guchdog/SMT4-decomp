# H18 Contract: `func_0016b854` (`src/engine/leaf_batch45_b.cpp`)

## 1. Identity & Bounds

- **Symbol:** `func_0016b854`
- **Address:** `0x0016B854` (file offset `0x0006B854` in `extracted/exefs/code.bin`, base `0x00100000`)
- **Ledger entry (`config/functions.csv:1605`):** `0x0016b854,476,non_matching,unknown,func_0016b854,src/engine/leaf_batch45_b.cpp`
- **Executable byte bounds in `extracted/exefs/code.bin`:** `0x0016B854..0x0016BA1F` (460 bytes, 115 ARM instructions)
- **Trailing 16 bytes (`0x0016BA20..0x0016BA2F`):** `0x00006E14`, `0x00004000`, `0xFFFF8000`, `0x00007FFF` — literal pool belonging to the next function `func_0016ba30` (loaded via negative PC-relative offsets at `0x0016BA98`, `0x0016BA9C`, `0x0016BAA8`, `0x0016BAAC`), not executable code of `func_0016b854`.
- **Current state in `src/engine/leaf_batch45_b.cpp`:**
  - Lines 1310–1343: `engine_stride_row_writer(const u32** src_cursor, u16* dst, u16 zero, const u32* table, u32 lead, u32 stride)` already implements the full algorithm in standard AAPCS C++.
  - Lines 1346–1367: `func_0016b854()` is a 68-byte (17-instruction) `__attribute__((naked))` ARM shim that marshals the caller's non-AAPCS register contract into `engine_stride_row_writer` and restores `r3`, `r4`, `r0`, and `lr`.

## 2. Disassembly Summary (`0x0016B854..0x0016BA1F`)

- `0x0016B854..0x0016B868`: Leading fill loop (`cmp r8, #0`; if nonzero, `mov ip, r8` and loop `strh r6, [r3], sl; subs ip, ip, #1; bne`).
- `0x0016B86C..0x0016B9F8`: 20 unrolled triplets, each:
  - `ldr sb, [r4], #4`
  - `ldr sb, [r7, sb, lsl #2]`
  - `strh sb, [r3], sl`
  - `strh r6, [r3], sl` (x2)
- `0x0016B9FC..0x0016BA04`: 21st (final) table lookup and `strh sb, [r3], sl`.
- `0x0016BA08..0x0016BA1C`: Trailing fill loop (`rsbs ip, r8, #3`; `moveq pc, lr`; loop `strh r6, [r3], sl; subs ip, ip, #1; bne`; `mov pc, lr`).

## 3. ABI & Contract

### Register Contract (Non-AAPCS)
| Register | Role |
|---|---|
| `r3` | In/out `u16*` destination cursor; incremented by `sl` after each of the 64 `strh` stores (`+64 * sl` bytes). |
| `r4` | In/out `const u32*` source-index cursor; incremented by 4 after each of the 21 index reads (`+84` bytes). |
| `r6` | Input `u16` fill value written to non-table slots (`0` at all 4 call sites). |
| `r7` | Input `const u32*` lookup-table base (already offset by caller to the selected 32-byte row). |
| `r8` | Input `u32` leading fill count (call sites pass `0..3`; values `> 3` wrap `3u - r8` in 32-bit unsigned arithmetic). |
| `sl` (`r10`) | Input `u32` raw byte stride added to `r3` after every `strh`. |
| `r0`, `r5`, `r11` | Untouched. |
| `r6`, `r7`, `r8`, `r10` | Preserved. |
| `r9` (`sb`), `r12` (`ip`), `lr`, CPSR | Scratch/clobbered (`r9` holds last table word, `r12` holds loop counter). |

### Return & Stack
- Returns via `mov pc, lr` (`0x0016BA1C`). No return value in `r0`.
- Does not touch `sp` or the stack.

### Memory / Struct Effects
- Reads 21 `u32` indices from `[r4 .. r4 + 0x50]`.
- Reads 21 `u32` words from `r7 + index * 4` and narrows each to its low 16 bits (`u16`).
- Writes 64 `u16` values to `r3 + i * sl` (`i = 0..63`): table values at positions `r8 + 3*k` (`k = 0..20`), and `r6` at all other 43 positions (`0..r8-1`, gaps, and `64 - (3 - r8)..63`).

### Callers & Callees
- **Callees:** None (pure leaf in `code.bin`, no `B`/`BL` out, no relocations).
- **Callers:** Exhaustive scan of `extracted/exefs/code.bin` shows exactly 4 `BL 0x0016b854` call sites and 0 pointer references (`0x0016b854` / `0x0016b855`):
  - All 4 are inside `func_0016ba30` (`src/engine/leaf_batch46_c.cpp:4625`, currently raw-byte `__attribute__((naked))`):
    - `0x0016BA64`
    - `0x0016BA74`
    - `0x0016BA84`
    - `0x0016BA94`

## 4. Readiness for C++ Implementation

- **C++ body status:** Already implemented (`engine_stride_row_writer` in `src/engine/leaf_batch45_b.cpp:1310-1343`) and documented in `docs/function-records/0016b854.md`, with differential Unicorn ARM test `tools/test_leaf_0016b854.py`.
- **Blocker to removing `__attribute__((naked))`:** `func_0016b854` **cannot** drop its naked ABI-adapter shim while its sole caller `func_0016ba30` (`src/engine/leaf_batch46_c.cpp:4625`) remains a raw-byte `__attribute__((naked))` function using the custom `r3/r4/r6/r7/r8/r10` register contract.
- **Recommended path:** Keep `func_0016b854` as the naked shim until `func_0016ba30` is reconstructed in C++ (calling `engine_stride_row_writer` directly via AAPCS and supplying its own constants for the `0x0016BA20..0x0016BA2F` literal pool). Once `func_0016ba30` is in C++, `func_0016b854` has no remaining callers.
