# H18 push readiness

## Inspection snapshot

Read-only inspection was performed in the existing semantic checkout at
`C:/Users/altair/.codex/worktrees/semantic-equivalence-experiment/SMT4decomp`.
The active branch is `codex/semantic-equivalence-experiment`, at
`f9928fcf80c4a420240dff737db2a43a0875bcca`, tracking
`origin/codex/semantic-equivalence-experiment`. At inspection time the local
branch and its tracking ref were equal (`0` ahead / `0` behind). A live
`git ls-remote` lookup reported the same commit for the remote branch. The
configured `origin` fetch and push URL is
`https://github.com/Guchdog/SMT4-decomp.git`.

The exact-matching checkout is a separate worktree at `E:/SMT4decomp` on
`codex/add-400-exact-matches`; do not stage or commit from that checkout as
part of this task.

## Pre-existing working-tree state

Before creating this readiness note and its handoff, the semantic checkout had
five modified tracked paths and eighteen untracked paths. All are pre-existing
work and must be treated as user/coordinator changes until reviewed and
explicitly selected by the coordinator:

Modified tracked paths:

- `config/agent-workflows/h18.json`
- `config/functions.csv`
- `src/engine/leaf_batch45_b.cpp`
- `tests/test_h18_nullable_getter_production.py`
- `tools/h18_nullable_getter_production.py`

Untracked paths:

- `.codex/`
- `docs/agent-work/h18-002e0dd0-candidate-review.md`
- `docs/agent-work/h18-002e0dd0-candidate.md`
- `docs/agent-work/h18-003ac688-candidate.md`
- `docs/agent-work/h18-003ac688-independent-review.md`
- `docs/agent-work/h18-runner-isolation-fix.md`
- `docs/agent-work/h18-runner-isolation-review.md`
- `docs/agent-work/h18-script-trigger-recon.md`
- `docs/function-records/001b4664.md`
- `docs/function-records/0x002e0dd0.md`
- `docs/function-records/0x003ac688.md`
- `experiments/semantic_equivalence/h18_002e0dd0_candidate.cpp`
- `experiments/semantic_equivalence/h18_003ac688_candidate.cpp`
- `tests/test_h18_002e0dd0_experiment.py`
- `tests/test_h18_003ac688_experiment.py`
- `tools/h18_002e0dd0_experiment.py`
- `tools/h18_003ac688_experiment.py`
- `tools/test_leaf_001b4664.py`

`.codex/` is a directory entry whose contents require review before any
inclusion decision.

On successive final status rechecks, `tests/test_find_candidates.py` and then
`tools/find_candidates.py` appeared as modified. Both were absent from the
initial snapshot, so their changes occurred during this task's inspection
window. Preserve them and include them only if the coordinator reviews and
explicitly approves their exact diffs.

## Safe commit and push procedure

No files from the pre-existing set are authorized by this readiness inspection.
Before any write to Git history, the coordinator should identify an explicit
allowlist of reviewed paths (and, for a path containing mixed reviewed and
unreviewed edits, the exact reviewed hunks). Then:

1. Recheck branch, `HEAD`, upstream, and working tree. If the branch or source
   state changed since this snapshot, report it and re-review the changed state.
2. Review the complete diff for each approved path. Stage only the allowlist;
   use interactive hunk staging or a temporary index if an approved file also
   contains unapproved edits. Never stage with `git add -A`, `git add .`, or a
   broad directory glob.
3. Inspect `git diff --cached --name-status` and `git diff --cached` before
   committing. Verify every staged path/hunk matches the coordinator's written
   allowlist and that no pre-existing unrelated change is present.
4. Commit only after the coordinator explicitly requests that exact reviewed
   set. Preserve the current branch; do not amend, reset, force-push, or move
   work between branches.
5. Immediately before push, fetch/check the remote branch. Push the resulting
   commit to `origin`'s `codex/semantic-equivalence-experiment` with a normal
   fast-forward push. If the remote moved or the push is rejected, stop and
   request coordinator review; do not rebase or force-push as a workaround.
6. Verify the remote ref resolves to the pushed commit and report its hash.

This is process guidance only. No staging, commit, or push was performed.
