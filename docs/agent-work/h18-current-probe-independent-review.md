# Independent review: ComWin hit probe

Owner: `luna_probe_review`  
Task: `h18-current-probe-independent-review`  
Review scope: read-only audit of `tools/h18_h2_comwin_hit_probe.py`, mocked tests, design/runner notes, and RSP/base helpers. No emulator, build, probe edit, or board edit was performed.

## Result

The current code has a coherent bounded event-loop structure. It installs expected targets plus the ARM callback entry, records raw LR, normalizes only for breakpoint placement, removes the callback entry while executing its body, installs an LR-kind-aware return breakpoint, and cleans owned breakpoints in `finally`. The registry's refcount model correctly handles the tested case where callback LR aliases the pending readiness-return target. The natural-wait orchestration separates readiness entry from LR return, and query memory is checked before and after the observation window. The pair verifier confirms IPS replay and that actual byte differences are confined to the callback subentry.

The focused offline checks succeeded:

- `python -m py_compile tools/h18_h2_comwin_hit_probe.py tests/test_h18_h2_comwin_hit_probe.py` — exit 0.
- `python -m unittest tests.test_h18_h2_comwin_hit_probe -v` — exit 0, 8 tests passed.

This is mock-only evidence. No live RSP, Azahar, ARM differential, or caller-composition evidence was produced by this review.

## Findings / follow-up

1. **Expected stops are identified by PC alone.** `observe_until` accepts an expected target (and the nested callback return) after reading `p0f`; it does not associate the stop with the expected software breakpoint's `T05` stop-reply fields. The real transport guarantees only that continue returned a `T` stop reply. In a debug session, another trap/signal at the same PC could therefore be mistaken for the intended breakpoint. This is a low-likelihood but material observation-integrity gap. Preserve the complete stop reply and validate its reason where Azahar's format supports that, or record this ambiguity explicitly in the runtime report.

2. **The mock does not model breakpoint ownership robustly.** `FakeRsp` decrements counts for every `z0` without rejecting a clear of an absent point or recording an underflow. Existing assertions only check for positive counts, so an extra clear can go undetected. Tighten the fake in a follow-up runner/test task to fail on unmatched clears and assert each installed `(address, kind)` is cleared exactly once after normal, exception, and bound exits. Do not treat current cleanup tests as proving exact RSP cleanup behavior.

3. **Failure-path coverage is incomplete.** Tests cover unexpected PC, zero bounds, and query mutation, but not `Z0`/`z0` error replies, snapshot read failure, malformed register packets, or simultaneous operation and cleanup failure. The implementation attempts cleanup in `finally`; the edge cases could expose masked primary errors or residual remote breakpoints. Add focused mock cases before relying on cleanup evidence.

4. **Natural-wait boundaries are not input-validated.** `_run_natural_wait` accepts nonpositive `max_ready_polls` and can return `max_ready_polls` with zero polls; CLI also permits invalid base ports/bounds until later operations. This is mostly a reporting/operational clarity issue: validate positive poll/hit/stop limits and ensure `base_port + 1` is valid before staging/launching.

5. **Runtime interpretation remains constrained.** The runner cannot establish true task-manager ancestry from registration or a query hit; the design correctly requires retaining raw LR and resolving the immediate caller in the corresponding ARM/Thumb state. Readiness timeout is a valid observation outcome, and callback trace equality only compares observed hit sequences. The paired capture remains a focused probe, not H2 completion or whole-game equivalence.

## Recommendation

`ready_for_review` for the probe implementation as a bounded offline harness, with the above follow-ups tracked. Before any runtime use, rerun the project's required offline interworking, candidate differential, caller-composition, and IPS boundary gates against the exact frozen inputs. For stronger runtime capture confidence, improve the fake's exact set/clear accounting and add failure-injection tests; preserve stop replies in capture diagnostics. Do not claim natural callback behavior until a live paired capture exists.

## Input identity

The prepared packet lists the source hashes. The review did not modify those sources. Handoff records current hashes for the probe and test files, plus the review report hash.
