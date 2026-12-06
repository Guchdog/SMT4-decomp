# H18 Candidate: `0x0027B8CC` (`script_vm_func_0027b8cc`)

## Target & Provenance
- **Address:** `0x0027B8CC`..`0x0027C640` (3,444 bytes in `extracted/exefs/code.bin`)
- **Signature:** `extern "C" void h18_0027b8cc_candidate(s32 filter_a, s32 filter_b)` (`-mfloat-abi=hard`)
- **Contract:** `docs/agent-work/h18-script-blocks-contract.md`
- **Candidate source:** `experiments/semantic_equivalence/h18_0027b8cc_candidate.cpp`
- **Differential runner:** `tools/h18_0027b8cc_experiment.py`
- **Pytest suite:** `tests/test_h18_0027b8cc_experiment.py`

## Fixes Applied Beyond `script_vm_func_0027b8cc_Draft`
1. **Contract Fix #1 (7th VFP float `s6 = c1c` on `script_vm_func_00263ee4`):** Added `f6` (`s6`) to `script_vm_func_00263ee4` and passed `c1c` in both `"BOX"` and `"NA"` draw calls.
2. **Contract Fix #2 (`"NA"` pass `s0`):** Passed `c16` (`s19`) instead of `out_b` as `s0` (`f0`) on `"NA"`.
3. **Contract Fix #3 (`"NA"` `type_arg == 1` `case 9`):** Added `case 9: na_type = 0x0F;` to match `0x0027C150..0x0027C15C`.
4. **Contract Fix #4 (List B `field_0a == -1` & `SelectorFor` `kSkip`/`kSkip2`):**
   - On List B `field_04` or `field_06` check failure, if `row->field_0a == -1`, set `list_b_index = -1`, `direct_flag = 1`, and jump to `list_c_search`.
   - On `SelectorFor` `0`/`1` (`kSkip`/`kSkip2`), skip the entire outer loop iteration (`0x0027C620`) instead of falling through to `list_c_search`.
5. **Additional differential-discovered fixes vs `_Draft`:**
   - `entry->id == 4` and `entry->id <= 0xFFu` jump directly to `render_effect` (`0x0027BF38`), not `after_search`.
   - List A `row->field_08` accepts when `row->field_08 == 0 || Flag_CheckEventBit(row->field_08) == 0` (`0x0027B9F4`).
   - List B slot update (`0x0027C368..0x0027C4D4`) writes `slot->field_134` (`s32` at `+0x134`) when `row->field_08 == 0`, and always updates `field_160`, `field_162`, and `field_164 = 0` in both `field_08 != 0` and `field_08 == 0` branches.

## Validation
- **Compiled candidate size:** 3,556 bytes (`rodata` 29 bytes)
- **Differential suite (`tools/h18_0027b8cc_experiment.py`):** 9/9 cases passed, 0 failures, `abi_ok = true` (`r4..r11`, `d8..d15`, `sp` preserved), VFP `s0..s6` parity verified.
- **Negative controls (4 compiled mutants):**
  - `MUTANT_OMIT_NA_CASE9` -> detected
  - `MUTANT_NA_S0_OUT_B` -> detected
  - `MUTANT_KSKIP_FALLS_THROUGH` -> detected
  - `MUTANT_WRONG_S6_ZERO` -> detected
- **Pytest:** `pytest tests/test_h18_0027b8cc_experiment.py` passed (2/2 tests).
