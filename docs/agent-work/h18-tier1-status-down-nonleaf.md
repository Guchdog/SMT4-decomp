# H18 Tier 1 Batch O — `src/ui/status_down.cpp` (31 non-leaf functions)

## Summary

- **Scope**: Remaining **31 non-leaf `non_matching` functions** (`11,088` B original) in `src/ui/status_down.cpp`, complementing Batch J's 28 pure leaves.
- **Result**: **28 / 31 passed** (`9,088` B original -> `8,736` B compiled ARMv6K, **`-352` B**), **3 deferred**, **5 / 5 executable negative controls caught**.
- **Ledger status**: Experimental semantic equivalence only; original `code.bin` bytes differ (`non_matching` remains truthful).

## Artifacts & Hashes

- Source TU: `experiments/semantic_equivalence/h18_tier1_status_down_nonleaf.cpp` (`sha256: 66663dc41e95c2c870c08578358c6e0600a93fd564d05c0686d399269db871c6`)
- Compiled object: `sha256: 79c7f2a43ba1cbe46a61bafb85fd68694c3a0d977de2803461a1836c98524034`
- Pinned reference `extracted/exefs/code.bin`: `sha256: 1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`
- Runner: `tools/h18_tier1_status_down_nonleaf_experiment.py` (reuses `tools/h18_batch_support.py`)
- Tests: `tests/test_h18_tier1_status_down_nonleaf_experiment.py`
- Self report: `build/agent-work/h18-tier1-status-down-nonleaf/self/report.json`

## Verification Gates

- ARMv6K single-TU compilation via `compile_batch_tu(..., stub_symbols=STUB_SYMBOLS)` with **0 unresolved symbols** across 88 extern functions/globals/internal callback pointers.
- Differential checks in Unicorn ARM11 MPCORE comparing pinned `code.bin` vs relocated candidate on:
  - Return value `r0` (for the 12 non-void targets)
  - Callee-save ABI sentinels (`r4..r11`, `d8..d11`, `sp`, return `pc == RETURN_ADDR`)
  - Exact `UC_HOOK_MEM_WRITE` byte-map parity outside stack
  - Exact stub call sequence and arity-scoped integer arguments (with C-string content comparison for `.rodata` string literals passed to `AsdTask_CreateCalc` / `AsdTask_CreateDraw` / `UiFont_FormatString`)
- **Executable negative controls (5 / 5 caught)**, each compiled into an isolated temp TU and executed in a fresh VM:
  1. `wrong_open_default_sub_state` (`StatusDown_OpenDefaultView`) — caught at `state_0_0`
  2. `wrong_can_open_sub_return` (`StatusDown_CanOpenSubScreen`) — caught at `state_0_0`
  3. `wrong_party_max_index_offset` (`StatusDown_GetPartyMaxIndex`) — caught at `state_0_0`
  4. `wrong_enter_state6_id` (`StatusDown_EnterState6`) — caught at `state_0_0`
  5. `wrong_close_next_state` (`StatusDown_Close`) — caught at `state_1_1`

## Deferred Functions (3 / 31)

| Address | Size | Name | Reason | Detail |
| --- | ---: | --- | --- | --- |
| `0x001f60dc` | 152 B | `StatusDown_SkillSortByCostAsc` | `stub_trace_diff` | `cmp_0`: original makes 6 stub calls (includes 2 calls to `camp_func_002b9364` between `camp_func_00257744` and `func_00257678`), while `src/ui/status_down.cpp` draft makes 4 calls (missing the `camp_func_002b9364` lookups). |
| `0x002dc96c` | 152 B | `StatusDown_SkillSortByCostDesc` | `stub_trace_diff` | Same `src/ui/status_down.cpp` lifting discrepancy as `SkillSortByCostAsc` (`orig_calls=6`, `cand_calls=4`). |
| `0x0029a520` | 1696 B | `StatusDown_DrawPartySlotRow` | `orig_emu_error` | `draw_0`: `UC_ERR_FETCH_UNMAPPED` inside original under synthetic pattern-filled work/sprite structures. |

## Honest Limits

- Stubbed callees return deterministic synthetic values/pointers via `bx lr` rather than executing full downstream engine subsystems (`AsdMem_Alloc`, `AsdTask_*`, `UiFont_*`, `UiSprite_*`, `qsort_arm`, etc.).
- Non-null `g_StatusDownWork` (`0x0044E190`) is assumed for functions that unconditionally dereference it in `code.bin` (`Init`, `Destroy`, `Close`, `SetupTouchRegions`, `OpenDefaultView`, `EnterState6`), and non-null `prompt` is assumed for `StatusDown_SetPartyPrompt`.
- `StatusDown_SetPartyPrompt` (`0x00215990`) also has a standalone individual candidate (`h18_00215990*`).
- Offline-only verification; no emulator runtime comparison or canonical `src/` promotion was performed in this batch.
