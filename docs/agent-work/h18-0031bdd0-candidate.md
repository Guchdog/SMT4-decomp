# H18 `Npc2d_func_0031bdd0` Candidate (`0x0031bdd0..0x0031bfcc`)

## Summary

- **Target:** `Npc2d_func_0031bdd0` (`0x0031bdd0..0x0031bfcc`, 508 B original, 10 callees).
- **Candidate:** `h18_0031bdd0_candidate` in `experiments/semantic_equivalence/h18_0031bdd0_candidate.cpp` (488 B `.text` + 10 B `.rodata` `"EVE_2dTex"`).
- **Contract:** `docs/agent-work/h18-asd-frame-contract.md`.
- **Pinned Global:** `g_CampMessageBundle` at `0x00433158`.

## Implemented Behavior

1. If `Flag_CheckEventBit(0x522)` returns non-zero, looks up `AsdTable_FindNpcRow(id)` and `AsdTable_GetRowEntry(row, arg2)`, returning `nullptr` if the entry is null.
2. Allocates and zeroes a `0x98`-byte `Npc2dSprite` via `AsdMem_Alloc(0x100, 0x100, 0, 0x98, 1)` and `AsdMem_Zero(sprite, 0x98)`.
3. Initializes default transform/metadata fields (`field_20 = 1.0f`, `field_24 = 1.0f`, `field_28 = 0.0f`, `field_44 = -1`, `field_00 = id`, `field_04 = 0x41`, `field_50 = arg2`, `field_3c = 3`), resolves `field_54 = AsdTable_FindNpcRow(id)` and `field_40 = *(const u16*)AsdTable_GetRowEntry(field_54, field_50)`.
4. Applies `variant` switch (`0`: `-0x14`, `-48.0f`, `3`; `1`: `0xA0`, `48.0f`, `4`; `2`: `0x48`, `0.25f` alpha, `0.0f`, `0.0f`, `5`; `default`: leaves zeroed defaults).
5. Runs `LoadRowKey(sprite)`: sets `field_0c = 1` when `AsdScene_LoadMode() != 0`, otherwise clears `field_0c = 0` and either calls `AsdRow_Request(bundle, 3, field_40, 0x10000)` if `AsdRow_Has(bundle, 3, field_40, 1) != 0` or `AsdRow_LoadNow(3, field_40)`.
6. Sets `field_18 = 0.3f` and returns `AsdUi_Create("EVE_2dTex", 2, 0, 0, 0x001DFB60, 0x002DB8C4, sprite)` (resolved to `AsdTask_CreateCalc` at `0x002C5978`).

## Verification

- **Runner:** `tools/h18_0031bdd0_experiment.py` (offline Unicorn ARMv6K / `UC_CPU_ARM_11MPCORE` differential runner against pinned `0x0031bdd0..0x0031bfcc` in `extracted/exefs/code.bin`).
- **Cases:** 5 targeted scenarios (`event_bit_missing_row_returns_null`, `event_bit_present_row_variant0_request`, `variant1_load_mode_nonzero`, `variant2_load_now`, `variant_default_out_of_range`) plus 4 seeded random scenarios (9 total), verifying `r0` return parity, `0x98`-byte `Npc2dSprite` memory parity, ordered callee argument/return trace parity, and AAPCS `r4..r11`/`sp` preservation.
- **Negative Controls (3 compiled mutants, all detected):**
  - `wrong_event_bit_id` (`0x522` -> `0x523`)
  - `wrong_variant2_alpha` (`0.25f` -> `0.5f`)
  - `wrong_final_scale` (`0.3f` -> `0.33f`)
- **Tests:** `tests/test_h18_0031bdd0_experiment.py` (3 pytest tests: differential + negative controls, overwrite guard, CLI `--help`).
