# Independent review: `0x002b8104` BSS table fixture

## Verdict

The new synthetic-BSS validation closes the old zero-filled-table gap for its stated fixture domain. I found no counterexample among the 16 fresh original/candidate/oracle cases. The explicit tables are written into separate fresh Unicorn instances for original and candidate, and the pinned original, candidate, and Python oracle agree on all observed helper outputs. A separately compiled packing mutant is rejected. This is fixture-level evidence; the game's actual BSS contents/initialization, real caller state, helper effects, and runtime behavior remain unverified.

## Fixture and provenance audit

All task packet input hashes matched. The pinned `code.bin` is SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`, length `0x377000`, so mapping it at `0x00100000` ends at `0x00477000`. `config/game_info.json` places BSS at `[0x00477000,0x004ee7f0)`. The fixture table extents are `[0x004e31a0,0x004e35a0)` and `[0x004e35a0,0x004e39a0)`, both wholly inside BSS and disjoint. The runner initializes each emulator from original image memory, then explicitly writes both tables before calling the selected body; each table is exactly 256 words/0x400 bytes.

The distinct fixture uses 256 unique, nonzero words in each table; all 256 words are distinct within each table. The cases cover exponent lookup indices 0, 1, 126, 127, 254, 255 and color bytes including 0, 1, 127, 255. The zero fixture is retained as a baseline, but its color-table contribution is degenerate; the distinct fixture is what tests table-dependent packing.

The ARM side is independent of the oracle: `shared.load_original_bytes` takes bytes from the pinned `code.bin`, runs that body in a fresh Unicorn instance, and intercepts each `0x002a9414` call to snapshot the three position/color/texture groups. Candidate code is separately compiled and relocated to the same entry; its helper edge targets the explicit hook stub. The Python oracle computes conversion and packing separately, and each case requires `original == candidate == expected`. This provides a useful three-way check, though the oracle implements the same inferred bit-level contract rather than an independently recovered domain specification.

## Fresh rerun and controls

Ran the validation tool with private `--output build/agent-work/batch-h18-001/h18-002b8104-bss-fixture-review/run-001/checks/independent-seed`. It compiled the current source and passed all 16 cases (8 vectors × zero/distinct fixtures), with no original/candidate or oracle mismatch. Both controls passed: changing exponent table entry 127 in the original changed output, and compiling a mutant that changes `c0 << 24` to `c0 << 16` caused output to differ from the oracle. The mutant source and object were contained under the private output directory; repository source files were not edited.

Ran the focused unittest module against the fresh report by overriding only its `REPORT` path at import time; all 3 tests passed. No production source, runner, test source, board, or emulator was changed.

## Limits / next evidence

The distinct nonzero set uses only positive coordinate bit patterns (including positive infinity/NaN); it does not include negative coordinates or negative-zero under nonzero tables. The old zero-table harness had a negative-coordinate case, but a nonzero fixture is needed to check sign contribution together with table values. Arithmetic coverage is eight fixed vectors, not a broad boundary/property sweep. The captured outputs are the four helper input groups; helper `0x002a9414` and its terminal effects are intercepted, not executed. The run does not establish actual runtime table values or their initialization/producer, real UI caller composition/registration, or a game scenario. No emulator/runtime was run.

Suggested next bounded check: add negative zero and negative finite/subnormal/inf/NaN vectors to the distinct-table fixture and verify known table producer/capture before making production-table claims. Keep caller/runtime claims separate.

## Reproduction

- `python tools/h18_002b8104_bss_fixture_validation.py --help` — exit 0; confirmed `--output` supports private output.
- `python tools/h18_002b8104_bss_fixture_validation.py --output build/agent-work/batch-h18-001/h18-002b8104-bss-fixture-review/run-001/checks/independent-seed` — exit 0; 16 cases, 0 failures, both controls detected.
- `python -c "import unittest; from pathlib import Path; import tests.test_h18_002b8104_bss_fixture_validation as t; t.REPORT=Path('<private report>'); unittest.main(module=t,verbosity=2)"` — exit 0; 3 tests passed against fresh output.
- Independent task input SHA-256 audit — exit 0; no mismatches.

Fresh differential: `checks/independent-seed/differential.json`. Next step: coordinator should review this scoped evidence and retain the actual-BSS/caller/runtime blockers before any promotion claim.
