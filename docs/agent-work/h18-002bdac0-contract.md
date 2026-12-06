# `0x002BDAC0` (`camp_func_002bdac0`) Contract for H18 (`Camp_SubModeProcess`)

## Location, Bounds, and Current Status

- **Address / Size:** `0x002BDAC0 .. 0x002BDB2B` (`108` bytes = `27` ARM instructions).
- **Binary offset:** `0x001BDAC0 .. 0x001BDB2B` in `extracted/exefs/code.bin` (load base `0x00100000`).
- **Ledger (`config/functions.csv:5676`):** `0x002bdac0,108,non_matching,camp,camp_func_002bdac0,src/engine/leaf_batch13_c.cpp`.
- **Source (`src/engine/leaf_batch13_c.cpp:167-191`):** **Already implemented in C++** as:
  ```cpp
  extern "C" void* camp_func_002bdac0(void* object, u32 mode, u32 selector);
  ```
  It is classified `non_matching` in `config/functions.csv` because its compiled ARM body is `80` bytes (within the `108`-byte slot) rather than byte-identical to the original `108` bytes, not because it remains raw assembly. Prior H2 differential verification is recorded in `docs/function-records/0x002bdac0.md` and `docs/agent-work/h2-002bdac0-contract.md` (`tools/h2_002bdac0_experiment.py`).

## Disassembly (`extracted/exefs/code.bin`)

```arm
0x002bdac0: 4cc090e5  ldr    ip, [r0, #0x4c]
0x002bdac4: 00005ce3  cmp    ip, #0
0x002bdac8: 0f00000a  beq    #0x2bdb0c
0x002bdacc: b015c0e1  strh   r1, [r0, #0x50]
0x002bdad0: 0030a0e3  mov    r3, #0
0x002bdad4: b235c0e1  strh   r3, [r0, #0x52]
0x002bdad8: 811081e0  add    r1, r1, r1, lsl #1
0x002bdadc: 8630c0e5  strb   r3, [r0, #0x86]
0x002bdae0: 8a30c0e5  strb   r3, [r0, #0x8a]
0x002bdae4: 000052e3  cmp    r2, #0
0x002bdae8: 01118ce0  add    r1, ip, r1, lsl #2
0x002bdaec: 5420c0e5  strb   r2, [r0, #0x54]
0x002bdaf0: 0600000a  beq    #0x2bdb10
0x002bdaf4: f420d1e1  ldrsh  r2, [r1, #4]
0x002bdaf8: 0226a0e1  lsl    r2, r2, #0xc
0x002bdafc: 0c2080e5  str    r2, [r0, #0xc]
0x002bdb00: f610d1e1  ldrsh  r1, [r1, #6]
0x002bdb04: 0116a0e1  lsl    r1, r1, #0xc
0x002bdb08: 101080e5  str    r1, [r0, #0x10]
0x002bdb0c: 1eff2fe1  bx     lr
0x002bdb10: f020d1e1  ldrsh  r2, [r1]
0x002bdb14: 0226a0e1  lsl    r2, r2, #0xc
0x002bdb18: 0c2080e5  str    r2, [r0, #0xc]
0x002bdb1c: f210d1e1  ldrsh  r1, [r1, #2]
0x002bdb20: 0116a0e1  lsl    r1, r1, #0xc
0x002bdb24: 101080e5  str    r1, [r0, #0x10]
0x002bdb28: 1eff2fe1  bx     lr
```

## ABI, Arguments, Return Value, and Memory Effects

- **Calling convention:** Pure ARM leaf function (`bx lr` only). Touches no stack (`sp`), no callee-saved registers (`r4-r11`), and no VFP registers; clobbers `r1`, `r2`, `r3`, `ip` (`r12`), and `CPSR`.
- **Arguments:**
  - `r0`: `void* object` (subobject / UI animation-position struct pointer; must be readable at `+0x4C` even when table is null).
  - `r1`: `u32 mode` (full 32-bit table row index; low 16 bits are stored at `+0x50`, full 32 bits are multiplied by `12` mod `2^32` for table addressing).
  - `r2`: `u32 selector` (full 32-bit selector tested against `0`; low 8 bits are stored at `+0x54`).
