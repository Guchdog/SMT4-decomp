# H18 Candidate Report: `FrameTex_func_00280d30` (`0x00280d30`)

## Target & Artifacts
- **Original function**: `FrameTex_func_00280d30(u32 alternate)` (`0x00280d30..0x00280f3c`, 524 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_00280d30_candidate.cpp` (`extern "C" void h18_00280d30_candidate(u32 alternate)`)
- **Compiled ARMv6K size**: 496 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_00280d30_experiment.py`
- **Tests**: `tests/test_h18_00280d30_experiment.py`

## Semantics & Contract Notes
- Reads `scene = *(FrameTexScene**)0x0043E278` (`g_FrameTex`).
- Calls `AsdTexture_func_002bd940(0)` (`0x002BD940`) first; if `scene->field_fdc != nullptr`, returns immediately (discarding that allocated texture, matching the original binary).
- Initializes the primary `AsdTexture` (`512x400`, `data_size = 0x64000`, `format2 = 0x8D62`, `param = 0x1403`, `gpu_format = 3`, `field_10 = 0`):
  - `alternate != 0`: sets `scene->field_fe0 = 0`, allocates `0x64000` bytes from pool `0x30000` via `AsdMem_AllocAlign` (`0x002C54F0`), stores `AsdGpu_Address(data)` (`0x002BC300`), and assigns `scene->field_fdc`.
  - `alternate == 0`: sets `scene->field_fe0 = 1`, allocates `0x64000` bytes from pool `0x20000` into `scene->field_fdc`, and allocates two helper textures (`256x256` / `0x20000` -> `scene->field_fe4`, `128x128` / `0x8000` -> `scene->field_fe8`), both using pool `0x20000`.
- Clears `scene->field_fd8`, `scene->field_e96`, and `scene->field_e95` to `0` on both paths.

## Validation Results
- `python tools/h18_00280d30_experiment.py --overwrite`: **passed** (`496` B `.text`, `0` B `.rodata`, `9/9` differential cases across `alternate=0` fresh, `alternate=1` fresh, `alternate=0xFFFFFFFF` fresh, `alternate=0`/`1` already-initialized early return, and 4 randomized cases with full callee trace parity, `FrameTexScene` `0xFEC`-byte memory parity, `AsdTexture` `0x48`-byte memory parity, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_early_return_skip_ctor` (checks `field_fdc != nullptr` before calling `AsdTexture_func_002bd940(0)`)
  - `wrong_alternate_pool` (`0x20000u` instead of `0x30000u` on `alternate != 0`)
  - `wrong_fe0_flag` (`0u` instead of `1u` on `alternate == 0`)
  - `wrong_missing_clear_fd8` (omits `scene->field_fd8 = 0u`)
- `python -m pytest -q tests/test_h18_00280d30_experiment.py`: **3 passed**.

## Limitations
- Extern callees `AsdTexture_func_002bd940` (`0x002BD940`), `AsdMem_AllocAlign` (`0x002C54F0`), and `AsdGpu_Address` (`0x002BC300`) are stubbed at their `code.bin` VAs.
