# H18 H2 service continuation push review

The continuation runner starts at `0x002bf030`, enters the pinned original service at `0x00138934`, and reaches its final return through synthetic LR. It compares original execution with each production replacement (`0x002bf030` only, `0x002bdac0` only, and both), retaining the original service body throughout.

Five constructed record configurations cover all three later field branches together, each branch alone, and all three skipped. In the all-positive case the original visits each branch once, returns `r0=7`, restores `sp` to `0x81ff00`, and restores callee-saved registers. Every candidate combination matches the original trace, return state, and object, row, external-array, and sentinel memory across all five fixtures. The swapped nested-selector mutation is detected.

Validation passed: `python -m unittest tests.test_h18_h2_service_full_continuation -v` (1 test) and `python tools/h18_h2_service_full_continuation.py --output build/agent-work/batch-h18-001/h18-h2-service-full-push/run-001/checks/service-full`. Commit `ad4c099b48bc564bd7d9ad12eb7fac6cfb829ce2` includes only the four authorized files and was pushed normally to `origin/codex/semantic-equivalence-experiment`; tracking is 0/0.

Limits: the service object, selected record, external arrays, and sentinel table are synthetic valid RAM. This does not establish natural H2 object setup, real table extents/content, malformed pointer behavior, lifecycle, or whole-H2 equivalence. The service itself remains original.
