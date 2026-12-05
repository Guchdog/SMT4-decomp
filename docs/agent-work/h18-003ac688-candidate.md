# H18 candidate report: `0x003AC688`

Owner: `luna_cpp`  
Result: bounded readable candidate and entry-level differential evidence; ready
for independent review.

## Contract

The original entry loads `*(u32*)0x0043D9E4`, stores `5` at object `+0x1D`,
and returns with the object pointer in `r0`. It has no arguments, calls, stack
accesses, conditional branches, or callee-saved writes. No direct or in-tree
caller is known from the preceding read-only contract audit.

## Files

- Candidate: `experiments/semantic_equivalence/h18_003ac688_candidate.cpp`
- Runner: `tools/h18_003ac688_experiment.py`
- Focused test: `tests/test_h18_003ac688_experiment.py`
- Record: `docs/function-records/0x003ac688.md`

## Checks

1. `python tools/h18_003ac688_experiment.py --output build/agent-work/batch-h18-001/h18-003ac688-reconstruction/run-001/checks/seed-19 --seed 19 --cases 32` — exit 0; 32/32 original-versus-compiled cases passed; 2/2 negative controls detected.
2. `python -m unittest tests.test_h18_003ac688_experiment -v` — exit 0; 8-case runner smoke test and both negative controls passed.

Evidence levels: compiled `passed`; ARM differential `passed` for the bounded
fixture domain; caller composition `not_run`; runtime `not_run`. The ARM function
pointer and injected continuation are run in ARM state. Runner patches the entry
with an ARM `B` to the candidate body (bit 0 clear), and returns to an even ARM
continuation; there is no Thumb target in this entry.

Limitations: valid, aligned RAM object fixtures only; invalid/null pointers,
aliasing, lifetime, MMIO and concurrent mutation are not covered. The original
has no null check, so invalid pointer behavior is a fault and is deliberately not
used as a success case. Existing caller audit only covered aligned direct `BL`
references and reconstructed C++ references; indirect, Thumb, data references,
real caller setup, integration, and whole-game behavior remain unverified.

Next action: independent review of candidate and runner, then coordinator-owned
integration decision. Do not treat this bounded result as runtime or whole-game
equivalence.
