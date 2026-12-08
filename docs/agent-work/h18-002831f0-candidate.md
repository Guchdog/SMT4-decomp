# H18 Candidate Report: `camp_func_002831f0` (`0x002831F0`)

## Target & Artifacts
- **Original function**: `smt4::engine::camp_func_002831f0(u32 layout_opcode)` (`0x002831F0..0x002840B8`, 3,784 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002831f0_candidate.cpp` (`extern "C" void h18_002831f0_candidate(u32 layout_opcode)`)
- **Compiled ARMv6K size**: 1,260 bytes `.text` + 780 bytes `.rodata`
- **Differential runner**: `tools/h18_002831f0_experiment.py`
- **Tests**: `tests/test_h18_002831f0_experiment.py`

## Semantics & Contract Notes
- Reads `u8* gpu = *reinterpret_cast<u8* const*>(0x0043DA90u)` (`g_CampLayoutRoot` pinned address) and calls `camp_func_002a0fac()` (`0x002A0FAC`) to obtain `u8* stream`.
- Dispatches `layout_opcode` in `[9, 23]` (opcodes `12`, `14`, `15`, `16`, and out-of-range `< 9` or `>= 24` return immediately).
- For each active opcode, inspects `stream[offset]` (`bit 0..6` = field opcode, `bit 7` = comparator variant select) and calls Thumb `qsort` at `0x002B7F0Bu` (`0x002B7F0A | 1`, which handles both `count <= 10` insertion sort and `count > 10 -> 0x002B7D0C`) with element size `8` (opcode `9`) or `2` (opcodes `10..23`).
- For opcode `10`, runs the pre-checked signed loop (`count > i`, re-reading `camp_func_0029f0f4(gpu + 0x240)` each iteration) to count non-zero `u16` entries at `gpu + 0x1DB4` before dispatching `stream[2]`.
- **Draft offset fixes verified against `code.bin`**: Differential testing caught three destination-offset typos in the `#if 0` draft in `src/engine/runtime_blocks.cpp`:
  - Opcode `9`: `gpu + 0x0E3C` (`add r6, r5, #0xc00; add r6, r6, #0x23c`), not `0xC23C`.
  - Opcode `17`: `gpu + 0x1E7C` (`add sb, r5, #0x1c00; add sb, sb, #0x27c`), not `0x1C27C`.
  - Opcode `18`: `gpu + 0x1F6C` (`add sb, r5, #0x1c00; add sb, sb, #0x36c`), not `0x1C36C`.

## Validation Results
- `python tools/h18_002831f0_experiment.py --overwrite`: **passed** (`1,260` B `.text`, `780` B `.rodata`, `28/28` scenarios covering opcodes `9..23`, out-of-range `0/8/24`, no-ops `12/14/15/16`, `bit 7` `0`/`1`, `count <= 10` vs `count > 10`, Case `10` nonzero-counting loop, full `0x20000`-byte `CampLayoutState` + callee trace parity, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_root_ptr_addr` (`0x0043DA94u` instead of `0x0043DA90u`)
  - `wrong_bit7_variant_select` (always selects `variant0`)
  - `wrong_case10_nonzero_check` (`value == 0u` instead of `value != 0u`)
  - `wrong_case9_elem_size` (`2u` instead of `8u`)
- `python -m pytest -q tests/test_h18_002831f0_experiment.py`: **3 passed**.

## Limitations
- Extern callees (`camp_func_002a0fac` at `0x002A0FAC`, `camp_func_0029f0f4` at `0x0029F0F4`) and Thumb `qsort` (`0x002B7F0A`) are stubbed at their `code.bin` VAs with deterministic behavior.
- The Thumb `qsort` stub at `0x002B7F0A` records `count <= 10` (`insertion_le10`) vs `count > 10` (`over10_0x002b7d0c`) and sorts `2`-byte / `8`-byte arrays deterministically without executing the individual comparator callbacks.
