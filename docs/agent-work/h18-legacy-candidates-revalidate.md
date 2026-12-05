# H18 legacy candidate revalidation

Owner: `luna_probe_review`; handler: `0x00207ffc`; companion: published H2 input-pulse composition. Revalidation used fresh output directories under this run. No code, candidate, task board, or emulator changes were made.

## `0x00207ffc` handler

Fresh command:

`python tools/h18_00207ffc_experiment.py --image extracted/exefs/code.bin --output build/agent-work/batch-h18-001/h18-legacy-candidates-revalidate/run-001/checks/handler-seed-20261120 --seed 20261120`

Exit 0. Against pinned original image SHA `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`, the runner compiled and executed the candidate in its synthetic ARM harness: 44/44 direct cases passed. The 11 explicit post-helper mutation stimuli had identical original/candidate helper traces, and all three negative controls were detected (`state99_wrong_return`, `sky_zero_wrong_branch`, `special_map_wrong_case`). Focused tests also passed; they assert the reviewed setup mutation changes `context+0x10` to `ALLOC_RESOURCE`, that both setters use `RESOURCE_TARGET_A`, and that the stimulus is labeled as test-only rather than a modeled helper side effect.

This supports state-path orchestration and reloading under the specified synthetic stimuli. The helper model defaults to no context/resource writes (aside from recognized formatter output); those configured mutations are applied after helper returns by the harness and do not prove real helper mutation behavior. Real helper contracts, caller/dispatcher, production integration, and runtime behavior remain unverified.

## Published H2 input-pulse composition

Fresh command:

`python tools/h18_h2_input_pulse_composition.py --output-dir build/agent-work/batch-h18-001/h18-legacy-candidates-revalidate/run-001/checks/pulse-seed-20261120 --seed 20261120`

Exit 0. Five directed release/press/held/release/press-again event comparisons matched original and candidate. The runner's model matched the original; unavailable-refresh/stale-pulse comparisons, query-flag gate cases, table row gate, stack/ABI and no-query-external-write gates passed. The distinct wrong-counter scratch helper was detected: good press query `1`, mutant `0`. Its manifest records separate body hashes and scratch mapping at `0x00800000`; the 68-byte helper stays outside the 60-byte original body. The candidate image/IPS hashes are in the fresh report.

The candidate image stages the refresher/reader chain and dispatcher; mode-1 helper/control are mapped separately for composition. The `0x0012a758` ring seam supplies synthetic records. This is offline Unicorn composition under RAM fixtures, not evidence of a physical controller, natural frame cadence, actual application startup/caller dispatch, or runtime behavior. The suite does not test actual helper side effects.

## Checks and source identity

- `python -m py_compile tools/h18_00207ffc_experiment.py tests/test_h18_00207ffc_experiment.py tools/h18_h2_input_pulse_composition.py tests/test_h18_h2_input_pulse_composition.py` — exit 0.
- `python -m unittest tests.test_h18_00207ffc_experiment tests.test_h18_h2_input_pulse_composition -v` — exit 0; 6 tests passed.
- An independent audit checked report structure, all 11 handler mutation-trace comparisons, all controls, pulse comparison/gate booleans, and byte identity of the two manifested scratch helper blobs — exit 0.

The task packet pins the directly declared handler and pulse runner inputs; their hashes matched at this review. The pulse runner also compiles/uses transitive inputs not enumerated in that packet (including `h2_logical_mode1_query_candidate.cpp`, `h2_2c1830_candidate.cpp`, the input chain scripts, and `src/engine/leaf_batch27_a.cpp`/`leaf_batch30_a.cpp`). Their current hashes are included in `reports/independent-summary.json`; they were captured here because the runner's output schema does not report all source hashes itself.

## Recommendation

The bounded handler evidence and published input-pulse composition reproduce under current inputs and detect the tested controls. Keep both experimental: the first has no established real caller and modeled helpers; the second uses synthetic input/ring fixtures and no runtime controller or natural cadence. Do not interpret these focused passes as H2 whole-game equivalence.
