# ComWin paired runtime report audit

Read-only cross-check of the coordinator report against `autonomous-gdb-verification.json`, the pinned original image, staged image and IPS. The report SHA-256 is `8145b4c33dbf0d6ce5be01830f9c8d8dfcc7a0fa790dd5e28f992af21cbd059c`; the runtime runner hash matches `676ee26cc8bc9a3d6da8bfe31885d13bce41aef4aa2bf206b050ecc538041545`. Actual original, staged image and IPS hashes match the values in the report.

The JSON records `passed=true`, 51 scripted actions, and 20/20 passing checkpoint comparisons for both profiles. Scripted input traces, controlled lifecycle, same-session reentry and the paired cold-restart outcome are marked matching. Both restart observations differ from their own confirmation snapshots (`restart_persistence_match=false` for original and patched), while their restart states match each other; the paired report does not claim the edited settings persisted.

The documented trigger limitation is accurate: the lifecycle runner temporarily replaces the `0x002c1830` logical-query dispatcher with a controlled `(r0,r1)==(0,1)` response while the readiness condition applies. The runtime JSON has no callback hit counter or breakpoint evidence for `0x0011b094`, and the runtime runner does not instrument that address. The report correctly does not infer that `ComWin_Calc` executed, nor claim scheduler/widget behavior or whole-game equivalence.

No emulator was run for this audit. Commit `2bc50f0b4d00619ba59850bdaf86f4ac38f38bdb` publishes only `docs/agent-work/h18-h2-comwin-paired-runtime.md`; normal push completed and branch tracking is 0/0.
