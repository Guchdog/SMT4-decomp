# H18 candidate-discovery classifier review and push

## Independent review

Reviewed the coordinator diff in `tools/find_candidates.py` and
`tests/test_find_candidates.py` before staging. `_ASM_BLOCK_RE` previously
treated GNU `__asm__("symbol")` labels on function declarations as inline
assembly bodies, which could incorrectly exclude semantic C++ rows from
candidate discovery. The new `_ASM_LABEL_RE` removes declaration-label syntax
before applying the existing block detector. It permits multiline signatures
and excludes common control-flow statement prefixes so inline assembly inside
function bodies remains detectable. The regression test covers both a
single-line and multiline declaration label and verifies actual inline asm is
still classified as assembly-backed, including under an `if` statement.

I found no defect in the reviewed change. The tests exercise classification
behavior, not compilation or ARM semantic equivalence.

## Focused verification

Ran `python -m unittest tests.test_find_candidates tests.test_semantic_candidates`:
11 tests passed. `git diff --check` passed for both authorized paths. The task
packet's frozen SHA-256 values matched the current working-tree contents before
staging. The index was empty before staging.

## Commit and push

Staged only `tools/find_candidates.py` and `tests/test_find_candidates.py`,
reviewed the staged diff, and confirmed those were the only two index paths.
The normal push-readiness check found the remote tip at the local base commit,
then one commit ahead and zero behind after creating the commit. Pushed without
force to `origin/codex/semantic-equivalence-experiment`.

- Commit: `1b75ffbce5aa38b98518eeead88788c068382403`
- Subject: `Fix asm label candidate discovery`
- Verified remote branch SHA: `1b75ffbce5aa38b98518eeead88788c068382403`

The remaining unrelated modified and untracked work was left in the checkout.
The commit contains exactly the two authorized paths listed above.

## Evidence limits

This validates Python candidate-classification behavior only. No C++ compile,
ARM differential, caller-composition, or emulator evidence was run or implied.
