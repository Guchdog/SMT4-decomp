# Tier 1 Batch B: `src/ui/battle_hud_reset_batch.cpp` (125 functions)

## Summary
- **Batch**: `tier1_battle_hud_reset` (`src/ui/battle_hud_reset_batch.cpp`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Functions covered**: `125 / 125` (`0` skipped/deferred)
  - `122` × 44 B `HudChannelState` resets (`{0xFFFFFFFF, 0xFFFFFFFF, 0, 0}` at `[target..target+0x10)`)
  - `3` × 20 B `u32` flag clears (`0` at `[target..target+0x04)`)
- **Cross-check vs existing `src/` draft**: `0` mismatches across all 125 functions between `src/ui/battle_hud_reset_batch.cpp` and `extracted/exefs/code.bin` literal pools / `strd` immediate offsets.
- **Global RAM range**: `0x00432CB8..0x00476528` (zero callees, zero input arguments — 100% pure-leaf routines).

## Artifacts
- Single TU: `experiments/semantic_equivalence/h18_tier1_battle_hud_reset.cpp` (SHA-256 `196ccd01a44e93f253611d2e0e101112919a3780448e1245b72147bd9a105543`)
- Object SHA-256: `5d2841e424b3c247c2a06d2d26b4fb044d54ab93c8ac53b971f6edffe10ac51f` (`125` compiled symbols)
- Runner: `tools/h18_tier1_battle_hud_reset_experiment.py`
- Pytest: `tests/test_h18_tier1_battle_hud_reset_experiment.py`
- Self report: `build/agent-work/h18-tier1-battle-hud-reset/self/report.json`

## Size Summary
- **Total original bytes**: `5,428` B (`122 × 44 + 3 × 20`)
- **Total compiled candidate bytes**: `4,452` B (`-976` B vs original; `0` relocations)

## Validation Results
- **Differential runner**: `python tools/h18_tier1_battle_hud_reset_experiment.py --output build/agent-work/h18-tier1-battle-hud-reset/self --overwrite`
  - `passed: true`, `125 / 125` functions passed (`0` skipped)
  - `4` cases per function (`500` differential runs total): `sentinel_5a`, `sentinel_ff_00`, plus `2` random 48-byte windows `[target-16, target+32)`
  - Every case checks full 48-byte window SHA-256 (catching adjacent clobbers, partial writes, and wrong addresses) plus callee-saved `r4..r11`, `d8..d11`, `sp`, and return `pc`.
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_battle_hud_reset_experiment.py` -> `3 passed in 7.19s` (`125/125` batch + `6/6` mutants, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_id0_value` (`0xFFFFFFFFu` -> `0xFFFFFFFEu` in `ResetHudChannel`, target `0x3efb38`)
2. `skip_id1_write` (omit `ch->id1 = 0xFFFFFFFFu;`, target `0x3efb38`)
3. `wrong_state0_nonzero` (`0u` -> `1u` in `ResetHudChannel`, target `0x3efb38`)
4. `skip_state1_write` (omit `ch->state1 = 0u;`, target `0x3efb38`)
5. `wrong_clear_flag_nonzero` (`0u` -> `1u` in `ClearHudFlag`, target `0x3efc6c`)
6. `wrong_target_addr_first_func` (`target` -> `target + 4` on `0x3efb38`)

## Limitations
- All 125 functions are pure-leaf global RAM reset/clear routines with zero callees and no input parameters.
- Standalone experimental TU; not yet promoted into the canonical full build or runtime-verified in Azahar.
- Existing `config/functions.csv` ledger labels remain `non_matching` until integrated replacement.
