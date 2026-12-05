# H18 current H2 candidate audit (independent)

## Scope and identity

Audited at HEAD `c162290a1b7637e0671a23b301055129ca38647e` in the semantic checkout. Every declared packet input hash still matches the checkout, including the pinned original image (`1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`), ComWin candidate source (`51527fcff63a01a3ec96f43ecd3d2578e3f61262eeffe62e6aabbfd615f19b0d`), differential/integration/probe runners, and probe tests. Thus no intervening edit invalidated the reviewed evidence. Other unrelated uncommitted files exist in the checkout; none are declared H2 audit inputs.

## Independent focused checks

All outputs are fresh beneath this task's `run-001/checks/`.

- `python tools/h18_h2_comwin_calc_experiment.py --output .../checks/calc` — exit 0; compiled candidate is 144 bytes; all 27 directed fixtures match; inverted state-1 gate negative control is detected. Report: `checks/calc/report.json`, source/image hashes embedded there.
- `python tools/h18_h2_widget_comwin_composition.py --output .../checks/composition` — exit 0; all 13 cases match across original/C++ ComWin and original/C++ widget combinations; both readiness and state-gate mutants detected. Report explicitly limits five external widget callees to deterministic models.
- `python -m unittest tests.test_h18_h2_comwin_hit_probe -v` — exit 0, 8 tests. Mocked RSP tests cover ARM/Thumb return breakpoint normalization, expected-stop collision, cleanup, bounds, query immutability, and pair image validation. This is harness behavior, not live Azahar validation.
- `python tools/h18_h2_comwin_hit_probe.py --original-image extracted/exefs/code.bin --patched-image build/agent-work/batch-h18-001/h18-h2-comwin-integration-study/run-001/checks/review-001/staged_code.bin --ips build/agent-work/batch-h18-001/h18-h2-comwin-integration-study/run-001/checks/review-001/candidate.ips --output-dir .../checks/probe-preflight --offline-only` — exit 0; pinned image verified, IPS roundtrip valid, 128 changed bytes confined to `[0x0011b094,0x0011b128)`, entry bit 0 clear and ARM aligned; no emulator launched. Report: `checks/probe-preflight/pair-preflight.json`.

## Findings and recommendation

The callback C++ and current probe implementation match the prepared packet. The callback's behavior is supported for the exercised fixtures, including state dispatch, return value, stack/callee-saved state and modeled widget effects. Composition supports those same modeled cases; real widget helper effects and live UI lifecycle remain outside the evidence.

The earlier paired lifecycle report is narrowly valid (20/20 checkpoint parity for its controlled lifecycle), but it forced logical-query responses and did not watch `0x0011b094`; it does not show the registered callback actually ran. The probe's mocked suite and offline pair preflight also do not establish actual RSP breakpoint behavior, natural callback cadence, real scheduler caller/LR, or natural readiness. No probe/runtime capture was run in this audit.

Do not promote `0x0011b094` as an independent production ledger span yet: it is a 148-byte interior callback in the 792-byte `InfoWin_DrawUp` span. Preserve the current experimental subentry patch boundary. The next safe step is coordinator-owned review of the offline gate outputs and, if runtime evidence is still needed, run the already reviewed bounded paired hit probe autonomously with private paths; then make an explicit integration plan for the containing span. No source, shared runner, board, or canonical build cache was modified.
