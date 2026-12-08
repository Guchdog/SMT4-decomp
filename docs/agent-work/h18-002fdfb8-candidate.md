# H18 Candidate Report: `Npc2d_func_002fdfb8` (`0x002FDFB8`)

## Target & Artifacts
- **Original function**: `smt4::engine::Npc2d_func_002fdfb8(u32 row_index)` (`0x002FDFB8..0x002FE108`, 336 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_002fdfb8_candidate.cpp` (`extern "C" void* h18_002fdfb8_candidate(u32 row_index)`)
- **Compiled ARMv6K size**: 376 bytes `.text` + 10 bytes `.rodata` (`"EVE_2dTex"`)
- **Differential runner**: `tools/h18_002fdfb8_experiment.py`
- **Tests**: `tests/test_h18_002fdfb8_experiment.py`

## Semantics & Contract Notes
- Allocates `0x98`-byte `Npc2dSprite` via `AsdMem_Alloc(0x100, 0x100, 0, 0x98, 1)` (`0x002C4B84`) and zeroes it via `AsdMem_Zero(sprite, 0x98)` (`0x002C4B30`).
- Initializes VFP/scalar transform fields (`field_20 = 1.0f`, `field_24 = 1.0f`, `field_28 = 0.0f`), identifiers (`field_04 = 4`, `field_00 = 0`, `field_3c = 2`), and offsets (`field_14 = -8`, `field_10 = -0x38`).
- Queries `table = Tbb_GetGlobalSubTable(0x1A, 0)` (`0x002C0EC4`), `payload = Tbb_GetPayloadData(table)` (`0x002C0E9C`), calls `Tbb_GetRowCount(table)` (`0x002C0E4C`, return value unused), and sign-extends `s16` at `payload[(row_index - 1) * 2]` into `sprite->field_40`.
- Branches on `AsdScene_LoadMode()` (`0x002C1F28`):
  - Non-zero: sets `sprite->field_0c = 1`.
  - Zero: sets `sprite->field_0c = 0`, dereferences `g_CampMessageBundle` (`0x00433158`), and calls `AsdRow_Request(bundle, 2, field_40, 0x10000)` (`0x002AEB78`) if `AsdRow_Has(bundle, 2, field_40, 1)` (`0x002AEC20`) is non-zero, else `AsdRow_LoadNow(2, field_40)` (`0x002C5AB8`).
- Fixes the `#if 0` draft discrepancy noted in `docs/agent-work/h18-asd-frame-contract.md`: sets `sprite->field_18 = 0.33f` (`0x3EA8F5C3`) rather than `1.0f / 3.0f` (`0x3EAAAAAB`).
- Creates and returns `AsdUi_Create("EVE_2dTex", 2, 0, 0, 0x001DFB60, 0x002DB8C4, sprite)` (`0x002C5978`).

## Validation Results
- `python tools/h18_002fdfb8_experiment.py --overwrite`: **passed** (`376` B `.text`, `10` B `.rodata`, `8/8` scenarios across `load_mode_nonzero`, `load_mode_zero_row_has_true`, `load_mode_zero_row_has_false`, `boundary_max_s16`, and 4 randomized cases with `r0` return parity, bit-exact VFP float parity `0x3ea8f5c3`/`0x3f800000`/`0x00000000`, `s16` sign-extension parity, full `0x98`-byte `Npc2dSprite` memory parity, ordered callee trace parity including `"EVE_2dTex"`, and `r4..r11`/`sp`/`pc` ABI preservation).
- **Negative controls (4/4 detected)**:
  - `wrong_field_18_one_third` (`sprite->field_18 = 1.0f / 3.0f;`)
  - `wrong_row_key_unsigned` (`static_cast<u32>(static_cast<u16>(*row));`)
  - `wrong_load_mode_branch` (`if (AsdScene_LoadMode() == 0u)`)
  - `wrong_widget_cb0` (`0x001DFB64u` instead of `0x001DFB60u`)
- `pytest tests/test_h18_002fdfb8_experiment.py -v`: **3 passed**.

## Limitations
- All 10 ARM extern callees (`AsdMem_Alloc`, `AsdMem_Zero`, `Tbb_GetGlobalSubTable`, `Tbb_GetPayloadData`, `Tbb_GetRowCount`, `AsdScene_LoadMode`, `AsdRow_Has`, `AsdRow_Request`, `AsdRow_LoadNow`, `AsdUi_Create`) are stubbed at their `code.bin` VAs with deterministic behavior.
- `g_CampMessageBundle` (`0x00433158`) is initialized in the mapped image region with a synthetic bundle pointer (`0x20008000`).
