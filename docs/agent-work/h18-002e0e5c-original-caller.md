# Original-only caller harness: `0x0034801c` → `0x002e0e5c`

## Result

The new Unicorn harness executes the pinned original from the audited post-prologue seed `0x00348000` inside `ui_func_00347d74`. It runs the actual caller loads, the real wrapper at `0x00241e74`, the original body at `0x002e0e5c`, and the original BL to `0x002a9414`. At the helper boundary it snapshots all three pointers, the helper-consumed packed words, the caller input words and `s0..s4` observed at both wrapper and target entries. The harness stops when the caller returns to `0x00348020`, before the caller's next instruction.

The harness reads only pinned `code.bin`, synthetic fixture data and the original caller contract. It does not import, open, compile or execute the changing C++ candidate. Reference image SHA-256: `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`.

## Fixture and run details

The seeded caller context sets `[r4+0x64]` to three floats and `[r4+4]` to a five-word float region. The real instructions at `0x00348000..0x0034801c` load `s0..s2` from the first pointer and `s3,s4` at offsets `+0xc,+0x10` from the second pointer; `r0` is the caller stack buffer at `sp+0x10`, containing four 32-bit input words. It is non-null, so the actual wrapper's fallback global is not used. The conversion table at BSS address `0x004e31a0` is initialized to 256 deterministic words. Seeds `0x13` and `0xa7` both stop at `0x00348020` with stack pointer and `r4` preserved; for each, the eight words consumed by helper `0x002a9414` match the independent bit-level packing calculation exactly.

Controls include (1) changing the caller's actual `add r0,sp,#0x10` instruction in the Unicorn copy to `#0x14`, which shifts the captured pointer and changes the observed groups; (2) swapping the fixture values loaded into `s3` and `s4`, which changes the group trace; (3) changing the synthetic table seed, which changes packed values; and (4) a signed-zero conversion check ensuring negative zero retains bit 23. The first two controls execute the original caller/wrapper/body with corrupted inputs; the last two test fixture/table sensitivity.

Commands:

- `python tools/h18_002e0e5c_original_caller.py` — exit 0; 2 original caller runs and 2 corrupted caller runs passed at the return boundary.
- `python -m pytest -q tests/test_h18_002e0e5c_original_caller.py` — exit 0; 1 focused test passed.

Machine-readable trace: `build/agent-work/batch-h18-001/h18-002e0e5c-original-caller-harness/run-001/original-caller-report.json`.

## Evidence limits

This is original-only caller evidence under a synthetic conversion table. It does not compare a candidate, recover the real BSS table producer or values, model the side effects of `0x002a9414` / `0x002ade34`, execute the caller before `0x00348000`, or establish outer UI initialization/runtime behavior. The selected real site passes non-null `r0`; null-wrapper behavior remains a separate synthetic wrapper test. No emulator or canonical build was used.