- **Return value (`r0`):** Unmodified original `object` pointer on all paths.
- **Memory/struct effects:**
  1. Reads `u32 table = *(u32*)(object + 0x4C)`. If `table == 0`, returns `object` immediately with no writes and no table reads.
  2. Otherwise, in exact order:
     - `*(u16*)(object + 0x50) = (u16)mode`
     - `*(u16*)(object + 0x52) = 0`
     - `*(u8*)(object + 0x86) = 0`
     - `*(u8*)(object + 0x8A) = 0`
     - `*(u8*)(object + 0x54) = (u8)selector`
  3. Computes `row = table + mode * 12u` (no bounds check).
  4. Selects halfword pair `(entry + 0, entry + 2)` if `selector == 0` (full 32-bit comparison) or `(entry + 4, entry + 6)` if `selector != 0`.
  5. Interleaved read/write order (preserved via `volatile` in `leaf_batch13_c.cpp` in case `table` aliases `object`):
     - Reads signed 16-bit `x`, stores `(u32)(s32)x << 12` to `*(u32*)(object + 0x0C)`.
     - Reads signed 16-bit `y`, stores `(u32)(s32)y << 12` to `*(u32*)(object + 0x10)`.

## Callees and `Camp_SubModeProcess` Call Sites

- **Callees:** None (0 external calls, 0 literal pool loads).
- **Callers in `Camp_SubModeProcess` (`0x0032CB08`):** `38` `BL` call sites in `extracted/exefs/code.bin`:
  - `work + 0x648`: `0x0032D414`, `0x0032D484`, `0x0032D964`, `0x0032E328`, `0x0032E7C8`, `0x0032F128`, `0x0032F81C`, `0x0032F8D8`, `0x0032FA08` (`mode` in `{1, 2}`, `selector = 0`).
  - `work + 0x6D4`: `0x0032DB88`, `0x0032DBC0`, `0x0032DC88`, `0x0032DE90`, `0x0032DFE4`, `0x0032E110`, `0x0032E468`, `0x0032E49C`, `0x0032F410`, `0x0032F47C` (`mode` in `{0, 1, 2, 3}`, `selector = 0` at explicit setup sites; `0x0032DB88`/`0x0032DBC0` inherit `r2` from prior control flow).
  - `work + 0x878`: `0x0032D400`, `0x0032D470`, `0x0032D9A8`, `0x0032E938`, `0x0032F860`, `0x0032F91C` (`mode` in `{1, 2}`, `selector = 0` except `0x0032E938` which passes `r2 = r5`).
  - `work + 0x904 + idx * 0x14`: `0x0032D12C`, `0x0032D438`, `0x0032D4A8`, `0x0032D988`, `0x0032E34C`, `0x0032E7EC`, `0x0032EE74`, `0x0032F14C`, `0x0032F840`, `0x0032F8FC`, `0x0032FA2C`.
  - Register-held subobject pointers (`r7`, `r6`): `0x0032EE40`, `0x0032EE50` (`mode = 1`, `selector = 0`).
  - None of the 38 `Camp_SubModeProcess` call sites consume the returned `r0`.
- **Other callers:** Exhaustive image-wide branch scan is already documented in `docs/agent-work/h2-002bdac0-contract.md`.

## Readiness for C++ Implementation (H18)

**Ready / Already Complete:** `camp_func_002bdac0` (`0x002BDAC0`) is already implemented in readable C++ in `src/engine/leaf_batch13_c.cpp:167-191` and matches the recovered ABI, full-width `selector == 0` branch, `u16`/`u8` stores, `mode * 12` addressing, `<< 12` scaling, and `volatile` aliasing-safe access order. No further C++ conversion of `0x002BDAC0` is required for H18; `Camp_SubModeProcess` case-group decompositions can call `camp_func_002bdac0(subobj, mode, selector)` directly.
