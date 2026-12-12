# H18 Candidate Report: `AsdScene_func_0010e5f0` (`0x0010e5f0`)

## Target & Artifacts
- **Original function**: `void AsdScene_func_0010e5f0()` (`0x0010e5f0..0x0010e7cc`, 476 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_0010e5f0_candidate.cpp` (`extern "C" void h18_0010e5f0_candidate()`)
- **Compiled ARMv6K size**: 804 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_0010e5f0_experiment.py`
- **Tests**: `tests/test_h18_0010e5f0_experiment.py`

## Semantics & Contract Notes
- Reads `g_AsdScene.slot` (`0x00464C00`) and loops `i = 0, 1`:
  - **Node**: allocates `0x0C`-byte `AsdSceneObject` (`index = -1`, `object = nullptr`, `data = nullptr`) via `AsdMem_AllocAlign(0x100, 0x100, 0, 0x0C, 1)` (`0x002C54F0`), creates node object via `AsdScene_CreateNodeObject(&desc, AsdRes_GetContext())` (`0x0011D8E4`), sets `AsdSceneNodeData` RGBA (`+0xB8..+0xC4`) to `{0.2f, 0.2f, 0.2f, 1.0f}`, computes `data->key` (`+0xC8`) via `AsdRes_BuildKey(&data->color_r)` (`0x002C2BE8`), and stores the record in `slot->nodes[i]`.
  - **Effect**: allocates `0x0C`-byte `AsdSceneObject`, creates effect object via `AsdScene_CreateEffectObject(&desc, AsdRes_GetContext())` (`0x0011FF20`), sets `AsdSceneEffectData` `+0xC8..+0xD4` to `{0.9f, 0.9f, 1.0f, 1.0f}`, `+0xB8..+0xC4` to `{0.1f, 0.0f, 0.0f, 1.0f}`, and `+0xD8..+0xE4` to `{0.0f, 1.0f, 0.0f, 0.5f}`, and stores the record in `slot->effects[i]`.
  - **Light**: calls `AsdScene_func_001186b4()` (`0x001186B4`) and stores the result in `slot->lights[i]`.
  - **Environment**: calls `AsdScene_func_00118c7c()` (`0x00118C7C`) and stores the result in `slot->environments[i]`.
- Unused diagnostic string literal (`c:\SMT4\XRD686\AsdSDK\Source\Gfx\Model\AsdScene.cpp`) in the ROM's literal pool is overwritten before `AsdMem_AllocAlign` and omitted from the C++ candidate.

## Validation Results
- `python -m pytest -p no:faulthandler -q tests/test_h18_0010e5f0_experiment.py`: **3 passed in 4.76s**.
- `python tools/h18_0010e5f0_experiment.py --output build/agent-work/h18-0010e5f0/self --overwrite`: **passed** (`804` B `.text`, `0` B `.rodata`, `4/4` scenarios across `default_slot_zero_init`, `custom_slot_ff_init`, `random_0`, `random_1` with full `0x20`-byte `AsdSceneSlot` memory, allocated `AsdSceneObject`/node/effect heap memory parity, ordered 18-call callee trace, and `r4..r11`/`d8..d15`/`sp`/`pc` ABI parity).
- **Negative controls (4/4 detected)**:
  - `wrong_loop_count` (`i < 2u` changed to `i < 1u`)
  - `wrong_node_color_r` (`node_data->color_r = 0.2f;` changed to `0.3f;`)
  - `wrong_effect_field_e4` (`effect_data->field_e4 = 0.5f;` changed to `0.25f;`)
  - `wrong_object_index` (`obj->index = -1;` changed to `0;`)

## Limitations
- All 7 extern callees (`AsdMem_AllocAlign` at `0x002C54F0`, `AsdRes_GetContext` at `0x002C31BC`, `AsdScene_CreateNodeObject` at `0x0011D8E4`, `AsdRes_BuildKey` at `0x002C2BE8`, `AsdScene_CreateEffectObject` at `0x0011FF20`, `AsdScene_func_001186b4` at `0x001186B4`, and `AsdScene_func_00118c7c` at `0x00118C7C`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/order tracing.
