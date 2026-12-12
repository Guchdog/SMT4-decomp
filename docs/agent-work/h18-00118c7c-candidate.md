# H18 Candidate Report: `AsdScene_func_00118c7c` (`0x00118c7c`)

## Target & Artifacts
- **Original function**: `AsdScene_func_00118c7c()` (`0x00118c7c..0x00118e3c`, 448 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_00118c7c_candidate.cpp` (`extern "C" void* h18_00118c7c_candidate()`)
- **Compiled ARMv6K size**: 320 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_00118c7c_experiment.py`
- **Tests**: `tests/test_h18_00118c7c_experiment.py`

## Semantics & Contract Notes
- Allocates a `0x0C`-byte `AsdSceneObject` via `AsdMem_AllocAlign(0x100u, 0x100u, 0u, 0x0Cu, 1u)` (`0x002C54F0`), initializes `index = -1`, `object = nullptr`, `data = nullptr`.
- Calls `AsdRes_GetContext()` (`0x002C31BC`) and `AsdScene_CreateEnvObject(&desc, context)` (`0x0012B3B0`) with `AsdSceneCreateDesc{1, 1, 0, 0, 1}`.
- Stores `env->object = object` and `env->data = *reinterpret_cast<void**>(static_cast<u8*>(object) + 0x08)`.
- Populates `AsdSceneEnvData`:
  - `kind` (`+0xB8`) = `0u`
  - `field_10c..+0x114` = `{-0.40824828f, -0.81649655f, -0.40824828f}` (`0xBED105EB`, `0xBF5105EB`, `0xBED105EB`)
  - `color_r..color_a` (`+0xBC..+0xC8`) = `{0.2f, 0.2f, 0.2f, 1.0f}`, `field_fc` = `AsdRes_BuildKey(&data->color_r)`
  - `field_cc..+0xD8` = `{1.0f, 1.0f, 1.0f, 1.0f}`, `field_100` = `AsdRes_BuildKey(&data->field_cc)`
  - `field_dc..+0xE8` = `{0.8f, 0.8f, 0.8f, 1.0f}`, `field_104` = `AsdRes_BuildKey(&data->field_dc)`
  - `field_ec..+0xF8` = `{0.8f, 0.8f, 0.8f, 1.0f}`, `field_108` = `AsdRes_BuildKey(&data->field_ec)`
- Returns `env` (`AsdSceneObject*`) in `r0`.
- Unused diagnostic literals (`c:\SMT4\XRD686\AsdSDK\Source\Gfx\Model\AsdScene.cpp` / `0x4bf`) in the ROM's literal pool are overwritten before `AsdMem_AllocAlign` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_00118c7c_experiment.py --output build/agent-work/h18-00118c7c/self --overwrite`: **passed** (`320` B `.text`, `0` B `.rodata`, `5/5` scenarios across `zero_init_base`, `sentinel_5a`, `sentinel_ff`, `random_0`, `random_1` with full `0x0C`-byte `AsdSceneObject`, `0x0C`-byte resource object, and `0x118`-byte `AsdSceneEnvData` memory parity, ordered 7-call callee trace, return value `r0`, and `r4..r11`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_env_index` (`env->index = -1;` -> `env->index = 0;`)
  - `wrong_kind` (`data->kind = 0u;` -> `data->kind = 1u;`)
  - `wrong_direction_y` (`data->field_110 = -0.81649655f;` -> `0.81649655f;`)
  - `wrong_color_r` (`data->color_r = 0.2f;` -> `0.3f;`)
  - `wrong_key_target` (`AsdRes_BuildKey(&data->field_ec)` -> `&data->field_dc`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_00118c7c_experiment.py`: **3 passed in 4.92s**.

## Limitations
- Extern callees (`AsdMem_AllocAlign` at `0x002C54F0`, `AsdRes_GetContext` at `0x002C31BC`, `AsdScene_CreateEnvObject` at `0x0012B3B0`, and `AsdRes_BuildKey` at `0x002C2BE8`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/order tracing.
