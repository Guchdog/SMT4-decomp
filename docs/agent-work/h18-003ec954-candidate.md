# H18 candidate: `Ui_BattleActionEffectOverlay` (`0x003EC954`)

## Result

Implemented an experimental editable C++ candidate for `Ui_BattleActionEffectOverlay` (`[0x003EC954, 0x003EC9E8)`, 148 B in `code.bin` at `0x2EC954`) in `experiments/semantic_equivalence/h18_003ec954_candidate.cpp` (`h18_003ec954_candidate`, 88 B compiled ARMv6K, 0 B `.rodata`), together with an offline Unicorn ARMv6K differential runner (`tools/h18_003ec954_experiment.py`) and pytest suite (`tests/test_h18_003ec954_experiment.py`). Production files (`src/`, `include/`, `config/`) were not modified.

### Recovered Behavior & ABI

- **Signature**: `void h18_003ec954_candidate()` (`.init_array` static initializer; ignores incoming `r0`/`r1`).
- **Memory Effects & Callees**:
  1. Zeroes `*(u32*)0x004E9BA8` and calls `ui_func_002c3b00((void*)0x004E9BA8)` (`0x002C3B00`).
  2. Zeroes `*(u32*)0x00471B94`.
  3. Zeroes `*(u32*)0x00471B9C` and sets `*(u8*)0x00471BA0 = 1`.
  4. Zeroes `*(u32*)0x00471B98` and tail-calls `__aeabi_atexit((void*)0x00471B98, (void*)0x00360474, (void*)0x00100000)` (`0x00225E4C`).

## Validation

- `python -m pytest -p no:faulthandler -q tests/test_h18_003ec954_experiment.py`: **3 passed** (`test_h18_003ec954_differential_and_negative_controls`, `test_h18_003ec954_overwrite_guard`, `test_h18_003ec954_cli_help`).
- `python tools/h18_003ec954_experiment.py --output build/agent-work/h18-003ec954/self --overwrite`: **passed** (`candidate_size_bytes: 88`, `rodata_size_bytes: 0`, 5/5 direct Unicorn ARMv6K differential cases including ignored `r0`/`r1`, NZCV variations, neighbor-byte preservation, and ABI preservation; 5/5 negative-control compiled mutants detected: `wrong_mutex_addr`, `missing_flag_byte`, `wrong_state_word0`, `wrong_dtor_addr`, `wrong_atexit_obj`).

## Scope and Limitations

- Both extern callees (`ui_func_002c3b00` at `0x002C3B00` and `__aeabi_atexit` at `0x00225E4C`) are stubbed at their `code.bin` VAs with `BX LR` and argument/memory-read tracing.
- No direct caller exists in `.text` (`.init_array` static initializer), so caller composition was not run.
