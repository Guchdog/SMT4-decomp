# `effParticle_func_002e7c30` (`0x002e7c30`) Semantic Candidate

## Target Bounds & Ground Truth
- **Address**: `0x002e7c30..0x002e7e94` (`612` bytes, including jump table at `0x002e7c50..0x002e7c78` and literal pool at `0x002e7e5c..0x002e7e94`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Source context**: `src/engine/asd_effect2.cpp` (`effParticle_func_002e7c30_reference`)
- **Existing candidate check**: No prior `experiments/semantic_equivalence/h18_*.cpp` or `tools/h18_*.py` covered `0x002e7c30..0x002e7e94`.
- **Literal pool**:
  - `0x002e7e5c`: `c:\SMT4\XRD686\AsdSDK\Source\Gfx\Effect\effParticle.cpp` (dead debug file arg for `0x002c34a4`, lines `0x13c` and `0x15c`)

## ABI & Signature
```cpp
extern "C" void h18_002e7c30_candidate(EffParticle* dest, const EffParticle* source); // (r0, r1) -> void
```
- ARMv6K AAPCS; preserves `r4..r11`, `d8..d11`, `sp`, and returns to `lr`.
- Layout `static_assert`s enforce:
  - `EffParticleBehavior`: `+0x08 element_count`.
  - `EffParticle`: `+0x0C type` (`u16`), `+0x34 particles`, `+0x38 particle_alloc`, `+0x3C parts`, `+0x40 part_alloc`, `+0x44 p2a`, `+0x48 tlp`, `+0x4C behavior`, `+0x54 width`, `+0x58 height`, size `0x5C`.

## Semantics
Switches on `source->type` (`ldrh r0, [r1, #0xc]`):
- **Cases `1`, `4`, `9`**: copies `width` (`+0x54`) and `height` (`+0x58`) from `source` to `dest`.
- **Case `2`**: if `dest->p2a != nullptr`, calls `Ui_FreeP2A(dest->p2a)` (`0x00257390`); then sets `dest->p2a = EffP2A_Clone(source->p2a)` (`0x0025722C`).
- **Case `5`**:
  - Reads `element_count = source->behavior->element_count` (`+0x4C -> +0x08`). Returns early (without updating `dest->type`) if `element_count == 0`.
  - If `dest->particle_alloc != nullptr`, calls `EffParticle_DestroyElem5(dest->particles[i])` (`0x002C24E4`) for `0..element_count-1`, frees `dest->particle_alloc` via `AsdMem_Free` (`0x002C4360`), and zeroes `dest->particles` and `dest->particle_alloc`.
  - Computes `bytes = element_count * 4`. Returns early (without updating `dest->type`) if `bytes == 0` (matches `lsls r5, r7, #2; beq 0x2e7e54` — note that the existing `_reference` comment/code in `src/engine/asd_effect2.cpp` erroneously had `break` here instead of `return`).
  - Allocates `array = AsdMem_AllocEffect(0x10000, 0x100, 0, bytes, 0x10, 1)` (`0x002C34A4`), stores `array` into both `dest->particle_alloc` (`+0x38`) and `dest->particles` (`+0x34`).
  - For `0..element_count-1`, clones `source->particles[0]` (always index `0`, matching `0x002E7D4C..0x002E7D50`) via `EffParts_CloneElem5` (`0x0024FDA4`) into `dest->particles[i]`.
- **Case `6`**: same structure as case `5` using `parts`/`part_alloc` (`+0x3C`/`+0x40`), `EffParticle_DestroyElem6` (`0x002C2430`), and `EffParts_CloneElem6` (`0x002490E0`).
- **Case `7`**: if `dest->tlp != nullptr`, calls `Engine_FreeTlp(dest->tlp)` (`0x0025733C`); then sets `dest->tlp = Engine_CloneTlp(source->tlp)` (`0x0025721C`).
- **Cases `0`, `3`, `8`, and default (`>= 10`)**: no sub-resource work.
- **Common epilogue**: copies `dest->type = source->type` (`+0x0C`) unless an early return occurred in case `5` or `6`.

## Validation Results
- **Candidate compiled size**: `584` bytes (`.rodata`: `0` bytes; smaller than original `612` B)
- **Candidate SHA-256**: `d8c7bf623cf3903e4bc165ec059b7ad5c5fb79abea1a55f813a91c26cc86aaca`
- **Differential runner**: `python tools/h18_002e7c30_experiment.py --output build/agent-work/h18-002e7c30/self --overwrite` -> `passed: true` (`22/22` cases: 18 targeted + 4 randomized; all `abi_ok`, `parity_ok`).
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_002e7c30_experiment.py` -> `3 passed in 5.65s` (22 differential cases with `--seed 29 --cases 4`, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_elem_alloc_align` (`0x10u` -> `0x08u` in case 5 `AsdMem_AllocEffect`)
2. `wrong_case5_clone_source_index` (`source->particles[0]` -> `source->particles[i]`)
3. `skip_case2_free` (`if (dest->p2a != nullptr)` -> `if (false && dest->p2a != nullptr)`)
4. `omit_type_store` (omitted `dest->type = source->type;`)
5. `wrong_case6_free_fn` (`EffParticle_DestroyElem6` -> `EffParticle_DestroyElem5`)
6. `wrong_case5_zero_count_no_return` (`return;` -> `break;` on `element_count == 0u` in case 5)

## Limitations
- All 10 extern callees (`0x00257390`, `0x0025722C`, `0x002C24E4`, `0x0024FDA4`, `0x002C2430`, `0x002490E0`, `0x002C4360`, `0x002C34A4`, `0x0025733C`, `0x0025721C`) are stubbed in Unicorn at their `code.bin` VAs with deterministic outputs and full argument tracing.
- Null `dest`/`source`/`behavior` pointers are not tested because the original dereferences them unconditionally.
- The 32-bit overflow guard (`element_count * 4 == 0`, e.g. `0x40000000`) is verified by source inspection to return early matching `0x002E7D04..0x002E7D08` and `0x002E7DC4..0x002E7DC8`, but is not executed with a 4GB loop in Unicorn.
- Candidate is standalone and not yet integrated into the full build or runtime-verified in Azahar.
