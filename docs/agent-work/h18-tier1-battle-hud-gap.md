# H18 Tier 1 Batch I: `battle_hud_gap_batch.cpp` (27 / 27 Verified)

## Scope & Ground Truth
- **Source reference**: `src/ui/battle_hud_gap_batch.cpp` (`27` `non_matching` functions, `1,280` B total in `config/functions.csv`; all 27 already readable C++, `0` naked, `0` inline asm — the 12 naked entries are in the `matching` half of the file)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Batch TU**: `experiments/semantic_equivalence/h18_tier1_battle_hud_gap.cpp` (compiled in a **single** ARMv6K Clang invocation with `extern "C"` linkage; `27` symbols, `0` B `.rodata`)
- **Runner**: `tools/h18_tier1_battle_hud_gap_experiment.py` (reuses `tools/h18_batch_support.py` constants/ABI sentinels; exact byte-write map + declared-arity callee tracing + callee-saved `r4..r11`/`d8..d11`/`sp` checks)
- **Pytest**: `tests/test_h18_tier1_battle_hud_gap_experiment.py`

## Validation Results
- **Covered / Passed**: **`27 / 27`** (`0` skipped)
- **Differential cases**: **`81 / 81`** (`3` fill patterns per function: `0x00`, `0xFF`, seeded random byte)
- **Compiled size**: `1,088` B (`.rodata`: `0` B) vs `1,280` B original (`-192` B / `-15.0%`)
- **Batch SHA-256s**:
  - `source_sha256`: `71be355d29973112f41a5f843c423ea3ee27168d9df2b46e98cda960274fec9d`
  - `text_sha256`: `e85020e04d0cd6f0b516ea8fd8b1f856bb17e424e3a29952a4c32a0da44cabfc`
- **Runner command**: `python tools/h18_tier1_battle_hud_gap_experiment.py --output build/agent-work/h18-tier1-battle-hud-gap/self --overwrite` -> `passed: true`
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_battle_hud_gap_experiment.py` -> `3 passed in 5.43s`

## Negative Controls (`6 / 6` detected)
1. `wrong_p0_const` (`func_003f142c`: `0x43323000` -> `0x43323004`)
2. `wrong_p2_val` (`func_003f142c`: `0x00000574` -> `0x00000575`)
3. `skip_atexit_1594` (`func_003f1594`: omits `engine_func_00225e4c(...)`)
4. `wrong_byte_7f_1730` (`func_003f1730`: `p[4] = 0x7F` -> `0x7E`)
5. `wrong_be0_const_175c` (`func_003f175c`: `0xBE0` -> `0xBE4`)
6. `skip_init_2c3b00` (`func_003f2254`: omits `engine_func_002c3b00(target)`)

## Limitations
- Both extern callees (`engine_func_002c3b00`, `engine_func_00225e4c`) are stubbed with `bx lr` and declared-arity argument tracing (`1` and `3` args respectively).
- Standalone batch TU is not yet promoted in `config/functions.csv` or runtime-verified in Azahar.
