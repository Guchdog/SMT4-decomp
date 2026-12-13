# `Ui_ShopInventoryCatalog` (`0x003b35a8`) Semantic Candidate

## Overview

- **Target:** `Ui_ShopInventoryCatalog` (`0x003b35a8`–`0x003b4bc0`, `5656` bytes in `extracted/exefs/code.bin`)
- **Pinned `code.bin` SHA-256:** `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`
- **Signature (3 arguments):** `s32 h18_003b35a8_candidate(void* work_raw, s32 y_offset, s32 param2)`
  - Fixes the 2-argument placeholder stub in `src/shop/shop_catalog.cpp` per `docs/agent-work/h18-shop-contract.md`.
  - `pcs("aapcs")` at the function boundary; uses VFP (`d8`–`d10` callee-saved) and `aapcs-vfp` callees internally.
  - Note: `Result_DrawUp` (`0x001a1894`) ignores `r0`; the original binary only executes `mov r0, #0` when `drawn_items > 0` and the `0x44ea00` render-state callback fires, leaving scratch `r0` on early/skip exits.

## Implemented Behavior

1. **Header & Mode Sprites:** Computes screen X base from `ui_func_002ba46c(*g_render_state, 0.32f) + y_offset`, draws base sprite `0` and mode-specific sprites (`mode == 0, 1, 2` at `work + 0x3560`), and updates render-state slot `+0x12AC` via `battle_func_002c5fa4(6, 1, 0)`.
2. **Party Slot Setup & Frames:** Iterates 4 slots (`i = 0..3`, MC at `i == 0` and party members at `party + 0x9108..0x910A`), selects `0.31f` vs `0.30f` X offset based on `work + 0xD49A` / `work + 0xD530`, draws slot background (`7`) and overlays (`8`, `9`), and updates render-state slot `+0x12AC` via `battle_func_002c5fa4(6, 7, 0)`.
3. **Portraits, Skill Badges & Cycle Timer:** Resolves active skill bitmasks (`mc + 0x72` or `unit + 0x44`), updates highlight color (`ui_func_002b0788` / `ui_func_002be4dc`), renders portraits (`camp_func_0031ed1c`), renders up to 6 skill badges (`0x288aac` / `0x2889f8`), and advances the `0x30`-frame skill-cycle timer at `work + 0xD560 + i * 4` using `ui_func_002c615c` remainder into `work + 0xD570 + i * 4`.
4. **Unit Names, Levels, NEXT EXP & Gauges:** Renders centered names (`ui_func_002be77c`), LV/EXP bar frames, level numbers (`work + 0xD49A`), remaining EXP (`func_002961cc` / `func_00295f04` minus `*(u64*)(work + 0xD3A0 + slot * 8) >> 12`), EXP bar fill (`ui_func_002b0908`) or LEVEL UP flash (`work + 0xD4FE`, `work + 0xD4CC`), skill-gain animations (`work + 0x35B4`), and level-up banner sprites (`0x1B`, `0x1C`).
5. **Item Drops:** For `work + 0x352C >= 3` (respecting `work + 0x3544` when `== 3`), renders up to 6 item drop cards (`work + 0x3618`, `work + 0x3630`, `work + 0x2D84`), optional blink overlays (`0x3F`, `0x40`) for non-key items (`func_0025b920 == 0 && *(s16*)(work + 0x31B6 + d * 0x8C) >= 0xE`), and the secondary drop animation pass (`script_vm_func_002b2808`, `ui_func_002b9708`).

## Deliverables

- `experiments/semantic_equivalence/h18_003b35a8_candidate.cpp`
- `tools/h18_003b35a8_experiment.py`
- `tests/test_h18_003b35a8_experiment.py`
- `docs/agent-work/h18-003b35a8-candidate.md`

## Verification

- `python tools/h18_003b35a8_experiment.py --output build/agent-work/h18-003b35a8/self --overwrite`: passed (`candidate_size_bytes: 9776`, `rodata_size_bytes: 10`, 6/6 direct cases + 5/5 negative-control mutants detected).
- `python -m pytest -p no:faulthandler -q tests/test_h18_003b35a8_experiment.py`: 3 passed.
