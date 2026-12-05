# H18 `0x002b8104` synthetic BSS validation — run-002

## Result

Extended the fixture runner with five signed bit-pattern cases and a compiled sign-loss control. The fresh run matches pinned original ARM execution, candidate, and Python oracle for 26 total cases (13 vectors under each of a zero baseline and distinct nonzero tables). All four tests pass. The actual runtime tables remain unknown; all results are explicitly synthetic-fixture evidence.

The new distinct-table patterns are `negative_zero` (`0x80000000`), `negative_finite` (`0xbf000000`, −0.5), `negative_subnormal` (`0x80000001`), `negative_infinity` (`0xff800000`), and `negative_nan` (`0xffc12345`). Test assertions check these exact input bits and require original == candidate == expected for each case under `distinct_nonzero`.

## Mutation sensitivity and TDD record

First added the assertions and ran the new tests against the earlier 16-case report. The new signed-pattern coverage failed because no negative cases existed and the new control field was absent. After adding the vectors and control, the first compiled sign-loss mutant did not detect negative finite `-1.0`: synthetic `exp_table[127]` already had bit 23 set, masking the missing sign in the OR. I inspected the fixture word and changed the finite negative to `-0.5` (index 126, whose fixture value has bit 23 clear). A fresh run then rejected the compiled sign-loss mutant for both negative zero and negative finite cases. This was a fixture sensitivity correction; the candidate and shared runner/source were not changed.

The two prior controls remain active: changing `exp_table[127]` changes original output, and a separately compiled color packing mutant is rejected. The sign-loss mutant removes the signed-zero return and nonzero sign contribution in a private copy of `leaf_batch32_c.cpp`; its object/source remain under the fresh output directory.

## Scope and limits

Both 256-word tables are explicitly written before calls, but their values are deterministic synthetic fixtures, not captured game state. The fixture cases exercise negative zero, finite, subnormal, infinity, and NaN at the first coordinate; they do not establish all combinations or actual BSS initialization. The oracle is separately implemented in Python and is checked against original ARM, but it represents the same inferred conversion/packing contract. The run hooks helper `0x002a9414` to capture position/color/texture input groups; it does not execute the helper's descriptor effects. No real caller composition, runtime table producer, emulator, or game scenario was exercised.

## Commands and outputs

- RED: `python -c "import unittest; ... REPORT=<prior 16-case report> ..."` — exit 1 as expected; new signed-pattern/control assertions failed against old evidence.
- `python -m py_compile tools/h18_002b8104_bss_fixture_validation.py tests/test_h18_002b8104_bss_fixture_validation.py` — exit 0.
- `python tools/h18_002b8104_bss_fixture_validation.py --output build/agent-work/batch-h18-001/h18-002b8104-bss-fixture-validation/run-002/checks/fixture-v3` — exit 0; 26 cases, no mismatches, table/packing/sign controls all detected.
- `$env:H18_002B8104_REPORT=<fresh differential>; python -m unittest tests.test_h18_002b8104_bss_fixture_validation -v` — exit 0; all 4 tests passed against the fresh report.

Fresh report: `checks/fixture-v3/differential.json`. Next action: preserve the unknown-production-BSS limitation and seek a supported capture/producer contract before extending claims beyond these fixtures.
