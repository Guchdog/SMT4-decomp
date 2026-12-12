# H18 Candidate Report: `AsdProcess_func_00102e80` (`0x00102e80`)

## Target & Artifacts
- **Original function**: `AsdProcess_func_00102e80(u32 count)` (`0x00102e80..0x00102f18`, 152 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_00102e80_candidate.cpp` (`extern "C" void* h18_00102e80_candidate(u32 count)`)
- **Compiled ARMv6K size**: 100 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_00102e80_experiment.py`
- **Tests**: `tests/test_h18_00102e80_experiment.py`

## Semantics & Contract Notes
- Fills `g_AsdProcessPool.id_table` (`0x004E3D0C`, `0x200` bytes) with `0x01` via `AsdMem_FillBytes(pool->id_table, sizeof(pool->id_table), 1u)` (`0x002C4450`).
- Stores `g_AsdProcessPool.bucket_count = count` (`0x004E3CF4 + 0x04`).
- Allocates `count * 8` bytes via `AsdMem_Alloc(0x100u, 0x100u, 0u, count * 8u, 1u)` (`0x002C4B84`).
- Stores the allocated pointer into `g_AsdProcessPool.buckets` (`+0x00`), sets `g_AsdProcessPool.next_id = 1u` (`+0x14`), and returns `buckets` in `r0`.
- Unused diagnostic literals (`c:\SMT4\XRD686\AsdSDK\Source\Sys\Kernel\AsdProcess.cpp` / `0x6b7`) in the ROM's literal pool are overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_00102e80_experiment.py --overwrite`: **passed** (`100` B `.text`, `0` B `.rodata`, `5/5` scenarios across `count_0_zero_init`, `count_163_sentinel`, `count_1_ff`, `random_0`, `random_1` with full `0x218`-byte `g_AsdProcessPool` memory, `0x200`-byte `id_table` parity, `count * 8` allocation byte check, ordered 2-call callee trace, return value `r0`, and `r4..r11`/`sp`/`pc` ABI parity).
- **Negative controls (3/3 detected)**:
  - `wrong_id_table_fill_val` (`1u` changed to `2u` in `AsdMem_FillBytes`)
  - `wrong_alloc_multiplier` (`count * 8u` changed to `count * 4u` in `AsdMem_Alloc`)
  - `wrong_next_id` (`pool->next_id = 1u` changed to `pool->next_id = 0u`)
- `python -m pytest -q tests/test_h18_00102e80_experiment.py`: **3 passed in 3.54s**.

## Limitations
- Both extern callees (`AsdMem_FillBytes` at `0x002C4450` and `AsdMem_Alloc` at `0x002C4B84`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/order tracing.
