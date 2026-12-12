# H18 Candidate: `mapEpl_func_001fa408` (`0x001FA408..0x001FA5DC`, 468 B)

## Overview
Semantic C++ candidate for `mapEpl_func_001fa408(u32 group, u32 index)` in
`experiments/semantic_equivalence/h18_001fa408_candidate.cpp`, validated against the
pinned `extracted/exefs/code.bin` implementation using Unicorn ARMv6K differential
execution (`tools/h18_001fa408_experiment.py`).

## Recovered Contract
- **Signature & ABI:** `void h18_001fa408_candidate(u32 group, u32 index)` (ARM AAPCS; preserves `r4..r11`, `d8..d9`, `sp`, and `lr`).
- **Lazy manager allocation:** If `*(MapEplWork**)0x00447A10 == nullptr`, allocates `0x188` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x188, 1)`, stores the pointer at `0x00447A10`, zeroes `field_00` and `field_04`, and initializes all 16 `MapEplEntry` slots (`pos = {0,0,0}`, `rot = 0`, `resource = nullptr`, `parts = nullptr`).
- **Row filtering:** Calls `engine_func_002fb3b8()` (`0x002FB3B8`). If `<= 0`, returns immediately. Otherwise iterates `row_index = 0..count-1` (re-reading the row count at the end of each step), fetching each `MapEplRow` via `engine_func_002c9ba4(row_index)` (`0x002C9BA4`). Skips rows where `row->group == -1` or where `static_cast<s32>(row->group) != static_cast<s32>(group)` or `static_cast<s32>(row->index) != static_cast<s32>(index)` (matching the original `ldrsb` + 32-bit `cmp` semantics).
- **EPL loading & setup:** Formats `"effect_editor/%s.EPL"` via Thumb `UiText_Format` (`0x002BE7FD` with Thumb bit set), finds the first `MapEplEntry` slot with `parts == nullptr`, loads the resource with `AsdFile_LoadSync(path, &size, 1, 0x80)` (`0x002C5E3C`), opens parts with `effParts_func_002a51dc(resource)` (`0x002A51DC`), and if `parts != nullptr`, sets `rot = 0.0f`, `pos = {x, y, z}` as `f32`, and calls `AsdPart_Setup2(entry->parts, entry->pos)` (`0x002A3D50`).

## Verification
- `python -m pytest -p no:faulthandler -q tests/test_h18_001fa408_experiment.py`
- `python tools/h18_001fa408_experiment.py --output build/agent-work/h18-001fa408/self --overwrite`
- Negative controls verify detection of: wrong allocation size, narrow `s8` cast instead of 32-bit `s32` comparison, cleared Thumb interworking bit on `UiText_Format`, wrong format string, non-zero rotation, and wrong `AsdFile_LoadSync` flags.
