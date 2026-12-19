# H18 Tier 1 Batch A: `battle_message_tail_exact.cpp` (130 Functions)

## Scope & Ground Truth
- **Source reference**: `src/ui/battle_message_tail_exact.cpp` (`130` `non_matching` static-initializer entries, `6,856` B total in `config/functions.csv`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Batch TU**: `experiments/semantic_equivalence/h18_tier1_battle_message_tail.cpp` (compiled in a **single** ARMv6K Clang invocation with `extern "C"` linkage; `.rodata`: `0` B)
- **Runner**: `tools/h18_tier1_battle_message_tail_experiment.py` (places `.text` at `0x01000000` so ARM `BL`/`B` reach `code.bin` VAs, emits ARM->Thumb `BLX` for Thumb callee `0x002C5F58`)
- **Pytest**: `tests/test_h18_tier1_battle_message_tail_experiment.py`

## Real Bugs Caught in Existing `src/` Draft
Differential byte-map comparison against `extracted/exefs/code.bin` caught **two real lifting bugs** in `src/ui/battle_message_tail_exact.cpp` (fixed in the standalone batch TU; `src/` left untouched per workflow rules):
1. **`func_003f3ab4` (`0x003f3ab4`)**: removed bogus `*reinterpret_cast<u32*>(0X1000EEFC) = 0X0;` (artifact of `str r4, [sp, #-4]!` in the original prologue).
2. **`func_003f4418` (`0x003f4418`)**: removed bogus `*reinterpret_cast<u32*>(0X1000EEF8) = 0X0;` and `*reinterpret_cast<u32*>(0X1000EEFC) = 0X0;` (artifacts of `push {r4, lr}` in the original prologue).

## Validation Results
- **Covered / Passed**: **`130 / 130`** (`0` skipped)
- **Differential cases**: **`390 / 390`** (`3` fill patterns per function: `0x00`, `0xFF`, and seeded random byte; exact byte-write map + exact callee trace + callee-saved `r4..r11`, `d8..d11`, `sp` ABI checks)
- **Compiled size**: `5,420` B (`.rodata`: `0` B) vs `6,856` B original (`-1,436` B / `-20.9%`)
- **Batch SHA-256s**:
  - `source_sha256`: `e9151beea33b82d4b5e59caf6684350ade6caf3f51a925642b27e4fe956bbfa9`
  - `text_sha256`: `c9bfa396d45677086c57d90cc7f617672b522b57279b231eceeb6842a684438b`
- **Runner command**: `python tools/h18_tier1_battle_message_tail_experiment.py --output build/agent-work/h18-tier1-battle-message-tail/self --overwrite` -> `passed: true`
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_battle_message_tail_experiment.py` -> `3 passed in 7.57s`

## Negative Controls (`6 / 6` detected)
1. `wrong_ffff_value` (`func_003f3960`: `0xFFFFFFFF` -> `0xFFFFFFFE`)
2. `wrong_zero_value` (`func_003f3960`: `p2[1] = 0` -> `1`)
3. `wrong_global_addr` (`func_003f3a10`: `0x471B6C` -> `0x471B70`)
4. `skip_atexit_call` (`func_003f3a38`: omits `engine_func_00225e4c(...)`)
5. `wrong_ptr_store_val` (`func_003f3a70`: `0x472338` -> `0x47233C`)
6. `wrong_byte_fill_7f` (`func_003f3ab4`: `0x7F` -> `0x7E`)

## Limitations
- All 5 extern callees are stubbed (`bx lr` in ARM state, `0x4770` Thumb `bx lr` for `ui_func_002c5f58` at `0x002C5F58`) with declared-arity argument tracing (`engine_func_00225e4c`: 3, `ui_func_002c5f58`: 4, `func_003772d4`: 1, `ui_func_0037e2b4`: 1, `func_003613f4`: 1).
- Standalone batch TU is not yet integrated/promoted in `config/functions.csv` or runtime-verified in Azahar.
- `src/ui/battle_message_tail_exact.cpp` still contains the two bogus `0x1000EEF8`/`0x1000EEFC` writes noted above until promotion.
