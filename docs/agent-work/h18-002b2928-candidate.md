# `AsdMdlManager_func_002b2928` (`0x002b2928`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002b2928..0x002b2b78` (`592` bytes, including literal pool at `0x002b2b2c..0x002b2b78`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_render_ui.cpp` (`AsdMdlManager_func_002b2928_Decompiled`)
- **Existing candidate check**: No prior `experiments/semantic_equivalence/*.cpp` matched `002b2928`.
- **Literal pool**:
  - `0x002b2b2c`: `0x00000458` (dead debug line arg)
  - `0x002b2b30`: `c:\SMT4\XRD686\AsdSDK\Source\Gfx\Model\AsdMdlManager.cpp` (dead debug file arg)
  - `0x002b2b6c`: `0.0f`
  - `0x002b2b70`: `0.5f`
  - `0x002b2b74`: `0x0000045e` (dead debug line arg)

## ABI & Signature
```cpp
extern "C" u32 h18_002b2928_candidate(AsdMdlManagerWork* manager); // r0 -> r0 (0 or 1)
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `AsdMdlTransform`: `+0x04 position[3]`, `+0x10 matrix[9]`, `+0x34 vector[3]`, size `0x40`.
  - `AsdMdlEntry`: `+0x00 buffer`, `+0x04 count`, `+0x14 max_xz`, `+0x18 max_y`, size `0x1C` (`+0x08..+0x13` untouched).
  - `AsdMdlSceneData`: `+0x18 node_root`.
  - `AsdMdlScene`: `+0x04 scene_data`, `+0x28 model_count`.
  - `AsdMdlManagerWork`: `+0x08 scene`, `+0x18 entries`.

## Semantics
1. Returns `0` if `manager == nullptr`, `manager->scene == nullptr`, `scene->scene_data == nullptr`, or signed `scene->model_count <= 0`.
2. Allocates `model_count * 0x1C` bytes via `AsdMem_Alloc(0x100, 0x100, 0, size, 1)` (`0x002c4b84`) into `manager->entries`.
3. For each `slot` in `0..model_count-1`:
   - Resolves `node_base = ResolveRelativeWord(node_root, 0x20)` and `resolved = node_base ? ResolveRelativeWord(node_base + slot * 0x10, 0x28) : nullptr`.
   - Reads signed `count = *(s32*)(resolved + 0xC4)`.
   - Allocates `count * 0x84` bytes via `0x002c4b84` into `entry->buffer` and stores `entry->count = count`.
   - Initializes `max_xz = 0.0f`, `max_y = 0.0f`.
   - For each `i` in `0..count-1`:
     - Calls `Mdl_GetNode(manager, slot, i)` (`0x00144c80`).
     - Resolves `transform = ResolveRelativeWord(node, 0x1C)`.
     - Copies `transform->matrix[9]` and `transform->vector[3]` to stack and calls `Mat3_TransformVec3(out, mat_copy, vec_copy)` (`0x002a8a58`).
     - Computes `x = out[0] * 0.5f + pos[0]`, `y = out[1] * 0.5f + pos[1]`, `z = out[2] * 0.5f + pos[2]`.
     - Updates `max_xz` if `x > max_xz` or `z > max_xz`, and `max_y` if `y > max_y` (ordered `>` matching `vcmpe.f32; vmrs; vmovgt.f32`, so NaN leaves maxima unchanged).
   - Stores `entry->max_xz` (`+0x14`) and `entry->max_y` (`+0x18`).
4. Returns `1`.

## Validation Results
- **Candidate compiled size**: `580` bytes (`.rodata`: `0` bytes; smaller than original `592` B)
- **Candidate SHA-256**: `fe7a57d8600aea6b774e20e06e21e6e697451accd2c05d4714c3663b102e5ad9`
- **Differential runner**: `python tools/h18_002b2928_experiment.py --output build/agent-work/h18-002b2928/self --overwrite` -> `passed: true` (`9/9` cases: 7 targeted + 2 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002b2928_experiment.py` -> `3 passed in 4.66s` (10 differential cases with `--seed 29 --cases 3`, overwrite guard, CLI `--help`).

## Negative Controls (`5/5` detected)
1. `wrong_entry_alloc_size` (`sizeof(AsdMdlEntry)` -> `0x18u`)
2. `wrong_buffer_stride` (`0x84u` -> `0x80u`)
3. `wrong_scale_factor` (`0.5f` -> `1.0f` on `out[0]`)
4. `swap_z_into_max_y` (`if (z > max_xz)` -> `if (z > max_y)`)
5. `wrong_zero_count_guard` (`model_count <= 0` -> `model_count < 0`)

## Limitations
- Extern callees (`0x002c4b84`, `0x00144c80`, `0x002a8a58`) are stubbed in Unicorn at their `code.bin` VAs with deterministic outputs and full argument tracing.
- Null `resolved`/`transform` pointers are not tested because the original dereferences `resolved+0xC4` and `transform` fields unconditionally.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
