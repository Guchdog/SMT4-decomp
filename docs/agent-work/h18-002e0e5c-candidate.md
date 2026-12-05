# H18 adapter candidate report: `0x002e0e5c`

## Result and scope

The isolated C++ candidate and offline ARM differential agree with the pinned original over the synthetic table fixtures described below. This C++ entry is a test adapter, not a recovered production ABI: it takes explicit input, table, and output-buffer pointers in core registers, while the five float values remain in `s0..s4`. The original ABI remains `r0` pointing to four words and floats in `s0..s4`; its table comes from BSS at `0x004e31a0`.

## Differential and state checks

`python tools/h18_002e0e5c_experiment.py` compiles production candidate source into `build/agent-work/batch-h18-001/h18-002e0e5c-candidate/run-002/compile-production/` and writes the report to `run-002/differential.json`. Under table seeds `0x13` and `0xa7`, 30 direct vectors and 4 original-wrapper compositions passed. The vectors include signed zeros, subnormals, exponent boundaries, infinities, and NaN payloads. Each matched the original helper-visible groups and the independent formula.

The fallback fixture now gives the alternate buffer four words each XORed with `0xa5a55a5a`, so it differs from the input buffer. The original executes its pinned 20-byte wrapper at `0x00241e74`, which resolves null through slot `0x00464c40`. The adapter side selects the corresponding explicit input pointer; it does not execute a reconstructed production wrapper. An executable selector mutant that incorrectly selects the input buffer on null produces a detected mismatch.

For both original and adapter on each direct/wrapper path, the harness records and checks SP restoration, `r4-r11` sentinels, reaching the configured continuation hook, and immutability of both input buffers. This demonstrates these properties for their respective executed entrypoints only; their interfaces are intentionally different, so it is not evidence of adapter/production ABI equivalence.

Two separately compiled candidate mutants are executed and rejected: shifting the first packed lane by 16 instead of 24 bits, and removing the fixed `table[127]` contribution. These replace prior formula/list-only checks with executable controls. The test is `python -m pytest -q tests/test_h18_002e0e5c_experiment.py`.

## Limits

Tables remain synthetic; the actual BSS contents and producer are unknown. The helper hook captures only its eight consumed words; helper side effects and downstream descriptor generation are not modeled. The listed nine real BL call sites were not composed. No production integration, canonical build, task-board change, or Azahar scenario was performed. Unicorn was used only for the requested offline ARM differential.
