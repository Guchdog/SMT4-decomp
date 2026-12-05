# Independent review: `0x002e0e5c` adapter and packing

## Verdict

The candidate's conversion and the eight words visible to the hooked helper agree with the inspected ARM body in the bounded synthetic-table fixtures. I found no packing counterexample. The review did find that the checked-in wrapper fixture cannot distinguish a correct null fallback from a wrong buffer selection because `INPUT` and `ALT` are initialized with identical data. An isolated fixture variant with distinct data passed for the correct selection; changing the candidate-side adapter to select `INPUT` on null produced two failures (one per table seed). This is a test-quality gap, not a demonstrated candidate defect.

## ABI, conversion, packing and hook review

Pinned-image disassembly at `0x002e0e5c` confirms the real entry's `r0` four-word pointer and five VFP inputs `s0..s4`. The body loads the table pointer from literal `0x002e10a0` (value `0x004e31a0`) into `r1`; it does not receive table/output pointers as arguments. The candidate adapter's `(input, table, f0..f4, groups)` signature is explicitly a fixture adapter: it adds `r1` and `r2` core-register arguments and uses an output buffer instead of the real stack frame. It preserves the five float args in the hard-float VFP argument registers. It must not be described as the recovered production signature.

Disassembly confirms the sign-only handling of ±0, otherwise the 8-bit table index `((bits << 1) >> 24)`, mantissa field `((bits << 9) >> 16)`, and sign contribution. The first VFP triple consumes `table[127]` at `0x002e0f04` (`[r1,#0x1fc]`). Packing is three words from `s0..s2`, three from `[r0..r0xc]`, and two from `s3..s4`; the final stack word at `sp+0x20` is left unwritten. The helper is called with `sp`, `sp+0xc`, `sp+0x18`; disassembly of `0x002a9414` reads 3, 3, and 2 words respectively. Hooking this address therefore compares exactly the helper-visible group words and intentionally omits the helper's descriptor/global effects.

Runner's original side executes the real 20-byte wrapper at `0x00241e74`, which loads `[0x00464c40]` for null and tail-branches to the body. Candidate side resolves the pointer in the adapter harness rather than executing a reconstructed wrapper. That is a fair bounded comparison, but the original null-fallback fixture wrote identical four words to `INPUT` and `ALT`, so selection was unobservable. The distinct-buffer sandbox rerun used original `INPUT` and `ALT = each_word XOR 0xa5a55a5a`; the unchanged adapter's null/non-null wrapper cases passed for both table seeds. A harness mutant that selected `INPUT` on null failed exactly the two null-fallback cases, demonstrating that distinct data closes this blind spot.

The runner checks helper arguments and candidate output words, but it does not compare SP restoration, callee-saved registers, input immutability, or continuation state. The C++ compiler is expected to honor the ABI, but this evidence does not test those properties. The synthetic BSS table covers 256 unique deterministic words under seeds `0x13` and `0xa7`; the actual production table contents and initialization remain unknown.

## Fresh evidence

I executed a private sandbox copy of the runner and build helper, with the candidate source and pinned `code.bin` copied byte-for-byte from the packet. Only the sandbox runner's setup for `ALT` was changed to make the fallback fixture distinct. It compiled the candidate and matched 30 direct cases plus four wrapper cases with zero failures; the five existing fixture-level control booleans were true. Candidate object extraction hash: `af95898ea98456e4fa74844d8ed34ebcdca4d7f1bf3570f658fb0c37203d8546`; candidate source hash: `f92f1d70677b76f41338d2f5e90e0e19a07431dc3d35e29d15d69c0e0174dc49`.

The existing controls are not all executable negative controls. Signed-zero, wrong-index and omitted-`table[127]` compare formula-derived fixture values. `lane_reorder` is a hardcoded reordered-list inequality, and `stack_group_offset_shift` compares two slices of the expected array; neither compiles/runs a mutated candidate or hook. The report labels these fixture-level controls, so I treat them as input/formula sanity checks rather than evidence that compiled-candidate/hook mutations are detected. Future ABI validation should include actual mutant executions and explicit register/SP/memory/continuation assertions.

The direct wrapper observations support only this lower-level thunk path. No caller among the nine listed BL sites was composed, no table producer/runtime state was recovered, and the actual helper through `0x002ade34` was not run. No emulator/runtime or production-promotion claim follows.

## Commands and outputs

- `python -c "import capstone; print(capstone.__version__)"` — exit 0; Capstone 5.0.7.
- Independent Capstone ARM disassembly of original ranges `0x002e0e5c..0x002e10a4`, `0x00241e74..0x00241e88`, `0x002a9414..0x002a9490` — exit 0.
- Private sandbox runner with distinct fallback fixture, invoked as `python <run-001>/checks/fresh-root/tools/h18_002e0e5c_experiment.py` — exit 0; 30 direct cases, 4 wrapper cases, no failures.
- Same sandbox runner with only the adapter fallback selector changed to choose `INPUT` on null — expected exit 1; two failures, both null fallback.
- Independent verification of every task `input_sha256` entry — exit 0; no mismatches.

Artifacts: `checks/distinct-fallback-report.json` preserves the passing rerun; `checks/wrong-fallback-mutation-report.json` preserves the selector mutant result. The full sandbox outputs, including compile and candidate object, are beneath `checks/fresh-root/`. The production candidate, runner, tests, and board were not edited.
