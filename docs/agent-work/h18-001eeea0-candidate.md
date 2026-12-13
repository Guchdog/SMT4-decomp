# `Ui_MikadoCastleScene` (`0x001EEEA0`) Semantic Candidate

## Overview

- **Target**: `Ui_MikadoCastleScene` (`[0x001EEEA0, 0x001F0454)`, 5556 bytes in `code.bin` at `0x0EEEA0`).
- **Candidate**: `experiments/semantic_equivalence/h18_001eeea0_candidate.cpp`
- **Runner**: `tools/h18_001eeea0_experiment.py`
- **Tests**: `tests/test_h18_001eeea0_experiment.py`

## ABI & Signature

The header/source declaration in `src/ui/mikado_ui.cpp` currently takes 2 arguments, whereas the pinned binary takes **3 arguments**:

```cpp
extern "C" void Ui_MikadoCastleScene(void* arg0, void* arg1, s32 flag);
```

- `arg0` (`r0`): passed directly to `func_00262a44(arg0)` to resolve the `work` pointer; also used as signed `base_x` screen offset (`[sp, #0xB0]`) throughout layout/sprite/text calls and passed as `(cursor, base_x, base_x)` to `camp_func_00290c38` at the epilogue.
- `arg1` (`r1`): signed `base_y` screen offset (`[sp, #0xB4]`).
- `flag` (`r2`): non-zero enables the selected-row detail pane (`0x001EF8F4..0x001F03BC`); zero skips straight to `camp_func_00290c38` (`0x001F03C0..0x001F0440`).

## Reconstructed Behavior

1. **Early Return**: Calls `func_00262a44(arg0)`. If null, returns immediately.
2. **Header & Frame**: Draws base frame sprites (`0x002BF558` sprite `3`, `0x002BF460` sprites `0x10E..0x111`, `0x4F`), resolves the top item `(work_entry64 >> 34) & 0x7FFF` via `camp_func_002b9364`, checks `top_item[3] > camp_func_0029e080()` / `camp_func_002b0824` / `work[0x6CE0] == 0` for title/requirement colors, and draws title (`0x4D`), description (`0x4E`), and requirement count (`0x51`).
3. **Left-Pane Pulse (`work[0x6CE0] == 0`)**: Computes signed `(timer / 4) % 3` from `work + 0x3FC` for sprite `0x1E9`, sets alpha from `work + 0x44`, updates `RenderStateSlot` at `*(0x0044EA00) + 0x12AC` via `battle_func_002c5fa4(6, 1, 0)` / `(6, 7, 0)` (invoking `slot->callback` when dirty or changed), and draws overlay `0x1EA`.
4. **Row List Loop**: Iterates `0 .. camp_func_0029d8e4(work + 0x6C7C) - 1`, drawing two item cards per row (`0x11A` with `raw0 & 0x7FFF`, layers `0x79`/`0x7E`, `type = (raw0 >> 30) == 3`; `0x11B` with `(raw0 >> 15) & 0x7FFF`, layers `0x6F`/`0x74`, `type = (raw1 & 3) == 3`) and the price (`0x123`, `0xDC0F14FF` if `money < price` else `0xFF`).
5. **Detail Pane (`flag != 0`)**: Draws selection frame (`0x12A..0x12D`), kind-dependent sprite (`0x130` for `kind in {1, 2, 6}`, else `0x12F`), clips via `func_0029a418` with `RenderStateSlot` `+0x130C` (`3` -> `0`), animates `0x131` with `ui_func_002bef7c`/`shop_func_002bef70`, draws both detail item cards (`0x13B` with `raw0 & 0x7FFF` and layers `0x83`/`0x88`; `0x13C` with `(raw0 >> 15) & 0x7FFF` and layers `0x6A`/`0x6F`) with `0x58`/`0x59` pulse highlight when `work[0x6CE0]` is `1` or `2`, and draws selected price (`0x144`, `0xDC0F14FF` if `money < sel_price` else `0xFFFFFFFF`).
6. **Footer**: Calls `camp_func_00290c38(work + 0x6C7C, base_x, base_x)`.

## Verification

- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_001eeea0_experiment.py`
- **Differential Runner**: `python tools/h18_001eeea0_experiment.py --output build/agent-work/h18-001eeea0/self --overwrite`
  - 7 Unicorn ARMv6K differential cases (5 fixed edge/branch cases + 2 seeded random cases): all pass with full register, VFP `d8`/`s0..s4`, stack, callee trace (including Thumb `0x002BE7FC` and `RenderStateSlot` callbacks), and memory parity.
  - 5 compiled negative-control mutants (`wrong_flag_inverted`, `wrong_top_entry_shift`, `wrong_sel_price_color`, `wrong_detail_bg_layer`, `wrong_anim_div`): all 5 detected.
