# H18 Candidate Report: `mapEnemy_func_001a8924` (`0x001a8924`)

## Target & Artifacts
- **Original function**: `mapEnemy_func_001a8924(void* parent)` (`0x001A8924..0x001A8B4C`, 552 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001a8924_candidate.cpp` (`extern "C" void h18_001a8924_candidate(void* parent)`)
- **Compiled ARMv6K size**: 604 bytes `.text` + 7 bytes `.rodata` (`"MENEMY\0"`)
- **Differential runner**: `tools/h18_001a8924_experiment.py`
- **Tests**: `tests/test_h18_001a8924_experiment.py`

## Semantics & Contract Notes
- Allocates `0x30F4` bytes for `MapEnemyWork` via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapEnemyWork), 1u)` (`0x002C4B84`) and stores the pointer in `g_MapEnemyWork` (`0x00447600`).
- Registers the draw task via `AsdTask_CreateDraw("MENEMY", 2u, 0u, 0u, 0x001D9198u, 0x0021EDECu, 0u, parent)` (`0x002C4C00`) and stores the returned handle in `work->task` (`+0x000`).
- Zeroes header/tail fields `work->field_004..field_010` (`+0x004..+0x010`), `work->field_3034..field_3040` (`+0x3034..+0x3040`), and `work->field_3048..field_3049` (`+0x3048..+0x3049`).
- Initializes `32` (`0x20`) `MapEnemyEntry` records (`0x180` bytes each starting at `+0x034`):
  - Sets `entry->index = i`, floats `field_08..field_2c` and `field_148` to `0.0f`, `field_34 = -1`, `field_38 = 1`, `field_3c = 99999.0f`, `field_78 = 1`, `field_170 = 999`, `field_8c = Random_Range(0x64u) + 0x1Eu` (`0x002C0BCC`), and zeroes all remaining initialized fields while leaving padding bytes untouched.
- Initializes `21` (`0x15`) `MapEnemySpawn` slots (`8` bytes each starting at `+0x304C`), zeroing `field_00`, `field_04`, and `field_05`.
- Unused diagnostic literal (`c:\SMT4\XRD686\sdds4\program\map\mapEnemy.cpp` / `0x134`) in the ROM's literal pool is overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_001a8924_experiment.py --output build/agent-work/h18-001a8924/self --overwrite`: **passed** (`604` B `.text`, `7` B `.rodata`, `5/5` scenarios across `parent_null_zero_fill`, `parent_ptr_dirty_fill`, `parent_ff_sentinel`, `random_0`, `random_1` with full `0x04`-byte `0x00447600` global pointer parity, full `0x30F4`-byte `MapEnemyWork` memory parity including untouched padding, ordered 34-call callee trace including `"MENEMY"` task name/arguments and 32 `Random_Range(0x64)` calls, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_alloc_size` (`sizeof(MapEnemyWork)` changed to `sizeof(MapEnemyWork) - 4u`)
  - `wrong_task_name` (`"MENEMY"` changed to `"MENEMX"`)
  - `wrong_entry_count` (`i < 0x20u` changed to `i < 0x1Fu`)
  - `wrong_spawn_count` (`i < 0x15u` changed to `i < 0x14u`)
  - `wrong_rng_offset` (`Random_Range(0x64u) + 0x1Eu` changed to `Random_Range(0x64u) + 0x1Fu`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001a8924_experiment.py`: **3 passed in 6.20s**.

## Limitations
- All three extern callees (`AsdMem_Alloc` at `0x002C4B84`, `AsdTask_CreateDraw` at `0x002C4C00`, and `Random_Range` at `0x002C0BCC`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
