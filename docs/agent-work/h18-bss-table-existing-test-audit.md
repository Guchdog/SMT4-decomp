# Audit of existing `0x002b8104` differential table state

## Finding

The comment in `tools/batch32_c_part18_experiment.py` claiming that `0x004e31a0` and `0x004e35a0` are populated from `code.bin` is incorrect for the pinned image and for this runner's memory initialization. The runner maps `[0x00100000,0x00500000)`, then copies `ORIG_DATA` (`code.bin`, `0x377000` bytes) at `0x00100000`; that copy ends at `0x00477000`. The two table addresses and their full 0x400-byte extents lie later in the mapped range, so they remain Unicorn's fresh mapped-memory zero bytes. The image metadata independently places BSS at `[0x00477000,0x004ee7f0)`. The runner does not populate either table anywhere in `test_ui_func_002b8104` or `create_emulator`.

This conclusion follows from the runner's map/copy calls and Unicorn's newly mapped memory state; this task did not execute Unicorn or the runner. The referenced code image SHA-256 is `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558` and size `0x377000`.

## What the test compares under that fixture

For each of three cases (`normal_quad`, `negative_coords`, `zeros`), the harness creates independent fresh emulators for original and candidate, runs the same input and nine float arguments, intercepts `0x002a9414`, snapshots the three output groups (`pos[3]`, `col[3]`, `tex[2]`), returns from the helper, then compares the snapshots. This is a differential under identical zero-filled tables, not a comparison against captured game BSS contents.

`pica_float` indexes the zero conversion table for every nonzero input and ORs the result with the mantissa/sign bits. Its exponent lookup therefore gets no recovered exponent contribution; `exp_tbl[127]` is also zero. `pack_color` reads four values from the zero-filled color table, making all three observed color output words zero for every color input. The harness does exercise pointer/layout/packing flow and can detect some disagreements in position/texture construction, but color-table-dependent behavior is degenerate. The three vectors do not establish the real mapping for arbitrary exponent or color-byte indices, production table contents, or producer behavior. There are no explicit negative controls or boundary/index sweep in this test.

The source candidate in `src/engine/leaf_batch32_c.cpp` directly consumes both tables at the pinned addresses. Its source semantics are not independently validated against the runtime tables by this harness. The existing test may still be useful as a narrow equality check for the zero-table fixture, but it cannot substantiate the comment's provenance claim or production equivalence.

## Follow-up

Keep this report read-only with respect to source and runner. A later validation should inject one explicitly documented fixture into both original and candidate instances and label results as fixture-based; to support production semantics, use a separately captured/recovered table. Include distinct nonzero table values and indices covering 0, 1, 127, 255 for the float table and 0, 255 for the color table, then use real captured contents for the production claim. No emulator or differential run was performed here.
