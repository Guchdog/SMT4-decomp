# Independent revision review: `0x002e0e5c` adapter and caller harness

## Verdict

The reinforced adapter and original caller harness pass in isolated fresh sandboxes. The two input buffers are distinct in the adapter harness; the null fallback selector is checked with an incorrect-selector control. Direct comparisons check original/candidate helper-visible words, expected packing, SP, core callee-saved `r4-r11`, continuation, and input immutability. Two compiled candidate mutations (lane shift and omitted fixed `table[127]`) are detected. No functional counterexample was found in the exercised synthetic-table domain.

There is a material reproducibility issue: neither runner parses CLI arguments or supports private output selection. Running `--help` executes the full runner and writes to its hardcoded output path (`h18-002e0e5c-candidate/run-002` or `h18-002e0e5c-original-caller-harness/run-001`). I accidentally invoked both this way while inspecting the CLI; those canonical output artifacts have been overwritten and should be considered invalidated. Sources were not changed. I re-ran both tests using byte-exact runner/test/source/image copies under this review's `checks/` sandbox; those isolated reports are the evidence for this review. Before further use, the runner owners should add an output-dir CLI (or explicit env override), make fresh output fail if it already exists, and have tests direct subprocesses to unique temporary output roots.

## Adapter review

The updated adapter writes distinct original/fallback inputs; fallback content is each original word XOR `0xa5a55a5a`. For seeds `0x13` and `0xa7`, 30 direct cases and four wrapper cases matched the original helper trace and formula output. Both sides reached the continuation with restored SP and `r4-r11`, and unchanged input buffers. The negative controls include an incorrect null selector and two separately compiled candidate mutants, all detected.

The production function ABI remains different from the explicit adapter ABI: original receives input in `r0`, table pointer from literal `0x002e10a0`, and floats in `s0..s4`; adapter supplies table and output-buffer pointers in core registers as test seams. That distinction is documented. The original body is run through its real `0x00241e74` wrapper for null and non-null inputs; the candidate adapter resolves the corresponding pointer itself and does not model a production wrapper. This is appropriate for the bounded comparison, not proof of production replacement linkage.

Core ABI assertions cover `r4-r11`, SP, continuation and input immutability. They do not snapshot VFP callee-saved `d8-d15`, return/caller state beyond the continuation hook, or aliasing where the test output buffer overlaps input. The body uses `s0..s4`; no such VFP preservation failure was observed, but it is outside the asserted contract. The hook stops at `0x002a9414` and captures its three input groups only; effects through `0x002ade34` remain unmodeled.

## Original caller harness review

The original-only harness executes pinned bytes from `0x00348000` through the actual wrapper, `0x002e0e5c`, and helper hook, then stops at `0x00348020` (the caller's return continuation). Disassembly confirms setup loads the two context pointers into `s0..s4`, sets `r0=sp+0x10`, and BLs the wrapper. The two synthetic-table runs (`0x13`, `0xa7`) matched the bit-level formula; the `r4` context, SP and 20-byte input area remained intact. Pointer-offset, `s3/s4` swap, table-seed, and signed-zero controls were detected.

This is a credible original caller setup slice, not a caller entry-to-return execution: it seeds `r4` and SP at the internal cutpoint `0x00348000`, before prior caller instructions. It exercises one of the real BL sites with non-null `r0`, not all nine sites or outer UI initialization. It runs no candidate and no helper descriptor effects. Actual BSS table contents/producer remain unknown.

## Isolated fresh reruns

Copied the candidate adapter, caller harness, their tests, required build helper/include files, candidate source and pinned image to two fresh repo-shaped roots below this review output. Hash comparison confirmed these runtime inputs were byte-identical to the packet inputs. Both isolated pytest tests passed:

- Adapter test: 1 passed. Report has 30 direct cases, 4 wrapper cases, zero failures; wrong fallback selector, compiled lane-shift mutant, and compiled fixed-127 mutant all detected. Object hash `4c2859e3c89cd90493c3370cc37fe72d0f3ad17904b15285c30cc7a11d936f2b`; extracted candidate hash `af95898ea98456e4fa74844d8ed34ebcdca4d7f1bf3570f658fb0c37203d8546`.
- Caller test: 1 passed. Two seeds stopped at `0x00348020`, groups matched formula, and state checks passed; four caller fixture controls detected.
- Task-declared input audit: 14 paths, no SHA-256 mismatches.

Isolated reports are `checks/fresh-adapter-root/build/agent-work/batch-h18-001/h18-002e0e5c-candidate/run-002/differential.json` and `checks/fresh-caller-root/build/agent-work/batch-h18-001/h18-002e0e5c-original-caller-harness/run-001/original-caller-report.json`.

## Commands and exits

- `python tools/h18_002e0e5c_experiment.py --help` — exit 0, but did not display help; executed main and overwrote its hardcoded candidate output.
- `python tools/h18_002e0e5c_original_caller.py --help` — exit 0, but did not display help; executed main and overwrote its hardcoded caller output.
- `python -m pytest -q <checks/fresh-adapter-root>/tests/test_h18_002e0e5c_experiment.py` — exit 0; 1 passed.
- `python -m pytest -q <checks/fresh-caller-root>/tests/test_h18_002e0e5c_original_caller.py` — exit 0; 1 passed.
- Independent source/image pin audit — exit 0; no mismatches.
- Capstone disassembly of `0x00347ff0..0x00348024` — confirms the seeded caller setup and wrapper BL at `0x0034801c`.

No source, candidate, test, board or emulator was changed/used outside the private sandbox. Next action: coordinator should treat the two hardcoded output reports as invalidated, use the isolated reports for this review, and assign a small runner/test update to support unique output directories before the next run.
