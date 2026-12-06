# H18 Small Batch Audit (`0x00235df4`, `0x0023de14`, `0x0024df10`)

## Result

None of the three 4-byte backlog entries is a standalone returning leaf (`0` C++ candidates implemented; all `3` classified as `blocked_not_standalone`):

| Address | Name | `src/` wrapper | Pinned bytes & ARM disasm | Behavior & Unicorn 1-step PC | Callers / Pointer refs | Status |
|---|---|---|---|---|---|---|
| `0x00235df4` | `func_00235df4` | `src/engine/leaf_batch36_a.cpp:5` (note: erroneously tagged `.thumb`/`.thumb_func` around ARM `0xe1a00000`) | `00 00 a0 e1` (`mov r0, r0`) | Falls through to `0x00235df8` (`func_00235df8`, 16 B: `ldr r1, [pc, #4]; str r1, [r0]; bx lr; .word 0x00421960`) | 0 direct `b`/`bl` callers; 2 pointer refs (`0x0037d854`, `0x00421974` vtable slot) | **Blocked / not standalone** |
| `0x0023de14` | `battle_func_0023de14` | `src/engine/leaf_batch36_a.cpp:14` (also tagged `.thumb`/`.thumb_func` around ARM `0xe1a00000`) | `00 00 a0 e1` (`mov r0, r0`) | Falls through to `0x0023de18` (`script_vm_func_0023de18`, 64 B: `push {r4, lr}; mov r4, #0; bl #0x2b6e78; ...`) | 9 direct `bl` callers (`0x001996c0`, `0x0025d420`, `0x0025f3e0`, `0x0028d20c`, `0x0028ed74`, `0x002980f8`, `0x0033134c`, `0x003ca2d8`, `0x003ca304`) | **Blocked / not standalone** |
| `0x0024df10` | `func_0024df10` | `src/engine/leaf_batch36_a.cpp:23` (`.arm`) | `12 d9 01 ea` (`b #0x2c4360`) | Unconditional tail-branch to `0x002c4360` (`engine_func_002c4360` / `AsdMem_Free`, 116 B: `push {r4, r5, r6, lr}; ...`) | 4 direct `bl` callers (`0x00221e70`, `0x002272ac`, `0x002272c0`, `0x002c9e0c`); 0 pointer refs | **Blocked / not standalone** |

## Verification

- `tools/h18_small_batch_00235df4.py` loads `extracted/exefs/code.bin` via `load_pinned_reference`, verifies the 4-byte encodings against `config/functions.csv`, scans all 4-byte-aligned `b`/`bl` and pointer references, and steps each instruction in Unicorn ARMv6K (`UC_ARCH_ARM`, `UC_MODE_ARM`) with a sentinel `LR = 0x00fffff0` to prove none returns to `LR`.
- `pytest tests/test_h18_small_batch_00235df4.py` passes (`3 passed`).

## Re-scoping recommendations

1. `0x00235df4` should be merged/aliased with `0x00235df8` (`func_00235df8`, 16 B) as a 20-byte vtable-resetting function (`*(u32*)obj = 0x00421960`).
2. `0x0023de14` should be merged/aliased with `0x0023de18` (`script_vm_func_0023de18`, 64 B) as a 68-byte non-leaf function returning `r0`.
3. `0x0024df10` should be treated as a tail-branch alias/thunk to `0x002c4360` (`engine_func_002c4360` / `AsdMem_Free(void*)`).
