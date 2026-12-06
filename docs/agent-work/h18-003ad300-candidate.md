# H18 experimental reconstruction: `bibleLegionDraw_func_003ad300` (`0x003AD300`)

## Recovered behavior

`bibleLegionDraw_func_003ad300` (`0x003AD300..0x003AD554`, 596 B) initializes `g_BibleLegionDrawManager` (`0x0043D9E0`) and its `0x474`-byte `BibleLegionDrawWork` workspace:

1. Reads signed `s8` `mgr->draw_ref_count` (`+0x00`). If `> 0`, increments `draw_ref_count` as an unsigned byte (`u8 + 1` -> `s8`) and returns immediately with zero callee invocations.
2. Otherwise (`draw_ref_count <= 0`), if `mgr->work` (`+0x04`) is `nullptr`, allocates `0x474` bytes via `AsdMem_Alloc(0x100, 0x100, 0, 0x474, 1)`, stores the pointer in `mgr->work`, initializes scalar/float fields (`field_008/010/018 = -1`, `field_274 = 0.0f`, `field_278 = 0.0f`, `field_27c = 1.0f`, `field_280 = -3.0f`, `field_288/28a = Random_Range(0xC8) + 0x64`), clears `block_290` (`0x1E0` bytes via `AsdMem_Zero`), and clears `field_470`.
3. Creates `work->calc_task` via `AsdTask_CreateCalc("LegionDrawUp CALC", 2, 0, 0, 0x003AC6A0, 0, 0)`.
4. Initializes `work->text_block` (`+0x20`) via `UiSpriteGroup_Init` and `UiSpriteGroup_BindTable(..., 0x00402414, 0x24, 0x00402438, 0x18, 0, 0, 0, 0, 0x00402450, 0x70)`.
5. Loops `i = 0..1`, initializing four `0x8C`-byte sprite nodes (`+0x40`, `+0x158`, `+0xCC`, `+0x1E4`) via `camp_func_002bdb2c(..., 0x23, 0, work->text_block, 1.0f, 0x15)` and `battle_func_002af854(..., 0/1, 0)`.
6. Increments `mgr->draw_ref_count` (`u8 + 1` -> `s8`).

## Offline evidence

- **Candidate**: `experiments/semantic_equivalence/h18_003ad300_candidate.cpp` (`h18_003ad300_candidate`, compiled ARMv6K size: `568` B, `.rodata` size: `18` B).
- **Differential runner**: `tools/h18_003ad300_experiment.py` compiles the candidate with `clang++` (`armv6k-none-eabihf`, `-mcpu=mpcore`, `-mfpu=vfpv2`, `-mfloat-abi=hard`, `-Oz`), resolves relocations for `g_BibleLegionDrawManager`, `.rodata` string literal `"LegionDrawUp CALC"`, and the 8 stubbed extern callees, and executes both the pinned `0x003AD300..0x003AD554` bytes and the injected candidate in Unicorn (`UC_CPU_ARM_11MPCORE` with VFP enabled).
- **Cases (6/6 passed)**:
  - `refcount_0_work_null` (15 callee trace entries, full `0x474`-byte `work` parity, `draw_ref_count` `0 -> 1`)
  - `refcount_neg1_work_null` (15 callee trace entries, signed `<= 0` branch, `draw_ref_count` `-1 -> 0`)
  - `refcount_0_work_nonnull` (11 callee trace entries, skips `AsdMem_Alloc`/`Random_Range`/`AsdMem_Zero`, preserves untouched sentinel bytes in pre-existing `work`)
  - `refcount_1_early_return` (0 callee trace entries, `draw_ref_count` `1 -> 2`)
  - `refcount_5_early_return` (0 callee trace entries, `draw_ref_count` `5 -> 6`)
  - `refcount_127_wrap` (0 callee trace entries, `draw_ref_count` `127 -> -128`)
- **ABI**: `r4..r11`, `d8`, `sp`, and return `pc` preserved across all 6 cases.
- **Negative controls (3/3 detected)**: `mutant_invert_refcount_gate`, `mutant_wrong_random_offset`, and `mutant_wrong_sprite_loop_count`.
- **Pytest**: `pytest tests/test_h18_003ad300_experiment.py -v` -> `2 passed`.

## Limitations

- All 8 extern callees (`AsdMem_Alloc`, `Random_Range`, `AsdMem_Zero`, `AsdTask_CreateCalc`, `UiSpriteGroup_Init`, `UiSpriteGroup_BindTable`, `camp_func_002bdb2c`, `battle_func_002af854`) are deterministic Unicorn stubs; their internal implementations and task callback `0x003AC6A0` are not executed.
- Production `src/camp/unite_extras.cpp`, `include/`, `config/functions.csv`, and `config/agent-workflows/h18.json` were not modified.
