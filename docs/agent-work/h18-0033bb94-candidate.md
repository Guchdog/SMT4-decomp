# H18 Semantic Candidate: `NkmGrowEvent_func_0033bb94` (`0x0033BB94..0x0033BDC8`)

- **Candidate:** `experiments/semantic_equivalence/h18_0033bb94_candidate.cpp` (`h18_0033bb94_candidate`)
- **Runner:** `tools/h18_0033bb94_experiment.py`
- **Tests:** `tests/test_h18_0033bb94_experiment.py`
- **Original Span:** `0x0033BB94..0x0033BDC8` (564 B in `extracted/exefs/code.bin`)

## Contract & Behavior
- Signature: `u16 NkmGrowEvent_func_0033bb94(NkmGrowEventWork* work)` (ARM AAPCS; preserves `{r4-r8, sb, lr}` and VFP `{d8, d9}`).
- Allocates `0x3EA` bytes (`501 * u16`) via `AsdMem_AllocAlign(0x100, 0x100, 0, 0x3EA, 1)` (`0x002C54F0`).
- Looks up the species growth row via `Battle_GetTalkEntry(work->species)` (`0x002B9364`), computes the maximum rank `(state->field_03 & 0x1F)` across non-zero `entry->members[0..7]` via `Camp_GetGrowState` (`0x0029EC14`), and promotes `rank` by `1` when `Random_Range(0x63) < 3` (`0x002C0BCC`).
- Copies `work->owned[0..7]` (`+0x34`) and `entry->levels[0..7].value` (`+0x4E`, stride 4) into a 16-entry `u16` stack array and sorts it descending via Thumb `qsort` (`0x002B7F0A | 1`, `blx` interworking bit set) with ARM comparator `0x0032B570`.
- Scans `id = 1..0x1F4` for eligible entries (`(field_03 & 0x80) != 0` and `(field_03 & 0x1F) == rank`) not present in the sorted 16-entry exclusion list, decrementing `rank` down to `0` until at least one candidate is found.
- If `count > 0`, picks `candidates[Random_Range(count - 1)]` and stores it into the first zero slot of `work->owned[0..7]`, returning the chosen `u16` (or `0` if `count == 0` or all 8 `owned` slots are non-zero).
- Calls `0x0029C950(work)`, `0x00295760(work)`, and frees `candidates` via `0x002C4360` before returning.

## Verification
- Verified with `python -m pytest -p no:faulthandler -q tests/test_h18_0033bb94_experiment.py` and `python tools/h18_0033bb94_experiment.py --output build/agent-work/h18-0033bb94/self --overwrite`.
- Differential cases cover basic rank matching + boundary `id=0x1F4`, 3% RNG rank promotion with fallback, zero-candidate return, full `owned[0..7]` return-0 behavior, and randomized states.
- Five compiled negative-control mutants (`wrong_alloc_size`, `wrong_rng_promo_threshold`, `wrong_scan_limit`, `wrong_flag_mask`, `missing_thumb_bit`) are all detected.
