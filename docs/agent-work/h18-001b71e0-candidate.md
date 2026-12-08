# H18 `btlUI_DrawUp` Compound Span (`0x001B71E0..0x001B7E78`) Candidate Report

## 1. Overview & Split Functions

- **Source:** `experiments/semantic_equivalence/h18_001b71e0_candidate.cpp`
- **Runner:** `tools/h18_001b71e0_experiment.py`
- **Tests:** `tests/test_h18_001b71e0_experiment.py`
- **Pinned Reference:** `extracted/exefs/code.bin` (`.text` base `0x00100000`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)

| Candidate Symbol | Original Function | Address Range | Orig Size | Compiled Size |
| --- | --- | --- | --- | --- |
| `h18_001b71e0_candidate` | `btlUI_DrawUp` | `0x001B71E0..0x001B790C` | 1836 B | 2092 B |
| `h18_001b790c_candidate` | `btlUnit_Calc` | `0x001B790C..0x001B7E78` | 1388 B | 1520 B |

## 2. Contract & Disassembly Findings

1. **`h18_001b71e0_candidate` (`btlUI_DrawUp`):**
   - Checks `g_BtlUIManager.buffer` (`0x00439C88 + 0x20`) and 9-slot readiness (`ui_func_002a63f8` on groups `0x14` [0..4] and `0x15` [0..3]).
   - Pushes/pops `RenderStateStack` at `*0x0044EA00 + 0x124C` and updates `RenderStateStack` at `*0x0044EA00 + 0x12AC`.
   - Iterates 12 UI entries at `buf + 0xE000` (stride `0x14C`), updating sub-elements (`+0xAC`, `+0x138`, `+0x168`) and calling `ui_func_002ba46c`, `script_vm_func_002b2808`, `ui_func_002b9708`, and `battle_func_002c5fa4`.
   - Renders debug text/depth overlay when `buf[0x7E38] == 0x0E` or `g_BtlUIManager.flag_00 != 0`.
   - **Thumb Interworking:** `0x002BE7FC` (`sprintf`-like formatter) is called via `blx #0x2be7fc` (Thumb mode) in `code.bin`; the candidate calls `0x002BE7FDu` (`| 1`) with variadic `...` signature so `double` arguments pass in `r2:r3` per ARM AAPCS.

2. **`h18_001b790c_candidate` (`btlUnit_Calc`):**
   - Extracts `work = ui_func_002c0ac8(task_ctx)` and computes camera angle delta via `ui_func_0027dd78(0)` / `ui_func_002820a4` when `*0x004342C8 != nullptr`.
   - Iterates 109 (`0x6D`) unit entries at `*(work + 0x1E98)` with **stride `0x114` (276 bytes)** (note: `r5 * 69 * 4 = 0x114`, distinct from `0x14C` in `btlUI_DrawUp`).
   - Executes the 5-state switch (`unit + 0x48`), including `__aeabi_idivmod` (`0x002C615C`) for `*(u16*)(unit + 0x5A) %= static_cast<s32>(f)` in state 0, `0x288`-stride record updates in `*(ui_func_00293c98() + 0x1FC0)` in state 1, RGB (`0x1000`) and alpha (`0x2000`) color interpolation, and cosine-damped shake interpolation (`ui_func_002b740c`).

## 3. Offline Differential & Negative-Control Results

- **Unicorn ARM11MPCore + VFPv2 (`CPACR=0x00F00000`, `FPEXC=0x40000000`):**
  - 13/13 direct differential cases passed (`h18_001b71e0_candidate`: 7 cases; `h18_001b790c_candidate`: 6 cases).
  - Full ABI preservation (`r4..r11`, `d8..d15`, `sp`, `pc`), callee trace parity, and memory parity (`stack_124c`, `stack_12ac`, `entry + 0x168`, `units_bytes`, `global_rec_bytes`).
  - 2/2 compiled mutant negative controls detected (`mutant_draw_up_wrong_return_and_threshold`, `mutant_unit_calc_skip_alpha_fade`).
- **Pytest:** `pytest tests/test_h18_001b71e0_experiment.py -v` passed (3/3 tests).
