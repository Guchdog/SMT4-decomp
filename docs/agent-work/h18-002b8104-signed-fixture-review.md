# Independent review: signed BSS fixtures for `0x002b8104`

## Result

Repeated the assigned fixture validator under a fresh output directory, separate from the producer's `run-002`. The run passed all 26 rows: 13 vectors under zero tables and 13 under distinct nonzero 256-word exponent/color tables. For every row the pinned original ARM body, freshly compiled production candidate, and separately written Python oracle agreed on the four helper-visible position/color/texture groups. The five negative patterns under nonzero tables were all present with exact input bits and matched: `-0` (`0x80000000`), `-0.5` (`0xbf000000`), negative minimum subnormal (`0x80000001`), `-inf` (`0xff800000`), and negative quiet NaN (`0xffc12345`). Positive infinity/NaN and exponent-index cases 0, 1, 126, 127, 254, 255 also passed.

The two tables' entries are each distinct and nonzero in the nonzero fixture. Controls passed: mutating exponent table word 127 changed original output; the compiled color-packing mutant was rejected; the separately compiled sign-loss mutant was rejected on both negative zero and negative finite cases. Fresh object hashes are recorded below. The task producer's four report assertions also passed when pointed to the new report.

## Commands and artifacts

- `python tools/h18_002b8104_bss_fixture_validation.py --output build/agent-work/batch-h18-001/h18-002b8104-signed-fixture-review/run-001/checks/review-001` — exit 0; 26 rows, zero failures, table and packing controls true. The same run compiles fresh production, packing-mutant and sign-mutant objects under separate output directories.
- `python -c "import os,unittest; os.environ['H18_002B8104_REPORT']='build/agent-work/batch-h18-001/h18-002b8104-signed-fixture-review/run-001/checks/review-001/differential.json'; s=unittest.defaultTestLoader.loadTestsFromName('tests.test_h18_002b8104_bss_fixture_validation'); r=unittest.TextTestRunner(verbosity=2).run(s); raise SystemExit(not r.wasSuccessful())"` — exit 0; four tests passed against the fresh report.

Fresh report SHA-256: `93339f80d7f16d7bfb903397157776aa3a151b223f0c2e432b79beddeafc56a9`.

| Object | SHA-256 |
|---|---|
| Production candidate | `9f98ea6a7f0f7c96644e6a2fb4b6503390c66d80f78e14ab1a33b7e926d63b1e` |
| Compiled packing mutant | `52de21f1df3232f71558a3b9be64942d3382b676a9877e4751457513d576b31c` |
| Compiled sign-loss mutant | `f4398363462e3d10f1df233f2144a78a9130a03623edb6019495f3626cd7f218` |

## Review notes and limits

I found no mismatch in the reviewed 26-case fixture domain. Signed zero is tested in the first x lane, with its sign also flowing through the vertex's `x+w` lanes according to the defined float operations. Negative finite, subnormal, infinity, and NaN are likewise first-coordinate cases. The test is targeted; it does not exhaustively place those bit classes in all nine float arguments or all four colors.

The index values in the exponent fixture are distinct, but there is no compiled wrong-index mutant in this run. Distinct table words alone do not guarantee that every erroneous lookup is visible after OR with mantissa/sign bits, so index mutation sensitivity is not established for every vector. The two compiled mutants test color packing and sign loss. The standalone Python oracle is structurally separate from the C++ but expresses the same inferred contract, so agreement among all three is evidence within that contract, not independent proof of the game-level meaning.

Both tables are deterministic synthetic fixtures. Actual BSS contents/initialization at `0x004e31a0` and `0x004e35a0` remain unknown. Helper `0x002a9414` is hooked to capture three input groups; its descriptor effects are not tested. No real caller, runtime table producer, emulator or whole-game behavior was verified. Recommend accepting this bounded fixture-coverage review only, while retaining those limits for integration/promotion.
