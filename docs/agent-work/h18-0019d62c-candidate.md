# H18 Candidate: `func_0019d62c` (`0x0019D62C`–`0x0019D650`)

## 1. Identity & Recovered Contract

- **Virtual Address Range**: `0x0019D62C`–`0x0019D650` (`36` bytes, `9` ARM instructions)
- **File Offset (`extracted/exefs/code.bin`)**: `0x0009D62C`–`0x0009D650`
- **Pointer Reference**: `0x00225074` holds `0x0019D62C`
- **Signature**: `s32 func_0019d62c(const void* a, const void* b)` (ARM AAPCS `qsort`-style comparator)
- **Behavior**:
  - Reads signed byte `b[1]` and signed byte `a[1]` (`ldrsb`), returning `static_cast<s32>(b[1]) - static_cast<s32>(a[1])` when non-zero (descending order on signed byte `[1]`).
  - If `b[1] == a[1]`, reads signed byte `b[2]` and signed byte `a[2]` (`ldrsb`), returning `static_cast<s32>(b[2]) - static_cast<s32>(a[2])` (descending tie-breaker on signed byte `[2]`).
  - Bytes `[0]` and `[3]` are ignored; input buffers are unmodified; callee-saved registers (`r4`–`r11`) and `sp` are preserved.

## 2. Disassembly Summary (`0x0019D62C`–`0x0019D650`)

```asm
0x0019D62C: mov   r2, r0
0x0019D630: ldrsb r0, [r1, #1]
0x0019D634: ldrsb r3, [r2, #1]
0x0019D638: subs  r0, r0, r3
0x0019D63C: bne   #0x19d64c
0x0019D640: ldrsb r0, [r1, #2]
0x0019D644: ldrsb r1, [r2, #2]
0x0019D648: sub   r0, r0, r1
0x0019D64C: bx    lr
```

## 3. Candidate Implementation & Compilation

- **Source**: `experiments/semantic_equivalence/h18_0019d62c_candidate.cpp`
- **Compiler**: `compile_tu_armv6k` (Clang ARMv6K freestanding)
- **Compiled Size**: `32` bytes (`8` ARM instructions, branchless via `ldrsbeq`/`subeq`), fitting within the `36`-byte slot (`size_delta = -4` bytes).

## 4. Offline Differential & Negative-Control Verification

- **Runner**: `tools/h18_0019d62c_experiment.py`
- **Tests**: `tests/test_h18_0019d62c_experiment.py`
- **Coverage (`300` Unicorn ARMv6K differential cases)**:
  - `<`, `==`, `>` across signed `s8` values `{-128, -127, -1, 0, 1, 126, 127}` on byte `[1]` (`49` cases).
  - `<`, `==`, `>` tie-breaking on byte `[2]` across `k1 in {-128, -1, 0, 1, 127}` (`245` cases).
  - Signedness & boundary controls (`0x80` vs `0x7F`, `0xFF` vs `0x00`, non-zero `[0]`/`[3]` ignored) (`6` cases).
  - ABI preservation (`r4`–`r11`, `sp`, `lr` return to `END_ADDR`, and input buffers unmodified) on every case.
- **Compiled Mutant Negative Controls (`4` / `4` detected)**:
  - `swapped_operands_k1`: `lhs[1] - rhs[1]`
  - `unsigned_u8_cast`: `const u8*` instead of `const s8*`
  - `missing_tiebreaker`: returns `0` when `diff1 == 0`
  - `wrong_byte_offsets`: compares `[0]` instead of `[1]`
