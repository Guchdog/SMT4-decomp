# H18 Candidate Report: `btlMain_Calc` (`0x001b55f0`)

## Target & Artifacts
- **Original function**: `s32 btlMain_Calc(void* task_ctx)` (`0x001b55f0..0x001b6a98`, 5288 bytes in `extracted/exefs/code.bin`)
- **Candidate source**: `experiments/semantic_equivalence/h18_001b55f0_candidate.cpp` (`extern "C" s32 h18_001b55f0_candidate(void* task_ctx)`)
- **Compiled ARMv6K size**: 5328 bytes `.text` + 0 bytes `.rodata`
- **Differential runner**: `tools/h18_001b55f0_experiment.py`
- **Tests**: `tests/test_h18_001b55f0_experiment.py`

## Semantics & Contract Notes
- Reads `BtlMainManager` at `0x00435D90` (`work` pointer at `+0x00`, secondary handles at `+0x04` and `+0x08`) and dispatches `*(u32*)(work + 0x64)` across the 25-state jump table (`0..0x18`, with `>= 0x19` falling through to the epilogue).
- **Normal epilogue**: increments `*(s32*)(work + 0x70)` if `< 0xFFFF`, increments `*(s32*)(work + 0x74)`, calls `FlowScript_BranchCondition(*(s32*)(work + 0x68))` (`0x001FC644`) if `*(s32*)(work + 0x68) >= 0`, calls `engine_func_0033631c(work, 0)` and `engine_func_0033631c(work, 1)` (`0x0033631C`), and returns `0`.
- **Exit state (`case 22`)**: handles `work[0xF7]` sub-states (`1`, `4`, default), tears down `BtlMainManager` handles and battle/script state, calls `AsdSequence_func_002c59b8` (`0x002C59B8`, including `*(u32*)(0x0049F91C + 0x2FC) - 0xC8` by pointer), calls `engine_func_002c5834()` (`0x002C5834`), and returns `-1`.
- **State 10 unit loop**: iterates `0..3` over `work + 0x1FC0` (`BtlUnitEntry`, stride `0x288`) and passes 4 register arguments + 9 stack arguments to `battle_func_0027e1a0` (`0x0027E1A0`) targeting `work + 0x1E98` (`BtlSlot1E98`, stride `0x114`).
- **State 18 battle reset/resume**: resets `work + 0x1FBC` (`0x32` x `0x18`), `work + 0x1FE4` (`0x2A` x `0x08`), `work + 0x2318` (`0x6D` x `0x1C`), `work + 0x2134` (`0x2A` x `4`), zeroes `work + 0x21DC`/`0x1074`/`0xC8`, initializes `SubC8` floats (`1.0f` at `+0x30/+0x34`), clears VM fields, and toggles `0x800000` in `work + 0x44A0`.

## Validation Results
- `python tools/h18_001b55f0_experiment.py --output build/agent-work/h18-001b55f0/self --overwrite`: **passed** (`5328` B `.text`, `0` B `.rodata`, `22/22` scenarios across states `0`, `1`, `2`, `4`, `5`, `6`, `8`, `10`, `13`, `15`, `18`, `22`, `25`, plus 4 seeded random scenarios, verifying `r0`, `r4..r11`/`d8..d9`/`sp`/`pc` ABI parity, full callee trace, and `BtlMainWork`/`1FBC`/VM memory parity).
- **Negative controls (5/5 detected)**:
  - `wrong_case0_next_state` (`2` changed to `3` in `case 0`)
  - `wrong_case10_stack_arg` (`9` changed to `8` in `battle_func_0027e1a0` stack args)
  - `wrong_case18_float_one` (`sub_c8->f30 = 1.0f` changed to `2.0f`)
  - `wrong_case22_return_val` (`return -1` changed to `return 0`)
  - `wrong_epilogue_cap` (`t70 < 0xFFFF` changed to `t70 < 0xFFFE`)
- `python -m pytest -p no:faulthandler -q tests/test_h18_001b55f0_experiment.py`: **3 passed**.

## Limitations
- All 79 external callees in `code.bin` are stubbed at their `code.bin` VAs with deterministic memory/return effects and argument tracing.
