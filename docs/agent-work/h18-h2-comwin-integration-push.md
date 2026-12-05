# H18 ComWin integration push review

The independent rerun supports the bounded staging claim. The 144-byte ARM candidate is padded to the 148-byte subentry at final VMA `0x0011b094`; the candidate entry is even, the widget target `0x002bf9f0` is even, and Capstone finds three register BLX call sites. IPS roundtrip succeeds; 128 bytes differ from the pinned original and every difference is within the subentry. Bytes before/after it inside the 792-byte `InfoWin_DrawUp` span remain unchanged.

The runner executes original `ComWin_Init` to its actual call boundary at `AsdTask_CreateCalc` (`0x002c5978`) and captures name `ComWin Calc`, task tag 1, and callback pointer `0x0011b094`. Original and staged runs capture identical setup and callback snapshots for the post-init and explicit state-1 cases.

Validation passed: `python -m unittest tests.test_h18_h2_comwin_integration_study -v` (1 test) and `python tools/h18_h2_comwin_integration_study.py --output build/agent-work/batch-h18-001/h18-h2-comwin-integration-push/run-001/checks/final-vma-review`. Commit `15bf86449cb93efa0485e313b3f01990cbf4bb0f` contains only the four authorized paths and was pushed normally; branch tracking is 0/0.

Limits remain explicit: allocator/zero helpers and `AsdTask_CreateCalc` internals are modeled; the widget call is a configured stub; callback invocation is direct via the captured registration pointer, not scheduler-driven. This is private offline staging only and does not resolve overlap for production promotion or establish runtime UI behavior.
