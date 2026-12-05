# H18 ComWin probe failure-path correction

Task: `h18-probe-failure-path-fix` (owner `luna_probe_review`). The assigned probe and mock suite were updated; no emulator or board changes were made.

## Changes

- FakeRsp now treats physical software breakpoints as a strict set: duplicate `Z0` and unmatched `z0` fail immediately. This makes cleanup assertions detect wrong-address, duplicate, and excess clears.
- The probe preserves each complete RSP stop reply and labels only explicit `swbreak:`/`hwbreak:` metadata. Plain `T05...` replies are recorded as `unclassified-T-stop`; PC equality still determines which target path ran, without claiming the reason was proven.
- Natural-wait aggregation retains the stop transcript across readiness entry, callback, and readiness return stops.
- Failed `z0` leaves the breakpoint in the registry for the `finally` cleanup attempt. A failed cleanup remains visible, and a primary observation error plus cleanup failure are both reported.
- Paired capture validates positive poll/hit/stop limits, a valid two-port range, and positive packet timeout before reading/staging artifacts. The natural-wait helper also rejects nonpositive limits.
- Mocks now exercise rejected `Z0`, transient and persistent `z0` failures, snapshot register read failure, dual primary/cleanup errors, stop-reply retention, and pre-staging bound validation.

## Evidence

TDD red runs reproduced the missing stop metadata, clear leak, absent bound rejection, and unpropagated natural-wait stop trace. After the implementation changes:

- `python -m py_compile tools/h18_h2_comwin_hit_probe.py tests/test_h18_h2_comwin_hit_probe.py` — exit 0.
- `python -m unittest tests.test_h18_h2_comwin_hit_probe -v` — exit 0, 15 tests passed.

Evidence is limited to offline unit mocks and syntax compilation. There is no live RSP/Azahar, ARM differential, caller, or runtime evidence. If a real GDB server returns no breakpoint metadata, the transcript stays explicitly unclassified; PC matching is not elevated into proof of stop cause.

## Next action

Coordinator can review the diff and the handoff, then rerun the assigned offline interworking/differential/caller gates before deciding whether to use the paired runtime probe.
