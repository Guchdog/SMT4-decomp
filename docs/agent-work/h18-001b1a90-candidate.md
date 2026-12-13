# `Ui_DebugStatsRender` (`0x001B1A90`) Semantic Candidate

## Summary

Reconstructed `Ui_DebugStatsRender(u8* work, void* display_ctx)` (`0x001B1A90..0x001B3B30`, 8352 B in `code.bin`, 1501 reachable ARM instructions) as standalone C++ in [`h18_001b1a90_candidate.cpp`](../../experiments/semantic_equivalence/h18_001b1a90_candidate.cpp).

## Recovered Contract

- **Entry Guards**:
  - Returns immediately when `(work->display_flags & 1) != 0` (`0x001B1AA0..0x001B1AA8`, correcting the inverted `#if 0` draft in `src/ui/debug_hud.cpp:2103`).
  - Returns immediately when `work->count == 0` (`+0x18`).
  - If `work->callback != nullptr` (`+0x24`) and `display_ctx != nullptr`, invokes `callback(work->cb_arg_ptr ? *work->cb_arg_ptr : 0)` via `blx`.
  - Returns immediately when `(work->display_flags & 0x80) != 0` (`0x001B1AD8..0x001B1AE0`).
- **Layout & Debug Text State (`0x004724C8`)**:
  - Updates `g_debug_text_x` (`0x004724D4`), `g_debug_text_y` (`0x004724D8`), and `g_debug_text_color` (`0x004724DC`).
  - Draws title box (`0x002829F0(x, y, 0x96, 0x0E)`) if `work->title != nullptr`, and item list box (`0x002829F0(x, y, 0x96, 4 + count * 10)`) if `(display_flags & 4) == 0`.
  - Note: the original binary has `mov r0, r0` NOPs where retail stripped the final text-draw calls; `0x002BE7FC` (Thumb `UiText_Format`) is still called to format into the local stack buffer.
- **63-Case Item Switch (`0x00..0x3E`)**:
  - Formats signed/unsigned integers (`0x01..0x07`, `0x2C`) via `0x002C615C` (`__aeabi_idiv`) / `0x002C6C10` (`__aeabi_uidiv`), floats (`0x08`, `0x23`, `0x2B`), bitflags/booleans (`0x09..0x11`), RGBA color preview (`0x12..0x16` calling `0x00282944`), separator line node allocation (`0x18` calling `0x002C34A4` and linking into `0x004EA7D4` / `0x004EA7E8`), submenu indicators (`0x1A..0x1F` checking `0x00FFFFFF` and `0x00FFFFFE`), and render/effect/battle enum formatters (`0x17`, `0x20..0x3E`).

## Verification

- Runner: [`h18_001b1a90_experiment.py`](../../tools/h18_001b1a90_experiment.py)
- Pytest: [`test_h18_001b1a90_experiment.py`](../../tests/test_h18_001b1a90_experiment.py)
- All 7 Unicorn ARMv6K differential cases (`seed=18`, `cases=2`, plus `seed=29`, `cases=2` in pytest) and all 5 compiled negative-control mutants pass.
