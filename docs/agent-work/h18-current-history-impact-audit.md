# H18 current-history impact audit

Owner: `luna_history_audit`  
Checkout HEAD: `c162290a1b7637e0671a23b301055129ca38647e`  
Reference image: `extracted/exefs/code.bin`, SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`.

## History and impact

The target functions entered the tree in `7153e30` (`0x001b4664`, 440 bytes) and `5ba01b1` (`0x002e0dd0`, catalog span 724 bytes). The current checkout remains at the pinned semantic branch HEAD `c162290`; the target candidate/function source is unchanged from the declared packet input. The code image still matches the packet's pinned SHA-256. I found no intervening edit to `src/engine/leaf_batch45_b.cpp` or `tools/test_leaf_001b4664.py` in the current worktree. Recent semantic promotion changes elsewhere in the dirty `config/functions.csv` do not affect these rows: `0x001b4664` remains truthfully `non_matching`; `0x002e0dd0` remains `matching` because its candidate is experimental and has not been placed in production.

The 001b4664 function record's semantic contract remains supported as a bounded initializer description. Its legacy differential command uses two allocator outcomes and five detected mutants, compares state/object/static memory and callee-saved registers, and models constructor/allocation helpers. That establishes only those two modeled paths. It does not independently establish broader pointer validity, helper semantics, or application-level effects. I did not rerun it: `tools/test_leaf_001b4664.py` hard-codes output to `build/test_leaf_001b4664`, outside this task's fresh private output root; changing the runner or using its shared output was outside the assigned ownership. Source and runner SHA-256 remain respectively `82e3de0a7290f47536e2fc03afcb5bcd5190b6635652c6346890f5ef51a4b56d` and `913b939d0bbd13d4e59e9462f7866e0d1f3d2de8665ef81ab3d22a46175b89e0`.

The 002e0dd0 candidate record is still explicitly experimental and limited to the first callable body. Its old seeded report already covered 89 direct cases, two caller windows, and three negative controls. I independently reran the runner under `checks/seed-20261118`; it again passed all 89 direct cases, both configured caller cases, and all three controls. This remains wrapper-vs-original evidence under identical synthetic hooks, not helper semantics or production/runtime equivalence. The candidate is 160 bytes while the first-body boundary is only 140 bytes before adjacent unresolved VFP code at `0x002e0e5c`; in-place promotion at the entry would overlap that code.

One caller claim remains incorrect/incomplete: `ui_func_003bbfb0`'s clear-bit/non-5 path returns `0x81`, not zero. Existing runner's caller case forces bit 31 set and therefore only proves the 5-to-`0x11` path. This discrepancy is already described in `docs/agent-work/h18-002e0dd0-candidate-review.md`; it persists in the current function record and must be corrected with a clear-bit caller case before both caller outcomes are claimed covered. Candidate, runner, and fresh report hashes: `f66e0fa0537d6db4c9aca68dfc0219b48815495867d84bdc0828bb643168da49`, `22d03a6d8f72aad0283338169017274818a59e20985f1676651470fef6124622`, `da103c38e6db082e8ca1e6fb70f610ab5999ece078d2197355290dedfc85fb6b`.

## Conclusion / next action

No material intervening source or pinned-image change invalidates the bounded `0x001b4664` evidence, and the `0x002e0dd0` direct-wrapper evidence reproduces on a fresh seed. The `0x002e0dd0` caller claim does not hold for the untested non-5 path; fix the function record and add a clear-bit caller case in a separately assigned candidate/validation task. Keep the experimental and compound-span limitations in force. No full build, emulator, or whole-game claim was made.
