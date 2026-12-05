# Fresh differential audit: `0x001b4664`

## Inputs and isolation

Re-ran against pinned original `extracted/exefs/code.bin` SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`, current production source `src/engine/leaf_batch45_b.cpp` SHA-256 `82e3de0a7290f47536e2fc03afcb5bcd5190b6635652c6346890f5ef51a4b56d`, and runner `tools/test_leaf_001b4664.py` SHA-256 `913b939d0bbd13d4e59e9462f7866e0d1f3d2de8665ef81ab3d22a46175b89e0`. All match the packet's frozen input hashes.

Imported the runner as a module and reassigned `OUT_DIR` to `build/agent-work/batch-h18-001/h18-001b4664-fresh-validation/run-001/checks/isolated` before invoking `main()`. The runner did not write its default shared `build/test_leaf_001b4664` directory. The compiled object SHA-256 is `de91f5cb5ef2d695f4da05e5bb4f14948e85550af7e1113206760bfc95743463`.

## Result

The compiled production candidate matched original behavior in both allocator outcomes (`alloc_ok`, `alloc_null`), comparing SP, callee-saved registers, state bytes, object bytes, static block bytes, and external call traces. All five compiled negative controls were detected: wrong `+0x4c`, wrong `+0x15c`, dropped constructor, wrong `+0x18c`, and dropped static `+0xb4` write. Runner result: `PASS: engine_func_001b4664 (0x001b4664) matched original across 2 cases and detected 5/5 mutants (candidate 400 B vs original 440 B)`.

## Evidence limits

This is a bounded Unicorn differential for the two configured allocator results. The allocator and constructor are deterministic stubs; it does not validate real allocator behavior, constructor side effects beyond the modeled `+4` write, external callers, integrated build behavior, or runtime/game behavior. The test establishes the exercised state/memory/call contracts only; it is not whole-program equivalence.
