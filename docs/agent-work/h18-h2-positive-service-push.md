# H18 positive service composition push review

Reviewed the original branch, bounded caller composition, negative control, and H2 restart wording. The original service at `0x00138934` takes the positive record branch and invokes `0x002bdac0` at `0x0013897c`; the experiment stops after return at `0x00138980`. For the synthetic one-record fixture, original, candidate-only variants, and both-candidate variant agree through the stop point. Selector 0 and selector 1 reach the nested helper with `(object, 1, selector)`. The swapped zero/nonzero selector mutant is detected.

The scope is bounded to synthetic ordinary RAM and retains the original service; it does not prove natural H2 setup, later service logic, or a complete title transition. Runtime wording correctly separates same-session reentry at 7/7/7 from cold-restart parity where both profiles return to 8/8/8. The confirmed 7/7/7 values do not persist.

Checks: `python -m unittest tests.test_h18_h2_positive_service_composition -v` passed (1 test); `python tools/h18_h2_positive_service_composition.py --output build/agent-work/batch-h18-001/h18-h2-positive-service-push/run-001/checks/offline-positive-service` passed. Commit `a1a67e6b717d168fbb7965ca7425ef8f93ee6a52` contains only the six authorized paths and was pushed normally to `origin/codex/semantic-equivalence-experiment`; post-push ahead/behind is 0/0.

This review does not claim whole-H2 or whole-game equivalence. The offline fixture does not exercise natural object construction or execution past `0x00138980`.
