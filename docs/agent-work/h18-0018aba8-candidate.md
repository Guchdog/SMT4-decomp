# H18 Candidate Report: `mapIf_func_0018aba8` (`0x0018aba8`)

## Target & Artifacts
- **Original function**: `mapIf_func_0018aba8(void* arg0, u32 arg1)` (`0x0018aba8..0x0018ae60`, 696 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0018aba8_candidate.cpp` (`extern "C" void h18_0018aba8_candidate(void* arg0, u32 arg1)`)
- **Compiled ARMv6K size**: 564 bytes `.text` + 32 bytes `.rodata` (`"MAPIF C\0"`, `"MAPIF U\0"`, `"MAP FADE\0"`, `"MIF3DL\0"`)
- **Differential runner**: `tools/h18_0018aba8_experiment.py`
- **Tests**: `tests/test_h18_0018aba8_experiment.py`

## Semantics & Contract Notes
- Allocates `0xCCE8` bytes for `MapIfWork` via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(MapIfWork), 1u)` (`0x002C4B84`) and stores `work` in `g_MapIfWork` (`0x00447A78`).
- Zero-initializes the scattered `MapIfWork` state fields (`+0x014`, `+0x016`, `+0x018`, `+0x01C`, `+0x020`, `+0x030`, `+0x034`, `+0x038`, `+0xCBD0`, `+0xCCB8`, `+0xCCBA`, `+0xCCC0`, `+0xCCCC..+0xCCD4`, `+0xCCD8`, `+0xCCE0`, `+0xCCE4`).
  - **Note on `#if 0` draft discrepancy**: Differential testing against `code.bin` caught that the `#if 0` draft in `src/engine/map_runtime.cpp` wrote `field_cc0` (`+0xCC0`), whereas `0x0018ABA8` (`add r3, r0, #0xc000; add r3, r3, #0xcc0; strb r7, [r3]`) actually clears `+0xCCC0`. The candidate uses `field_ccc0` at `+0xCCC0`.
- Creates four draw tasks via `AsdTask_CreateDraw` (`0x002C4C00`):
  - `work->calc_task = AsdTask_CreateDraw("MAPIF C", 2u, 0u, 0u, 0x0019F97Cu, 0x001E5D5Cu, 0u, arg0)`
  - `work->up_task = AsdTask_CreateDraw("MAPIF U", 0x73u, 0u, 0u, 0x001E8390u, 0u, 0u, work->calc_task)`
  - `AsdTask_CreateDraw("MAP FADE", 0x85u, 0u, 0u, 0x0021EE14u, 0u, 0u, work->calc_task)` (handle discarded)
  - `work->draw_task = AsdTask_CreateDraw("MIF3DL", 0x6Fu, 0u, 0u, 0x001E83FCu, 0u, 0u, work->calc_task)`
- Initializes the three `0x30`-byte projection quads in `g_MapIfProjectionTables` (`0x004B5D30`) at `+0x000` (`area`), `+0x630` (`field`), and `+0xC60` (`opening`) with `{-64.0f, 16.0f, -16.0f, 64.0f, 0.0f}` corners.
- Stores `static_cast<u8>(arg1)` into `work->field_015` (`+0x015`) and tail-calls `script_vm_func_00297c9c(&tables->opening.corner[2][2])` (`0x00297C9C`).

## Validation Results
- `python tools/h18_0018aba8_experiment.py --output build/agent-work/h18-0018aba8/self --overwrite`: **passed** (`564` B `.text`, `32` B `.rodata`, `5/5` scenarios across `arg0_null_flag_0`, `arg0_parent_flag_1`, `arg0_parent_flag_u8_trunc`, `random_0`, `random_1` with full `4`-byte `0x00447A78` pointer memory, `0xCCE8`-byte `MapIfWork` memory, `0xC90`-byte `g_MapIfProjectionTables` memory, ordered 6-call callee trace including task names and stack args, `u8` `field_015` truncation, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_alloc_size` (`sizeof(MapIfWork)` changed to `sizeof(MapIfWork) - 4u`)
  - `wrong_field_015` (`work->field_015 = static_cast<u8>(arg1);` changed to `0u`)
  - `wrong_task_name_fade` (`"MAP FADE"` changed to `"MAP XADE"`)
  - `wrong_field_ccba` (`work->field_ccba = 0u;` changed to `1u`)
  - `wrong_opening_quad_z` (`tables->opening.corner[2][2] = -16.0f;` changed to `16.0f`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_0018aba8_experiment.py`: **3 passed in 6.48s**.

## Limitations
- All three extern callees (`AsdMem_Alloc` at `0x002C4B84`, `AsdTask_CreateDraw` at `0x002C4C00`, and `script_vm_func_00297c9c` at `0x00297C9C`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
- `script_vm_func_00297c9c` immediately reloads `r0` from `*0x00447A78`, so its incoming `r0` argument and `void` return scratch `r0` are not compared.
