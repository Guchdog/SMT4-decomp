# ComWin_Calc paired hit-probe runner

## Runner contract

`tools/h18_h2_comwin_hit_probe.py` supplies an offline-testable RSP breakpoint multiplexer and a paired-image verifier. Import and `--offline-only` never open a socket or start Azahar. `observe_until(rsp, targets, ...)` accepts the existing `tools.h2_azahar_rsp_probe.Rsp` transport from an already attached session. The paired CLI stages original and patched portable profiles and launches them only when invoked without `--offline-only`; that runtime command was **not** executed for this task.

The callback software breakpoint is ARM `Z0,11b094,4`. At each hit, the runner captures `r0..r12`, SP, LR, PC, `g_ComWinWork` at `0x0043e0f8`, work fields `+8`, `+0xc`, `+0x3c`, `+0xc8`, and the default/special pointers/states at `0x0043e18c`/`0x0043e190`. It removes the entry breakpoint before resuming, then places a dynamic return breakpoint from LR. Even LR gets a 4-byte ARM breakpoint; odd LR is normalized with bit 0 cleared and gets a 2-byte Thumb breakpoint. Return snapshots capture callback `r0` and the same work/object fields.

`BreakpointRegistry` reference-counts breakpoints by normalized address, so a dynamic LR that equals an expected stop shares one physical RSP `Z0`. Different instruction kinds for one normalized address are rejected. The event loop accepts only the callback entry, its LR return, or one of the requested target PCs; other stops raise `UnexpectedStop`. Hit and stop bounds return explicit reasons, and all owned breakpoints are cleared on exits/errors. The query bytes at `0x002c1830` are hashed before and after each observation and must remain unchanged; the probe never writes guest memory.

`verify_pair_images` checks that the source image is the pinned original (the CLI enforces SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`), that IPS replay exactly matches the candidate, and that every changed byte is inside `[0x0011b094,0x0011b128)`. This avoids claiming a paired runtime against a malformed or overbroad patch.

## Offline checks

The focused mocked suite exercises ARM and Thumb LR stops, entry/return snapshots, a return address colliding with the expected stop (single `Z0`/`z0`), unexpected stop cleanup, zero-hit and zero-stop bounds, query-byte mutation detection, and IPS replay/boundary rejection.

Run the mocked tests and syntax check:

```powershell
python -m py_compile tools/h18_h2_comwin_hit_probe.py tests/test_h18_h2_comwin_hit_probe.py
python -m unittest tests.test_h18_h2_comwin_hit_probe -v
```

Run only the pinned pair preflight (no emulator):

```powershell
python tools/h18_h2_comwin_hit_probe.py --original-image extracted/exefs/code.bin --patched-image build/agent-work/batch-h18-001/h18-h2-comwin-integration-study/run-001/checks/review-001/staged_code.bin --ips build/agent-work/batch-h18-001/h18-h2-comwin-integration-study/run-001/checks/review-001/candidate.ips --output-dir build/agent-work/batch-h18-001/h18-h2-comwin-hit-probe-runner/run-001/checks/offline-preflight --offline-only
```

The previously generated preflight report (`checks/comwin-pair-preflight.json`) accepted the pinned original, IPS round-trip, and 128 changed bytes within the callback subentry.

## Coordinator runtime invocation

The runner stages independent original/patched portable directories using the same profile seed, attaches to each child's private loopback GDB server in sequence, enters TitleConfig using the existing deterministic setup helpers, and executes one scripted confirm to reach state 2. That one-frame setup stub restores the original query bytes before the natural observation begins. During the bounded post-confirm loop, it leaves `0x002c1830` untouched, multiplexes ComWin hits while observing each `TitleConfig_IsReady` entry/return, and records whether readiness naturally completes. A bounded incomplete wait is a valid capture outcome and does not imply callback absence.

After reviewing the offline gates and supplying private paths, the coordinator can run the following (it launches two private Azahar processes; do not use it for the offline-only check):

```powershell
python tools/h18_h2_comwin_hit_probe.py --original-image extracted/exefs/code.bin --patched-image build/agent-work/batch-h18-001/h18-h2-comwin-integration-study/run-001/checks/review-001/staged_code.bin --ips build/agent-work/batch-h18-001/h18-h2-comwin-integration-study/run-001/checks/review-001/candidate.ips --output-dir build/agent-work/batch-h18-001/comwin-hit-probe-runtime-001 --base-port 60240 --max-ready-polls 120 --max-callback-hits 64 --max-stops 4096
```

If private executable, DLL root, CCI, and disposable profile seed are not at the project defaults, pass `--azahar`, `--dll-source`, `--game`, and `--profile-seed`. The runtime report compares ordered behavior fields (phase/poll, LR, work state/counter, widget handles, callback result/state/counter) without silently aligning away hit-count differences. Raw snapshots, stop transcript, breakpoint transcript, query hashes, process logs, and code/IPS hashes remain available for diagnosis. The runner does not infer a physical button mapping, task-manager callsite from the registration pointer, or whole-game equivalence.

## Current evidence limits

No live RSP capture was run here. Mocked transport tests establish event-loop and cleanup behavior against the documented RSP surface, not Azahar software-breakpoint semantics, Thumb breakpoint support, actual caller LR, task cadence, widget behavior, or natural readiness. Static ARM callback alignment and paired IPS span checks pass; the prior offline callback differential/registration-boundary evidence remains separately attributed to its existing run. The coordinator must complete the offline interworking and caller gates before using the runtime command.
