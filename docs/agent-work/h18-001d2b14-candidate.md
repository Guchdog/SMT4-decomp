# H18 Candidate Report: `lmapMain_func_001d2b14` (`0x001d2b14`)

## Target & Artifacts
- **Original function**: `lmapMain_func_001d2b14()` (`0x001D2B14..0x001D2E0C`, 760 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001d2b14_candidate.cpp` (`extern "C" void h18_001d2b14_candidate()`)
- **Compiled ARMv6K size**: 772 bytes `.text` + 14 bytes `.rodata` (`"LMAP C\0"`, `"LMAP U\0"`)
- **Differential runner**: `tools/h18_001d2b14_experiment.py`
- **Tests**: `tests/test_h18_001d2b14_experiment.py`

## Semantics & Contract Notes
- Allocates `0x4F04` bytes for `LmapMainWork` via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(LmapMainWork), 1u)` (`0x002C4B84`) and stores the pointer in `g_LmapMainWork` (`0x00447060`).
- Calls `UiEngine_GetContext()` (`0x002C2B1C`) and `FrameTex_func_00280d30(1u)` (`0x00280D30`).
- Initializes `LmapMainWork` fields (`+0x009..+0x010`, `+0x040 = 0x65`, `+0x048 = 1`, `+0x04C/+0x04E = 0`, `+0x0C4/+0x0C8 = 1.0f`), and conditionally zeroes `+0x0CC/+0x0D0/+0x0D4` only when `work->field_0cc != 0`.
- Writes camera/projection floats into `*g_MapSceneView` (`*0x00447E88`): `(-554.0f, 0.01f, -4780.0f)` repeated across `+0x01C..+0x03C`, `180.0f` at `+0x04C/+0x050`, and `(1000.0f, 3000.0f)` at `+0x15C/+0x160`.
- Clears `work->field_994` and calls `engine_func_00396534(work->block_0ec)` (`0x00396534`), then initializes remaining scalar/float fields (`+0x0DC = 0.0f`, `+0x0E0 = 0`, `+0xA00..+0xA08 = 0.0f`, `+0x4EAC = 0`, `+0x4EB0..+0x4EB8 = 100.0f, 20000.0f, 10.0f`, `+0x9A4..+0xA9C`, `+0x990/+0x9A0/+0x4F00 = 0`, `+0x0E1 = 0`, `+0x0E4 = 0x38`, `+0x0E8 = 40.0f`).
- Zeroes `work->field_a10[0..0x1F]` (`32` words) and sweeps `0x80` records at `+0xB31` with `0x88`-byte stride clearing bytes `+0/+1`.
- Calls `engine_func_001b3ca0()` (`0x001B3CA0`), clears `engine[0x790]`, `g_MapRuntimeState[0x22B]` (`0x0049F91C + 0x22B`), and `work->field_008`.
- Creates `"LMAP C"` (`prio=2`, `0x001D3D40`, `0x0021EDD4`) via `AsdTask_CreateCalc` (`0x002C5978`) into `work->calc_task` (`+0x000`) and `"LMAP U"` (`prio=0x70`, `0x001FD950`, `0x002D4FDC`, parent `work->calc_task`) via `AsdTask_CreateDraw` (`0x002C4C00`) into `work->draw_task` (`+0x004`).
- Unused diagnostic literals (`c:\SMT4\XRD686\sdds4\program\map\lmapMain.cpp` / `0x222`) in the ROM's literal pool are overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_001d2b14_experiment.py --output build/agent-work/h18-001d2b14/self --overwrite`: **passed** (`772` B `.text`, `14` B `.rodata`, `5/5` scenarios across `default_0cc_nonzero`, `zero_0cc_dirty_d0_d4`, `dirty_all_ff`, `random_0`, `random_1` with full `0x4F04`-byte `LmapMainWork`, `0x200`-byte `MapSceneView`, `0x800`-byte engine context, `0x3E4`-byte `g_MapRuntimeState`, `g_LmapMainWork` pointer, ordered 7-call callee trace, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_alloc_size` (`sizeof(LmapMainWork)` changed to `sizeof(LmapMainWork) - 4u`)
  - `inverted_0cc_guard` (`work->field_0cc != 0u` changed to `work->field_0cc == 0u`)
  - `wrong_scene_view_far` (`-4780.0f` changed to `-4781.0f`)
  - `wrong_actor_flag_stride` (`i * 0x88u` changed to `i * 0x84u`)
  - `wrong_draw_task_name` (`"LMAP U"` changed to `"LMAP X"`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001d2b14_experiment.py`: **3 passed in 6.23s**.

## Limitations
- All seven extern callees (`AsdMem_Alloc` at `0x002C4B84`, `UiEngine_GetContext` at `0x002C2B1C`, `FrameTex_func_00280d30` at `0x00280D30`, `engine_func_00396534` at `0x00396534`, `engine_func_001b3ca0` at `0x001B3CA0`, `AsdTask_CreateCalc` at `0x002C5978`, and `AsdTask_CreateDraw` at `0x002C4C00`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
