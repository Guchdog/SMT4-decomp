# `AsdGxRenderSystem_func_002bc570` (`0x002bc570`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002bc570..0x002bc744` (`468` bytes, including literal pool at `0x002bc734..0x002bc744`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_render_ui.cpp` (`AsdGxRenderSystem_func_002bc570_reference`)
- **Literal pool**:
  - `0x002bc734`: `0x000081a5` (`GL_DEPTH_COMPONENT16` pivot)
  - `0x002bc738`: `0x00000a5e` (dead debug line arg)
  - `0x002bc73c`: `0x00409984` (`c:\SMT4\XRD686\AsdSDK\Source\Sys\Gx\AsdGxRenderSystem.cpp`, dead debug file arg)
  - `0x002bc740`: `0x00000a5f` (dead debug line arg)

## ABI & Signature
```cpp
extern "C" void h18_002bc570_candidate(
    AsdGxLayerSet* target,       // r0 (size 0x3C)
    const AsdGxLayerDesc* layers,// r1 (2 x 0x18)
    u32 allocate                 // r2 (0 = skip alloc/gpu_address)
);
```
- ARMv6K hard-float AAPCS; preserves `r4..r11`, `d8..d9`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `AsdGxLayerDesc`: `+0x00 format`, `+0x04 width`, `+0x08 height`, `+0x0C memory_kind`, `+0x14 field_14`, size `0x18`.
  - `AsdGxBufferDesc`: `+0x00 format`, `+0x04 code`, `+0x08 data`, `+0x0C gpu_address`, `+0x10 stride`, `+0x14 aux`, size `0x18`.
  - `AsdGxLayerSet`: `+0x00 layers[2]`, `+0x30 field_30`, `+0x34 field_34`, `+0x38 field_38`, size `0x3C`.

## Semantics
Loops `i = 0..1` over `layers[i]` and fills `target->layers[i]`:
1. Classifies `source->format` with `pixels = width * height` (32-bit wrapping):
   - `0x81A5` (`GL_DEPTH_COMPONENT16`): `code=0, aux=0, stride=pixels << 1`
   - `0x8056` (`GL_RGBA4`): `code=4, aux=0, stride=pixels << 1`
   - `0x8057` (`GL_RGB5_A1`): `code=2, aux=0, stride=pixels << 1`
   - `0x8058` (`GL_RGBA8`): `code=0, aux=2, stride=pixels << 2`
   - `0x88F0` (`GL_DEPTH24_STENCIL8`): `code=3, aux=0, stride=pixels << 2`
   - `0x8D62` (`GL_RGB565`): `code=3, aux=0, stride=pixels << 1` (falls through to `0x002bc628`)
   - Default: `code=0, aux=0, stride=0`
2. Writes `dest->stride`, `dest->code`, `dest->format`, `dest->aux`.
3. If `allocate != 0`:
   - `memory_kind == 0x10000`: calls `0x002bf798(0x10000, 0x100, 0, stride, 0x40, 1)`
   - `memory_kind == 0x20000`: calls `0x002c54f0(0x20000, 0x100, 0, stride, 1)`
   - `memory_kind == 0x30000`: calls `0x002c54f0(0x30000, 0x100, 0, stride, 1)`
   - Otherwise: `data = nullptr` (no allocation call)
   - Stores `dest->data = data`, calls `0x002bc300(data)`, stores `dest->gpu_address`.
4. Stores `target->field_30 = source->width`, `target->field_34 = source->height`, `target->field_38 = source->field_14` on each iteration (leaving `layers[1]`'s values).

## Validation Results
- **Candidate compiled size**: `772` bytes (`.rodata`: `0` bytes)
- **Candidate SHA-256**: `601285ec8764ea16fd3c9ced608365c0d3c447707a5ccd666db362896b050135`
- **Differential runner**: `python tools/h18_002bc570_experiment.py --output build/agent-work/h18-002bc570/self --overwrite` -> `passed: true` (`8/8` cases: 6 targeted + 2 randomized; all `abi_ok`, `parity_ok`, `layout_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002bc570_experiment.py` -> `3 passed in 4.63s` (9 differential cases with `--seed 29 --cases 3`, overwrite guard, CLI `--help`).
- **Note**: Differential testing caught an initial mistake where `0x8D62` (`GL_RGB565`) was grouped with `<< 2` instead of `<< 1` (`0x002bc624` falls through to `0x002bc628`).

## Negative Controls (`5/5` detected)
1. `wrong_rgba8_shift` (`pixels << 2` -> `pixels << 1`)
2. `wrong_depth16_shift` (`pixels << 1` -> `pixels << 2`)
3. `wrong_vram_param4` (`0x40u` -> `0x20u`)
4. `missing_other_mem_branch` (`kMemKindOther` -> `0x99999u`)
5. `wrong_tail_field38` (`source->field_14` -> `source->field_10`)

## Limitations
- Extern callees (`0x002bf798`, `0x002c54f0`, `0x002bc300`) are stubbed in Unicorn at their `code.bin` VAs with deterministic return values and full argument tracing.
- Null `target` or `layers` pointers are not tested because the original dereferences both unconditionally.
- Candidate is standalone and not yet integrated into the game build or runtime-verified in Azahar.
