# Independent review: `0x00207FFC` candidate push blocked

## Review result

The candidate's reload changes match the reviewed original instruction flow for
the bounded mutation cases inspected. The original reloads the global context
slot after helpers and reloads `context+resource_offset` and the resource's
`+8` target before each float setter. The candidate does the same in
`setup_and_set_floats`. The 44 directed/random cases include post-call changes
to the context slot, context resource field, resource target and an extra-vector
gate. The dedicated `state1-set-a-mutates-context-resource` test confirms that
the original and candidate both pass `33579008` to `set_a` and `33574912` to
`set_b` when the first setter changes the resource slot.

The candidate ABI and test comparison are appropriately bounded: common return
register, callee-saved integer registers, SP, PC, and `d8-d15` are compared;
the runner records helper arguments, float inputs and vector contents. The
focused unit test passed, as did an independent seed-739 run with all 44 cases
and all three negative controls passing. This is synthetic helper-model
evidence only; it does not validate the real helper side effects or caller.

## Publication blocker: helper-model description conflicts with fixtures

I found a machine-readable report-description inconsistency in
`tools/h18_00207ffc_experiment.py`:

- `_apply_mutations` at line 127 applies configured writes to the current
  context, global context slot, or resource memory.
- `_code` invokes it after each helper at line 200.
- Directed cases explicitly configure these effects, including context and
  resource mutations around `setup`, `set_a`, and `poll` at lines 253-275.
- Yet `helper_models` at lines 321-324 says `setup/setters/vector` have “no side
  effects” and does not explain that fixtures can inject post-call writes.

The case traces show the injected writes, and the human candidate report already
explains that they are synthetic stimuli rather than claims about the real
helpers. The discrepancy therefore does not show a candidate counterexample,
but it makes the generated JSON report self-contradictory about what the model
did. The runner owner should clarify that helper models are side-effect-free by
default and that explicit fixture mutation stimuli are applied after selected
calls, then regenerate the affected evidence and update hashes. I did not edit
the runner or its report because those are outside this review task's write
scope.

## Evidence collected

- Focused test: `python -m unittest tests.test_h18_00207ffc_experiment -v` — 1
  test passed.
- Independent differential: `python tools/h18_00207ffc_experiment.py --output
  build/agent-work/batch-h18-001/h18-00207ffc-push/run-001/checks/independent-seed-739
  --seed 739` — 44/44 cases and 3/3 negative controls passed.
- Report:
  `build/agent-work/batch-h18-001/h18-00207ffc-push/run-001/checks/independent-seed-739/report.json`
  (SHA-256 `603521b28b971c1cd14f7aa02baa9333f26f1e70b78a71b742830cb226fa1ef9`).

No files were staged, committed, or pushed. The checkout's other changes remain
untouched. This handoff is blocked only on the report metadata correction and
regenerated evidence; after that, review the updated hashes and rerun the
focused test before considering the exact six-file push.

## Run 002: descriptor correction verified

The runner now distinguishes the default helper model from explicit fixture
stimuli in the generated report. It states that context/resource objects have
no modeled writes by default, describes configured fixture mutations as
post-call stimuli, marks them as not attributed to helpers, and lists all
configured cases. The focused unit test asserts those descriptors and the
state-1 setup mutation event. This resolves the previous report wording
objection; the explicit mutation tests are now clearly separate from claims
about real helper behavior.

I reran the focused test and the ARM differential with seed 739. All 44 cases
and all three negative controls passed. The generated report records 11
mutation stimuli, a default side-effect policy, and `attributed_to_helper=false`.
Its path is
`build/agent-work/batch-h18-001/h18-00207ffc-push/run-002/checks/independent-seed-739/report.json`
(SHA-256 `51610f9be61e232552605fb700cc4083eacb3e2040a968997cce8ee84cea76eb`).

The six authorized files were then committed and pushed normally as
`d898d4244e5748fee2f6eb70dcf70580ceee3d43`; the remote ref was verified to
match. Caller/helper contracts, production integration and runtime remain
unverified. `git diff --cached --check` emitted one trailing-whitespace warning
for the two spaces after `Owner: \`luna_cpp\`` in the imported candidate note;
these spaces make the Markdown line break and were kept unchanged.
