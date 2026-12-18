# `0x003f31d8` (`func_003f31d8`) Reconnaissance & Contract

## 1. Bounds, Neighbors, and Ledger Status

- **Catalog entry (`config/functions.csv:10691`):** `0x003f31d8,800,non_matching,unknown,func_003f31d8,src/engine/leaf_batch45_a.cpp`
- **Compound span:** `[0x003f31d8, 0x003f34f8)` (`800` bytes total)
  - Predecessor: `ui_func_003f2bb4` at `[0x003f2bb4, 0x003f31d8)` (`1572` B, `src/engine/leaf_batch45_c.cpp`)
  - Successor: `Ui_BattleMessageWindow` at `[0x003f34f8, 0x003f36b0)` (`440` B, `matching`, `src/ui/battle_hud.cpp`)
- **Entry function `func_003f31d8`:** `[0x003f31d8, 0x003f3274)` (`156` bytes: `144` B ARM code at `0x003f31d8..0x003f3264` + `12` B literal pool at `0x003f3268..0x003f3270`).
- **Trailing subentries:** `[0x003f3274, 0x003f34f8)` (`644` bytes) containing 12 separate static-initializer functions (`0x003f3274`, `0x003f32f4..0x003f3428`, `0x003f3454`, `0x003f34a0`, `0x003f34cc`), currently retained in `src/engine/leaf_batch45_a.cpp` (`lines 12336-12421`) as a naked ARM `.hword` block `func_003f3274()`.

`tools/find_candidates.py` ranks `0x003f31d8` at #3 (`[recover_contract_and_cpp]`) because the 800-byte compound ledger row in `config/functions.csv` is still `non_matching` and `src/engine/leaf_batch45_a.cpp` participates in milestone `H18`.

## 2. Disassembly & Literal Pool (`0x003f31d8..0x003f3270`)

From `extracted/exefs/code.bin` (base `0x00100000`):

- **Entry / prologue:** `push {r4, r5, r6, r7, r8, lr}`
- **Literal pool (`0x003f3268..0x003f3270`):**
  - `0x003f3268`: `0x004e8568` (`base` global singleton)
  - `0x003f326c`: `0x00100000` (`__dso_handle`)
  - `0x003f3270`: `0x00360124` (destructor function pointer; `0x00360124` is `bx lr` in `code.bin`)
- **Tail exit (`0x003f3254..0x003f3264`):**
  - `mov r0, r4` (`0x004e8568`)
  - `pop {r4, r5, r6, r7, r8, lr}`
  - `ldr r2, [pc, #8]` (`0x00100000`), `ldr r1, [pc, #8]` (`0x00360124`)
  - `b #0x225e4c` (`__aeabi_atexit(base, 0x00360124, 0x00100000)`)

## 3. ABI, Signature, Memory Effects, and Dependencies

- **Signature:** `extern "C" u8* func_003f31d8();` (no arguments; returns `u8*` `0x004e8568` in `r0`; AAPCS ARM).
- **Memory / struct effects on `base = 0x004e8568`:**
  1. Sets `*(u32*)(base + 0x10) = 0`, `*(u32*)(base + 0x14) = 0`, `*(s32*)(base + 0x18) = -1`.
  2. Loops `i = 0..23` (`0x18` iterations) with `r6 = base + 0x1C` (stride `0x6C`) and `r7 = base + 0xA3C` (stride `0x7C`):
     - Calls `elem = func_00360354(r6, i)` and stores `elem` at `*(u8**)(base + 0x15DC + i * 4)`.
     - Calls `sub = ui_func_003603f4(r7, i)` and stores `sub` at `*(void**)(elem + 0x68)`.
  3. Returns `base` (`0x004e8568`).
- **Callees:**
  - `0x00360354` (`func_00360354`): leaf initializer for `0x6C`-byte element (`*(u32*)(r0) = r1`, initializes 12 floats at `+0x34..+0x60`).
  - `0x003603f4` (`ui_func_003603f4`): initializes `0x7C`-byte subobject (`*(u32*)(r0) = r1`, initializes floats at `+0x38..+0x64`, etc.).
  - `0x00225e4c` (`__aeabi_atexit`): `bx lr` no-op in `code.bin` (destructor `0x00360124` is also `bx lr`).
- **Callers / registration:**
  - No direct `B`/`BL` or aligned absolute pointer references exist in `code.bin` for `0x003f31d8` or any of the 12 subentries.
  - All 13 entries are registered via **PC-relative 32-bit offsets** (`addr + *(s32*)addr == target`) in the `.init_array` table at `0x0042a1b4..0x0042a9a4` (specifically `0x0042a8b0` has `+0xfffc8928 -> 0x003f31d8`).

## 4. Readiness for C++ Implementation

- **`0x003f31d8` itself (`156` B) is already implemented in readable C++** in `src/engine/leaf_batch45_a.cpp` (`lines 12316-12334`, `116` B compiled with ARMv6K clang) and documented in `docs/function-records/003f31d8.md`.
- **Verification:** `python tools/test_leaf_003f31d8.py` passes (`ALL PASS: 3 cases + 5 negative controls (cand_size=116B)`). Note that the C++ implementation returns `base` directly without tail-calling `0x00225e4c` (which is a `bx lr` no-op in `code.bin` and stubbed as `bx lr` in `test_leaf_003f31d8.py`).
- **Remaining work for the 800-byte compound span:**
  1. 11 of the 12 trailing subentries (`0x003f3274`, `0x003f32f4..0x003f3428`, `0x003f34a0`, `0x003f34cc`) are already reconstructed, independently reviewed, and cumulatively staged (`docs/agent-work/h18-003f-family-cumulative-staging.md`, `docs/agent-work/h18-003f-family-cumulative-review.md`).
  2. `0x003f3454` (`76` B slot) currently compiles to `80` B (+4 B overflow) and remains excluded/preserved; shrinking it by >= 4 bytes (or proving a safe placement) is required before full in-place replacement.
  3. Startup caller/initialization-order verification over the PC-relative `.init_array` table (`0x0042a1b4..0x0042a9a4`) is needed before promoting the 12 subentries out of the naked `.hword` block in `src/engine/leaf_batch45_a.cpp`.
