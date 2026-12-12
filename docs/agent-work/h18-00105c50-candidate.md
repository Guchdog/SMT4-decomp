# H18 Candidate Report: `AsdCamera_func_00105c50` (`0x00105c50`)

## Target & Artifacts
- **Original function**: `AsdCamera_func_00105c50(void* arg0)` (`0x00105c50..0x00105da4`, 340 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_00105c50_candidate.cpp` (`extern "C" void* h18_00105c50_candidate(void* arg0)`)
- **Compiled ARMv6K size**: 376 bytes `.text` + 15 bytes `.rodata` (`"CamManagerProc\0"`)
- **Differential runner**: `tools/h18_00105c50_experiment.py`
- **Tests**: `tests/test_h18_00105c50_experiment.py`

## Semantics & Contract Notes
- Allocates `0xA98` bytes for `AsdCamera` via `AsdMem_Alloc(0x100u, 0x100u, 0u, sizeof(AsdCamera), 1u)` (`0x002C4B84`), zeroes it via `AsdMem_Zero(cam, sizeof(AsdCamera))` (`0x002C4B30`), and stores `cam` in `g_AsdCameraManager.camera` (`0x0044EA58 + 0x04`).
- Initializes `cam->projection_data[0]` (`+0x88`) and `cam->projection_data[1]` (`+0x590`), each `0x508` bytes:
  - `AsdCamera_InitProjection(proj, 1u)` (`0x002C2210`)
  - `AsdCamera_LookAt(proj, defaults->eye, defaults->target, defaults->up)` (`0x002C20A8`, reading `0x004D4924`, `0x004D4930`, `0x004D493C`)
  - `AsdCamera_SetPerspective(proj, 1u, 30.0f, 20.0f, 25600.0f, aspect)` (`0x002C1FFC`, `aapcs-vfp` hard-FP), with aspect `5.0f / 3.0f` (`0x3FD55555`) for projection 0 and `4.0f / 3.0f` (`0x3FAAAAAB`) for projection 1.
- Stores `&cam->projection_data[0]` and `&cam->projection_data[1]` into `cam->projections[0..1]` (`+0x80`, `+0x84`).
- Calls `AsdProcess_CreateSimple("CamManagerProc", arg0, 0u, 0u, 0x0010E508u, 0x0010E9CCu, mgr->camera)` (`0x002C5978`), stores the returned handle in `g_AsdCameraManager.proc` (`0x0044EA58 + 0x00`), and returns it in `r0`.
- Unused diagnostic literals (`c:\SMT4\XRD686\AsdSDK\Source\Gfx\Camera\AsdCamera.cpp` / `0x27b`) in the ROM's literal pool are overwritten before `AsdMem_Alloc` and omitted from the C++ candidate.

## Validation Results
- `python tools/h18_00105c50_experiment.py --output build/agent-work/h18-00105c50/self --overwrite`: **passed** (`376` B `.text`, `15` B `.rodata`, `5/5` scenarios across `arg0_3_default`, `arg0_0_dirty_mgr`, `arg0_ff_sentinel`, `random_0`, `random_1` with full `0x08`-byte `g_AsdCameraManager` memory, `0xA98`-byte `AsdCamera` memory, projection pointer layout at `+0x80/+0x84`, ordered 9-call callee trace including `aapcs-vfp` `s0..s3` bit-patterns and `"CamManagerProc"` string check, return value `r0`, and `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity).
- **Negative controls (5/5 detected)**:
  - `wrong_alloc_size` (`sizeof(AsdCamera)` changed to `sizeof(AsdCamera) - 4u`)
  - `wrong_aspect_ratio_0` (`5.0f / 3.0f` changed to `4.0f / 3.0f` on projection 0)
  - `wrong_aspect_ratio_1` (`4.0f / 3.0f` changed to `5.0f / 3.0f` on projection 1)
  - `wrong_proc_name` (`"CamManagerProc"` changed to `"CamManagerXroc"`)
  - `wrong_projection_ptr_1` (`cam->projections[1] = &cam->projection_data[1]` changed to `&cam->projection_data[0]`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_00105c50_experiment.py`: **3 passed in 5.14s**.

## Limitations
- All six extern callees (`AsdMem_Alloc` at `0x002C4B84`, `AsdMem_Zero` at `0x002C4B30`, `AsdCamera_InitProjection` at `0x002C2210`, `AsdCamera_LookAt` at `0x002C20A8`, `AsdCamera_SetPerspective` at `0x002C1FFC`, and `AsdProcess_CreateSimple` at `0x002C5978`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/VFP/string tracing.
