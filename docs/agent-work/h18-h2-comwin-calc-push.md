# H18 ComWin_Calc subentry push review

Reviewed original `0x0011b094`, the candidate state machine, deterministic widget model, internal jump-table words, natural-input reconnaissance, and the `InfoWin_DrawUp` overlap. The candidate matches original behavior over 27 directed fixtures for states 0–5 and `0xffffffff`, configured helper returns, counter wrap, and explicit helper writes. The inverted state-1 gate mutant is detected. Return, SP, callee-saved state, work bytes, and helper traces are compared.

The helper at `0x002bf9f0` is stubbed; its internal behavior and live scheduling are not modeled. Natural caller/input conclusions remain limited to static registration and separate query recon. The candidate is private experimental evidence only: `0x0011b094` lies inside the 792-byte `InfoWin_DrawUp` span, and no production span, placeholder, ledger, or IPS change is made.

Validation passed: `python -m unittest tests.test_h18_h2_comwin_calc_experiment -v` (1 test) and `python tools/h18_h2_comwin_calc_experiment.py --output build/agent-work/batch-h18-001/h18-h2-comwin-calc-push/run-001/checks/comwin-calc`. Commit `950c11f261bb040c2add6996d90bc74aa3ae8a77` contains only the seven approved paths and was pushed normally; branch tracking is 0/0.
