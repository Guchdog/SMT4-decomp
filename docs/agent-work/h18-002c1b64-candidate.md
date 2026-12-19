# `ui_func_002c1b64` (`0x002c1b64`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002c1b64..0x002c1ca0` (`316` bytes: `312` B ARM code at `0x002c1b64..0x002c1c98` + `4` B literal pool `0.0f` at `0x002c1c9c`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Existing context**: No prior `h18_002c1b64*` candidate/experiment existed (`tools/test_leaf_002c1b64.py` covers the older `non_matching` draft in `src/engine/leaf_batch38_b.cpp`). Direct callee of `0x0032b0b4` (`ui_func_0032b0b4`).

## ABI & Signature
```cpp
extern "C" void h18_002c1b64_candidate(u8* gpu);
```
- ARMv6K hard-float AAPCS; takes `gpu` pointer in `r0`, preserves `r4..r11`, `d8..d11`, `sp`, and returns void.
- `static_assert`s enforce `GpuMatrixState` offsets (`+0x052C handle_052c`, `+0x0530 mat_0530`, `+0x0570 mat_0570`, `+0x05B0 dirty_05b0`, `+0x110C mat_110c`, `+0x114C mat_114c`, `+0x118C mat_118c`).

## Semantics
1. If `gpu->dirty_05b0 != 0` or `gpu->mat_0530` is not the 4x4 identity matrix:
   - Diagonal elements (`[0]`, `[5]`, `[10]`, `[15]`) are compared as raw 32-bit IEEE-754 bits against `0x3F800000` (`1.0f`).
   - Off-diagonal elements are compared with IEEE-754 `== 0.0f` (so `-0.0f == 0.0f`, while `NaN != 0.0f`).
2. When dirty or non-identity:
   - Calls `0x002BC014(gpu + 0x0530)` and `0x002BC014(gpu + 0x0570)`.
   - Calls `0x002BBDAC(gpu, gpu + 0x114C, gpu + 0x110C, gpu + 0x0530)`.
   - Calls `0x002BBD58(*(u32*)(gpu + 0x052C), gpu + 0x118C)`.
   - Clears `gpu->dirty_05b0 = 0`.

## Validation Results
- **Candidate compiled size**: `352` bytes (`.rodata`: `0` bytes; `+36` B vs original `316` B including literal pool — standalone non-in-place)
- **Candidate SHA-256**: `c0c0f898ba604649072a1142af9a169d9589165284320587560ba1d744345609`
- **Differential runner**: `python tools/h18_002c1b64_experiment.py --output build/agent-work/h18-002c1b64/self --overwrite` -> `passed: true` (`15/15` cases: `10` targeted + `5` randomized; all `abi_ok`, `parity_ok`, full `0x1200`-byte GPU state SHA-256 & 4-call trace parity).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002c1b64_experiment.py` -> `3 passed in 5.30s` (`15/15` differential cases with `--seed 29 --cases 5`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `ignore_dirty_flag` (drops `state->dirty_05b0 != 0u ||`)
2. `ignore_diag15` (drops `&& float_to_bits(m[15]) == kBitsPosOne`)
3. `ignore_offdiag14` (drops `&& m[14] == 0.0f`)
4. `skip_clear_dirty` (omits `state->dirty_05b0 = 0u;`)
5. `swap_combine_args` (swaps `mat_114c` and `mat_110c` in `0x002BBDAC` call)

## Limitations
- All 3 direct callees (`0x002BC014`, `0x002BBDAC`, `0x002BBD58`) are stubbed with full pointer/handle argument tracing.
- Null `gpu` pointer is unguarded matching the original binary.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
