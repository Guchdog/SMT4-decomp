# `func_00142bf0` (`0x00142bf0..0x00143b98`) Semantic Candidate

## Summary

- **Target:** `func_00142bf0` (`0x00142bf0..0x00143b98`, 4,008 B in `extracted/exefs/code.bin`)
- **Candidate:** `experiments/semantic_equivalence/h18_00142bf0_candidate.cpp` (`h18_00142bf0_candidate`, 1,724 B `.text`, 12 B `.rodata`)
- **Runner:** `tools/h18_00142bf0_experiment.py` (Unicorn ARMv6K differential runner + 5 compiled negative-control mutants)
- **Tests:** `tests/test_h18_00142bf0_experiment.py` (`pytest` using `tmp_path`)

## Contract & Draft Discrepancies Resolved

In addition to the two discrepancies listed in `docs/agent-work/h18-runtime-blocks-contract.md`:
1. **`SubmitChannel` 3rd argument:** Passes `&regs->color0_04` / `&regs->color1_44` / `&regs->color2_64` as the 3rd argument to `func_002aa938(0x002AA938)` for screens 0, 1, and 2 respectively.
2. **Screen 1/2 post-validation register writes:** On screens 1 and 2, `extra1_58`/`extra2_78` — as well as `color1_44`/`color2_64` and `format1_48`/`format2_68` — are updated *after* `mode_48` validation (and `func_00147994` for `extra`), whereas screen 0 updates `color0_04`, `format0_08`, and `extra0_38` before `mode_48` validation.

Unicorn differential testing against the pinned `code.bin` implementation also uncovered three additional draft discrepancies in `src/engine/runtime_blocks.cpp:1695-2006`:
3. **Screen 0 `control0_0c` bit `0x00100000`:** Screen 0 clears `0x00100000` in `control0_0c` before `mode_48` validation (`0x00142D1C..0x00142D24`), whereas screens 1 and 2 clear `0xC0` in `control1_4c`/`control2_6c`.
4. **`gpu + 0xF8 == 0x6E00` gate:** Only screen 0 reads `gpu + 0xF8` and updates the `0x70000000` field (`0x30000000` when `0x6E00`, else `0`); screens 1 and 2 leave `0x70000000` untouched.
5. **`mode_04 == 0x2702`:** Clears bit `4` (`*control &= ~4u;`) and sets `0x01000000` (matching even `0x2700`/`0x2702` vs odd `0x2701`/`0x2703`), rather than setting bit `4`.

## Verification

- `python -m pytest -p no:faulthandler -q tests/test_h18_00142bf0_experiment.py` -> `3 passed in 6.32s`
- `python tools/h18_00142bf0_experiment.py --output build/agent-work/h18-00142bf0/self --overwrite` -> `passed: true`, 17/17 direct cases (ABI + full register/memory/trace parity), 5/5 negative-control mutants detected (`missing_submit_data_arg`, `wrong_screen1_extra_order`, `wrong_channel1_reg`, `wrong_cmd_ring_magic`, `wrong_invalid_screen_ret`).

## Limitations

- Extern callees `func_00147994` (`0x00147994`) and `func_002aa938` (`0x002AA938`) are stubbed at their `code.bin` VAs with deterministic address translation and full register-packet/argument tracing.
- Caller composition at `0x001370A0` (`func_00136fcc+0xD4`) was not run separately.
