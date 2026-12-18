# Semantic Candidate: `nameMain_Init` (`0x001D374C`, 408 B)

## Summary

- **Target:** `nameMain_Init` (`[0x001D374C, 0x001D38E4)`, `408` bytes, `code.bin` offset `0x0D374C`)
- **Candidate:** `experiments/semantic_equivalence/h18_001d374c_candidate.cpp` (`h18_001d374c_candidate`)
- **Harness:** `tools/h18_001d374c_experiment.py`
- **Tests:** `tests/test_h18_001d374c_experiment.py`

## Recovered Contract & Draft Fixes

Compared to `nameMain_Init_Decompiled` in `src/script/script_vm.cpp`, the pinned binary at `0x001D374C` performs:

1. **Workspace allocation (`0x002C4B84`):** Allocates `sizeof(NameMainWork)` (`0x960` bytes) via `AsdMem_Alloc(0x100, 0x100, 0, 0x960, 1)` and stores the pointer at `g_NameMainManager.work` (`0x0044D180 + 0x04`). Does **not** call `AsdMem_Zero`.
2. **Text-input subobject initialization (`work + 0x10`):**
   - If `mode_ptr != nullptr`, calls `0x003986C8(work->text_input_buf, static_cast<s32>(static_cast<s8>(*mode_ptr)))` (`sxtb r1, r0` sign-extends the low byte of `*mode_ptr`).
   - If `mode_ptr == nullptr`, calls `0x003986C0(work->text_input_buf)`.
3. **Calc task creation (`0x002C5978`):** Calls `AsdTask_CreateCalc("NameMainProc", 2, 0, 0, 0x001D947C, 0x0021F1AC, mgr->work)` and stores the returned handle in `work->proc_task` (`+0x00`).
4. **Draw task creation (`0x002C4C00`):**
   - Ignores `arg1` (`r1` at entry); compares 32-bit `*mode_ptr == 1`:
     - If `*mode_ptr == 1`: creates `"NameDrawUp"` with priorities `0x80` and `0xDE`, callback `0x001FE08C`, `mgr->work`, and parent `work->proc_task`.
     - Otherwise: creates `"NameDrawUp"` with priorities `0x7A` and `0xD8`, callback `0x001FE08C`, `mgr->work`, and parent `work->proc_task`.
   - Always creates `"NameDrawDown"` with priority `0xE6`, callback `0x0021F1C4`, `mgr->work`, and parent `work->proc_task`, storing the returned handle in `work->draw_down_task` (`+0x08`).

## Limitations

- All five extern callees (`0x002C4B84`, `0x002C4C00`, `0x002C5978`, `0x003986C0`, `0x003986C8`) are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument/string tracing.
- The original binary checks `mode_ptr == nullptr` before `0x003986C0` vs `0x003986C8`, but unconditionally loads `[r5]` (`ldr r1, [r5]`) at `0x001D37CC`; therefore differential scenarios pass a valid non-null `mode_ptr`.
