# H18 `func_00142bf0` Semantic Candidate (`0x00142BF0..0x00143B98`)

## Summary

- **Target:** `func_00142bf0` (`0x00142BF0..0x00143B98`, 4,008 B in `extracted/exefs/code.bin`)
- **Candidate:** `extern "C" u32 h18_00142bf0_candidate(void* cfg, u32 screen)` in `experiments/semantic_equivalence/h18_00142bf0_candidate.cpp`
- **Compiled ARMv6K size:** 2,132 B (`.rodata`: 12 B, relocations: 12)
- **Differential runner:** `tools/h18_00142bf0_experiment.py` (15/15 cases passed, 3/3 compiled mutant negative controls detected)
- **Pytest suite:** `tests/test_h18_00142bf0_experiment.py` (4/4 passed)

## Contract & Draft Discrepancies Resolved

In addition to the two discrepancies noted in `docs/agent-work/h18-runtime-blocks-contract.md` (passing `&regs->color*` as the 3rd argument to `func_002aa938` and deferring `extra1_58`/`extra2_78` on screens 1 and 2 until after `mode_ok` and `func_00147994`), differential execution against `0x00142BF0..0x00143B98` uncovered three further differences in the `src/engine/runtime_blocks.cpp` `#if 0` draft:

1. **`mode_04 == 0x2702` clears bit 2 (`0x4`) of `*control`:** At `0x00143098..0x001430E8`, `0x2702` executes `bic ip, r1, #4` and `orr r1, r1, #0x1000000` (whereas `0x2703` sets both bit 2 and bit 24).
2. **Screens 1 and 2 do not touch `0x70000000` / `gpu + 0xF8`:** Only screen 0 (`0x00142E84..0x00142E9C`) reads `*(u32*)(gpu + 0xF8)` for `0x6E00` and updates bits `0x70000000` of `*control`. Screens 1 and 2 preserve bits `0x70000000` across non-`0x6050` paths.
3. **Screens 1 and 2 defer `color` and `format` writes until after `mode_ok`:** On screens 1 and 2, only `size` (`+0x50`/`+0x70`) and `*control &= ~0xC0` (`+0x4C`/`+0x6C`) are written before `mode_ok`; `color`, `format`, and `extra` remain untouched if `mode_48` is invalid (`0x502` return).

## Pinned Globals & Stubbed Callees

- **Pinned globals:** `0x004655C0` (`g_LcdGpuState`), `0x004652A0` (`g_GpuCommandCursor`), `0x004652A4` (`g_GpuCommandEnd`).
- **Extern callees:** `func_00147994(u32 address)` and `func_002aa938(u32 reg, u32 count, const void* data)`.

## Validation

- `python tools/h18_00142bf0_experiment.py --overwrite` -> `passed=True, candidate_size=2132 B, cases=15/15, mutants=3/3`
- `python -m pytest tests/test_h18_00142bf0_experiment.py -v` -> `4 passed in 6.10s`
