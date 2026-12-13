# H18 Candidate: `Map_Field3DManager` (`0x00208CE8`)

## Scope and Artifacts

- **Target:** `Map_Field3DManager` (`0x00208CE8..0x0020CE84`, `16796` bytes) in `src/engine/map_field.cpp`.
- **Candidate:** `experiments/semantic_equivalence/h18_00208ce8_candidate.cpp` (`h18_00208ce8_candidate`, `15912` bytes compiled ARMv6K, `0` bytes `.rodata`).
- **Differential runner:** `tools/h18_00208ce8_experiment.py`.
- **Tests:** `tests/test_h18_00208ce8_experiment.py`.

## Recovered Contract & Behavior

- **ABI:** `void Map_Field3DManager(void)` (0 arguments, `void` return; preserves `r4..r11` and `d8..d12`).
- **Globals:**
  - `0x00447600` (`g_MapEnemyWork` pointer)
  - `0x00447E88` (view/player object pointer; `+0x1C` is `Vec3f` player position, `+0x180` is visibility/stealth byte)
  - `0x0049F91C`, `0x0049FB1C` (field state structs)
  - `0x00448CA8` (16-byte stride spawn parameter table)
  - `0x00447620` (enemy spawn map byte array)
- **Control Flow:**
  1. Calls `UiEngine_GetContext()` (`0x002C2B1C`) twice; clears bit `0x10` in 16 dispatch records at `+0xF20` (stride `0x14`) on the second context while retaining the first context for dispatch flag checks (`0x20`).
  2. Decrements `g_MapEnemyWork->field_3040` if `> 0`.
  3. Iterates `i = 0..31` over `g_MapEnemyWork->entries[i]` (`+0x34 + i * 0x180`), dispatching `entry->field_84` (`0..25`) across all 26 states (`0..0x19`). Case `21` (`0x15`) returns early from `Map_Field3DManager` when `engine_func_002DFAD4(entry) == 0` on its first tick, skipping the rest of the loop and the post-loop distance pass.
  4. Post-loop pass (`i = 0..31`): updates `entry->field_3C` (`f32`) with `engine_func_00287D54(player_pos, entry->pos)` for all active entries.

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_00208ce8_experiment.py`: 3 passed.
- `python tools/h18_00208ce8_experiment.py --output build/agent-work/h18-00208ce8/self --overwrite`: `passed: true` across 7 differential cases (all 26 switch states + case 21 early return + 2 randomized cases) and 5 compiled negative-control mutants.
- **Limitations:** All 31 external ARM callees are stubbed at their pinned `code.bin` VAs with deterministic memory/return effects and full argument/VFP tracing; single caller at `0x001D30CC` was not executed.
