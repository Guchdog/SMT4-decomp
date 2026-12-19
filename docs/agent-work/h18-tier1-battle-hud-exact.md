# Tier 1 Batch C: `src/ui/battle_hud_exact_batch.cpp` (100 functions)

## Summary
- **Batch**: `tier1_battle_hud_exact` (`src/ui/battle_hud_exact_batch.cpp`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Functions covered**: `100 / 100` `non_matching` functions (`0` skipped/deferred; the 12 already-`matching` functions in the same file, including `.incbin` naked spans `0x003eca80` and `0x003ecbb8`, are outside this batch).
- **Real bug caught in existing `src/` drafts**:
  - `0x003ed854` and `0x003edb7c` in `src/ui/battle_hud_exact_batch.cpp` erroneously wrote 8 zero bytes to `0x1000EEF8` (`u32* p1 = reinterpret_cast<u32*>(0x1000EEF8); p1[0] = 0; p1[1] = 0;`).
  - Verified directly against `extracted/exefs/code.bin`: neither function touches `0x1000EEF8`. Those bogus writes were removed in `experiments/semantic_equivalence/h18_tier1_battle_hud_exact.cpp` (and `0x1000E000..0x10010000` is unmapped in the runner). Existing `src/ui/battle_hud_exact_batch.cpp` was left untouched per scope rules.

## Artifacts
- Single TU: `experiments/semantic_equivalence/h18_tier1_battle_hud_exact.cpp` (SHA-256 `aa20e28413334271fc2f53f08dedccb8a30f0730a8611a8d81fac53955d55889`)
- Object SHA-256: `15dced1088325e830c2708c38b645efa19a1e64ff8d599ffaebc381cb5e9098b` (`100` compiled symbols, `0` relocations)
- Runner: `tools/h18_tier1_battle_hud_exact_experiment.py`
- Pytest: `tests/test_h18_tier1_battle_hud_exact_experiment.py`
- Self report: `build/agent-work/h18-tier1-battle-hud-exact/self/report.json`

## Size Summary
- **Total original bytes**: `5,816` B
- **Total compiled candidate bytes**: `4,804` B (`-1,012` B vs original; `0` relocations)

## Validation Results
- **Differential runner**: `python tools/h18_tier1_battle_hud_exact_experiment.py --output build/agent-work/h18-tier1-battle-hud-exact/self --overwrite`
  - `passed: true`, `100 / 100` functions passed (`0` skipped)
  - `4` cases per function (`400` differential runs total)
  - Uses `UC_HOOK_MEM_WRITE` byte-map verification capturing exact final byte values at every written non-stack address, plus `engine_func_00225e4c` (`__aeabi_atexit`) stub argument tracing and callee-save checks (`r4..r11`, `d8..d11`, `sp`, return `pc`).
  - Unique inject slots (`INJECT_ADDR + idx * 0x400`) avoid Unicorn JIT cache aliasing on reused addresses.
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_battle_hud_exact_experiment.py` -> `3 passed in 8.00s` (`100/100` batch + `6/6` mutants, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_3ec9e8_addr` (`0x00446FD8` -> `0x00446FDC`, target `0x3ec9e8`)
2. `wrong_3eca6c_flag_value` (`0` -> `1`, target `0x3eca6c`)
3. `wrong_3ecdac_float_const` (`0x3F000000` -> `0x3F800000`, target `0x3ecdac`)
4. `wrong_3ed854_atexit_dtor` (`0x003576B8` -> `0x003576BC`, target `0x3ed854`)
5. `wrong_3edb7c_init_word` (`0x00420410` -> `0x00420414`, target `0x3edb7c`)
6. `skip_3ec9e8_p1_2_zero` (omit `p1[2] = 0;`, target `0x3ec9e8`)

## Limitations
- The 12 already-`matching` functions in `src/ui/battle_hud_exact_batch.cpp` are excluded from the `non_matching` batch.
- Two static-initializer entries (`0x003ed854` and `0x003edb7c`) tail-call `engine_func_00225e4c` (`__aeabi_atexit`, stubbed with `bx lr` and traced).
- Standalone experimental TU; not yet promoted into the canonical full build or runtime-verified in Azahar.
- Existing `config/functions.csv` ledger labels remain `non_matching` until integrated replacement.
