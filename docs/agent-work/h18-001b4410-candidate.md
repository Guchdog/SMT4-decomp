# H18 Candidate Report: `mapMain_func_001b4410` (`0x001b4410`)

## Target & Artifacts
- **Original function**: `mapMain_func_001b4410()` (`0x001B4410..0x001B45C8`, 440 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001b4410_candidate.cpp` (`extern "C" void h18_001b4410_candidate()`)
- **Compiled ARMv6K size**: 416 bytes `.text` + 12 bytes `.rodata` (`"MAP C\0"`, `"MAP U\0"`)
- **Differential runner**: `tools/h18_001b4410_experiment.py`
- **Tests**: `tests/test_h18_001b4410_experiment.py`

## Semantics & Contract Notes
- Allocates `0xC8` bytes for `MapMainWork` via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapMainWork), 1u)` (`0x002C4B84`) and stores the pointer at `g_MapMainWork` (`0x00447E28`).
- Fetches the UI engine context via `UiEngine_GetContext()` (`0x002C2B1C`) and calls `FrameTex_func_00280d30(1u)` (`0x00280D30`).
- Initializes `MapMainWork` fields (`+0x0D..+0x20`, `+0x24`, `+0x28`, `+0x2C = 1`, `+0x30 = 1`, `+0x34`, `+0x3C`, `+0x3D`, `+0x40`, `+0x46`, `+0x47 = 1`, `+0x48`).
- Calls the seven map sub-manager initializers in order: `mapEpl_func_00192298` (`0x00192298`), `engine_func_001b4664` (`0x001B4664`), `engine_func_001b3ca0` (`0x001B3CA0`), `engine_func_00192320` (`0x00192320`), `engine_func_0018ab7c` (`0x0018AB7C`), `engine_func_001923d0` (`0x001923D0`), and `engine_func_001a8b64` (`0x001A8B64`).
- Sets `field_0a8 = 0x1C2u`, zeroes `field_0ac`, `field_0b4`, `field_0b8`, `field_0b9`, `*(u8*)(0x0049F91C + 0x22B)`, `engine[0x790]`, `field_0c4`, and `field_00c`.
- Creates the `"MAP C"` calc task via `AsdTask_CreateCalc("MAP C", 2u, 0u, 0u, 0x001B7E78u, 0x0020FD2Cu, 0u)` (`0x002C5978`) into `work->calc_task` (`+0x00`), then creates the `"MAP U"` draw task via `AsdTask_CreateDraw("MAP U", 0x6Fu, 0u, 0u, 0x001E9414u, 0x002CA688u, 0u, work->calc_task)` (`0x002C4C00`) into `work->draw_task` (`+0x04`).
- Unused diagnostic literals (`c:\SMT4\XRD686\sdd4\program\map\mapMain.cpp` / `0x188`) in the ROM's literal pool are overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_001b4410_experiment.py --output build/agent-work/h18-001b4410/self --overwrite`: **passed** (`416` B `.text`, `12` B `.rodata`, `5/5` scenarios across `default_aa_fill`, `dirty_ff_fill`, `zero_fill_nondefault_ptrs`, `random_0`, `random_1` with full `0xC8`-byte `MapMainWork` memory, `0x800`-byte `engine` memory, `g_MapMainWork` pointer, `0x0049F91C + 0x22B` byte, ordered 12-call callee trace including `"MAP C"`/`"MAP U"` string checks, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_alloc_size` (`sizeof(MapMainWork)` changed to `sizeof(MapMainWork) - 4u`)
  - `wrong_field_0a8` (`0x1C2u` changed to `0x1C3u`)
  - `wrong_calc_task_name` (`"MAP C"` changed to `"MAP X"`)
  - `wrong_draw_task_tag` (`0x6Fu` changed to `0x6Eu`)
  - `wrong_engine_flag_clear` (`engine[0x790] = 0u` changed to `1u`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001b4410_experiment.py`: **3 passed in 5.13s**.

## Limitations
- All twelve extern callees (`AsdMem_Alloc` at `0x002C4B84`, `UiEngine_GetContext` at `0x002C2B1C`, `FrameTex_func_00280d30` at `0x00280D30`, `mapEpl_func_00192298` at `0x00192298`, `engine_func_001b4664` at `0x001B4664`, `engine_func_001b3ca0` at `0x001B3CA0`, `engine_func_00192320` at `0x00192320`, `engine_func_0018ab7c` at `0x0018AB7C`, `engine_func_001923d0` at `0x001923D0`, `engine_func_001a8b64` at `0x001A8B64`, `AsdTask_CreateCalc` at `0x002C5978`, and `AsdTask_CreateDraw` at `0x002C4C00`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and full argument/string tracing.
