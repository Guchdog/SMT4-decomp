# H18 `AsdScene_func_001186b4` Semantic Candidate

- **Target**: `AsdScene_func_001186b4` (`0x001186B4 .. 0x00118838`, 388 bytes) in `src/engine/asd_scene.cpp:560`
- **Contract**: `docs/agent-work/h18-asd-scene-contract.md` (Section 5)
- **Candidate**: `experiments/semantic_equivalence/h18_001186b4_candidate.cpp` (`h18_001186b4_candidate`)
- **Runner**: `tools/h18_001186b4_experiment.py`
- **Tests**: `tests/test_h18_001186b4_experiment.py`

## Summary of Reconstructed Behavior

1. Allocates a `0x0C`-byte `AsdSceneObject` via `AsdMem_AllocAlign(0x100, 0x100, 0, 0x0C, 1)`.
2. Initializes `obj->index = -1`, `obj->object = nullptr`, `obj->data = nullptr`.
3. Calls `AsdRes_GetContext()`, builds `AsdSceneCreateDesc{1, 1, 0, 0, 1}`, and calls `AsdScene_CreateLightObject(&desc, ctx)`.
4. Stores `obj->object = light_obj` and `obj->data = *(void**)((u8*)light_obj + 8)`.
5. Populates `AsdSceneLightData`:
   - `kind` (`+0xB8`) = `2`
   - `field_48..+0x50` = `{0.0f, 15.0f, 5.0f}`
   - `color_r..color_a` (`+0xBC..+0xC8`) = `{0.2f, 0.2f, 0.2f, 1.0f}`
   - `field_cc..+0xD8` = `{1.0f, 1.0f, 1.0f, 1.0f}`
   - `field_e8..+0xF0` = `{0.01f, 0.001f, 0.0001f}`
   - `field_f4..+0xFC` = `{1.0f, 1.0f, 1.5707964f}` (`pi/2`, `0x3fc90fdb`)
   - `field_dc..+0xE4` = `{0.0f, 0.0f, -1.0f}`
6. Returns `obj`.

## Limitations

- Extern callees (`AsdMem_AllocAlign` at `0x002C54F0`, `AsdRes_GetContext` at `0x002C31BC`, `AsdScene_CreateLightObject` at `0x0012AAF4`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/descriptor tracing.
- Single caller at `0x0010E774` (`AsdScene_func_0010e5f0+0x184`) was not executed separately; return value and all memory side effects are verified directly.
