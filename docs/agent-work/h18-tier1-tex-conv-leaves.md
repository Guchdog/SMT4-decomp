# Tier 1 Batch E: Texture-Conversion Leaves (180 functions, 21,204 B)

## Summary
- **Batch**: `tier1_tex_conv_leaves`
- **Source files covered** (all `non_matching`, `0` skipped/deferred):
  - `src/engine/tex_conv_leaves_170.cpp`: `60 / 60` (stride `0x400`)
  - `src/engine/tex_conv_leaves_177.cpp`: `60 / 60` (stride `0x100`)
  - `src/engine/tex_conv_leaves_17d.cpp`: `60 / 60` (stride `0x200`)
- **Pinned image**: `extracted/exefs/code.bin` (SHA-256 `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`)
- **Shared template header**: `include/engine/tex_conv_templates.h` (read-only reuse; `0` callees, `0` relocations across all 180 symbols).

## Artifacts
- Single TU: `experiments/semantic_equivalence/h18_tier1_tex_conv_leaves.cpp` (`373` lines, `180` symbols, SHA-256 `85308fee4ac7d2d2203ab638531111eb9f8ac8b3a365c77d901fc16f5c9d64b8`)
- Object SHA-256: `7eeb74a66dd547586ba6e8c44db64e129569e6a61585a9992248e91063fe364a` (`180` compiled symbols, `0` relocations)
- Runner: `tools/h18_tier1_tex_conv_leaves_experiment.py`
- Pytest: `tests/test_h18_tier1_tex_conv_leaves_experiment.py`
- Self report: `build/agent-work/h18-tier1-tex-conv-leaves/self/report.json`

## Size Summary
- **Total original bytes**: `21,204` B
- **Total compiled candidate bytes**: `26,160` B (`+4,956` B vs original; compiled C++ preserves full AAPCS callee-save prologues/epilogues, whereas the original inner blitters omit saving `r4..r11`)

## Validation Results
- **Differential runner**: `python tools/h18_tier1_tex_conv_leaves_experiment.py --output build/agent-work/h18-tier1-tex-conv-leaves/self --overwrite`
  - `passed: true`, `180 / 180` functions passed (`0` skipped)
  - `3` cases per function (`540` differential runs total): `count = 2`, `count = 4`, plus `1` randomized even count in `{6, 8, 10}` over 128 KB source/destination buffers with 16 KB pre-padding (edge-neighborhood filters read before `src`, e.g., `0x00171058` starts with `sub r0, r0, #1`).
  - Uses `UC_HOOK_MEM_WRITE` byte-map SHA-256 verification across every written non-stack byte, plus candidate AAPCS callee-save checks (`r4..r11`, `d8..d11`, `sp`, return `pc`).
  - Unique inject slots (`INJECT_ADDR + idx * 0x400`) avoid Unicorn JIT cache aliasing on reused addresses.
- **Pytest**: `python -m pytest -p no:faulthandler -q tests/test_h18_tier1_tex_conv_leaves_experiment.py` -> `3 passed in 24.21s` (`180/180` batch + `6/6` mutants, overwrite guard, CLI `--help`).

## Negative Controls (`6/6` detected)
1. `wrong_170_stride_200` (`TexConv_00170e3c<0x400>` -> `<0x200>`, target `0x170e3c`)
2. `wrong_177_stride_200` (`TexConv_00170e3c<0x100>` -> `<0x200>`, target `0x17743c`)
3. `wrong_17d_stride_400` (`TexConv_00170e3c<0x200>` -> `<0x400>`, target `0x17da3c`)
4. `wrong_stride_e20_200` (`TexConv_00170e20<0x400>` -> `<0x200>`, target `0x170e20`)
5. `swap_template_170_ecc` (`TexConv_00170ecc<0x400>` -> `TexConv_00170e20<0x400>`, target `0x170ecc`)
6. `wrong_count_plus_two_170` (`count` -> `count + 2` on `0x170f24`)

## Limitations
- Original ARM loops use do-while (`subs r2, r2, #1` or `#2; bne`) requiring positive even `count >= 2` for step-2 routines, and use an internal calling convention that clobbers `r4..r11` directly; the compiled C++ candidates preserve full AAPCS callee-saved `r4..r11`/`d8..d11`/`sp`.
- Null `src`/`dst` pointers, `count == 0`, and odd counts for step-2 routines are untested.
- Standalone experimental TU; not yet promoted into the canonical full build or runtime-verified in Azahar.
- Existing `config/functions.csv` ledger labels remain `non_matching` until integrated replacement.
