# Independent review: H18 shared runner isolation

## Result

The restoration fix correctly protects the shared executor configuration when the nullable getter runner exits normally or raises. The `finally` assignment restores both `execution.FUNC` and `execution.validate_leaf` to the values captured at entry. This addresses the observed cross-runner contamination risk without altering either candidate comparison path.

## Cleanup and test sensitivity

The regression test saves both signed-runner globals, injects an exception from `_direct_cases` after `run()` has entered `_run()` and retargeted the globals, then asserts the function address and validator identity are restored. This makes the failure-path test sensitive to removal of the `finally` block. The production-source test exercises successful `run()` behavior; combined nullable/signed suite runs in both module orders, recorded in the producer handoff, also exercise cleanup on success because a leaked target would affect the next runner.

The change only restores in-process Python globals. A failed run can still leave partial compiler/report artifacts in its output directory; callers should use a fresh run-local output path and discard it after failure. The runner does not promise transactional filesystem cleanup.

## Regression and concurrency boundaries

The producer's two order permutations each report five passing tests. The individual nullable module has three tests including the new failure-path regression; the signed-byte module retains its source-contract and leaf/caller checks. I reviewed these reports and test code without rerunning tests or invoking a compiler.

The implementation still temporarily mutates shared module globals while a run is active. Overlapping calls from separate threads/tasks in the same Python process can observe the wrong `FUNC` or validator; the existing fix report correctly excludes concurrent use. Separate command-line processes have separate Python module state. There is no explicit lock or isolated executor instance.

## Evidence and limits

This is runner infrastructure evidence, not new semantic or runtime evidence for either function. No source candidate, differential runner, or tests were edited. The reviewed handoff records focused suite execution in both orders and the pre-fix failure/post-fix pass for the exception regression. No full build, emulator, or game runtime was run as part of this review.

## Recommendation

Accept the restoration fix for sequential invocations and the documented exception path. Keep same-process concurrent invocation unsupported unless the shared executor is later made instance-local or synchronized. Keep failed-run output directories isolated and disposable.
