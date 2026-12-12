# H18 Candidate Report: `AsdScene_func_0010bd34` (`0x0010bd34`)

## Target & Artifacts
- **Original function**: `AsdScene_func_0010bd34()` (`0x0010bd34..0x0010be60`, 300 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0010bd34_candidate.cpp` (`extern "C" void h18_0010bd34_candidate()`)
- **Compiled ARMv6K size**: 456 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_0010bd34_experiment.py`
- **Tests**: `tests/test_h18_0010bd34_experiment.py`

## Semantics & Contract Notes
- Loops `i = 0, 1`:
  - Allocates a `0x10`-byte `AsdSceneFog` via `AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x10u, 1u)` (`0x002C54F0`), zeroes all 4 words, and sets byte 0 of `field_00` to `i` and byte 1 to `0` (matching `strb r5, [r0]; strb r6, [r0, #1]` in the ROM).
  - Builds `AsdSceneCreateDesc{1, 1, 0, 0, 1}` on the stack, calls `AsdRes_GetContext()` (`0x002C31BC`) and `AsdScene_CreateFogObject(&desc, ctx)` (`0x001203D8`), and stores `fog->object` (`+0x04`) and `fog->data = obj->data` (`+0x08`).
  - Writes `data + 0xB4..+0xC0`: `{0.3f, 0.3f, 0.5f, 1.0f}`.
  - Resolves relative pointer `data + 0xC8` via `AsdRelPtr` into `fog->params` (`+0x0C`).
  - Writes `params`: `kind = 3u` (`+0x00`), `near_distance = 100.0f` (`+0x04`), `far_distance = 5000.0f` (`+0x08`), `density = 10.0f` (`+0x0C`).
  - Stores `g_AsdScene.fogs[i] = fog` (`0x00464C00 + 0x04`).

## Validation Results
- `python -m pytest -p no:faulthandler -q tests/test_h18_0010bd34_experiment.py`: **3 passed in 4.61s**.
- `python tools/h18_0010bd34_experiment.py --output build/agent-work/h18-0010bd34/self --overwrite`: **passed** (`456` B `.text`, `0` B `.rodata`, `5/5` scenarios across `rom_default_zero_init`, `custom_fogs_5a_sentinel`, `ff_fill_tight_rel`, `random_0`, `random_1` with full `fogs[0..1]`, `AsdSceneFog`, `AsdSceneFogData`, `AsdSceneFogParams` memory parity, ordered 6-call callee trace, and `r4..r11`/`sp`/`pc` ABI parity).
- **Negative controls (4/4 detected)**:
  - `wrong_fog_kind` (`params->kind = 3u` changed to `2u`)
  - `wrong_fog_near_distance` (`params->near_distance = 100.0f` changed to `200.0f`)
  - `wrong_fog_color_b` (`data->field_bc = 0.5f` changed to `0.25f`)
  - `wrong_fog_field_00_index` (`fog_bytes[0] = static_cast<u8>(i)` changed to `0u`)

## Limitations
- Extern callees (`AsdMem_AllocAlign` at `0x002C54F0`, `AsdRes_GetContext` at `0x002C31BC`, and `AsdScene_CreateFogObject` at `0x001203D8`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/order tracing.
